"""Extract the service's protocol vocabulary: wide strings + the section
constructor from EasyAntiCheat_EOS.exe (x86, unobfuscated)."""
import re

data = open(r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\fs_x86_64\EasyAntiCheat_EOS.exe", "rb").read()
print(f"service exe: {len(data)} bytes")

# UTF-16LE strings (min 4 chars)
wstr = re.findall(rb"(?:[\x20-\x7e]\x00){4,}", data)
seen = set()
print(f"\nwide strings ({len(wstr)}):")
for w in wstr:
    s = w.decode("utf-16-le")
    if s not in seen:
        seen.add(s)
        print(f"  {s}")
    if len(seen) > 120:
        break
