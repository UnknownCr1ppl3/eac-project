"""Find eos.sys's DISPATCHER blocks (the vreg-file machinery) in its passing
corpus: search for the same instruction encodings the retail dispatcher
(0x9AA31C) uses:
  49 89 14 71   mov [rcx+r14], rdx      (vreg write)
  49 8B 34 70   mov rsi, [rax+r14]      (vreg read)
  49 0F AF CB   imul rcx, r11           (flag-gated index)
  81 E3 FF FF FF 00-and   and ebx, 0xffffff (the packed-id mask)
Report the blocks + their check constants for the eos-vs-retail diff."""
import re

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

SIGS = {
    "mov [rcx+r14], rdx": bytes.fromhex("49891471"),
    "mov rsi, [rax+r14]": bytes.fromhex("498b3470"),
    "mov rcx, [rax+r14]": bytes.fromhex("498b0c70"),
    "imul rcx, r11": bytes.fromhex("490fafcb"),
    "imul rax, r11": bytes.fromhex("490fafc3"),
    "and ebx, 0xffffff": bytes.fromhex("81e3ffffff00"),
}

found = {name: [] for name in SIGS}
for rva in order:
    b = blocks[rva]
    for name, pat in SIGS.items():
        if pat in b:
            found[name].append(rva)

for name, rvas in found.items():
    print(f"\n{name}: {len(rvas)} blocks")
    for r in rvas[:12]:
        idx = order.index(r)
        print(f"    #{idx:4d} 0x{r:X}")

# the dispatcher = blocks with MULTIPLE signature hits
score = {}
for name, rvas in found.items():
    for r in rvas:
        score[r] = score.get(r, 0) + 1
cands = sorted(score.items(), key=lambda kv: -kv[1])[:10]
print("\n=== top dispatcher candidates (multi-signature blocks) ===")
for r, s in cands:
    idx = order.index(r)
    print(f"  #{idx:4d} 0x{r:X}: {s} signatures")
