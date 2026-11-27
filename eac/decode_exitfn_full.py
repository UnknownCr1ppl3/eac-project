"""Full decode of the live-captured exit function + continuation.
Targets: (a) every compare/flag on r11, (b) any materialization of
0xC000026C or small status constants, (c) the final control transfer."""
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

out = []
for rva in (0x4D241C, 0x4D2D18):
    b = blocks[rva]
    out.append(f"=== 0x{rva:X} ({len(b)} bytes) ===")
    n_ins = 0
    for insn in md.disasm(b, rva):
        line = f"  {insn.address:08X}: {insn.mnemonic:9s} {insn.op_str}"
        note = ""
        if insn.mnemonic in ("cmp", "test") and ("r11" in insn.op_str or "rbx" in insn.op_str):
            note = "   <<< r11/rbx FLAG"
        elif insn.mnemonic.startswith("set") or insn.mnemonic == "cmova" or insn.mnemonic == "cmovb":
            note = "   <<< FLAG CAPTURE"
        elif "0xc000026c" in insn.op_str.lower() or "0x26c" in insn.op_str.lower():
            note = "   <<< STATUS CONST?"
        elif "movabs" in insn.mnemonic and "rbx" in insn.op_str:
            note = "   <<< RBX CONST"
        elif insn.mnemonic == "jmp" or (insn.mnemonic.startswith("j") and insn.mnemonic != "jmp"):
            note = f"   <<< BRANCH"
        elif "r12" in insn.op_str and insn.mnemonic == "mov" and "[" in insn.op_str.split(",")[0]:
            note = "   <<< CTX WRITE"
        out.append(line + note)
        n_ins += 1
    out.append(f"  ({n_ins} instructions decoded)")

print("\n".join(out))
