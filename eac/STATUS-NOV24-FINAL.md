# STATUS — NOV 24 FINAL (runs 95-110)

## THE SESSION'S CENTRAL RESULT

The EAC driver (all retail builds: Nov-6, Nov-18, Nov-23) is a recursively
self-checking obfuscated state machine. At EVERY level:

    check:   vreg values vs baked constants  (cmp / xor / or chains)
    flag:    setne -> 0/1
    select:  value = (base + flag*delta) or (base + flag) then *K + ...
             -> real value if flag=0(pass), garbage if flag=1(fail)

The garbage PROPAGATES: a failed check early makes [r12+0xC0] garbage (the
"sentinel" 0x8000000000000000), the gate probe faults, the gate consumer
packs garbage, the battery's hash checks fail, the verdict selects cleanup
(RtlDeleteRegistryValue) and DriverEntry returns 0xC000026C.

THE PASS REQUIRES THE GENUINELY CORRECT VREG STATE - there is NO local
force shortcut (proven by experiment, see runs 99/102/107/110 below).

## LINEAGE RESULT (the environment is EXONERATED)

  eos.sys (UC build, 2wk old)  : PASSES in the FULL env (run109: ErrRpt ->
    TF probe 0x80000004 @+0x3D198C -> pool census -> BP trap 0x80000003
    @+0x365CF8 -> IoCreateDevice('\Device\EasyAntiCheat_EOS') -> Tbsi ->
    subsystem storm -> IOCTL servicing -> run completes)
  EasyAntiCheat_EOS_nov6.sys   : FAILS same env (run108, 0xC000026C)
  EasyAntiCheat_EOS.sys Nov-18 : FAILS (all runs)
  EasyAntiCheat_EOS_Nov23.sys  : FAILS (runs 89-92)

=> The retail builds' init state machine diverges in the emulator between
the ErrRpt telemetry writes and the census. The retail TF-probe stage is
NEVER REACHED (zero 0x80000003/0x80000004 events in retail runs; eos uses
them as core control flow). KB line 88: "Census sequence: registry ErrRpt
-> TF probe(0x8000004) -> IoCreateDevice".

## FALSIFIED THIS SESSION (#20-#23)

#20 TSC scale (run100, KERNEMUL_TSC_SCALE=100): same verdict.
#21 gate probe success (run99 GATE_RESUME, run110 GATE_REWIND): the probe
    reads view[0] naturally (trace proves block 0x46C614 re-executed, zero
    exception dispatches) - SAME verdict. THE GATE IS ELIMINATED.
#22 whole-view read watch (run101): ZERO reads across the entire 96MB view
    in every configuration. The driver never consumes section content.
#23 battery slot force (run102/103, [r12+0x58]:=the solved pass form of the
    r9 check): the battery has 3+ MORE hash constraints (checks A/B/C/D/E)
    on the same slot - single-equation inversion insufficient (and the
    system is brute-force-hard: 2^64).

## THE VM ARCHITECTURE (decoded this session)

- The "blob" blocks are PLAIN x86-64 (on-disk at 0x38C000-0x2C50000 is
  readable; the gate 0x46C61C disassembles directly off the file).
- Frames: r12 = ctx frame ON THE KERNEL STACK (thread 168's stack: frames
  at 0xFFFFF8000474BA80 / 474BCC0 / 474BCF0 / 474BEC8, deterministic).
  Slots: +0x00 accumulator, +0x58 frame-chain ptr (VM-enter plates store
  r12 there), +0xC0 "view ptr" (sentinel when failed), +0x190 cursor,
  +0x198 state byte/packed, +0x199 view ptr, +0x1A0/0x1A1 packed/flag,
  +0x1A8 gate-consumer output, +0x1B0 battery ptr (r14).
- VM-enter plates (0x38C6D6/0x38C6F9/0x38C708/0x38C724 etc.): mov rsp,r12;
  call 0x38C3A4/0x38C005; lea rsp,[rsp+/-0x1C0]; jmp <blob>; call [rsp+8]
  = the native-call trampoline (API ptr at [r12+0x1C0]).
- VREG FILE: dispatcher blocks (0x9AA31C family) keep r14=[rbp-0x68] as a
  local register-file base; vregs at [r14 + hash*flag] - the flag-gated
  INDEXING selects different vregs on fail.
- The sentinel (0x8000000000000000 in [r12+0xC0]) = the fail form computed
  at 0x9AA31C+0xE72: setne dl from 'or rax,rcx' (3-way const check on
  rbx/r11/r12-at-that-point vregs); rcx=(0xf5c025e4a8584b00 + (0x925dd58c90
  ef62^r10)<<8 - rsi + dl) * r13 + rsi -> stored.
- The keyed resolver stub 0x1A9D99 = a VM-enter plate (jmp 0x469017); the
  "native side" 0x1A9DDC NEVER EXECUTES (run98: zero hits). 6 resolver
  hits per run; hit 6 is the last before the cleanup.
