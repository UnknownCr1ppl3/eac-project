"""The eos pass-path block sequence between its ErrRpt writes and the TF
probe (0x80000004): the region where the retail build takes the fail fork.
Extract the executed entries + the key native calls for the structural
diff against the retail's fail window."""
import re

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run128-eoscorpus.log"

lines = open(LOG, encoding="utf-8", errors="replace").read().splitlines()

errrpt = None
tfprobe = None
iocreate = None
for i, ln in enumerate(lines):
    if errrpt is None and "RtlWriteRegistryValue" in ln and "ErrRpt" in ln:
        errrpt = i
    if tfprobe is None and "0x80000004" in ln:
        tfprobe = i
    if iocreate is None and "IoCreateDevice" in ln:
        iocreate = i

print(f"ErrRpt writes at line {errrpt}")
print(f"TF probe (0x80000004) at line {tfprobe}")
print(f"IoCreateDevice at line {iocreate}")
if errrpt is None or tfprobe is None:
    raise SystemExit(1)

# the text_blocks between ErrRpt and the TF probe
blocks = []
for ln in lines[errrpt:tfprobe]:
    m = re.search(r"text_block 0x([0-9A-Fa-f]+) x(\d+)", ln)
    if m:
        blocks.append((int(m.group(1), 16), int(m.group(2))))

print(f"\nblocks between ErrRpt and the TF probe: {len(blocks)}")
for rva, n in blocks:
    print(f"  0x{rva:X} x{n}")

# also: the native calls in the window
print("\nnative calls in the window:")
for ln in lines[errrpt:tfprobe]:
    if "kernel at" in ln or "user at" in ln:
        if "tid=168" in ln:
            # compact: just the API name
            m = re.search(r"\]\s+(\w+)\(", ln)
            if m:
                print(f"  {m.group(1)}")
