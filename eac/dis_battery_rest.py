"""Continue the battery disassembly past instruction 90 (the full 1024-byte
capture) - how do the r14 range flags and the hash flags combine into the
verdict, and where does the block dispatch?"""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run103-slotforce.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

b = blocks[0x1544991]
print(f"block 0x1544991: {len(b)} bytes")
insns = list(md.disasm(b, 0x1544991))
print(f"total decoded: {len(insns)}")
# print instructions from 0x1544B10 onward
for insn in insns:
    if insn.address < 0x1544B10:
        continue
    note = ""
    op = insn.op_str
    if "r12 +" in op:
        note = "  <<< ctx"
    elif insn.mnemonic.startswith("set"):
        note = "  <<< FLAG"
    elif insn.mnemonic == "cmp":
        note = "  <<< CHECK"
    elif insn.mnemonic in ("jmp", "call") and "[" not in op and not op.startswith("0x"):
        note = "  <<< DISPATCH"
    print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
