"""The sentinel's ORIGIN: the code computing rcx just before the store
'mov [r12+0xC0], rcx' at 0x9AA31C+0xE72 in run106's 4096-byte capture."""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run106-batteryfull.log"

blocks = {}
line_re = re.compile(r"text_block 0x([0-9A-Fa-f]+) x(\d+) ([0-9a-fA-F]+)")
for ln in open(LOG, encoding="utf-8", errors="replace"):
    m = line_re.search(ln)
    if m:
        blocks[int(m.group(1), 16)] = bytes.fromhex(m.group(3))

md = Cs(CS_ARCH_X86, CS_MODE_64)
md.skipdata = True

for t, store_off in ((0x9AA31C, 0xE72), (0x9AAAFD, 0x691)):
    b = blocks.get(t)
    print(f"\n=== block 0x{t:X}: code before the sentinel store at +{store_off:#X} ===")
    if not b:
        continue
    insns = list(md.disasm(b, t))
    # print the ~40 instructions leading up to the store
    idx = next((i for i, ins in enumerate(insns) if ins.address >= t + store_off), len(insns))
    for ins in insns[max(0, idx - 40):idx + 3]:
        note = ""
        op = ins.op_str
        if "r12 +" in op:
            note = "  <<< ctx"
        elif "0x8000000000000000" in op:
            note = "  <<< SENTINEL CONST"
        elif ins.address == t + store_off:
            note = "  <<< THE STORE"
        print(f"  {ins.address:08X}: {ins.mnemonic:9s} {op}{note}")
