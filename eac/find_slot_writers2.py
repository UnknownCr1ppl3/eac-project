"""Find writers of [r12+0xC0] (the sentinel slot) and [r12+0x58] (the battery
hash input) across ALL store encodings in run106's full-block capture:
  disp8 : 49 89 44 24 <d8>   / 4C 89 44 24 <d8>   (reg src, r8-15 src)
  disp32: 49 89 84 24 <d32>  / 4C 89 84 24 <d32>
  also loads into the slots don't count; only stores (89 = mov r/m, r).
"""
import re

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run106-batteryfull.log"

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

print(f"captured blocks: {len(blocks)}")

REGS = ["rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi"]
R8 = ["r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"]
WANT = {0xC0, 0x58}

hits = []
for rva in order:
    b = blocks[rva]
    i = 0
    while i < len(b) - 3:
        # 49 89 (REX.WB, base=r12) or 4C 89 (REX.WR, source r8-15, needs SIB base r12)
        if b[i] in (0x49, 0x4C) and b[i+1] == 0x89:
            modrm = b[i+2]
            if (modrm & 0xC7) == 0x04 and b[i+3] == 0x24:  # mod=00, SIB, base=r12
                hits.append((rva, i, "no-disp", None))
                i += 4
                continue
            if (modrm & 0xC7) == 0x44 and b[i+3] == 0x24:  # mod=01, disp8
                d8 = int.from_bytes(b[i+4:i+5], "little", signed=True)
                if d8 in WANT:
                    reg = REGS[(modrm >> 3) & 7] if b[i] == 0x49 else R8[(modrm >> 3) & 7]
                    hits.append((rva, i, f"disp8 {d8:#x}", reg))
                i += 5
                continue
            if (modrm & 0xC7) == 0x84 and b[i+3] == 0x24:  # mod=10, disp32
                d32 = int.from_bytes(b[i+4:i+8], "little", signed=True)
                if d32 in WANT:
                    reg = REGS[(modrm >> 3) & 7] if b[i] == 0x49 else R8[(modrm >> 3) & 7]
                    hits.append((rva, i, f"disp32 {d32:#x}", reg))
                i += 8
                continue
        i += 1

print(f"\nstores to the target slots: {len(hits)}")
for rva, off, kind, reg in hits:
    idx = order.index(rva)
    print(f"  #{idx:3d} block 0x{rva:X} +0x{off:X}: mov [r12+{kind}], {reg}")
