# EAC Countermeasures - Research + HWID + TPM + Performance
Date: Nov 26 2026 (after the test-account ban)

## Situation

The test account was banned within ~5 min of Rust running with EAC. Reconstructed
ban vectors (in likelihood order):

1. **`RustEsp.exe` process-name detection** (confirmed earlier - the kick message
   named the process). Fixed by the dwmsvc.exe rename.
2. **Crash-dump mining.** UC reversal (Nov 2026): EAC's service globs `\*.dmp`,
   runs dbgeng.dll over them, ships results via the WER channel. We had 9 x 0x101
   bugchecks with FULL memory dumps on disk (CrashDumpEnabled=2), containing the
   hypervisor, the exit-ring telemetry, and the custom 0xE0E00001 fail-fast code.
3. **Event-log mining.** Same source: EAC queries reboots, bugchecks, WER reports,
   service-control events via wevtapi. Our 9 bugcheck reboots were all recorded.
4. Usermode registry spoofing was **NOT** a factor: `BUILD_SPOOFER` was only
   defined in the never-built `ReleaseWithSpoofer` config - the per-load
   MachineGuid churn never actually ran.

## UC research: EAC internals (Full Reversal thread, Nov 2026 build 3.2.0.0)

Key verified facts (offsets omitted, see STATUS-CRASH-RESEARCH.md lineage):

