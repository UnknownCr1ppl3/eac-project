"""Rank-2 constant scan: which hash family do OUR builds use?
Scan Nov-18 (RUST_LIVE), Nov-23, eos.sys, Nov-6 for the public constants:
  0xFF51AFD7ED558CCD  MurmurHash3 finalizer (Nov-17 build family)
  0x9E3779B185EBCA87  splitmix64 (v3.2.0.0)
  0x6EED0E9DA4D94A4B  xxh R10 (2025-10 verifier build)
  0x02ADE4F2FB61EBF9  API-table fixed prime (2025-10)
  0xE7AECCAE / 0x5163F18C  record-walker magic (rotated off in Nov-17)
Also CR8 instructions (mov r,cr8 / mov cr8,r) in .text = the IRQL probe.
"""
import struct

BUILDS = {
    "Nov-18 RUST_LIVE": r"C:\Users\kian\Desktop\EAC\eac\EasyAntiCheat_EOS_RUST_LIVE.sys",
    "Nov-23": r"C:\Users\kian\Desktop\EAC\eac\EasyAntiCheat_EOS_NOV23.sys",
    "eos.sys (UC)": r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\fs_x86_64\eos.sys",
}

CONSTS = {
    "Murmur3 0xFF51AFD7ED558CCD": 0xFF51AFD7ED558CCD,
    "splitmix 0x9E3779B185EBCA87": 0x9E3779B185EBCA87,
    "xxh R10 0x6EED0E9DA4D94A4B": 0x6EED0E9DA4D94A4B,
    "prime 0x02ADE4F2FB61EBF9": 0x02ADE4F2FB61EBF9,
    "walker 0xE7AECCAE": 0xE7AECCAE,
    "walker 0x5163F18C": 0x5163F18C,
}

for label, path in BUILDS.items():
    try:
        data = open(path, "rb").read()
    except OSError as e:
        print(f"{label}: {e}")
        continue
    print(f"\n=== {label} ({len(data):,} bytes) ===")
    for name, val in CONSTS.items():
        pat = val.to_bytes(8, "little")
        n = 0
        pos = 0
        while True:
            i = data.find(pat, pos)
            if i == -1:
                break
            n += 1
            pos = i + 1
        # also 4-byte form for the walker magics
        if val <= 0xFFFFFFFF:
            pat4 = val.to_bytes(4, "little")
            n4 = data.count(pat4)
            print(f"  {name:30s}: {n:5d} (qword)  {n4:6d} (dword)")
        else:
            print(f"  {name:30s}: {n:5d} (qword)")

    # CR8 instruction scan in the whole file:
    # mov r64, cr8: REX.W(BIT) 0F 20 C0 with reg field=CR8(8) -> modrm C0 needs REX.R
    #   => 44 0F 20 C0 (mov rax,cr8)... actually reg field: cr8 = 8 -> needs REX.R(4X)
    #   0F 20 /r with reg=000 is CR0; CR8 requires REX prefix with R bit and reg=000
    # simplest robust: find 0F 20 / 0F 22 pairs and report counts + a few offsets
    cr8_read = 0
    cr8_write = 0
    samples = []
    for i in range(len(data) - 4):
        rex = data[i]
        if rex in (0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
                   0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F):
            if data[i+1] == 0x0F and data[i+2] == 0x20:
                modrm = data[i+3]
                if (modrm & 0xF8) == 0x80 and (rex & 0x04):  # reg field 000 + REX.R -> CR8
                    cr8_read += 1
                    if len(samples) < 4:
                        samples.append(f"read@{i:#x}")
            elif data[i+1] == 0x0F and data[i+2] == 0x22:
                modrm = data[i+3]
                if (modrm & 0xF8) == 0x80 and (rex & 0x04):
                    cr8_write += 1
                    if len(samples) < 8:
                        samples.append(f"write@{i:#x}")
    print(f"  CR8 reads: {cr8_read}, writes: {cr8_write}  {samples}")
