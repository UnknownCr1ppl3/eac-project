"""Disassemble around each sentinel-select site in the Nov-18 driver's
on-disk .text/blob: find which one stores to [r12+0xC0] (the gate frame's
slot) and what condition selects sentinel-vs-real."""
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
    vsize, vaddr, rsize, rptr = struct.unpack_from("<IIII", data, off + 8)
    secs.append((vaddr, vsize, rptr, rsize))

def rva2off(rva):
    for vaddr, vsize, rptr, rsize in secs:
        if vaddr <= rva < vaddr + max(vsize, rsize):
            return rptr + (rva - vaddr)
    return None

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

SITES = [0x93b4, 0x9934, 0x9e82, 0xa3c1, 0xa621, 0xa881, 0x2d7b8, 0xa4b2c, 0x28c784f]

for site in SITES:
    off = rva2off(site)
    # back up a bit to catch the preceding compare
    start = off - 0x30
    code = data[start:start + 0xC0]
    base_rva = site - 0x30
    print(f"\n=== site rva 0x{site:X} (file 0x{off:X}) ===")
    for insn in md.disasm(code, base_rva):
        note = ""
        op = insn.op_str
        if "r12 + 0xc0" in op:
            note = "  <<< *** THE +0xC0 STORE ***"
        elif "r12 +" in op:
            note = "  <<< ctx"
        elif insn.mnemonic.startswith("cmov"):
            note = "  <<< SELECT"
        elif "0x8000000000000000" in op:
            note = "  <<< SENTINEL"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
