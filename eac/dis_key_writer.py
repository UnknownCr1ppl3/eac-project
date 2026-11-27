"""Disassemble 0x2C2D9FA (the key-slot writer, resolver chain block #68)
fully - the code around +0x206 that computes rsi and stores it into
[r12+0xD8] (the lookup match key)."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\eac\run106-batteryfull.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

b = blocks[0x2C2D9FA]
md = Cs(CS_ARCH_X86, CS_MODE_64)

insns = list(md.disasm(b[:0x300], 0x2C2D9FA))
print(f"=== 0x2C2D9FA ({len(b)}B cap, {len(insns)} insns) ===")
for insn in insns:
    if not (0x2C2DA00 <= insn.address <= 0x2C2DC60):
        continue
    note = ""
    op = insn.op_str
    if "r12 + 0xd8" in op.replace("0xD8", "0xd8"):
        note = "  <<< KEY SLOT"
    elif "r12 +" in op:
        note = "  <<< ctx"
    elif insn.mnemonic in ("cmp", "test"):
        note = "  <<< CHECK"
    elif insn.mnemonic.startswith("set"):
        note = "  <<< FLAG"
    raw = insn.bytes.hex(" ")
    print(f"  {insn.address:08X}: {raw:26s} {insn.mnemonic:9s} {op}{note}")
