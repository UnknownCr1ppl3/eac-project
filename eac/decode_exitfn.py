"""Decode the FULL exit function (0x4D241C, 4096 live-decrypted bytes) and
the continuation (0x4D2D18). Find: the comparisons on [r12+0x1A0], how rbx
(the status) is selected, and every branch that leads out."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

log = open(r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run88-exitfn.log",
           encoding="utf-8", errors="replace").read().splitlines()
blocks = {}
for l in log:
    m = re.match(r".*text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-f]+)", l)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

# decode 0x4D241C until we hit the jump/ret that ends the function logic
b = blocks[0x4D241C]
print(f"=== exit function 0x4D241C ({len(b)} bytes) ===")
n = 0
for insn in md.disasm(b, 0x4D241C):
    print(f"  {insn.address:08X}: {insn.mnemonic:9s} {insn.op_str}")
    n += 1
    if insn.mnemonic in ("jmp", "ret") and n > 40:
        print(f"  --- control transfer at +{insn.address - 0x4D241C:#x} ends the linear run ---")
        break
