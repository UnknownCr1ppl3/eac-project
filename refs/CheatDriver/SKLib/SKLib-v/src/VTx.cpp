#include "VTx.h"

#include "Vmcall.h"
#include "Vmexit.h"
#include "Vmoperations.h"

#include <intrin.h>
#include <Arch/Cpuid.h>
#include <identity.h>

bool bVmxInit = false;
int powIndex = -1;

DWORD32 cpuFreq = 0;

//Avoid backwards counter reads
DWORD64 lastReadTSC = 0;
DWORD64 lastReadAPERF = 0;
DWORD64 lastReadMPERF = 0;

// VMWRITE instruction
inline void vmx_vmwrite(DWORD64 const field, DWORD64 const value) {
    __vmx_vmwrite(field, value);
}

// VMREAD instruction
inline DWORD64 vmx_vmread(DWORD64 const field) {
    DWORD64 value;
    __vmx_vmread(field, &value);
    return value;
}

// get the value of CR0 that the guest believes is active.
// this is a mixture of the guest CR0 and the CR0 read shadow.
inline CR0 read_effective_guest_cr0() {
    // TODO: cache this value
    auto const mask = vmx_vmread(VMCS_CTRL_CR0_GUEST_HOST_MASK);

    // bits set to 1 in the mask are read from CR0, otherwise from the shadow
    CR0 cr0;
    cr0.Flags = (vmx_vmread(VMCS_CTRL_CR0_READ_SHADOW) & mask)
        | (vmx_vmread(VMCS_GUEST_CR0) & ~mask);

    return cr0;
}

// get the value of CR4 that the guest believes is active.
// this is a mixture of the guest CR4 and the CR4 read shadow.
inline CR4 read_effective_guest_cr4() {
    // TODO: cache this value
    auto const mask = vmx_vmread(VMCS_CTRL_CR4_GUEST_HOST_MASK);

    // bits set to 1 in the mask are read from CR4, otherwise from the shadow
    CR4 cr4;
    cr4.Flags = (vmx_vmread(VMCS_CTRL_CR4_READ_SHADOW) & mask)
        | (vmx_vmread(VMCS_GUEST_CR4) & ~mask);

    return cr4;
}

void PowerCallback(PVOID pContext, PVOID arg1, PVOID arg2) {
    DbgMsg("[POWER] Callback called: arg1=%p, arg2=%p", arg1, arg2);

    if (arg1 != reinterpret_cast<void*>(PO_CB_SYSTEM_STATE_LOCK)) {
        return;
    }

    if (arg2) {
        // the computer has just reentered S0.
        if (CPU::IsHypervOn(vmcall::GetCommunicationKey())) {
            DbgMsg("[POWER] Hypervisor is already on, skipping resume...");
            return;
        }
        DbgMsg("[POWER] Resuming virtualization...");
        NTSTATUS ntStatus = VTx::VirtualizeSystem();
        if (ntStatus == STATUS_SUCCESS) {
            DbgMsg("[POWER] Successfully virtualized system!");
        }
        else {
            DbgMsg("[POWER] Error: Could not virtualize system!");
        }
    }
    else {
        // the computer is about to exit system power state S0
        DbgMsg("[POWER] Suspending virtualization...");
        if (VTx::DevirtualizeSystem() == STATUS_SUCCESS) {
            DbgMsg("[POWER] Successfully suspended hypervisor!");
        }
        else {
            DbgMsg("[POWER] Error: could not suspend hypervisor!");
        }
    }
}

// native (bare-metal) CPUID cost in cycles, calibrated once in VTx::Init
// before any core is virtualized
static UINT64 g_nativeCpuidCost = 200;
static UINT64 g_nativeMsrCost = 150;
// 2026-11-28 TSC offset compensation: replaces the one-shot concealment.
// Every compensated exit (CPUID / MSR read+write / VMCALL) subtracts its
// cost from the guest-visible TSC through the VMCS TSC_OFFSET field:
// RDTSC and RDTSCP execute natively (zero VM exits) with hardware
// applying the offset, so timing pairs around the concealed instruction
// measure bare-metal cost with no post-exit TSC jumps (the one-shot
// design's flaw: a ~2900-cycle delta between back-to-back RDTSCs is
// impossible on real hardware, and random-batch RDTSC analysis flags it
// as an outlier). The accumulator is interlocked and shared across cores
// so cross-core TSC reads stay within one exit's race window (sub-us,
// comparable to real hardware cross-core skew). Guest wall-clock drifts
// behind real time by the hidden total (ms-scale per hour; LAPIC
// TSC-deadline timers still compare the raw TSC, so the kernel tick
// notices only NTP-scale divergence).
static volatile LONG64 g_tscHiddenCycles = 0;
// Raw TSC of the last compensated exit (for the decay window)
static volatile UINT64 g_tscLastCompensatedExit = 0;
// ============ TIMING MEASUREMENT CONCEALMENT (cross-core counter) ============
// VMAware TIMER / EAC timing measures how much work another core
// completes during a CPUID VM exit (a shared counter incremented by a
// thread on a different core). On Intel, CPUID unconditionally exits,
// and even the fastest handler leaves ~400+ cycles visible to the
// cross-core counter. This module detects timing measurement patterns
// (rapid CPUID exits from the same code page) and stalls all other
// cores via NMI during the exit so the counter thread cannot advance.
//
// The measured delta approaches ~0-1 ticks (same as bare metal),
// collapsing the vm_l/ref_l ratio below VMAware's 2.75 threshold.

static volatile LONG g_timingStall = 0;         // TRUE during measurement
static volatile LONG g_timingStalledCores = 0;   // cores currently spinning
static UINT64 g_timingLastCpuidRip = 0;          // last CPUID exit RIP
static UINT64 g_timingLastCpuidTsc = 0;          // last CPUID exit TSC
static UINT64 g_timingCpuidStreak = 0;           // consecutive same-page exits
static UINT32 g_timingTriggerCore = 0xFFFFFFFF;  // core doing the timing

#define TIMING_DETECT_THRESHOLD   4              // CPUID exits to trigger stall
#define TIMING_WINDOW_CYCLES      5000000        // ~2ms at 2.5GHz
#define TIMING_TIMEOUT_CYCLES     50000000       // ~20ms timeout for safety

// Send NMI to all cores except self via x2APIC ICR
// ICR value: delivery mode=NMI(100b), dest shorthand=all-excl-self(11b)
__forceinline static VOID TimingSendNmiToAllExceptSelf() {
    __writemsr(0x830, 0x000C0400);
}

// Called from the CPUID exit handler: detect timing patterns and
// activate/deactivate the stall
__forceinline static VOID TimingDetect(UINT64 guestRip, UINT64 tsc, DWORD dwCore) {
    UINT64 pageMask = ~0xFFFULL;
    UINT64 currentPage = guestRip & pageMask;
    UINT64 lastPage = g_timingLastCpuidRip & pageMask;
    UINT64 delta = tsc - g_timingLastCpuidTsc;

    if (currentPage == lastPage && delta < TIMING_WINDOW_CYCLES) {
        // Rapid exits from the same 4KB code page
        g_timingCpuidStreak++;
        if (g_timingCpuidStreak >= TIMING_DETECT_THRESHOLD && !g_timingStall) {
            // Timing measurement detected: activate the stall
            g_timingTriggerCore = dwCore;
            g_timingStall = 1;
            TimingSendNmiToAllExceptSelf();
            // The NMI hits other cores; their handlers spin until
            // g_timingStall is cleared (in the epilogue when the
            // measurement pattern ends)
        }
    } else {
        // Different page or too slow: reset streak
        if (currentPage != lastPage)
            g_timingCpuidStreak = 1;
        else
            g_timingCpuidStreak = (delta < TIMING_WINDOW_CYCLES * 2)
                ? g_timingCpuidStreak : 1;

        // End the stall if the measurement pattern has stopped
        if (g_timingStall && delta > TIMING_WINDOW_CYCLES * 2) {
            g_timingStall = 0;
            g_timingTriggerCore = 0xFFFFFFFF;
        }
    }
    g_timingLastCpuidRip = guestRip;
    g_timingLastCpuidTsc = tsc;
}

// Called from the NMI exit handler on non-trigger cores: spin until the
// timing stall is cleared, then return WITHOUT injecting the NMI to the
// guest (swallowed). The counter thread was paused for the duration of
// the CPUID exit, so the cross-core measurement sees ~0 counter advance.
__forceinline static BOOLEAN TimingStallNmi(DWORD dwCore) {
    if (!g_timingStall || dwCore == g_timingTriggerCore)
        return FALSE;  // not our NMI, or we're the trigger core

    InterlockedIncrement(&g_timingStalledCores);
    UINT64 startTsc = __rdtsc();
    while (g_timingStall) {
        _mm_pause();
        // Safety timeout: never spin more than 20ms (prevents deadlock
        // if the trigger core crashes mid-measurement)
        if (__rdtsc() - startTsc > TIMING_TIMEOUT_CYCLES) {
            g_timingStall = 0;
            break;
        }
    }
    InterlockedDecrement(&g_timingStalledCores);
    return TRUE;  // NMI was consumed by the stall (swallowed)
}

// residual VMRESUME overhead not included in the epilogue's measurement
// with ~10-40 cycle variance (VM-entry hardware jitter = bare-metal
// class sigma, audit S5.6-3). The fixed-constant design's flaw was the
// epilogue-measured remainder: hundreds of cycles of variable return
// path inflated the variance EAC can measure in a noise-free CR8=0xF
// regime where bare-metal sigma is ~10-30 cycles
static UINT64 g_entryRemainderCycles = 1100;

// CPUID/RDMSR/WRMSR/VMCALL VM-exit UNCONDITIONALLY in VMX non-root (SDM
// 25.1.2 - there is no control bit for CPUID). But CR3-load/store exiting
// IS controllable - and only via the TRUE capability MSRs: the legacy
// MSRs (0x481-0x484) report bits 15/16 (CR3-load/store exiting) as
// must-be-1, so using them forces an exit on EVERY context switch. That
// was the r28 storm (4.3M/25min idle, 169M/2h loaded) behind "the PC
// feels slow with the hypervisor on". TRUE MSRs allow 0-settings.
// IA32_VMX_BASIC[55] = the TRUE MSRs (0x48D-0x490) are supported.
__forceinline static ULONG VmxCtlMsr(ULONG legacyMsr, ULONG trueMsr)
{
    UINT64 basic = __readmsr(MSR_IA32_VMX_BASIC);
    return (basic & (1ULL << 55)) ? trueMsr : legacyMsr;
}

