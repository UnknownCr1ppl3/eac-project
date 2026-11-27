import struct

PATH = r"C:\Users\kian\Desktop\EAC\eac\EACService.exe"
data = open(PATH, "rb").read()

def va2off(va):
    for sva, sraw, ssize in [(0x1000, 0x400, 0xaf000), (0xb0000, 0xaf400, 0x21200), (0xd2000, 0xd0600, 0x1c00)]:
        if sva <= va - 0x400000 < sva + ssize:
            return sraw + (va - 0x400000 - sva)
    return None

def rd_wstr(va, maxlen=96):
    off = va2off(va)
    if off is None:
        return None
    out = []
    for i in range(maxlen):
        c = struct.unpack_from("<H", data, off + i * 2)[0]
        if c == 0:
            break
        out.append(chr(c))
    return "".join(out)

def rd_str(va, maxlen=96):
    off = va2off(va)
    if off is None:
        return None
    end = data.find(b"\0", off, off + maxlen)
    return data[off:end:end if False else None].decode(errors="replace") if end > 0 else None

for va, tag in [(0x4beede, "section name (arg to CreateFileMappingW)"),
                (0x4bde7a, "event 1 name"), (0x4bd362, "event 2 name"), (0x4bde36, "event 3 name"),
                (0x4bd4c8, "0x4bd4c8 (2nd arg near map call)"), (0x4b1914, "float/const at 0x4b1914")]:
    w = rd_wstr(va)
    a = rd_str(va)
    print(f"{va:#x} [{tag}]: wide={w!r} ascii={a!r}")
