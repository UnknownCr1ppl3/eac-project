"""Disassemble the REAL entry (PE AddressOfEntryPoint 0x2832F8) of the Nov-18
build: the native stub that seeds the VM (the r12 frame) from DriverEntry's
parameters and stack."""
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

ENTRY = 0x2832F8
off = rva2off(ENTRY)
print(f"=== entry 0x{ENTRY:X} (file 0x{off:X}) ===")
code = data[off:off + 0x200]
count = 0
for insn in md.disasm(code, ENTRY):
    note = ""
    if insn.mnemonic in ("jmp", "call"):
        note = "  <<< BRANCH"
    if insn.mnemonic == "call" and insn.op_str.startswith("0x"):
        tgt = int(insn.op_str, 16)
        if tgt > 0x38C000:
            note = "  <<< CALL INTO THE BLOB (the cage!)"
    print(f"  {insn.address:08X}: {insn.mnemonic:9s} {insn.op_str}{note}")
    count += 1
    if count > 60:
        break
