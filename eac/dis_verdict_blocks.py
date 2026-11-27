"""Disassemble the verdict-window blocks from run86's TEXT_BYTES capture
(in-memory decrypted form). Blocks of interest:
  0x46C629  - gate continuation (store flag/pointer/state, jmp rbp)
  0x103A887 - GATE CONSUMER: reads state byte +0x198, pointer +0x199, flag +0x1A1
  0x401BD0  - between consumer and battery
  0x1544991 - verdict battery head (reads [r12+0x1B0])
  0x15451EA - battery check (cmp r9, baked constant)
  0x482FF5  - post-battery
  0x1740EA0/0x17416DA/0x1741F06 - cleanup chain blocks
"""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run86-nattrace.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]*)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

print(f"captured blocks: {len(blocks)}")

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

TARGETS = [0x46C629, 0x103A887, 0x401BD0, 0x1544991, 0x15451EA, 0x482FF5,
           0x1740EA0, 0x17416DA, 0x1741F06]

for t in TARGETS:
    b = blocks.get(t)
    print(f"\n=== block 0x{t:X} ({len(b) if b else 0} bytes captured) ===")
    if not b:
        continue
    for insn in md.disasm(b, t):
        note = ""
        op = insn.op_str
        if "r12" in op and any(c in op for c in "+0x"):
            note = "   <<< ctx slot"
        elif insn.mnemonic in ("jmp", "call") and ("r" in op and "[" not in op):
            note = "   <<< DISPATCH"
        print(f"  {insn.address:08X}: {insn.mnemonic:10s} {op}{note}")
        if insn.address - t > 0x58:
            break
