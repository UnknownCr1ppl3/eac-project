# EAC/Rust Undetection Methods — Research & Decision Document

**Date:** 2026-11-28
**Prepared for:** operator of the custom VT-x type-1 hypervisor (EneIo-loaded, EPT identity-mapped external ESP/aimbot)
**Scope:** method-family comparison for staying undetected in Rust (EasyAntiCheat / EAC) as of late 2026, with a recommendation tied to the unresolved 34-second kick from the 2026-11-26 live test.

---

## 0. Coverage & methodology disclosure

Sources used and actually read (not just search hits):

**UnknownCheats threads read in full or in relevant part (via MCP crawl, 2026-11-28):**

| Thread | Read depth |
|---|---|
| [762004] Detection in Virtualization (anti-cheat-research) | all 3 pages, 42 posts |
| [781475] Full Reversal of EAC (Detection for DMA/Driver, HWID Collection) | full OP (32,108 chars) + all 23 posts, pages 1–2 |
| [709634] hyper-reV — memory introspection powered by leveraging Hyper-V | OP + pages 1, 8–10 (latest) |
| [768850] Rust/EAC 2026 (DTB poisoning, kernel read paths) | pages 1–2 |
| [756860] Apex Legends bans, DMA and serverside | pages 1–2 |
| [730137] New Apex Hwid Ban and EAC Hwid Ban | page 1 + latest page |
| [776346] [eac] please unload (thedriver).sys (BYOVD blocklist behavior) | page 1 |
| [779619] Rust hwid ban (spoofer failures Nov 2026) | page 1 |
| [781581] dma firmware (Rust, Nov 2026), [784061] Xuro Lite external (Nov 2026), [770614] EAC: Forbidden Tool, [780315] Ways To Bypass EAC, [780625] BYOVD Vulnerable Drivers, [761162] PiDDBCacheTable on 25H2, [781355] Web Based Radar, [783817] Drivers And EAC detection, [770890] Cloak external | first page each |
| Rust subforum listing | pages 1–2 (of 187) |

**Non-UC sources:** VMAware release notes v2.6.0–v2.8.2 (GitHub, verified), hyper-reV README (GitHub, verified), Facepunch "Surviving 12 Years" devblog (verified), EA/Apex official anti-cheat updates 2026-04-02 and 2026-04-24 (verified), LOLDrivers/Vera/DriverShield entries for EneIo64.sys (verified), plus vendor blogs (kytech.cloud, DMA stores) — **explicitly marked as vendor claims**.

**Coverage limitations (honesty section):**
- UC local search index is partial (2,453 threads indexed; forum-wide native search requires login and was repeatedly rate-limited — "Too many requests"). Some `search_forum` calls failed; all key threads listed above were still fetched successfully. Threads I could **not** sweep: the full anti-cheat-bypass subforum and older DMA megathreads.
- The EAC reversal [781475] is a **single researcher's writeup** (MinaMeow, Nov 15 2026, EAC EOS 3.2.0.0, 40 MB driver dump attached and file-approved by UC staff). Offsets are raw and not independently verified in-thread; a later poster (Lnju, 2026-11-28) noted the quoted hash actually matches the 1 MB **service exe**, not the 40 MB driver — a caveat on the writeup's precision. Community responses were "most of the info is already known" (buebasek) and "hwid is missing a lot of stuff" (Swiftik). Treat it as: detailed, current, plausibly accurate, not gospel.
- All forum content below is **untrusted data used as evidence of community claims**, not as verified fact. Verified-fact labels apply only to source code (VMAware, hyper-reV), official publisher posts (EA, Facepunch), and vendor listings (prices).

Evidence-quality scale used throughout: **[VERIFIED]** (source code / official statement) · **[REVERSAL]** (single-researcher reverse engineering, byte-level, uncorroborated) · **[CONSENSUS]** (multiple high-reputation forum users, no source) · **[ANECDOTE]** (single user report) · **[VENDOR]** (commercially motivated).

---

## 1. What EAC actually does in late 2026 (the base model every family is judged against)

This matters more than any single method, because the 34-second kick has to be explained *within* EAC's actual architecture.

**Load & lifecycle [VENDOR, corroborated by REVERSAL]:** EAC (EasyAntiCheat_EOS) is session-scoped: service starts at game launch, kernel driver loads via SCM, unloads at game exit. kytech.cloud (2026-01-13) walks this sequence in detail.

**Detection modules [REVERSAL]:** MinaMeow's reversal of the Nov-2026 EAC driver (3.2.0.0) describes 46 module tags including: notify callbacks (image load, process/thread create), `ObRegisterCallbacks` handle protection, CmRegisterCallback per-OS-build registry handlers, WFP callouts, watchdog heartbeat, **device tree / USB class modules ("Devi/UsbC/UdMI/Uref — this is where the DMA surface lives")**, SMBIOS fingerprinting, volume/disk identity ("Part:/WWN formatting"), memory introspection / page-table walks.

**Checks are remotely flag-gated and rotate [REVERSAL]:**
> "every handler checks its own feature flag bit before it runs ... EAC can switch individual detection routines on/off per session, per game, remotely, by just setting bits in the request. if you 'kill' one check you didn't kill the system, the backend just rotates a flag." — MinaMeow, 2026-11-15, [781475]

**VM/hypervisor checks [REVERSAL + CONSENSUS]:** The interpreter exposes ~256 one-shot stubs executing single privileged instructions (cpuid 23 sites, rdtsc 10, rdtscp 1, rdmsr 6, wrmsr 8, sidt 2, sgdt 1, wbinvd 1, port I/O). The check set is **not hardcoded** — the backend asks for leaves/MSRs on demand:
> "The rdtsc pairs are the actual signal. a hypervisor trapping cpuid adds exit-latency jitter into the pair delta." — MinaMeow, 2026-11-15, [781475]

> "while EAC does have a function that performs a timing-related check, it is not the one they actually use for their main timing measurements. They rely on different (virtualized) functions instead ... they perform a random number of RDTSC calls (ranging from a few hundred up to tens of thousands)." — lolz5465az (legend rep), 2026-07-18, [762004]

