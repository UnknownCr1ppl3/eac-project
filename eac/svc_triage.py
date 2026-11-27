import struct, re

PATH = r"C:\Users\kian\Desktop\EAC\eac\EACService.exe"
data = open(PATH, "rb").read()
print(f"size: {len(data)}")

# PE headers
pe = struct.unpack_from("<I", data, 0x3C)[0]
mach = struct.unpack_from("<H", data, pe + 4)[0]
print(f"machine: {mach:#x} ({'x86' if mach == 0x14C else 'x64' if mach == 0x8664 else '?'})")
nsec = struct.unpack_from("<H", data, pe + 6)[0]
opt = struct.unpack_from("<H", data, pe + 20)[0]
magic = struct.unpack_from("<H", data, pe + 24)[0]
print(f"sections: {nsec}, optmagic: {magic:#x} ({'PE32' if magic == 0x10B else 'PE32+'})")
base = struct.unpack_from("<I" if magic == 0x10B else "<Q", data, pe + 24 + 28)[0]
print(f"imagebase: {base:#x}")
sec0 = pe + 24 + opt
secs = []
for i in range(nsec):
    off = sec0 + i * 40
    name = data[off:off + 8].rstrip(b"\0").decode(errors="replace")
    vsz, va, rsz, rptr = struct.unpack_from("<IIII", data, off + 8)
    secs.append((name, va, vsz, rptr, rsz))
    print(f"  {name:10s} VA={va:#x} VSZ={vsz:#x} RAW={rptr:#x} RSZ={rsz:#x}")

def rva2off(rva):
    for name, va, vsz, rptr, rsz in secs:
        if va <= rva < va + max(vsz, rsz):
            return rptr + (rva - va)
    return None

# import table
imp_rva = struct.unpack_from("<I", data, pe + 24 + (96 if magic == 0x10B else 112))[0]
print(f"\nimports rva: {imp_rva:#x}")
off = rva2off(imp_rva)
if off:
    while True:
        ent = data[off:off + 20]
        if len(ent) < 20 or ent == b"\0" * 20:
            break
        name_rva = struct.unpack_from("<I", ent, 12)[0]
        noff = rva2off(name_rva)
        if not noff:
            break
        end = data.index(b"\0", noff)
        dll = data[noff:end].decode(errors="replace")
        funcs = []
        thunk_rva = struct.unpack_from("<I", ent, 0)[0] or struct.unpack_from("<I", ent, 16)[0]
        toff = rva2off(thunk_rva)
        while toff and len(funcs) < 400:
            val = struct.unpack_from("<I", data, toff)[0]
            if val == 0:
                break
            if val & 0x80000000:
                funcs.append(f"ord{val & 0xFFFF}")
            else:
                fo = rva2off(val)
                if fo:
                    fe = data.index(b"\0", fo + 2)
                    funcs.append(data[fo + 2:fe].decode(errors="replace"))
            toff += 4
        interesting = [f for f in funcs if re.search(r"Map|Section|View|File|Event|Wait|Mem|Virtual|Service|Reg|Crypt|Hash", f, re.I)]
        print(f"  {dll}: {len(funcs)} imports; interesting: {interesting[:24]}")
        off += 20

# strings of interest
print("\nstrings:")
for pat in [rb"EasyAntiCheat[\w_-]*", rb"EOSBin", rb"Global\\[\w_-]+"]:
    hits = set(m.group(0).decode() for m in re.finditer(pat, data))
    for h in sorted(hits)[:20]:
        print(f"  {h}")

# known header constants
print("\nheader constants (1, 0x6000000, 0x90000, 0x10005) xrefs:")
for name, val, size in [("u32 1", 1, 4), ("0x6000000", 0x6000000, 4), ("0x90000", 0x90000, 4), ("0x10005", 0x10005, 4), ("0x6000000 q", 0x6000000, 8)]:
    b = val.to_bytes(size, "little")
    hits = [m.start() for m in re.finditer(re.escape(b), data)]
    hits = [h for h in hits if any(r <= h < r + max(vsz, rsz) and (nm in (".text", ".data", ".rdata", ".rodata")) for nm, _, vsz, r, rsz in secs)]
    print(f"  {name}: {len(hits)} hits in code/data: {[f'{h:#x}' for h in hits[:10]]}")
