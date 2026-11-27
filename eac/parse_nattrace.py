"""Parse the NATURAL decision window from a text-traced run.

Window = [gate materialization, thread-168 return]. Extract the ordered
text_block sequence in the window, then find the last block before the
exit/cleanup and decode its live bytes (from the same log).
"""
import re, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run86-nattrace.log"
lines = open(LOG, encoding="utf-8", errors="replace").read().splitlines()
print(f"lines: {len(lines)}")

gate_i = ret_i = None
for i, l in enumerate(lines):
    if gate_i is None and "view materialized" in l:
        gate_i = i
    if "thread 168 returned" in l:
        ret_i = i
print(f"gate at line {gate_i}, thread return at line {ret_i}")
if gate_i is None or ret_i is None:
    sys.exit(1)

# text_block lines in the window (driver pid=4 cpu traces)
blocks = []
for i in range(gate_i, ret_i):
    m = re.match(r"\[([\d: .-]+)\].*text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-f]+)", lines[i])
    if m:
        blocks.append((i, m.group(1), int(m.group(2), 16), int(m.group(3)), m.group(4)))
print(f"text blocks in decision window: {len(blocks)}")

# unique block sequence (order preserved)
seen = {}
seq = []
for i, ts, rva, reps, hexb in blocks:
    if rva not in seen:
        seen[rva] = (ts, hexb)
        seq.append(rva)

print(f"unique blocks: {len(seq)}")
print("last 25 blocks of the window:")
for rva in seq[-25:]:
    ts, hexb = seen[rva]
    print(f"  [{ts}] 0x{rva:X} len={len(hexb)//2}")

# decode the LAST few blocks fully
md = Cs(CS_ARCH_X86, CS_MODE_64)
print("\n=== final 4 blocks decoded ===")
for rva in seq[-4:]:
    ts, hexb = seen[rva]
    b = bytes.fromhex(hexb)
    print(f"--- 0x{rva:X} @ [{ts}] ---")
    for insn in md.disasm(b, rva):
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {insn.op_str}")
