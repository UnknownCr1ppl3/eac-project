# EAC Timing Analysis — Friend's IDA Dumps (EACKM.i64) — Nov 28, 2026

Source: `C:\Users\kian\Downloads\Friends eac reverse\EACKM.i64`
(EasyAntiCheat_EOS.sys, IDA base 0x180000000, 3067 named functions, friend's
deobf layer: eac_clean.py — ctx-fold / API-retarget / slot-retarget / mix-fold
/ select-fold Hex-Rays hooks).

## THE timing check — decompiled

**`MeasureCpuidRdtscTiming` @ 0x18008dcb0 (RVA 0x8dcb0):**

```c
KeGetCurrentIrql(); __writecr8(0xF);            // IRQL 15: no interrupts/sched
do {                                            // 100 iterations
    v4  = __rdtsc();
    __cpuid(1);                                 // forces VMEXIT under any HV
    v10 = __rdtsc();
    sum_cpuid += v10 - v4;                      // CPUID-bounded delta
} while (--v3);
do {                                            // 100 iterations
    v12 = __rdtsc(); v13 = __rdtsc();
    sum_bare += v13 - v12;                      // back-to-back RDTSC delta
} while (--v2);
__writecr8(CurrentIrql);
return VmEnter(&sums);                          // 0x18008DA94 -> 0x1802692DD
                                                // -> blob VM verdict machinery
```

This is the classic **CPUID↔RDTSC cycle ratio check**. The sums feed the blob
VM (`VmEnter` → `jmp rax` plate at 0x1809FC76E) — the recursive check/flag/
select state machine (STATUS-NOV24-FINAL architecture).

- No static callers: invoked from VM bodies (slot-keyed/computed calls —
  invisible to xrefs; not in the friend's runtime ept_sites trace either,
  because it calls no NT APIs).
- **This is the ONLY timing-detection function in the driver.** The 3067
  named functions contain no cross-core counter scheme, no threaded software
  clock, no VMAware-TIMER-class implementation. The timing-adjacent family:
  `ReadHvHypercallMsr`, `ReadSmiCountMsr`, `ReadApicBaseMsr`,
  `ReadMsrWithProcessorAffinity`, `TestTsxControlMsrWritable`, `EmulateSldt`,
  `DetectGsSegmentMemoryAccess` — MSR/segment probes, none timing-ratio.

## Other "timing" functions — all operational, not detection

| Function | What it does |
|---|---|
| CheckTimeoutExpired (0x1800b8f3c) | KeQuerySystemTimePrecise vs stored — work-item timeout |
| GetProcessCreateTime (0x1800dfcec) | PsGetProcessCreateTimeQuadPart wrapper |
| MatchesKnownModuleByTimestamp (0x1800fb584) | PE TimeDateStamp vs 4 allowlisted values (module recognition) |
| HashSystemTimeToString (0x18002587c) | MD5-const hash of system time to string |

## Why detectable timing anomalies do not produce an EAC ban

### 1. The check EAC runs locally is the one we fixed
Our HV's compensated CPUID = 124-175 cycles = native range for i7-11800H.
`MeasureCpuidRdtscTiming`'s ratio sees native-like sums. The remaining
anomaly (cross-core counter class, VMAware TIMER 1/84) has **no
implementation anywhere in the driver** — it's a VMAware check, not an EAC
check (obby1234: "isn't being used by EAC yet").

### 2. The init verdict provably does not consume timing
KernEmul falsification #20: KERNEMUL_TSC_SCALE=100 (TSC distorted 100x) —
SAME gate verdict. Falsification #17: live InterruptTime/TickCount — no
effect. The eos build passes DriverEntry completely in Unicorn, where RDTSC
is fully synthetic. A hard local timing-ban would fail every emulator run.

### 3. Runtime timing is telemetry, not verdict
- lolz5465az (trust 86): the CPUID timing function "is not the one they
  actually use" — the real mechanism is random RDTSC counts (hundreds to
  tens of thousands), RDTSC-based = defeated by TSC concealment
- NotATrap (trust 87): "they send rdtsc to servers and calculate on
  servers" — delayed statistical correlation, not instant kicks
- Our 34s kick was an INSTANT client-side verdict — the timing signature
  (upload + server processing) doesn't produce 34s kicks. Leading suspect
  stays EneIo64 blocklist residue (eliminated in the BYOVD path)

### 4. EAC structurally cannot hard-ban timing anomalies
Windows 11's VBS/HVCI runs millions of legit users under the system
hypervisor (CPUID = 2-5k cycles). m3tal_dragon (79): "EAC doesn't give a
rat's about virtualization anymore — they actually want it due to VBS/HVCI.
Timings aren't really used anymore for detection due to widespread Hyper-V
usage." hitome55 (66): 1+ year Intel, no timing fixes at all, no bans in
EAC/VGK — "anticheats purposefully make timing checks super lax when
hyperv is enabled". The local check catches FAKERS (impossible values), not
hypervisor presence.

### 5. The active path dissolves the question
devo.sys (BYOVD) runs no hypervisor — every timing measurement is native
by construction. The only remaining timing surface is behavioral (aim
patterns, server-side Anybrain), which no HV choice affects.

### Honest caveats
- Flag accumulation: timing anomalies feed the server-side flag pool
  (bigslim04 vs mattdevs debate) — they're tolerated, not invisible
- The 34s kick vector is still unconfirmed (probe net saw nothing)
- Single-timing-function architecture = current build; future EAC updates
  can add checks (build tracking covers this)
