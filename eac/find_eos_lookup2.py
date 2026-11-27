"""Instruction-level shape search on eos's corpus: blocks containing (a) a
dword load with a scaled index ([reg + reg*4]), (b) a sete/setne within
~6 instructions, (c) a cmov within ~8, and (d) >=3 [r12+..] reads - the
lookup-match shape regardless of encoding."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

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

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

scaled_re = re.compile(r"\[\w+ \+ \w+\*\d\]")
cands = []
for rva in order:
    b = blocks[rva]
    insns = list(md.disasm(b[:0x400], rva))[:100]
    load_at = None
    for k, insn in enumerate(insns):
        if insn.mnemonic == "mov" and insn.op_str.startswith("e") \
           and scaled_re.search(insn.op_str):
            load_at = k
            break
    if load_at is None:
        continue
    window = insns[load_at:load_at + 12]
    has_sete = any(i.mnemonic.startswith("set") for i in window)
    has_cmova = any(i.mnemonic.startswith("cmov") for i in window)
    n_ctx = sum(1 for i in window if "r12 +" in i.op_str)
    if has_sete and has_cmova and n_ctx >= 2:
        cands.append((rva, load_at))

print(f"lookup-shape blocks in eos: {len(cands)}")
for rva, k in cands[:15]:
    idx = order.index(rva)
    print(f"  #{idx:4d} 0x{rva:X} (load at insn {k})")
    for i in md.disasm(blocks[rva][:0x120], rva):
        if i.mnemonic == "mov" and scaled_re.search(i.op_str):
            for j in md.disasm(blocks[rva][:0x120], rva):
                pass
            break
