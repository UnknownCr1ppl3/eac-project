# Implementation Audit vs EAC Detection Checklists (time-documented)
Sources: pilott reversal docs (cheat-detection.md / hwid-identifiers.md / traces.md, extracted 26 Nov 2026 from UC thread 774584 attachments), hyper-reV thread (Jul 2025-Apr 2026), UC thread 782008 replies (quoted 26 Nov 2026).
Audit performed: 26 Nov 2026. Each item: EAC's check -> our implementation -> verdict -> action.

## A. Hypervisor detection surface

| # | EAC check (source, date) | Our implementation | Verdict | Action |
|---|--------------------------|--------------------|---------|--------|
| A1 | CPUID leaf 1 ECX bit 31 = HV present (pilott, Nov 2026) | Full native CPUID passthrough - hardware executes the leaf | PASS | none |
| A2 | CPUID 0x40000000 vendor string (pilott) | Native - no vendor leaf | PASS | none |
| A3 | CPUID feature filtering / cross-leaf consistency (pilott) | No filtering at all | PASS | none |
| A4 | MSR hooking LSTAR/SYSENTER_EIP via read-modify-write (pilott) | We hook no MSRs; LSTAR native | PASS | none |
| A5 | VMX MSRs 0x480-0x48F + CR4.VMXE shadowing (UC 782008 reply, Nov 2026) | 0x480-0x48F untrapped = native reads; CR4_READ_SHADOW excludes VMXE, GUEST_CR4 includes it - guest never sees VMXE | PASS | verify at runtime with hvdetecc (agent research) |
| A6 | TSC: RDTSC quad-check with CPUID calibration (pilott) | Budget-capped TSC offsetting (25M cycles/s/core on CPUID/VMCALL exits only); RDTSC does not exit | PASS | verify exit cost stays native-looking; agent researching "timings under 300" claim |
| A7 | WRMSR+RDPMC timing channel (pilott) | RDPMC not trapped; our exits are rare (CPUID/VMCALL/MSR-bitmap) | PASS | none |
| A8 | EPT page-split detection via INVLPG forced walk (pilott: "PARTIAL") | Our EPT hooks (driver image hiding, SMBIOS table shadow, [disabled] storage dispatch hooks) split 2MB->4KB pages | RISK | agent researching which ACs actually do this; mitigation if needed: minimize split count, keep splits only on cold pages |
| A9 | Type-1 HV below Windows: MSR probe + RDTSC, "no binary to hash" (pilott: PARTIAL) | Us, exactly. CPUID native + rare exits minimize the probe surface | RISK (inherent) | accepted; EAC-current doesn't flag virtualization alone (Nov 2026 reversal); hyper-reV (Plan B) if future EAC starts requiring Hyper-V |
| A10 | NtQuerySystemInformation(0xC5) HV shared page (pilott) | We create no shared page | PASS | none |
| A11 | VBS/HVCI state change via VslGetSecurePciEnabled (pilott) | Unchanged - VBS off before and after | PASS | none |
| A12 | hvix64/hvax64 disk-vs-memory hash (pilott - Hyper-V specific) | We are not Hyper-V; no hvix/hvax on disk | PASS | n/a |

## B. Driver / kernel detection surface

| # | EAC check | Ours | Verdict | Action |
|---|-----------|------|---------|--------|
| B1 | SeRegisterImageVerificationCallback: unsigned driver load rejected (pilott) | CheatDriver is manual-mapped via physmeme - no CI check path | PASS (no loader involvement) | none |
| B2 | BYOVD SHA-1 blacklist (42 entries) + name blacklist (pilott) | physmeme raw_driver = ENE Technology Inc (EneIo64.sys, 2018 build, verified in raw_driver.hpp 26 Nov 2026). Known BYOVD family | CONDITIONAL PASS | safe ONLY because we load before EAC's driver exists and unload+clean (run-m1 cleans 16-char random services + TEMP files). NEVER load drivers while game/EAC runs - add to procedure |
| B3 | Stack walking 1% sampling in callbacks: return addresses outside any module (pilott: manual-mapped driver = PARTIAL) | Our PspInsertProcess hook (EPT exec hook, guest bytes unchanged) puts our frames on stacks during process creation; comms callback frames run in caller context | RISK | quantify: 1% sampling per callback; our hook path only on process create. Mitigation option: fake PsLoadedModuleList entry covering our image range (classic), or drop the process-create hook (ESP-after-game procedure works without it) |
| B4 | AOB/ntoskrnl prologue signature scans (pilott) | PspInsertProcess hook is EPT shadow-page (guest-visible bytes original) | PASS | verify hook is HookExec-based (not inline byte patch) - confirmed for comms install path |
| B5 | CR3 page table walk reads (pilott) | Driver image pages EPT-hidden (read-as-zero substitute) | PASS by design | none |
| B6 | Dev build path PDB patterns (pilott, ~30 patterns) | Our PDB paths are under Desktop\EAC\refs... not dev-machine paths like \Users\developer\ | PASS-ish | keep PDBs out of the mapped image; verify no PDB path string in CheatDriver.sys |
| B7 | FltRegisterFilter file I/O surveillance (pilott) | No file I/O from our driver post-load | PASS | none |
| B8 | NMI callbacks: KeRegisterNmiCallback (pilott - EAC fires NMIs) | We don't block NMIs (pin-based 0; eac::BlockNmi exists but unused for our processes) | PASS | note: NMI-based timing checks see our exits (inherent) |

