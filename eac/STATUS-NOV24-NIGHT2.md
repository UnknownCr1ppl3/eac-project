# STATUS — NOV 24 NIGHT, PART 2 (runs 128-131: the eos oracle)

## THE PASSING ORACLE IS NOW INSTRUMENTED

run128: eos.sys executed under the full env with the whole-blob block
trace -> 4,778 executed block entries (vs the retail fail path's 399!),
529 of them dispatcher-shaped (the flag-gated check-select idiom), and
the full init storm (IoCreateDevice + Tbsi + census + IOCTL servicing).
eos's pass window between its ErrRpt writes and its TF probe = 193
executed blocks (eac\eos_pass_window.py).

## THE KEY QUANTITATIVE FINDING

The retail fail path dies at 399 blocks; eos's passing run reaches
4,778. The fork lives in the ErrRpt->TF-probe window where the retail
takes the cleanup branch. eos runs 529 check-select blocks and passes
them ALL.

## THE PASSING OPERAND VALUES (run131, THE ORACLE DATA)

eos's pass-window dispatcher (executed entry 0x1981D31, checks at
0x1981D84/0x1981DD1/0x1981DE4):

    r13 = [r12+0x190] = 0xD8C30B8EA2A4AB21   (the operand, constant
    across all 11 invocations through this dispatcher)
    r14 = [r12+0xD8]  = 0x586EDA13321275F7
    checks: r13 >u 0xc52da4652c107557 (seta=1 PASS)
            r13 >u 0xc1d333e6158a0175 (seta=1)
            r13 >u 0x8f2f1b3c0f11fc42 (setb=0)

THE PATTERN: the passing operand = a FULL-WIDTH hash value (top bits
set). The retail's failing operand (the battery-era dispatcher's
r8=[r12+0x198]) = 0x0269C024146A70337 - a COLLAPSED low value whose
top byte is the packed flag-count (~2). A passing chain keeps the
operand full-width; the failing chain's operand collapses. WHAT makes
it collapse on the retail path = the remaining question.

## STRUCTURAL CONFIRMATIONS

- eos's dispatchers = the SAME machine (consecutive-boundary range
  checks, setb/seta pairs, flag-gated local-table indexing,
  [r12+0x190]/[+0xD8]/[+0x138]/[+0x28] operand slots).
- The dispatcher-shaped-block scan on EXECUTED entries
  (find_eos_dispatcher2.py) replaces the raw-capture signature search
  (which fell for the dead-code-in-capture-window trap twice: the
  "dispatcher candidates" 0x2382C7D and the rdtsc handler 0x43A951
  were unexecuted tail code).
- KdDebuggerNotPresent=1 / KdDebuggerEnabled=0 / KdEnteredDebugger=0
  verified written in every run's log (the KEVLAR "debugger detected"
  class is covered).
- The [r12+0xD0] hunt: 45 register-store sites in the corpus, no
  literal mov,-1 anywhere on disk - the -1 poison is a computed
  register value mid-flow.

## NEXT (staged, in order)

1. THE OPERAND COLLAPSE HUNT: trace the retail operand slot
   [r12+0x190]/[+0x198] write-by-write (the KERNEMUL_WWATCH on the
   frame slot, now safe with the kernel-VA guard) - find the write
   where the full-width value becomes the collapsed packed form. THAT
   writer's inputs = the divergence.
2. The eos-vs-retail plate-region diff: eos's pass-window plates
   (0x4080D9/0x3E4FCA/0x43B2xx family) vs the retail's fail-window
   plates (0x3B105B/0x3DFF81/0x401BD0) - disassemble both sets from
   the corpora and compare behaviors at the same structural position.
3. The exception-CONTEXT delivery diff vs KEVLAR's seh_dispatch.cpp
   (32KB reference implementation, refs\kevlar\KEVLAR\).
4. UC access is WORKING again (kian582676): the remaining unread
   threads (772053/767593/782347/770056) can be fetched on demand.

## RUN LEDGER

128: eos corpus (4,778 entries, pass markers x2)
129/130: eos dispatcher BP attempts (dead-code trap + an RVA arithmetic
         slip; the dispatcher function 0x2382C7D never executes)
131: THE passing operand values (r13/r14 at eos's dispatcher checks)
