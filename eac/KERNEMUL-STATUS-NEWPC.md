# KERNEMUL STATUS — new PC (Nov 21-23)

## HEADLINE (Nov 23, CORRECTED): THE LIVE NOV-18 DRIVER'S GATE IS *NOT* DEFEATED
The Nov-22 "status=0x0" (run58) was an artifact: the DriverEntry thread
died after an arbitrary stack-recovery landing and the bound-time status
read picked up its leftover register. run77's poison-dispatch context is
decisive: rax=0xC000026C, r12=rbp=0, stack poison-filled (0x27..) — that
is DriverEntry's epilogue returning STATUS_FAILED_DRIVER_ENTRY. The final
verdict is FAIL on every path (natural and forced). The forced-path
"post-gate blockers" (+0x1780, int3, +0x5E20) were garbage-argument
re-entry after the recovery jumped to an arbitrary stack value.
See EAC-DETECTION-MODEL-COMPLETE.md section 4 for the full correction.

## POST-GATE CHAIN (runs 59-68, each blocker decoded from executing bytes)
1. +0x1780 = a BIG-ENDIAN WORD READER (+0x1090: cursor/bounds/byteswap/
   store) — the KB's envelope parser. Its payload pointer (r14) arrives
   NULL (our section is a stub) and the caller's out buffer (rbx) is an
   unmapped odd pointer. Fix: envelope synthesized into the section view,
   mapped out buffer, cursor 0 → THE ENVELOPE PARSE SUCCEEDS (run66).
2. INT3 (0x80000003) at +0x27E014 — the documented probe; unclaimed on the
   diverted path. Code hooks never see it (raised at translation) →
   answered at the EXCEPTION level (pc+1) → 0 unhandled faults (run68).
3. The driver then goes IDLE at 0% CPU with no logged wait → blocked in
   the REAL mapped nt wait code on the named service events (not an
   emulator API). Fix in build: KERNEMUL_EAC_OBJECTS=1 + KERNEMUL_EAC_
   SIGNAL=<ms> (host-side service stand-in signalling the named events).
   Also exposed: the SURVIVE_FAULTS recovery catching a poison-pointer
   execution (0x2727272727272727) and unwinding — the old KB's
   "2-point surgical recovery", reproduced.
NEXT: run69 (eac\run-storm.ps1) with OBJECTS + SIGNAL → the init storm →
full capture of the latest driver's API/tag/MSR/RDTSC surface.

## GOAL SESSION RESULT (against "no gap + latest driver fully outlined")

THE GATE ATTACK (this session, runs 41-49): the verdict's check structure
DECODED FROM EXECUTING BYTES (KERNEMUL_TEXT_BYTES — reads decrypted code as
it runs): five-flag OR+mask gate at 0x297A7AE, constant-cmp at 0x15451F7,
verdict store [rbp-0x110]; failing values measured; KERNEMUL_EAC_FORCE
built and fires (diverts the flow) — the bail survives via additional
contributors; final exit function = blob 0x4D241C. All corpora for the
inversion banked (run44/49 block+bytes logs, verdict_executed_path.json).
15 environment hypotheses falsified in total. The inversion = the lifter
predicate campaign (next session, everything staged).

CAPTURED (evidence: eac\EAC-DETECTION-MODEL-COMPLETE.md + the JSONs):
- Hypervisor threat surface, live Nov-18 build (confirmed current via CDN
  Last-Modified Nov 18): CPUID (0,1,7,0x40000000/1/3,0x80000000/7),
  MSR (EFER x20+20, DEBUGCTL, 0xC80), RDTSC PAIRED probes (cycle-ratio
  checks), self/nt hashing, loader+process walks, full elimination matrix
- Full runtime model (eos.sys build, DriverEntry SUCCESS): driver-side
  69 APIs / 10,335 calls (final_api_inventory.json), 45 pool tags,
  complete census sequence, ObRegisterCallbacks/Tbsi/DMAR-IVRS/MmCopyMemory
- Blob corpora: eos_image_full (43MB whole-blob-decrypted, 29,745 blocks,
  12,669 patterns), live_image_midverdict (46.8MB, verdict bodies
  decrypted), live_image_final (44.7MB)