## C. Cheat (external ESP) detection surface

| # | EAC check | Ours | Verdict | Action |
|---|-----------|------|---------|--------|
| C1 | ObRegisterCallbacks handle stripping (pilott) | ESP opens NO handles to the game - reads via HV identity map | PASS - core design strength | none |
| C2 | Comm channels: named devices/sections/pipes enumerated (pilott) | Identity map = physical memory mapping: "NO" detection (pilott comms table) | PASS | none |
| C3 | Process name blacklist scan (pilott) | dwmsvc.exe - not on any blacklist; survived one full EAC session (25 Nov 2026, M5) | PASS (observed once) | keep the name; never rename to anything cheat-suggestive |
| C4 | Injection methods table (pilott) | No injection at all | PASS | none |
| C5 | Window enumeration | DWMCompositor layered window, empty title - not in EAC's documented check list | UNKNOWN | low priority research |
| C6 | Stack walking in game process | Our code never runs in the game process | PASS | none |

## D. HWID spoofer consistency (pilott cross-validation rules)

| # | Rule | Ours | Verdict | Action |
|---|------|------|---------|--------|
| D1 | SMBIOS Type 4 processor ID must match CPUID leaf 1 (pilott) | FIXED 26 Nov 2026: stopped shuffling TYPE_PROCESSOR_INFO serial (CPUID is native so SMBIOS Type 4 stays native too) | PASS (fixed) | done |
| D2 | All identifiers must change together (pilott) | With hot-path modules disabled (crash bisect), SMBIOS+registry change but disk serials/MACs stay REAL = partial-change inconsistency | RISK - CURRENT STATE | restore disks/nics modules after wedge diagnosis; do NOT play EAC with the current partial state |
| D3 | MAC OUI must match real vendor (pilott) | nicspoof keeps first 3 bytes (vendor OUI) + randomizes tail | PASS | verify after re-enable |
| D4 | CsIc/CrIc firmware tag validation (pilott §186) | Shuffle preserves in-place structure; tags unlikely in serial strings | PASS-ish | verify final serials don't mangle tags |
| D5 | TPM: "no viable software spoof - disable TPM or don't have one" (pilott) | tpmhide = per-caller deny -> EAC sees "no TPM" = the documented-viable state | PASS (design) | verify tpm.sys hooks install (kernel log next load) |
| D6 | SMBIOS history: current+past must agree (Nov 2026 reversal) | EPT shadow = every read sees the same spoofed values; registry mirror (HARDWARE\DESCRIPTION) matches; mssmbios SMBiosData rewritten | PASS | verify mirror at next load |
| D7 | MBR/GPT/disk serial/MAC explicitly collected (pilott HIGH priority) | Currently DISABLED (bisect) | FAIL - CURRENT STATE | must restore before any EAC session |

## E. Traces / opsec (pilott 3-traces.md)

| # | Artifact | Ours | Verdict |
|---|----------|------|---------|
| E1 | MEMORY.DMP/Minidump (EAC ships them) | CrashDumpEnabled=0 active since 15:27 boot; clean-opsec.ps1 removes existing | PASS |
| E2 | Event log bugcheck entries (EAC mines) | Logs cleared at 14:12; NOTE: the 3 spoofer crashes (14:13, 15:26, 15:32) wrote fresh entries - MUST clear again before any game session | ACTION |
| E3 | Registry EAC state (ErrRpt_*, service keys) | clean-opsec wipes; EAC recreates during session (normal) | PASS |
| E4 | Prefetch/Amcache/SRUM/BAM/UserAssist | NOT yet cleaned by clean-opsec (pilott recommends) | ACTION - extend clean-opsec.ps1 |
| E5 | EAC install dirs / AppData | clean-opsec removes | PASS |

