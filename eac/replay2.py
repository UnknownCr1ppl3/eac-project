"""REPLAY v2: the 137 verdict blocks with FULL memory modeling.

v1 skipped frame writes, so it could not follow the correction's key finding:
"al is later overwritten from [r12+0x198]". v2 models memory as a dict seeded
from the entry frame dump, tracks every write (all widths), and logs:
  - every access to [r12+X] (the VM ctx frame)
  - the final-status trajectory (what rax carries at the exit glue)
  - PINCH POINTS: reads of memory never written in-window (their values come
    from the pre-window census state -- the emulator/real-machine delta class)
"""
import json, re, glob, sys, struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

d = json.load(open(r"C:\Users\kian\Desktop\EAC\eac\verdict_executed_path.json"))

bp = 0xFFFFF8000474BCC0
dump_file = sorted(glob.glob(r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\bpdump_FFFFF8000474B8C0_800.bin"))[-1]
frame = open(dump_file, "rb").read()
FRAME_BASE = bp - 0x400
FRAME_END = FRAME_BASE + len(frame)

R = {0: 0xFFFFF80001F1BFFF, 1: 0, 2: 0, 3: 0, 4: 0xFFFFF8000474BA78,
     5: bp, 6: 0, 7: 0, 8: 0, 9: 0xFFFFF80001A8F778, 10: 0, 11: 0,
     12: 0xFFFFF8000474BA80, 13: 0, 14: 0, 15: 0x8560865E91EFB05F}
CTX = R[12]
M64 = (1 << 64) - 1
flags = {"ZF": 0, "CF": 0, "SF": 0, "OF": 0}

# memory: seeded lazily from the frame dump; writes recorded
MEM = {}
writes_log = []      # (block_rva, addr, width, value, is_ctx, ctx_off)
reads_log = []       # pinch points: reads not preceded by an in-window write
written = set()

WIDTHS = {"byte": 1, "word": 2, "dword": 4, "qword": 8}

def mem_read(addr, n):
    if addr is None:
        return None
    if CTX <= addr and addr + n <= CTX + 0x200 and CUR_BLOCK[0] is not None:
        # value: written state if present, else seeded
        val = 0
        for i in range(n):
            a = addr + i
            if a not in MEM:
                off = a - FRAME_BASE
                MEM[a] = frame[off] if 0 <= off < len(frame) else 0
            val |= MEM[a] << (8 * i)
        ctx_events.append(("R", CUR_BLOCK[0], CUR_INSN[0], addr - CTX, n, val))
    hit = False
    for i in range(n):
        if (addr + i) in written:
            hit = True
    if not hit:
        # seed from frame
        for i in range(n):
            a = addr + i
            if a not in MEM:
                off = a - FRAME_BASE
                MEM[a] = frame[off] if 0 <= off < len(frame) else 0
        val = int.from_bytes(bytes(MEM[addr + i] for i in range(n)), "little")
        reads_log.append((addr, n, val))
        return val
    for i in range(n):
        a = addr + i
        if a not in MEM:
            off = a - FRAME_BASE
            MEM[a] = frame[off] if 0 <= off < len(frame) else 0
    return int.from_bytes(bytes(MEM[addr + i] for i in range(n)), "little")

def mem_write(addr, n, val, rva, pc):
    if addr is None:
        return
    b = (val & ((1 << (8 * n)) - 1)).to_bytes(n, "little")
    for i in range(n):
        MEM[addr + i] = b[i]
        written.add(addr + i)
    is_ctx = CTX <= addr < CTX + 0x200
    off = addr - CTX if is_ctx else (addr - FRAME_BASE if FRAME_BASE <= addr < FRAME_END else addr - bp)
    writes_log.append((rva, pc, addr, n, val, is_ctx, off))

NAMES = {0:"rax",1:"rcx",2:"rdx",3:"rbx",4:"rsp",5:"rbp",6:"rsi",7:"rdi",
         8:"r8",9:"r9",10:"r10",11:"r11",12:"r12",13:"r13",14:"r14",15:"r15"}
REGMAP = {}
for idx, nm in NAMES.items():
    REGMAP[nm] = (idx, M64)
    if nm.startswith("r") and nm not in ("rsp", "rbp"):
        REGMAP[nm + "d"] = (idx, 0xFFFFFFFF)
        REGMAP[nm[0] + nm[1:] + "b"] = (idx, 0xFF)
REGMAP["eax"] = (0, 0xFFFFFFFF); REGMAP["al"] = (0, 0xFF)
REGMAP["ecx"] = (1, 0xFFFFFFFF); REGMAP["cl"] = (1, 0xFF)
REGMAP["edx"] = (2, 0xFFFFFFFF); REGMAP["dl"] = (2, 0xFF)
REGMAP["ebx"] = (3, 0xFFFFFFFF); REGMAP["bl"] = (3, 0xFF)
REGMAP["esi"] = (6, 0xFFFFFFFF); REGMAP["sil"] = (6, 0xFF)
REGMAP["edi"] = (7, 0xFFFFFFFF); REGMAP["dil"] = (7, 0xFF)
REGMAP["eip"] = (16, M64)

def set_reg(name, val):
    e = REGMAP.get(name)
    if not e:
        return False
    idx, mask = e
    if idx == 16:
        return False
    if mask == 0xFF:
        R[idx] = (R[idx] & ~0xFF) | (val & 0xFF)
    elif mask == 0xFFFFFFFF:
        R[idx] = (R[idx] & ~0xFFFFFFFF) | (val & 0xFFFFFFFF)
    else:
        R[idx] = val & M64
    return True

def get_reg(name):
    e = REGMAP.get(name)
    if not e:
        return None
    return R[e[0]] & e[1]

memre = re.compile(r"\[([a-z0-9]+)\s*(?:([+-])\s*(0x[0-9a-f]+|\d+))?\]")

def parse_mem(op):
    op = op.strip()
    if op.startswith("[") and op.endswith("]"):
        op = op[1:-1]
    # reg / reg+imm
    m = re.match(r"^([a-z0-9]+)\s*(?:([+-])\s*(0x[0-9a-f]+|\d+))?$", op)
    if m:
        b = get_reg(m.group(1))
        if b is None:
            return None
        if m.group(2):
            off = int(m.group(3), 0)
            return (b - off) if m.group(2) == "-" else (b + off)
        return b
    # reg+reg / reg+reg*scale / reg+reg+imm
    m = re.match(r"^([a-z0-9]+)\s*\+\s*([a-z0-9]+)(?:\s*\*\s*(\d+))?(?:\s*([+-])\s*(0x[0-9a-f]+|\d+))?$", op)
    if m:
        b = get_reg(m.group(1))
        idx = get_reg(m.group(2))
        if b is None or idx is None:
            return None
        scale = int(m.group(3) or 1)
        r = b + scale * idx
        if m.group(4):
            off = int(m.group(5), 0)
            r = r - off if m.group(4) == "-" else r + off
        return r & M64
    m = memre.match(op)
    if not m:
        return None
    b = get_reg(m.group(1))
    if b is None:
        return None
    if m.group(2):
        off = int(m.group(3), 0)
        return (b - off) if m.group(2) == "-" else (b + off)
    return b

def read_operand(op):
    if op.startswith("["):
        return mem_read(parse_mem(op), 8)
    m = re.search(r"(byte|word|dword|qword) ptr (.+)", op)
    if m:
        return mem_read(parse_mem(m.group(2)), WIDTHS[m.group(1)])
    v = get_reg(op)
    if v is not None:
        return v
    if op.startswith("0x"):
        return int(op, 16)
    try:
        return int(op, 0)
    except ValueError:
        return None

ctx_events = []   # (kind, rva, pc, ctx_off, width, value)

def note_ctx(kind, addr, n, val, rva, pc):
    if addr is None:
        return
    if CTX <= addr and addr + n <= CTX + 0x200:
        ctx_events.append((kind, rva, pc, addr - CTX, n, val))

md = Cs(CS_ARCH_X86, CS_MODE_64)
exec_count = {}
CUR_BLOCK = [None]
CUR_INSN = [None]

for bi, e in enumerate(d):
    rva = e["rva"]
    CUR_BLOCK[0] = rva
    exec_count[rva] = exec_count.get(rva, 0) + 1
    for a, mn, o in e["insns"]:
        CUR_INSN[0] = a
        try:
            if mn in ("mov", "movabs"):
                dst, src = o.split(", ", 1)
                v = read_operand(src)
                if v is not None:
                    # destination may be '[...]' or 'qword ptr [...]'
                    mm = re.search(r"(byte|word|dword|qword) ptr (.+)", dst)
                    if dst.startswith("[") or mm:
                        target = mm.group(2) if mm else dst
                        ww = WIDTHS[mm.group(1)] if mm else 8
                        addr = parse_mem(target)
                        mem_write(addr, ww, v, rva, a)
                        note_ctx("W", addr, ww, v, rva, a)
                    else:
                        set_reg(dst, v)
            elif mn == "xor":
                dst, src = o.split(", ", 1)
                if dst == src:
                    set_reg(dst, 0); flags["ZF"] = 1
                else:
                    dv, sv = read_operand(dst), read_operand(src)
                    if dv is not None and sv is not None:
                        r = (dv ^ sv) & M64
                        set_reg(dst, r); flags["ZF"] = int(r == 0)
            elif mn == "imul":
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
            elif mn in ("add", "sub", "sbb", "or", "and", "adc"):
                dst, src = o.split(", ", 1)
                dv, sv = read_operand(dst), read_operand(src)
                if sv is None and src.startswith("0x"):
                    sv = int(src, 0)
                if dv is not None and sv is not None:
                    if mn == "add":
                        r = dv + sv; flags["CF"] = int(r > M64); r &= M64
                    elif mn == "sub":
                        flags["CF"] = int(dv < sv); r = (dv - sv) & M64; flags["ZF"] = int(r == 0)
                    elif mn == "sbb":
                        r = dv - sv - flags["CF"]; flags["CF"] = int(dv < sv + flags["CF"]); r &= M64
                    elif mn == "or":
                        r = dv | sv
                    elif mn == "and":
                        r = dv & sv; flags["ZF"] = int(r == 0)
                    elif mn == "adc":
                        r = (dv + sv + flags["CF"]) & M64
                    mm = re.search(r"(byte|word|dword|qword) ptr (.+)", dst)
                    if dst.startswith("[") or mm:
                        target = mm.group(2) if mm else dst
                        ww = WIDTHS[mm.group(1)] if mm else 8
                        addr = parse_mem(target)
                        mem_write(addr, ww, r, rva, a)
                        note_ctx("W", addr, ww, r, rva, a)
                    else:
                        set_reg(dst, r)
            elif mn == "shr":
                dst, src = o.split(", ", 1)
                dv = read_operand(dst)
                if dv is not None:
                    sh = get_reg("cl") if src == "cl" else (int(src, 0) if not src.startswith("0x") or True else None)
                    if sh is not None:
                        set_reg(dst, dv >> (sh & 63))
            elif mn == "shl":
                dst, src = o.split(", ", 1)
                dv = read_operand(dst)
                if dv is not None:
                    sh = get_reg("cl") if src == "cl" else int(src, 0)
                    set_reg(dst, (dv << (sh & 63)) & M64)
            elif mn in ("setne", "sete", "seta", "setb", "setg", "setl"):
                reg = o
                if mn == "setne":
                    set_reg(reg, 0 if flags["ZF"] else 1)
                elif mn == "sete":
                    set_reg(reg, 1 if flags["ZF"] else 0)
                elif mn == "seta":
                    set_reg(reg, 1 if (not flags["CF"] and not flags["ZF"]) else 0)
                elif mn == "setb":
                    set_reg(reg, 1 if flags["CF"] else 0)
                elif mn == "setg":
                    set_reg(reg, 1 if not flags["ZF"] else 0)
                elif mn == "setl":
                    set_reg(reg, 0 if flags["ZF"] else 1)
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
                m2 = re.match(r"(\w+), \[([a-z0-9]+)\s*(?:([+-])\s*(0x[0-9a-f]+|\d+)(?:\*?(\d+))?)?\]", o)
                if m2 and m2.group(2):
                    b = get_reg(m2.group(2))
                    if b is not None:
                        off = int(m2.group(4), 0) if m2.group(4) else 0
                        r = b + (off if m2.group(3) != "-" else -off)
                        set_reg(m2.group(1), r & M64)
            elif mn == "movzx":
                m2 = re.match(r"(\w+), (\w+)", o)
                if m2:
                    v = get_reg(m2.group(2))
                    if v is not None:
                        if m2.group(2).endswith("l"):
                            v &= 0xFF
                        elif m2.group(2).endswith("d"):
                            v &= 0xFFFFFFFF
                        elif m2.group(2).endswith("w"):
                            v &= 0xFFFF
                        set_reg(m2.group(1), v)
            elif mn == "movsxd":
                m2 = re.match(r"(\w+), (\w+)", o)
                if m2:
                    v = get_reg(m2.group(2))
                    if v is not None:
                        v &= 0xFFFFFFFF
                        if v & 0x80000000:
                            v |= 0xFFFFFFFF00000000
                        set_reg(m2.group(1), v)
            elif mn == "not":
                v = get_reg(o)
                if v is not None:
                    set_reg(o, (~v) & M64)
            elif mn == "neg":
                v = get_reg(o)
                if v is not None:
                    set_reg(o, (-v) & M64)
            elif mn == "bswap":
                v = get_reg(o)
                if v is not None:
                    set_reg(o, int.from_bytes(v.to_bytes(8, "little"), "big"))
        except Exception as ex:
            print(f"INTERP-ERR block 0x{rva:X} @0x{a:X} {mn} {o}: {ex}")
    if bi % 25 == 0:
        print(f"block {bi}/137 (0x{rva:X} x{exec_count[rva]}): rax=0x{R[0]:X} al=0x{R[0]&0xFF:02X}")

print(f"\nFINAL rax = 0x{R[0]:X}  al=0x{R[0]&0xFF:02X}")
print(f"\n=== ctx-frame events ([r12+X]) ===")
for kind, rva, pc, off, n, val in ctx_events:
    print(f"  {kind} +0x{off:X} ({n}B) = 0x{val:X} @ block 0x{rva:X} insn 0x{pc:X}")
print(f"\n=== pinch-point reads (never written in-window: values = pre-window census state) ===")
seen = {}
for addr, n, val in reads_log:
    key = (addr, n)
    seen[key] = seen.get(key, 0) + 1
for (addr, n), c in sorted(seen.items()):
    where = f"ctx+0x{addr - CTX:X}" if CTX <= addr < CTX + 0x200 else (f"frame+0x{addr - FRAME_BASE:X}" if FRAME_BASE <= addr < FRAME_END else f"0x{addr:X}")
    print(f"  {where} ({n}B) = 0x{val:X}  read {c}x")
print(f"\n=== writes summary ===")
for rva, pc, addr, n, val, is_ctx, off in writes_log[-30:]:
    w = f"ctx+0x{off:X}" if is_ctx else f"0x{addr:X}"
    print(f"  W {w} ({n}B) = 0x{val:X} @ block 0x{rva:X}")

print(f"\n=== final regs ===")
NAMES2 = ["rax","rcx","rdx","rbx","rsp","rbp","rsi","rdi","r8","r9","r10","r11","r12","r13","r14","r15"]
for i, nm in enumerate(NAMES2):
    print(f"  {nm} = 0x{R[i]:X}")
print("\n=== last 6 blocks ===")
for e in d[-6:]:
    print(f"block 0x{e['rva']:X}:")
    for a, mn, o in e["insns"][:14]:
        print(f"  {a:X}: {mn} {o}")
