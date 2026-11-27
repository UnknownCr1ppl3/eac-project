import re, sys, collections

path = sys.argv[1] if len(sys.argv) > 1 else r"C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run68-int3exc.log"
lines = open(path, encoding="utf-8", errors="replace").read().splitlines()
print(f"lines: {len(lines)}")

int3 = sum(1 for l in lines if "int3 at" in l and "skipped" in l)
poison = sum(1 for l in lines if "poison-pointer execution" in l)
faults = [l for l in lines if "unhandled exception code" in l]
print(f"int3 skipped: {int3}, poison-pointer recoveries: {poison}, unhandled faults: {len(faults)}")
for l in faults[:4]:
    print("  ", l.strip()[:140])

markers = ["IoCreateDevice", "Tbsi", "FltRegister", "PsSetCreate", "CmRegister", "ObRegister",
           "SystemCodeIntegrity", "HalAcpiGetTableEx", "PsCreateSystemThread", "KeInitializeEvent"]
counts = {m: sum(1 for l in lines if m in l) for m in markers}
print("\nstorm markers:", {k: v for k, v in counts.items() if v})

tags = collections.Counter(re.findall(r"tag '([A-Za-z0-9]+)'", "\n".join(lines)))
print(f"pool tags ({len(tags)}):", " ".join(sorted(tags)))

apis = collections.Counter(re.findall(r"pid=4 kernel at [\w\.+]+\] (\w+)\(", "\n".join(lines)))
print(f"\ndriver-side distinct APIs: {len(apis)}, calls: {sum(apis.values())}")
for k, v in apis.most_common(25):
    print(f"  {k:36s} {v}")

ret = [l for l in lines if "returned, status" in l]
print("\nreturn:", [r.strip()[:110] for r in ret[:2]])

# post-gate force diagnostics
for key in ("envelope payload synthesized", "int3 at", "skipped (probe answered)",
            "poison-pointer execution", "acc-chain", "service stand-in"):
    hits = [l for l in lines if key in l]
    if hits:
        print(f"\n[{key}] x{len(hits)}")
        for l in hits[:3]:
            print("  ", l.strip()[:150])

# thread report at the bound: what is parked, and on what
rep = [l for l in lines if "thread " in l and ("WAITING" in l or "runnable" in l or "finished" in l)]
if rep:
    print(f"\n=== THREAD REPORT ({len(rep)}) ===")
    for l in rep:
        print("  ", l.strip()[l.strip().index("thread "):][:160])