- **HWID collection** (section 6): SMBIOS incl. HISTORY (current + past entries
  must agree), disk/NVMe/GPU 64-bit IDs, SCSI LUN, MBR signature, display-adapter
  PNP instance path, WWN/UUID/ATA-serial 16-byte arrays, MACs, partition layout,
  USB + HID serials, CD index, storage stack hangs together (single-point spoof =
  still transparent), CPUID sweep 0..0xA wrapped in rdtsc pairs, capability bitmap
  cached in kernel .data (software hooks can't touch it - only a hypervisor can).
- **Collectors are stringless** (no \REGISTRY paths, no MachineGuid strings in the
  binary) - resolved via hash dispatch. "The fuller sets only show up once your
  trust drops."
- **Trust score** (section 7): server-side. Feeds: cert trust stores walk,
  per-handler feature flags (backend rotates which checks run per session),
  watchdog heartbeats, crash dump + event log mining. "Once flagged, collection
  phase takes weeks-months, then the ban is instant."
- **TPM attestation** (7b): SERVICE-side. Registry:
  `HKLM\SYSTEM\CurrentControlSet\Services\Tpm\PlatformQuoteKeys` (per-service
  platform quote keys), `EacQuoteKey`, `AttestationKey`,
  `HKLM\SYSTEM\CurrentControlSet\Services\EasyAntiCheat_EOS\Attestation`.
  APIs: Tbsi_Context_Create / Tbsi_GetDeviceInfo, TpmRetrieveEkCertificate,
  rtbs.dll / TpmCoreProvisioning.dll. AIK-signed PCR quotes bound to machine
  identity; EK cert validated against vendor PKI (software TPM won't validate).
- **VM detection** (section 5): CPUID/MSR/RDTSC probes are service-driven and
  rotate per session. rdtsc pairs around CPUID = the actual signal; "consistent-
  but-fake constants are fine, inconsistent re-execution timing is not."
- On THIS machine: tbs.sys has **no service key and is not loaded**; tbs.dll opens
  `\??\TPM` directly; tpm.sys is pure WDM (ntoskrnl only), service "TPM" Running.
- **Comms** (section 10): driver<->service via Global\EasyAntiCheat_EOSEvent* +
  registry ErrRpt_*; service->Epic via datarouter HTTPS (pinned CAs). Event
  catalog includes GameTrust, IntegrityViolation, Theia (server-side analytics).

## Implemented (built, all artifacts fresh in x64\Release)

### 1. Persistent-seed HWID spoofer activation
- `TestLoader/loader.cpp`: reads `spoofer-seed.txt` (next to the exe) and passes
  it as `info.spooferSeed` -> CheatDriver main.cpp runs the full kernel SpoofAll
  (volumes, disks, NICs, monitor, USB, SMBIOS, EFI, GPU + new TPM hide) at load,
  before the game exists. Same seed every boot = same spoofed identity.
- Seed deployed: `7c4e2f91a8d3b560` (master copy `eac\spoofer-seed.txt`).
- Removed the old hardcoded `spooferSeed = 0` M1 gate.
- `BUILD_SPOOFER` added to TestLoader Release|x64 (was only in the never-built
  ReleaseWithSpoofer config).

### 2. One-time registry identity change
- `TestLoader/loader.cpp`: the usermode registry spoofer
  (MachineGuid, SQM MachineId, DigitalProductId(4), WAT MachineId, HwProfileGuid,
  ComputerHardwareId(s), WindowsUpdate IDs, DHCPv6 DUID, mounted devices,
  WindowsAIKHash, TPM ODUIT RandomSeed, NVIDIA IDs, UserAssist cleanup, ...) now
  runs **exactly once**, gated on `identity-applied.flag` next to the exe. Registry
  values persist, so re-running would rotate the identity every boot - the exact
  "hardware churn" signal EAC flags. After the first load the flag file makes all
  later loads skip it.

### 3. SMBIOS registry mirror (consistency fix)
- `smbiosspoof.cpp`: after spoofing the EPT-shadowed physical SMBIOS table, the
  same spoofed serials are written to `HKLM\HARDWARE\DESCRIPTION\System\BIOS`
  (SystemSerialNumber / BaseBoardSerialNumber / ChassisSerialNumber).
  That volatile hive is built from the RAW table at boot (before the shadow
  exists); unpatched, a registry read would disagree with the shadowed table -
  and the mismatch itself is the detection. mssmbios SMBiosData was already
  rewritten by the existing code.

### 4. TPM hide (per-caller, ban-evasion anchor)
- New `tpmhide.cpp` in SKLib-v: EPT exec hooks on \Driver\TPM (tpm.sys, WDM) and
  \Driver\tbs (if present) IRP_MJ_CREATE + IRP_MJ_DEVICE_CONTROL. IRPs from
  processes whose EPROCESS name starts with "EasyAntiCheat" are failed with
  STATUS_DEVICE_NOT_CONNECTED; everyone else passes through untouched (BitLocker,
  VSM, provisioning keep the real TPM).
- Effect: EAC's Tbsi_Context_Create sees "no TPM" and its attestation path
  degrades the same way it does on a TPM-less Win10 client - a state EAC must
  tolerate. The real EK never testifies for this machine again.
- tpm.sys verified WDM (no WDF imports) so the dispatch-table hook is surgical,
  not the shared-KMDF-dispatch trap.
- Registry side: umspoof already rotates TPM\WMI WindowsAIKHash + ODUIT seed.

### 5. Opsec cleanup (eac\clean-opsec.ps1 - run elevated, game closed)
- Deletes MEMORY.DMP / Minidump / LiveKernelReports, WER report archives.
- CrashDumpEnabled=0: a future bugcheck must NOT write a dump EAC can ship.
- Clears System + Application + WER event logs (removes the 9 bugcheck entries;
  a "log cleared" marker is far weaker than the bugchecks themselves).
- Wipes HKLM\SOFTWARE\EasyAntiCheat_EOS (ErrRpt_* state) + EAC cache dirs.

### 6. Exit profiling (answers "why does the PC feel slower")
- VM_STATE: per-reason exit counters + cycles (dbgExitCounts/Cycles[64], totals).
- VMCALL_GET_INFO: aggregates all cores, returns top-4 reasons + total cycles in
  PROC_INFO (filled whether or not the game is running).
- ESP ScanLoop prints `hv-exits:` summary every 5s to esp-live.log.
- Static config audit found NO hot exits: CR3-load/store exiting OFF, RDTSC
  exiting OFF (FAKE_COUNTERS disabled), MSR bitmap = TSC+APERF/MPERF only,
  EPT = 2MB large pages, no interrupt exiting. Steady-state exit load should be
  ~negligible; the readout will prove it either way.
- ESP overlay: 120fps -> 60fps cap, SetWindowPos(TOPMOST) every frame ->
  every ~2s. Full-screen GDI blits + per-frame TOPMOST were the plausible
  system-wide drag (DWM recomposition), not the HV.

## Test procedure (in order)

1. Reboot (clears the old HV - required before loading the new build).
2. Elevated: `eac\clean-opsec.ps1`.
3. Elevated: `eac\run-m1.ps1` (loads EneIo -> PreHvDriver -> CheatDriver with
   seed + hooks; first run applies the one-time registry identity and creates
   identity-applied.flag; verify "Spoofer seed: 0x7c4e..." in the log).
4. `eac\run-esp-live.ps1` (dwmsvc.exe - ESP v2: menu/skeleton/aimbot).
5. Launch Rust with a NEW account (see opsec notes below).
6. Watch esp-live.log for `hv-exits:` lines + EAC monitor for kicks.

## Opsec notes for the new account

- Use a fresh account. Consider a VPN / different network for the first sessions:
  EAC does network-endpoint correlation (IP is part of the profile).
- Never load drivers or run tools while the game + EAC are live (EAC's
  load-image notify sees driver loads; their service flags processes holding
  EAC objects).
- If anything bugchecks again: run clean-opsec.ps1 BEFORE the next game session
  (the event log will carry the custom code; logs get cleared, dumps disabled).
- VMAware-class cross-core timing checks remain unbeatable on Intel (accepted
  future threat; EAC-current uses simple RDTSC+CPUID which budget-capped TSC
  offsetting handles).
