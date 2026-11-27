"""Disassemble the resolver chain cell at 0x3DB161 (the first real bytecode
cell after the frame shift) and follow its jump-table dispatches."""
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

t = 0x3DB161
b = blocks[t]
print(f"=== block 0x{t:X} ({len(b)}B) - the resolver's first bytecode cell ===")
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
    if n > 50:
        print("  ...")
        break

# also: the entries in trace order around #64-#75 (the resolver-era chain)
print("\n=== trace order #60-#90 (the resolver-era execution) ===")
for rva in order[60:90]:
    print(f"  0x{rva:X}")
