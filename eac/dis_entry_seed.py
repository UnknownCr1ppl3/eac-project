"""Disassemble the Nov-18 build's DriverEntry (RVA 0x284A38) and the cage
prologue it reaches: what entry-path values (DriverObject, RegistryPath,
return address, stack leftovers) seed the r12 frame = the VM state seed."""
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

ENTRY = 0x284A38
off = rva2off(ENTRY)
print(f"=== DriverEntry 0x{ENTRY:X} (file 0x{off:X}) ===")
code = data[off:off + 0x180]
for insn in md.disasm(code, ENTRY):
    note = ""
    if insn.mnemonic == "jmp":
        note = "  <<< TAIL/CAGE JUMP"
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {insn.op_str}{note}")
        break
    if insn.mnemonic == "call":
        note = "  <<< CALL"
    print(f"  {insn.address:08X}: {insn.mnemonic:9s} {insn.op_str}{note}")

# follow the first jump/call target and disassemble it (the cage prologue)
m = None
for insn in md.disasm(code, ENTRY):
    if insn.mnemonic in ("jmp", "call"):
        tgt = int(insn.op_str, 16)
        off2 = rva2off(tgt)
        print(f"\n=== cage/handler at 0x{tgt:X} (file 0x{off2:X}) ===")
        code2 = data[off2:off2 + 0x100]
        for ins2 in md.disasm(code2, tgt):
            n2 = ""
            if ins2.mnemonic == "lea" and "r12" in ins2.op_str:
                n2 = "  <<< THE FRAME ANCHOR (r12 = rsp+8)"
            elif ins2.mnemonic in ("pushfq", "pushf"):
                n2 = "  <<< RFLAGS SAVED (seed part!)"
            elif ins2.mnemonic == "push":
                n2 = "  <<< GPR SAVED (seed part!)"
            elif ins2.mnemonic.startswith("movups"):
                n2 = "  <<< XMM SAVED (seed part!)"
            elif ins2.mnemonic == "ret":
                n2 = "  <<< FRAME DONE"
            print(f"  {ins2.address:08X}: {ins2.mnemonic:9s} {ins2.op_str}{n2}")
            if ins2.mnemonic == "ret":
                break
        break
