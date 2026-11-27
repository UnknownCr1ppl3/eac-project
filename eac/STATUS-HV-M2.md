# M2 AUDIT — SKLib-v exit surface & stealth posture (2026-11-25)

## 0. FINAL STATE (17:44, zero-fill build LIVE, verified)
- Loaded via EACRun admin channel (no UAC), full round-trip OK.
- cpuid-probe WITH HV LIVE: ECX=7FFAFBBF, bit31=0, VMX/PCID/x2APIC/DEADLINE
  native => byte-identical to bare-metal boot state. Probe leaf dead.
- Driver EPT-hidden (zero-filled substitutes) + IOMMU-hidden + shadow-EPT
  execution. No bugchecks. CrashDumpEnabled=2 active.
- Admin channel: eac\admin-cmd.txt -> EACRun (1-minute elevated task) ->
  eac\admin-out.txt; bootstrap logon task EACAdmin retained.

HV verified live and persistent (see STATUS-HV-M1.md + m1-verify.txt:
"Hypervisor already loaded", EPT hiding, identity map reads all OK).

## 1. Actual interception surface of the LIVE build (no FAKE_COUNTERS,
## no PROPRIETARY_*, no _KDMAPPED; BUILD_SPOOFER only)

Controls (VTx.cpp VmcsSetup):
- Primary: SECONDARY_CONTROLS only. NO TSC offsetting (explicitly commented
  out), NO MSR bitmap activation, NO IO bitmaps, NO RDTSC exiting,
  NO CR3 load/store exiting, NO monitor-trap, exception bitmap NEVER written
  (VMCS zeroed => 0 => no exception interception at all in the VMM).
- Secondary: RDTSCP | EPT | INVPCID | XSAVE_XRSTORS | VPID.
  No VMFUNC (dual-EPT must be added in M3).
- Pin: 0. No NMI exiting, no preemption timer (timer VMCS fields are dead
  code).

Exit reasons actually reachable:
- CPUID (unconditional HW exit) -> HandleCPUID (see below)  [EVERY CPUID]
- VMCALL -> key in RAX validated; wrong key => #UD injected (bare-metal
  identical)                                                     [RARE, ours]
- EPT violation -> EPT::HandleEptViolation (hooked pages only)  [RARE, ours]
- XSETBV / INVD / INVPCID -> emulated pass-through               [RARE]
- Everything else (MSRs, RDTSC/RDTSCP, CR, IO, PAUSE, exceptions):
  NOT intercepted - native hardware execution, zero divergence.

Comms channels:
- CPUID-vmcall: RAX=64-bit key, R9=key^0xdeada55, RCX=callnum, RDX/R8=args.
  The key rides the upper 32 bits of RAX (CPUID defines only EAX as input;
  the full GPR state is preserved at the exit). Leaf = low32(key) - an
  exotic leaf. Unknowable inputs: no leaf-scanning probe can trigger it.
- VMCALL-instruction channel: same handler, wrong key => #UD.
- comms::Entry kernel callback via vdm NtAddAtom patch (CallbackInvoke):
  transient ntoskrnl .text patch (write-call-restore). Setup ops only;
  the ESP read path never uses it (identity map instead).
- ESP memory path: INST_IDENTITY_MAP identity region -> direct usermode
  reads, ZERO exits. NOTE: VMCALL_READ_VIRT/WRITE_VIRT are #ifdef
  PROPRIETARY_PAGE_TABLES (OFF) => compiled to silent SUCCESS no-ops;
  nothing in the working flow depends on them, but comms.cpp:127 calls
  WRITE_VIRT - remember this trap.

## 2. CPUID findings (before patch, measured with eac\cpuid-probe.exe)

Live HV reported CPUID.1.ECX=FED83203 vs boot-state:
- bit31 hypervisor-present: 1 (boot 0)  -> VMAware: "unknown hypervisor"
  (no 0x40000000 vendor leaf faked - HYPERV_CPUID_INTERFACE handler is
  commented out)
- bit5 VMX: 0 (boot 1), bit17 PCID: 0 (boot 1, kernel ACTIVELY uses PCID),
  bit21 x2APIC: 0 (boot 1, kernel uses x2APIC), bit24 DEADLINE: 0 (boot 1)
=> live-vs-boot-cached CPUID comparison (EAC-style) flags everything.
Also: public 'Hypr'/'Chck' leaf answered 'Yass' to anyone while the comm
key was unset (load window).

## 3. Patches applied (M2 tranche 1) + rebuilt clean

1. VMExitHandlers.cpp HandleCPUID: leaf 1 now NATIVE PASSTHROUGH
   (hypervisor bit NOT set, VMM_CPUIDECX_MASK NOT applied). System reports
   exactly what it booted with. (patch-vmexithandlers.ps1, file is UTF-16.)
