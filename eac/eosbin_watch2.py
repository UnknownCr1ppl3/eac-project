"""FIXED continuous EOSBin watcher (proper 64-bit restypes)."""
import ctypes, os, time, struct

k32 = ctypes.windll.kernel32
k32.OpenFileMappingW.restype = ctypes.c_void_p
k32.OpenFileMappingW.argtypes = [ctypes.c_ulong, ctypes.c_bool, ctypes.c_wchar_p]
k32.MapViewOfFile.restype = ctypes.c_void_p
k32.MapViewOfFile.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_ulong, ctypes.c_ulong, ctypes.c_size_t]
k32.UnmapViewOfFile.argtypes = [ctypes.c_void_p]
k32.CloseHandle.argtypes = [ctypes.c_void_p]
FILE_MAP_READ = 0x0004

OUT = r"C:\Users\kian\Desktop\EAC\eac\eosbin"
os.makedirs(OUT, exist_ok=True)
LOG = os.path.join(OUT, "eosbin.log")

def log(msg):
    with open(LOG, "a", encoding="utf-8") as f:
        f.write(f"{time.strftime('%Y-%m-%d %H:%M:%S')} {msg}\n")

class MBI64(ctypes.Structure):
    _fields_ = [("BaseAddress", ctypes.c_void_p), ("AllocationBase", ctypes.c_void_p),
                ("AllocationProtect", ctypes.c_ulong), ("_pad1", ctypes.c_ulong),
                ("RegionSize", ctypes.c_size_t), ("State", ctypes.c_ulong),
                ("Protect", ctypes.c_ulong), ("Type", ctypes.c_ulong), ("_pad2", ctypes.c_ulong)]

k32.VirtualQueryEx.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.POINTER(MBI64), ctypes.c_size_t]

def snapshot():
    h = k32.OpenFileMappingW(FILE_MAP_READ, False, "Global\\EasyAntiCheat_EOSBin")
    if not h:
        return None
    try:
        base = k32.MapViewOfFile(h, FILE_MAP_READ, 0, 0, 0)
        if not base:
            return None
        try:
            mbi = MBI64()
            if not k32.VirtualQueryEx(ctypes.c_void_p(-1), ctypes.c_void_p(base), ctypes.byref(mbi), ctypes.sizeof(mbi)):
                return None
            size = min(mbi.RegionSize, 0x6000000)
            buf = ctypes.string_at(base, size)
            return buf
        finally:
            k32.UnmapViewOfFile(ctypes.c_void_p(base))
    finally:
        k32.CloseHandle(h)

def summarize(buf):
    hdr = struct.unpack_from("<7I", buf, 0)
    nz = 0
    last_nz = 0
    for off in range(0, min(len(buf), 0x6000000), 0x10000):
        blk = buf[off:off + 0x10000]
        if blk.count(0) != len(blk):
            nz += 1
            last_nz = off + 0x10000
    # also hash the first payload page for cheap change detection
    sig = (hdr, nz, last_nz, hash(buf[0x1C:0x101C]))
    return sig, hdr, nz, last_nz

log("watcher-v2 start (fixed restypes)")
seq = 0
prev_sig = None
last_dump = 0
while True:
    buf = snapshot()
    if buf is None:
        time.sleep(1)
        prev_sig = None
        continue
    sig, hdr, nz, last_nz = summarize(buf)
    if sig != prev_sig:
        seq += 1
        name = os.path.join(OUT, f"eosbin_{seq:03d}_{time.strftime('%H%M%S')}.bin")
        with open(name, "wb") as f:
            f.write(buf)
        log(f"dump seq={seq} hdr={hdr} nz={nz} last={last_nz:#x} -> {os.path.basename(name)}")
        prev_sig = sig
        last_dump = time.time()
    elif time.time() - last_dump > 60:
        # periodic heartbeat capture even if unchanged
        seq += 1
        name = os.path.join(OUT, f"eosbin_{seq:03d}_{time.strftime('%H%M%S')}.bin")
        with open(name, "wb") as f:
            f.write(buf)
        log(f"heartbeat seq={seq} hdr={hdr} nz={nz}")
        prev_sig = sig
        last_dump = time.time()
    time.sleep(2)
