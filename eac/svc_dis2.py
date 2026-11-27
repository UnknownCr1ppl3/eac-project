import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

PATH = r"C:\Users\kian\Desktop\EAC\eac\EACService.exe"
data = open(PATH, "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.skipdata = True

# raw bytes around the constants first
print("raw 0x237e0-0x238a0:")
for off in range(0x237e0, 0x238a0, 16):
    b = data[off:off+16]
    print(f"  {off:#08x}: {b.hex(' ')}  {''.join(chr(c) if 32 <= c < 127 else '.' for c in b)}")

print()
# try disassembly from several start offsets to find one that decodes the constants as immediates
for start in (0x237c0, 0x237e0, 0x23800, 0x23820):
    print(f"=== dis from file {start:#x} (VA {start - 0x400 + 0x1000 + 0x400000:#x}) ===")
    va = start - 0x400 + 0x1000 + 0x400000
    n = 0
    for insn in md.disasm(data[start:0x238b0], va):
        note = ""
        s = insn.op_str
        if "0x6000000" in s: note = "  ; <<< 96MB"
        elif "0x90000" in s: note = "  ; <<< 0x90000"
        elif "0x10005" in s: note = "  ; <<< 0x10005"
        print(f"  {insn.address:#010x}: {insn.mnemonic:8s} {insn.op_str}{note}")
        n += 1
        if n > 60: break
    print()
