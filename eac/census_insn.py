"""Exact instruction census of run106's corpus via capstone: count AVX,
crypto, rdrand, and anything exotic unicorn might mis-implement."""
import re
from collections import Counter
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\eac\run106-batteryfull.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

counts = Counter()
sites = {}
for rva, b in blocks.items():
    for insn in md.disasm(b, rva):
        m = insn.mnemonic
        counts[m] += 1
        if m.startswith(("aes", "pclmul", "rdrand", "vpaes", "vpclmul", "sha")) \
           or m in ("crc32",) or m.startswith("v") and m[1:2] in "pkq":
            sites.setdefault(m, []).append(f"0x{insn.address:X}")

print("=== exotic instruction census (decoded, exact) ===")
for m, n in sorted(counts.items(), key=lambda kv: -kv[1]):
    if m.startswith(("aes", "pclmul", "rdrand", "sha", "crc32")) or "clmul" in m:
        print(f"  {m:12s}: {n:3d}   {', '.join(sites.get(m, [])[:4])}")

# AVX = any mnemonic starting with 'v' followed by a known SSE root
avx = {m: n for m, n in counts.items() if len(m) > 1 and m[0] == 'v'
       and m[1:].split('.')[0] in ("padd", "psub", "pxor", "pand", "por", "movdqa", "movdqu",
                                    "pshuf", "punpck", "pmul", "ptest", "movq", "pblend", "psrl",
                                    "psll", "pcmpeq", "pmovm", "vpand", "palign", "paddd")}
tot_avx = sum(avx.values())
print(f"\nAVX-family instructions: {tot_avx} across {len(avx)} mnemonics")
for m, n in sorted(avx.items(), key=lambda kv: -kv[1])[:12]:
    print(f"  {m:14s}: {n}")

print(f"\ntotal instructions decoded: {sum(counts.values())}")
print(f"top-10: {counts.most_common(10)}")