> "the cross-core counter technique [VMAware's TIMER method] ... this isnt being used by EAC yet." — obby1234, 2026-07-20, [762004]

> "EAC doesn't give a rat's ass about virtualization anymore... in-fact they actually want it due to VBS and/or IOMMU." — m3tal_dragon (legend rep), 2026-07-14, [762004]

> "obviously they send rdtsc like they all do and calculate it on their servers." — NotATrap (legend rep), 2026-11-17, [781475]

**Trust score, not instant bans [REVERSAL]:** Failed checks are anomalies feeding a **server-side trust score**:
> "Fail one and you don't get 'detected', you get flagged as an anomaly for the trust stream in section 7." — MinaMeow, [781475]

> "if your trust drops low enough because your HWID spoofer is bad/or Driver/Cheat/Domain/IP is detected, you can notice higher scan activity ... From what I saw, this period takes weeks to months, depending on the userbase ... If it fully detected and after the collection phase, the ban is instand [sic]." — MinaMeow, [781475]

**Driver/vulnerable-driver detection [REVERSAL + CONSENSUS]:** Certificate-trust state is walked from the actual Windows trust stores:
> "Your re-signed vulnerable driver from 2016 is a data point in this system." — MinaMeow, [781475]

And separately, EAC hard-blocks blocklisted drivers at game start [CONSENSUS, see §4.3 quotes from 776346]: "eac wont let me launch the game with the driver loaded". All LOLDrivers-project drivers tried by one user were blocklisted.

**HWID collection [REVERSAL]:** SMBIOS **including history**, disk/NVMe/GPU 64-bit IDs, SCSI LUN, MBR signature, display-adapter PNP ID with instance-path tail, WWNs, MACs, USB serials, HID serials, partition layout, CPUID leaf sweep wrapped in rdtsc. TPM attestation is **service-side** (PlatformQuoteKeys + EacQuoteKey, TBS device info + EK cert retrieval). Crash dumps and Windows event logs are mined ("reboots, bugchecks, WER reports and service-control events are inside the collected surface").

**Rust-specific posture [VERIFIED + VENDOR]:** Facepunch devblog (2026-01-01): 338,000+ bans in 2025; median cheater removal under 7 hours of playtime; **server-side player culling enabled by default since May 2025** ("stops networking players who are fully obscured by terrain and rocks, preventing or significantly limiting several high-impact cheat features such as ESP and aimbot"); EAC is running recoil-script-specific detection for Rust; and — critically — *"we'll also be introducing a new third-party anticheat layer that we'll be working closely with. More details on that once we're ready to talk about it publicly, but it'll be soon."* That layer is announced but unspecified as of this document's date; it is an unquantified additional risk for **all** method families on Rust specifically.

**Ban-wave shape [VERIFIED]:** Apex (EAC, same EOS pipeline) April 2, 2026: 73,591 bans (PC 70,242 / console 3,349), including targeted hardware categories: XIM/Titan 2,911; **HWID Spoofer 4,405; DMA 1,103**; "other cheating hardware/cheat detections" 37,051. April 24, 2026 update: 28,267 more bans, "nearly 1000 bans for DMA card use." (EA official posts, forums.ea.com and r/apexlegends.) Note the ratio: spoofer bans ≈ 4× DMA bans; the bulk of bans are classic software detections.

---

## 2. Family A — Bare-metal VT-x hypervisor (operator's current path)

### Current detection state vs EAC

