import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

PATH = r"C:\Users\kian\Desktop\EAC\eac\EACService.exe"
data = open(PATH, "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.skipdata = True

def va2off(va):
    # sections: .text VA0x1000 RAW0x400 ; .rdata VA0xb0000 RAW0xaf400 ; .data VA0xd2000 RAW0xd0600
    for sva, sraw, ssize in [(0x1000, 0x400, 0xaf000), (0xb0000, 0xaf400, 0x21200), (0xd2000, 0xd0600, 0x1c00)]:
        if sva <= va - 0x400000 < sva + ssize:
            return sraw + (va - 0x400000 - sva)
    return None

def dis(va_start, va_end, tag):
    print(f"=== {tag}: VA {va_start:#x}-{va_end:#x} ===")
    off = va2off(va_start)
    code = data[off:off + (va_end - va_start)]
    for insn in md.disasm(code, va_start):
        s = insn.op_str
        note = ""
        if "0x6000000" in s: note = "  ; <<< 96MB"
        elif "0x90000" in s: note = "  ; <<< 0x90000"
        elif "0x10005" in s: note = "  ; <<< 0x10005"
        elif insn.mnemonic == "call" and s.startswith("dword ptr ["):
            note = "  ; API-thunk"
        print(f"  {insn.address:#010x}: {insn.mnemonic:8s} {s}{note}")

dis(0x42449D, 0x424700, "events + more init")
