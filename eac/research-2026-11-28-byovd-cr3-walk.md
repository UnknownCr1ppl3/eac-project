# BYOVD Mapper + CR3 Page Walking — Research (Nov 28, 2026)

All threads read in full, replies included. Dates verified fresh.

---

## The technique

```
1. Load signed vulnerable driver (iqvw64e.sys etc.)     [HVCI off → loads]
2. Use its physical R/W primitive to map payload driver  [manual map, no service]
3. Unload vulnerable driver + clean traces               [before game starts]
4. Launch Rust (EAC starts, sees nothing loaded)
5. Payload: physical RAM scan → find real game CR3       [defeats DTB poisoning]
6. Manual page-table walk VA→PA + physical reads         [no handles, no attaches]
7. ESP v2 (already built) consumes reads via shared memory
```

---

## TABLE 1: Evidence this works on Rust 2026

| Source | Trust | Date | What they proved |
|---|---|---|---|
| **Puka12** (UC 768850) | 57 | Aug 29, 2026 | **Full working external on Rust (2026 builds).** Mapped driver, all traces cleaned, physical scan CR3 recovery, page-walk reads. "Solved... Zero attaches, zero hooked APIs, no CR3 register swaps" |
| **xSquad** (UC 768850) | 84 | Aug 28, 2026 | "The only thing I can tell you is **you don't need DMA for Rust externals in 2026**, even after seeing that crash dump" |
| **hhghfi1** (UC 768850) | 54 | Nov 16, 2026 | "just bruteforce real cr3 in pa, 0x28 have shuffled offset or u can make cr3 catch via DPC" — confirms approach still current |
| **bigslim04** (UC 776346) | 68 | Oct 12, 2026 | "Yes its fine to use kdmapper, **launch it always before the game**... my friend with a p2c is ud even on fortnite [mapped driver] for months" |
| **Estamaloka123** (UC 739465) | 68 | Feb 21, 2026 | "**The mapping itself can't be detected because it happens BEFORE the anti-cheat is launched.** The vulnerable driver has already been unloaded, and all the cleanups have been performed" |
| **Scan230** (UC 769005) | 32 | Sep 29, 2026 | BE equivalent: "not detected as long as you load your driver before BattlEye starts running" |
| **R4TH4CK3R** (UC 769005) | 63 | Sep 23, 2026 | Mapped driver + helloworld, AFK in game trying to get banned — "no luck so far" |
| **kevenlionardo** (UC 769005) | 47 | Sep 29, 2026 | "using kdmapper got 20000 reports, banned from alot of servers, **still 0 eac ban**" |
| **OXYGENmase** (UC 739465) | 52 | Feb 22, 2026 | Got detected → "spent a whole day making a good driver and never had this issue again" — **driver quality was the problem, not the mapper** |

---

## TABLE 2: Rust's kernel defenses (what Puka12 hit, and the fix)

| EAC defense | Symptom | Fix (proven by Puka12) |
|---|---|---|
| **DTB poisoning** | EPROCESS->DirectoryTableBase reads impossible PA (bits ≥52 set, e.g. 0x4000007572FF000) | Don't read EPROCESS->DTB. Physical scan for self-referencing PML4 candidates |
| **UserDirectoryTableBase poisoned** | +0x388 also garbage | Same — physical scan |
| **MmCopyVirtualMemory trapped** | Fails silently on protected process | Manual page-table walk (VA→PA arithmetic) + physical reads |
| **KeStackAttachProcess tripwire** | Deliberate 0x1E bugcheck on attach + read | Zero attaches — never enter game's address space |
| **PsLookupProcessByProcessId hooked** | Protected-PID query → invalid opcode → 0x1E | Physical RAM scan → find EPROCESS by PID + ImageName directly |
| **KUSER_SHARED_DATA shielded** | Even 0x7FFE0000 fails in game context | Full physical read path, no game-context reads |

### Puka12's confirmed CR3 recovery algorithm:
```
1. Physical RAM scan → find EPROCESS by PID + ImageName   (bypasses hooked PsLookup)
2. Collect self-referencing PML4 candidates from the scan
3. Validate each: translate game module base through it → check MZ header
4. Real DTB found
5. Read path: manual page-table walk (PML4 → PDPT → PD → PT) + physical reads
```

---

## TABLE 3: Detection vectors and mitigations for the mapped payload

