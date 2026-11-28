# The "dl" Mapper — Assessment & Integration Plan (Nov 28, 2026)

Source: `C:\Users\kian\Downloads\dl (1)\dl` (30 files, source-only library)

---

## What it is

A multi-backend manual mapper with a fully productized exec pipeline
(`RunExecSession`) — no debugger, fail-loud, zero-residue on failure.

### Backends

| Backend | Driver | Primitives | Status on this machine |
|---|---|---|---|
| **KdBackend** | iqvw64e.sys (Intel NAL, `\\.\Nal`, 0x80862007) | MemCopy/Fill/GetPhys/MapIoSpace, NtAddAtom call leg (legacy) | Not on disk yet |
| **IoMngrBackend** | ioManager.sys (Compal WTDMIoMngr, cross-signed 2016) | op3 phys byte (<4GB), op6 kernel-VA read, batch ops, PCI/CMOS/EC. **u32 PA wall** — no >4GB write in full decoded surface | Not on disk yet |
| **ThrottleStopBackend** | ThrottleStop.sys | **u64** phys read/write (width-capped 1/2/4/8), persistent phys map/unmap | Not on disk yet |
| **AmdBackend** | AMD (donor INF staging) | phys R/W, phys map with **user VA**, contiguous alloc, page-table walk utils | AMD machines only — not for this box |

### The exec leg (ExecSession / ExecPrime)

- Driver-own trampoline: patches a stub into the **backend driver's own rarely-used
  code path**, invokes, restores original bytes after each use — no live syscall
  patching (that's the documented fallback, `DL_EXEC_LEG_SYSCALL=1`, not built)
- PTE self-map walking (`nt!MmPteBase`), window/host PFN validation, <4GB ceiling
  gates, full readback sweeps
- Stage-1 >4GB problem on 32GB hosts: solved by routing rows above the ioManager
  u32 wire through ThrottleStop's u64 write leg — **requires HVCI off → confirmed off
  on this machine (VBS 0)**
- Residency contract: default `FreeAfterEntry` (kdmapper contract) — the payload
  must relocate itself before entry returns ("keep-free-mimic")
- Proper DRIVER_OBJECT + RegistryPath built for the entry call (not kdmapper's
  fake-arg hack)

### Machine fit

- "ACQUIRE POSTURE (measured, 32GB host / 32556 MB)" — this machine (31.5GB,
  LAPKC71F / Intel Client Systems). Per-page AWE staging, 4096-draw budget,
  scheduling-bound but measured working.

---

## The gap — what it does NOT include

1. **The payload driver ("DevoDriver") — does not exist in this folder or the EAC
   repo** (grep: zero matches). The mapper's docs describe its contract:
   - `Persist::RelocateFn` — self-relocate to a fresh allocation so the image
     pages can be freed after DriverEntry returns
   - `MapperScrub` at entry time — payload cleans PiDDBCacheTable +
     MmUnloadedDrivers for the unloaded backend services itself (the engine
     refused kernel-side scrubbing: no reachable general-write primitive)
   - Zero-initialized statics (e.g. `g_DriverObject`) — sections are zeroed
   - **The payload is exactly the CR3-walk read engine from
     `eac/research-2026-11-28-byovd-cr3-walk.md`**
2. **No runner main()** — the library has `RunExecSession(cfg)` but the
   `dl-runner` CLI referenced in comments isn't in the folder
3. **No backend .sys files** — ioManager.sys, ThrottleStop.sys, iqvw64e.sys all
   absent from System32\drivers and DriverStore (EneIo64.sys exists in
   `vm/staging/` but is not a backend this mapper's exec leg uses)
4. No build system (no .vcxproj/CMake) — 30 loose .cpp/.h files

---

## Payload design (the build)

Kernel driver PE that the mapper stages. Never loads via SCM.

```
DriverEntry(DRIVER_OBJECT, RegistryPath)      [real args from the mapper]
  ├─ 1. MapperScrub    : remove backend drivers' PiDDBCacheTable entries +
  │                      MmUnloadedDrivers rows (ioManager/ThrottleStop/iqvw64e
  │                      services, by the runner's staged names)
  ├─ 2. Persist        : ExAllocatePoolWithTag → memcpy image → reloc fix
  │                      (delta) → transfer execution → free staged pages
  ├─ 3. CR3 recovery   : MmGetPhysicalMemoryRanges → chunked MmMapIoSpace scan
  │                      → EPROCESS by PID+ImageName → self-ref PML4
  │                      candidates → validate via module base + MZ → real DTB
  │                      (defeats Rust's DTB poisoning + PsLookup hooks)
  ├─ 4. Read engine    : VA→PA manual page walk + batch physical reads,
  │                      PTE caching for static regions
  └─ 5. Comms          : named shared section (\BaseNamedObjects) + command
                         ring; system thread with start-address discipline
                         (sleeps in nt!KeDelayExecutionThread between batches)
```

### ESP wiring

`cheat/rust-esp/memory_reader.h` — replace the HV identity-mapping RustReader
with a shared-section-backed reader. Same interface (`read_memory`, `read<T>`)
so `rust_sdk.h`/`esp.cpp` don't change.

### Load order discipline (hard rule)

```
spoofer → runner (map payload + unload backends + scrub) → Rust
Never let a backend driver and EAC coexist.
```

---

## Why this path is now the front-runner

| vs the alternatives | |
|---|---|
| vs Windows Type-1 HV | No BSODs — no HV running at all. No timing war. |
| vs KVM/QEMU | No reboot to Linux, no VM artifact spoofing stack, ESP v2 already built for Windows |
| Track record | Puka12's identical architecture works on Rust 2026 (physical-scan CR3 + page-walk reads, mapped driver) |

Remaining risk: pool-scan cat-and-mouse on the persistent allocation (accepted
trade — flagged-vs-ban debate, bigslim04's position; see research doc Table 4).
