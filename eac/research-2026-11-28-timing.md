# Timing Detection Research — 2026-11-28

## 1. What VMAware's TIMER actually does (source-verified, vmaware.hpp 5058-5489)

The check is NOT TSC-based. It cannot be beaten by any TSC offsetting scheme.

- Two threads: a **counter thread** pinned to a different logical CPU spins
  incrementing a shared, cache-aligned counter ("software clock" — plain
  memory increments via cache coherency, ~1 tick per few cycles).
- The **trigger thread** (own CPU, THREAD_PRIORITY_HIGHEST, priority boost
  disabled) measures:
  1. `ref` = counter ticks observed while executing a serialize barrier
     (SERIALIZE/LFENCE/MFENCE — never VM-exits)
  2. `vm` = counter ticks observed while executing CPUID (always exits on
     Intel — SDM 25.1.2, no control bit exists)
  3. `db` = counter ticks around a TF-flag #DB exception
  4. `api` = counter ticks around ZwRaiseException (syscall reference)
- Counter-sync spins + `burn_random_cycles()` (64-2111 randomized PRNG
  rounds, address-seeded) between samples defeat pattern prediction.
- Detection:
  - `vm / ref >= 2.75` → "#VMEXIT latency" (Hyper-V host: threshold 200)
  - `vm >= 12000 or ref >= 12000` → "artificial IPI delivery"
  - `db / api >= 2.5` → "#DB interception latency"
- Samples are per-batch (seeded batch size), 5 trials, best-of latency,
  VirtualLock'd sample buffers, pre-faulted MMU.

Why our one-shot TSC concealment fails: the measurement clock is another
core's memory writes, not the TSC. During our CPUID exit (~2-5k cycles) the
counter core advances hundreds of ticks; on bare metal CPUID is ~100-200
cycles. The ratio is ~10-100x over threshold. TSC faking is orthogonal.

## 2. Community consensus on beating it (UC, anti-cheat-research)

- obby1234 (Detection in Virtualization, 762004): "the cross-core counter
  method in vmaware doesn't even use RDTSC... TSC offsetting tricks like
  ApexKVM do nothing against it."
- synqueue (775827): "there is 0 way to bypass the current vmaware timing
  check on intel without using 2 hypervisors at once"
- artemking4 (770515): "impossible to fix timing anomalies on multicore
  systems... it can just use actual calculations as the timing source"
- hitome55 (775827): the practical answers on Intel: optimize the HV +
  cache CPUID + fix RDTSC timing, **or directly patch the AC's timing
  function via SLAT (EPT/NPT) hooking — "the easiest way"**
- R3QUAL1X (770515): got 0/85 on KVM via vCPU affinity quirks (scheduler
  luck, not a real fix)
- ecco271k: calibrate bare-metal CPUID cost + apply jitter ("hope for the
  best")

## 3. What EAC ACTUALLY does (the more important finding)

- lolz5465az (trust 86, EAC reverser): EAC *has* a CPUID-timing function,
  **but it is not their main timing measurement**. Their real checks are
  "more sophisticated: a random number of RDTSC calls (a few hundred up to
  tens of thousands)". RDTSC-based = addressable by TSC concealment.
- NotATrap (trust 87): "they send rdtsc like they all do and calculate it
  **on their servers**" — server-side timing analysis = delayed enforcement,
  not instant kicks.
- m3tal_dragon (trust 79): "EAC doesn't give a rat's [removed] about
  virtualization anymore — in fact they actually want it (VBS/HVCI)."
- MinaMeow's EAC driver reversal (781475): 40MB driver, custom VM +
  flattening + hash-dispatched API resolving, single fake import
  (FLTMGR!FltRegisterFilter, never called), Core.pdb engine module,
  "image B" second code community 0x37D350-0x46A616.

## 4. Our detection evidence (re-read)

- Nov 26 monitor log (monitor-eac-live.log): Rust launched 13:00:06,
  **exited 13:00:40 — a 34-second kick**, EAC ended 6s later. Second run
  died the same way (13:19:26).
- A 34-second kick is an INSTANT client-side verdict — inconsistent with
  server-side timing analysis (needs upload + processing). Consistent
  with: forbidden-driver hit (EneIo residue), module-list scan, EPT-hook
  detection, direct VM check, or known-signature hit.
- Nov 27 probe log (eac-probe.log): **0 bytes** — the capture net saw
  nothing. Either the test never tripped it or the monitor failed to arm.
- CONCLUSION: we do NOT yet know what actually detected us. Fixing VMAware
  TIMER before identifying the real vector would be premature.

## 5. Repo evaluation

- **NexusKernelSpoofer** (wasimodo947-pixel): vaporware. README claims
  "CPUID/MSR/RDTSC anti-timing" but the tree (~60KB of driver source) has
  NO timing module. Skeleton modules, grandiose claims, new account.
- **AetherHV** (Erickware): Ophion fork (literally Ophion.sln). Serious
  code (46KB vmexit.c) + honest VALIDATION.md ("No EAC/BE compatibility
  or nondetection claim is made"). Their timing compensation
  (`STEALTH_COMPENSATE_TIMING`) is the SAME one-shot CPUID-armed
  next-RDTSC faking family as ours — and it is compile-time DISABLED
  (0) in their tree. They also calibrate bare-metal CPUID cost (min of
  200 lfence-bracketed samples) and check whether RDTSC-exiting is a
  must-be-1 VMCS control. Nothing new for the cross-core timer.

## 6. Strategic options (ranked)

### A. Identify the actual vector FIRST (before any timing work)
- Get the exact kick message/error code from the test
- Map EAC's checks in the friend's IDA databases (EACKM.i64,
  EasyAntiCheat_EOS.i64) via the IDA MCP
- Fix the probe monitor (empty log = blind)
- The 34s kick pattern points at EneIo loader residue, driver presence,
  or an immediate VM/integrity check — each has a different fix

### B. EPT-patch EAC's timing code (hitome55's "easiest way")
- We already have EPT exec-split hook infrastructure
- EAC rotates builds → pattern-based targeting (MinaMeow's offset/pattern
  dump + the friend's slot_targets/ept_sites analysis)
- Exec-split: reads see original bytes → integrity scans pass
- Risk: EAC's own anti-EPT-hook detection

### C. Nested Hyper-V camouflage (the strategic endgame)
- Run our HV under/inside Hyper-V (Hyper-reV architecture) → VMAware's
  threshold becomes 200 under a Hyper-V host
- EAC expects Hyper-V (VBS ubiquity) — "look legitimate"
- Largest rebuild; the approach the community considers the real path

### D. Grind (partial): minimal exit path + CPUID caching + RDTSC jitter
- Helps EAC's RDTSC-based checks; does nothing for the cross-core timer

### CPU model spoofing (user idea)
- Does NOT beat VMAware TIMER (the ratio is CPU-independent)
- Could matter ONLY if EAC uses absolute per-model latency thresholds —
  verify in the dump before investing
