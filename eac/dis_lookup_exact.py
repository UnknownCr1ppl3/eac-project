"""Byte-exact re-disassembly of the lookup block 0x19D3754 from the corpus
capture - verify the match-test instruction sequence (the load width, the
add, the sete consumer) with no skipdata guesswork."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\eac\run106-batteryfull.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

b = blocks[0x19D3754]
md = Cs(CS_ARCH_X86, CS_MODE_64)
insns = list(md.disasm(b[:0x140], 0x19D3754))
print("=== 0x19D3754 exact (first 40 insns, with raw bytes) ===")
for insn in insns[:40]:
    raw = insn.bytes.hex(" ")
    print(f"  {insn.address:08X}: {raw:24s} {insn.mnemonic} {insn.op_str}")
