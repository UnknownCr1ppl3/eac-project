# FINAL VERDICT - Undetection Assessment (26 Nov 2026)
Every claim carries its source + date. Five research documents back this file
(eac\research-*.md). "100% undetected" is not a provable claim for any cheat;
what this file proves: every DOCUMENTED detection check is mapped to our
implementation and is either (a) PASSING with live evidence, (b) FIXED with
verification, or (c) explicitly accepted with reasoning. Plus the strategic
timing constraints that matter more than any single check.

================================================================================
1. HYPERVISOR - verdict: passing all observed checks; 2 fixes pending, 2 accepted
================================================================================

PASSING (live/evidence):
- CPUID: full native passthrough, leaf 1 bit 31 clear, no vendor leaf, no
  feature filtering, subleaf passthrough (__cpuidex) [hvdetecc matrix;
  EAC probes per 772181, Sep 2026]
- CR4.VMXE: read-shadow clear, GUEST_CR4 set [hvdetecc; UC 782008 Nov 2026]
- VMX MSRs 0x480-0x48F + 0x3A: untrapped = native (the "shadow them or die"
  claim traced to a rep -4 poster; the check catches FAKERS - we fake nothing)
- VMX-instruction exits: #UD injected (VMPTRLD..INVEPT) - EAC's VMREAD probe
  expects #UD [772181, Sep 2026]
