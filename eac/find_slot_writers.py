"""Find the writer blocks of [r12+0x58] (and +0x1B0, +0x100) in run103's
full-block byte capture: search every captured block for the store encodings.
mov [r12+imm32], reg  = 49 89 <modrm with disp32> where modrm base=r12(100),
so: 49 89 [84|8C|94|9C|A4|AC|B4|BC] 24 <disp32>  (reg = rax..rdi)
"""
import re

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run103-slotforce.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
order = []
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        rva = int(m.group(1), 16)
        if rva not in blocks:
            order.append(rva)
        blocks[rva] = bytes.fromhex(m.group(3))

print(f"captured blocks: {len(blocks)}")

# store encodings for mov [r12+disp32], reg64:
# 49 89 /r with mod=10 (disp32), rm=100 (SIB) -> SIB: scale=0 index=100(none) base=100(r12)
# modrm = 0x84 | (reg << 3)  -> reg field rax=0..rdi=7  (49 89 = REX.WB + 89)
REGS = ["rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi"]

targets = {0x58: [], 0x1B0: [], 0x100: []}

for rva in order:
    b = blocks[rva]
    for i in range(len(b) - 7):
        if b[i] == 0x49 and b[i+1] == 0x89 and (b[i+2] & 0xC7) == 0x44:  # mod=10, rm=100 (SIB)
            reg = (b[i+2] >> 3) & 7
            if b[i+3] == 0x24:  # SIB: base=r12
                disp = int.from_bytes(b[i+4:i+8], "little", signed=True)
                if disp in targets:
                    targets[disp].append((rva, i, REGS[reg]))

for disp, hits in targets.items():
    print(f"\n=== writers of [r12+{disp:#x}] ===")
    for rva, off, reg in hits:
        idx = order.index(rva) if rva in order else -1
        print(f"  block 0x{rva:X} +0x{off:X}: mov [r12+{disp:#x}], {reg}   (trace order #{idx})")
