# NOV 24 SESSION — THE NATURAL DECISION CHAIN FULLY MAPPED

New runs 81-88, logs archived in eac\. New emulator knobs (src/, built):
- KERNEMUL_EAC_PAYLOAD (exception.cpp): real envelope payload at view+0x1C
- KERNEMUL_MODULES_REAL (process.cpp): real file PE headers at seeded DllBases
  (223/226 resolved from the host machine)
- KERNEMUL_EAC_LANDING=<delta> (main.cpp): adds delta to rax at the verdict's
  final 'jmp rax' (driver RVA 0x185B281)
- KERNEMUL_TEXT_BYTES=<n> (main.cpp): per-block byte-capture length (0x1000 used)
- real_modules.txt: the machine's ACTUAL 226-entry loader list dumped live
  (dump_real_modules.py) and staged via KERNEMUL_MODULES

## HYPOTHESES FALSIFIED (cumulative #16-#18)
- run81: section payload — ZERO view reads in the decision window
- run82: real loader list (names/sizes/paths/load-order) — same 0xC000026C
- run84: real PE headers at every DllBase — same 0xC000026C
Every environmental input is now real or proven irrelevant. The verdict's
remaining input class is self-state (mutated-image hash) or emulator fidelity.

## THE DECISION CHAIN (run86 natural trace, parse_nattrace.py)
    ... -> 0x417112 -> 0x185B245 [final block: v=[r12]; [r12]=0x5e5b49d3b912eead+v;
    [r12+0x1A0]=0xf21f918e8df36ee0+v; L=0x3c027778a6735941+[r12]+[r12+8]; jmp L]
    -> 0x39074D = STUB PLATE: +0 jmp 0x4d241c(exit) | +5 native-call trampoline |
       +0x16 jmp 0x27349 | +0x1B jmp 0x274a4 | +0x20 jmp 0x26658 | ...
    -> 0x4D241C exit function -> 0x4D2D18 -> 0x3C2517 exit glue -> cleanup.
run85 (LANDING=+5): the hook FIRES ON THE DECISIVE PASS (rax=base+0x39074D
confirmed) but +5 lands in the trampoline with fail-state -> poison fault.

## EXIT FUNCTION HEAD (4096-byte live capture, run88, decode_exitfn.py)
status selection = RANGE COMPARISONS on r11=[r12+0x1A0]=0xf21f918e8df36ee0+v:
    rbx = r11 >u 0xaeb8044b7dd11795 ; r9 = r11 >u 0x5f4ee3bc4214666b ;
    rsi = r11 <u 0x5f4ee3bc4214666c (or'd with rbx) ; rax = r11 >u 0xd30e62016226c8b1
    -> these flags are MULTIPLIERS into the continuation arithmetic.
NEXT: decode the full 4KB body, compute the r11 range that zeroes the fail
multipliers, then force [r12+0x1A0] (or v) at 0x185B245 to the pass form.
