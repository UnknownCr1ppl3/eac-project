"""Disassemble eos's PASS-WINDOW dispatcher (0x1981D31, executed entry
#129 in the ErrRpt->TF-probe window) from its entry: what do its checks
compare, and what operand values pass them? Compare the shape with the
retail's failing dispatcher (0x9AA31C: cmp r8, 0xcd8a9ecf68357dcb)."""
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

for t in (0x1981D31, 0x1258E3B):
    b = blocks.get(t)
    print(f"\n{'='*70}\n=== eos pass-window dispatcher 0x{t:X} ===\n{'='*70}")
    if not b:
        continue
    n = 0
    for insn in md.disasm(b, t):
        note = ""
        op = insn.op_str
        if "r12 +" in op:
            note = "  <<< ctx"
        elif insn.mnemonic.startswith("set"):
            note = "  <<< FLAG"
        elif insn.mnemonic == "cmp":
            note = "  <<< CHECK"
        elif insn.mnemonic.startswith("imul") and re.search(r"\b(r8|rcx|r11|r9)\b", op):
            note = "  <<< FLAG-GATE"
        elif insn.mnemonic in ("jmp", "call") and "[" not in op and not op.startswith("0x"):
            note = "  <<< DISPATCH"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        n += 1
        if n > 55:
            print("  ...")
            break
