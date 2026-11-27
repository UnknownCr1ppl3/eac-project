from capstone import Cs, CS_ARCH_X86, CS_MODE_64

hexstr = (
    "41 0f b7 0e 4c 8d 7c 24 28 48 89 da 49 89 f8 4d"
    "89 f9 e8 f9 f8 ff ff 89 c5 85 c0 75 37 41 0f b7"
    "16 49 83 c6 02 4c 89 7c 24 20 4c 89 f1 49 89 d8"
    "49 89 f9 e8 68 46 00 00 89 c5 48 85 f6 74 15 85"
    "ed 75 11 48 8b 44 24 28 48 89 06 31 ed eb 05 bd"
    "05 00 09 00 48 8b 4c 24 30 48 31 e1 e8 cf 14 28"
)
code = bytes.fromhex(hexstr)
md = Cs(CS_ARCH_X86, CS_MODE_64)
for ins in md.disasm(code, 0x1780):
    print(f"0x{ins.address:04X}  {ins.mnemonic} {ins.op_str}")
