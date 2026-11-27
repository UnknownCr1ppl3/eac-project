"""Disassemble the cage (0xB0E08) and the entry helper (0x2832C8) of the
Nov-18 build: confirm the r12 frame construction and find which entry-path
values (GPRs, RFLAGS, stack) become the VM seed."""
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

for START, LABEL in [(0x2832C8, "entry helper 0x2832C8"), (0xB0E08, "cage/main 0xB0E08")]:
    off = rva2off(START)
    print(f"\n=== {LABEL} (file 0x{off:X}) ===")
    code = data[off:off + 0x120]
    n = 0
    for insn in md.disasm(code, START):
        note = ""
        op = insn.op_str
        if insn.mnemonic in ("pushfq", "pushf"):
            note = "  <<< RFLAGS SAVED"
        elif insn.mnemonic == "push" and not op.startswith("0x"):
            note = "  <<< GPR SAVED"
        elif insn.mnemonic == "lea" and "r12" in op and "rsp" in op:
            note = "  <<< FRAME ANCHOR r12"
        elif insn.mnemonic.startswith("movups") or insn.mnemonic.startswith("movdqu"):
            note = "  <<< XMM SAVED"
        elif insn.mnemonic in ("ret",) :
            note = "  <<< RET"
        elif insn.mnemonic == "jmp" and op.startswith("0x"):
            t = int(op, 16)
            if t > 0x38C000:
                note = "  <<< JMP INTO BLOB"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {op}{note}")
        n += 1
        if n > 45:
            print("  ...")
            break
