"""eos.sys (the PASSING build) tid=168 timeline from run33-eos-final.log:
what the success-side native-call sequence looks like in the same emulator.
Compare against the Nov-18 fail run's: hits -> ErrRpt -> gate -> hit6 ->
RtlDelete -> 0xC000026C."""
import re

LOG = r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run33-eos-final.log"
lines = open(LOG, encoding="utf-8", errors="replace").read().splitlines()

call_re = re.compile(
    r"\[cpu=\d+ tid=(\d+) pid=(\d+) (kernel at [\w.]+\+0x[0-9A-Fa-f]+|user at [\w.]+\+0x[0-9A-Fa-f]+)\]\s+(\w+)\((.*)\)"
)

n = 0
for i, ln in enumerate(lines):
    m = call_re.search(ln)
    if m and m.group(1) == "168":
        api = m.group(4)
        if api.startswith("Nt") or api in ("ZwOpenKey", "ZwFlushKey"):
            continue  # skip the ubiquitous Nt* noise
        args = m.group(5)[:80]
        print(f"  {i:6d} {api:38s} {args}")
        n += 1
        if n > 90:
            print("  ... (truncated)")
            break

print(f"\n[thread-168 status]")
for i, ln in enumerate(lines):
    if "thread 168 returned" in ln or "IoCreateDevice" in ln:
        print(f"  {i:6d} {ln[ln.find(']')+2:][:130]}")
        if i > len(lines) - 50:
            break
