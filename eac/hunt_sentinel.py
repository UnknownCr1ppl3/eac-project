"""Hunt the sentinel constant 0x8000000000000000 across run106's full-block
corpus: any block whose bytes contain the little-endian pattern
00 00 00 00 00 00 00 80 (movabs imm64, or stored as data), plus the
context around each hit."""
import re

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

print(f"captured blocks: {len(blocks)}")
SENT = bytes.fromhex("000000000000 0080".replace(" ", ""))
# exact: 00 00 00 00 00 00 00 80
SENT = bytes([0, 0, 0, 0, 0, 0, 0, 0x80])

found = 0
for rva in order:
    b = blocks[rva]
    i = b.find(SENT)
    while i != -1:
        idx = order.index(rva)
        ctx = b[max(0, i - 12):i + 20].hex(" ")
        print(f"  #{idx:3d} block 0x{rva:X} +0x{i:X}: ...{ctx}...")
        found += 1
        i = b.find(SENT, i + 1)

print(f"\nsentinel pattern occurrences: {found}")

# also the near-sentinel: 0xFFFFFFFF80000000 (imm32 sign-extended form)
S2 = bytes.fromhex("000000 80".replace(" ", ""))
S2 = bytes([0, 0, 0, 0x80])
n2 = 0
for rva in order:
    b = blocks[rva]
    for i in range(len(b) - 3):
        if b[i:i+4] == S2 and (i + 4 >= len(b) or b[i+4] == 0xC7 or True):
            # too many false positives for 4-byte pattern; only count if near a C7 mov-imm
            if b[max(0, i-8):i].find(bytes([0xC7])) != -1:
                n2 += 1
print(f"sign-extended-imm32 candidates: {n2}")
