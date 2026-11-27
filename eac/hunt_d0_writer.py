"""Hunt the +0xD0 poison writer:
1. corpus (run106) stores to [r12+0xD0] in all encodings
2. on-disk .text: mov [r12+0xD0], imm32 sign-extended -1
   (49 C7 84 24 D0 00 00 00 FF FF FF FF)
3. also mov [r12+0xD0], reg forms for cross-reference"""
import re
import struct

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

REGS = ["rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi"]
R8 = ["r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"]

print(f"corpus blocks: {len(blocks)}")
hits = []
for rva in order:
    b = blocks[rva]
    i = 0
    while i < len(b) - 8:
        if b[i] in (0x49, 0x4C) and b[i+1] in (0x89, 0xC7):
            modrm = b[i+2]
            if (modrm & 0xC7) == 0x44 and b[i+3] == 0x24:
                d8 = b[i+4]
                if d8 == 0xD0:
                    reg = REGS[(modrm >> 3) & 7] if b[i] == 0x49 else R8[(modrm >> 3) & 7]
                    hits.append((rva, i, f"disp8 {reg}"))
                i += 5
                continue
            if (modrm & 0xC7) == 0x84 and b[i+3] == 0x24:
                d32 = struct.unpack_from("<i", b, i + 4)[0]
                if d32 == 0xD0:
                    reg = REGS[(modrm >> 3) & 7] if b[i] == 0x49 else R8[(modrm >> 3) & 7]
                    hits.append((rva, i, f"disp32 {reg}"))
                i += 8
                continue
        i += 1

print(f"\nstores to [r12+0xD0] in the corpus: {len(hits)}")
for rva, off, desc in hits[:20]:
    idx = order.index(rva)
    ctx = blocks[rva][off:off+16].hex(" ")
    print(f"  #{idx:3d} 0x{rva:X}+0x{off:X}: {desc}   bytes: {ctx}")

# on-disk search: mov [r12+0xD0], -1
PATH = r"C:\Users\kian\Desktop\EAC\eac\EasyAntiCheat_EOS_RUST_LIVE.sys"
data = open(PATH, "rb").read()
print("\n=== on-disk: mov qword [r12+0xD0], -1 (49 C7 84 24 D0 00000000 FFFFFFFF) ===")
pat = bytes.fromhex("49c78424" "d0000000" "ffffffff")
pos = 0
n = 0
while True:
    i = data.find(pat, pos)
    if i == -1:
        break
    n += 1
    print(f"  file 0x{i:X}")
    pos = i + 1
print(f"  total: {n}")