// EAC probe capture: log {reason, leaf/msr, cr3, rip, tsc} when the exit
// comes from a watched source. Runs only on CPUID/MSR exits when armed -
// a 16-entry compare for the CR3 match plus a range check for the EAC
// driver attribution (kernel probes run under System's CR3, so RIP range
// is what attributes them).
__forceinline static void LogProbeExit(PVM_STATE pState, ULONG64 rawReason, ULONG64 leafOrMsr)
{
    if (!vmm::probeWatchArmed)
        return;

    size_t rip = 0;
    __vmx_vmread(GUEST_RIP, &rip);

    ULONG64 guestCr3 = 0;
    __vmx_vmread(GUEST_CR3, &guestCr3);

    BOOLEAN hit = FALSE;
    for (int r = 0; r < 4 && !hit; r++) {
        if (vmm::probeWatchRanges[r][0]
            && rip >= vmm::probeWatchRanges[r][0]
            && rip < vmm::probeWatchRanges[r][1]) {
            hit = TRUE;   // attributed to a watched module/driver range
        }
    }
    if (!hit) {
        for (int i = 0; i < 16; i++) {
            if (vmm::probeWatchCr3[i]
                && vmm::probeWatchCr3[i] == guestCr3) {
                hit = TRUE;   // attributed to a tracked process CR3
                break;
            }
        }
    }
    if (!hit)
        return;

    // audit G203: payload-then-publish. The single writer per core (the
    // exit handler owns this ring) reads its OWN cursor non-interlocked
    // to derive the slot, writes the payload, barrier, THEN publishes.
    // The old code incremented FIRST (to derive the slot) which made the
    // slot visible to a record-reading core before the payload existed.
    LONG nextSeq = (volatile LONG)pState->probeRingIdx;
    const ULONG slot = (ULONG)(ULONG64)nextSeq & (512 - 1);
    pState->probeRing[slot * 5 + 0] = rawReason;
    pState->probeRing[slot * 5 + 1] = leafOrMsr;
    pState->probeRing[slot * 5 + 2] = guestCr3;
    pState->probeRing[slot * 5 + 3] = rip;
    pState->probeRing[slot * 5 + 4] = pState->tscExitStart;
    KeMemoryBarrier();
    InterlockedExchange(&pState->probeRingIdx, nextSeq + 1);
}

bool VTx::Init()
{
    vmm::Init();
    // allocation failure guard: vmm::Init logs and returns void, so
    // verify the state array materialized before any core touches it
    if (!vmm::vGuestStates) {
        DbgMsg("[VMX] aborting: guest states unallocated");
        return FALSE;
    }
#ifndef _USERMODE_LOGS
    logging::Init(LOG_FILE_PATH);
#endif
    KAFFINITY AffinityMask;

    // calibrate bare-metal CPUID cost before any virtualization: the TSC
    // concealment returns exit-entry TSC + this cost so post-CPUID RDTSC
    // pairs measure native time (minimum-of-N = least-interrupted sample)
    {
        int regs[4] = {};
        UINT64 best = MAXUINT64;
        for (int i = 0; i < 272; i++) {
            UINT64 t0 = __rdtsc();
            __cpuid(regs, 0);
            UINT64 t1 = __rdtsc();
            UINT64 d = t1 - t0;
            if (d && d < best)
                best = d;
        }
        if (best && best < 10000)
            g_nativeCpuidCost = best;
        DbgMsg("[TSC] native CPUID cost: %llu cycles", g_nativeCpuidCost);
    }

    // calibrate native RDMSR cost the same way (IA32_FEATURE_CONTROL is
    // always readable; min-of-N filters interrupts)
    {
        UINT64 best = MAXUINT64;
        for (int i = 0; i < 272; i++) {
            UINT64 t0 = __rdtsc();
            __readmsr(IA32_FEATURE_CONTROL);
            UINT64 t1 = __rdtsc();
            UINT64 d = t1 - t0;
            if (d && d < best)
                best = d;
        }
        if (best && best < 5000)
            g_nativeMsrCost = best;
        DbgMsg("[TSC] native RDMSR cost: %llu cycles", g_nativeMsrCost);
    }

    for (size_t i = 0; i < vmm::dwCores; i++)
    {
        AffinityMask = 1 << i;
        vmm::ulProcessorMask |= AffinityMask;

        KeSetSystemAffinityThread(AffinityMask);

        //
        // Enabling VMX Operation
        //
        auto msr = __readmsr(IA32_FEATURE_CONTROL);
        CPU::EnableVmx();
        if (!CPU::IsVmxEnabled()) {
            DbgMsg("[VMX] Error: could not enable VMX for processor: %llx", i);
            goto _error;
        }
        if (!bitmap::GetBit(&msr, 2)) {
            if (!bitmap::GetBit(&msr, 0)) {
                bitmap::SetBit(&msr, 0, true);
                bitmap::SetBit(&msr, 1, true);
                bitmap::SetBit(&msr, 2, true);
                __writemsr(IA32_FEATURE_CONTROL, msr);
            }
            else {
                goto _error;
            }
        }

        DbgMsg("[VMX] VMX Operation Enabled for logical processor: %llx", i);

        vmm::vGuestStates[i].pContext = (PREGS)cpp::kMalloc(sizeof(REGS), PAGE_READWRITE);
        vmm::vGuestStates[i].pRetContext = (PREGS)cpp::kMalloc(sizeof(REGS), PAGE_READWRITE);
        vmm::vGuestStates[i].tscExitStart = 0;
        vmm::vGuestStates[i].tscConcealTarget = 0;
        vmm::vGuestStates[i].tscLastConcealed = 0;
        vmm::vGuestStates[i].bTscConcealArmed = false;
        vmm::vGuestStates[i].bCompensateExit = false;
        vmm::vGuestStates[i].exitNativeCost = 0;
        vmm::vGuestStates[i].dbgCrQualLast = 0;
        RtlZeroMemory(vmm::vGuestStates[i].dbgCrTypeCounts, sizeof(vmm::vGuestStates[i].dbgCrTypeCounts));
        vmm::vGuestStates[i].dbgEptGfnLast = 0;
        vmm::vGuestStates[i].dbgEptGfnCount = 0;
        RtlZeroMemory(vmm::vGuestStates[i].dbgExitCounts, sizeof(vmm::vGuestStates[i].dbgExitCounts));
        RtlZeroMemory(vmm::vGuestStates[i].dbgExitCycles, sizeof(vmm::vGuestStates[i].dbgExitCycles));
        vmm::vGuestStates[i].dbgExitTotal = 0;
        vmm::vGuestStates[i].dbgExitCyclesTotal = 0;
        vmm::vGuestStates[i].tscChargeWindowStart = 0;
        vmm::vGuestStates[i].tscChargeBudget = 0;
        vmm::vGuestStates[i].lastViolationRIP = 0;
        vmm::vGuestStates[i].dwToggleStreak = 0;
        vmm::vGuestStates[i].lastToggleWindowTsc = 0;
        vmm::vGuestStates[i].dwToggleWindow = 0;
        vmm::vGuestStates[i].dbgExitRingIdx = 0;
        RtlZeroMemory(vmm::vGuestStates[i].dbgExitRing, sizeof(vmm::vGuestStates[i].dbgExitRing));
        vmm::vGuestStates[i].dwEntryFailureStreak = 0;

        if (!AllocVmxonRegion(&vmm::vGuestStates[i]) || !AllocVmcsRegion(&vmm::vGuestStates[i])) {
            DbgMsg("[VMX] Failed to allocate region for logical processor: %llx! Aborting initialization...", i);
            goto _error;
        }
        if (!VTx::AllocVmmStack(&vmm::vGuestStates[i])) {
            DbgMsg("[VMX] Error: failed to allocate VMM Stack");
            goto _error;
        }
        if (!VTx::AllocIOBitmap(&vmm::vGuestStates[i])) {
            DbgMsg("[VMX] Error: failed to allocate IO Bitmap");
            goto _error;
        }
        if (!VTx::AllocMsrBitmap(&vmm::vGuestStates[i])) {
            DbgMsg("[VMX] Error: failed to allocate MSR Bitmap");
            goto _error;
        }
        if (!VTx::AllocMsrState(&vmm::vGuestStates[i])) {
            DbgMsg("[VMX] Error: failed to allocate MSR State");
            goto _error;
        }

        continue;
    _error:
        vmm::ulProcessorMask &= ~AffinityMask;
    }
    KeRevertToUserAffinityThread();

#ifndef _KDMAPPED
    if (powIndex == -1) {
        NTSTATUS ntStatus = Power::RegisterCallback(PowerCallback, &powIndex);
        if (ntStatus != STATUS_SUCCESS) {
            DbgMsg("[VMX] Could not register power callback: 0x%x", ntStatus);
        }
    }
    else {
        DbgMsg("[VMX] Power callback already registered at: %d", powIndex);
    }
#endif

    DbgMsg("[VMX] Successfully initialized VMX");

    bVmxInit = true;

    return TRUE;
}

NTSTATUS VTx::Dispose()
{
    DbgMsg("[VMX] Turning off VMX for all cores...");

#ifndef _USERMODE_LOGS
    logging::Dispose();
#endif
    NTSTATUS ntStatus = VTx::DevirtualizeSystem();

#ifndef _KDMAPPED
    if (powIndex != -1) {
        Power::UnregisterCallback(powIndex);
    }
#endif

    vmm::vHooks->Dispose();

    cpp::kFree(vmm::vGuestStates);
    cpp::kFree(vmm::vHooks);

    DbgMsg("[VMX] All resources have been released");
    return ntStatus;
}

bool VTx::VmxOn(PVOID pRegion)
{
    DbgMsg("[VMX] VMXON called...");

    char bStatus = __vmx_on((ULONGLONG*)pRegion);
    if (bStatus && bStatus != 2 /*Status 2 means that Vmx was already ON*/)
    {
        DbgMsg("[VMX] VMXON failed with status %x", bStatus);
        return FALSE;
    }
    return TRUE;
}

void VTx::VmxOff(ULONG dwCore) {
    UINT64 GuestRSP; 	// Save a pointer to guest rsp for times that we want to return to previous guest stateS
    UINT64 GuestRIP; 	// Save a pointer to guest rip for times that we want to return to previous guest state
    UINT64 GuestCr3;
    UINT64 ExitInstructionLength;


    // Initialize the variables
    ExitInstructionLength = 0;
    GuestRIP = 0;
    GuestRSP = 0;

    /*
    According to SimpleVisor :
        Our callback routine may have interrupted an arbitrary user process,
        and therefore not a thread running with a system-wide page directory.
        Therefore if we return back to the original caller after turning off
        VMX, it will keep our current "host" CR3 value which we set on entry
        to the PML4 of the SYSTEM process. We want to return back with the
        correct value of the "guest" CR3, so that the currently executing
        process continues to run with its expected address space mappings.
    */

    __vmx_vmread(GUEST_CR3, &GuestCr3);
    __writecr3(GuestCr3);

    // Read guest rsp and rip
    __vmx_vmread(GUEST_RIP, &GuestRIP);
    __vmx_vmread(GUEST_RSP, &GuestRSP);

    // Read instruction length
    __vmx_vmread(VM_EXIT_INSTRUCTION_LEN, &ExitInstructionLength);
    GuestRIP += ExitInstructionLength;

    // Set the previous register states
    PVM_STATE pState = &vmm::vGuestStates[dwCore];
    pState->VmxoffState.IsVmxoffExecuted = true;
    vmm::vGuestStates[dwCore].VmxoffState.GuestRip = GuestRIP;
    vmm::vGuestStates[dwCore].VmxoffState.GuestRsp = GuestRSP;
    // Execute Vmxoff
    __vmx_off();

    //CPU::SetGdt(&pState->originalGdt.Limit);
    //CPU::SetIdt(&pState->originalIdt.Limit);

    vmm::ulProcessorMask &= ~(1 << dwCore);
}

