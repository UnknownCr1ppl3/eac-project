#ifndef __DL_IOMNGR_BACKEND_H__
#define __DL_IOMNGR_BACKEND_H__

#include "Definitions.h"
#include <cstddef>

// ioManager.sys (Compal/DELLDIAG) backend — reverse-engineered contract.
// ---------------------------------------------------------------------------
// Device:      \Device\WTDMIoMngr  /  \DosDevices\WTDMIoMngr
// Signature:   valid (cross-signed 2016, "Compal electronic ,inc")
// Pool tags:   'Bsim' input staging, 'Csim' output staging, 'DELLDIAG' hw pool
//
// Ioctls (METHOD_BUFFERED, dispatch-indexed). COMPLETION CONTRACT: on success
// the driver sets IoStatus.Status = 0 and Information = OutputBufferLength;
// the OS then copies the mutated kernel SystemBuffer into OUR OUTPUT BUFFER
// (the input buffer we sent is never updated). Every result must be read
// from the output data. Dispatch status codes:
//   0xC0000023  size gate hit (InLen != OutLen, or zero length) -> Win32 0x7A
//   0xC0000010  unknown ioctl code (Win32 1, ERROR_INVALID_FUNCTION)
//   0xC0000001  op-level failure (bad op, bad mode, mapping failure) — REAL
//               failure, must NEVER be treated as success
//
//   0x22E018  single op (op struct IS the SystemBuffer; InLen == OutLen)
//   0x22E01C  batch: InLen == OutLen, count u8 @+0x10, ops stride 0x38 from +0x38
//   0x22E020  0x14-byte transform/echo pair (crypto wrapper; engine-unused)
//   0x22E024  proxy op (devext ctx, InLen, OutLen, SystemBuffer -> sub 0x17008)
//   0x22E028  u32 config pair: {u8 sel@0, u32 val@4}; InLen == OutLen
//             sel 0: devext+0x3C -> val;  sel 1: val -> devext+0x3C
//   0x22E02C  version: writes u32 0x20 at *SystemBuffer (InLen == OutLen != 0)
//   0x22E030  u16 tag-routed subcommands (0x202..0x206 EC-family, raw)
//   0x22E034  session mode (devext+0x408 selector in {0,1,2}; big ctx struct)
//   0x22E038  slot config: get {vals from ext+0x38/30/34} / set slot + staging
//
// Op opcodes (byte @+0x00) — dispatcher 0x11608, helper map fully decoded:
//   0 noop (success, buffer untouched)
//   2 io port byte: mode@+0x10 {0=r,1=w,2=or,3=and}, port u32@+0x14, val@+0x18
//   3 phys byte (PA < 4GB): mode@+0x10, PA u32@+0x14, val@+0x18
//             (MmMapIoSpace(PA,1) -> byte op at VA -> unmap; in/out is @+0x18)
//   4 pci cfg byte: mode@+0x10, confaddr u32@+0x14 (verbatim port-0xCF8 write),
//             data byte at (0xCFC + (confaddr & 3)), val@+0x18
//   5 cmos byte (ports 0x70/0x71): mode@+0x10, index@+0x11, val@+0x12
//  11 cmos byte high bank (ports 0x72/0x73): same layout as op 5
//   op1/9/10/12/13/14 = PS/2-8042 controller family (cmd/Data/gated bursts;
//             unused by this engine, handshakes touch real keyboard state —
//             DO NOT fire on a live box as probes).
//   op8 = staged list-runner through [op+0x18] (chain runner, parked).
//   op7 = MmMapIoSpace(PA u32@+0x14, len@+0x18) block copy from ptr32@+0x1C
//         (<4GB pointer only; unusable for kernel VA destinations).
//
// OFFLINE AUDIT ADDENDUM (dumpbin, 10/29/2026 - main-PC write-wall session):
//   op8 AUDITED (handler RVA 0x1C78, entered with rcx=op+0x10): window =
//   MmMapIoSpace(zero_ext(u32@op+0x28), count@op+0x2C) - u32 CEILING AGAIN.
//   [op+0x18] is a full 64-bit kernel ptr but READ-side only: walks a list
//   (next@+0x30), per node MmMapIoSpace(u32@node+0x14) then writes byte
//   [node+0x18] to that <4GB PA. Main loop copies count bytes from the full
//   64-bit VA [op+0x20] into the window = op6 BULK-GENERALIZED (read channel
//   can be ~count x faster than byte-op6; no new write surface). VERDICT:
//   dead end for the >4GB write wall.
//   IAT (base 0x14010, 8-byte stride, in import order): +00 IoDeleteDevice,
//   +08 IofCompleteRequest, +10 IoCreateSymbolicLink, +18 IoCreateDevice,
//   +20 KeSetEvent, +28 KeReleaseSpinLock, +30 MmUnmapIoSpace, +38
//   IoCreateSynchronizationEvent, +40 MmMapIoSpace, +48 ZwClose, +50
//   KeWaitForSingleObject, +58 KeAcquireSpinLockRaiseToDpc, +60
//   ExAllocatePoolWithTag, +68 RtlInitUnicodeString, +70 ExFreePoolWithTag,
//   +78 KeInitializeEvent, +80 RtlEqualUnicodeString, +88
//   IoGetDeviceObjectPointer, +90 IoGetDeviceInterfaces, +98
//   ObfDereferenceObject, +A0 IoGetDeviceProperty, +A8 IofCallDriver, +B0
//   MmFreeContiguousMemory, +B8 MmGetPhysicalAddress, +C0
//   MmAllocateContiguousMemory, +C8 MmAllocateContiguousMemorySpecifyCache,
//   +D0 KeBugCheckEx, +D8 IoBuildDeviceIoControlRequest, +E0
//   IoDeleteSymbolicLink. HAL +00 KeStallExecutionProcessor. The driver is a
//   DEVICE-INTERFACE PROXY (finds a target stack, forwards IRPs).
//   Second ioctl switch (>0x22E028): 0x22E038 mode 1 plants two CLIENT
//   qwords into the devext ([in+0x10]->ext+0x40, [in+0x18]->ext+0x48), then
//   RVA 0x2184(ext,2) = interface discovery: ext+0x48 used as an interface
//   GUID ptr, ext+0x40 as a name filter (RtlInitUnicodeString +
//   IoGetDeviceInterfaces) - read-side oracle only. 0x22E024 proxy selects
//   ctx ext+8+slot*8 (slot index = ext+0x30) into RVA 0x7008(ctx, outLen,
//   inLen, SystemBuffer) - UNAUDITED. LIVE LEAD: 0x22E034 mode 2 calls
//   RVA 0x2F20(SystemBuffer) - the CLIENT buffer itself is the ctx object
//   for the SMM-region handler; if it derefs+writes through client 64-bit
//   fields, the u32 wall falls to one ioctl. NEXT AUDIT: RVA 0x2F20, then
//   RVA 0x7008. Disasm staged at %TEMP%\iom_disasm.txt (regenerate:
//   dumpbin /disasm:bytes ioManager.sys).
//   AUDIT COMPLETE (same session, all findings static): RVA 0x2F20
//   (0x22E034 mode 2) = SMM TRIGGER: allocates a 64KB sub-4GB contiguous
//   block (MmAllocateContiguousMemorySpecifyCache(0x10000,0,0xFFFFFFFF,0,
//   0)), memcpy's ctx+8 into it, then RVA 0x3042 does `out <u16 ctx+0>,
//   0x71` (magic 0x534D0171 handshake; the block PA is passed and NEVER
//   consumed; the 0x12FE0 helper has the out 0xB2/0x84 SMI special case).
//   Firmware-gated: the SMM dispatch semantics live in SMRAM - unknowable
//   without firmware RE, unvalidatable on the VM, and a bad SMI is a
//   silent-death class. PARKED unless firmware RE happens. RVA 0x2184 =
//   interface discovery (IoGetDeviceInterfaces; GUID ext+0x48 / name filter
//   ext+0x40; defaults are "ACPI\PNP0C09" = the EC, "\DRIVER\ACPI", ids at
//   0x13640/0x13660/0x13680/0x136A0). RVA 0x7008 (0x22E024 proxy) = IRP
//   FORWARDER: stages 'Bsim'/'Csim' pool buffers, forwards ioctl 0x32C004
//   to the discovered device (the ACPI.sys EC channel), checks reply magic
//   "AeoB" (0x426F6541), copies the reply back. EC-space access, NOT host
//   DRAM. FINAL VERDICT: ioManager.sys exposes NO host-memory write above
//   4GB in its complete decoded surface (ops 0-14 u32; SMM parked; proxy =
//   EC). The exec leg's remaining ioManager-native options are MMIO-window
//   aliasing or device-DMA programming via op3/op4 into device BARs (all
//   MMIO is <4GB by PCI topology) - groundwork: read-only PCI/BAR map
//   probe (--pcimap).
//   IOMMU LINE VERDICT (main PC, 10/29 session - CLOSED): the AMD IOMMU
//   (00:00.2, MMIO 0xFD300000, firmware-initialized, NO OS driver) is
//   reachable: op3 MMIO byte R/W VALIDATED, op4 config byte R/W VALIDATED,
//   control byte-writes ACCEPTED (changed-value readback), ring base
//   re-point WORKS (also resets cmd head and drops the buffer run bit:
//   status 0x98 -> 0x8A, reboot restores). op3 DRAM WRITES STICK
//   (validated in-ring by readback - the long-pending question closed).
//   The >4GB write design is CLOSED BY FIRMWARE OWNERSHIP, in three
//   layers: (1) the cmd tail register accepts only full-dword stores
//   (byte stores dropped); no ioManager op emits a dword MMIO store
//   (op3/op6 byte-granular; op7 reads its USER source pointer in kernel
//   mode with no STAC = SMAP BUGCHECK CLASS - NEVER FIRE). (2) The
//   dword-store emitters that remain are all event-driven: the event/
//   ComWait MSIs (config-programmable, arm verified) fire only on real
//   interrupt events, and the only event sources require faulting a
//   TRANSLATED device - the dGPU is NOT translated (DTE V=0 produced no
//   faults, no display death; AGESA exclusion) and the translated set is
//   the storage stack (faulting it = damage, refused). (3) The firmware
//   ring consumer OWNS the command buffer: its software tail appends
//   housekeeping commands (alternating COMPLETION_WAIT with the cmd_sem
//   pattern + a cache invalidation - dumped byte-exact below head, and
//   MATCHING AMD's build_completion_wait layout: word0 = store-addr LO |
//   S(0x1), word1 = store-addr HI | opcode<<28, word2/3 = 64-bit data)
//   directly at the head, OVERWRITING appended commands; piggyback
//   commands are clobbered before execution. The encoding is solved and
//   banked; execution is the closed door. Probe ladder retained
//   (--iommu/--iommu-write/--smnscan/--dwordfire/--eventfire) as
//   validated read-side diagnostics. TWO BSODs during the bring-up, both
//   CLOCK_WATCHDOG_TIMEOUT (0x101), both root-caused to one law: an
//   EVENT interrupt fired into a MIS-ARMED MSI (102926-6203: hi dword
//   zeroed during arm; 102926-5718: address bytes restored while still
//   enabled). Protocol law banked: disable-first, readback-verify,
//   same-value/in-page triggers only. THE >4GB WRITE REMAINS OPEN on
//   this box; the remaining option classes are the GPU GART (mmhub
//   registers latch byte stores as one-lane full-dword replaces - a real
//   dword writer is required for the PTB re-point; ctx0 layout, PTE
//   flags, invalidate request/ACK offsets all decoded and banked in the
//   --gpuprobe/--gputakeover probes) or device-DMA programming via
//   op3-writable descriptor rings in sub-4GB RAM.
//   AUDIT SIDE-NOTE (CORRECTED): op8 is NOT a reader speedup - the
//   engine's op6 reader already copies op.count bytes per ioctl (the
//   "one byte per iteration" in the op6 notes is the helper's inner
//   loop, not the ioctl granularity). op8's list-walk per byte is no
//   cheaper than op6's per-byte batch pass. Reader cost is user-mode:
//   per-call full-page memset + two full-page view flushes - trimmed to
//   count-sized flushes (see KernelReader::Read).
//
// LABEL-CHANGE NOTE (VM debugger session, 10/26/2026): the ioManager.asm
// dump labels are RVA + 0x10000 (image base 0x10000 in the dump tool).
// Live module: FFFFF802'51670000..+0xA000 — ImageSize 0xA000 was TRUTHFUL
// all along; every cited label like 0x11BA8 is real RVA 0x1BA8, etc.
//   runtime-proven RVAs (0x50-crash stack): dispatch 0x1347, ioctl switch
//   ~0x1664 (op6 case), op6 helper 0x1BA8 (executor call; ret frame 0x1c0b),
//   batch executor 0x1E00 | first hdr read 0x1E0F | zero-count exit 0x1E32.
//   (The older 0x608/0xE00/0x9E8 readings here were label-arithmetic slips;
//   the 0x11xxx tokens in this file are the asm dump's label form = RVA +
//   0x10000.)
//   real wait-ports 0x2084 (labeled 0x12084) | real SMM region 0x2F20..0x2FC0
//   (labeled 0x12F20..0x12FC0) — inside the image, previously thought too far.
//
//   6  KERNEL MEMORY READ (real RVA 0x1BA8): DISPATCH-CALL SHAPE VERIFIED
//             (op6 case ~0x1664 [label 0x11664]: `mov rdx,[rsi+8]` (waitUs),
//             `add rcx,10h`, `call 0x1BA8`). mode byte @+0x10 MUST BE 5. Per
//             iteration = one op-batch pass from batchHdr@+0x18 (0x38-stride;
//             count byte @hdr+0x10 — read FIRST by the executor at
//             base+0x1E0F), then copies ONE byte [srcVa@+0x20 + i] ->
//             [dstPa@+0x28 + i].
//             STATUS: bugcheck FULLY ROOT-CAUSED (VM debug session, WinDbg
//             at the serialized break; reproduced identically on the
//             bare-metal AMD host). Executor prologue disassembled byte-exact
//             at base+0x1E00: `48 89 5C 24 08 / 57 / 48 83 EC 20 / 33 FF /
//             48 8B D9 / 40 38 79 10` = `xor edi,edi; mov rbx,rcx;
//             cmp [rcx+10h],dil` — IP = base+0x1E0F is the FIRST header read
//             (count byte @hdr+0x10, rcx=hdr), and the `jbe` right after
//             proves a ZERO-count header takes the clean no-op exit at
//             base+0x1E32. Packet/ABI were CORRECT; the fault was the
//             packet's hdr = 0xFFFFFE7800000048 sitting in a NEVER-MAPPED
//             bucket: `!pte fffffe7800000000` and `!pte fffffe7c00000000`
//             BOTH show valid PXE (pfn 7d4f6) with PPE=0 — the whole 512GB
//             bucket under PML4E 0x1FC has no mapped pages on 26100. Also:
//             `x nt!KI_USER_SHARED_DATA` is EMPTY on 26100 (symbol gone;
//             `Feature_KernelSharedUserDataAslr` exists as a feature gate,
//             no instance symbol).
//             ALIAS FACTS (VM debugger, 26100): the CLASSIC kernel
//             shared-data alias 0xFFFFF78000000000 is ALIVE — `!pte` full
//             chain pfn 27d -> 27c -> 27b -> 27a, PTE -G--A--KR-V — and it
//             maps the SAME physical page as the USER alias 0x7FFE0000
//             (`!pte 7ffe0000` = pfn 27a); zero window verified at
//             0x46..0x7F (mirror dump).
//             OP6 V2 (IMPLEMENTED, dl-runner probe 8): hdr anchors on the
//             classic KERNEL alias 0xFFFFF78000000000 + the first all-zero
//             0x70-window found by scanning the mirror. Pre-fire gate,
//             usermode-only: mirror signature `C:\` @+0x30 (identity check)
//             + that all-zero window — count byte 0 => clean no-op exit AND
//             ops bytes 0 => op0 no-op (race-safe by construction). The
//             KERNEL alias is the hdr VA on purpose: the executor reads a
//             kernel (KR) page — immune to SMAP — while a user-page read
//             from kernel mode (U/S=1) would fault on SMAP hosts unless the
//             driver does STAC. Fire ladder [V3, probe 8]: [channel probe]
//             op3 write 0x01 @0xA0000 with cross-reads (ioMngr PhysByte + TS
//             PhysRead) to pin the dst write-stickiness in-run; [A] count=1
//             packet-acceptance fire to 0xA0000 (STATUS is the verdict;
//             readback diagnostic-only — see dst finding below); [C] count=32
//             copy into the mirror-page PADDING window (PA 0x27A048..0x27A068,
//             pfn 27a page; runtime-verified Windows-unused zero bytes at
//             +0x46..0x7F) verified through the user alias 0x7FFE0048 after
//             per-line _mm_clflush + _mm_mfence (op6 writes go through
//             MmMapIoSpace MmNonCached and bypass the user WB lines); [D]
//             restore: copy the alias's verified-zero bytes +0x46..+0x65 over
//             the same window via op6, zero re-verified, with an op3
//             write-zero fallback. C gate refuses to fire unless, in-run, op3
//             reads back ID "C:" at PA+0x30 (same physical page as the user
//             alias, per-boot PA check), dst window reads zero kernel-side,
//             and the restore-source region reads zero user-side. Exactly
//             three op6 fires per run; zero residue required.
//             Probe 8 stays CLI opt-in (--op6); never fire without
//             crash-evidence capture (WinDbg attached).
//
//             OP6-V2 VM RESULT (26300.9457, WinDbg serial): no bugcheck; both
//             fires status 0x00000000, out=56 B, both teardowns ok; every
//             gate line as designed (mirror identity ok, hdr=0x...48, all-
//             zero window). FIRST-VALIDATED FIRE of the corrected alias: the
//             executor reached the hdr and took the clean zero-count exit.
//             READBACK FAILURES = dst artifact, NOT an op6 defect: per the
//             asm, status 0 => the copy loop completed, so the copies RAN;
//             destination 0xA0000 (VGA hole, MMIO trap in this VMware guest)
//             eats writes — PhysByte(0xA0000) reads 0x00 no matter what was
//             written there (and PhysByte's Read path showed the page
//             read-side anyway). Hence V3 moves the copy verification to a
//             known-mapped DRAM window: the KUSER padding in pfn 27a.
//
//             OP6 LADDER V3 RESULT (26300.9457, WinDbg attached): ALL RUNGS
//             GREEN — probes FINISHED clean. channel probe = write-inert VGA
//             hole (pre/post/ts all 0x00, readers agree); fire A packet
//             accepted (status 0, echo@+0x18 unmutated); fire C gate ok (op3
//             reads ID "C:" at PA 0x27A030 — PA 0x27A000 confirmed for this
//             boot; dst window and restore-source zero); fire C count=32
//             status 0 and 32/32 MATCH via the user alias after clflush ->
//             op6 kernel-VA -> PA copy VERIFIED; fire D restore status 0,
//             32/32 zero again; mirror intact; both teardowns ok; zero
//             residue. op6 is a TRUSTED primitive: arbitrary kernel-VA read
//             (byte-at-a-time) + arbitrary phys write (<4GB, MmMapIoSpace).
//             Engine stage 3 (relocations) + exec leg unlocked.
//
//             RUNG-P2 ANCHOR-FIRE VERDICT (26300.9457, WinDbg attached, PsAPI
//             anchors live in-run incl. size-merge 194/194): ladder ALL-GREEN
//             again (channel probe write-inert VGA hole; A accepted; C 32/32
//             MATCH with this boot's hdr scan landing at +0x48 — dst copy
//             window +0x48 OVERLAPS the hdr offset this boot, yet D's restore
//             returned the window to zeros with no residue, so the overlap is
//             benign by the verified schedule). FIRST ANCHOR FIRE E — the ONLY
//             field changed is srcVa (PsAPI ntoskrnl base 0xFFFFF802'97C00000
//             this boot; hdr/dst/count/mode identical to fire C): status
//             0x0000001F (Win32 31 surface) BEFORE any copy. CLEAN DRIVER-SIDE
//             REJECTION: no bugcheck, no residue, no side effects; restore F
//             skipped by design (nothing fired); teardowns clean.
//             CONSEQUENCE: op6 mode-5 srcVa acceptance is NOT "any readable
//             kernel VA" — the alias class (0xFFFFF780x...) is accepted while
//             canonical image bases are refused at the driver's gate. The E
//             matrix now maps that boundary in-run (nt-base baseline, counted;
//             nt+0x1000 page-offset test; hal.dll base module test; kKsdd+0
//             alias-offset control), one srcVa delta per fire, restore+hygiene
//             after every accepted variant. Never re-fire without crash-
//             evidence capture attached.
//
//             E-MATRIX RESOLUTION (post-AWE-rework window, all four variants
//             + restores live in-run, WinDbg attached): the CONSEQUENCE above
//             is FALSIFIED. nt-base 0xFFFFF805'9D000000, nt+0x1000 (off-base
//             page content), hal.dll's PsAPI base 0xFFFFF805'9E800000 ('MZ'
//             readback — an independent image, so the gate is NOT ntoskrnl-
//             specific), and kKsdd+0 ALL fired 0x00000000 and copied real
//             bytes into the owned AWE window; every variant restored 32/32
//             zero (op3 write-zero, user-view verified); AWE released clean
//             on exit; nothing features on the failure counter except the
//             standing diagnostic lines. MEASURED CLASS: mode-5 srcVa is
//             'any readable canonical kernel VA' — the 0x0000001F rejection
//             was a v1-era artifact, not a live driver gate. OPERATIONAL
//             READING for stage [2]: read legs (kernel-VA -> PA) may use
//             PsAPI-recovered canonical bases DIRECTLY — no alias detour,
//             no mapped-window detour; gates/bookkeeping unchanged. OPEN
//             WRITE-SIDE QUESTION (untouched, next design item): srcVa is
//             the copy SOURCE; writes still target PA bookkeeping (dstPa),
//             so patching kernel targets needs a VA->PA (or write-VA)
//             primitive — an open design item, NOT a proven block.
//
//             WINDOW-DERIVATION REWORK (same session, next boot): the C gate
//             refused blind-firing on a boot where the historical "+0x46..0x7F
//             Windows-unused zero padding" region arrived DIRTY (identity
//             'C:'@PA+0x30 still matched — the page is legit; only the
//             assumed-zero padding claim failed). CONSEQUENCE (banked): NO
//             KUSD offset is trusted without a fresh per-run scan; all three
//             probe windows are DERIVED from the current run's mirror state —
//             hdr=A (0x70 zeros, kept disjoint from the copy-source region so
//             the executor's count byte at hdr+0x10 always sits inside A's
//             own zeros), dst=B (first 8-aligned 0x20-zero run disjoint from
//             A and from [kSrcOff..kSrcOff+32)), restore-src=C (A's tail
//             hdr+0x50..hdr+0x70, zero by construction, written by nothing).
//             This also removes the original design's latent wart: the +0x46
//             restore-src OVERLAPPED the +0x48 dst window (a self-overlap
//             copy the schedules survived by luck of cascading zeros); C from
//             A's tail makes every restore a clean disjoint copy. If a boot
//             yields no valid window trio, everything window-writing is
//             refused loudly before a single fire — nothing fires, nothing
//             mutates, zero residue either way.
//
//             AWE REWORK (same session, next-other boot, debug=1 CI=0x84):
//             per-run derivation was itself never a complete fix — this
//             boot's op3 reads of the hardcoded PA 0x27A000 MISMATCHED the
//             user-alias view on ALL gates ('C:' identity, dst zeros,
//             restore-src zeros) while the user-side scans saw perfectly
//             fine zero windows. That pins it: 0x27A000 is NOT the KUSD PA
//             on every boot — it matched earlier boots by coincidence, not
//             by architecture. All gates refused — correct. FINAL DESIGN,
//             replacing borrowed-page accounting entirely: the probe
//             ALLOCATES ITS OWN dst pages (AllocateUserPhysicalPages,
//             SeLockMemoryPrivilege), receives the PFNs from the allocator
//             (= bookkeeping, satisfying "PA targets from bookkeeping
//             only"), maps a user view (MapUserPhysicalPages), and runs a
//             per-run identity roundtrip before anything fires: op3 zero ->
//             user-view nonce write (clflush+mfence) -> op3 compare -> op3
//             re-zero -> user-view zero check. dst = kAweBase = pfn<<12 with
//             a >4GB PFN guard (op3/op6 dstPa are uint32). RESTORE = io-
//             Manager op3 write-zero PROMOTED from fallback to the primary
//             path (an owned page needs no source-window clone); readbacks
//             are the clflush+mfence user view. hdr staging and fire A stay
//             alias-based (the kernel-side KUSD alias is statically
//             architecture-valid; the assumption that failed was ONLY the
//             PA side). KUSD is now source-only — never a write target.
//             Pages + view released in-run on every path; zero residue
//             either way.
//
//             AWE LADDER — FIRST LIVE RUN (same session, next boot, CI=0x84):
//             the rework's gate ordering performed as designed and caught a
//             NEW dead-end before a single window use: the token holds NO
//             SeLockMemoryPrivilege at all — AllocateUserPhysicalPages
//             refused with ERROR_PRIVILEGE_NOT_HELD (1314). Cause: 'Lock
//             pages in memory' is assigned to NO group on stock Windows, so
//             no elevation level can ever supply it. Every downstream gate
//             refused exactly right: fire A ok, fire C SKIPPED (no owned
//             window), matrix skipped on the ladder verdict, zero writes
//             anywhere, teardowns clean. Remedy shipped in-run: --grant-
//             lockmem (one-shot LsaAddAccountRights onto the calling user's
//             SID, opt-in gated like --op6, must-be-used-alone) + REBOOT —
//             user rights bind at LOGON, so a snapshot-resume cannot pick up
//             a grant made inside the same thawed session.
//
//             AWE LADDER — SECOND LIVE RUN (grant applied + reboot, CI=0x84):
//             privilege now green end to end: AllocateUserPhysicalPages took
//             2 pages (no 1314, no warning), >4GB guard silent, and the
//             hygiene path burned clean in-run (VirtualFree of the failed
//             window + FreeUserPhysicalPages -> 'AWE release ok (2 page(s))'
//             on the FAIL path). One NEW dead-end caught: MapUserPhysical-
//             Pages -> ERROR_INVALID_PARAMETER (87) while the pages were
//             legitimately ours. Root cause pinned to the reservation: an
//             AWE window must be VirtualAlloc'd with MEM_RESERVE |
//             MEM_PHYSICAL / PAGE_READWRITE — plain MEM_RESERVE yields a
//             region the mapping call rejects with 87 (MSDN VirtualAlloc:
//             'MEM_PHYSICAL ... must be used with MEM_RESERVE, protection
//             PAGE_READWRITE'; official AWE example uses the pair). Fix:
//             flag added at the reservation, no other machinery changed.
//
//             OP-TABLE VERDICT — FULL STATIC DECODE (ioManager.sys bytes,
//             10/27/2026, --opscan deep-follow run; capture at
//             Temp\opencode\opscan2.txt, 1649 lines). The dispatch surface
//             is now grounded in the vendor's own byte stream, not only in
//             live-probed behavior. All live facts cross-validated; where
//             static and old memos disagreed, the bytes below win.
//
//             DISPATCH -> CASE MAP (handler chain @0x11BB; MSVC-unrolled
//             `sub eax, delta`/`je caseN`; guard: >0x22E028 goes to 0x1393,
//             ==0x22E028 falls into 0x1355):
//               0x22E000 -> 0x134C   STUB ONLY: `mov ebx,[rsp+0x30];
//                                    jmp 0x1563` (fail sink, ebx
//                                    untouched). CORRECTS the old live note
//                                    "case 0 sub-op select" — that select
//                                    logic is the 0x22E028 case at 0x1355.
//               0x22E018 -> 0x132A   single op: size gates (dword[req+8]
//                                    == dword[req+0x10], nonzero -> else
//                                    0x155E size-reject sink), then rcx =
//                                    [rdx+0x18] (SystemBuffer = raw OpData)
//                                    -> call 0x1608 ONCE. Same shape live-
//                                    proven by every fire.
//               0x22E01C -> 0x12DB   batch: same size gates; SystemBuffer =
//                                    BatchHeader; `cmp byte [r12+0x10],bpl`
//                                    count byte @hdr+0x10 — ZERO count ->
//                                    SUCCESS sink 0x155A (clean no-op);
//                                    entries run hdr + i*0x38 (i = 1..count)
//                                    through the SAME per-packet 0x1608;
//                                    first nonzero op status -> ebx ->
//                                    0x1563 fail sink (propagates as
//                                    IoStatus to the completion).
//               0x22E020 -> 0x1222/0x123E  transform/echo pair: call 0x31E0
//                                    (memcpy-class) + call 0x3027 (phys
//                                    ticket) — crypto wrapper, engine-
//                                    unused. 0x3027/0x3080 are security/GS
//                                    stubs the bounded decoder cannot enter
//                                    (OP-unreachable, by design).
//               0x22E024 -> 0x7008   Sim-device forwarder (PAGE section;
//                                    tags 'Bsim'/'Csim', KeInitializeEvent
//                                    @0x703C, ExAllocatePoolWithTag
//                                    @0x704D/0x7081,
//                                    IoBuildDeviceIoControlRequest).
//               0x22E028 -> 0x1355   u32 config pair: byte @+0x00: 0 ->
//                                    get dword[r10+0x3C] -> [+0x04] (r10 =
//                                    ctx / ext); 1 -> set [+0x04] ->
//                                    dword[r10+0x3C]; else -> 0x1229 =
//                                    0xC0000010 reject.
//               0x22E02C -> 0x1544   version: literal u32 0x20 (live: 0x20).
//               0x22E030 -> 0x14BA   word-op selector @+0x00: 0x202 ->
//                                    0x262C, 0x203 -> 0x2704, 0x204 ->
//                                    0x27D4, 0x205 -> 0x28A8, 0x206 ->
//                                    0x2B68 (EC-family raw io; windows
//                                    @0x1510/0x1528 show the cmp word /
//                                    add rcx,2 / call shape; unknown tag ->
//                                    0x1457 `mov ebx,0xC0000001` —
//                                    engine-unused).
//               0x22E034 -> 0x142B   session-mode selector: read dword
//                                    [ext+0x408] {0,1,2}: 0 -> 0x14AD; 1 ->
//                                    0x146E = SMI mailbox (stack magic
//                                    0x534D017E, call 0x3042, result bit0
//                                    -> [ext+0x40C]); 2 -> call 0x2F20 (the
//                                    banked wait-port region
//                                    0x2084/0x2F20..0x2F60); else -> 0x1457
//                                    fail. NOT dispatched by this engine.
//               0x22E038 -> 0x13B5   ConfIo get/set (ext slots
//                                    +0x38/+0x30/+0x34 per ConfIo struct).
//               Shared tail: the size/reject sink 0x155E (live surface =
//               0xC0000023), the fail-sink 0x1563 (ebx = status), the
//               success sink 0x155A, cached-completion stores ([rsi+0x38]),
//               and the universal completion IofCompleteRequest @0x157D
//               (IAT 0x4018). NOTE: windows @0x155A/0x155E/0x1559-0x1578 are
//               SHARED SINKS — the acc-map labels them with stale ioctl
//               codes when re-walked from other call sites; labels there
//               are iteration artifacts, not semantic truth.
//
//             OP ROUTER (per-packet executor 0x1608). BYTE-EXACT: the byte
//             @+0x00 IS OpData.op — the session memo's "mode at packet
//             +0x00" was a NAMING SLIP; the gate byte lives at +0x10 (see
//             helper below). Route table (0x161A..0x166C, sub-eax-1 chain):
//                 op 0 -> 0x17F5  success, buffer untouched (no-op)
//                 op 1 -> 0x17E0  8042/PS2 family (engine-FORBIDDEN probes)
//                 op 2 -> 0x178E  io port byte     (live-verified)
//                 op 3 -> 0x170D  phys byte        (live-verified)
//                 op 4 -> 0x1686  pci cfg byte     (live-verified)
//                 op 5 -> 0x1676  `add rcx,0x10; xor edx,edx; call 0x19E8`
//                                 — the CMOS executor is its OWN callee;
//                                 CORRECTS the memo that swapped 5/6
//                                 (0x1BA8 is op6's copy helper, NOT op5's)
//                 op 6 -> 0x1664  `mov rdx,[rsi+0x08]` (waitUs -> rdx);
//                                 `add rcx,0x10; call 0x1BA8` (copy
//                                 helper); `jmp 0x19B2` status sink
//                 op 7 -> 0x17FC  staged block copy (MmMapIoSpace of
//                                 PA@+0x14 len@+0x18, source ptr32@+0x1C,
//                                 <4GB only; engine-parked)
//                 op > 7 -> 0x180A; router-internal mismatch -> 0x183C
//                                 (both failure-status paths)
//
//             OP6 HELPER 0x1BA8 (the copy engine) — byte-clean:
//               entry rcx = packet+0x10, rdx = waitUs (saved @orig+0x10;
//               read back later as the pacing value via [rsp+0x48]).
//               1. MmMapIoSpace (IAT 0x4050 @call 0x1BDA): PhysicalAddress
//                  = LARGE_INTEGER built from u32 @+0x28 (dstPa zero-extend),
//                  NumberOfBytes = u32 @+0x2C (count), CacheType = 0
//                  (MmNonCached); result in r12; NULL -> `mov eax,0xC0000001
//                  @0x1BE8` poison path. NOTE ORDER: the map happens BEFORE
//                  the mode gate — a mode-gate rejection STILL mapped
//                  briefly; in-run rejection checks must use a VALID dstPa.
//               2. gate @0x1BEF: `cmp byte [rdi],5` — OpData.mode @+0x10
//                  must be 5; else `mov ebx,0xC0000001` @0x1BF4.
//               3. body @0x1BFB: i=0; `cmp dword [rdi+0x1C],esi` (count
//                  @+0x2C bound); call 0x1E00 with rcx = [rdi+0x08]
//                  (u.batchHdr @+0x18); its eax != 0 -> fail.
//               4. copy loop @0x1C0F..0x1C41: rax = [rdi+0x10] = srcVa
//                  @+0x20; per byte i in [0,count): read [srcVa+i] into cl,
//                  store [rax + r10*1] — r10 is the MSVC aliasing offset
//                  (map - srcVa), so the WRITE lands on the MmMapIoSpace
//                  window; pace: if the saved waitUs u32-low != 0,
//                  KeStallExecutionProcessor(waitUs/64) per byte
//                  (magic 0x10624DD3 @0x1C26, call IAT 0x4000 @0x1C34).
//               5. MmUnmapIoSpace (IAT 0x4040 @call 0x1C54) -> sink 0x19B2.
//               NET: op6 = MmMapIoSpace(count bytes @dstPa) + optional
//               batch sub-pass + count-byte copy from srcVa + unmap.
//
//             BATCH WALKER 0x1E00 — byte-clean, and the FIRST BYTE-PROOF of
//             SendBatch's exact wire layout:
//               `xor edi,edi; mov rbx,rcx; cmp byte [rcx+0x10],dil;
//               jbe 0x1E32` — the executor's FIRST READ is headers+0x10
//               (count byte); count == 0 -> `xor eax,eax` clean-exit
//               @0x1E32 (matches the root-cause rung byte-for-byte);
//               loop body: `inc edi; movsxd rcx,edi; imul rcx,rcx,0x38;
//               add rcx,rbx; call 0x1608` — entries ABOVE the 0x38-byte
//               header, stride 0x38, count iterations; per-entry status
//               nonzero -> immediate return.
//               => sizeof(BatchHeader) = 0x38, count u8 @+0x10, N*OpData
//               starting @+0x38: the layout SendBatch already writes is the
//               layout the vendor walker executes. Also:
//               BatchHeader.count against case 0x12DB = pipeline identical.
//
//             CORRECTIONS BANKED relative to older notes:
//               - +0x00 byte = op (router input), +0x10 byte = mode (==5
//                 gate). The pre-audit "mode @+0x00" wording was wrong.
//               - op5 / op6 route swap in the session memo: 5 -> 0x19E8
//                 (CMOS), 6 -> 0x1BA8 (copy). The rung's "op6 case ~0x1664"
//                 note was already right.
//               - ioctl 0x22E000 / RVA 0x134C is a stub; the get/set
//                 select belongs to 0x22E028 @0x1355.
//
//             IAT CALL-SITE FACTS (static windows): op6 helper chain =
//             MmMapIoSpace@0x1BDA + KeStallExecutionProcessor@0x1C34 +
//             MmUnmapIoSpace@0x1C54; the 0x1C78 bulk-variant (walks
//             [rax+0x30] list, bound [rbx+0x14]) holds a SECOND MmMapIoSpace
//             site @0x1CA9; dispatch completion = IofCompleteRequest@0x157D;
//             device-init helper = RtlInitUnicodeString@0x15C2 +
//             IoCreateSynchronizationEvent@0x15D6; KeBugCheckEx@0x30C8 is
//             the single reachable bugcheck site.
//             STAGE-2 CAPABILITY VERDICT (static, live-consistent):
//               kernel-VA read   : YES  — op6 mode-5 (E-MATRIX live: any
//                                  readable canonical kernel VA)
//               phys write <4GB  : YES  — op6 dstPa (+ op3 byte path;
//                                  AWE ladder live)
//               VA -> PA convert : IAT slot EXISTS (MmGetPhysicalAddress
//                                  0x40C8) but NO audited call site — not
//                                  reachable through this op surface;
//                                  write-legs must solve VA->PA as a stage-2
//                                  design item (patch/use/restore family),
//                                  hedged by init/PAGE/INIT not being byte-
//                                  walked yet (full-binary IAT xref owed
//                                  before calling the slot dead).
//               kernel pool ops  : IAT slots exist (ExAllocatePoolWithTag/
//                                  ExFreePoolWithTag 0x4070/0x4080;
//                                  MmAllocateContiguousMemory(MSpecify,
//                                  Cache) 0x40D0/0x40D8;
//                                  MmFreeContiguousMemory 0x40C0) — audited
//                                  surface does NOT call them.
//               plain syscalls   : NONE (no MmCopyMemory, no Zw* beyond
//                                  ZwClose 0x4058 in the device-open path).
//               async/queue paths: NONE in the 30-slot IAT — no work-item /
//                                  DPC / timer APIs. The entire ioctl->0x1608
//                                  line of flight is SYNCHRONOUS (this is
//                                  the static answer to the open
//                                  queue/thread line-of-flight item: the
//                                  fire completion equals the copy
//                                  completion; the fifo-checkout in-run
//                                  fixture is now belt-and-braces, not
//                                  discovery).
//             DECODER CAP NOTE: the 40-window deep-follow cap consumed the
//             BFS before the op-handler bodies (0x1686..0x183C), the CMOS
//             executor 0x19E8, the status sink 0x19B2, and the word-op
//             subhandlers (0x262C..0x2B68) got windows; semantics banked
//             here for ops 2/3/4/5/6 rest on live validation + this router
//             table; ops 0/1/7 rest on the pre-audit asm notes. Next
//             iteration: seed the BFS from the op-router targets first.
//
// ==========================================================================
// OPSCAN ITERATION #2 MEASURED RUNG (opscan3.txt, pinned-seed walk, 24 pins
// + 40 BFS windows; route = decode-only on ioManager.sys bytes, no load):
//
//   Function family map (in-image .text):
//     0x31E0  ret=rax     CRT memcpy(dst,src,len) — unaligned prologue, qword/
//                         32x8 bulk, back-conflict check (jb 0x338A). libc
//                         memcpy compiled in, NOT RtlCopyMemory.
//     0x30E0  ret=rax     CRT memset(dst, val, len) with 0x0101010101010101
//                         spreader. libc memset.
//     0x2FE0              arg1=ecx(tag16), arg2=rdx(&4-qword params). edi=tag,
//                         cmp edi,0xB2 chain first; tail-dispatch over the
//                         params {p0,p1,p2,p3}. This is the firmware mailbox
//                         DISPATCH — hand-mixed ABI, NOT a memory service.
//     0x3042              hand-rolled asm (rbp frame, 6 args mixed reg/stack:
//                         [rbp+0x30] word, [rbp+0x38] ptr). In/out port lane
//                         (decoder stops loudly at the out-family bytes).
//                         Response probe = byte at param+0x40 & 1 (0x2F95).
//     0x2F20              MmAllocateContiguousMemorySpecifyCache(0x10000,0,
//                         0xFFFFFFFF,MmCached) -> memcpy(alloc, ctx+0x08,
//                         ctx_len) -> MmGetPhysicalAddress -> pack {u16 id,
//                         resp*, 0x534D0171} -> call 0x3042. 64KB firmware-
//                         table submit lane.
//     0x2C34 / 0x2D00     4-slot u32 array packer/unpacker + command id
//                         0xFA response handling (r14+0x14 gate) — device
//                         config state machine around the 0x2FE0 mailbox.
//     0x262C / 0x2704     contig alloc 0x20 -> memcpy -> MmGetPhysicalAddress
//                         -> {4x u16 / 4x u32 + qword PA u32} param block ->
//                         0x2FE0 -> memcpy back -> free. WORD/ DWORD tag-
//                         swap snippets.
//     0x27D4 / 0x28A8     contig alloc 0x34  ('1ISB' = mov qword,
//                         0x42534931) — SMBIOS-anchored patch submit via
//                         0x2FE0; 0x28A8 = the 0x88-frame server variant.
//     0x1C78              mode5 device-sequence lane: map ctx.u32 PA
//                         ([rcx+0x18],count=[rcx+0x1C],MmNonCached) main
//                         window; map N one-byte cached aliases from
//                         [rax+0x30] list (node: +0x08 delaySec, +0x14 Pa,
//                         +0x18 store byte); gate byte [rdi]==5; then per
//                         index: write node byte to its alias, KeStall-
//                         ExecutionProcessor(delay ~ per us), copy
//                         Lookup[i] (ctx+0x10 table) into main window[i],
//                         stall again. NOT a generic copy: PA + lane table
//                         must be pre-built in kernel ctx; SYNC (stall),
//                         unmapped at exit (both MmUnmapIoSpace sites).
//   VERDICTS superseding the older rung:
//     a) MmGetPhysicalAddress slots AUDITED (0x2678/0x2750/0x283D/0x2F65)
//        but every site converts a buffer the DRIVER just allocated,
//        immediately under a firmware submit (alloc->PA->mailbox). There is
//        NO ioctl that turns a foreign VA into a PA, and NO op hands out a
//        driver-alloc VA. => stage-2 write legs DO NOT solve VA->PA through
//        the backend; the engine stages its OWN PA-backed pages (AWE,
//        PFN<<12, guard PFNs) exactly as the live ladder validated.
//     b) 0x1C78 is NOT a bulk memcpy leg. Confirmed: mode5 + registered
//        one-byte alias lanes + Lookup-table stream. Engine keeps op6
//        mode5 (MmMapIoSpace<4GB, byte loop) as the only phys window.
//     c) Firmware mailbox family (0x2FE0/0x3042/0x2F20/0x2C34/0x2D00/
//        0x262C/0x2704/0x27D4/0x28A8/0x2B68) = DECODE-ONLY / engine-
//        FORBIDDEN, same class as op1 (ps2). Hand-mixed ABI + real firmware
//        behavior + response gating; a mapper must never touch these.
//     d) exec leg stands unchanged: ioctl 0x22E000 case 0x134C stub
//        (mov ebx,[rsp+0x30]; jmp 0x1563 — ~9 bytes patch window).
//     e) All mailbox/patch submits are synchronous (no work items/DPC/
//        timers anywhere); every stall is KeStallExecutionProcessor.
//
namespace dl
{
    struct OpData
    {
        uint8_t  op;          // +0x00
        uint8_t  _pad0[3];
        uint64_t waitUs;      // +0x08 optional post-op stall (driver reads u32 low)
        uint8_t  mode;        // +0x10 {0=r,1=w,2=or,3=and} for ops 2/3/4/5;
                              //        op6 MUST be 5 (0x1BA8 gate, decoded)
        uint8_t  idxA;        // +0x11 op5/op11 CMOS index (NOT the u32 addr slot)
        uint8_t  valA;        // +0x12 op5/op11 CMOS value in/out
        uint8_t  _padA[1];
        uint32_t addr;        // +0x14 op2 port / op3 PA / op4 packed conf addr
        union {               // +0x18 (8-byte slot)
            uint8_t  value;   //   byte ops (op 2/3/4) — in/out
            uint32_t length;  //   op7 copy length
            uint32_t ptr32;   //   op7 staged source pointer (<4GB)
            uint64_t batchHdr;//   op6: batch header VA (count byte at hdr+0x10
                              //        must be 0 => the batch pass no-ops)
        } u;
        uint64_t srcVa;       // +0x20 op6: kernel source VA. ABI-claimed "any
                              //        valid VA"; VM-observed 10/27: alias-
                              //        class accepted, ntoskrnl canonical base
                              //        rejected at the gate (0x1F, pre-copy) —
                              //        see the rung-p2 verdict note above.
        uint32_t dstPa;       // +0x28 op6: destination physical (<4GB)
        uint32_t count;       // +0x2C op6: copy byte count (= MmMapIoSpace length)
        uint8_t  _padC[0x38 - 0x30];
    };
    static_assert(sizeof(OpData) == 0x38, "ioManager op stride mismatch");