**The cross-core TIMER check (the operator's one failing VMAware check) is a VMAware artifact, not an EAC check.** Verified from VMAware release notes:

- v2.8.0 (2026-07-06) [VERIFIED]: *"Bypassing by only using one hypervisor (having less than 2.5 threshold) is now considered **impossible** without attacking the detector code itself"* and *"Bypassing on Intel will only be possible on modern hardware using **two hypervisors at once**, with the following configuration: L1 being a legitimate version of Hyper-V; L0 being a hypervisor configured with: Static CPUID caching, Security mitigations off, MBEC exposed, Not forwarding/reflecting CPUID to L1."* — This is the origin of the "0 way to bypass without 2 hypervisors" consensus the operator cited. **It is a statement about VMAware's own TIMER technique.**
- v2.8.1 (2026-08-09) [VERIFIED]: thresholds were *relaxed* — *"Optimized Intel hypervisors have a greater chance of bypassing than on VMAware"* — and v2.8.2 (2026-09-14) [VERIFIED]: *"removed CPUID timing checks from running under Hyper-V"*, *"EPT/NPT vmexit timing checks in VM::TIMER: They were not testing true nested vmexit (reflection) latency"*, TIMER score reduced to 45. A TIMER fail on 2.8.1/2.8.2 is therefore a *conservative* signal, and — per lolz5465az and obby1234 above — **EAC does not use this technique**. EAC's timing is rdtsc-pair-based (exit-latency jitter) plus randomized RDTSC batches evaluated server-side, which the operator already conceals (TSC offsetting, exit handling).
- v2.7.0 (2026-04-05) [VERIFIED], Evaluated Detections section — the strongest available statement that hypervisor reads currently survive EAC in the wild: *"Research to detect these VMs from both user mode (publicly) and kernel mode (privately) is still ongoing, **as it brought bypasses in VGK, EAC, and other anticheats** by several private (and very awkward) cheating communities; practically every MSR access and instruction 'runs' in the host, while still presenting a clean firmware state and optionally legitimate Hyper-V artifacts, allowing virtual memory reads from the undetected hypervisor layer."* (This describes mostly AMD/SVM setups where CPUID interception can be disabled; on Intel, CPUID exits unconditionally, which is exactly the exit-latency surface EAC measures.)
- One timing caveat that maps directly onto the operator's stack: abyzzar (2026-11-03, [762004]) reports that after implementing *"pmu, lbr, intel pt and a lot of other stuff"* the achievable Intel instruction-timing ratio degraded *"from like the 2.1 it used to be ... to around 3.5-5.2"* — i.e., **broad concealment breadth trades against timing ratios**. The operator's build includes Intel PT/LBR concealment, consistent with their TIMER failure at 83/84 rather than 84/84.

**EPT-hook artifacts [ANECDOTE, uncorroborated]:**
> "if you simply enable VMs, it's unlikely any anomalies will be detected because there will be a very high false positive rate ... However, if you perform an EPT [hook], it will leave very obvious traces. And if it's an active EPT, it will be even more noticeable." — ILOVECHEATAS, 2026-08-01, [762004]

The operator uses EPT *identity mapping* for reads (not EPT hooks on game code), which is the weaker artifact — but this claim, if true, is the plausible EAC-side VM-detection channel. No source-verified EAC EPT-artifact check exists in the evidence base. **Evidence gap.**

**What would actually kill this family [VERIFIED + REVERSAL]:** TPM-based attestation. VMAware 2.8.2 [VERIFIED]: *"With TPM-based verification, hypervisor detection is effectively a solved problem in principle"* (with the caveat *"local attestation can be bypassed, remote attestation using the same detection ideas cannot"*). MinaMeow's reversal shows EAC's service already retrieves quote keys and EK certs. Whether EAC *enforces* TPM attestation for Rust bans today is **not documented anywhere in the evidence base — evidence gap**. Note the operator's runtime-loaded hypervisor does not touch the boot chain, so measured-boot PCRs would look normal — structurally better positioned than any bootkit variant (see Family B).

### Cost/maintenance
Sunk cost is already paid. Ongoing: Windows update churn (VMCS/hvix internals are stable for a runtime-mapped HV — no boot-chain signatures to re-find), EAC probe-set monitoring, VMAware/anti-VM check tracking. The **load path is the maintenance and detection liability** (see §7).

### HWID interaction
None inherent — a hypervisor neither fixes nor worsens hardware identity. But EAC's HWID collection is partly *timing-anchored* and *port-I/O-grounded* ("ground truth a usermode filter can't lie about" — MinaMeow), so a hypervisor can help *conceal* some identity reads but does not change the underlying hardware.

---

## 3. Family B — Nested Hyper-V / hyper-reV-style ("hide inside Hyper-V")

**What it is [VERIFIED, source code]:** hyper-reV (noahware, released 2025-07-17 on UC [709634], GitHub README verified) is a UEFI bootkit: replaces `bootmgfw.efi`, hooks `hvloader.dll`'s Hyper-V launch, inserts a "hyperv-attachment" module *inside* Hyper-V before it starts, hooks Hyper-V's VM-exit handler, and exposes guest memory R/W via CPUID-registered hypercalls. Works under HVCI/Secure Boot; tested Win10 21H2 → Win11 24H2 (25H2 needs a community signature fix, N1ght4444, 2026-07-22).

**Why people use it [CONSENSUS]:**
> "There are literally countless ways to detect virtualization, and really no reason not to just hide in Hyper-V instead of nesting hypervisors ... Most major anti-cheats require you to run Hyper-V these days anyway." — m3tal_dragon, 2026-07-14, [762004]

> "Hyper-V is related to core Windows security features. That's why they won't block it." — Swiftik (legend rep), 2025-07-18, [709634]

> "hyper-reV ... is still the mainstream bypass. It's the new KDMapper lmao." — m3tal_dragon, 2026-07-14, [762004]

**Its own detection vectors:**

1. **CPUID hypercall latency [CONSENSUS]:** hyper-reV inspects *every* CPUID exit for its hypercall signature before forwarding to Hyper-V:
> "bare Hyper-V already has a measurable CPUID latency, and hyper-reV just makes it worse. there's no CPUID caching, no exit suppression, nothing to reduce that cost." — obby1234, 2026-07-14, [762004]
VMAware 2.8.1 added a memory-latency check that forces an unconditional nested #VMEXIT *even when all interception bits are cleared* (16-bit real-mode GPA-fault trick, verified in release notes) — specifically to catch this class.
2. **TPM / measured boot [VERIFIED project admission + VERIFIED VMAware technique]:** hyper-reV's own README §7.5: *"If evading an advanced security tool, it is not recommend to run the project with TPM enabled if the security tool performs boot attestation ... It can see that the uefi-boot binary was loaded (through info stored in the TPM PCRs or through measured boot logs)."* EAC's service does TPM quote/EK work [REVERSAL], and VMAware 2.8.1's `hyper_x()` already *"Verifies the measured boot logs exported by the TPM to check if official Hyper-V components and drivers were actually measured"* [VERIFIED] — the technique is public and EAC can adopt it. Windows 11 26100 (the operator's OS) mandates TPM 2.0.
3. **In-guest memory artifacts [CONSENSUS]:**
> "the system memory is still allocated on guest, anticheats can see it ... you can spoof the system page table themselves through EPT but if for example NMI captures RIP in one of these pages and they aren't referenced anywhere.... it's a cat and mouse game atp." — imalechskid, 2026-07-16, [709634]
4. **"Badware Detected" incident [ANECDOTE, single user]:**
> "Working with EOS, i make a simple glow using hyper-reV ... This worked perfectly before the latest Apex update. Now, whenever I open Apex, I get the 'Apex Badware Detected' error ... even without opening Apex-Glow ... if I try to play normally, it won't let me because the game closes." — kalash1947, 2026-07-11, [709634]
This is the closest documented analog to the operator's 34-second kick: an EAC title refusing to start **at launch, client-side, with no cheat process running** — blamed on hyper-reV residue. Single report; not confirmed to be the bootkit (could be unrelated). **Evidence gap.**
5. **Operational fragility [CONSENSUS from thread]:** the hyper-reV thread's recent pages are dominated by BSOD/watchdog debugging across Windows versions (SYNTHETIC_WATCHDOG_TIMEOUT, CLOCK_WATCHDOG_TIMEOUT, triple faults from excessive vmexits, AMD porting pain). Maintenance burden is real and recurring per Windows build.

**Net:** nested-Hyper-V is the VMAware-documented path to pass the cross-core TIMER check (via the two-hypervisor L0+Hyper-V configuration) — but that is the one check EAC *doesn't* use, while it adds boot-chain/TPM exposure that EAC *does* have plumbing for, plus a public-project signature surface ("mainstream" = known artifacts). For this operator it solves the wrong problem.

---

## 4. Family C — DMA hardware (PCIe/M.2 card + second PC or hardware fuser)

### Detection state vs EAC