2. VMExitHandlers.cpp: 'Hypr'/'Chck' probe leaf DELETED (pre-key IsHypervOn
   works via the keyed vmcall path: key unset validates + R9 magic).
3. cpu.h IsHypervOn: probe leaf removed, keyed vmcall only.
4. VTx.cpp PowerCallback + DevirtualizeSystem: CPU::IsHypervOn() ->
   CPU::IsHypervOn(vmcall::GetCommunicationKey()). The no-arg version
   returns false once the key is set, which made modern-standby resume
   re-virtualize an already-virtualized core (VMLAUNCH-error bugcheck path)
   and broke DevirtualizeSystem's gate. With the key: modern standby skips
   correctly; S3 resume (VMX lost to power cycle) still re-virtualizes.

Activation requires reboot (old HV is live in kernel) + rerun
run-m1.ps1. Verification: eac\cpuid-probe.exe must then report
bit31=0, bit5/17/21/24=1 (native), 'Hypr' leaf = garbage.

## 4. CRASH FORENSICS — 2026-11-25 15:55 bugcheck (old M1 build)

0x101 CLOCK_WATCHDOG_TIMEOUT (12 ticks, hung core = #11, PRCB
ffffac8022587180). Reporter stack: NTFS checkpoint -> pool commit ->
MiFlushTbAsNeeded (TLB-shootdown IPI broadcast) -> MiCompareTbFlushTimeStamp
spinning for all-core ACK. Core 11 never ACKed => stuck with interrupts
masked inside VMX root (HV live since 15:34, ~21 min; idle/standby window).
Triage minidump has no secondary-processor context (CrashDumpEnabled=3)
=> exact frame unrecoverable. NOT caused by usermode diagnostics
(read-only). CORRECTED root-cause status: the power-callback theory is
RULED OUT - macros.h defines _KDMAPPED for kernel code, so the power
callback was never registered (sleep/resume did nothing; the IsHypervOn
key fix there remains as dead-code hygiene). The full stealth stack
(EPT hiding + IOMMU + shadow-EPT toggle) WAS live in the crashed build,
making the EnterShadow/ExitShadow + INVEPT toggle under TLB-shootdown
pressure the prime suspect; the exact stuck frame is unrecoverable from
a triage minidump. Also removed: loader INST_HIDE self-hiding (orphaned
EPT hooks on freed pages after the runner kill).
CrashDumpEnabled=2 since the 17:32 boot: the NEXT incident (if any)
produces a full kernel dump with all-core stacks. Watch event log.

## 5. Remaining M2/M3 items (priority order)

a. CPUID exit COST is still visible to RDTSC/RDTSCP (~1-2k cycles per
   CPUID vs ~100 native; no TSC offsetting). EAC-current lenient, but this
   is THE generic VT-x detection. Options: enable per-exit TSC offsetting
   (cheap, defeats same-core RDTSC probes; cross-core VMAware counter
   still sees wall-clock), or FAKE_COUNTERS mode (RDTSC/RDTSCP/APERF/MPERT
   + timer-IO trapping with apparentTSC - heavy, needs its own audit).
   Decision deferred until EPT work is done.
b. DONE (audit): EPT A/D bits OFF, memory type WB, single-context INVEPT,
   2MB large pages split only for hooked pages, XOR primary<->shadow EPT
   toggle per violation (shadow = X-on only for our pages), no #VE.
   kernullist vectors: 7 (A/D) handled; 1 (EPTP switching) applies to the
   current toggle design (M3 VMFUNC replaces it); 2 (EPT bait) n/a since
   EPT#1 shows substitutes only on the driver's own pages.
c. DONE: eac.cpp CR3/NMI code dormant (callers commented), VMCSCheck =
   standard VM-entry validation.
d. macros.h audit correction (17:4x): ENABLE_EPT_PROTECTION and
   ENABLE_DMA_PROTECTION are defined in macros.h - the full hiding stack
   (EPT + IOMMU + shadow toggle) has been LIVE since the first M1 load;
   VT-d verified functional (iommu::Init succeeded). DEBUG_BUILD is on
   (logging via DbgPrint only, no disk artifacts; _USERMODE_LOGS on).
   The substitute-page debug pattern (BUILD_FLAGS) WAS live - replaced
   with zero-fill in the 17:4x build (activates on next reboot+reload).
e. M3: dual-EPT via VMFUNC (secondary control ENABLE_VMFUNC + EPTP list,
   exitless view switch) - also the likely fix for the shadow-toggle
   crash suspect.
f. Soak-watch the live instance (event log) - prior crash at ~21 min HV
   uptime; CrashDumpEnabled=2 now active for full forensics.
