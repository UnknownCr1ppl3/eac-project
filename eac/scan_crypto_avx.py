"""Scan run106's executed-block corpus (and the driver file) for
crypto/AVX/SSE instructions unicorn may mis-implement: AES-NI, PCLMULQDQ,
RDRAND, SHA extensions, AVX(VEX/EVEX), XSAVE, and the xmm-heavy ops."""
import re

LOG = r"C:\Users\kian\Desktop\EAC\eac\run106-batteryfull.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

print(f"blocks: {len(blocks)}")

PATTERNS = {
    "aesenc (66 0F 38 DC)": bytes.fromhex("660f38dc"),
    "aesdec (66 0F 38 DE)": bytes.fromhex("660f38de"),
    "aesenclast (66 0F 38 DD)": bytes.fromhex("660f38dd"),
    "aesdeclast (66 0F 38 DF)": bytes.fromhex("660f38df"),
    "aesimc (66 0F 38 DB)": bytes.fromhex("660f38db"),
    "aeskeygenassist (66 0F 3A DF)": bytes.fromhex("660f3adf"),
    "pclmulqdq (66 0F 3A 44)": bytes.fromhex("660f3a44"),
    "vpclmulqdq (VEX 3A 44)": bytes.fromhex("3a44"),
    "rdrand (0F C7 Fx)": bytes.fromhex("0fc7"),
    "sha1rnds4 (0F 3A CC)": bytes.fromhex("0f3acc"),
    "sha256 (0F 38 C8-CD)": bytes.fromhex("0f38c8"),
    "crc32 (F2 0F 38 F0/F1)": bytes.fromhex("f20f38f0"),
    "xsave (0F AE)": bytes.fromhex("0fae"),
    "prefetcht0 (0F 18)": bytes.fromhex("0f18"),
    "clflush (0F AE F8)": bytes.fromhex("0faef8"),
}

total_counts = {}
for name, pat in PATTERNS.items():
    n = 0
    where = []
    for rva, b in blocks.items():
        i = 0
        while True:
            i = b.find(pat, i)
            if i == -1:
                break
            n += 1
            if len(where) < 3:
                where.append(f"0x{rva:X}+0x{i:X}")
            i += 1
    total_counts[name] = (n, where)

for name, (n, where) in sorted(total_counts.items(), key=lambda kv: -kv[1][0]):
    print(f"  {name:32s}: {n:4d}   {', '.join(where) if n else ''}")

# VEX prefixes (C4/C5) — AVX — plus EVEX (62)
vex = evex = 0
for rva, b in blocks.items():
    i = 0
    while i < len(b) - 2:
        if b[i] == 0xC4 and (b[i+1] & 0xC0) == 0xC0:  # VEX3
            vex += 1
        elif b[i] == 0xC5 and (b[i+1] & 0xC0) == 0xC0:  # VEX2
            vex += 1
        elif b[i] == 0x62 and (b[i+1] & 0xC0) == 0xC0:  # EVEX
            evex += 1
        i += 1
print(f"  VEX prefixes (AVX)          : {vex}")
print(f"  EVEX prefixes (AVX-512)     : {evex}")