- The battery (0x1544991, >=4KB block): fold-hash checks
  F_i(x)^F_2(x)==C_i, x=[r12+0x58]; fold(h,K)=(h^((h>>32)>>(h>>60)))*K
  (INVERTIBLE per-h, but the check system on x is overdetermined).
  Natural x = 0xFFFFF8000474BEC8 (the resolver's frame - machine-specific!)
  -> ALL checks fail (sim_battery.py).
- Fork plate 0x401BD0: +0 jmp 0x1544991 (battery), +5 jmp 0x15458AE
  (never-executed branch). Redirect 0x401BD0->0x15458AE (run107): 3 new
  blocks decrypt and run, then a GARBAGE computed jump crashes - the
  continuation arithmetic needs the correct hash state (landing =
  r14 + hash*flag only valid for the real state).

## DRIVER THREAD TIMELINE (retail fail, natural)

  DriverEntry -> hit1 (+30ms) -> hits 2-4 (seconds apart, NO native calls)
  -> ErrRpt writes (ServiceState=0, base, size, FILETIME) -> hit5
  -> ~2min VM compute (sentinel computed here: 0x9AA31C/0x9AAAFD)
  -> gate fault at +0x46C61C (probe of sentinel) -> hit6 -> 12s VM
  -> RtlDeleteRegistryValue(ErrRpt_ServiceState) -> 0xC000026C.
  Zero registry READS, zero section-view reads, zero TF/BP traps.

## NEW EMULATOR TOOLS (built this session, all in main.cpp/exception.cpp)

  KERNEMUL_EAC_GATE_RESUME=1   - materialize view, fill [r12+0xC0], rax,
                                 rip rewind (KERNEMUL_EAC_GATE_REWIND, def 8)
  KERNEMUL_EAC_SLOT=rva:off:val[,..] - force a ctx slot at a block entry
  KERNEMUL_EAC_REDIRECT=from:to[,..] - redirect execution at a block
  KERNEMUL_BP_MAX=n            - BP hit cap (was hardcoded 8)
  Whole-view page-dedup read/write watchers (exception.cpp)
  KERNEMUL_EAC_VIEW now full-96MB capable (run92)

## REAL-MACHINE ORACLE DATA

  Real registry ErrRpt (live session, SUCCESS-path): LastInitTime
  134399936919825856, Info1 = 18446735291970551808 (base ptr), Info2
  45649920 = 0x2CA6000 (matches the emulator's own write!), no
  ServiceState (deleted = success), ProductId/SandboxId/DeploymentId/
  BuildId 14295, LastUnloadDuration 7282.

## NEXT MOVES (staged)

1. THE BACKWARD WALK (primary): from the sentinel origin
   (0x9AA31C's 3-way const check on rbx/r11/r12 vregs at 0x9AB146),
   trace WHICH vreg values are expected (the constants:
   0x1d10ff37d9391a7c, 0x2e2626c22cbc758, 0x4207621a43ba79e6) and walk
   the vreg-file chain backward (dispatcher blocks 0x9AA31C/0x9AAAFD,
   4KB captured in run106) to the first divergence. The vregs derive from
   the VM-enter plates' frame chain (frames written by hits 1-4's
   resolver calls).
2. The eos.sys differential at the SAME structural sites (eos passes; its
   dispatcher blocks are the same architecture - find eos's equivalent of
   0x9AA31C and see what ITS vregs contain at the same stage).
3. The hits 1-4 resolver calls: what do they "resolve" (no native calls
   follow them)? Their frames (0x474BCxx/0x474BEcx) hold the vreg seeds.
   BP at the resolver stub with frame dumps captured hit 6's frame
   (0x474BEC8) - hits 1-5's frames are the upstream state.
4. CPU-semantics audit: if the vreg chain's inputs are all environment-
   real (19+4 falsifications), the divergence may be an instruction
   semantics difference (unicorn vs real HW) amplified by the hash chain.
   Candidate audit: run the traced block sequence in a second emulator
   (replay2.py) and diff the vreg values block-by-block against the trace.

## FILES

  eac/STATUS-NOV24-LATE.md      - earlier today (runs 81-94)
  eac/RESOLVER-DECODE.md        - resolver mechanism (superseded: native
                                  side never runs; stub = VM-enter plate)
  eac/dis_battery_full.py       - battery block disasm (0x1544991)
  eac/sim_battery.py            - the check algebra simulation
  eac/dis_sentinel_writers.py / dis_sentinel_origin.py - the sentinel path
  eac/find_slot_writers2.py     - ctx-slot writer locator (all encodings)
  eac/dis_gateconsumer_full.py  - the gate consumer 0x103A887
  eac/eos_timeline.py           - eos pass-path native-call census
  eac/run95-110 .ps1            - this session's run recipes
  run106-batteryfull.log        - THE corpus: 399 blocks x 4096 bytes
                                  (in-memory form) + the battery frame dump
  run107-redirect.log           - the never-executed branch's first blocks