void VTx::Vmptrst()
{
    DbgMsg("[VMX] VMPTRST called...");

    PHYSICAL_ADDRESS vmcspa;
    vmcspa.QuadPart = 0;
    __vmx_vmptrst((unsigned __int64*)&vmcspa);

    DbgMsg("[VMX] VMPTRST %llx", vmcspa.QuadPart);
}

bool VTx::VmClear(PVM_STATE pState)
{
    // Clear the state of the VMCS to inactive
    int status = __vmx_vmclear(&pState->pVmcsRegion);

    DbgMsg("[VMX] VMCLEAR Status is : %d", status);
    if (status)
    {
        // Otherwise, terminate the VMX
        DbgMsg("[VMX] VMCLEAR failed with status %d", status);
        __vmx_off();
        pState->VmxoffState.IsVmxoffExecuted = true;
        return FALSE;
    }
    return TRUE;
}

bool VTx::VmPtrld(PVM_STATE pState)
{
    int status = __vmx_vmptrld(&pState->pVmcsRegion);
    if (status)
    {
        DbgMsg("[VMX] VMCS failed with status %d", status);
        return FALSE;
    }
    return TRUE;
}

bool VTx::AllocVmmStack(PVM_STATE pState) {
    UINT64 VMM_STACK_VA = (UINT64)cpp::kMalloc(VMM_STACK_SIZE, PAGE_READWRITE);
    pState->pVmmStack = VMM_STACK_VA;

    if (pState->pVmmStack == NULL)
    {
        DbgMsg("[VMX] Error in allocating VMM Stack!");
        return FALSE;
    }
    RtlZeroMemory((PVOID)pState->pVmmStack, VMM_STACK_SIZE);
    return TRUE;
}

bool VTx::AllocMsrBitmap(PVM_STATE pState) {
    pState->vaMsrBitmap = (UINT64)cpp::kMalloc(PAGE_SIZE, PAGE_READWRITE); // should be aligned
    if (pState->vaMsrBitmap == NULL)
    {
        DbgMsg("[VMX] Error in allocating MSRBitMap!");
        return FALSE;
    }
    RtlZeroMemory((PVOID)pState->vaMsrBitmap, PAGE_SIZE);
    pState->paMsrBitmap = (UINT64)Memory::VirtToPhy((PVOID)pState->vaMsrBitmap);

#ifdef FAKE_COUNTERS
    //VMEXIT on TSC read/write
    bitmap::SetBit((PVOID)pState->vaMsrBitmap, IA32_TIME_STAMP_COUNTER, 1);
    bitmap::SetBit((PVOID)pState->vaMsrBitmap, 0xc00 + IA32_TIME_STAMP_COUNTER, 1);
    //VMEXIT on MPERF/APERF read
    bitmap::SetBit((PVOID)pState->vaMsrBitmap, IA32_APERF, 1);
    bitmap::SetBit((PVOID)pState->vaMsrBitmap, IA32_MPERF, 1);
#endif
    // trap RDMSR(TSC) so it can be answered with the same TSC offset RDTSC
    // returns (otherwise the pair becomes a divergence probe). FEATURE_CONTROL
    // stays untrapped: with CPUID native passthrough, faking "VMX disabled"
    // would diverge from this machine's real firmware state.
    bitmap::SetBit((PVOID)pState->vaMsrBitmap, IA32_TIME_STAMP_COUNTER, 1);

    // Trap WRMSR(IA32_RTIT_CTL=0x570) for PT concealment: the value goes to
    // the VMCS GUEST_IA32_RTIT_CTL field (VM-entry loads it — guest PT
    // works), and the VM-exit "clear IA32_RTIT_CTL" control zeroes TraceEn
    // before our handler code runs (the hypervisor is never traced).
    //
    // MSR bitmap layout: 4 x 1KB regions, one bit per MSR:
    //   bits 0x0000-0x1FFF  read traps,  low MSRs  (0x00000000-0x00001FFF)
    //   bits 0x2000-0x3FFF  read traps,  high MSRs (0xC0000000-0xC0001FFF)
    //   bits 0x4000-0x5FFF  write traps, low MSRs
    //   bits 0x6000-0x7FFF  write traps, high MSRs
    // A write trap for low MSR 0x570 = bit 0x4000 + 0x570. (The old
    // `0xC00 + MSR` convention indexed the read-low region — wrong region,
    // and as a byte offset it would be wrong units too.)
    bitmap::SetBit((PVOID)pState->vaMsrBitmap, 0x4000 + 0x570, 1);

    // Probe capture net: trap reads of the VMX-detection MSR set —
    // IA32_FEATURE_CONTROL (0x3A) and the VMX capability range
    // (0x480-0x48B). Legitimate traffic is near zero (nothing reads these
    // on a Hyper-V-off machine), so any exit here is definitionally a
    // virtualization probe — logged via LogProbeExit and answered with
    // NATIVE values (passthrough, no lying: the machine's real state
    // already says "VT-x in BIOS, no hypervisor"). Write traps on 0x3A
    // catch tamper attempts (native answer: #GP — locked MSR — which
    // HandleWRMSR already injects).
    bitmap::SetBit((PVOID)pState->vaMsrBitmap, 0x3A, 1);
    for (ULONG msrIdx = 0x480; msrIdx <= 0x48B; msrIdx++) {
        bitmap::SetBit((PVOID)pState->vaMsrBitmap, msrIdx, 1);
    }
    bitmap::SetBit((PVOID)pState->vaMsrBitmap, 0x4000 + 0x3A, 1);
    VIRTUALIZER_FISH_WHITE_END

        return TRUE;
}

bool VTx::AllocMsrState(PVM_STATE pState)
{
    pState->pMsrGuestExitState = (PMSR_STATE)cpp::kMalloc(PAGE_SIZE * 2, PAGE_READWRITE);
    if (pState->pMsrGuestExitState == NULL)
    {
        DbgMsg("[VMX] Error in allocating MSRState!");
        return FALSE;
    }
    RtlZeroMemory((PVOID)pState->pMsrGuestExitState, PAGE_SIZE * 2);

    pState->pMsrGuestEntryState = (PMSR_STATE)cpp::kMalloc(PAGE_SIZE * 2, PAGE_READWRITE);
    if (pState->pMsrGuestEntryState == NULL)
    {
        DbgMsg("[VMX] Error in allocating MSRState!");
        return FALSE;
    }
    RtlZeroMemory((PVOID)pState->pMsrGuestEntryState, PAGE_SIZE * 2);

    pState->pMsrHostState = (PMSR_STATE)cpp::kMalloc(PAGE_SIZE * 2, PAGE_READWRITE);
    if (pState->pMsrHostState == NULL)
    {
        DbgMsg("[VMX] Error in allocating MSRState!");
        return FALSE;
    }
    RtlZeroMemory((PVOID)pState->pMsrHostState, PAGE_SIZE * 2);

    return TRUE;
}

bool VTx::AllocIOBitmap(PVM_STATE pState)
{
    pState->vaIOBitmapA = cpp::kMalloc(PAGE_SIZE, PAGE_READWRITE); // should be aligned
    if (pState->vaIOBitmapA == NULL)
    {
        DbgMsg("[VMX] Error in allocating IOBitMap!");
        return FALSE;
    }
    RtlZeroMemory((PVOID)pState->vaIOBitmapA, PAGE_SIZE);
    pState->paIOBitmapA = (UINT64)Memory::VirtToPhy((PVOID)pState->vaIOBitmapA);

#ifdef FAKE_COUNTERS
    //VMEXIT on RTC and 8253 timer read
    bitmap::SetBit(pState->vaIOBitmapA, IO_TIMER1_PORT, TRUE);
    bitmap::SetBit(pState->vaIOBitmapA, IO_RTC, TRUE);
#endif

    pState->vaIOBitmapB = cpp::kMalloc(PAGE_SIZE, PAGE_READWRITE); // should be aligned
    if (pState->vaIOBitmapB == NULL)
    {
        DbgMsg("[VMX] Error in allocating IOBitMap!");
        return FALSE;
    }
    RtlZeroMemory((PVOID)pState->vaIOBitmapB, PAGE_SIZE);
    pState->paIOBitmapB = (UINT64)Memory::VirtToPhy((PVOID)pState->vaIOBitmapB);

    return TRUE;
}

void VTx::VmxLaunch(PVOID GuestStack)
{
    ULONG ulProcessor = CPU::GetCPUIndex();
    DbgMsg("[VMX] Launching VM for processor: 0x%x", ulProcessor);
    PVM_STATE pState = &vmm::vGuestStates[ulProcessor];

    if (!VmxOn(&pState->pVmxonRegion))
    {
        DbgMsg("[VMX] Error: VMXON failed!");
        return;
    }

    //
    // Clear the VMCS State
    //

    if (!VmClear(pState)) {
        goto _error;
    }

    //
    // Load VMCS (Set the Current VMCS)
    //
    if (!VmPtrld(pState)) {
        goto _error;
    }

    if (!VmcsSetup(pState, GuestStack)) {
        goto _error;
    }

    DbgMsg("[VMX] Calling VMLAUNCH...");
    VmxSaveAndLaunch(pState->pRetContext);
    lastReadTSC = __rdtsc();

    //
    // VMLAUNCH will return here if a breaking VMEXIT case occurs
    //
    if (CPU::IsVmxEnabled() && !pState->VmxoffState.IsVmxoffExecuted) {
        //There was an error launching VM
        ULONG64 ErrorCode = 0;
        __vmx_vmread(VM_INSTRUCTION_ERROR, &ErrorCode);
        DbgMsg("[VMX] VMRESUME Error : 0x%llx", ErrorCode);

        __vmx_off();
        pState->VmxoffState.IsVmxoffExecuted = true;

        DebugBreak();
    }

    return;

_error:
    DbgMsg("[VMX] There was an error starting the VM on logical processor: 0x%x", ulProcessor);
}

