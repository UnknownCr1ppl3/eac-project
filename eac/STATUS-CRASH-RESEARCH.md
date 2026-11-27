# CRASH SAGA RESEARCH SUMMARY + FINAL STATE (2026-11-26)

## The crash saga - 9 crashes, fully decoded

CONFIRMED mechanisms (dump forensics + exit-ring telemetry):
1. Entry-failure retry loop (0x80000021, invalid guest state): the handler
   dispatched entry failures as normal exits, advanced RIP (undefined for
   entry failures) and retried the SAME invalid state at ~250k iterations/sec.
   The guest never executed again; clock starved; 0x101 with INVALID_CONTEXT.
   In one crash: the guest had already crashed (KeBugCheckEx called from
   guest-mode driver code = corruption from the PreHvDriver UAF) and the
   entry failure at KeBugCheckEx masked the real crash code.
   Ring: 11.6M iterations x ~4k cycles = ~19 SECONDS of looping (the 180ms
   is the watchdog DETECTION window, not the loop duration).
2. Zombie comms thread (PreHvDriver freed while its thread ran on it).
3. ThreadStartWrapper dangling stack write (bRunning=false through a dead
   frame - one byte of random kernel stack corruption per thread exit).

FIXES (all in the current build):
- Entry failure => fail-fast: snapshot 12 VMCS fields + immediate
  KeBugCheckEx(0xE0E00001). No retry, no RIP advance, no state mutation.
- PreHvDriver image: left mapped (no zero/free while the thread lives).
- ThreadStartWrapper: no post-exit writes through the dead Thread object.
- InjectPendingExceptions: RTM bits cleared when arming BS (BS+RTM =
  invalid guest state); NMI/SMI blocking no longer blanket-cleared (only
  MOV-SS, which is semantically consumed by RIP advance). STI blocking
  left alone (BS + STI-block is spec-VALID state per SDM 26.3.1.5).
- UAF + corruption fixes above.
- Telemetry ring: per-core last 8 exits [rawReason, rip, qual, tsc] +
  entry-fail snapshot, survives into MEMORY.DMP.

REMAINING unknown (22:54 crash): plain 0x101, hung core 10, fail-fast did
NOT fire => the hang did not go through the entry-failure path. Sol's
leading hypothesis: root-mode stall or leaked interrupt priority (a
handler path blocking with IF=0). The ring from the 22:54 dump
(driver base FFFFC180C3740000, core 10 ring at vGuestStates+10*0x223b8+
0x22248) discriminates: exit-train (guest progressing => APIC priority
issue) vs ring-stops-mid-handler (root stall) vs entry-failure signatures.

## The EAC picture (UC research, Nov 2026)

- EAC does NOT hard-flag virtualization (wants Hyper-V for VBS/HVCI).
- EAC's timing check: simple RDTSC-bracketed CPUID (XCHG-CPUID-XCHG,
  ~100 iterations to tens of thousands) - NOT the cross-core counter.
  Our budget-capped TSC offsetting handles exactly this.
- Cross-core counter (VMAware TIMER): measures another core's counter
  progress during CPUID via cache coherency. Not beatable on Intel
  (exit cost physically visible; "impossible without suspending the CPU
  for the VMEXIT duration"). Not used by EAC yet - future threat.
- hyper-reV's detection: ADDING handler cost to every CPUID exit.
  Our handler adds only key-check + __cpuidex + RIP-advance.
- Community pragmatic advice: expose the hypervisor, look benign, don't
  match cheat-hypervisor signatures (rather than hide).
- VMAware single-step/blockstep tests (the crash triggers): set TF +
  MOV-SS shadow then CPUID - "buggy hypervisor traps here" per VMAware
  source comments. Our handling delivers the #DB at the correct boundary
  (pop rbx = the instruction after the emulated CPUID) per Sol review.

## Strategy decision pending
1. VMAware-stability: the crash-fix build is ready; one more VMAware run
   either survives or produces the discriminating dump.
2. EAC-facing: consider testing directly against Rust+EAC (EAC's CPUID
   load is ~1000x lighter than VMAware's storm; the simple timing check
   is already handled). TPM attestation remains the real wall (later).
3. Perf: the "PC feels slower" issue = CR3-exit tracking overhead
   (VMCALL_ENABLE_CR3_EXIT machinery) - optimize after stability.
