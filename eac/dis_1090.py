from capstone import Cs, CS_ARCH_X86, CS_MODE_64

hex_1090 = (
    "4d 85 c9 74 0a 4d 8b 11 48 85 d2 75 0a eb 26 48"
    "85 d2 74 2b 45 31 d2 b8 06 00 09 00 4d 29 d0 72"
    "1d 49 83 f8 02 72 17 66 c1 c1 08 66 42 89 0c 12"
    "4d 85 c9 74 07 49 83 c2 02 4d 89 11 31 c0 c3 b8"
    "05 00 09 00 c3"
)
md = Cs(CS_ARCH_X86, CS_MODE_64)
for ins in md.disasm(bytes.fromhex(hex_1090), 0x1090):
    print(f"0x{ins.address:04X}  {ins.mnemonic} {ins.op_str}")
