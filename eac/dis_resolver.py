"""Disassemble the keyed resolver (RVA 0x1A9D99) from the on-disk Nov-18
driver — native .text, statically readable. Goal: find which register carries
the per-call hash target and how the name-walk compare works."""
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

RVA = 0x1A9D99
off = rva2off(RVA)
print(f"resolver 0x{RVA:X} -> file 0x{off:X}")
code = data[off:off + 0x300]
for insn in md.disasm(code, RVA):
    note = ""
    s = insn.op_str
    if "0xb929c359d056048e" in s.lower():
        note = "   <<< THE CONTEXT KEY (rdx/rsi at every hit)"
    elif insn.mnemonic == "call":
        note = "   <<< CALL"
    elif insn.mnemonic in ("cmp", "test"):
        note = "   <<< COMPARE"
    print(f"  {insn.address:08X}: {insn.mnemonic:9s} {s}{note}")
