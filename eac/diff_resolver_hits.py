"""Diff all 6 resolver-stub hits from run97: which registers vary per call
(the per-call input), and the ctx-frame evolution at r12."""
import re

LOG = r"C:\Users\kian\Desktop\EAC\eac\run97-ctxdump.log"
lines = open(LOG, encoding="utf-8", errors="replace").read().splitlines()

# Split into hits: a hit block starts at 'hit N at ...' and ends at next hit
# header or EOF.
hit_re = re.compile(r"breakpoint 0xFFFFF80001C37D99 hit (\d+)")
blocks = {}
cur = None
for ln in lines:
    m = hit_re.search(ln)
    if m:
        cur = int(m.group(1))
        blocks[cur] = []
        continue
    if cur is not None:
        blocks[cur].append(ln)

# Registers
reg_re = re.compile(r"reg\[\s?(\d+)\] 0x([0-9A-Fa-f]+)")
frame_re = re.compile(r"\[reg\[12\]\+0x([0-9A-Fa-f]+)\] ((?:[0-9a-f]{2} ?)+)")

regs = {}
frames = {}
for n, blk in blocks.items():
    regs[n] = {}
    frames[n] = {}
    for ln in blk:
        m = reg_re.search(ln)
        if m and "reg[12]+" not in ln:
            regs[n][int(m.group(1))] = int(m.group(2), 16)
        m = frame_re.search(ln)
        if m:
            off = int(m.group(1), 16)
            b = bytes.fromhex(m.group(2).replace(" ", ""))
            frames[n][off] = b

allregs = sorted(set().union(*[set(r) for r in regs.values()]))
print("=== per-hit register diff (only regs that VARY across the 6 hits) ===")
for r in allregs:
    vals = [regs.get(n, {}).get(r) for n in sorted(regs)]
    if len(set(vals)) > 1:
        print(f"  reg[{r:2}] " + " ".join(f"{v:016X}" if v is not None else "  --  " for v in vals))
print("\n=== constant regs (context) ===")
for r in allregs:
    vals = [regs.get(n, {}).get(r) for n in sorted(regs)]
    if len(set(vals)) == 1 and vals[0] not in (0, None):
        print(f"  reg[{r:2}] = 0x{vals[0]:016X}")

print("\n=== ctx frame evolution (offsets where any hit differs) ===")
offs = sorted(set().union(*[set(f) for f in frames.values()]))
for off in offs:
    vals = [frames.get(n, {}).get(off) for n in sorted(frames)]
    if len(set(vals)) > 1:
        for n, v in zip(sorted(frames), vals):
            print(f"  hit {n} [r12+{off:#05x}] = {v.hex(' ') if v else '--'}")
        print()

print("=== frame summary at hit 6 ===")
f6 = frames.get(6, {})
for off in sorted(f6):
    b = f6[off]
    print(f"  [r12+{off:#05x}] {b.hex(' ')}   q0={int.from_bytes(b[:8],'little'):#018x}")
