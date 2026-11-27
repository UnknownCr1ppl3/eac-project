"""THE REPLAY: interpret the 137 verdict-window blocks over the captured
entry state. Outputs the accumulator trajectory and every nonzero al
contribution — the natural fail chain."""
import json, re, struct, glob, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

d = json.load(open(r"C:\Users\kian\Desktop\EAC\eac\verdict_executed_path.json"))

# frame memory: bpdump at rbp-0x400 len 0x800
bp = 0xFFFFF80004747CC0
dump_file = sorted(glob.glob(r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\bpdump_FFFFF800047478C0_800.bin"))[-1]
frame = open(dump_file, "rb").read()
FRAME_BASE = bp - 0x400

def mem_read(addr, n):
    off = addr - FRAME_BASE
    if 0 <= off and off + n <= len(frame):
        return int.from_bytes(frame[off:off + n], "little")
    return None

# entry state (run57 hit 1)
R = {0: 0xFFFFF80001F17FFF, 1: 0, 2: 0, 3: 0, 4: 0xFFFFF80004747A78,
     5: bp, 6: 0, 7: 0, 8: 0, 9: 0xFFFFF80001A8B778, 10: 0, 11: 0,
     12: 0xFFFFF80004747A80, 13: 0, 14: 0, 15: 0x8560865E91EFB05F}
M64 = (1 << 64) - 1
flags = {"ZF": 0, "CF": 0, "SF": 0, "OF": 0}

NAMES = {0:"rax",1:"rcx",2:"rdx",3:"rbx",4:"rsp",5:"rbp",6:"rsi",7:"rdi",
         8:"r8",9:"r9",10:"r10",11:"r11",12:"r12",13:"r13",14:"r14",15:"r15"}

md = Cs(CS_ARCH_X86, CS_MODE_64)

def reg_id(name):
    n = name.rstrip("abcd")  # rax->rax, al->a? handle explicitly
    if name in NAMES.values():
        return [k for k, v in NAMES.items() if v == name][0]
    return None

def set_reg(name, val):
    base = {"al": (0, 0xFF), "eax": (0, 0xFFFFFFFF), "rax": (0, M64),
            "cl": (1, 0xFF), "ecx": (1, 0xFFFFFFFF), "rcx": (1, M64),
            "dl": (2, 0xFF), "edx": (2, 0xFFFFFFFF), "rdx": (2, M64),
            "bl": (3, 0xFF), "ebx": (3, 0xFFFFFFFF), "rbx": (3, M64),
            "sil": (6, 0xFF), "esi": (6, 0xFFFFFFFF), "rsi": (6, M64),
            "dil": (7, 0xFF), "edi": (7, 0xFFFFFFFF), "rdi": (7, M64),
            "r8b": (8, 0xFF), "r8d": (8, 0xFFFFFFFF), "r8": (8, M64),
            "r9b": (9, 0xFF), "r9d": (9, 0xFFFFFFFF), "r9": (9, M64),
            "r10b": (10, 0xFF), "r10d": (10, 0xFFFFFFFF), "r10": (10, M64),
            "r11b": (11, 0xFF), "r11d": (11, 0xFFFFFFFF), "r11": (11, M64),
            "r12b": (12, 0xFF), "r12d": (12, 0xFFFFFFFF), "r12": (12, M64),
            "r13b": (13, 0xFF), "r13d": (13, 0xFFFFFFFF), "r13": (13, M64),
            "r14b": (14, 0xFF), "r14d": (14, 0xFFFFFFFF), "r14": (14, M64),
            "r15b": (15, 0xFF), "r15d": (15, 0xFFFFFFFF), "r15": (15, M64),
            "rsp": (4, M64), "rbp": (5, M64)}.get(name)
    if base is None:
        return False
    idx, mask = base
    if mask == 0xFF:
        R[idx] = (R[idx] & ~0xFF) | (val & 0xFF)
    elif mask == 0xFFFFFFFF:
        R[idx] = (R[idx] & ~0xFFFFFFFF) | (val & 0xFFFFFFFF)
    else:
        R[idx] = val & M64
    return True

def get_reg(name):
    base = {"al": (0, 0xFF), "eax": (0, 0xFFFFFFFF), "rax": (0, M64),
            "cl": (1, 0xFF), "ecx": (1, 0xFFFFFFFF), "rcx": (1, M64),
            "dl": (2, 0xFF), "edx": (2, 0xFFFFFFFF), "rdx": (2, M64),
            "bl": (3, 0xFF), "ebx": (3, 0xFFFFFFFF), "rbx": (3, M64),
            "sil": (6, 0xFF), "esi": (6, 0xFFFFFFFF), "rsi": (6, M64),
            "dil": (7, 0xFF), "edi": (7, 0xFFFFFFFF), "rdi": (7, M64),
            "r8b": (8, 0xFF), "r8d": (8, 0xFFFFFFFF), "r8": (8, M64),
            "r9b": (9, 0xFF), "r9d": (9, 0xFFFFFFFF), "r9": (9, M64),
            "r10": (10, M64), "r10d": (10, 0xFFFFFFFF), "r10b": (10, 0xFF),
            "r11": (11, M64), "r11d": (11, 0xFFFFFFFF), "r11b": (11, 0xFF),
            "r12": (12, M64), "r12d": (12, 0xFFFFFFFF), "r12b": (12, 0xFF),
            "r13": (13, M64), "r13d": (13, 0xFFFFFFFF), "r13b": (13, 0xFF),
            "r14": (14, M64), "r14d": (14, 0xFFFFFFFF), "r14b": (14, 0xFF),
            "r15": (15, M64), "r15d": (15, 0xFFFFFFFF), "r15b": (15, 0xFF),
            "rsp": (4, M64), "rbp": (5, M64)}.get(name)
    if base is None:
        return None
    return R[base[0]] & base[1]

def parse_mem(op):
    # [rbp - 0x210], [rsp + 0xc], [rax + rdx], [r12 + 0x58], [rip...] unsupported
    m = re.match(r"\[([a-z0-9]+) ([+-]) (0x[0-9a-f]+|\d+)\]", op)
    if m:
        b = get_reg(m.group(1))
        off = int(m.group(3), 0 if m.group(3).startswith("0x") else 10)
        return (b - off) if m.group(2) == "-" else (b + off)
    m = re.match(r"\[([a-z0-9]+)\]", op)
    if m:
        return get_reg(m.group(1))
    return None

def read_operand(op):
    if op.startswith("["):
        a = parse_mem(op)
        if a is None:
            return None
        return mem_read(a, 8)
    v = get_reg(op)
    if v is not None:
        return v
    if op.startswith("0x"):
        return int(op, 16)
    return None

trace = []
PATCH = sys.argv[1] if len(sys.argv) > 1 else "none"
PATCH_MAP = {
    (0x15451EA, 0x15451EA): 0xED,   # r14b bits (natural [r12+0x1B0] low byte)
    (0x15451EA, 0x1545201): 0xFF,   # cl (the r9 cmp result)
    (0x297AF8F, 0x297AF94): 0xDF,   # dl bits (keep only the sbb<<5 bit 0x20)
}
def active(key):
    if PATCH == "none":
        return 0
    if PATCH == "all":
        return PATCH_MAP.get(key, 0)
    if PATCH == "r14b" and key == (0x15451EA, 0x15451EA):
        return 0xED
    if PATCH == "cl" and key == (0x15451EA, 0x1545201):
        return 0xFF
    if PATCH == "dl" and key == (0x297AF8F, 0x297AF94):
        return 0xDF
    return 0

for bi, e in enumerate(d):
    block_trace = []
    for a, mn, o in e["insns"]:
        try:
            if mn == "mov" or mn == "movabs":
                dst, src = o.split(", ", 1)
                if dst.startswith("["):
                    pass  # frame writes: record, skip (we only need reads)
                else:
                    v = read_operand(src)
                    if v is None and "ptr" in src:
                        m = re.search(r"(byte|word|dword|qword) ptr (.+)", src)
                        if m:
                            addr = parse_mem(m.group(2))
                            if addr is not None:
                                v = mem_read(addr, {"byte": 1, "word": 2, "dword": 4, "qword": 8}[m.group(1)])
                    if v is not None:
                        if "ptr" in dst:
                            pass
                        else:
                            set_reg(dst, v)
            elif mn == "xor":
                dst, src = o.split(", ", 1)
                if dst == src:
                    set_reg(dst, 0)
                    flags["ZF"] = 1
                else:
                    dv, sv = read_operand(dst), read_operand(src)
                    if dv is not None and sv is not None:
                        r = (dv ^ sv) & M64
                        set_reg(dst, r)
                        flags["ZF"] = int(r == 0)
            elif mn == "imul":
                # imul a, b  or imul a, b, imm
                parts = o.split(", ")
                if len(parts) == 2:
                    dst, src = parts
                    dv, sv = get_reg(dst), read_operand(src)
                    if dv is not None and sv is not None:
                        set_reg(dst, (dv * sv) & M64)
                elif len(parts) == 3:
                    dst, src, imm = parts
                    sv = read_operand(src)
                    if sv is not None:
                        set_reg(dst, (sv * int(imm, 0)) & M64)
            elif mn == "add":
                dst, src = o.split(", ", 1)
                dv, sv = get_reg(dst), read_operand(src)
                if dv is not None and sv is not None:
                    r = dv + sv
                    flags["CF"] = int(r > M64)
                    set_reg(dst, r & M64)
            elif mn == "sub":
                dst, src = o.split(", ", 1)
                dv, sv = get_reg(dst), read_operand(src)
                if sv is None and src.startswith("0x"):
                    sv = int(src, 16)
                if dv is not None and sv is not None:
                    flags["CF"] = int(dv < sv)
                    r = (dv - sv) & M64
                    set_reg(dst, r)
                    flags["ZF"] = int(r == 0)
            elif mn == "sbb":
                dst, src = o.split(", ", 1)
                dv, sv = get_reg(dst), read_operand(src)
                if sv is None and src.startswith("0x"):
                    sv = int(src, 16)
                if dv is not None and sv is not None:
                    r = dv - sv - flags["CF"]
                    flags["CF"] = int(dv < sv + flags["CF"])
                    set_reg(dst, r & M64)
            elif mn == "shr":
                dst, src = o.split(", ", 1)
                dv = get_reg(dst)
                if dv is not None:
                    if src == "cl":
                        dv >>= (R[1] & 63)
                    else:
                        dv >>= (int(src, 0) & 63)
                    set_reg(dst, dv)
            elif mn == "shl":
                dst, src = o.split(", ", 1)
                dv = get_reg(dst)
                if dv is not None:
                    dv <<= (int(src, 0) & 63)
                    set_reg(dst, dv)
            elif mn == "and":
                dst, src = o.split(", ", 1)
                dv, sv = get_reg(dst), read_operand(src)
                if dv is not None and sv is not None:
                    set_reg(dst, dv & sv)
                    if dst == "eax" and a == 0x1545206:
                        trace.append((e["rva"], a, f"VERDICT-SITE eax = 0x{(dv & sv) & 0xFFFFFFFF:X}"))
            elif mn == "or":
                dst, src = o.split(", ", 1)
                dv, sv = get_reg(dst), read_operand(src)
                if dv is not None and sv is not None:
                    r = dv | sv
                    if dst == "al":
                        mask = active((e["rva"], a))
                        if mask:
                            r &= ~mask & 0xFF
                        trace.append((e["rva"], a, f"or al -> al now 0x{r & 0xFF:02X}"))
                    set_reg(dst, r)
            elif mn in ("setne", "sete", "seta", "setb"):
                reg = o
                if mn == "setne":
                    set_reg(reg, 0 if flags["ZF"] else 1)
                elif mn == "sete":
                    set_reg(reg, 1 if flags["ZF"] else 0)
                elif mn == "seta":
                    set_reg(reg, 1 if (not flags["CF"] and not flags["ZF"]) else 0)
                elif mn == "setb":
                    set_reg(reg, 1 if flags["CF"] else 0)
            elif mn == "cmp":
                dst, src = o.split(", ", 1)
                dv, sv = read_operand(dst), read_operand(src)
                if sv is None and src.startswith("0x"):
                    sv = int(src, 0)
                if dv is not None and sv is not None:
                    flags["CF"] = int(dv < sv)
                    flags["ZF"] = int(dv == sv)
            elif mn == "test":
                dst, src = o.split(", ", 1)
                dv, sv = read_operand(dst), read_operand(src)
                if dv is not None and sv is not None:
                    flags["ZF"] = int((dv & sv) == 0)
            elif mn == "lea":
                m = re.match(r"(\w+), \[(\w+) ([+-]) (\w+)\*?(\d*)\]", o)
                if m:
                    dst, b1, sign, b2 = m.group(1), m.group(2), m.group(3), m.group(4)
                    scale = int(m.group(5) or 1)
                    bv, sv2 = get_reg(b1), get_reg(b2)
                    if bv is not None and sv2 is not None:
                        r = bv + scale * sv2 if sign == "+" else bv - scale * sv2
                        set_reg(dst, r & M64)
                    else:
                        m2 = re.match(r"(\w+), \[(\w+) ([+-]) (0x[0-9a-f]+)\]", o)
                        if m2:
                            set_reg(m2.group(1), (get_reg(m2.group(2)) + (int(m2.group(4), 0) if m2.group(3) == "+" else -int(m2.group(4), 0))) & M64)
            elif mn == "movzx":
                m = re.match(r"(\w+), (\w+)", o)
                if m:
                    v = get_reg(m.group(2))
                    if v is not None:
                        if m.group(2).endswith(("b", "l")):
                            v &= 0xFF
                        elif m.group(2).endswith("d"):
                            v &= 0xFFFFFFFF
                        set_reg(m.group(1), v)
            elif mn == "not":
                v = get_reg(o)
                if v is not None:
                    set_reg(o, (~v) & M64)
            elif mn == "neg":
                v = get_reg(o)
                if v is not None:
                    set_reg(o, (-v) & M64)
            # jmp/call/push/pop/nop: dispatch handled by the block order
        except Exception as ex:
            trace.append((e["rva"], a, f"INTERP-ERR {mn} {o}: {ex}"))
    if bi % 20 == 0:
        print(f"block {bi}/137 (0x{e['rva']:X}): rax=0x{R[0]:X} al=0x{R[0]&0xFF:02X} r9=0x{R[9]:X} r15=0x{R[15]:X}")

print(f"\nal-final = 0x{R[0] & 0xFF:02X}  (0 = pass)")
print("\nor-al trace (the fail chain):")
for rva, a, msg in trace:
    print(f"  block 0x{rva:X} @0x{a:X}: {msg}")
