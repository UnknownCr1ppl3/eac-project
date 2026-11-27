"""Search the Nov-18 driver's on-disk native .text for the sentinel constant
0x8000000000000000 (movabs imm64 / stored qword) - the initializer of the
gate frame's +0xC0 slot. Native .text is static in the file."""
import struct

PATH = r"C:\Users\kian\Desktop\EAC\eac\EasyAntiCheat_EOS_RUST_LIVE.sys"
data = open(PATH, "rb").read()
pe = struct.unpack_from("<I", data, 0x3C)[0]
nsec = struct.unpack_from("<H", data, pe + 6)[0]
opt = struct.unpack_from("<H", data, pe + 20)[0]
sec0 = pe + 24 + opt

secs = []
for i in range(nsec):
    off = sec0 + i * 40
    name = data[off:off+8].rstrip(b"\0").decode(errors="replace")
    vsize, vaddr, rsize, rptr = struct.unpack_from("<IIII", data, off + 8)
    secs.append((name, vaddr, vsize, rptr, rsize))
    print(f"  {name:8s} va={vaddr:#010x} vs={vsize:#010x} raw={rptr:#010x} rs={rsize:#010x}")

def rva2off(rva):
    for name, vaddr, vsize, rptr, rsize in secs:
        if vaddr <= rva < vaddr + max(vsize, rsize):
            return rptr + (rva - vaddr)
    return None

# the sentinel, little-endian
SENT = bytes([0, 0, 0, 0, 0, 0, 0, 0x80])

print("\n=== sentinel occurrences in the whole file ===")
pos = 0
while True:
    i = data.find(SENT, pos)
    if i == -1:
        break
    # convert file offset to RVA
    rva = None
    for name, vaddr, vsize, rptr, rsize in secs:
        if rptr <= i < rptr + rsize:
            rva = vaddr + (i - rptr)
            sec = name
            break
    print(f"  file 0x{i:X} -> rva {rva:#x} ({sec})  ctx: {data[max(0,i-10):i+18].hex(' ')}")
    pos = i + 1
