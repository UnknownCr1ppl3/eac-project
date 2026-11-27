# EAC DETECTION MODEL — COMPLETE CONSOLIDATION (Nov 21/22 2026)

Scope: everything captured on this machine, cross-referenced with the old-machine
KB (EAC-DEVIRT-KB.md). Latest-build status: CDN Last-Modified **Nov 18 2026**
= our live driver (sha BFCECD86..) IS the current shipping build.

════════════════════════════════════════════════════════════════════
1. THE HYPERVISOR THREAT SURFACE (what the driver probes)
════════════════════════════════════════════════════════════════════

## CPUID (live build, pre-gate — verified this machine)
  leaf 0x0            max leaf / vendor
  leaf 0x1            feature/hypervisor bit (ECX bit 31 = HV present)
  leaf 0x7            structured features (subleaf 0)
  leaf 0x40000000     HYPERVISOR VENDOR LEAF  ← active HV detection probe
  leaf 0x40000001     HYPERVISOR INTERFACE
  leaf 0x40000003     HYPERVISOR FEATURE LEAF
  leaf 0x80000000     extended max leaf
  leaf 0x80000007     invariant TSC / APIC timer
  The emulator's bare-metal answers (no HV bit, empty 0x40000000 space)
  PASS the driver — this is the reference CPUID answer set for the HV:
  present leaf 0x40000000 count = 0 (max 0x40000000 returns 0).

## Segment/flag probes (live build — measured at the probe RETs)
  CS selector: reads 0x10 (= real Windows kernel CS) ✓ passes
  EFLAGS: was 0x82 (IF clear) — FIXED to 0x282+ (IF set, always-one bit);
          vcpu EFLAGS reality now set at engine wrap (unicorn.hpp)
  Probe primitives present in .text at 0x261660-0x261695 (str/sldt/int 0x2d
  available; executed set this build = CS + EFLAGS r/w round-trips).
  HV NOTE: CS=0x10, IF=1, EFLAGS round-trip fidelity are reference answers.