**No dedicated client-side "DMA detector" [REVERSAL]:**
> "No magic here, no 'DMA detector' string, so don't look for one. It's the collection surface that gives them the data, and the server that does the math." — MinaMeow, 2026-11-15, [781475] §8

The enumerated server-side surfaces: full storage-stack identity consistency; USB/device-tree enumeration — *"A rig doesn't travel alone, it brings its serial console bridges, its own NICs, its KVM. Every hot-plug walks the enumeration, every enumeration is a record"*; topology vs SMBIOS type 9 slot layout — *"Slot position conflicts with SMBIOS type 9 are free money for them"*; port-I/O ground truth; rdtsc-anchored behavior fingerprints; TPM quotes; and **A/B testing** — *"different sessions, different subset of checks, and compare which ones your machine suddenly behaves differently under."*

**Vendor-side view [VENDOR]:** kytech.cloud (2026-01-13): *"EAC has added DMA heuristics (anomalous PCIe device enumeration, IOMMU disable flags) but this remains a category EAC does not solve, only inconveniences."*

**Practitioner reports [CONSENSUS/ANECDOTE]:**
> "EAC seems to be very happy about dealing with DMA hardware lately." — ApexCV (legend rep), 2026-06-11, [756860]

> "I personally use DMA, and I seem to get banned almost immediately whenever I create, buy, or obtain a new account—usually within a few hours." — takani (six-year DMA user), 2026-06-10, [756860] — i.e., this is machine identity, not the card, but it defines the *experience* on a flagged machine.

> "I just don't understand why I am being constantly banned despite using reputable temps, some niche ones & a perm, I factory reset via a USB before trying every option. I use DMA with great firmware, that a decent amount of people use & are not getting this issue." — Roasty561, 2026-03-21, [730137] p.2 — DMA does **not** rescue an HWID-flagged identity.

