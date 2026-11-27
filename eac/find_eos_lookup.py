"""Find eos's lookup-match block: search its corpus for the distinctive
pattern (mov edx,[rdx+rdi*4] = 8B 14 BA, then within 32 bytes an
add rdx,[r12+imm] = 49 03 94 24 / 49 03 54 24, and sete = 0F 94)."""
import re
import struct

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run128-eoscorpus.log"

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

print(f"eos corpus: {len(blocks)} blocks")

LOAD = bytes.fromhex("8b14ba")           # mov edx, [rdx+rdi*4]
found = []
for rva in order:
    b = blocks[rva]
    i = b.find(LOAD)
    while i != -1:
        window = b[i:i+40]
        # add rdx, [r12+disp32] = 49 03 94 24 xx xx xx xx  (or disp8 49 03 54 24 xx)
        has_add = (bytes.fromhex("49039424") in window) or (bytes.fromhex("49035424") in window[:12])
        has_sete = (bytes.fromhex("0f94") in window)
        if has_add and has_sete:
            # extract the disp32 of the add
            j = window.find(bytes.fromhex("49039424"))
            disp = struct.unpack_from("<i", window, j + 4)[0] if j != -1 else -1
            found.append((rva, i, disp))
        i = b.find(LOAD, i + 1)

print(f"\nlookup-match blocks in eos: {len(found)}")
for rva, off, disp in found[:10]:
    idx = order.index(rva)
    print(f"  #{idx:4d} 0x{rva:X}+0x{off:X}  key slot +0x{disp:X}  bytes: {blocks[rva][off:off+36].hex(' ')}")
