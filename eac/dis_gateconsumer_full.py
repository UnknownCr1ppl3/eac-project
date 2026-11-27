"""Full disassembly of the gate-consumer block 0x103A887 from run106's
0x1000-byte capture: find the dispatch instruction and how its target is
computed - that is the verdict fork (landing at 0x401BD0+0 = fail battery,
vs +5 = continue path 0x15458AE)."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run106-batteryfull.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

b = blocks.get(0x103A887)
print(f"gate consumer 0x103A887: {len(b) if b else 0} bytes")
insns = list(md.disasm(b, 0x103A887))
print(f"decoded: {len(insns)} instructions")
for insn in insns:
    note = ""
    op = insn.op_str
    if "r12 +" in op:
        note = "  <<< ctx"
    elif insn.mnemonic in ("jmp", "call"):
        note = "  <<< DISPATCH" if "[" not in op and not op.startswith("0x") else ""
    elif insn.mnemonic.startswith("set"):
        note = "  <<< FLAG"
    print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
