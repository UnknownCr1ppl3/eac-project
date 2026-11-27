import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

PATH = r"C:\Users\kian\Desktop\EAC\eac\EACService.exe"
data = open(PATH, "rb").read()
# .text: VA 0x1000, RAW 0x400 -> RVA = raw - 0x400 + 0x1000; VA = RVA + 0x400000
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.skipdata = True

def dis(raw_start, raw_end, tag):
    print(f"=== {tag}: file {raw_start:#x}-{raw_end:#x} (VA {raw_start - 0x400 + 0x1000 + 0x400000:#x}) ===")
    code = data[raw_start:raw_end]
    va = raw_start - 0x400 + 0x1000 + 0x400000
    for insn in md.disasm(code, va):
        # annotate memory operands pointing at the constant clusters
        note = ""
        s = insn.op_str
        if "0x6000000" in s: note = "  ; <<< SECTION SIZE 96MB"
        elif "0x90000" in s: note = "  ; <<< 0x90000"
        elif "0x10005" in s: note = "  ; <<< 0x10005"
        print(f"  {insn.address:#010x}: {insn.mnemonic:8s} {insn.op_str}{note}")

dis(0x23600, 0x23A00, "section creation cluster")
