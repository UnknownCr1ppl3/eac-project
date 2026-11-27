"""Disassemble the cmov sentinel-selector sites with a wide window: find
which one stores to [r12+0xC0] (the gate slot) and the exact condition."""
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

# the cmov selector sites + the r12-loading sites
SITES = [(0xa3c1, 0x60), (0xa621, 0x60), (0xa881, 0x60),
         (0x2d7b8, 0xA0), (0xa4b2c, 0xA0), (0x28c784f, 0xC0)]

for site, span in SITES:
    off = rva2off(site)
    start = off - 0x28
    code = data[start:start + span + 0x28]
    base_rva = site - 0x28
    print(f"\n{'='*70}\n=== site rva 0x{site:X} ===\n{'='*70}")
    for insn in md.disasm(code, base_rva):
        note = ""
        op = insn.op_str
        if "r12 + 0xc0" in op:
            note = "  <<< *** +0xC0 ***"
        elif "r12 +" in op:
            note = "  <<< ctx"
        elif insn.mnemonic.startswith("cmov"):
            note = "  <<< SELECT"
        elif "0x8000000000000000" in op:
            note = "  <<< SENTINEL"
        elif insn.mnemonic in ("ja", "jb", "jz", "jnz", "je", "jne", "sete", "setne", "seta", "setb"):
            note = "  <<< COND"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
