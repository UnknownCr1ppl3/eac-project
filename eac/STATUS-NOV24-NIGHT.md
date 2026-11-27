# STATUS — NOV 24 NIGHT (runs 111-127 + UC research pass 1&2)

## THE NIGHT'S HEADLINE FINDINGS

1. **UC RESEARCH (passes 1+2, account kian582676)**: our exact failure is
   publicly mirrored — KEVLAR (the other Unicorn kernel emulator, source
   now at refs\kevlar\) sees Oct+ builds abort with 0xC000026C after a
   designed AV while September builds complete. Full report:
   eac\UC-EAC-DEVIRT-RESEARCH.md (P1 + P2 sections). Downloads:
   eac\uc-downloads\ (ntoskrnl_kevlar.zip hash-verified, eos.sys =
   the FORTNITE 44,666,520-byte build, pilott.zip, eos.zip, lauralex
   thread JSON export).

2. **THE 61-SECOND INIT BUDGET (lauralex, closed family)**: eos.sys
   carries it — VERIFIED IN OUR FILE: the split-limb comparator at
   RVA 0xAF4640-0xAF46C8 (limbs 0x0FFFFF1C / 0x0C1DDE00 at
   0xaf4647/0xaf4655/0xaf4674/0xaf4687). Mechanism: entry-saved
   SystemTime (frame +0x308) vs a later read, delta x100 vs
   61,000,000,000 ns, overrun -> filter unregister -> 0xC000026C.
   The retail Nov-18/23 builds ROTATE the limbs (0 hits for the old
   constants). BUT: our fail path NEVER reads any clock (see 4).

3. **THE ARCHITECTURE INDEPENDENTLY CONFIRMED**: r12 ctx frames,
   0x1C0 save frame, operand staging +0x190..0x1A8, corolla spine,
   native-not-bytecode, the fold idiom = xxh_step (R10=0x6EED0E9DA4D94A4B
   in the 2025-10 verifier build; our per-site K = the current,
   unpublished generation — ALL public constants have ZERO hits in our
   builds; nobody outside has our constants either).

4. **THE FAIL PATH READS NOTHING**: zero KUSD reads (whole page, both
   views, kernel+user), zero RDTSC executions (the 0x43A951 rdtsc
   handler = unexecuted tail code in captured bytes — the earlier "3
   sites" were false positives), zero AVX/crypto/RDRAND (exact capstone
   census of 333,333 corpus instructions: pure integer arithmetic),
   zero CR8 ops, zero DriverObject/RegistryPath dereferences (the
   monitored objects show ZERO accesses). The verdict is decided purely
   by the VM's internal state accumulation over hits 1-5.

## FALSIFIED THIS SESSION (#24-#27)

#24 loader frame staging (KERNEMUL_EAC_LOADER_FRAME: the zeroed entry
    stack above the return address staged with a plausible IopLoadDriver
    chain incl. a usermode return) - same verdict.
#25 XMM low-qword seeds (KERNEMUL_EAC_XMM_SEED) - same verdict.
#26 KUSD scale 20x (KERNEMUL_KUSD_SCALE: virtual clock slowed so a 5min
    host run = 15 virtual seconds, inside the 61s budget) - same verdict
    (consistent: the driver never reads the KUSD).
#27 full 128-bit XMM seed via a staged guest stub
    (KERNEMUL_EAC_XMM_STUB: movdqu xmm0-15 from a seed block, then jmp
    entry) - executed cleanly (0 errors), same verdict.

Also: TSC_SCALE=1.0 (the crystal-consistent 2.9952GHz rate) - same
verdict (run118). The entry-image family (args, stack, XMM, RFLAGS) is
now FULLY eliminated as the seed.

## ENTRY STATE (captured, run115/124)