bool VTx::GetSegmentDescriptor(PSEG_SELECTOR SegmentSelector, USHORT Selector, PUCHAR GdtBase)
{
    PSEG_DESCRIPTOR SegDesc;

    if (!SegmentSelector)
        return FALSE;

    if (Selector & 0x4) {
        return FALSE;
    }

    SegDesc = (PSEG_DESCRIPTOR)((PUCHAR)GdtBase + (Selector & ~0x7));

    SegmentSelector->SEL = Selector;
    SegmentSelector->BASE = SegDesc->BASE0 | SegDesc->BASE1 << 16 | SegDesc->BASE2 << 24;
    SegmentSelector->LIMIT = SegDesc->LIMIT0 | (SegDesc->LIMIT1ATTR1 & 0xf) << 16;
    SegmentSelector->ATTRIBUTES.UCHARs = SegDesc->ATTR0 | (SegDesc->LIMIT1ATTR1 & 0xf0) << 4;

    if (!(SegDesc->ATTR0 & 0x10)) { // LA_ACCESSED
        ULONG64 tmp;
        // this is a TSS or callgate etc, save the base high part
        tmp = (*(PULONG64)((PUCHAR)SegDesc + 8));
        SegmentSelector->BASE = (SegmentSelector->BASE & 0xffffffff) | (tmp << 32);
    }

    if (SegmentSelector->ATTRIBUTES.Fields.G) {
        // 4096-bit granularity is enabled for this segment, scale the limit
        SegmentSelector->LIMIT = (SegmentSelector->LIMIT << 12) + 0xfff;
    }

    return TRUE;
}

void VTx::FillGuestSelectorData(PVOID GdtBase, ULONG SegmentRegister, USHORT Selector)
{
    SEG_SELECTOR SegmentSelector = { 0 };
    ULONG AccessRights;

    GetSegmentDescriptor(&SegmentSelector, Selector, (PUCHAR)GdtBase);
    AccessRights = ((PUCHAR)&SegmentSelector.ATTRIBUTES)[0] + (((PUCHAR)&SegmentSelector.ATTRIBUTES)[1] << 12);

    if (!Selector)
        AccessRights |= 0x10000;

    __vmx_vmwrite(GUEST_ES_SELECTOR + SegmentRegister * 2, Selector);
    __vmx_vmwrite(GUEST_ES_LIMIT + SegmentRegister * 2, SegmentSelector.LIMIT);
    __vmx_vmwrite(GUEST_ES_AR_BYTES + SegmentRegister * 2, AccessRights);
    __vmx_vmwrite(GUEST_ES_BASE + SegmentRegister * 2, SegmentSelector.BASE);

}

NTSTATUS VTx::VirtualizeSystem()
{
    if (!Init())
        return STATUS_UNSUCCESSFUL;

    PROCESSOR_RUN_INFO procInfo;
    procInfo.Flags = ~0ull;
    procInfo.bHighIrql = FALSE;

    auto startingTSCRate = CPU::GetTSCRate();
    DbgMsg("[VMX] Starting with TSC rate: 0x%llx", startingTSCRate);

    vmm::hostCR3.Flags = __readcr3();

#ifdef PROPRIETARY_PAGE_TABLES
    PVOID pPML4 = paging::CopyPML4Mapping();
    vmm::hostCR3.AddressOfPageDirectory = Memory::VirtToPhy(pPML4) >> 12;

    vmm::pIdentityMap = identity::MapIdentityUntracked(vmm::hostCR3);
    DbgMsg("[VMM] Mapped vmx host identity mapping");
#endif
    KeIpiGenericCall((PKIPI_BROADCAST_WORKER)VTx::AsmVmxSaveState, 0);

    auto startingTSCRate1 = CPU::GetTSCRate();
    DbgMsg("[VMX] Post start TSC rate: 0x%llx", startingTSCRate1);

    return STATUS_SUCCESS;
}

NTSTATUS VTx::DevirtualizeSystem()
{
    if (!CPU::IsHypervOn(vmcall::GetCommunicationKey())) {
        DbgMsg("[VMX] Hypervisor is not active, cannot devirtualize!");
        return STATUS_UNSUCCESSFUL;
    }

    bVmxInit = false;
    PROCESSOR_RUN_INFO procInfo;
    procInfo.Flags = ~0ull;
    procInfo.bHighIrql = FALSE;
    NTSTATUS ntStatus = CPU::RunOnAllCPUs(CPU::VmxVMCALL, procInfo, vmcall::VMCALL_VMXOFF, 0, 0, 0);

    return ntStatus;
}

