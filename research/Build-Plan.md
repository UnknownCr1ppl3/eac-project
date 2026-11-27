# Build Plan — Hypervisor + External Cheat for Rust (EAC) on Windows 11

**Machine profile (verified 2026-11-20):** Intel i7-11800H (8C/16T, 11th gen) · Windows 11 · VBS/HVCI **ON** (Hyper-V owns VT-x right now) · working vuln-driver mapper (EAC-clean).

Two consequences:
1. **Intel = the cross-core timing problem is yours.** CPUID in VMX non-root always exits; VMAware-class detectors measure that exit from another core and TSC games don't touch it. Plan of record: sub-µs exit path + CPUID caching + **EPT-patching EAC's timing nodes**, and accept a visible-but-benign hypervisor (forum consensus: fully hiding on Intel is a lost cause; matching *nothing known* is the goal).
2. **VBS must be turned off** before your own HV can VMXON. `bcdedit /set hypervisorlaunchtype off` + Memory Integrity off. VBS-off is a normal gaming state — EAC's `unsupported_hvci` string targets *incoherent* states, not simply "off". Re-verify per build.

Every phase has a **gate** — do not advance until it passes. Phases 5+ run in parallel from Phase 2 onward.

---

## Phase 0 — Environment prep (day 1)
1. Disable VBS/HVCI: Windows Security → Core isolation → Memory integrity **off**; then `bcdedit /set hypervisorlaunchtype off`; reboot; confirm `Win32_DeviceGuard` reports nothing running and `systeminfo` shows "A hypervisor has been detected" gone.
2. Install: VS2022 + WDK, WinDbg (two-machine debugging later), VMware Workstation (nested VT-x) or a KVM box for crash-safe dev.
3. Pull reference trees: hvpp, HyperPlatform (docs!), SimpleVisor, ksm, Hypervisor-From-Scratch.
4. Create the test ladder: (a) dev VM, (b) bare-metal test Windows install you can re-image, (c) Rust + throwaway Steam account on spoofed HWID state only.

**Gate:** clean VBS-off boot, nested-virt VM runs.

