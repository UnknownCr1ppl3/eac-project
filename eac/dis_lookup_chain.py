"""Disassemble the resolver lookup chain (trace #65-#89) to find the
lookup's compare and the branch that skips the result write."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\eac\run106-batteryfull.log"

blocks = {}
order = []
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        rva = int(m.group(1), 16)
        if rva not in blocks:
            order.append(rva)
        blocks[rva] = bytes.fromhex(m.group(3))

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

CHAIN = [0x44E0B4, 0x2C2D9FA, 0x4200C1, 0x19D3754, 0x3A4B54, 0x483ED9,
         0x2831329, 0x486D3E, 0x192EFC1, 0x2625ADB, 0x3BDC6D, 0x46E4E6,
         0x2509BF3]

for t in CHAIN:
    b = blocks.get(t)
    print(f"\n=== 0x{t:X} ===")
    if not b:
        continue
    n = 0
    for insn in md.disasm(b, t):
        note = ""
        op = insn.op_str
        if "r12 +" in op:
            note = "  <<< ctx"
        elif insn.mnemonic in ("cmp", "test"):
            note = "  <<< CHECK"
        elif insn.mnemonic.startswith("j"):
            note = "  <<< BR"
        elif insn.mnemonic.startswith("set"):
            note = "  <<< FLAG"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        n += 1
        if n > 16:
            print("  ...")
            break