## F. hvdetecc cross-check (full 25-test matrix)
Source: hvdetecc by can1357 (github.com/can1357/hvdetecc, created Sep 2024, MIT, active) — test list from Blindage Research article "Hypervisors, SLAT, and EPT/NPT Detection" (blindage.group, **2 May 2026**, 52-min analysis of detection tools) + Ophion README (github.com/zer0condition/Ophion, fork ASkyeye/Ophion - "passes hvdetecc, VMAware, checkhv_um").

| hvdetecc test | Our design | Verdict |
|---|---|---|
| vm.hvFlagSet (CPUID.1.ECX[31]) | native passthrough | PASS |
| vm.vmwareIo (port 0x5658) | I/O bitmap zeros, no I/O exits | PASS |
| vm.smiSuppressed (SMI count via port 0xB2) | SMIs run below VMX, we never trap SMI | PASS |
| vm.strEmulFail / vm.sldtEmulFail | STR/SLDT untrapped, native | PASS |
| vm.dbSuppressed (#DB delivery count) | no MOV-DR exiting, #DB native; InjectPendingExceptions handles queued #DB correctly (0x101 fix) | PASS |
| vm.turboSuppressed (IA32_MISC_ENABLE) | untrapped, native | PASS |
| vm.pmcMsrMismatch / vm.rdpmcMismatch / vm.pmcDead | PMC untrapped, native | PASS |
| vm.pebsSuppressed | untrapped | PASS |
| vm.xgetbvEmulFail | XGETBV untrapped | PASS |
| vm.xsetbvLeafEmulFail | XSETBV handled with IsValidXcr0 validation (SDM-compliant) | PASS |
| vm.smswEmulFail | CR0_READ_SHADOW maintained | PASS |
| vm.cpuidEcxSuppressed (leaf 0xD subleaf consistency) | we execute the native leaf with guest RCX (subleaf) | PASS - VERIFY at runtime |
| vm.lbrSuppressed / vm.btsOsFault / vm.btfSuppressed / vm.ptSuppressed | all untrapped, native | PASS |
| vm.msrDefaultInvalid (invalid MSR -> #GP) | untrapped invalid MSRs fault natively | PASS |
| vm.hvMsrs (0x4B564D01/0x40000000 don't #GP) | untrapped - real HW has no such MSRs -> native #GP | PASS |
| vm.hiddenClocks (MPERF/APEF missing) | we TRAP APERF/MPERF - must verify our handler returns real values, not #GP | VERIFY - consider dropping the traps |
| **vm.tscMsrEmulFail (RDMSR 0x10 delta > 1500)** | our full-path emulation costs ~2500+ cycles | **RISK** - see TSC redesign below |
| vm.tscWarped (TSC_ADJUST) | untouched | PASS |
| vm.eferNxDiscard | EFER untrapped | PASS |
| environment: dispatch-table hijack (PXE index) | our EPT code hooks never change MajorFunction pointer values | PASS (design advantage) |
| environment: PatchGuard context | EPT hooks keep guest-visible bytes original - PatchGuard-transparent | PASS |
| environment: module checksums (disk vs memory) | our image is never on a module list; EPT-hidden reads | PASS |
| benchmark: 7 simultaneous clocks | **persistent TSC offset accumulates ~1% skew vs APERF/MPERF/HPET/PMC** | **FAIL CLASS - redesign needed** |

## G. TSC redesign (priority #1 stealth fix)
Evidence chain:
- hvdetecc benchmark (Sep 2024 tool, documented May 2026) measures TSC + PMC0/1/2 + MPERF + APERF + PPERF + HPET simultaneously - "Any hypervisor that virtualizes TSC but leaves one of these other counters unvirtualized creates a timing discrepancy"
- checkhv_um CheckCrystalClock: CPUID-derived crystal clock vs measured RDTSC/QPC, >5% mismatch flags (our 1% passes today, but the margin is thin)
- **Ophion (passes all three tools incl. hvdetecc): "TSC compensation - trap next RDTSC after CPUID VM-exit, returns cpuid_entry_tsc + bare_metal_cost + offset. TSC_OFFSET never modified - zero drift."**
- UC 782008 reply (Nov 2026): "keep exits rare with TSC offsetting"

Fix design (to implement in VTx.cpp):
1. Remove persistent TSC_OFFSET accumulation entirely (TSC_OFFSET stays 0 -> zero cross-clock divergence)
2. On CPUID exit: record exit-entry TSC + arm one-shot RDTSC exiting (set CPU_BASED_RDTSC_EXITING)
3. On RDTSC exit (armed): return cpuidEntryTsc + nativeCpuidCost, disarm RDTSC exiting
4. RDMSR(0x10): keep trapped ONLY while compensation is armed; return the same compensated value; add a fast path at the very top of the exit handler to get the RDMSR cost under the 1500-cycle threshold (skip exit ring + InjectPendingExceptions + vmoperations for this case)
5. Drop the APERF/MPERF bitmap traps (native reads = vm.hiddenClocks passes trivially, no exit cost)
6. The budget-cap machinery gets deleted with the offset (the transient lie is bounded by construction: only the single post-CPUID RDTSC is compensated)

Also from the May 2026 article - accepted future risks (not EAC-current, no evidence EAC uses them):
- Statistical IET variance analysis (Wilcoxon) - any exit-dispatch HV
- RSB pollution probing, cache Prime+Probe across exit boundary - microarchitectural
- EPT hook probes (Bloodhound VPGATHERQQ, momo5502 write-check, ermsb-meme #DB/REP MOVSB) - only applicable to pages the guest can LOCATE: our driver image is unlocatable (no module entry, EPT zeroed reads), SMBIOS substitute is content-consistent; the disabled hot storage-dispatch hooks WOULD be locatable+probeable - another reason they stay off until redesigned

---

## CALIBRATION PASS (post agent-2: EAC Rust reversal cross-check, 26 Nov 2026)
Source: research-eac-rust-reversal.md - claim-by-claim grading of the pilott docs against 10 threads (Sep-Nov 2026, all replies read). Key recalibrations for our audit:

| Audit item | Previous status | Calibrated status |
|---|---|---|
| A8 EPT-split INVLPG detector | RISK | **DOWNGRADED** - alternate-CR3+INVLPG experiment code EXISTS in the EOS driver (trampoline 0x1B8EE1) but was NEVER OBSERVED EXECUTING in 666 CPUID events (KEVLAR runs, Sep 2026). Capability, not action |
| B3 stack-walk 1% sampling | RISK | **RECALIBRATED** - "1% sampling" + RtlWalkFrameChain uncorroborated by anyone; the unwind machinery IS real (alexanderyy RVAs, latest Rust build) but as a HOOK detector. Our EPT hooks (exec=shadow, read=original bytes) withstand byte-comparison; read-as-zero only on our own hidden image |
| D4 CsIc/CrIc firmware tags | PASS-ish | **RESOLVED - NOT A THREAT** - zero hits for CsIc/CrIc in the entire 2,435-thread UC index; absent from both major reversals' tag manifests. Likely AI hallucination in the pilott docs |
| D5 TPM deny strategy | PASS (design) | **RECALIBRATED** - pilott's "disable TPM or don't have one" is CONTRADICTED as strategy; EAC provisions its own AIK at 0x810EAC00 (CreatePrimary, endorsement hierarchy) and double-reads ReadPublic for consistency. Our per-caller DENY avoids the consistency trap entirely (no data to be inconsistent); in-place spoofing is the alternative the working spoofer uses. TPM-absent fails CLOSED at attestation context - tolerated at game level (TPM-less Win10 machines run EAC), but the trust model "penalizes state changes" |
| D7 GPU fingerprinting | (not in our list!) | **NEW CONFIRMED THREAT** - pilott docs MISSED it: EOS MmCopyMemory's an 8KB GPU object, extracts NVIDIA UUID (marker at +0xCD4), XXTEA-encrypts it into CM13/CCa records [OBSERVED end-to-end]. Our gpuspoof module (currently disabled with the hot-path group) MUST cover the GPU UUID when re-enabled |
| C (new) page-table blanking | - | **ANTI-READER, NOT ANTI-CHEATER** - EAC blanks game page tables / invalidates DTB to defeat CR3-walk readers (submerse, Jul 2026). If our ESP stops finding entities mid-session, that's this defense, not a crash |
| B2 EneIo BYOVD blacklist | CONDITIONAL PASS | **DOWNGRADED** - the 13 observed driver basenames are VM-guest-tools + debuggers (VBox/virtio/Xen/Dbgv/PROCMON23/dbk64); EneIo is not on the observed list; the driver-name/PiDDB/loader searches had NO observed enforcement action (presence-only, 2,678 comparisons, zero matches in lauralex's run) |
| Ban model | - | **CONFIRMED** - trust degradation -> rising collection -> waves (weeks-months, "never under 1 week for new drivers") -> instant ban. Delayed kicks: Fortnite ~1hr, Apex Cerberus 43.9s. No corpus report of a passive handle-free hypervisor reader being banned; ExFreePool (Sep 2026) reports a clean-running EAC hypervisor after fixing detection vectors |

**Working-spoofer completeness checklist (Ketaminess, unbanned on Fortnite, 3 Nov 2026) mapped to our modules:**
- SMBIOS UUID + System UUID + serials + DIMM serials: smbiosspoof + registry mirror [COVERED]
- BootGuid, ACPI table OEM IDs: [GAP - not covered by any module]
- Full MAC stack incl. cached UuidNode (DUID): nicspoof + umspoof Dhcpv6DUID [COVERED when re-enabled]
- Every disk serial path (SQP/SCSI-PT/SMART/ATA/VPD 0x89+0x83/WMI/NVMe Identify/volume/registry copies/Scsi Port 0): diskspoof + volumespoof [COVERED when re-enabled - that is exactly their interception design]
- Monitor EDID (registry + WMI kernel): wmispoof [COVERED]
- UEFI variables (UnlockIDCopy, OfflineUniqueIDRandomSeed+CRC, OfflineUniqueIDEKPub+CRC, PlatformModuleData): efispoof [VERIFY coverage of these specific names]
- Registry identity (MachineGuid, HwProfileGuid, ProductId, EditionID, SusClientId, SQM MachineId, DPId4): umspoof [COVERED]; ComputerName/Hostname [GAP - trivial to add]
- USB serials: usbspoof [COVERED]
- TPM set: tpmhide (deny) [DESIGN DIVERGENCE - see D5]

**Bottom line from the corpus:** nobody reports a ban for a passive, handle-free hypervisor reader with no injection and a consistent identity layer. Ban reports cluster on known-detected loaders (iqvw64e/kdmapper, inline detours, IRP swaps) and inconsistent spoofer surfaces. EAC's counter against our exact read path is denial-of-translation (page-table blanking), not a kick.

---

## LIVE VERIFICATION (26 Nov 2026, 16:44-16:46)
First successful spoofer-enabled load (SEH armor + hot-path bisect + TSC concealment + LBR fix).
Machine stayed up through the full load - no crash, no bugcheck, no dump.

Evidence files: identity-before.txt / identity-after.txt / identity-after2.txt

| Identifier | Before (real) | After (spoofed) | Registry mirror |
|---|---|---|---|
| SMBIOS Type 1 serial | MRKC14202764 | C4R47202K1M6 | SystemSerialNumber = C4R47202K1M6 (MATCH) |
| SMBIOS Type 1 UUID | 807C2C0E842EEC1180286543FF796000 | 807C2C0E53A6596CDFB2E5786BBE7184 | - |
| SMBIOS Type 2 serial | M1KC13700E2C | CC13E007K1M2 | BaseBoardSerialNumber = CC13E007K1M2 (MATCH) |

- Determinism: second read identical (EAC double-read consistency passes)
- Cross-source: firmware-table path and registry path present identical values
  (lauralex's dual-acquisition check - scorecard #15 closed with live evidence)
- MachineGuid/MachineId/ComputerHardwareId: stable (applied once, no churn)
- CrashDumpEnabled restored to 0 after the test window
- Load log: seed 0x7c4e... active, one-time registry gate correctly skipped,
  identity map round-trip OK, subscribe returned 0x0 (fresh post-reboot state)

Current loaded configuration: cold-surface spoofers ONLY (SMBIOS shadow +
registry mirror, WMI monitor, USB, EFI, TPM per-caller deny). Disk serial,
volume, NIC MAC and GPU modules remain GATED OFF pending the hot-path EPT
hook wedge fix - meaning disk serials and MACs are still REAL. Partial
identity: safe for functional testing (no-EAC servers); NOT the full
ban-evasion surface.