    struct BatchHeader
    {
        uint8_t  _pad0[0x10];
        uint8_t  count;       // +0x10 (u8, max 255)
        uint8_t  _pad1[0x38 - 0x11];
    };
    static_assert(sizeof(BatchHeader) == 0x38, "ioManager batch header mismatch");

    // ABI anchors from the static op-table audit: the router reads op@+0x00
    // (0x1608 movzx), the gate reads mode@+0x10 (0x1BEF cmp,==5), the helper
    // walks u@+0x18 (0x1C02 ctx = batchHdr), copies srcVa@+0x20 (0x1C0F),
    // maps dstPa@+0x28 + count@+0x2C (0x1BBF/0x1BC2/0x1BFD), and the batch
    // walker reads one count byte @hdr+0x10 walking entries from +0x38
    // (0x1E0F/0x1E1A). If any of these shifts, the wire format silently
    // breaks against the vendor binary — refuse at compile time instead.
    static_assert(offsetof(OpData, op) == 0x00, "op6 ABI: routing byte");
    static_assert(offsetof(OpData, waitUs) == 0x08, "op6 ABI: waitUs packet");
    static_assert(offsetof(OpData, mode) == 0x10, "op6 ABI: mode==5 gate");
    static_assert(offsetof(OpData, u) == 0x18, "op6 ABI: hdr/value slot");
    static_assert(offsetof(OpData, srcVa) == 0x20, "op6 ABI: srcVa");
    static_assert(offsetof(OpData, dstPa) == 0x28, "op6 ABI: dstPa");
    static_assert(offsetof(OpData, count) == 0x2C, "op6 ABI: count");
    static_assert(offsetof(BatchHeader, count) == 0x10, "op6 ABI: hdr count");