bool VTx::VmcsSetup(PVM_STATE pState, PVOID GuestStack)
{
    ULONG64      GdtBase = 0;
    SEG_SELECTOR SegmentSelector = { 0 };
    ULONG        CpuBasedVmExecControls;
    ULONG        SecondaryProcBasedVmExecControls;
    DWORD64 dwCore = CPU::GetCPUIndex();
    EPT_STATE* pEptState = &vmm::vGuestStates[dwCore].eptState;

    __vmx_vmwrite(HOST_ES_SELECTOR, CPU::GetEs() & 0xF8);
    __vmx_vmwrite(HOST_CS_SELECTOR, CPU::GetCs() & 0xF8);
    __vmx_vmwrite(HOST_SS_SELECTOR, CPU::GetSs() & 0xF8);
    __vmx_vmwrite(HOST_DS_SELECTOR, CPU::GetDs() & 0xF8);
    __vmx_vmwrite(HOST_FS_SELECTOR, CPU::GetFs() & 0xF8);
    __vmx_vmwrite(HOST_GS_SELECTOR, CPU::GetGs() & 0xF8);
    __vmx_vmwrite(HOST_TR_SELECTOR, CPU::GetTr() & 0xF8);

    // Setting the link pointer to the required value for 4KB VMCS.
    __vmx_vmwrite(VMCS_LINK_POINTER, ~0ULL);

    __vmx_vmwrite(GUEST_IA32_DEBUGCTL, __readmsr(MSR_IA32_DEBUGCTL) & 0xFFFFFFFF);
    __vmx_vmwrite(GUEST_IA32_DEBUGCTL_HIGH, __readmsr(MSR_IA32_DEBUGCTL) >> 32);

    /* Time-stamp counter control: TSC_OFFSET starts at zero; the exit
    epilogue's offset compensation refreshes it per concealed exit
    (CPUID / MSR R/W / VMCALL) so guest RDTSC/RDTSCP run exit-free at
    native speed with hardware applying the accumulated offset */
    __vmx_vmwrite(TSC_OFFSET, 0);
    __vmx_vmwrite(TSC_MULTIPLIER, 1.0f);
    /* No exceptions intercepted (#DB etc. deliver natively - VMAware's
    exception-latency ratio checks require it). Written explicitly rather
    than relying on the zero-initialized VMCS region. */
    __vmx_vmwrite(EXCEPTION_BITMAP, 0);
    __vmx_vmwrite(GUEST_PREEMPTION_TIMER_VALUE, MAXINT32);

    __vmx_vmwrite(PAGE_FAULT_ERROR_CODE_MASK, 0);
    __vmx_vmwrite(PAGE_FAULT_ERROR_CODE_MATCH, 0);

    //Load-Store MSRS at VMEXIT-VMENTRY
    __vmx_vmwrite(VM_EXIT_MSR_STORE_COUNT, VMX_SAVE_MSRS);
    __vmx_vmwrite(VM_EXIT_MSR_LOAD_COUNT, VMX_LOAD_MSRS);
    __vmx_vmwrite(VM_ENTRY_MSR_LOAD_COUNT, 0);

    __vmx_vmwrite(VM_EXIT_MSR_STORE_ADDR, Memory::VirtToPhy(pState->pMsrGuestExitState));
    __vmx_vmwrite(VM_EXIT_MSR_LOAD_ADDR, Memory::VirtToPhy(pState->pMsrHostState));
    __vmx_vmwrite(VM_ENTRY_MSR_LOAD_ADDR, Memory::VirtToPhy(pState->pMsrGuestEntryState));

    __vmx_vmwrite(VM_ENTRY_INTR_INFO_FIELD, 0);

    GdtBase = CPU::GetGdtBase();

    FillGuestSelectorData((PVOID)GdtBase, ES, CPU::GetEs());
    FillGuestSelectorData((PVOID)GdtBase, CS, CPU::GetCs());
    FillGuestSelectorData((PVOID)GdtBase, SS, CPU::GetSs());
    FillGuestSelectorData((PVOID)GdtBase, DS, CPU::GetDs());
    FillGuestSelectorData((PVOID)GdtBase, FS, CPU::GetFs());
    FillGuestSelectorData((PVOID)GdtBase, GS, CPU::GetGs());
    FillGuestSelectorData((PVOID)GdtBase, LDTR, CPU::GetLdtr());
    FillGuestSelectorData((PVOID)GdtBase, TR, CPU::GetTr());

    __vmx_vmwrite(GUEST_FS_BASE, __readmsr(MSR_FS_BASE));
    __vmx_vmwrite(GUEST_GS_BASE, __readmsr(MSR_GS_BASE));

    CpuBasedVmExecControls = CPU::AdjustControls(CPU_BASED_ACTIVATE_SECONDARY_CONTROLS
#ifdef FAKE_COUNTERS
        | CPU_BASED_ACTIVATE_IO_BITMAP
        | CPU_BASED_RDTSC_EXITING
#endif
        // TSC offsetting hides VM-exit duration from guest RDTSC; the MSR
        // bitmap is on solely to keep RDMSR(TSC) coherent with RDTSC
        | CPU_BASED_ACTIVATE_MSR_BITMAP
#ifndef FAKE_COUNTERS
        | CPU_BASED_USE_TSC_OFFSETING
#endif
        // TRUE MSRs: lets CR3-load/store exiting stay OFF (legacy MSRs
        // force both to 1 -> exit on every context switch -> the r28
        // storm). Guest CR3 writes stay architecturally correct with VPID
        // (hardware flushes VPID-tagged guest translations; with PCID,
        // Windows' own no-flush bits compose the same as bare metal).
        , VmxCtlMsr(MSR_IA32_VMX_PROCBASED_CTLS, MSR_IA32_VMX_TRUE_PROCBASED_CTLS));

    /*
    When exiting if the guest sets cr3 to an invalid value
    After the vm resumes execution a triple fault will be issued (unless VPID is used).
    Check out https://www.unknowncheats.me/forum/anti-cheat-bypass/572387-cr3-trashing.html.
    Working for VMWare Workstation 17.0.1 build-21139696
    */

    //CpuBasedVmExecControls &= ~CPU_BASED_CR3_LOAD_EXITING;
    //CpuBasedVmExecControls &= ~CPU_BASED_CR3_STORE_EXITING;

    __vmx_vmwrite(CPU_BASED_VM_EXEC_CONTROL, CpuBasedVmExecControls);

    SecondaryProcBasedVmExecControls = CPU::AdjustControls(
        CPU_BASED_CTL2_RDTSCP
        | CPU_BASED_CTL2_ENABLE_EPT
        | CPU_BASED_CTL2_ENABLE_INVPCID
        | CPU_BASED_CTL2_ENABLE_XSAVE_XRSTORS
        | CPU_BASED_CTL2_ENABLE_VPID
        // PT: suppress virtualization-indicating packets while guest runs
        | CPU_BASED_CTL2_CONCEAL_VMX_FROM_PT
        , MSR_IA32_VMX_PROCBASED_CTLS2);

    __vmx_vmwrite(SECONDARY_VM_EXEC_CONTROL, SecondaryProcBasedVmExecControls);

    __vmx_vmwrite(PIN_BASED_VM_EXEC_CONTROL, CPU::AdjustControls(
        PIN_BASED_VM_EXECUTION_CONTROLS_NMI_EXITING  // NMI exiting for
        // timing measurement core stalling: NMIs are rare in normal
        // operation (zero perf impact), but let us stall other cores
        // during CPUID timing measurements by delivering NMIs that our
        // exit handler swallows while g_timingStall is set
        , VmxCtlMsr(MSR_IA32_VMX_PINBASED_CTLS, MSR_IA32_VMX_TRUE_PINBASED_CTLS)));
    __vmx_vmwrite(VM_EXIT_CONTROLS, CPU::AdjustControls(
        VM_EXIT_IA32E_MODE
        // save guest IA32_DEBUGCTL on exit / load HOST_IA32_DEBUGCTL (=0):
        // the LBR stack must never record host-mode branches (guest can
        // read them - UC 782008 Nov 2026 leak class)
        | VM_EXIT_SAVE_DEBUG_CONTROLS
        // PT: clear TraceEn before the handler runs (root never traced),
        // and no PIP packet on the exit itself
        | VM_EXIT_CLEAR_IA32_RTIT_CTL
        | VM_EXIT_CONCEAL_VMX_FROM_PT
        , VmxCtlMsr(MSR_IA32_VMX_EXIT_CTLS, MSR_IA32_VMX_TRUE_EXIT_CTLS)));
    __vmx_vmwrite(VM_ENTRY_CONTROLS, CPU::AdjustControls(
        VM_ENTRY_IA32E_MODE
        // restore the guest's saved IA32_DEBUGCTL on entry so its own LBR
        // enable survives our exits bit-for-bit (hvdetecc vm.lbrSuppressed)
        | VM_ENTRY_LOAD_DEBUG_CONTROLS
        // PT: reload the guest's RTIT_CTL on resume (its tracing works
        // normally), and no PIP packet on the entry itself
        | VM_ENTRY_LOAD_IA32_RTIT_CTL
        | VM_ENTRY_CONCEAL_VMX_FROM_PT
        , VmxCtlMsr(MSR_IA32_VMX_ENTRY_CTLS, MSR_IA32_VMX_TRUE_ENTRY_CTLS)));
    __vmx_vmwrite(HOST_IA32_DEBUGCTL, 0);
    __vmx_vmwrite(HOST_IA32_DEBUGCTL_HIGH, 0);
    // guest PT state starts clean; the WRMSR(0x570) trap keeps this field
    // current so VM-entry always restores exactly what the guest wrote
    __vmx_vmwrite(GUEST_IA32_RTIT_CTL, 0);
    __vmx_vmwrite(GUEST_IA32_RTIT_CTL_HIGH, 0);

    // Verify the PT concealment bits survived AdjustControls (unsupported
    // bits are silently masked). Without clear-on-exit + load-on-entry,
    // root-mode code would be traced into the guest's ToPA buffer.
    {
        size_t exitCtl = 0, entryCtl = 0;
        __vmx_vmread(VM_EXIT_CONTROLS, &exitCtl);
        __vmx_vmread(VM_ENTRY_CONTROLS, &entryCtl);
        bool bPtOk = (exitCtl & VM_EXIT_CLEAR_IA32_RTIT_CTL)
            && (entryCtl & VM_ENTRY_LOAD_IA32_RTIT_CTL);
        DbgMsg("[VMX] Intel PT concealment: %s", bPtOk
            ? "active (clear-on-exit + load-on-entry)"
            : "NOT SUPPORTED by this CPU - root code is PT-visible");
    }

    __vmx_vmwrite(CR3_TARGET_COUNT, 0);
    __vmx_vmwrite(CR3_TARGET_VALUE0, 0);
    __vmx_vmwrite(CR3_TARGET_VALUE1, 0);
    __vmx_vmwrite(CR3_TARGET_VALUE2, 0);
    __vmx_vmwrite(CR3_TARGET_VALUE3, 0);

    __vmx_vmwrite(CR0_GUEST_HOST_MASK, 0);
    //__vmx_vmwrite(CR0_GUEST_HOST_MASK, CPU::bCETSupported ? BIT(16) /*Write-protect*/ : 0);
    __vmx_vmwrite(CR4_GUEST_HOST_MASK, 0);

    __vmx_vmwrite(CR0_READ_SHADOW, __readcr0());

    // CR4.VMXE (bit 13) concealment via guest/host mask + read shadow
    // (both Sol audits: clearing the bit in GUEST_CR4 violates the VMX
    // fixed-bit conformance for the guest field - the register itself
    // must keep it set; the MASK is the architectural mechanism for
    // "real register keeps the bit, guest reads must not see it"):
    //   - reads: masked bits come from the READ SHADOW -> VMXE reads 0
    //     (a clean machine, no VT-x in use)
    //   - writes: masked bits are NEVER modified by guest MOV-to-CR4;
    //     a write that would change the SHADOW bit exits to HandleCR,
    //     whose existing policy (GUEST_CR4 = value|VMXE, shadow = value)
    //     keeps both views consistent. Windows' own CR4 writes carry
    //     its cached view (bit 0, shadow 0) -> no exit, zero overhead.
    __vmx_vmwrite(CR4_GUEST_HOST_MASK, 1ULL << 13);
    __vmx_vmwrite(CR4_READ_SHADOW, __readcr4() & ~(1ULL << 13));

    __vmx_vmwrite(GUEST_CR0, __readcr0());
    __vmx_vmwrite(GUEST_CR3, __readcr3());
    __vmx_vmwrite(GUEST_CR4, __readcr4());

    __vmx_vmwrite(GUEST_DR7, 0x400);

    __vmx_vmwrite(HOST_CR0, __readcr0());
    __vmx_vmwrite(HOST_CR4, __readcr4());

    /*
    Because we may be executing in an arbitrary user-mode, process as part
    of the DPC interrupt we execute in We have to save Cr3, for HOST_CR3
    */
#ifdef PROPRIETARY_PAGE_TABLES
    __vmx_vmwrite(HOST_CR3, vmm::hostCR3.Flags);
#else
    __vmx_vmwrite(HOST_CR3, __readcr3());
#endif

    __vmx_vmwrite(GUEST_GDTR_BASE, CPU::GetGdtBase());
    __vmx_vmwrite(GUEST_IDTR_BASE, CPU::GetIdtBase());
    __vmx_vmwrite(GUEST_GDTR_LIMIT, CPU::GetGdtLimit());
    __vmx_vmwrite(GUEST_IDTR_LIMIT, CPU::GetIdtLimit());

    __vmx_vmwrite(GUEST_RFLAGS, CPU::GetRflags());

    __vmx_vmwrite(GUEST_SYSENTER_CS, __readmsr(MSR_IA32_SYSENTER_CS));
    __vmx_vmwrite(GUEST_SYSENTER_EIP, __readmsr(MSR_IA32_SYSENTER_EIP));
    __vmx_vmwrite(GUEST_SYSENTER_ESP, __readmsr(MSR_IA32_SYSENTER_ESP));

    GetSegmentDescriptor(&SegmentSelector, CPU::GetTr(), (PUCHAR)CPU::GetGdtBase());
#ifdef PROPRIETARY_GDT
    RtlCopyMemory(&pState->hostTss, (PVOID)SegmentSelector.BASE, sizeof(pState->hostTss));
#endif
    __vmx_vmwrite(HOST_TR_BASE, SegmentSelector.BASE);

    __vmx_vmwrite(HOST_FS_BASE, __readmsr(MSR_FS_BASE));
    __vmx_vmwrite(HOST_GS_BASE, __readmsr(MSR_GS_BASE));

#ifdef PROPRIETARY_GDT
    RtlCopyMemory(pState->hostGdt, (PVOID)CPU::GetGdtBase(), PAGE_SIZE);
    const auto trIndex = SEGMENT_SELECTOR{ CPU::GetTr() }.Index;
    segment_descriptor_addr_t tss{ &pState->hostTss };
    pState->hostGdt[trIndex].BaseAddressUpper = tss.upper;
    pState->hostGdt[trIndex].BaseAddressHigh = tss.high;
    pState->hostGdt[trIndex].BaseAddressMiddle = tss.middle;
    pState->hostGdt[trIndex].BaseAddressLow = tss.low;
    __vmx_vmwrite(HOST_GDTR_BASE, (size_t)pState->hostGdt);
#else
    __vmx_vmwrite(HOST_GDTR_BASE, CPU::GetGdtBase());
#endif

#ifdef PROPRIETARY_IDT
    //Setup custom NMI handler
    pState->idt.setup();
    SetupIDTVm(pState->idt);
    pState->idt.setup_entry(EXCEPTION_VECTOR_NMI, true, __nmi_handler_vm);
    pState->idt.setup_entry(EXCEPTION_VECTOR_GENERAL_PROTECTION_FAULT, true, __gp_handler_vm);
    pState->idt.setup_entry(EXCEPTION_VECTOR_PAGE_FAULT, true, __pf_handler_vm);
    pState->idt.setup_entry(EXCEPTION_VECTOR_DIVIDE_ERROR, true, __de_handler_vm);
    __vmx_vmwrite(HOST_IDTR_BASE, (size_t)pState->idt.get_address());
#else
    __vmx_vmwrite(HOST_IDTR_BASE, CPU::GetIdtBase());
#endif
    __vmx_vmwrite(HOST_IA32_SYSENTER_CS, __readmsr(MSR_IA32_SYSENTER_CS));
    __vmx_vmwrite(HOST_IA32_SYSENTER_EIP, __readmsr(MSR_IA32_SYSENTER_EIP));
    __vmx_vmwrite(HOST_IA32_SYSENTER_ESP, __readmsr(MSR_IA32_SYSENTER_ESP));

    // Set MSR Bitmaps
    __vmx_vmwrite(MSR_BITMAP, pState->paMsrBitmap);
    __vmx_vmwrite(IO_BITMAP_A, pState->paIOBitmapA);
    __vmx_vmwrite(IO_BITMAP_B, pState->paIOBitmapB);

    // Set up EPT
    __vmx_vmwrite(EPT_POINTER_LOW, pEptState->EptPointer.Flags);

    __vmx_vmwrite(VIRTUAL_PROCESSOR_ID, CPU::GetCPUIndex() + 1);

    // setup guest rsp
    __vmx_vmwrite(GUEST_RSP, (ULONG64)GuestStack);

    // setup guest rip
    __vmx_vmwrite(GUEST_RIP, (ULONG64)AsmVmxRestoreState);

    __vmx_vmwrite(HOST_RSP, ((ULONG64)pState->pVmmStack + VMM_STACK_SIZE - 1));
    __vmx_vmwrite(HOST_RIP, (ULONG64)VmExitWrapper);

    lastReadTSC = __rdtsc();
    lastReadAPERF = __readmsr(IA32_APERF);
    lastReadMPERF = __readmsr(IA32_MPERF);

    return TRUE;
}