- 926 census strings (the nt-export hash walk), new-PC identity dossier

THE ONE OPEN ITEM (honestly): the live build's post-gate init storm is
behind its service gate, whose verdict computes in blob VM bodies
(0x2718600 aggregation, fail flags on body-local stack scratch). EVERY
environment input hypothesis was tested and eliminated (11 falsified —
see the model doc's gate section). Closing it = lifter campaign on
live_image_midverdict.bin (bodies decrypted there; the corpus + all
instrumentation for it are banked). NOT a hypervisor blocker: on a real
machine the real service exists and the gate passes; every HV-relevant
probe is pre-gate and captured.

## ENVIRONMENT FIXES LANDED TONIGHT
- current ntoskrnl 26100.10068 + msdl PDB staged (49,601 symbols,
  472/472 syscalls resolve — the repo's .9444 lacked exports the live
  build needs, e.g. VfCheckNxPoolType)
- current hal/kd/win32k/cng/ci/fltmgr/ndis/tbs/wdfldr staged
- KERNEMUL_EAC_SERVICE_PROC (service process seed)
- KERNEMUL_TSC_SCALE (crystal-consistent scaled rdtsc)
- live KUSER InterruptTime/TickCount

## RUN LEDGER (goal session): run25-35 — verdict-region captures,
svc-proc/modules/newnt/pdb/tsc experiments (all gate-input eliminations),
run33 eos final (RDTSC), run34 live final (44.7MB dump).

## THE HEADLINE
**eos.sys (UC build) runs COMPLETE in the emulator on this machine:**
DriverEntry returns STATUS_SUCCESS after the full service handshake —
client IRP connect, 1,377+ IOCTL 0x220000 heartbeats, 45 pool tags,
subsystem storm, game process-create callback delivered. This EXCEEDS the
old machine (its DriverEntry never returned in 40-min runs).

**Live Nov-18 driver:** census runs (~90s, 1,642-item native loop), then a
NEW pre-identity service gate bails with 0xC000026C. The entire native
decision path is now TRACED AND MAPPED (below) — a tractable RE campaign,
not a mystery.

## ROOT CAUSES SOLVED TODAY
1. Host 0xC0000005 crash = MSVC 14.52 optimizer bug in pe::image::exports()
   (ranges lambda → garbage index). Rewrote as plain iterator class. /O2 OK.
2. eacclient.exe loader double-fault = missing unicorn patches (removed
   during crash isolation). All 4 patches + RAPTORLAKE restored.
3. EAC_SERVICE check_va was hardcoded to old-machine base → now resolves
   the loaded module base dynamically (+KERNEMUL_EAC_SERVICE_RVA).
4. KERNEMUL_DUMP multi-range + 64MB/range; per-block text tracer added
   (KERNEMUL_TEXT_TRACE=<module>:<rva>:<rva>[:per-block-cap]).

## NEW INSTRUMENTS BUILT
- view read/write watch armed at EAC_SERVICE materialization
- gate frame logger (pc/r12/rax/rbx/rbp + ctx slot read/write)
- KERNEMUL_TEXT_TRACE per-block-capped native .text tracer
- lifter tools: live_census.py, gate_disasm.py, text_disasm.py,
  text_analyze.py, skeleton19.py, live_slots.py, slot_window.py, read_name.py

## LIVE BUILD GATE ANALYSIS (Nov-18, 46.5MB, sha BFCECD86..)
- blob: RVA 0x38C000-0x2C95000 (43.2MB); pdata: 1,515 native + 4,003 blob funcs
- gate fault: +0x46C61C null-deref (RCX=0 from ctx slot [r12+0xF0]);
  SEH scope rva=0x46C61C, handler +0x46C63B; bail ~6s later
- EAC_SERVICE view/slot/tail/state variants: verdict UNCHANGED — the view is
  never read. The verdict is computed BEFORE, in native .text.
- Executed native path (run19 skeleton, base 0x1A2B000 with OBJECTS on):
    0x2832F8 DriverEntry -> 0x2832C8 thunk -> 0xB0E08 init
    -> 0x1EA20F -> 0xC8CE8 -> 0xB40F -> 0x101778 -> 0x1A9D99(resolver)
    -> 0x2486D6 -> 0x1A72F1/0x1A6D9E..0x1A73A7 (setup fn)
    -> census loop: 0xB0AC6 stepper x39,951 + 0xBB90/0xBC06 transform
       (string-decrypt: bswap/imul/xor chain) + 1,642 iterations of the
       ~40-block census body (0xBA16..0x179C79)
    -> 0xC354 keyed tail-jmp (per-site multiplier + .data ptr)
    -> 0x7D5A1 (+7s) -> 0x215CD8 (+16s) -> 0x1D4B50 cascade (0x3A3A7,
       0x28310F..0x283156, 0x4E23, 0x7BE0F, 0xE3BE2..0x11BBC0)
    -> 0xB3624 -> 0xB368A -> 0xB370A (splitmix64 verdict mixer, +49s)
    -> 0xB37C8 (epilogue) -> 0x23260A CLEANUP EXECUTOR:
         keyed call #1 -> 0xB40F (helper, 11ms, ok)
         builds 20B name from .rdata 0x2E2120 (obfuscated const, verbatim copy)
         keyed call #2 -> 0x1A9D99 resolver (6s) -> RAX = nt+0xADFA00
           = RtlDeleteRegistryValue  ← THE VERDICT: cleanup
         -> 0x2326E8..0x232981 chain -> ErrRpt_* deletes -> 0xC000026C
- THE DECISION COMPUTE: the 49s mixer chain 0xB3624..0xB370A (input = census
  results) and/or the 6s resolver call at 0x2326E5. Next-session targets:
  * BP INSIDE 0xB370A mixing chain with operand dumps
  * keyed-call resolve map: which .data slots feed [rip+0xed2f9]/[rip+0xed2a7]
  * compare against eos.sys's WORKING post-census path (its +0xF0 = DriverObject
    written by entry glue 0x362028; live build's second VM frame has +0xF0=NULL —
    the entry glue of the post-census invocation is skipped/failed)
