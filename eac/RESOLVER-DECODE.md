## RESOLVER DECODED (run96 + dis_resolver.py)

The keyed resolver 0x1A9D99 = a VM stub (jmp 0x469017 into the blob); the
native side (0x1A9DDC+) is a table lookup driven by the VM ctx frame:
  [r12+0x50] = target hash (rsi) — written by the verdict accumulator
  [r12+0x190] = entry index (r8, imul by 0x128 stride)
  [r12+0x58] = table base (r9); entries 0x128 bytes: hash at +0x10
  cmp rdi, rsi = the hash match that selects the returned API

THE VERDICT IS THE HASH IN [r12+0x50]. The fail run's decisive resolver
call (hit 6, 12s before RtlDelete) carries:
  rdx=rsi=0xB929C359D056048E (context key), rdi=0x161BFDAAC4F26F7C,
  r10=0xB473F5DBADED5C0F, r11=0xC5EFB24375E06601, r15=0x6E63BA13E8098A47,
  r12=ctx 0xFFFFF8000474BEC8, r13=2, r14=1, reg38=0x79971C2EA8D8633B.

6 resolver calls total per run (run96, BP_MAX=500); hit 6 is decisive.
KERNEMUL_BP_MAX=<n> knob added (main.cpp).

NEXT: extract the static hash table from .data BSS (the KB's 'resolver
cache' — 0x128-byte entries, hash at +0x10, API at +0) -> map every hash
to its API -> compute the PASS-path hash for the init API -> force
[r12+0x50] at the decisive call.
