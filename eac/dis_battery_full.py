"""Full-block disassembly from run103's 0x400-byte TEXT_BYTES capture.
Trace r9's TRUE provenance from [r12+0x58] through the whole battery head,
and enumerate every check + the continuation dispatch."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run103-slotforce.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

print(f"captured blocks: {len(blocks)}, avg len: {sum(len(b) for b in blocks.values())//max(1,len(blocks))}")

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

TARGETS = [0x1544991, 0x15451EA, 0x103A887]

for t in TARGETS:
    b = blocks.get(t)
    print(f"\n{'='*70}\n=== block 0x{t:X} ({len(b) if b else 0} bytes) ===\n{'='*70}")
    if not b:
        continue
    n = 0
    for insn in md.disasm(b, t):
        note = ""
        op = insn.op_str
        if "r12" in op and "+" in op:
            note = "  <<< ctx"
        elif insn.mnemonic.startswith("set"):
            note = "  <<< FLAG"
        elif insn.mnemonic == "cmp":
            note = "  <<< CHECK"
        elif insn.mnemonic in ("jmp", "call") and "[" not in op and "0x" not in op:
            note = "  <<< DISPATCH"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        n += 1
        if n > 90:
            print("  ...")
            break
