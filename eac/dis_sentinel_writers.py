"""Disassemble the SENTINEL WRITERS: blocks 0x9AA31C and 0x9AAAFD (the last
blocks before the gate region, trace order #354/#355) - the code that wrote
0x8000000000000000 into [r12+0xC0] instead of a real view pointer. The
branch that picks sentinel-vs-real is THE divergence point."""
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

for t in (0x9AA31C, 0x9AAAFD):
    b = blocks.get(t)
    print(f"\n{'='*72}\n=== block 0x{t:X} ({len(b) if b else 0} bytes) ===\n{'='*72}")
    if not b:
        continue
    insns = list(md.disasm(b, t))
    for insn in insns:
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
        if "0x8000000000000000" in op:
            note = "  <<< THE SENTINEL"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        if insn.address - t > 0x900:
            break
