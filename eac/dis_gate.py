"""Disassemble the gate site on the Nov-18 driver:
- 0x46C61C: the faulting instruction (what it derefs)
- 0x46C63B: the SEH handler continuation (post-gate path)
- 0xB37D5:  the SEH filter (RVA of 0xFFFFF80001B417D5)
Native .text, statically readable."""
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

for start, length, label in [
    (0x46C5E0, 0x80, "gate site 0x46C61C + handler continuation 0x46C63B"),
    (0xB37D5, 0x60, "SEH filter 0xB37D5"),
]:
    off = rva2off(start)
    print(f"\n=== {label} (0x{start:X} -> file 0x{off:X}) ===")
    code = data[off:off + length]
    for insn in md.disasm(code, start):
        print(f"  {insn.address:08X}: {insn.mnemonic:10s} {insn.op_str}")
