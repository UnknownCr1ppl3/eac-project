# STATUS — NOV 24 LATE NIGHT (runs 132-138: the operand collapse)

## THE HEADLINE: THE OPERAND STAGING IS EMPTY ON THE FAIL PATH

The retail's operand slots at EVERY resolver hit (run97's banked frame
dumps, hits 3-6):

    [r12+0x190] = 0x0000000000000000
    [r12+0x198] = 0xFFFFF80004 73B000  (a kernel pool pointer)

vs eos's PASSING operand (run131): [r12+0x190] = 0xD8C30B8EA2A4AB21 -
a full-width hash. THE RESOLVER LOOKUPS RETURN EMPTY on the retail
path: the operand staging never fills, every downstream check fails on
zeros/pointers. The resolver (0x1A9D99 -> the plate -> VM at 0x244E3C8)
runs its bytecode 6 times and produces nothing.

## THE VM DISPATCH MEASURED - VALID (run138)

BP at the VM-entry dispatch (0x244E3ED, jmp rax): all 6 hits:

    rax = 0xFFFFF80001E1BCF7 = accumulator + 0x38C57F
    accumulator [r12+0] = 0xFFFFF80001A8F778 = driver+0x1F778 (stable)

The dispatch base = driver+0x1F778 (the entry-path seed, RVA-stable,
ASLR-independent) - the VM's core dispatch machinery is CORRECT. The
fail is NOT the dispatch; it is the resolver's lookup results.

## THE VM-ENTRY DECODE (0x244E3C8, corpus #64)

    mov rax, [r12]                      ; the accumulator = dispatch base
    mov [r12+0x190], -0x168             ; the PC slot = a NEGATIVE offset
    lea rcx, [rax+0x3d99e9]; mov [r12+0x198], rcx
    add rax, 0x38c57f; jmp rax          ; DISPATCH = acc + offset

Next block (0x244E3EF): the resolver's lookup dispatcher - reads
[r12+0x88], [r12+0xB8], [r12+0x118], [r12+0x190](=-0x168!), keys the
whole CMOVE family on `cmp qword [r12+0x1A0], 1` (the gate-flag slot!),
and dispatches acc+0x246756 (flag==1) vs acc+0x3defe9 (flag!=1).

## THE WATCH MACHINERY - FIXED AND UNDERSTOOD

- The VIRTUAL unicorn mem-write hook DOES NOT FIRE for guest kernel-
  space stores on this backend (only host-side write_mem routes through
  the hooked mmu path). run105's only-ever hit was the thread-startup
  HOST write, via the physical mirror.
- The physical mirror (the only working path for kernel ranges) was
  restored; phys_to_virt now try/catch'd (the crash source).
- NOTE: even with the mirror, GUEST stores still do not fire it
  (run136: the cookie-cell write, a guaranteed guest store, = zero
  hits both halves). CONCLUSION: KERNEMUL_WWATCH/RWATCH are host-write
  instruments only. Guest-store tracing must use code hooks (BPs).

## THE OPERAND-STORE CENSUS (find_operand_stores.py)

Hundreds of [r12+0x190]/[r12+0x198] store sites across the corpus - the
operand slots are the VM's universal working registers (the "operand
bundle staging" of the report). Per-site BP coverage is impractical;
the slots' VALUES are best sampled at the plate/resolver boundaries.

## RUN LEDGER

132: WWATCH on the battery operand region (broken instrument - see above)
133-136: the watch-machinery tests (the cookie-cell control: the
         read-cell/write-cell split found (0x32E218/0x32E220), then the
         guest-store blindness established)
137/138: the VM-entry dispatch BP (an RVA arithmetic slip, then THE
         RESULT: 6 hits, valid dispatch, stable base)

## NEXT (staged, sharpened)

1. THE RESOLVER LOOKUP ITSELF: the lookup dispatcher at 0x244E3EF keys
   on [r12+0x1A0]==1 (the gate-flag family!) - the run106 battery frame
   showed +0x1A0 = 0x180 (not 1!). BP at 0x244E3EF+the cmp and dump the
   full flag/operand state per resolver invocation - the cmove path per
   hit shows WHICH branch each lookup took, and the miss branch = the
   empty-writeback. The question becomes: why is [r12+0x1A0] 0x180
   rather than 1 at the lookup?
2. The 0x244E495 block (the next VM cell): the +K accumulator evolution
   (movabs K; add rcx, rax; mov [r12], rcx) - trace the accumulator's
   per-plate deltas on the retail vs the expected path.
3. eos oracle: the same VM-entry dispatch exists in eos (its resolver
   chain) - BP it and compare the flag values ([r12+0x1A0]==1?).