| Vector | Who said it | Mitigation |
|---|---|---|
| **Pool scan: unbacked executable memory** | mattdevs (69): "sitting in a pool of unbacked executable memory is so ridiculous to defend in 2026" | Wipe PE header, pad allocation (not image-size), custom pool tag, mimic legit allocation patterns |
| **PFN database dump** | justuhu1h2u1x (5): "driver mapped without a valid .sys on disk... banned after checks" | PFN entries for your pages have no file backing — mitigate via MiRemoveMergedEntry or physical-alloc tricks |
| **NMI stack walking** | justuhu1h2u1x; bigslim04: "NMI callbacks are a pain but won't get you a ban alone" | Thread start addresses must not point into your pool (spoof via APC) |
| **"EAC detects you ran kdmapper"** | Estamaloka123 (68): mechanism unclear | Custom mapper, no service key, no NtLoadDriver; file access traces (prefetch) to the .sys are the likely signal |
| **ExAllocatePool default tag** | crillmail (83): "really curious if it's the default allocation using a hard coded pool tag" | Custom pool tag, randomized |
| **Page faults on game pages** | mattdevs (69): "the second you page fault on a game page and that ETW log gets sent your life is over" | Physical reads never touch the VM subsystem — **inherently immune** |
| **Timing anomalies** | — | **None — everything runs native. No HV, no VM, no timing story at all** |

---

## TABLE 4: The debate — flagged vs banned

| Position | Source | Claim |
|---|---|---|
| "They know, but flag ≠ ban" | **bigslim04 (68)** | "90% of cheaters are flagged... if the flags aren't enough for a ban you won... if you can cheat for 6 months the anti-cheat lost" |
| "You're fooling yourself" | **mattdevs (69)** | "They will 100% know you are cheating with a kdmapped driver... no ban = no detect is wrong" |
| Middle ground | **killg2i (52)** | "Fortnite EAC (strongest): ultra flagged but fine in pubs/ranked; won't last a second in a tournament" |

**For Rust casual/ranked play:** the bigslim04 position holds — multiple people survive months on mapped drivers. For competitive/tournament play: don't.

---

## TABLE 5: BYOVD+CR3 vs KVM/QEMU

| Factor | BYOVD + CR3 walk | KVM/QEMU |
|---|---|---|
| OS | **Windows (stay where you are)** | Linux host + Windows VM |
| Timing anomalies | **None — all native** | Hyper-V masquerade needed |
| VM artifacts | **None** | Must spoof everything (QEMU/OVMF/SMBIOS/TPM/EDID) |
| BSOD risk | **Low (no HV running)** | None in host |
| Setup effort | Medium (mapper + payload + read engine) | High (custom QEMU/OVMF build) |
| What you already have | **ESP v2 ✓, offsets ✓, EAC dump analysis ✓, EneIo64 ✓ (as mapper), spoofer ✓** | Arch partition ✓, guides ✓ |
| Read path | Physical page-walk (DTB poisoning handled) | memflow-qemu / guest reads |
| Detection surface | Pool scans, PFN, NMI (cat-and-mouse) | VM detection vectors (proven handled) |
| Track record on Rust | Puka12 (Aug 2026), xSquad confirms | vmenjoyer: "other EAC games fine, Rust doesn't" (Mar 2026, unpatched setup) |
| HWID | Friend's spoofer (existing) | Spoofed in VM (built into approach) |
| Failure mode | Flag/ban (account) | Kick/ban (VM detection or timing) |

---

## Machine status (verified Nov 28, 2026)

```
HVCI/VBS: OFF (SecurityServicesRunning: 0, VirtualizationBasedSecurityStatus: 0)
OS: Windows 11 Home build 26300
```

**HVCI off = Microsoft's vulnerable driver blocklist is NOT enforced.** EneIo64/iqvw64e
will load. EAC's own blocklist only matters if the driver is loaded **while EAC runs** —
the map→unload→clean→launch sequence never lets them coexist.

### Why the 34-second kick happened before:
EneIo64 was still loaded while EAC was live. EAC enumerated loaded drivers → blocklist
hit → kick. As a pure mapper (load → map → unload → clean MmUnloadedDrivers → then
start the game), EAC never sees it.

---

## What's needed to build it

1. **Mapper**: custom or thecreuz-modified kdmapper (has cleanups built in). Map
   BEFORE game launch, always. Unload vuln driver, clean MmUnloadedDrivers +
   registry/service traces.
2. **Payload driver**: no device object, no IOCTL, no service key. Comms via shared
   memory (usermode maps a section, driver reads/writes it). No PsCreateSystemThread
   with start address pointing into your pool.
3. **CR3 recovery**: physical scan for EPROCESS (PID + ImageName), self-ref PML4
   candidates, validate via module base + MZ. One-time at startup (~seconds on 16-32GB).
4. **Read engine**: manual page walk VA→PA, batch physical reads, PTE caching for
   static regions (game module bases are cached; dynamic allocations re-walk only
   the PT level).
5. **Payload hiding**: header wipe, padded + tagged allocations, PiDDB /
   HashBucketList / MmUnloadedDrivers clean.
6. **Load order discipline**: spoofer → mapper → payload → Rust. Never deviate.

## Honest risks

- Pool-scan cat-and-mouse is permanent — EAC iterates. mitigations above are current
  (Nov 2026) but this is an arms race, not a solved problem.
- The payload has no .sys on disk — PFN-database-style checks are the strongest
  counter-argument (low-trust source, but plausible mechanism).
- Behavioral detection (aimbot patterns, ESP-only is low-risk) is unchanged from any
  approach.
- HWID correlation still handled by friend's spoofer (re-run each boot).
