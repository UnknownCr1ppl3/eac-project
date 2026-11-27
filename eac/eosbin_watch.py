"""EOSBin section watcher/dumper.

Polls for Global\\EasyAntiCheat_EOSBin (created by the EAC service at game
launch; SDDL grants Authenticated Users R/W/X). On first sight, dumps the
committed contents, then keeps re-dumping on change (header field or first
payload bytes differ) with timestamps, until the section disappears.

Output: C:\\Users\\kian\\Desktop\\EAC\\eac\\eosbin\\eosbin_<seq>_<ts>.bin
        + watcher log lines appended to eosbin\\eosbin.log
"""
import ctypes, ctypes.wintypes as wt, os, time, struct, sys

k32 = ctypes.windll.kernel32
FILE_MAP_READ = 0x0004
ERROR_FILE_NOT_FOUND = 2

OUT = r"C:\Users\kian\Desktop\EAC\eac\eosbin"
os.makedirs(OUT, exist_ok=True)
LOG = os.path.join(OUT, "eosbin.log")

def log(msg):
    with open(LOG, "a", encoding="utf-8") as f:
        f.write(f"{time.strftime('%Y-%m-%d %H:%M:%S')} {msg}\n")

class MEMORY_BASIC_INFORMATION32(ctypes.Structure):
    _fields_ = [("BaseAddress", ctypes.c_void_p), ("AllocationBase", ctypes.c_void_p),
                ("AllocationProtect", ctypes.c_ulong), ("RegionSize", ctypes.c_size_t),
                ("State", ctypes.c_ulong), ("Protect", ctypes.c_ulong), ("Type", ctypes.c_ulong)]

def try_open():
    h = k32.OpenFileMappingW(FILE_MAP_READ, False, "Global\\EasyAntiCheat_EOSBin")
    return h or None

def dump(h, seq):
    base = k32.MapViewOfFile(h, FILE_MAP_READ, 0, 0, 0)
    if not base:
        return None, 0
    try:
        mbi = MEMORY_BASIC_INFORMATION32()
        if not k32.VirtualQueryEx(ctypes.c_void_p(-1), ctypes.c_void_p(base), ctypes.byref(mbi), ctypes.sizeof(mbi)):
            return None, 0
        size = min(mbi.RegionSize, 0x6000000)
        buf = ctypes.string_at(base, size)
        return buf, size
    finally:
        k32.UnmapView2 = getattr(k32, "UnmapViewOfFile")
        k32.UnmapView2(ctypes.c_void_p(base))

def summarize(buf):
    hdr = struct.unpack_from("<7I", buf, 0)
    nz = 0
    last_nz = 0
    CH = 0x10000
    for off in range(0, min(len(buf), 0x6000000), CH):
        blk = buf[off:off + CH]
        if blk.count(0) != len(blk):
            nz += 1
            last_nz = off + CH
    return hdr, nz, last_nz

log("watcher start")
seq = 0
prev_sig = None
while True:
    h = try_open()
    if not h:
        time.sleep(1)
        continue
    log("section appeared")
    while True:
        buf, size = dump(h, seq)
        if buf is None:
            log(f"map failed gle={k32.GetLastError()}")
            break
        hdr, nzchunks, last_nz = summarize(buf)
        sig = (hdr, nzchunks)
        if sig != prev_sig:
            seq += 1
            name = os.path.join(OUT, f"eosbin_{seq:03d}_{time.strftime('%H%M%S')}.bin")
            with open(name, "wb") as f:
                f.write(buf)
            log(f"dump seq={seq} size={size:#x} hdr={hdr} nonzero_64k_chunks={nzchunks} last_nonzero={last_nz:#x} -> {os.path.basename(name)}")
            prev_sig = sig
        k32.CloseHandle(h)
        h = try_open()
        if not h:
            log("section gone")
            prev_sig = None
            break
        time.sleep(2)
