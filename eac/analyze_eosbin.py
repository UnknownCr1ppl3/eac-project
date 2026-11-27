"""Analyze the first real EOSBin capture: header, payload form (encrypted
CDN stream vs decrypted PE), and layout past the payload."""
import struct

f = r"C:\Users\kian\Desktop\EAC\eac\eosbin\eosbin_MANUAL_134036.bin"
data = open(f, "rb").read()
print(f"capture: {len(data):#x} bytes")

hdr = struct.unpack_from("<7I", data, 0)
print(f"header: {hdr}")
print(f"  +0x00 state        = {hdr[0]}")
print(f"  +0x04 section size = {hdr[1]:#x}")
print(f"  +0x08 field8       = {hdr[2]:#x}   <- 0 in live run (0x90000 only in the ctor!)")
print(f"  +0x0C flags        = {hdr[3]:#x}")
print(f"  +0x10 game pid     = {hdr[4]}")
print(f"  +0x14 drv status   = {hdr[5]}")
print(f"  +0x18 payload size = {hdr[6]:#x}")

# payload at +0x1C
pl = data[0x1C:0x1C + 0x200]
print(f"\npayload head (first 0x40 bytes at +0x1C):")
for off in range(0, 0x40, 16):
    b = pl[off:off+16]
    print(f"  +0x{0x1C+off:X}: {b.hex(' ')}  {''.join(chr(c) if 32 <= c < 127 else '.' for c in b)}")

# is the payload a PE?
print(f"\npayload[0:2] = {pl[0:2]!r}  (MZ = decrypted image; else encrypted CDN form)")
if pl[0:2] == b"MZ":
    e_lfanew = struct.unpack_from("<I", pl, 0x3C)[0]
    print(f"  e_lfanew={e_lfanew:#x}")
    if pl[e_lfanew:e_lfanew+4] == b"PE\0\0":
        ts = struct.unpack_from("<I", pl, e_lfanew+8)[0]
        nsec = struct.unpack_from("<H", pl, e_lfanew+6)[0]
        print(f"  PE ts={ts:#x} nsec={nsec} -> compare on-disk Nov23 build ts=0x6B03E143")

# what's past the payload end?
pe = hdr[6]
end = (0x1C + pe + 0xFFF) & ~0xFFF
print(f"\npayload ends at ~{0x1C+pe:#x}; nonzero scan past it:")
nz = 0
for off in range(end, min(len(data), 0x6000000), 0x10000):
    blk = data[off:off+0x10000]
    if blk.count(0) != len(blk):
        nz += 1
        if nz <= 8:
            print(f"  +{off:#x}: {data[off:off+16].hex(' ')}")
print(f"  nonzero 64K chunks past payload: {nz}")

# region right at 0x90000 (the ctor's 'ring window' size field)?
print(f"\nbytes at +0x90000: {data[0x90000:0x90020].hex(' ')}")
print(f"bytes at +0x100000: {data[0x100000:0x100020].hex(' ')}")