//https://howtohypervise.blogspot.com/2019/01/a-common-missight-in-most-hypervisors.html
void InjectPendingExceptions() {
    DWORD dwCore = CPU::GetCPUIndex(true);
    RFLAGS rFlags = { 0 };
    IA32_DEBUGCTL_REGISTER dbgCtl = { 0 };
    __vmx_vmread(GUEST_RFLAGS, &rFlags.Flags);
    __vmx_vmread(GUEST_IA32_DEBUGCTL, &dbgCtl.Flags);
    //When BTF is active a trap exception is delivered only on branches
    if (rFlags.TrapFlag && !dbgCtl.Btf) {
        DR6 dr6 = { 0 };
        __vmx_vmread(GUEST_PENDING_DBG_EXCEPTIONS, &dr6.Flags);
        dr6.SingleInstruction = 1;

        VMX_INTERRUPTIBILITY_STATE vmxIntState = { 0 };
        // VMREAD stores 8 bytes; the Flags member is UINT32 — read to a
        // 64-bit local first, then narrow (field is 32-bit wide anyway).
        size_t intState = 0;
        __vmx_vmread(GUEST_INTERRUPTIBILITY_INFO, &intState);
        vmxIntState.Flags = (UINT32)intState;
        // MOV-SS shadow: semantically consumed when the exit's instruction
        // completed and RIP advanced - the #DB delivers at the next boundary
        // (= the new RIP), which is what the shadow was protecting. NMI/SMI
        // blocking are NOT ours to clear: they have independent lifecycle
        // (NMI until IRET, SMI until RSM) and blanket-clearing them breaks
        // double-NMI protection and SMM semantics (external review).
        vmxIntState.BlockingByMovSs = false;
        __vmx_vmwrite(GUEST_INTERRUPTIBILITY_INFO, vmxIntState.Flags);

        // SDM 26.3.1.5: pending-debug BS (bit 14) set together with the RTM
        // bits (bit 16) is INVALID guest state on VM-entry - an infinite
        // entry-failure loop. The hardware can leave RTM set in this field
        // (RTM abort); arming BS on top of it would wedge every VMRESUME.
        dr6.Flags &= ~0x10000ull;
        __vmx_vmwrite(GUEST_PENDING_DBG_EXCEPTIONS, dr6.Flags);
    }
}

// TSC concealment consume (audit FV04): ONE helper used by RDTSC,
// RDTSCP and RDMSR(0x10) - return the target once, clear the armed flag
// AND the exit control bit together, so no consumer leaves the trap
// half-armed for the next reader.
__forceinline static UINT64 ConsumeTscConceal(PVM_STATE pState)
{
    UINT64 tsc = pState->bTscConcealArmed ? pState->tscConcealTarget : __rdtsc();
    pState->bTscConcealArmed = false;

    ULONG64 pb = 0;
    __vmx_vmread(CPU_BASED_VM_EXEC_CONTROL, &pb);
    if (pb & CPU_BASED_RDTSC_EXITING)
        __vmx_vmwrite(CPU_BASED_VM_EXEC_CONTROL, pb & ~CPU_BASED_RDTSC_EXITING);
    return tsc;
}

