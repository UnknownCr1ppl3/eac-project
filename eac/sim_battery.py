"""Simulate the battery's check algebra with the natural x from run106."""
M = 1 << 64

def fold(h, K):
    cl = (h >> 60) & 0xF
    t = (h >> 32) >> cl
    return ((h ^ t) * K) % M

def hsh(x, K):
    return ((x ^ K) * K) % M

x = 0xFFFFF8000474BEC8  # natural [r12+0x58] at battery entry (run106 hit 1)

K1 = 0x8d25515922c68dd3
K2 = 0x29292c6d14776913
K3 = 0xe2ad363ae71b5d23
K4 = 0x7547446b56e332eb
K5 = 0x5ced52e3989d3637
K6 = 0xa568ba32cd31ced1
K7 = 0xcd98a75caea23919
K8 = 0x4ecb168cd1c52647
K9 = 0xc9a4ed31acea52ef

foldB = fold(hsh(x, K2), K2)
fold1 = fold(hsh(x, K1), K1)
fold3 = fold(hsh(x, K3), K3)
fold4 = fold(hsh(x, K4), K4)
fold5 = fold(hsh(x, K5), K5)

print(f"x        = 0x{x:016X}")
print(f"foldB    = 0x{foldB:016X}")
print(f"[rsp+0xE0] = fold1 ^ foldB = 0x{fold1 ^ foldB:016X}")
print()

a1 = fold3 ^ foldB
a2 = fold4 ^ foldB
b = fold5 ^ foldB
print(f"CHECK A1: 0x{a1:016X} vs 0x82e9e8b68826dd8  -> {'PASS' if a1 == 0x82e9e8b68826dd8 else 'FAIL'}")
print(f"CHECK A2: 0x{a2:016X} vs 0x91adb47a8ca631a  -> {'PASS' if a2 == 0x91adb47a8ca631a else 'FAIL'}")
print(f"CHECK B : 0x{b:016X} vs 0xa49df5b0352ad6e0  -> {'PASS' if b == 0xa49df5b0352ad6e0 else 'FAIL'}")
print()

rdi = fold(hsh(foldB, K6), K6)
c = fold(hsh(foldB, K7), K7) ^ rdi
d = fold(hsh(foldB, K8), K8) ^ rdi
e = fold(hsh(foldB, K9), K9) ^ rdi
print(f"CHECK C : 0x{c:016X} vs 0xd7f219793a980997  -> {'PASS' if c == 0xd7f219793a980997 else 'FAIL'}")
print(f"CHECK D : 0x{d:016X} vs 0x5f032e199e8c084e  -> {'PASS' if d == 0x5f032e199e8c084e else 'FAIL'}")
print(f"CHECK E : 0x{e:016X} vs 0xc5a235588c734594  -> {'PASS' if e == 0xc5a235588c734594 else 'FAIL'}")