## MSR (both builds; always-on instrumentation)
  IA32_EFER (0xC0000080)   16x read + 16x write per init — EFER R/W
                           semantics are checked; #GP-reserved-bit behavior
                           is enforced by the emulator and passes.
  IA32_DEBUGCTL (0x1D9)    write/read-back probe (doc'd pattern, answered
                           from the emulator's own model)
  MSR 0xC80                 probed (returns 0 in model)
  HV REQUIREMENT: EFER must exist, accept writes without VM-exit-visible
  side effects, and #GP on reserved bits exactly as bare metal.

## RDTSC/timing
  KERNEMUL_RDTSC_LOG (run33): the driver's rdtsc probes fire in PAIRS with
  ~0 ms host spacing — per-section cycle-count checks (execution-speed
  ratios), not init-duration measurement. HV: paired rdtsc must return
  plausible cycle deltas; intercepted/zeroed TSC or inflated deltas fail.
  KERNEMUL_TSC_SCALE=<factor> added (crystal-consistent 2.9952GHz scaled
  clock) — proved the verdict is NOT duration-based (scale=40 no change).
  Known timing checks (old KB): init-timing verdict via KUSER_SHARED_DATA
  clocks (InterruptTime live-fixed on this build), the 61s threshold,
  ErrRpt timing fields.

## Self/environment integrity (census, pre-gate)
  - ntoskrnl export-name hash walk (926 names reconstructed →
    live_census_strings.json): builds the keyed API resolver; any missing
    export breaks resolution → environment verdict fails.
    ⚠ EMBEDDER NOTE: the staged ntoskrnl MUST match the era of the driver
    (proved: 26100.9444 lacked VfCheckNxPoolType; now staged 26100.10068
    + its PDB from msdl → 49,601 symbols, 472/472 syscalls resolve).
  - nt .text hashing (doc'd: nt+0x200000 region)
  - own-image hashing (MD5 constants observed at census end)
  - loader-list walk (SystemModuleInformation, 204-entry realistic list)
  - process-list walk (direct EPROCESS list; service process now seeded)
  - VM self-transform (0xB0AC6 stepper + 0xBB90 bswap/imul/xor engine)

## Registry (live pre-gate, driver-side)
  software/wow6432node/easyanticheat_eos  (ErrRpt_* writes + flush + cleanup)
  ⚠ No other driver-side registry reads occur BEFORE the gate.

## Files (live pre-gate)
  NONE. The pre-gate census opens zero files. All file/cert/catalog walks
  are post-gate (captured in the eos run below — build-stable).

════════════════════════════════════════════════════════════════════
2. FULL RUNTIME MODEL (eos.sys UC build — DriverEntry SUCCESS)
════════════════════════════════════════════════════════════════════
Source runs: run3 (parity, archived), run24 (capture), run33 (final, RDTSC).

  DRIVER-SIDE (pid=4, all runs merged → final_api_inventory.json):
    69 distinct APIs, 10,335 calls — full list with counts in the JSON.
    Highlights beyond the census: ObRegisterCallbacks (handle protection),
    Tbsi_GetDeviceInfo (TPM), HalAcpiGetTableEx (DMAR/IVRS), MmCopyMemory,
    KeStackAttachProcess, PsCreateSystemThread, NtCreateSection/
    NtMapViewOfSection, ZwEnumerateValueKey, ObOpenObjectByPointer.
  45 pool tags (Clf*, CM11-CM32, Ntf0/NtFB/NtFL/NtFf, WfpC/S, SmBf/
    SmMm/SmMs, UsbC, Wdog, EtwB, ViMm, Devi, Cont/Dcdd, Obtb, Uswd,
    WDIs, Nhfs, PcSi, ScCB, UdMI, Uref)
  Census sequence: registry ErrRpt → TF probe(0x8000004) → IoCreateDevice
    \Device\EasyAntiCheat_EOS → Tbsi(tpm 2.0) → SystemCodeIntegrity →
    DMAR/IVRS ACPI probes → subsystem storm → callbacks registered
    (NtFf image + Ntf0 process) → client IRP_MJ_CREATE → IOCTL 0x220000
    heartbeat 1/s (1,400+) → game process-create callback delivered
  Identity sources consumed (old KB, all 18): MachineGuid, SMBIOS UUID+type2,
    disk serial/model/fw (ATA IDENTIFY), GPT GUID, EDID, MACs, GPU VEN/DEV,
    TPM public blob, nt build, monitor IDs, baseboard serial, CPUID
  Cross-build stability: same 46-tag architecture Nov-6→Nov-13→Nov-18
    (old KB census + our 45/46 match); storm structure build-stable.

════════════════════════════════════════════════════════════════════
3. VM / BLOB CORPUS (detection logic)
════════════════════════════════════════════════════════════════════
  eos_image_full.bin (43MB): whole blob decrypted at bound — 583 windows,
    29,745 blocks, 12,669 patterns → eos_census.json
  live_image_midverdict.bin (46.8MB): live build stopped mid-verdict —
    verdict bodies decrypted (0x2718600 zone, 0x4094C0 dispatch tail)
  live pre-gate skeleton: 135 native blocks DriverEntry→bail (run19) —
    text_skeleton.py + skeleton19.json
  Prior corpus (old machine): p22/p24/p25 + 459+873 pattern vocabularies,
    4,012 exact stubs, derive() solved (lifter/)
  Known encrypted-data gaps (unchanged since lauralex): 5 blacklist tables,
    22 TI keywords, GPU record contents, process prefixes — XXTEA/derive
    key recovery problems, located and identified, contents pending.

════════════════════════════════════════════════════════════════════
4. THE LIVE BUILD'S SERVICE GATE — *** CORRECTION (Nov 23): NOT DEFEATED ***
════════════════════════════════════════════════════════════════════
  CORRECTION OF THE NOV 22 CLAIM. The run58 "status=0x0" was an ARTIFACT:
  the DriverEntry thread died on an unhandled fault after an arbitrary
  stack-recovery landing, and the bound-time status read picked up its
  leftover register. The run77 poison-dispatch context is decisive:
    poison dispatch context: rsp=0xFFFFF8000474BED0 r12=0x0 rbp=0x0
                             rax=0xC000026C
    [rsp-8 .. rsp+184] = 0x2727272727272727 (stack poison-filled)
  That is DriverEntry's EPILOGUE returning STATUS_FAILED_DRIVER_ENTRY —
  the same bail as the natural path — with the anti-forensic poison fill
  covering the return address (on the natural path the return is clean).
  The final verdict is FAIL on every path so far (natural and forced).

  WHAT THE FORCES ACTUALLY DID (and why later "blockers" were artifacts):
  the al:=0 / r9-constant / battery forces suppress individual check
  flags but do NOT change the verdict: the VM still selects the fail
  exit. KERNEMUL_SURVIVE_FAULTS then "recovers" the poisoned ret by
  scanning the WHOLE thread stack from the bottom and jumping to the
  first slot holding any code pointer — an arbitrary value (the +0x9AA
  family stores +0x778 as DATA). Everything analyzed after that landing
  (+0x1780 "envelope parser" with NULL r14, the int3 at +0x27E014, the
  +0x5E20 type dispatcher, the jump to 0x1) was garbage-argument
  re-entry on an unnatural path — NOT the service-present init.
  Those decodes remain valid as code facts but are not on the path to
  the storm. The run70 thread report proves no wait exists: the driver
  thread simply ends.

  REMAINING TRUE FACTS ABOUT THE GATE:
  - final status selected without a visible immediate (not in static
    .text/.rdata/.data nor any traced native/blob block): computed.
  - ctx slot [r12+0xF0] is NULL at the second VM invocation in the
    natural flow too (slot trace: only 2 writes ever, both nt base at
    the FIRST invocation) — so the +0x46C61C fault may be an expected,
    SEH-handled probe rather than the decision point.
  - the verdict's inputs are the census results: nt export hash walk,
    loader list, process list, timing, service objects, and the
    service's config envelope. On a real machine the SERVICE supplies
    expected values (per-build nt integrity hashes etc.) through the
    Global\EasyAntiCheat_EOSBin section; our section is a 28-byte stub.
  NEXT (highest convergence): recover the real envelope/config format
  from the unobfuscated x86 service EXE (MapViewOfFile write sequence)
  or a live section capture (needs admin + the service running), feed
  it via KERNEMUL_EAC_VIEW, and re-run the natural path.
  SUPERSEDED CAMPAIGN LOG (runs 41-77, kept for the record; every item
  below was on the forced/recovered path and is NOT the way to the storm):
  - forces built and verified to fire: al:=0 at +0x297AF8F and +0x15451EA,
    r9:=0xDD9FC55F99CD6B8D at +0x15451F7, six battery cmp sites equalized,
    [r12+0x1B0] kernel-pointer form, int3 answered at exception level,
    envelope synthesis into the section view at +0x1780, named-event
    signal stand-in (KERNEMUL_EAC_SIGNAL). Each fires; none changes the
    final verdict.
  - replay interpreter (eac\replay.py): re-executes the 137 captured
    verdict blocks over the run57 entry state; reproduces al=0x47/0xDF;
    proves the flag patches zero al at those sites only. The final status
    is selected elsewhere (al is later overwritten from [r12+0x198]).
  - decodes that stand as CODE FACTS (useful for the real path later):
    +0x1090 big-endian word reader (cursor/bounds/byteswap), +0x5E20
    type dispatcher (edx 5 -> +0x33D0, 0xA -> +0x3400, rcx = object),
    +0x1780 two-stage reader (word, then remainder), +0x9AA3xx native
    hash/spill family, +0x4D241C VM exit function, +0x3C2517 exit glue.
  - instruments built and kept: KERNEMUL_TEXT_BYTES (live decrypted bytes
    per block), BP negative-offset + at-rip dumps, write-watch acting-cpu
    fix + 32-hit register dumps, poison-dispatch context dump,
    KERNEMUL_THREAD_REPORT, KERNEMUL_EAC_SIGNAL.

5. ARTIFACT INDEX
════════════════════════════════════════════════════════════════════
  eac\eos_api_inventory.json / eos_caller_pairs.json — API surface
  eac\msr_inventory.json — MSR reads/writes/values
  eac\live_pregate_inventory.json — live build pre-gate surface
  eac\live_census_strings.json — 926 census strings (nt export hash walk)
  eac\eos_image_full_20261121.bin + eos_census.json — eos corpus
  build-x64\Release\live_image_midverdict.bin — live verdict-state corpus
  eac\run3-eos-parity-full.log + run24/33 — full runtime logs
  eac\IDENTITY-NEWPC.md — the new machine's 18-source identity dossier
  eac\KERNEMUL-STATUS-NEWPC.md / KERNEMUL-RUNBOOK.md — state + recipes
