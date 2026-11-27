"""Decode the TRUE executed bytes of the final blocks from run44-execbytes.log."""
import re, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

log = open(r"C:\Users\kian\Desktop\EAC\eac\run44-execbytes.log", encoding="utf-8", errors="replace").read().splitlines()
blocks = {}
for l in log:
    m = re.match(r".*text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-f]+)", l)
    if m:
        rva = int(m.group(1), 16)
        blocks.setdefault(rva, []).append((int(m.group(2)), m.group(3)))

md = Cs(CS_ARCH_X86, CS_MODE_64)

for want in (0x185B245, 0x39074D, 0x4D241C):
    if want in blocks:
        reps, hexb = blocks[want][0]
        b = bytes.fromhex(hexb)
        print(f"\n=== 0x{want:X} (x{reps}, {len(b)} bytes live-decrypted) ===")
        for insn in md.disasm(b, want):
            print(f"  {insn.address:08X}: {insn.mnemonic:9s} {insn.op_str}")
    else:
        print(f"\n0x{want:X} NOT in execbytes")

# also decode what's AROUND the landing inside the 0x39074D block bytes
if 0x39074D in blocks:
    b = bytes.fromhex(blocks[0x39074D][0][1])
    # first insn is 'jmp 0x4d241c' (5 bytes: e9 ca 1c 14 00) -> next handler at +5
    print("\n=== 0x390752 (landing+5) ===")
    for insn in md.disasm(b[5:96], 0x390752):
        print(f"  {insn.address:08X}: {insn.mnemonic:9s} {insn.op_str}")