- NOTE: base shifts +0x4000 when KERNEMUL_EAC_OBJECTS is on (boot objects
  allocated before the driver). No-OBJECTS base 0x1A27000, OBJECTS 0x1A2B000.

## RUN LEDGER (this session)
run3  eos+client parity: SUCCESS (DriverEntry 0x0) — archived
      eac\run3-eos-parity-full.log (3.6MB, 24,429 caller-named API lines)
run4  live gate discovery: +0x46C61C (no-service signature)
run5-13 service-emulation iterations (view/slot/SEH mechanics understood)
run14 live slot trace: census = 29 blocks, ends with MD5 constants
      + nt+0x15F7B8 + tick — env/self-integrity hash phase
run15 eos slot trace: +0xF0 = DriverObject written at entry glue 0x362028
run16 tail pattern: no effect
run17 InterruptTime/TickCount live (kuser clocks) — no effect on verdict
run18 text trace (global cap): census = 84 blocks, transform hot loop
run19 text trace (per-block cap): FULL skeleton DriverEntry->bail (135 blocks)
run20-21 BP base mistakes (base shift lesson)
run22 BPs on the cleanup executor: call #1 -> 0xB40F ok; call #2 -> 0x1A9D99
      resolver returns RtlDeleteRegistryValue = the bail verdict
run23 IN FLIGHT: eos.sys full capture (1h bound): whole-image dump at bound
      + 600K slot trace + thread stacks. eos base 0x1A27000,
      image 0x1A27000-0x450E000 -> eos_image_full.bin

## NEXT STEPS
1. run23 landed early (callback delivery hit a re-encrypted blob page under
   10x slot-trace slowdown — timing lesson). run24 = clean capture:
   **eos_image_full.bin 43MB at bound, 583 decrypted windows = whole blob,
   29,745 blocks / 12,669 patterns -> eos_census.json** (archived as
   eac\eos_image_full_20261121.bin + eos_census.json).
   NOTE: 0-common vs old-459 = signature-format mismatch in the old sigs
   file (114-common vs new13 proves real overlap) — recalibrate sig_of
   against the old corpus format before trusting cross-build diffs.
