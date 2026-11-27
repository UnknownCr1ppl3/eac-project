"""Find EVERY store to [r12+0xC0] in the on-disk native .text (0x1000-
0x284324) of the Nov-18 driver, then disassemble around each: which one
materializes the gate frame's sentinel slot and under what condition."""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

PATH = r"C:\Users\kian\Desktop\EAC\eac\EasyAntiCheat_EOS_RUST_LIVE.sys"
data = open(PATH, "rb").read()
pe = struct.unpack_from("<I", data, 0x3C)[0]
nsec = struct.unpack_from("<H", data, pe + 6)[0]
opt = struct.unpack_from("<H", data, pe + 20)[0]
sec0 = pe + 24 + opt
secs = []
for i in range(nsec):
    off = sec0 + i * 40
    name = data[off:off+8].rstrip(b"\0").decode(errors="replace")
    vsize, vaddr, rsize, rptr = struct.unpack_from("<IIII", data, off + 8)
    secs.append((name, vaddr, vsize, rptr, rsize))

def rva2off(rva):
    for name, vaddr, vsize, rptr, rsize in secs:
        if vaddr <= rva < vaddr + max(vsize, rsize):
            return rptr + (rva - vaddr)
    return None

# .text bounds
TEXT_VA, TEXT_END = 0x1000, 0x1000 + 0x282324

# store encodings for [r12+0xC0]:
#  49 89 84 24 C0 00 00 00   mov [r12+0xC0], r64   (reg rax..rdi)
#  4C 89 84 24 C0 00 00 00   mov [r12+0xC0], r8-15
#  49 C7 84 24 C0 00 00 00 imm32  mov [r12+0xC0], imm32
#  49 89 87/8F... no - SIB required for r12 base
patterns = []
text_off_start = rva2off(TEXT_VA)
text_off_end = rva2off(TEXT_END)

REGS = ["rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi"]
R8 = ["r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"]

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

sites = []
for off in range(text_off_start, text_off_end - 8):
    if data[off] == 0x49 and data[off+1] == 0x89 and data[off+2] == 0x84 \
       and data[off+3] == 0x24 and data[off+4:off+8] == b"\xc0\x00\x00\x00":
        reg = REGS[(data[off+2] >> 3) & 7]
        sites.append((off, f"mov [r12+0xC0], {reg}"))
    elif data[off] == 0x4C and data[off+1] == 0x89 and data[off+2] == 0x84 \
       and data[off+3] == 0x24 and data[off+4:off+8] == b"\xc0\x00\x00\x00":
        reg = R8[(data[off+2] >> 3) & 7]
        sites.append((off, f"mov [r12+0xC0], {reg}"))
    elif data[off] == 0x49 and data[off+1] == 0xC7 and data[off+2] == 0x84 \
       and data[off+3] == 0x24 and data[off+4:off+8] == b"\xc0\x00\x00\x00":
        imm = struct.unpack_from("<i", data, off + 8)[0]
        sites.append((off, f"mov [r12+0xC0], imm {imm:#x}"))

print(f"stores to [r12+0xC0] in .text: {len(sites)}")
for off, desc in sites:
    rva = TEXT_VA + (off - text_off_start)
    print(f"  rva 0x{rva:X}: {desc}")

# disassemble around each site (one window)
for off, desc in sites[:14]:
    rva = TEXT_VA + (off - text_off_start)
    start = off - 0x40
    code = data[start:off + 0x40]
    print(f"\n=== around rva 0x{rva:X} ({desc}) ===")
    for insn in md.disasm(code, rva - 0x40):
        note = ""
        op = insn.op_str
        if "r12 + 0xc0" in op:
            note = "  <<< THE STORE"
        elif "r12 +" in op:
            note = "  <<< ctx"
        elif insn.mnemonic.startswith("cmov"):
            note = "  <<< SELECT"
        elif "0x8000000000000000" in op:
            note = "  <<< SENTINEL"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
