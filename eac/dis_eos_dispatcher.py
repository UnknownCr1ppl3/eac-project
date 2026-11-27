"""Disassemble eos's dispatcher candidates and compare with the retail
dispatcher (0x9AA31C) structure: ctx reads, vreg-file base (lea r14,[rbp-X]),
flag-gated indexing, and the 3-way check constants."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run128-eoscorpus.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

for t in (0x2382C05, 0x7C2D28):
    b = blocks.get(t)
    print(f"\n{'='*70}\n=== eos block 0x{t:X} ({len(b) if b else 0} bytes) ===\n{'='*70}")
    if not b:
        continue
    n = 0
    for insn in md.disasm(b, t):
        note = ""
        op = insn.op_str
        if "r12 +" in op:
            note = "  <<< ctx"
        elif "lea" == insn.mnemonic and "r14" in op and "rbp" in op:
            note = "  <<< VREG BASE"
        elif "r14" in op and insn.mnemonic == "mov":
            note = "  <<< VREG"
        elif insn.mnemonic.startswith("set"):
            note = "  <<< FLAG"
        elif insn.mnemonic == "cmp":
            note = "  <<< CHECK"
        elif insn.mnemonic.startswith("imul") and "r11" in op:
            note = "  <<< FLAG-GATE"
        elif insn.mnemonic in ("jmp", "call") and "[" not in op and not op.startswith("0x"):
            note = "  <<< DISPATCH"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        n += 1
        if n > 70:
            print("  ...")
            break
