"""Find eos's ACTUALLY-EXECUTED dispatcher blocks: disassemble every corpus
block FROM ITS ENTRY and look for the dispatcher shape (in the first ~80
instructions): a vreg-file base (lea r14, [rbp-<x>] or [rsp+<x>] table),
flag-gated indexing (imul ..., r11/r8), setb/seta consecutive-boundary
pairs, and ctx reads. This filters out the dead-code-in-capture trap."""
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

print(f"eos corpus: {len(blocks)} executed entries")

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

# the retail dispatcher's executed shape (from 0x9AA31C, a REAL entry):
#   push rbp / sub rsp  -> prologue
#   >=6 ctx reads [r12+...]
#   a seta/setb flag pair on a cmp with a movabs constant
#   >=1 imul by a FLAG register (r8/r11/r9 from seta/setb)
#   an indexed local read [reg + r14] or [reg*flag + r14/base]
cands = []
for rva in order:
    b = blocks[rva]
    insns = list(md.disasm(b[:0x600], rva))[:120]
    if len(insns) < 20:
        continue
    n_ctx = 0
    n_flags = 0
    n_flagimul = 0
    has_vreg = False
    has_prologue = insns[0].mnemonic in ("push", "mov") or (
        insns[0].mnemonic == "movabs")
    for k, insn in enumerate(insns):
        op = insn.op_str
        if "r12 +" in op and insn.mnemonic == "mov":
            n_ctx += 1
        if insn.mnemonic in ("seta", "setb", "sete", "setne", "setae", "setbe"):
            n_flags += 1
        if insn.mnemonic == "imul" and re.search(r"\b(r8b?|r9b?|r11|cl|dl|bl)\b", op):
            n_flagimul += 1
        if insn.mnemonic in ("mov", "imul") and re.search(r"\[\w+ \+ r14\]", op):
            has_vreg = True
        # lea r14, [rbp-x] or mov r14, [rsp+x]-style local table base
        if insn.mnemonic == "lea" and op.startswith("r14,"):
            has_vreg = True
    if n_ctx >= 5 and n_flags >= 2 and (n_flagimul >= 1 or has_vreg):
        cands.append((rva, n_ctx, n_flags, n_flagimul, has_vreg))

print(f"\ndispatcher-shaped EXECUTED blocks: {len(cands)}")
for rva, nc, nf, ni, hv in cands[:25]:
    idx = order.index(rva)
    print(f"  #{idx:4d} 0x{rva:X}: ctx={nc} flags={nf} flagimul={ni} vreg={hv}")