## Phase 1 — Learn VT-x on a dev VM (weeks 1–3)
1. Hypervisor-From-Scratch parts 1–8 (build every part yourself, don't paste).
2. Read SimpleVisor end-to-end (it's small).
3. Project: minimal VT-x HV that virtualizes the *already running* Windows in the VM: VMXON per core via IPI, VMCS, EPT identity map, one hooked CPUID leaf returning a magic value to a usermode caller.

**Gate:** stable 24h in VM across all vCPUs, survives Sleep/Resume handling disabled-or-implemented deliberately, no BSOD under Prime95 + GPU load.

## Phase 2 — Real base on bare metal (weeks 3–6)
1. Take **hvpp** as the code-quality reference; strip to the bone (you are not building a research toy — smaller = fewer traces). Custom allocator, zero kernel-API calls in exit handlers, per-VCPU state, MSR-bitmap allowlist, minimal VMCS load/store lists.
2. Load via **your existing mapper** — and be cleaner than a normal mapped driver: no `PsLoadedModuleList` entry (EAC's census + `[eac] please unload` naming, UC 776346/780657), no device object, no registry, no handles, random pool tags, nothing in `.data` that looks like a driver.
3. Versioned **VMCALL ABI** from a usermode controller (pulzar's pattern): `HV_PING`, `HV_READ_GVA`, `HV_WRITE_GVA`, `HV_EPT_HOOK`, `HV_LOG_DRAIN`.
4. Boot order rule: mapper runs **before** Steam/Rust/EAC service, then exits.

**Gate:** 24h bare-metal soak + a full EAC-less Rust session with zero anomalies; exit latency for a passthrough CPUID measured and recorded (baseline budget).

## Phase 3 — EPT toolkit (weeks 6–9)
1. 2MB→4KB page splitting; **three-view pages**: execute→shadow, read/write→original (spec: hvpp's hvppctrl ZwClose demo; full engineering writeup: UC 768408).
2. EPT hook engine: redirect any guest code to your stub, return-address patching from VMX root (768408's VMCALL slot pattern), shellcode parked on a copied page (never in-place).
3. Explore VMFUNC/EPTP switching (ksm) for fast address-space views later.
4. Self-test: inline-hook a test driver's function via EPT while its own CRC check reads original bytes — must pass.

**Gate:** invisible hook survives a self-hashing target; zero EPT-violation storms (perf counters clean).

## Phase 4 — CPU coherence + timing management (weeks 9–12) ← the Intel meat
1. **CPUID cache**: snapshot all bare-metal leaves at HV init; serve from cache. Removes the exit for the measured op *and* guarantees leaf consistency (0–0xA, brand, XGETBV/OSXSAVE story). Keep leaf-1 hypervisor bit coherent with your cover story.
2. **TSC**: TSC offsetting + `TSC_AUX` emulation for RDTSCP; calibrate bare-metal deltas per-op on your 11800H and replay with plausible jitter; keep both RDTSC and RDTSCP answers mutually consistent (EAC mixes the counter into node hashes — consistency beats faking).
3. Descriptor tables (sidt/sgdt/sldt values for your exact OS build), PM/RTC port semantics, MSR answers (EFER etc.) — all consistent with "bare metal, VBS off".
4. Iterate against **VMAware CLI** (github.com/NotRequiem/VMAware): everything 0/N except timing first; then push the timer ratio below 2.5 (abyzzar: ~1.5–2.1 is achievable on 11th-gen-class hardware with a minimal exit path).

**Gate:** VMAware 0 detections + timing ratio < 2.5, three consecutive runs.

## Phase 5 — EAC recon loop (start at Phase 2, runs forever)
Your unfair advantage: **the HV sees EAC probe in real time.**
1. Tag the EAC driver DTB / service+game CR3s; log every CPUID leaf+subleaf, MSR index, RDTSC pair, SIDT, port access EAC makes per session — this reveals the feature-flag rotation directly (executor model, UC 781475 §5).
2. Offline: KEVLAR (UC 765226) / kernemul to run the driver against captured machine data; CDN dump → service-transform reverse (public) → runtime image; rebuild the **seeded-Unicorn devirt pipeline** against each new build (method: UC 772482; current build hash `0bbe6d48…`).
3. Maintain a one-page per-build dossier: stub table diffs, new probes, timing clusters (known: fn138 cluster 0x12971–0x129d1, four rdtsc sites).

**Gate:** per-build diff produced within a day of any EAC update.

## Phase 6 — Memory primitives + Rust external (weeks 12–15)
1. DTB discovery for RustClient.exe from EPT/page-table walk (UC 768158/771537 methods); no Windows APIs, no handles (service audits every handle in the OS, UC 773899).
2. `HV_READ_GVA/WRITE_GVA` via your own translation layer; usermode client does everything (Rust is Unity/IL2CPP — standard base-game traversal; pull offsets from the UC Rust section per update, or dump from your own reads).
3. Read-only ESP first; writes only if a feature demands it (recoil/no-recoil style) — every write is a risk against the sealed integrity catalog.
4. Overlay: HDCP + `WDA_EXCLUDEFROMCAPTURE`, randomized window class; EAC *can* screenshot on Rust but currently rarely does (UC 768408 discussion) — treat as live risk, not solved.

**Gate:** ESP running from a clean second machine state with EAC idle-side (no game) untouched; then throwaway-account Rust sessions with **no cheat features**, just platform presence, watching for kicks over 2 weeks.

## Phase 7 — Timing endgame + TPM/HWID (weeks 15+, parallel)
1. **EPT-patch EAC's timing nodes** (the known rdtsc clusters / stub table entries your Phase-5 logs identify as active): exec→patched shadow that returns plausible deltas, read→original bytes. Their self-hashes see nothing. This is the Intel equalizer (hitome55's recommendation, UC 775827).
2. TPM decision for Rust (currently the #1 enforced identifier — "11/12 for Fortnite and Rust", xSquad): (a) your machine's dTPM passthrough if your HWID state is clean, or (b) MMIO-level TPM emulation at the HV (UC 767814/781177/778820 patterns) — expect EK cert chains + quotes to be the hard part; nobody has published a working EAC-grade emulation.
3. HWID: if starting clean, **change nothing** (spoofing a clean machine = anomaly). If burned: SMBIOS *including history*, NVMe serials (pulzar's format-preserving interpose pattern, ported to VT-x), MAC, MBR — mutually consistent.

**Gate:** 30 days on throwaway accounts across spoof states with zero kicks/waves before any main-account exposure.

## Standing operational rules
- Mapper never runs while EAC/game is up; HV loads before Steam.
- Nothing ever patches kernel text from the OS side (ntos .text is hashed); all mutation happens in shadow pages.
- Every EAC build bump → Phase-5 dossier **before** playing.
- Test ladder discipline: VM → bare metal, gameless → EAC game, throwaway → main. Never skip rungs after changes.
- Expect delayed waves; a quiet week proves nothing.

## Rough timeline (solo, evenings+weekends)
- Weeks 1–3: Phase 1 · 3–6: Phase 2 · 6–9: Phase 3 · 9–12: Phases 4+5 · 12–15: Phase 6 · 15+: endgame + soak. 
- ~3–4 months to a testable platform on throwaway accounts; the TPM emulation, if you go that route, is its own multi-week project.

## First three concrete actions (today)
1. Turn off VBS/HVCI + hypervisorlaunchtype, verify boot.
2. Clone hvpp + Hypervisor-From-Scratch; set up the nested-virt dev VM.
3. Compile and run hvpp's hvppdrv+hvppctrl **in the VM**; watch it hide the ZwClose hook — that demo is your Phase-3 spec.
