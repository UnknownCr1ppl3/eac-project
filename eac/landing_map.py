"""Map the final-landing neighborhood in the decrypted verdict corpus.

live_image_midverdict.bin = the driver image dumped at verdict time with the
blob pages DECRYPTED. Find: what's at the landing (0x39074D), the trampoline
(0x390752), the exit function (0x4D241C), and scan the neighborhood for
handler boundaries (to enumerate plausible alternate continuations).
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

IMG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\live_image_midverdict.bin"
BASE = 0  # file offset == RVA for a full-image dump; verify via MZ header

data = open(IMG, "rb").read()
print(f"image: {len(data):#x} bytes; MZ={data[:2]!r}")

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

def dis(rva, n, tag):
    print(f"\n=== {tag}: RVA {rva:#x} (+{n:#x}) ===")
    for insn in md.disasm(data[rva:rva + n], rva):
        print(f"  {insn.address:08X}: {insn.mnemonic:8s} {insn.op_str}")

# sanity: verify the captured blocks decode from the corpus
dis(0x185B245, 0x45, "final continuation block")
dis(0x39074D, 0x50, "the landing: exit jmp + trampoline + alternatives")
dis(0x4D241C, 0x80, "the VM exit function")

# scan +/- 0x800 around the landing for block entries: patterns like
# 'mov rbp, [r12+0x198]' (49 8b ac 24 98 01 00 00) = handler prologue
import re
zone_start = 0x39074D - 0x800
zone = data[zone_start:0x39074D + 0x800]
hits = []
for m in re.finditer(rb"\x49\x8b[\x65\x6d\x75\x85\x8d\x95\xa5\xad\xb5\xbd\xc5\xcd\xd5]", zone):
    hits.append(zone_start + m.start())
print(f"\nr12-load prologues within +/-0x800 of the landing: {len(hits)}")
for h in hits[:20]:
    print(f"  0x{h:X}")