rcx=DriverObject 0xFFFFF80004739038, rdx=RegistryPath
0xFFFFF8000473B000, rsp=0xFFFFF8000474BEF8, [rsp]=nt+0x48F780
(PspSystemThreadStartup), [rsp+8..0x100]=ALL ZEROS, XMM all zero,
RFLAGS=0x202. The future gate-frame region [rsp-0x3B8,+0x80)=zeros at
entry. The gate slot's sentinel (0x8000000000000000 at 0x474BB40)
appeared mid-run with ZERO guest writes (watch armed, run123) and no
host constant - the fault at the gate was NON-CANONICAL (rax=
0x8000000000000000, cr2 masked to 0). The sentinel is a mid-run
VM-internal artifact, not an entry seed.

## NEW INSTRUMENTS (main.cpp/exception.cpp, all built + tested)

  KERNEMUL_EAC_LOADER_FRAME=1  - stage a plausible IopLoadDriver chain
  KERNEMUL_EAC_XMM_SEED=1      - 64-bit xmm low-qword seeds
  KERNEMUL_EAC_XMM_STUB=1      - full 128-bit xmm seeds via guest stub
  KERNEMUL_KUSD_SCALE=<f>      - virtual KUSD clock rate (61s budget)
  BP negative-offset dumps     - KERNEMUL_BP=addr:reg:len:neg
  Watcher kernel-VA guard      - WWATCH/RWATCH no longer take runs down
                                  on kernel-space ranges (the physical
                                  mirror is user-only now)

## KEVLAR SOURCE (refs\kevlar\KEVLAR\)

The reference implementation to diff: timing_spoof.cpp (KUSD updater
thread + HookTimeAccumulated host-hook-time exclusion + CPUID-cost
injection + busy-wait TSC jumps), seh_dispatch.cpp (32KB, vector 0x01
-> STATUS_SINGLE_STEP delivery + full CONTEXT construction),
insn_avx/insn_crypto.cpp (AVX/AES fixups - irrelevant for us: our path
is integer-only), per-thread engines. Its patch log from live runs:
KdDebuggerNotPresent=1, TscPerQpc=300.00 policy.

## THE REMAINING QUESTION, SHARPENED

The fail is decided by the VM state accumulated during hits 1-5 (the
resolver-call VM stretches), which consumes NONE of: KUSD, RDTSC, XMM
entry state, entry stack, arguments' contents, section view. What it
consumes: the blob's own bytecode + the ctx frame chain. The
unresolved-slot family (the battery frame's +0xD0 = 0xFFFFFFFFFFFFFFF,
the emulator's existing "poison dispatch" machinery at exception.cpp
645-825 documents the VM's 0xE0E0E0E0... poison for unresolved slots)
is the live lead: SOME resolution left +0xD0 unresolved on the fail
path that resolves on the real machine. NEXT: trace which resolver
invocation fails to fill it (the resolver stub hits 1-5 each resolve
something; the failed one's lookup key = the divergence), and the eos
differential: eos.sys passes with the SAME architecture - capture eos's
dispatcher frames (its resolver stub RVA must be found first) and diff
the vreg values at the same structural point.

## RUN LEDGER (evening)

111: battery-check regs+locals (3 dispatcher invocations, all-fail
     values captured; the algebra verified: rbx=(r8^K)*K, r8 required
     0x5E95208D3AE3C713 vs natural 0x0269C024146A70337)
112: check/store correlation (3 checks = 3 stores, none wrote the gate
     frame - each invocation has its own ctx frame)
113: 19 native [r12+0xC0] store sites - ZERO executions
114: WWATCH on the gate slot (crashed: the physical-mirror bug)
115: entry regs+stack (the full entry image, all zero/standard)
116: loader frame staged - same verdict
117: + XMM low seeds - same verdict
118: TSC scale 1.0 - same verdict
119: KUSD scale 20 - same verdict
120/121: KUSD read watches (SystemTime, then whole page) - ZERO reads
122: BP after the rdtsc handler - ZERO hits (handler never executes)
123: WWATCH on the gate slot (post-guard) - ZERO guest writes
124: entry negative-offset dump - the future gate region = zeros
125/126: XMM stub v1/v2 (encoding bugs: modrm, then rip=data)
127: XMM stub v3 - clean execution, same verdict
