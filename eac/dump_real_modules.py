"""Dump the REAL SystemModuleInformation (kernel loader list) from this
machine and emit a KERNEMUL_MODULES seed file: "<name> <size-hex> <full path>".
"""
import ctypes, sys

ntdll = ctypes.windll.ntdll
SystemModuleInformation = 11

class SYSMODULE(ctypes.Structure):
    _fields_ = [("Section", ctypes.c_void_p),
                ("MappedBase", ctypes.c_void_p),
                ("ImageBase", ctypes.c_void_p),
                ("ImageSize", ctypes.c_ulong),
                ("Flags", ctypes.c_ulong),
                ("LoadOrderIndex", ctypes.c_ushort),
                ("InitOrderIndex", ctypes.c_ushort),
                ("LoadCount", ctypes.c_ushort),
                ("OffsetToFileName", ctypes.c_ushort),
                ("FullPathName", ctypes.c_char * 256)]

def dump():
    size = ctypes.c_ulong(0)
    ntdll.NtQuerySystemInformation(SystemModuleInformation, None, 0, ctypes.byref(size))
    buf = ctypes.create_string_buffer(size.value)
    st = ntdll.NtQuerySystemInformation(SystemModuleInformation, buf, size, ctypes.byref(size))
    if st != 0:
        print(f"NtQuerySystemInformation failed: 0x{st & 0xFFFFFFFF:X}")
        return []
    count = ctypes.cast(buf, ctypes.POINTER(ctypes.c_ulong))[0]
    mods = ctypes.cast(ctypes.byref(buf, 8), ctypes.POINTER(SYSMODULE))
    out = []
    for i in range(min(count, 400)):
        m = mods[i]
        full = m.FullPathName.decode("utf-8", "replace")
        name = full[m.OffsetToFileName:] if m.OffsetToFileName < len(full) else full
        out.append((m.ImageBase or 0, m.ImageSize, name, full))
    return out

mods = dump()
print(f"modules: {len(mods)}")
with open(r"C:\Users\kian\Desktop\EAC\eac\real_modules.txt", "w") as f:
    for base, sz, name, full in mods:
        # normalize path like the emulator expects: \SystemRoot\System32\... or \??\C:\Windows\...
        p = full
        if p.startswith("\\SystemRoot"):
            pass
        elif p.startswith("\\??\\C:\\Windows"):
            p = "\\SystemRoot" + p[len("\\??\\C:\\Windows"):]
        elif p.startswith("C:\\Windows"):
            p = "\\SystemRoot" + p[len("C:\\Windows"):]
        f.write(f"{name} {sz:X} {p}\n")
        print(f"  {name:24s} {sz:#10x} {p}")
