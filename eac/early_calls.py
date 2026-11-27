"""All tid=168 (driver system thread) native calls from the START of run99's
log - the early-init sequence before the first resolver hit. The verdict is
upstream of the gate, so the divergence lives here or in the hit1-5 window."""
import re

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run99-gateresume.log"
lines = open(LOG, encoding="utf-8", errors="replace").read().splitlines()

call_re = re.compile(
    r"\[cpu=\d+ tid=(\d+) pid=(\d+) (kernel at ([\w.]+)\+0x[0-9A-Fa-f]+|user at ([\w.]+)\+0x[0-9A-Fa-f]+)\]\s+(\w+)\((.*)\)"
)
hit_re = re.compile(r"breakpoint 0xFFFFF80001C37D99 hit (\d+)")

n = 0
for i, ln in enumerate(lines):
    m = hit_re.search(ln)
    if m:
        print(f"  {i:6d} == RESOLVER hit {m.group(1)} ==")
        n += 1
        if n >= 3:
            break
        continue
    m = call_re.search(ln)
    if m and m.group(1) == "168":
        api = m.group(6)
        args = m.group(7)[:90]
        print(f"  {i:6d} {api:35s} {args}")
