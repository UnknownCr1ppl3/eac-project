"""Full disassembly of dispatcher block 0x9AA31C (4096 bytes from run106's
corpus). Goal: trace the dataflow into the 3-way check at 0x9AB146:
    rax = 0x4207621a43ba79e6 ^ r12   (r12 must equal this const)
    rcx = 0x2e2626c22cbc758  ^ r11   (r11 must equal this const)
    rax = 0x1d10ff37d9391a7c ^ rbx   (rbx must equal this const)
    or rax, rcx -> ZF==0 iff all pass -> setne dl -> fail flag
Also: every WRITE to r12/r11/rbx and every vreg-file access ([r14+..] or
[rbp-0x68]+..), plus the ctx-slot reads that seed the computation."""
import re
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

b = blocks[0x9AA31C]
print(f"block 0x9AA31C: {len(b)} bytes")
insns = list(md.disasm(b, 0x9AA31C))
print(f"decoded: {len(insns)} instructions\n")

for ins in insns:
    note = ""
    op = ins.op_str
    # writes to the check registers
    if ins.mnemonic in ("mov", "movabs", "lea", "xor", "or", "and", "imul",
                        "add", "sub", "shr", "shl", "shld", "adc", "movzx", "movsx") \
       and op.startswith(("r12", "r11,", "rbx", "r11 ")):
        note = "  <<< DEF"
    if "r12 + 0" in op and ins.mnemonic in ("mov", "movzx"):
        note = "  <<< ctx READ"
    if ins.mnemonic == "mov" and op.startswith("qword ptr [r12"):
        note = "  <<< ctx WRITE"
    if "r14" in op and "[" in op:
        note = (note + "  <<< VREG" if note else "  <<< VREG")
    if "rbp - " in op:
        note = (note + "  local" if note else "  local")
    if ins.address in (0x9AB146, 0x9AB160, 0x9AB18E):
        note = "  <<< *** CHECK/FLAG/STORE ***"
    if "0x4207621a43ba79e6" in op or "0x2e2626c22cbc758" in op or "0x1d10ff37d9391a7c" in op:
        note = "  <<< CHECK CONST"
    print(f"  {ins.address:08X}: {ins.mnemonic:9s} {op}{note}")
