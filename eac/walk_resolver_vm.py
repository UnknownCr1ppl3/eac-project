"""Walk the resolver's VM chain in the retail corpus: from the VM entry
0x244E3C8 (the jmp target of the 0x469017 plate), follow the executed
blocks and find the lookup loop + the hit/miss branch that decides
whether the resolved value lands in the operand slots."""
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

print(f"corpus: {len(blocks)} blocks")

# is 0x244E3C8 (or near) an executed entry?
TARGET = 0x244E3C8
near = [rva for rva in order if abs(rva - TARGET) < 0x100]
print(f"entries near 0x{TARGET:X}: {[hex(r) for r in near]}")

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

# disassemble the VM-entry block and follow a few successors
for start in near[:2]:
    b = blocks[start]
    idx = order.index(start)
    print(f"\n=== block 0x{start:X} (#{idx}, {len(b)} bytes) ===")
    n = 0
    for insn in md.disasm(b, start):
        note = ""
        op = insn.op_str
        if "r12 +" in op:
            note = "  <<< ctx"
        elif insn.mnemonic == "cmp":
            note = "  <<< CHECK"
        elif insn.mnemonic.startswith("set"):
            note = "  <<< FLAG"
        elif insn.mnemonic in ("jmp", "call") and "[" not in op:
            note = "  <<< DISPATCH"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        n += 1
        if n > 40:
            print("  ...")
            break