void VTx::VmExitHandler(PREGS pContext)
{
    DWORD32 dwCore = CPU::GetCPUIndex(true);

    PVM_STATE pState = &vmm::vGuestStates[dwCore];
    // FG03: the FAKE_COUNTERS preamble previously referenced pState
    // BEFORE its declaration (dead config, but it must compile)
#ifdef FAKE_COUNTERS
    DWORD64 firstTSC = __rdtsc();
    INT64 TSCOffset = firstTSC - pState->lastTSC - VM_TRANSITION_CYCLES;
#endif
    pState->bVmxRoot = TRUE;
    pState->bIncRip = TRUE;
    pState->pContext = pContext;
#ifndef FAKE_COUNTERS
    pState->tscExitStart = __rdtsc();
#endif

    // VMREAD always writes 8 bytes (natural-width result, zero-extended).
    // Reading into 32-bit locals through casts overwrites the 4 adjacent
    // stack bytes on every exit — a landmine that any code edit can move
    // onto a live variable. All vmread destinations must be 64-bit.
    size_t rawExitReason = 0;
    __vmx_vmread(VM_EXIT_REASON, &rawExitReason);
    ULONG ExitReason = (ULONG)(rawExitReason & 0xffff);

    size_t ExitQualification = 0;
    __vmx_vmread(EXIT_QUALIFICATION, &ExitQualification);

    size_t guestRIP;
    __vmx_vmread(GUEST_RIP, &guestRIP);

#ifndef FAKE_COUNTERS
    // crash forensics ring: last 8 exits, lands in MEMORY.DMP via VM_STATE.
    // Records the RAW reason: bit 31 = VM-entry failure (see below).
    {
        const ULONG slot = (ULONG)(InterlockedIncrement(&pState->dbgExitRingIdx) & 7);
        pState->dbgExitRing[slot * 4 + 0] = rawExitReason;
        pState->dbgExitRing[slot * 4 + 1] = guestRIP;
        pState->dbgExitRing[slot * 4 + 2] = ExitQualification;
        pState->dbgExitRing[slot * 4 + 3] = pState->tscExitStart;
    }
    // exit profiling: cheap enough to keep unconditionally (two
    // increments + one counter write on a line that already runs)
    if (ExitReason < 64) {
        pState->dbgExitCounts[ExitReason]++;
        pState->dbgExitTotal++;
    }
    // source diagnostics
    if (ExitReason == 28 && (ExitQualification & 0x3F) < 0x3F) {
        pState->dbgCrQualLast = ExitQualification;
        pState->dbgCrTypeCounts[(ExitQualification >> 4) & 3]++;
    }
    else if (ExitReason == 48) {
        size_t gpa = 0;
        __vmx_vmread(GUEST_PHYSICAL_ADDRESS, &gpa);
        ULONG64 gfn = (ULONG64)(gpa >> 21);
        if (gfn == pState->dbgEptGfnLast)
            pState->dbgEptGfnCount++;
        else {
            pState->dbgEptGfnLast = gfn;
            pState->dbgEptGfnCount = 1;
        }
    }
#endif

    if ((rawExitReason & 0x80000000) || ExitReason == 33) {
        // VM-ENTRY FAILURE (SDM 26.7): guest-state checks failed - the guest
        // NEVER executed. Empirically this platform delivers reason 33
        // without bit 31 set, so both forms are treated as entry failures.
        // The old path dispatched this as a normal exit: 5k-cycle
        // diagnostic + RIP-advance + retry of the SAME invalid state,
        // ~500k iterations/sec with the guest never running again - the
        // 0x101 CLOCK_WATCHDOG crash class (dump ring: reason 0x21 looping
        // at a constant kernel RIP, ~5k cycles/iteration).
        // Recovery policy (per external review): do NOT mutate guest state
        // and do NOT retry - a retry of unchanged state loops forever and
        // speculative clears can drop real events (STI;HLT wakeups, NMIs,
        // deferred #DBs). Instead: snapshot every relevant VMCS field with
        // verified vmread status and fail fast - the dump then identifies
        // the exact failing guest-state check.
        {
            ULONG64 snap[12] = { 0 };
            snap[0] = rawExitReason;
            snap[1] = (ULONG64)guestRIP;
            snap[2] = (ULONG64)ExitQualification;
            __vmx_vmread(GUEST_RFLAGS, &snap[3]);
            __vmx_vmread(GUEST_IA32_DEBUGCTL, &snap[4]);
            __vmx_vmread(GUEST_PENDING_DBG_EXCEPTIONS, &snap[5]);
            __vmx_vmread(GUEST_INTERRUPTIBILITY_INFO, &snap[6]);
            __vmx_vmread(GUEST_ACTIVITY_STATE, &snap[7]);
            __vmx_vmread(VM_ENTRY_INTR_INFO_FIELD, &snap[8]);
            __vmx_vmread(VM_ENTRY_EXCEPTION_ERROR_CODE, &snap[9]);
            __vmx_vmread(VM_ENTRY_INSTRUCTION_LEN, &snap[10]);
            __vmx_vmread(GUEST_PENDING_DBG_EXCEPTIONS, &snap[11]);
            for (int i = 0; i < 12; i++)
                pState->dbgEntryFail[i] = snap[i];
        }
        KeBugCheckEx(0xE0E00001, (ULONG64)rawExitReason, (DWORD64)guestRIP,
            (DWORD64)(ULONG_PTR)pState, (ULONG64)ExitQualification);
    }
    pState->dwEntryFailureStreak = 0;

    InjectPendingExceptions();

#ifdef FAKE_COUNTERS
    bool bSetTSC = false;
#endif

    if (ExitReason != EXIT_REASON_CR_ACCESS
        && ExitReason != EXIT_REASON_EPT_VIOLATION)
        vmoperations::ExecuteOperations(pContext);
    if (!vmexit::OnVmexit(ExitReason, pContext)) {
        switch (ExitReason)
        {
            //
            // 25.1.2  Instructions That Cause VM Exits Unconditionally
            // The following instructions cause VM exits when they are executed in VMX non-root operation: CPUID, GETSEC,
            // INVD, and XSETBV. This is also true of instructions introduced with VMX, which include: INVEPT, INVVPID,
            // VMCALL, VMCLEAR, VMLAUNCH, VMPTRLD, VMPTRST, VMRESUME, VMXOFF, and VMXON.
            //
        case EXIT_REASON_TRIPLE_FAULT:
        {
            DebugBreak();
            Exceptions::ApHardReset();
            break;
        }
        case EXIT_REASON_VMXON:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_GENERAL_PROTECTION_FAULT); //GPF since we pretend VMX is not enabled in BIOS with the feature controls MSR.
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMXOFF:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMCLEAR:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMPTRLD:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMPTRST:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMREAD:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMRESUME:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMWRITE:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMLAUNCH:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_INVEPT:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_INVVPID:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_VMX_PREEMPTION_TIMER_EXPIRED:
        {
            __vmx_vmwrite(GUEST_PREEMPTION_TIMER_VALUE, MAXUINT64);
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_PENDING_VIRT_NMI:
        {
            Exceptions::InjectException(EXCEPTION_VECTOR_NMI);

            // turn off NMI window exiting since we handled the NMI...
            IA32_VMX_PROCBASED_CTLS_REGISTER procbased_ctls;
            __vmx_vmread(VMCS_CTRL_PROCESSOR_BASED_VM_EXECUTION_CONTROLS, &procbased_ctls.Flags);

            procbased_ctls.NmiWindowExiting = false;
            __vmx_vmwrite(VMCS_CTRL_PROCESSOR_BASED_VM_EXECUTION_CONTROLS, procbased_ctls.Flags);

            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_EXCEPTION_NMI:
        {
            IA32_VMX_PROCBASED_CTLS_REGISTER procbased_ctls;
            __vmx_vmread(VMCS_CTRL_PROCESSOR_BASED_VM_EXECUTION_CONTROLS, &procbased_ctls.Flags);

            procbased_ctls.NmiWindowExiting = false;
            __vmx_vmwrite(VMCS_CTRL_PROCESSOR_BASED_VM_EXECUTION_CONTROLS, procbased_ctls.Flags);

            // Timing measurement core stalling (2026-11-28): when
            // g_timingStall is set and we're NOT the trigger core, this
            // is our stall NMI. Spin until cleared (pausing this core's
            // guest, including any counter thread measuring cross-core
            // progress during CPUID exits), then swallow the NMI.
            if ((ExitQualification & 0x1000) && TimingStallNmi(dwCore)) {
                // NMI consumed by the timing stall: no injection, no RIP
                // change. The guest resumes where it was, with the
                // counter having barely advanced during the exit.
                pState->bIncRip = false;
                break;
            }
            // Real NMI: disable NMI window exiting and pass through
            pState->bIncRip = false;
            break;
        }
        case EXIT_REASON_CPUID:
        {
#ifdef LOG_CPUID
            vmLogInfo.info = pContext->rax;
            logging::SendLog(vmLogInfo);
#endif
            // probe capture: leaf/subleaf packed (leaf | subleaf << 32)
            LogProbeExit(pState, rawExitReason,
                (ULONG64)(DWORD)pContext->rax | ((ULONG64)(DWORD)pContext->rcx << 32));

            // Timing measurement detection: rapid CPUID exits from the
            // same code page indicate a cross-core timing check (VMAware
            // TIMER / EAC timing). When detected, NMIs are sent to all
            // other cores; their exit handlers spin until the measurement
            // ends, so the cross-core counter thread can't advance during
            // our exits (ratio drops to ~1.0 = native).
            TimingDetect(guestRIP, pState->tscExitStart, dwCore);

            VMExitHandlers::HandleCPUID(pContext);

            // TSC latency concealment moved to the exit epilogue's offset
            // compensation: no per-read faking, no RDTSC exits, no jumps

            //Avoid CPUID taking less than ~80 cycles to execute
#ifdef FAKE_COUNTERS
            pState->apparentTSC += random::NextHardware(0x10, 0x20);
#endif
            break;
        }
        case EXIT_REASON_VMCALL:
        {
            // VMAware-class probes measure a wrong-key VMCALL (-> #UD):
            // the exit round trip is hidden by the epilogue's offset
            // compensation (VMCALL is in the compensated reason set)
            if (!vmcall::ValidateCommunicationKey(pContext->rax)) {
                Exceptions::InjectException(EXCEPTION_VECTOR_UNDEFINED_OPCODE);
                pState->bIncRip = false;
                break;
            }

            pContext->rax = vmcall::HandleVmcall(pContext->rcx, pContext->rdx, pContext->r8, pContext->r9);
            break;
        }
        case EXIT_REASON_CR_ACCESS:
        {
            PMOV_CR_QUALIFICATION data = (PMOV_CR_QUALIFICATION)&ExitQualification;
            if (VMExitHandlers::HandleCR(pContext)) {
                Exceptions::InjectException(EXCEPTION_VECTOR_GENERAL_PROTECTION_FAULT);
                pState->bIncRip = false;
            }
            break;
        }
        case EXIT_REASON_RDTSC:
        {
#ifdef FAKE_COUNTERS
            bSetTSC = true;
#else
            // TSC concealment delivery: ConsumeTscConceal returns the
            // pre-computed bare-metal-consistent value, clears the armed
            // flag and the exit control together (audit FV04), so the
            // next RDTSC executes natively at full speed
            UINT64 tsc = ConsumeTscConceal(pState);
            pState->tscLastConcealed = tsc;
            pContext->rax = (DWORD)tsc;
            pContext->rdx = (DWORD)(tsc >> 32);
#endif
            break;
        }
        case EXIT_REASON_RDTSCP:
        {
            pContext->rcx = dwCore;
#ifdef FAKE_COUNTERS
            bSetTSC = true;
#else
            UINT64 tsc = ConsumeTscConceal(pState);
            pState->tscLastConcealed = tsc;
            pContext->rax = (DWORD)tsc;
            pContext->rdx = (DWORD)(tsc >> 32);
#endif
            break;
        }
        case EXIT_REASON_MSR_READ:
        {
            // probe capture: the MSR index (VMX-capability and
            // FEATURE_CONTROL reads are the hypervisor-detection set)
            LogProbeExit(pState, rawExitReason, pContext->rcx);

#ifdef FAKE_COUNTERS
            // FG03: this branch MUST come first - the one-shot concealment
            // path below calls ConsumeTscConceal, which clears
            // CPU_BASED_RDTSC_EXITING; in this configuration that bit is
            // meant to stay on permanently
            if (pContext->rcx == IA32_TIME_STAMP_COUNTER
                || pContext->rcx == IA32_APERF
                || pContext->rcx == IA32_MPERF)
            {
                bSetTSC = true;
                break;
            }
#endif
            if (pContext->rcx == IA32_TIME_STAMP_COUNTER) {
                // RDMSR(0x10) coherence under TSC offset compensation: the
                // raw MSR read bypasses TSC_OFFSET (only RDTSC/RDTSCP get
                // it), so answer with rawTSC + the live VMCS offset -
                // exactly what the guest's next RDTSC returns. The
                // monotonicity guard covers the sub-us cross-core offset
                // race window.
                MSR msr = { 0 };
                ULONG64 curOffset = 0;
                __vmx_vmread(TSC_OFFSET, &curOffset);
                msr.Content = (ULONG64)((LONG64)__rdtsc() + (LONG64)curOffset);
                if (msr.Content <= pState->tscLastConcealed)
                    msr.Content = pState->tscLastConcealed + 1;
                pState->tscLastConcealed = msr.Content;
                pContext->rax = msr.Low;
                pContext->rdx = msr.High;
                break;
            }

            // conceal the exit latency for the trapped VMX-detection MSRs:
            // an RDTSC pair bracketing RDMSR(0x3A / 0x480-0x48B) must
            // measure native RDMSR cost, not the exit round trip (the
            // same timing class as the CPUID concealment). FV04: arm
            // only AFTER the read succeeds - a faulted capability RDMSR
            // injects #GP without leaving a stale armed concealment.
            // HandleRDMSR is called exactly ONCE (a fault already
            // injects #GP; a second call would double-inject).
            {
                bool bFaulted = VMExitHandlers::HandleRDMSR(pContext) != FALSE;
                if (bFaulted) {
                    pState->bIncRip = false;   // #GP at the faulting RIP
                    break;
                }
                // (latency concealment for these trapped VMX-detection MSR
                // reads moved to the epilogue's offset compensation)
                break;   // handled natively, RIP advances
            }
        }
        case EXIT_REASON_MSR_WRITE:
        {
            LogProbeExit(pState, rawExitReason, pContext->rcx);

            // Intel PT concealment: WRMSR(IA32_RTIT_CTL=0x570) never executes
            // natively. The value is stored in the VMCS guest field; the
            // "load IA32_RTIT_CTL" VM-entry control applies it when the guest
            // resumes (so the guest's PT works — hvdetecc vm.ptSuppressed
            // passes), and the "clear IA32_RTIT_CTL" VM-exit control zeroes
            // TraceEn before any root code runs (the hypervisor is never
            // traced into the guest's ToPA buffer). No root WRMSR at all:
            // the "TraceEn=1 at VM-entry + load=1" entry-failure rule is
            // satisfied because the exit control cleared the live MSR first.
            // Bits 63:32 of RTIT_CTL are architecturally reserved — an
            // attempt to set them would fault natively, so inject #GP
            // instead of poisoning the VMCS field (a bad field value could
            // fail VM-entry).
            if (pContext->rcx == 0x570) {
                MSR writeVal = { 0 };
                writeVal.Low = (DWORD)pContext->rax;
                writeVal.High = (DWORD)pContext->rdx;
                if (writeVal.High != 0) {
                    Exceptions::InjectException(EXCEPTION_VECTOR_GENERAL_PROTECTION_FAULT);
                    pState->bIncRip = false;
                    break;
                }
                __vmx_vmwrite(GUEST_IA32_RTIT_CTL, writeVal.Content);
                pState->ptGuestRtitCtl = writeVal.Content;
                pState->bPtGuestActive = (writeVal.Content & 1) != 0;
                break; // RIP advances — the write "succeeds" from the guest's view
            }
            if (VMExitHandlers::HandleWRMSR(pContext)) {
                pState->bIncRip = false;
            }
            break;
        }
        case EXIT_REASON_XSETBV:
        {
            if (VMExitHandlers::HandleXSetBv(pContext)) {
                Exceptions::InjectException(EXCEPTION_VECTOR_GENERAL_PROTECTION_FAULT);
                pState->bIncRip = false;
            }
            break;
        }
        case EXIT_REASON_EPT_VIOLATION:
        {
            size_t GuestPhysicalAddr = 0;
            __vmx_vmread(GUEST_PHYSICAL_ADDRESS, &GuestPhysicalAddr);
            pState->bIncRip = EPT::HandleEptViolation(ExitQualification, GuestPhysicalAddr);
            break;
        }
        case EXIT_REASON_EPT_MISCONFIG:
        {
            size_t GuestPhysicalAddr = 0;
            __vmx_vmread(GUEST_PHYSICAL_ADDRESS, &GuestPhysicalAddr);

            DebugBreak();

            Exceptions::InjectException(EXCEPTION_VECTOR_GENERAL_PROTECTION_FAULT, MAXDWORD32);
            pState->bIncRip = false;

            __vmx_vmwrite(GUEST_RIP, (ULONG64)KeBugCheckEx);
            break;
        }
        case EXIT_REASON_INVALID_GUEST_STATE:
        {
            Checks::CheckGuestVmcsFieldsForVmEntry();
            break;
        }
        case EXIT_REASON_INVPCID:
        {
            pState->bIncRip = VMExitHandlers::HandleInvpcid(pContext);
            break;
        }
        case EXIT_REASON_INVD:
        {
            __wbinvd();
            pState->bIncRip = true;
            break;
        }
        default:
        {
            DebugBreak();
            break;
        }
        }
    }

    //if (vmm::IsTimeoutExpired()) {
    //    pContext->rcx = vmm::tscDeltaTimeout;
    //    pContext->rdx = vmm::vGuestStates[dwCore].lastCr3Tsc;
    //    pContext->r8 = (__rdtsc() - vmm::vGuestStates[dwCore].lastCr3Tsc);
    //    Exceptions::InjectException(EXCEPTION_VECTOR_PAGE_FAULT, MAXULONG32);
    //}

    if (!pState->VmxoffState.IsVmxoffExecuted) {
        if (pState->bIncRip) {
            guestRIP = MoveRip();
        }

#ifdef FAKE_COUNTERS
        TSCOffset = TSCOffset > 0 ?
            TSCOffset / 10                  //Divide to make counter drift between cores negligible
            : random::NextHardware(1, 20);  //Fallback value when TSCOffset is negative (don't know why it happens yet)

        pState->apparentTSC += TSCOffset;

        if (bSetTSC) {
            MSR msr = { 0 };
            //If the TSC read comes from system address space return the real TSC
            // audit G204: the old policy referenced winternl::ntdllBase
            // (no such symbol) and IsNtdllAddress (hard-coded false).
            // Rewrite with existing symbols: kernel-origin TSC reads get
            // the real value; everything else gets the faked counter.
            if (winternl::IsNtoskrnlAddress((DWORD64)guestRIP)) {
                msr.Content = __rdtsc();
            }
            //Otherwise return a faked TSC
            else {
                if (pState->apparentTSC < lastReadTSC)
                    pState->apparentTSC = lastReadTSC;
                msr.Content = pState->apparentTSC;
                lastReadTSC = pState->apparentTSC;
            }
            pContext->rax = msr.Low;
            pContext->rdx = msr.High;
        }

        pState->lastTSC = __rdtsc();
#endif

#ifndef FAKE_COUNTERS
        // TSC offset compensation (2026-11-28, replaces one-shot
        // concealment): flag this exit for the LATE compensation in
        // VmResumeExec (audit S5.6-3: a fixed epilogue-measured remainder
        // leaves sigma ~200-500 cycles, and EAC's MeasureCpuidRdtscTiming
        // measures in a noise-free CR8=0xF regime where bare-metal sigma
        // is ~10-30. Measuring per-exit at exit-entry AND just before
        // VMRESUME makes the guest-visible cost dynamic: bias and sigma
        // collapse to VM-entry hardware variance, bare-metal class).
        // CPUID and MSR exits keep the guest's instruction-latency view
        // at bare-metal cost; VMCALL exits (invalid key -> injected #UD,
        // VMAware-class probes) hide the full round trip because the #UD
        // delivery itself runs natively in the guest on both bare metal
        // and here. EPT-violation exits are deliberately NOT compensated:
        // they occur in our own ESP process context (the identity-map
        // read path), never inside EAC's timing loops.
        pState->bCompensateExit =
            (ExitReason == EXIT_REASON_CPUID
            || ExitReason == EXIT_REASON_MSR_READ
            || ExitReason == EXIT_REASON_MSR_WRITE
            || ExitReason == EXIT_REASON_VMCALL);
        if (pState->bCompensateExit) {
            pState->exitNativeCost =
                (ExitReason == EXIT_REASON_CPUID) ? g_nativeCpuidCost :
                (ExitReason == EXIT_REASON_VMCALL) ? 0 :
                g_nativeMsrCost;
        }
#endif
    }

#ifndef FAKE_COUNTERS
    // exit profiling: total per-exit handling cost (includes dispatch +
    // handler + entry back to guest is charged on the NEXT exit's start,
    // which is fine - the per-reason relative costs are what matter)
    if (ExitReason < 64) {
        pState->dbgExitCycles[ExitReason] += __rdtsc() - pState->tscExitStart;
        pState->dbgExitCyclesTotal += __rdtsc() - pState->tscExitStart;
    }
#endif

    pState->bVmxRoot = FALSE;
}

PPML4T VTx::GetHostPml4t() {
    return paging::GetPML4Base(vmm::hostCR3);
}

// extern "C" so the asm stub can call it by its plain name. Called from
// VmExitWrapper AFTER VmExitHandler and BEFORE the guest GPR restores:
// C-clobbering is safe here because the guest registers are still
// stack-resident. VmResumeExec itself must stay a register-clean leaf -
// GPRs are NOT VMCS guest state, so whatever the physical registers hold
// at VM-entry is what the guest gets; any call/intrinsic there corrupts
// the guest's volatile registers (the 11:48 build's bug, caught before
// that binary ever loaded).
extern "C" void LateTscCompensate(void)
{
#ifndef FAKE_COUNTERS
    PVM_STATE pState = &vmm::vGuestStates[CPU::GetCPUIndex(true)];
    // Decay: if it's been >1ms since the last compensated exit, drain
    // the accumulator toward zero. During EAC's timing loops (rapid
    // CPUID/MSR exits) the offset accumulates and hides exit costs.
    // Between loops, the offset decays so the guest TSC returns to
    // real time, preventing permanent drift (and DWM desync). The
    // drain rate (elapsed/50) returns the full offset to zero within
    // ~50x the inactivity period - fast enough for the kernel, slow
    // enough to not create a detectable backward TSC jump.
    {
        UINT64 now = __rdtsc();
        UINT64 elapsed = now - g_tscLastCompensatedExit;
        if (g_tscHiddenCycles && elapsed > 2500000) { // 1ms at ~2.5GHz
            UINT64 drain = elapsed / 50;
            if ((UINT64)g_tscHiddenCycles > drain)
                _InterlockedExchangeAdd64(&g_tscHiddenCycles, -(LONG64)drain);
            else
                g_tscHiddenCycles = 0;
        }
    }
    if (pState->bCompensateExit) {
        pState->bCompensateExit = false;
        ULONG64 lateCost = __rdtsc() - pState->tscExitStart + g_entryRemainderCycles;
        if (lateCost > pState->exitNativeCost) {
            _InterlockedExchangeAdd64(&g_tscHiddenCycles, (LONG64)(lateCost - pState->exitNativeCost));
            g_tscLastCompensatedExit = __rdtsc();
        }
        __vmx_vmwrite(TSC_OFFSET, (UINT64)(-(LONG64)g_tscHiddenCycles));
    }
#endif
}

void VTx::VmResumeExec()
{
    ULONG64 ErrorCode;

    __vmx_vmresume();

    // if VMRESUME succeeds will never be here !

    ErrorCode = 0;
    __vmx_vmread(VM_INSTRUCTION_ERROR, &ErrorCode);

    DbgMsg("[VMX] VMRESUME Error : 0x%llx", ErrorCode);
#ifndef VMX_ROOT_BREAKPOINTS
    KeBugCheck(0xaaaabbbb);
#endif 
}

ULONG64 VTx::MoveRip(size_t szInst)
{
    PVOID ResumeRIP = NULL;
    size_t CurrentRIP = NULL;

    __vmx_vmread(GUEST_RIP, &CurrentRIP);
    if (szInst == 0) {
        __vmx_vmread(VM_EXIT_INSTRUCTION_LEN, &szInst);
    }

    ResumeRIP = (PCHAR)CurrentRIP + szInst;

    // 32-bit EIP wrap: in compatibility mode the guest's RIP is only
    // 32 bits — the upper 32 bits of GUEST_RIP should stay zero. VMAware
    //'s EIP_OVERFLOW check iretq's to 0xFFFFFFFE then executes CPUID; a
    // naive advance gives 0x100000000 (invalid in 32-bit mode, VM-entry
    // failure). Wrap to (0xFFFFFFFE + 2) & 0xFFFFFFFF = 0.
    // CS access-rights layout (SDM 24.4.11, KVM VMX_AR_* constants):
    // bit 13 = L (64-bit), bit 14 = D/B (32-bit default), bit 15 = G.
    // L=0 and D/B=1 = compatibility mode. Any bit-set confusion here
    // either never wraps (inert) or wraps 64-bit kernel RIPs (fatal).
    ULONG64 guestCSAttr = 0;
    __vmx_vmread(GUEST_CS_AR_BYTES, &guestCSAttr);
    bool bCompatMode = !(guestCSAttr & (1ULL << 13)) && (guestCSAttr & (1ULL << 14));
    if (bCompatMode && (ULONG64)ResumeRIP > 0xFFFFFFFFULL) {
        ResumeRIP = (PVOID)((ULONG64)ResumeRIP & 0xFFFFFFFFULL);
    }

    __vmx_vmwrite(GUEST_RIP, (ULONG64)ResumeRIP);
    return (ULONG64)ResumeRIP;
}

bool VTx::AllocVmxonRegion(PVM_STATE pState)
{
    DbgMsg("[MEM] Allocating VMXON Region...");

    int VMXONSize = 2 * VMXON_SIZE;
    BYTE* Buffer = (BYTE*)cpp::kMallocContinuous(VMXONSize + ALIGNMENT_PAGE_SIZE); // Allocating a 4-KByte Contigous Memory region

    PHYSICAL_ADDRESS Highest = { 0 };
    Highest.QuadPart = ~0;

    if (Buffer == NULL)
    {
        DbgMsg("[MEM] Error : Couldn't Allocate Buffer for VMXON Region.");
        return FALSE; // ntStatus = STATUS_INSUFFICIENT_RESOURCES;
    }
    UINT64 PhysicalBuffer = (UINT64)Memory::VirtToPhy(Buffer);

    // zero-out memory
    RtlZeroMemory(Buffer, VMXONSize + ALIGNMENT_PAGE_SIZE);
    UINT64 AlignedPhysicalBuffer = (ULONG_PTR)(PhysicalBuffer + ALIGNMENT_PAGE_SIZE - 1) & ~(ALIGNMENT_PAGE_SIZE - 1);

    UINT64 AlignedVirtualBuffer = (ULONG_PTR)(Buffer + ALIGNMENT_PAGE_SIZE - 1) & ~(ALIGNMENT_PAGE_SIZE - 1);

    // get IA32_VMX_BASIC_MSR RevisionId
    IA32_VMX_BASIC_MSR basic = { 0 };
    basic.All = __readmsr(MSR_IA32_VMX_BASIC);

    // Changing Revision Identifier
    *(UINT64*)AlignedVirtualBuffer = basic.Fields.RevisionIdentifier;
    pState->pVmxonRegion = AlignedPhysicalBuffer;

    pState->VmxoffState.IsVmxoffExecuted = false;
    return TRUE;
}

bool VTx::AllocVmcsRegion(PVM_STATE pState)
{
    DbgMsg("[MEM] Allocating VMCS Region...");

    int VMCSSize = 2 * VMCS_SIZE;
    BYTE* Buffer = (BYTE*)cpp::kMallocContinuous(VMCSSize + ALIGNMENT_PAGE_SIZE); // Allocating a 4-KByte Contigous Memory region

    PHYSICAL_ADDRESS Highest = { 0 };
    Highest.QuadPart = ~0;

    UINT64 PhysicalBuffer = (UINT64)Memory::VirtToPhy(Buffer);
    if (Buffer == NULL)
    {
        DbgMsg("Error : Couldn't Allocate Buffer for VMCS Region.");
        return FALSE;
    }
    // zero-out memory
    RtlZeroMemory(Buffer, VMCSSize + ALIGNMENT_PAGE_SIZE);
    UINT64 AlignedPhysicalBuffer = (ULONG_PTR)(PhysicalBuffer + ALIGNMENT_PAGE_SIZE - 1) & ~(ALIGNMENT_PAGE_SIZE - 1);

    UINT64 AlignedVirtualBuffer = (ULONG_PTR)(Buffer + ALIGNMENT_PAGE_SIZE - 1) & ~(ALIGNMENT_PAGE_SIZE - 1);

    // get IA32_VMX_BASIC_MSR RevisionId
    IA32_VMX_BASIC_MSR basic = { 0 };
    basic.All = __readmsr(MSR_IA32_VMX_BASIC);

    // Changing Revision Identifier
    *(UINT64*)AlignedVirtualBuffer = basic.Fields.RevisionIdentifier;
    pState->pVmcsRegion = AlignedPhysicalBuffer;

    return TRUE;
}