    struct ConfIo          // 22E038
    {
        uint8_t  action;      // 0 = get, 1 = set
        uint8_t  _pad0[3];
        uint32_t valueA;      // +0x04
        uint32_t valueB;      // +0x08
        uint8_t  _pad2[0x10 - 0x0C];
        void*    kernelPtr0;  // +0x10
        void*    kernelPtr1;  // +0x18
    };
    static_assert(sizeof(ConfIo) == 0x20, "conf struct mismatch");

    struct BackendIoResult
    {
        uint32_t status = 0;
        std::vector<uint8_t> out;
    };

    class IoMngrBackend
    {
    public:
        IoMngrBackend() = default;
        ~IoMngrBackend() { Close(); }

        bool Open();
        void Close();
        bool IsOpen() const { return _h != nullptr; }

        bool SendOp(OpData& op);                   // in/out: results copied back
        bool SendBatch(std::vector<OpData>& ops);   // results in-place
        BackendIoResult RawIoctl(uint32_t code, std::vector<uint8_t> in, uint32_t outSize);

        bool PhysByte(uint32_t pa, MemMode mode, uint8_t& value, uint64_t waitUs = 0);
        bool IoPortByte(uint16_t port, MemMode mode, uint8_t& value, uint64_t waitUs = 0);
        bool PciCfgByte(uint32_t bdfReg, PciMode mode, uint8_t& value, uint64_t waitUs = 0);
        bool Cmos(uint8_t index, MemMode mode, uint8_t& value, uint64_t waitUs = 0);

    private:
        void* _h = nullptr;
    };

} // namespace dl

#endif // __DL_IOMNGR_BACKEND_H__