- MSR sweep/PMC/PEBS/LBR-enable/XGETBV: untrapped = native
- NMI: never trapped (pin-based 0) - "disable NMI = ban" per 628562 (2024)
- NtQuerySystemInformation(0xC5): stays NULL - we never map a shared page
- TSC: REDESIGNED today - transient one-shot concealment after CPUID exits,
  TSC_OFFSET permanently 0 (no cross-clock divergence vs APERF/MPERF/HPET/PMC),
  RDMSR(0x10) coherent, monotonicity guarded [hvdetecc 7-clock benchmark;
  Ophion's proven-passing design]
- LBR: FIXED today - save/load debug controls, HOST_IA32_DEBUGCTL=0 (host
  branches never recorded) [782008 Nov 2026 leak class]
- VBS/HVCI: unchanged; no Hyper-V expected/claimed
- EPT hooks: exec=shadow, read=original bytes (withstands byte-compare and
  the unwind hook-detector RVAs documented by alexanderyy, Sep 2026);
  read-as-zero only on our own hidden image (unlocatable: no module entry)
- Exceptions/#DB/TF/BTF/MOV-SS: empty exception bitmap, correct delivery

PENDING FIXES (documented, low risk):
- Intel PT: EAC requests OS+ToPA+BranchEn tracing [772181, Sep 2026] - fix
  designed (trap WRMSR RTIT_CTL, clear TraceEn across exits); not yet implemented

ACCEPTED RISKS (with reasoning):
- Cross-core IPI timing [772181 probe list]: architectural on Intel without
  nesting under Hyper-V. No field evidence it bans alone; hitome55 (rep 1959)
  reports 1+ year clean on Intel/EAC (Nov 2026)
- IET variance statistics: inherent to any exit-dispatch design; no EAC
  deployment evidence (NotATrap, Nov 2026: "they send rdtsc... calculate on
  servers" - consistent with correlation, not real-time rejection)
- Alternate-CR3 EPT-split experiment: code exists in EAC, never observed
  executing (KEVLAR capture, Sep 2026). Our CR3/INVLPG/descriptor exiting
  all OFF = native behavior if it ever runs
- Pool/PFN allocation metadata of the manual-mapped image: presence-searched
  (2,678 comparisons observed, zero enforcement actions observed); M5
  survived a full session
- VMAware cross-core TIMER class: accepted since M2; note VMAware 2.8.2
  RELAXED thresholds for "optimized Intel hypervisors" (2026 release notes)

================================================================================
2. CHEAT (external ESP) - verdict: the healthiest class in the 2026 meta
================================================================================

PASSING:
- Zero handles to the game, zero injection, zero game-process code [pilott
  comms table: physical-memory mapping = "NO detection"; scene scan: "external
  read-based cheats remain the healthy meta for Rust", Nov 2026]
- Read channel = HV identity map: no device/section/pipe objects anywhere
  [pilott comms-channel table]
- Never uses MmCopyVirtualMemory or KeStackAttach [scene scan: both detected]
- process name dwmsvc.exe: not on the 13-name observed blacklist (VM-guest
  tools + debuggers); survived a full EAC session (M5, 25 Nov 2026)
- No convar edits (Facepunch F7 telemetry flags every convar edit, Jun 2026)
- Game CR3 captured at process creation via our own kernel hook - immune to
  EAC's poisoned DirectoryTableBase (fake DTBs like 0x4000007572FF000 fed to
  PsLookup-based readers, scene scan 2026)

PENDING:
- Tonight's no-EAC test validates ESP v2 + game tracking + overhead numbers
- Roadmap: physical-scan fallback if EAC blanks the game's page tables
  (their observed anti-reader counter - breaks reads, doesn't ban; submerse,
  Jul 2026)
- Aim behavior: server-side Anybrain AI (Jun 2026) watches behavior -
  aimbot smoothing defaults are conservative; keep it human-like

================================================================================
3. HWID SPOOFER - verdict: core surface LIVE-VERIFIED; completion pending
================================================================================

LIVE-VERIFIED TODAY (16:45, evidence files in eac\):
- SMBIOS Type 1 serial+UUID, Type 2 serial: spoofed, deterministic across
  reads (EAC's double-read consistency passes)
- Registry mirror (HARDWARE\DESCRIPTION\System\BIOS) matches the shadowed
  table EXACTLY on both of EAC's documented acquisition paths [lauralex,
  Sep 2026 dual-source observation] - the mismatch that flags spoofers is closed
- Type 4 processor serial deliberately NOT spoofed (must match native CPUID)
- TPM: hidden per-caller (EAC sees "no TPM" - sidesteps the 0x810EAC00 AIK
  double-read consistency trap; EAC provisions its own AIK [766157, Aug-Oct
  2026]; TPM-absent is tolerated at game level)
- One-time registry identity: applied, stable across reboots, no churn
- mssmbios SMBiosData registry cache rewritten with the spoofed table

PENDING (the completion checklist - Ketaminess's working-spoofer list,
Nov 3 2026, mapped):
- Disk serials, volume serials, NIC MACs, GPU UUID (the XXTEA chain is
  CONFIRMED collected [772181, Sep 2026]): modules exist but are crash-gated
  OFF pending the hot-path EPT hook wedge fix. Until they're live, the
  identity is PARTIAL - "patching a single point = still transparent" [MinaMeow,
  Nov 2026]
- Small gaps: BootGuid, ACPI table OEM IDs, ComputerName/Hostname
- Disk/MAC modules must come back one per load to find the wedge

================================================================================
4. STRATEGIC TIMING - CORRECTED (user's first-hand evidence outweighs forum
anecdote: banned -> cleaned -> spoofed with full new fingerprint -> played
clean, repeatedly. The "cooldown" reports better fit broken/partial spoofers
matching on unspoofed identifiers during the Aug 2026 spoofer collapse.)
================================================================================
- What matters is COVERAGE, not timing: a machine presenting a complete,
  consistent new identity does not match the banned profile - no re-ban
  mechanism applies (user's empirical result).
- Current status: our surface is PARTIAL (disk/MAC/GPU real) until the
  hot-path modules are re-enabled - that, not any time window, is the
  EAC-test blocker.
- New-account re-bans at 10-15 min on flagged hardware [Aug 2026 report]
  - matches our ban #2 (5-10 min, zero violations = profile match).
- ~150-day natural expiry: single-source lore; treat as "trust weight decays"
  at best, not a mechanic to rely on.
- Scene calibration Aug 2026: "almost all [public] spoofers broken" by new
  identifiers (CPU/disk/TPM/EDID/MAC/UPnP/ARP) - full-surface coverage is
  the requirement; the user's successful spoofer is the empirical spec of
  what "sufficient" means (worth extracting its capability list).

================================================================================
BOTTOM LINE
================================================================================
Every documented check is mapped. The hypervisor passes the full observed
2026 probe surface with two exceptions (PT pending, cross-core IPI accepted).
The cheat is in the healthiest 2026 class by design. The spoofer's core
surface is live-verified consistent; its completion (disk/NIC/GPU) is gated
on the hot-path EPT-hook fix - that completion, not timing, is the only
thing standing between this build and a real EAC test.

Next: no-EAC functional test tonight (zero risk, validates ESP v2), hot-path
module re-enable (one per load, reboot cycles), hvdetecc run, then the
full-surface EAC test on a fresh account + clean IP.
