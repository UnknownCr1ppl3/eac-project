"""Find all store sites to [r12+0x190] and [r12+0x198] (the operand slots)
in the retail corpus, all encodings, then list the EXECUTED-entry blocks
containing them (checking the site falls within the first instructions of
a real entry, not dead tail code)."""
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

WANT = {0x190, 0x198}
hits = []
for rva in order:
    b = blocks[rva]
    i = 0
    while i < len(b) - 8:
        if b[i] in (0x49, 0x4C) and b[i+1] == 0x89:
            modrm = b[i+2]
            if (modrm & 0xC7) == 0x44 and b[i+3] == 0x24:
                d8 = struct.unpack_from("<b", b, i + 4)[0]
                if d8 in WANT:
                    reg = REGS[(modrm >> 3) & 7] if b[i] == 0x49 else R8[(modrm >> 3) & 7]
                    hits.append((rva, i, d8, reg, "disp8"))
                i += 5
                continue
            if (modrm & 0xC7) == 0x84 and b[i+3] == 0x24:
                d32 = struct.unpack_from("<i", b, i + 4)[0]
                if d32 in WANT:
                    reg = REGS[(modrm >> 3) & 7] if b[i] == 0x49 else R8[(modrm >> 3) & 7]
                    hits.append((rva, i, d32, reg, "disp32"))
                i += 8
                continue
        i += 1

print(f"stores to [r12+0x190]/[r12+0x198] in the corpus: {len(hits)}")
for rva, off, disp, reg, form in hits:
    idx = order.index(rva)
    # is the site near the entry (executed code) or deep in the capture
    # (possible dead tail)?
    flag = "NEAR-ENTRY" if off < 0x100 else ("MID" if off < 0x400 else "TAIL?")
    print(f"  #{idx:3d} 0x{rva:X}+0x{off:X}: [r12+{disp:#x}] <- {reg} ({form}) {flag}")
