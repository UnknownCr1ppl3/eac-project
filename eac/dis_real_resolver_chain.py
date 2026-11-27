"""Disassemble the REAL resolver VM chain from driver+0x38DCF7 (the actual
jmp target of the VM-entry block): the lookup loop!"""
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

for t in (0x38DCF7, 0x38DD1A, 0x38DD2E, 0x38DD29, 0x38DD33, 0x38DD45):
    b = blocks.get(t)
    print(f"\n=== block 0x{t:X} ({len(b) if b else 0}B) ===")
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
            note = "  <<< BRANCH"
        elif insn.mnemonic.startswith("set"):
            note = "  <<< FLAG"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        n += 1
        if n > 22:
            print("  ...")
            break
