"""Disassemble the REAL resolver: the stub-plate code at 0x469017 that the
0x1A9D99 stub jumps to. The 0x1A9DDC 'native side' never executes (run98:
zero hits) - the resolution runs at 0x469017."""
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
    name = data[off:off+8].rstrip(b"\0").decode()
    vsize, vaddr, rsize, rptr = struct.unpack_from("<IIII", data, off + 8)
    secs.append((name, vaddr, vsize, rptr, rsize))
    print(f"  {name:8s} va={vaddr:#010x} vs={vsize:#010x} raw={rptr:#010x} rs={rsize:#010x}")

def rva2off(rva):
    for name, vaddr, vsize, rptr, rsize in secs:
        if vaddr <= rva < vaddr + max(vsize, rsize):
            return rptr + (rva - vaddr)
    return None

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

for start, label, nbytes in [(0x469017, "stub-plate resolver (jump target of 0x1A9D99)", 0x400)]:
    off = rva2off(start)
    print(f"\n=== {label}: 0x{start:X} -> file 0x{off:X} ===")
    code = data[off:off + nbytes]
    for insn in md.disasm(code, start):
        print(f"  {insn.address:08X}: {insn.mnemonic:10s} {insn.op_str}")