2. caller_api_names.py over run3 + run24 logs -> function naming
3. live-build gate: RE the 0xB3624..0xB370A mixer inputs (BP + operand dumps)
4. b.dll usermode VM lift (port lifter to r12-VM ABI per HANDOFF step 3)
5. callback delivery timing: deliver only while DriverEntry's VM windows are
   active (run3 timing); under heavy instrumentation, stretch the arm time.

## ARTIFACTS (eac\)
eos_image_full_20261121.bin  43MB whole-image bound dump (storm state)
eos_census.json              block/pattern census of the decrypted blob
run3-eos-parity-full.log     3.6MB parity run (24,429 caller-named API lines)
run24-capture.log            3.7MB capture run log
IDENTITY-NEWPC.md            new-PC dossier (+ identity-capture\ raw)
KERNEMUL-RUNBOOK.md          run recipes for all configurations

## SERVICE EXE RE BREAKTHROUGH (Nov 23 evening - new session)
Decoded the real envelope semantics from the unobfuscated x86 service EXE
(Ghidra project EACService; svc_decomp.c; svc_dis*.py):

Section init fn @ svc+0x243C0 (this={+0 section h, +4 map h, +8 view, +0x10/14/18 events}):
- CreateFileMappingW(-1, SDDL AU=GRGWGX, PAGE_RW, 0, 0x6000000, Global\EasyAntiCheat_EOSBin)
- MapViewOfFile; header writes: +0=1 +4=0x6000000 +8=0x90000 +C=0x10005 +10=0 +14=0 +18=0
- 3 manual-reset events: EOSEventModule/Driver/Game (same SDDL)

Module staging fn @ svc+0x246F0 (fires on EventModule):
- +0x18 = module byte size; validates <= 0x5FFFFE4
- DECRYPTS view+0x1C IN PLACE with the same backward-additive cipher
  (identical math to the CDN decryptor - inline at svc+0x24B70..0x24C00)
- GetServicePath -> writes DECRYPTED image to EasyAntiCheat_EOS.sys on disk
  (CreateFileW retry x3 on sharing violation, 5s sleeps, names the locker)
- verifies via svc+0x23AA0 (readback/hash, this+0x20), then SCM create/start
- on success: view+0x14 = 1; SetEvent(EOSEventDriver)

Game flow (post-driver wait loop, fires on EventGame):
- reads view+0x10 = GAME PID; OpenProcess(0x101000); hands to svc+0x4253E0

=> AT DRIVERENTRY ON A REAL MACHINE THE VIEW = header(28, +0x18=module size)
   + THE FULL DECRYPTED DRIVER IMAGE AT +0x1C. Our stub had 28 bytes only.
   The driver can hash its delivered image vs itself - that input was
   NEVER fed (KERNEMUL_EAC_PAYLOAD now implemented in exception.cpp).

Also: section SDDL grants Authenticated Users R/W/X => a plain user dump of
the live section is possible whenever the service runs (eosbin_watch.py
armed - polls and auto-dumps Global\EasyAntiCheat_EOSBin with change tracking).

## RUN81 (Nov 23 evening): SECTION-PAYLOAD HYPOTHESIS FALSIFIED
Config: natural path (no FORCE), SERVICE=1 + PAYLOAD=full decrypted live
driver image at view+0x1C (46,498,968 bytes, header +0x18=count) - the
exact real-machine DriverEntry view state per the service RE.
Result: gate fault at +0x46C61C -> view into [r12+0xF0] -> SEH EXECUTE_HANDLER
-> 6.0s decision window with ZERO view reads (not even view[0]), ZERO API
calls, ZERO faults -> RtlDeleteRegistryValue(ErrRpt_ServiceState) ->
status 0xC000026C. Same verdict.
CONCLUSIONS:
- The Nov-18 gate tests ONLY the slot non-NULL. The view content is not
  consumed in the verdict window (contradicts old-machine pa8 for Nov-6
  build - build behavior changed).
- Verdict inputs are census-internal state only. Remaining route to the
  storm: the lifter campaign on live_image_midverdict.bin (as documented),
  or the real-service diff (eosbin_watch.py armed for next Rust launch -
  the live section dump still matters for the POST-gate protocol).
