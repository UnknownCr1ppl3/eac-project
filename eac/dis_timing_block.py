"""Disassemble the block containing the RDTSC at 0x43A951 from run106's
corpus - the retail timing-check module (KEVLAR's Oct designed AV at
+0x43C264 = the same region, drifted). Find the budget comparator and its
inputs (the entry-saved timestamp slot + the threshold form)."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\eac\run106-batteryfull.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

# find blocks containing 0x43A951
TARGET = 0x43A951
owners = [rva for rva, b in blocks.items() if rva <= TARGET < rva + len(b)]
print(f"blocks covering 0x{TARGET:X}: {[hex(r) for r in owners]}")

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

for start in owners:
    b = blocks[start]
    print(f"\n=== block 0x{start:X} ({len(b)} bytes) ===")
    n = 0
    for insn in md.disasm(b, start):
        note = ""
        op = insn.op_str
        if insn.mnemonic in ("rdtsc", "rdtscp"):
            note = "  <<< THE RDTSC"
        elif insn.mnemonic == "cpuid":
            note = "  <<< CPUID"
        elif "r12 +" in op:
            note = "  <<< ctx"
        elif insn.mnemonic.startswith(("set", "cmov")):
            note = "  <<< SELECT"
        elif insn.mnemonic in ("cmp", "test", "sub"):
            note = "  <<< CHECK"
        elif insn.mnemonic == "jmp" and "[" not in op and not op.startswith("0x"):
            note = "  <<< DISPATCH"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        n += 1
        if n > 90:
            print("  ...")
            break
