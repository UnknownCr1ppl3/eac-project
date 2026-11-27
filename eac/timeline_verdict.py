"""Extract every native (keyed/emulated) call between resolver hits and the
RtlDeleteRegistryValue verdict from run97's log - the call inventory of the
verdict window."""
import re

LOG = r"C:\Users\kian\Desktop\EAC\eac\run97-ctxdump.log"
lines = open(LOG, encoding="utf-8", errors="replace").read().splitlines()

# Native/emulated calls appear as '[cpu=... tid=... pid=...] <Api>(args)'
# lines with 'kernel at ntoskrnl' or 'user at ...' context.
call_re = re.compile(
    r"\[(?P<cpu>cpu=\d+)?\s*(?P<tid>tid=\d+)\s+(?P<pid>pid=\d+)\s+"
    r"(?P<where>kernel at [\w.]+\+0x[0-9A-Fa-f]+|user at [\w.]+\+0x[0-9A-Fa-f]+)\]\s+"
    r"(?P<api>\w+)\((?P<args>.*)\)"
)
hit_re = re.compile(r"breakpoint 0xFFFFF80001C37D99 hit (\d+)")

events = []  # (index, kind, detail)
for i, ln in enumerate(lines):
    m = hit_re.search(ln)
    if m:
        events.append((i, "RESOLVER-HIT", f"hit {m.group(1)}"))
        continue
    if "RtlDeleteRegistryValue" in ln:
        events.append((i, "VERDICT-CLEANUP", ln[ln.find("RtlDelete"):][:120]))
        continue
    if "thread 168 returned" in ln:
        events.append((i, "THREAD-EXIT", ln[ln.find("thread"):][:60]))
        continue
    m = call_re.search(ln)
    if m:
        events.append((i, "call", f"{m.group('api')}({m.group('args')[:70]}) @ {m.group('where')}"))

# Print ONLY the driver system-thread (tid=168) call sequence, from the first
# resolver hit to the thread exit - the verdict window.
hits = [(i, d) for i, k, d in events if k == "RESOLVER-HIT"]
verdict = next(((i, d) for i, k, d in events if k == "VERDICT-CLEANUP"), None)
if hits:
    start = hits[0][0]
else:
    start = 0

print("=== driver thread (tid=168) calls: resolver hits -> verdict -> exit ===")
for i, kind, detail in events:
    if i < start:
        continue
    is_driver = "tid=168" in lines[i]
    if kind != "call":
        print(f"  {i:6d} == {kind:15s} {detail} ==")
    elif is_driver:
        print(f"  {i:6d} {kind:15s} {detail}")
