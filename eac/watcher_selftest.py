"""Self-test for eosbin_watch.py: create Global\\EasyAntiCheat_EOSBin with a
known pattern, let the watcher dump it, then close."""
import ctypes, time, os

k32 = ctypes.windll.kernel32
PAGE_READWRITE = 0x04
FILE_MAP_READ = 0x0004

h = k32.CreateFileMappingW(ctypes.c_void_p(-1), None, PAGE_READWRITE, 0, 0x6000000,
                           "Global\\EasyAntiCheat_EOSBin")
if not h:
    print(f"CreateFileMapping failed gle={k32.GetLastError()}")
    raise SystemExit(1)
print(f"section created handle={h:#x}")
base = k32.MapViewOfFile(h, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, 0)
print(f"view={base:#x}")
if base:
    # header + a marker payload
    ctypes.c_uint32.from_address(base).value = 1
    ctypes.c_uint32.from_address(base + 4).value = 0x6000000
    ctypes.c_uint32.from_address(base + 8).value = 0x90000
    ctypes.c_uint32.from_address(base + 0xC).value = 0x10005
    ctypes.c_uint32.from_address(base + 0x18).value = 0x1234
    ctypes.memmove(base + 0x1C, b"EOSBIN-SELFTEST-PAYLOAD", 23)
    print("pattern written; waiting 8s for the watcher...")
    time.sleep(8)
    k32.UnmapViewOfFile(ctypes.c_void_p(base))
k32.CloseHandle(h)
print("section closed")

d = r"C:\Users\kian\Desktop\EAC\eac\eosbin"
for f in sorted(os.listdir(d)):
    print(" ", f, os.path.getsize(os.path.join(d, f)))
