# STATUS — NOV 24/25 FRONTIER (runs 139-141: the lookup miss, mechanically)

## THE COMPLETE MECHANISM OF THE FAIL, BLOCK BY BLOCK

1. THE RESOLVER CHAIN (trace #62-#89): plate 0x469017 -> VM entry
   0x244E3C8 (sets PC=−0x168, target=acc+0x3d99e9) -> jmp acc+0x38C57F
   = the FRAME-SHIFT cell 0x38DCF7 (copies the 0x190-byte ctx frame
   down by |PC|, r12 := new frame, jmp target) -> the jump table
   0x3DB161 -> the chain (0x44E0B4, 0x2C2D9FA, 0x4200C1, 0x19D3754,
   0x3A4B54, 0x483ED9, 0x2831329, ...).

2. THE LOOKUP (0x19D3754): rdx = [[r12+0x118]+0x68] (the table),
   edx = dword [rdx + rdi*4] (the entry), then THE MATCH TEST:
       0x19D3789: add rdx, [r12+0xD8]   <- the ZF of THIS add
       0x19D3791: sete bl               <- the hit flag
       0x19D379F: cmove rcx, r8         <- hit: cell 0x482761,
                                             miss: cell 0x3A33DC

3. THE RESULT-WRITE BLOCKS (the hit path, NEVER ENTERED on our runs):
       0x483EE3: mov rax,[r12+0x190]; mov rbx,[r12+0xB8]; mov [rax],rbx
       0x3A4B5E: mov rax,[r12+0x198]; mov rbx,[r12+0x90]; mov [rax],rbx
   (the entries 0x483ED9/0x3A4B54 themselves jump AWAY first = the
   miss continuations; +0xA = the write = the not-taken hit branch)

4. run140 PROVED IT: BP at the write instruction (0x483EFB) = ZERO
   hits in the whole run. The result-write never executes.

## THE MATCH KEY MEASUREMENT (run141, 40 hits = the table walk)

    table entries walked: 0x15C413, 0x15C42D, 0x15C43F, 0x15C457...
    (sequential dwords; the table lives at driver RVA 0x154000 —
    [r12+0x90] = 0x154000 = the table base)
    match key [r12+0xD8] = 0xFFFFF80000000000 (the ntoskrnl base!)
    index rdi = 0x1B561 (constant across the walk)
    the hit condition entry + key == 0 can NEVER fire: a small RVA
    plus a huge base never sums to zero. THE LOOKUP MECHANICALLY
    CANNOT MATCH with this key form.

## WHAT THIS MEANS

The VM's lookup key slot ([r12+0xD8]) holds the NTOSKRNL BASE (or a
base-form value) where the match arithmetic needs the NEGATIVE-RVA
form (−entry) of the desired function. Either:
  (a) the key computation upstream produced the wrong form (a base
      instead of a negated offset) — an upstream hash-chain output
      landed in the key slot, or
  (b) our understanding of the hit condition is incomplete (the sete
      may consume a different compare, and the add is arithmetic only).

THE NEXT MEASUREMENT (staged): the eos oracle's equivalent walk — eos's
corpus has its own 0x19D3754-equivalent (the walk block with the
dword-load + add + sete + cmove pair). Find it by shape, BP ITS match
test, and capture ITS [r12+0xD8] key + the walk behavior — the passing
key form, which directly resolves (a) vs (b). ALSO: dump the table
itself (driver RVA 0x154000, on disk!) and enumerate its entries — the
entry set tells what the walk is FOR (the function-RVA table).

## THE FRAME-SHIFT DISCOVERY (0x38DCF7 — the VM-enter cell)

    mov rax,[r12+0x190]  (the PC slot = −0x168 = the shift amount)
    mov rbx,[r12+0x198]  (the target)
    mov rsp,r12; lea rdx,[r12+rax]
    copy 0x190 bytes from the old frame to rdx (the shifted frame)
    mov r12,rsp (the new frame); jmp rbx

THE VM "EXECUTION" = frame shifts: each cell moves the 0x190-byte ctx
frame down the stack by the PC-slot's magnitude and jumps to the next
target. The frame addresses we see (0x474BA80, 0x474BCC0, 0x474BCF0,
0x474BEC8...) = the cumulative shifts. The +0x190/+0x198 slots = the
per-cell PC/target pair (the "operand staging" of the report = the
VM's program counter + dispatch target).

## RUN LEDGER

139: BP at the (dead) 0x244E3EF compare - zero hits (dead-code trap)
140: BP at the result-write 0x483EFB - ZERO hits = THE PROOF the
     hit-path never runs
141: BP at the match test 0x19D3789 - 40 hits = the table walk,
     the match key form captured