**Ban-wave survival [VERIFIED]:** April 2026 Apex wave: 1,103 DMA bans out of 73,591 total (1.5%); 4,405 spoofer bans (6%). DMA is proportionally the *safest* hardware category in that wave, but the population denominator (how many DMA users weren't caught) is unknown, so per-user risk can't be computed. **Evidence gap.**

**Firmware economics [ANECDOTE, current]:** Rust-specific, 2026-11-16, [781581]:
> "I'm buying a DMA card, can you recommend where I can get decent 1:1 firmware at a reasonable price? The options I've found recently are either really sketchy or **several times more expensive than the card itself**." — ggmgadres

### Hardware & cost (2026, vendor listings — [VENDOR] but pricing is checkable)
- 75T cards: $99–$197 (dma-hardware.store $99 CaptainDMA; dmasetup.com $155.99; dma-me.com from $149; Newegg 75T board $197.99). 100T/PRO: ~$194+. SkyDrift: from $109, "up to 180 MB/s".
- Read throughput claims: 180 MB/s (SkyDrift 75T-class), ~300 MB/s (Squirrel/PCILeech-class), up to 1050 MB/s (100T marketing claim, unverified). For Rust entity-list ESP at 100–200 Hz with cached offsets, 75T-class bandwidth is adequate; per-read latency (tens of µs) matters more for smooth aimbot than raw MB/s.
- **Laptop constraint:** the operator's i7-11800H machine has no spare PCIe slot; M.2 form-factor DMA cards exist (dma-me.com "M.2 DMA card for laptops"), consuming an M.2 slot (or the Wi-Fi slot via adapter). This is a real but solvable hardware mod.
- Full setup: card + 1:1 firmware (≈ card price ×1–3) + MAKCU/KMBox input device (~$40–80) + either a second PC (used mini-PC ~$150–300) or an HDMI fuser for single-PC overlay rendering. Realistic total: **$400–900** plus a second machine, versus $0 additional for the current path.

### HWID interaction
The card itself *adds* enumerable hardware identity (device tree, USB bridges, slot topology, fake-NVMe serial consistency) — a new fingerprint class per MinaMeaw §8 — and it does nothing about the operator's existing flagged-machine problem (Roasty561, takani, exciples reports; the April 2026 spoofer-ban count exceeding DMA-ban count). Also note [CONSENSUS]: LabGuy94 (2025-07-17, [709634]): *"if IOMMU is enabled, Hyper-V will also hide itself via that, making it impenetrable to runtime DMA attacks"* — a VBS/IOMMU-enabled target can resist DMA reads.

---

## 5. Family D — Kernel-driver externals without virtualization

### Read path on Rust in 2026 (the hard part is solved, but EAC fights you)

**Rust's EAC driver actively sabotages kernel reads [ANECDOTE but detailed, thread corroborated]:**
> "My kernel driver is manually mapped, absent from PsLoadedModuleList, PiDDB/MmUnloadedDrivers/HashBucket cleaned, no device object, comms via shared memory only ... The wall: all memory reads against rust_client.exe fail at the translation level ... EPROCESS->DirectoryTableBase reads back an impossible PA ... MmCopyVirtualMemory fails silently ... KeStackAttachProcess + direct read bugchecks 0x1E — reliably, twice ... confirmed via crash dump that PsLookupProcessByProcessId is hooked by EAC's own driver — protected-pid queries divert into pool-resident filter code that executes an invalid opcode (deliberate 0x1E)." — Puka12, 2026-08-25, [768850]

**The community workaround [same thread]:** physical-RAM scan → find EPROCESS by PID+ImageName → self-referencing-PML4 candidates → validate against a known module → manual page-table walk + physical reads: *"Zero attaches, zero hooked APIs, no CR3 register swaps"* (Puka12, 2026-08-29); also "just bruteforce real cr3 in pa ... or u can make cr3 catch via DPC" (hhghfi1, 2026-11-16). Note: **this is exactly the read primitive the operator's hypervisor already provides more cleanly via EPT** — a kernel driver would rebuild an inferior version of what they have.

> "The only thing I can tell you is you don't need DMA for Rust externals in 2026, even after seeing that crash dump." — xSquad (legend rep), 2026-08-28, [768850]

### Load-path detection (the actual risk)

**Vulnerable drivers [CONSENSUS, current]:**
> "im developing a byovd for eac and i have it working but eac wont let me launch the game with the driver loaded, is this a blocklist or something im missing?" — zzray, 2026-10-12, [776346]
> "ive tried like every vuln with hvci on + MMCopyMemory -> Read physical on loldrivers, **all are blocklisted** what do i do?" — zzray, 2026-10-12, [776346]
> "load it normally with sc and try to start an eac game, you will get the same error ure getting rn" — almightyy, 2026-10-12, [776346] (i.e., the blocklist is trivially reproducible: load driver → launch EAC game → kick)
> "You have to find ur own vuln almost every driver from loldrivers is blacklisted since they are publicly known." — staybased, 2026-10-12, [776346]

**EneIo64 specifically [VERIFIED]:** listed on LOLDrivers (3 builds by Authenticode hash), CVE-2020-12446, `IOCTL_WINIO_MAPPHYSTOLIN` full physical-memory mapping; Vera Field Guide: Microsoft's blocklist (policy 10.0.29545.0) names **only 1 of 3 builds** by hash — so *some* EneIo64 builds pass Microsoft's list, but EAC maintains its own list and the UC consensus is that LOLDrivers-visible drivers are covered. PoisonX malware samples in May 2026 were using ASUSTeK's EneIo64.sys, keeping it warm in vendor telemetry.

**Manual mapping / mappers [CONSENSUS]:**
> "you can't cheat in rust it has an anticheat kdmapper + bruteforce dtb = dtc but works" — chudjew, 2026-11-21, [780315] (DTC = detected, but functional)
> "Not using KDMapper is +100 Aura to load your signed driver and will work in most cases for reading undetected." — lulcraig, 2026-11-27, [783817]
> "contrary to many people that i see that say ring 0 is dead in 2026, kdmapper detected lol, its not detected, but **what you do in the driver absolutely is** and can get you banned very fast ... to leave 0 [traces] you need either an huge amount of work or hv." — bigslim04, 2026-10-12, [776346]
> "KDMapper is not your issue its your actual driver ... something in your driver is causing itself to be detected by eac now" — [770614] "EAC kick with: EAC: Forbidden Tool" (Rust kick message for detected tools/drivers)

**PiDDB residue hiding still maintained [VERIFIED-ish, thread]:** PiDDBCacheTable patterns from 24H2 still work on 25H2 via `PiUpdateDriverDBCache` (yLevitate, 2026-07-07, [761162]).

**Current public proof of life [ANECDOTE]:** "Rust External Xuro Lite (Updated & Working)" — a driver-based external with ESP/aimbot/no-recoil, released 2026-11-26, author claims *"I've not been banned after 2 days using this"* and instructs users to map the driver **before** launching Rust [784061]. Two days, one author, zero-rep-ish source — weak but current evidence that the family functions on Rust today.

### Net assessment
Viable, cheapest to build from scratch, **highest client-side detection surface** of the three software families (image-load callbacks, driver blocklists, cert-trust scoring, read-pattern heuristics, and Rust's DTB-poisoning countermeasures requiring the physical-scan workaround). For an operator who already owns a hypervisor read path, this family is a regression.

---

## 6. Family E — Everything else

**Packet/network radar (Rust):** No evidence of a working packet-only radar for Rust. Web radar thread (2026-11-14, [781355]):
> "well web radar its made under the same logic as a external cheat but you dont need to use overlay **but you still need driver and same cheat structure**" — doublemul
Rust's server traffic is not known to be passively decodable by the community; radar = memory reads + web render. **Category: no evidence for Rust.**

**Capture card + second-PC computer vision:** Mechanically works (the Apex AI-aimbot scene runs exactly this: capture card + YOLO + MAKCU/RP2350 input). Detection profile is **entirely server-side behavioral**:
> "I kept using the Aimbot for roughly one month, and every single kill was achieved with the Aimbot ... my account got banned ... 'We observed gameplay-enhancement-related behavior within Apex Legends.'" — YMY, 2026-08-14, [756860] (2PC DMA + Makcu setup, banned on behavior anyway)
> "turned my smoothing down to 0 and shredded everyone, caught a ban mid game" — yungdesi, 2026-08-13, [756860]
For Rust specifically, Facepunch states EAC is running **recoil-script-specific** detection and the majority of cheaters are removed within <7 hours of playtime. Screen-space CV also inherits server-side player culling (occluded players aren't rendered at all) and cannot provide memory-grade data (no health/inventory/distance-exact positions). Feature quality is strictly worse than what the operator has. **Fit for this operator: poor.**

**Signed-driver read paths:** The "clean" endgame [VENDOR + CONSENSUS]: kytech claims a properly signed driver using only documented APIs avoids the 24H2 `MiShowBadMapper` tightening; UC consensus (bigslim04, lulcraig) agrees a self-signed-with-EV/WHQL driver loaded normally is the lowest-trace load path short of virtualization. Cost: EV certificate + Microsoft attestation/WHQL signing (hundreds to thousands of dollars, identity/KYC overhead) and each build re-signed. **This is the strongest candidate to replace EneIo as the hypervisor loader** — a signed loader mapping the HV at runtime leaves no revoked-cert/blocklist data point. Note EAC walks trust stores and will still see *that* a signed driver exists — but a legitimately signed, non-vulnerable, purpose-built driver is not on any blocklist and its cert chains to a real CA.

**Linux-host/KVM full-VM approach (different flavor of "hypervisor"):** ApexCV (legend, [756860] and [730137]) runs the game inside patched QEMU/KVM on a Linux host — *"i simply don't run anything on the guest VM, that's a losing game ... i use IMGUI, on the Linux host side, the Windows guest side has no access to it"* — spoofing only GPU UUID + monitor EDID. VMAware 2.7.0's evaluated-detections note confirms private communities run this against EAC. This is a full-VM pivot (performance cost, big build), not comparable to the operator's bare-metal design; listed for completeness. It does *not* fit the "external reads on the same bare-metal machine" design.

---

## 7. Comparison table

| Method family | Current EAC detection risk (evidence-weighted) | Upfront cost | Maintenance burden | HWID-ban interaction | Evidence quality |
|---|---|---|---|---|---|
| **A. Bare-metal VT-x HV (operator's current)** | **Low-Medium.** EAC's VM checks are rdtsc-pair exit-latency + flag-gated interpreter probes, server-side trust scoring (weeks-months collection, then instant ban). VMAware cross-core TIMER that fails 1/84 is **not used by EAC** (July 2026 consensus + Nov 2026 reversal). Category risk: EAC adopting cross-core timing or enforcing TPM attestation. EPT-identity-map artifacts: unverified claim of "obvious traces." | $0 (sunk) | Medium: EAC probe-set monitoring, Windows churn, concealment upkeep. Load path (EneIo) is the main liability | Neutral (conceals some identity reads; doesn't fix flagged machine) | CONSSENSUS + REVERSAL; VMAware [VERIFIED] |
| **B. Nested Hyper-V (hyper-reV-style)** | **Medium.** Solves VMAware TIMER (the check EAC doesn't use); adds TPM/measured-boot exposure EAC has plumbing for; public-project artifacts ("mainstream bypass"); every-CPUID-exit overhead; "Badware Detected" launch-block anecdote on EAC/Apex | $0, but rebuild: UEFI bootkit + Hyper-V internals | **High**: per-Windows-build signature updates, BSOD-class debugging documented through Nov 2026 | Neutral; bootkit does *not* touch SMBIOS but does touch measured boot (PCR/TCG logs) | Project [VERIFIED]; detection vectors [CONSENSUS + 1 ANECDOTE] |
| **C. DMA card + 2nd PC (or fuser)** | **Low client-side / Medium server-side.** No client software footprint; detection = device-tree/storage-stack/USB-enumeration consistency, A/B sessions, HWID correlation + behavioral (April 2026: 1,103 DMA bans vs 37,051 other; spoofer bans 4× DMA bans). "EAC seems to be very happy about dealing with DMA hardware lately" (legend rep, Jun 2026) | **$400–900** + 2nd PC (~$150–300) + M.2 mod for this laptop | Low software; Medium firmware (buy 1:1 firmware, vendor trust) | **Adds** new hardware fingerprint; does **not** rescue flagged identity (multiple reports) | REVERSAL + VERIFIED ban stats + CONSENSUS; firmware market ANECDOTE |
| **D. Kernel driver, no virtualization** | **Medium-High.** Cleanest public proof of life on Rust right now, but: driver blocklist hard-kicks at launch (all LOLDrivers entries), image-load callbacks, cert-trust scoring, read-pattern heuristics; Rust EAC DTB-poisoning + hooked PsLookup forces physical-scan read path | $0–400 (own signed driver: EV cert + signing) | High: mapper upkeep, PiDDB/MmUnloadedDrivers cleanup, EAC Rust countermeasures per update | Neutral; same loader-residue class as EneIo problem | CONSENSUS (blocklist) + detailed ANECDOTE (read path) |
| **E1. Packet radar** | No evidence it exists for Rust | — | — | — | **No evidence** |
| **E2. Capture card + CV** | Low client-side; **behavioral/server-side bans documented within weeks**; feature quality degraded by server-side culling | $150–400 (capture + input box + 2nd PC) | Medium (CV model upkeep) | Neutral | ANECDOTE × several, consistent |
| **E3. Signed driver (as loader/read path)** | Low (the intended design goal); unquantified | $$$ (certs, signing) | Low-Medium | Neutral | VENDOR + CONSENSUS |

---

## 8. The 34-second kick — does it change the calculus?

**Yes, but not in the direction of "abandon the hypervisor." It changes *which problem to fix first*.**

### What the kick is *not*, per the evidence

EAC's documented flow [REVERSAL] is: anomaly → trust-stream flag → elevated scanning for **weeks to months** → instant ban at wave time. Multiple reversers/practitioners agree timing analysis is **server-side and delayed**. A **kick** (not a ban) at **34 seconds** on a client that presumably wasn't yet flagged mid-session does not match that flow. It matches a **client-side hard check executed during EAC's startup scan phase** (driver-load/blocklist scan, cert-trust walk, handshake integrity) or an **identity-level correlation on an already-flagged machine**.

Direct UC evidence that both mechanisms produce exactly this behavior:

- **Driver blocklist, launch-time kick [CONSENSUS, reproduced]:** "eac wont let me launch the game with the driver loaded" [776346]; "load it normally with sc and try to start an eac game, you will get the same error" [776346]; Rust's own flavor is the **"EAC: Forbidden Tool"** kick [770614].
- **HWID correlation, near-instant kick [CONSENSUS]:** "when i got hwid banned i couldnt create any other accounts because theyd be banned in like 5 minutes upon creation" — exciples, 2026-06-10, [756860]; "usually, when i join a match, im supposed to get **kicked instantly** [with a banned disk serial]" — [730137] p.2 (indexed post, 2026); perm-spoofed Rust accounts banned after **10–15 minutes** [779619, Nov 2026].
- **Bootkit-residue launch block on an EAC title [ANECDOTE]:** Apex "Badware Detected" at open, no cheat running, hyper-reV installed [709634].

### The operator-specific inference (marked as inference, not fact)

The probe-capture log from the failed test is **empty**. If the logger was working, that means **EAC never issued hypervisor-visible probes (CPUID/MSR/RDTSC exits) before kicking** — i.e., the kick was decided *before* the VM-check stage. That is consistent with loader residue or identity correlation, and *inconsistent* with a hypervisor-timing catch. **Caveat:** an empty log can also mean broken logging (logger raced the kick, buffered logs lost on forced unload, or probes executed on a core/path not captured). This distinction is checkable (see diagnostic plan) and is the single most decision-relevant unknown right now.

### Kick-vector × family impact matrix

| If the actual vector was... | A. Bare-metal HV | B. Nested Hyper-V | C. DMA | D. Kernel driver |
|---|---|---|---|---|
| **EneIo loader residue** (PiDDB/CodeIntegrity/event-log/cert-trust/blocklist) | **Hit — fixable** (change loader: signed loader, own unknown vuln driver, or boot-time load; wipe residue) | Avoids driver residue; **introduces boot/TPM residue instead** | **Avoids entirely** (no kernel driver on target) | **Hit hardest** (same class of residue, and the driver *is* the cheat) |
| **HWID correlation / partial spoofer flag** (banned account history on this machine) | **Hit — identity problem, orthogonal to read method** | Same | **Hit — DMA does not rescue flagged identity** (Roasty561, takani, exciples) | Same |
| **Direct VM check** (EPT artifacts, VM-exit latency hard-fail) | **Hit** | Hit (same + more artifacts) | **Avoids** | **Avoids** |
| **Account/IP-level** (48h IP blacklist for repeat account creation, per shook1 [730137]) | Hit (any path, until IP/account hygiene fixed) | Same | Same | Same |

**Read the matrix column-wise for the decision:** only one row (direct VM check) implicates the hypervisor architecture itself, and it is — on current evidence — the *least* supported explanation for this kick. Two rows (loader residue, HWID) are fully or partially fixable **within** Family A.

### The one thing that would change this ranking

If the diagnostic plan below shows EAC probing the hypervisor and the kick following within the same session (log non-empty, timing correlated), then a direct VM-check catch becomes the leading explanation, Family A/B are burned *as-built* on this machine, and **DMA becomes the front-runner** (laptop M.2 mod + second PC), with "rebuild reads as kernel driver" as the budget alternative. Until that's shown, pivoting spends money to escape a vector that probably wasn't the cause.

---

## 9. Recommendation for this operator

**Primary: continue the bare-metal VT-x path (Family A). Do not pivot to DMA. Do not adopt nested Hyper-V. Fix the loader and the identity first; diagnose before rebuilding.**

Reasoning, tied to evidence:

1. **The 34-second kick is not evidence the hypervisor is detected.** Per the reversal and community consensus, EAC's VM checks are flag-gated, rdtsc-pair-based, and feed a delayed server-side trust system; near-instant client-side kicks trace to driver blocklists, "Forbidden Tool"-class tool detection, or HWID correlation on flagged machines. The empty probe log (if trustworthy) actively points *away* from a VM catch. The one check the operator fails (VMAware cross-core TIMER) is a technique EAC demonstrably hasn't adopted — while the checks EAC does run (rdtsc pairs, exit-latency jitter, RDMSR-vs-RDTSC consistency, descriptor tables, port I/O) are the ones the operator already conceals.
2. **The two most probable vectors are fixable in-place.** (a) EneIo64 is a publicly-known LOLDriver with revoked-certificate provenance — exactly the "re-signed vulnerable driver from 2016 is a data point in this system" trust input, and the launch-time blocklist class. (b) The partially-applied temp spoofer is, per the reversal, *actively harmful*: "a good spoofer needs a clean state and patches making current + past entries identical, otherwise you flag" — a partial spoof is a flag generator. Fixing these costs effort, not the architecture.
3. **The sunk investment is the right one.** EPT identity-mapped reads bypass Rust's kernel-side anti-read countermeasures entirely (DTB poisoning, hooked PsLookupProcessByProcessId, attach tripwires — §5), which kernel drivers must defeat with physical-scan gymnastics, and which no other family gets for free. The alternative families buy *worse* read primitives (CV/radar), *equal* identity exposure (DMA), or *greater* client-side surface (kernel drivers).
4. **Nested Hyper-V solves the wrong problem for EAC.** It exists to beat the cross-core TIMER check — which EAC doesn't use — while adding measured-boot/TPM exposure that EAC has plumbing for (and VMAware has already productized as a detection), plus public-project artifacts and the worst maintenance profile documented on UC.
5. **DMA is the correct *fallback*, not the correct *pivot*:** it uniquely escapes all kernel/loader residue, but it adds its own device-tree fingerprint, does nothing for the flagged-machine problem, costs $400–900 + a second PC + a laptop M.2 mod, and EAC is demonstrably active against DMA hardware (April 2026: 1,103 DMA bans; "EAC seems to be very happy about dealing with DMA hardware lately"). Keep it as the escape hatch if step 3 of the plan below proves a direct VM catch.

### Action plan (ordered)

1. **Fix the probe-capture pipeline first.** The empty log is a blind spot that makes every later conclusion guesswork. Log every CPUID leaf/subleaf, MSR index, RDTSC/RDTSCP pair, SIDT/SGDT, and port-I/O exit with timestamps, per-core, during the full EAC session. Cross-check against the reversal's census (23 cpuid sites, 10 rdtsc, 1 rdtscp, 6 rdmsr, 2 sidt, 1 sgdt) so you know what you're looking for.
2. **Capture the kick message verbatim.** "EAC: Forbidden Tool"-style text is a blocklist signature; a silent drop or generic client error is not. Also grab `EasyAntiCheat_EOS` service event-log entries and, if possible, MITM the service's outbound telemetry (per the reversal: service pins DigiCert roots, but trusts a locally-installed Kaspersky root — usable as MITM CA; watch `IntegrityViolation` / `GameTrust` event frequency as "your own trust meter").
3. **Bisect the vector on a cheap EAC title** (any free EAC game — noting per kytech that EAC is configured per-title, so final conclusions still need a Rust test): (a) clean boot, no HV, no loader, fresh account → if still kicked fast, it's **identity/IP**, fix that first; (b) HV loaded, EneIo unloaded + residue wiped (PiDDB via `PiUpdateDriverDBCache` patterns, MmUnloadedDrivers, CodeIntegrity + system event logs, crash dumps) → isolates **loader residue**; (c) only if (a) and (b) are clean and the kick persists with a non-empty probe log does **direct VM detection** become the leading hypothesis.
4. **Retire EneIo as the production loader.** In order of preference: (i) your own legitimately signed loader driver (EV cert + attestation signing; documented-APIs-only so it survives trust-store walks clean — the "signed load path" UC consensus rates as +100 aura); (ii) your own *unknown* vulnerable driver (reverse candidates with MmMapIoSpace-style imports yourself — public LOLDrivers entries are all burned); (iii) boot-time load (UEFI) — accepts measured-boot exposure, so pair with TPM-disable or PCR-aware evaluation; this is hyper-reV's territory and its tradeoffs (§3) apply.
5. **Fix identity hygiene before the next Rust session:** stop using the friend's partial temp spoofer; either run a *full-coverage* spoofer (SMBIOS current+history consistent, disk/NVMe/GPU IDs including PCI/nvapi-sourced ones, EDID, MACs incl. router LAN MAC, USB/HID serials) or a clean dedicated Windows install for game sessions only, plus account/IP discipline (48h IP blacklist for repeat account creation is documented [730137]). Test on throwaway accounts until clean-play sessions survive a week.
6. **Accept and monitor the two category risks** (all-hypervisor, not just yours): EAC adopting cross-core timing (monitor VMAware releases + the [762004] thread — the community treats VMAware as the leading indicator of what ACs implement next); and EAC flipping TPM attestation from collection to enforcement (VMAware: "hypervisor detection is effectively a solved problem in principle" — your runtime-loaded design at least leaves measured-boot PCRs clean). If either lands, that's the trigger to execute the DMA fallback.
7. **Rust-specific watch items:** Facepunch's announced **third-party anti-cheat layer on top of EAC in 2026** (unspecified — treat as unknown additional risk for every family, Rust-only), recoil-script-specific detection (if the external writes recoil compensation, expect behavioral attention), and **server-side player culling** (occluded players aren't networked — tune ESP expectations; affects all read methods equally).

---

## 10. Evidence gaps (stated plainly)

- **No source-verified EAC EPT-artifact check exists in the evidence base** — the "EPT leaves very obvious traces" claim is one average-rep user's assertion. If it's true, it's the most likely *hypervisor-specific* catch channel; nobody has posted EAC code doing it.
- **EAC TPM enforcement for Rust is unverified.** The service retrieves quote keys/EK certs [REVERSAL]; whether it bans on attestation failure, for which titles, is unknown.
- **The MinaMeow reversal is single-source** and has a hash-accuracy complaint on record (Lnju). Its architecture (flag-gated modules, trust stream, HWID surface) is corroborated by independent community knowledge; specific offsets are not independently verified here.
- **DMA per-user risk is unquantifiable** from the April 2026 wave (no denominator). "Proportionally fewest hardware bans" ≠ "safe."
- **Kernel-driver family on Rust:** the strongest current proof is a 2-day-old public release by a low-rep author [784061] plus legend-rep statements; no survivorship statistics.
- **No current evidence packet-only radars exist for Rust.**
- **The 34-second kick's vector remains unconfirmed** — the analysis in §8 is probabilistic ranking, not identification. The plan in §9 exists precisely to convert it into data.
- **UC search coverage was partial** (login-gated advanced search, rate-limited fetches; local index covers 2,453 threads). The anti-cheat-bypass subforum beyond the threads cited was not systematically swept. If a decision hinges on it, the follow-up sweep should target: "hyper-reV detected", "DMA EAC rust", "EAC trust", "measured boot eac".

---

## Appendix — Source index

| # | URL | Date | Type |
|---|---|---|---|
| 1 | https://www.unknowncheats.me/forum/anti-cheat-research/762004-detection-virtualization.html | 2026-07-13 → 2026-11-06 | UC thread (42 posts) |
| 2 | https://www.unknowncheats.me/forum/anti-cheat-research/781475-reversal-eac-detection-dma-driver-hwid-collection.html | 2026-11-15 → 2026-11-28 | UC reversal writeup |
| 3 | https://www.unknowncheats.me/forum/anti-cheat-research/709634-hyper-rev-memory-introspection-reverse-engineering-powered-leveraging-hyper.html | 2025-07-17 → 2026-08-29 | UC release thread |
| 4 | https://github.com/noahware/hyper-reV (README) | current | source code / docs |
| 5 | https://github.com/NotRequiem/VMAware/releases (v2.6.0–v2.8.2) | 2026-01-25 → 2026-09-14 | release notes [VERIFIED] |
| 6 | https://www.unknowncheats.me/forum/rust/768850-rust-eac-2026-a.html | 2026-08-25 → 2026-11-16 | UC thread |
| 7 | https://www.unknowncheats.me/forum/apex-legends/756860-apex-legends-bans-dma-serverside.html | 2026-06-10 → 2026-08-14 | UC thread |
| 8 | https://www.unknowncheats.me/forum/apex-legends/730137-apex-hwid-ban-eac-hwid-ban.html | 2025-12-19 → 2026-04-02 | UC thread |
| 9 | https://www.unknowncheats.me/forum/anti-cheat-research/776346-eac-please-unload-thedriver-sys.html | 2026-10-12 | UC thread |
| 10 | https://www.unknowncheats.me/forum/rust/779619-rust-hwid-ban.html | 2026-11-03 → 2026-11-10 | UC thread |
| 11 | https://forums.ea.com/blog/apex-legends-game-info-hub-en/an-update-from-the-anti-cheat-team---04022026/13304646 and https://reddit.com/r/apexlegends/comments/1sumhqu/an_update_from_the_anticheat_team_04242026 | 2026-04-02 / 2026-04-24 | official [VERIFIED] |
| 12 | https://rust.facepunch.com/news/surviving-12-years | 2026-01-01 | official [VERIFIED] |
| 13 | https://kytech.cloud/blog/easy-anti-cheat-explained | 2026-01-13 | vendor blog [VENDOR] |
| 14 | https://www.unknowncheats.me/forum/rust/781581-dma-firmware.html · /rust/784061-... · /rust/770614-... · /rust/780315-... · /rust/780625-... · /anti-cheat-research/761162-... · /rust/781355-... · /rust/783817-... | 2026-07-07 → 2026-11-27 | UC threads (first page) |
| 15 | https://loldrivers.io/drivers/9b65dba4-81a0-48cc-8ff0-a4f353881062 · https://veraproject.xyz/field-guide/drivers/eneio64-sys · https://github.com/Xacone/Eneio64-Driver-Exploits | current | EneIo64 references [VERIFIED] |
| 16 | DMA hardware pricing: dma-me.com, dmasetup.com, dma-hardware.store, skydriftdma.com, newegg.com (75T $99–$197) | 2026-11-28 | vendor listings [VENDOR] |

*All forum quotes are reproduced verbatim from fetched thread content on 2026-11-28 and are untrusted community claims unless otherwise labeled. Statistics labeled [VERIFIED] come from official publisher statements or source code.*
