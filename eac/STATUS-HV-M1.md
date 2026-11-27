# STATUS — Hypervisor M1 COMPLETE (2026-11-25 15:34)

## Result
SKLib/CheatDriver hypervisor chain loads and runs on this machine
(i7-11800H, Win11 build 26300, no Hyper-V, VBS off, blocklist off, VT-d ON).

Evidence (eac\m1-result.txt, produced by eac\run-m1.ps1):
```
[-] Result clearing: 0x0000000000000000      <- PiDDB clear OK (PDB-offset fix)
Allocation at: FFFFAC819D000000 - 0x7c000     <- CheatDriver kernel allocation
No debugger detected!                          <- PreHvDriver checks passed (VT-d OK)
Correctly set communication key: 0xcc717f65b6da49d2   <- CPUID-vmcall round-trip (HV LIVE)
Callback at: 0xffffac819d001694
Loaded SKLib driver
Mapped identity at: 0000400000000000           <- identity mapping created
Test read identity map: 0x0                    <- read via identity map OK
Locked module: GameAssembly.dll                <- EPT shadow request OK
```
Rust/EAC were NOT running during the load (user opsec rule respected).

## Current machine state (until reboot)
- VT-x hypervisor LIVE on all cores (CheatDriver resident at FFFFAC819D000000,
  PreHvDriver resident, IDT restored post-HV by CheatDriver from pIdtCopy).
- EneIo vulnerable driver: loaded, used, unloaded, service+temp file deleted;
  CheatDriver cleared PIDDBCacheTable / MmUnloadedDrivers / KernelHashBucketList.
- NOTHING persists across reboot. Reboot = clean slate.
- The dl* 12-hex-char stopped services in TEMP are NOT ours (user's amdtools
  leftovers) — untouched.

## Load command
Elevated: powershell -ExecutionPolicy Bypass -File eac\run-m1.ps1
(from x64\Release CWD; needs TestDll.dll/PreHvDriver.sys/CheatDriver.sys in
dir; PDBs ci/ntdll/ntoskrnl/storport/ndis cached in x64\Release)

## Full fix list since stock clone (for rebuild-from-scratch reproducibility)
Build plumbing (VS2026 v18 / WDK 26100 mismatch):
1. eac\register-wdk-toolset.ps1 (+ refs\CheatDriver\toolset-props/targets-template.xml)
   installs PlatformToolsets\WindowsKernelModeDriver10.0 (x64+Win32) under
   MSBuild\Microsoft\VC\v180\Platforms; defines WDKContentRoot/WDKBuildFolder,
   km/um/shared include roots, TargetPlatformVersion_* constants; targets
   chain Microsoft.CppCommon -> WindowsDriver.Common/KernelMode targets.
2. Aliased Microsoft.DriverKit.Build.Tasks.17.0.dll -> 18.0 (both flavors).
3. eac\build-all.rsp: full-solution msbuild invocation with
   /p:IncludePath + /p:LibraryPath (WDK km/ucrt/um + MSVC + atlmfc) and
   /p:ApiValidator_Enable=false (universal-DDI validation is irrelevant for
   manual-mapped drivers; universalDDIs\UniversalDDIs.xml doesn't exist).
4. vcpkg: zydis pinned 3.2.1 via overrides in all manifests; baseline
   74f5ea45ca78988784b810ad9bbb148ea7ff76d8 (pre-existing from earlier).
5. SKLib std.h static_assert conformant-parser fix (pre-existing).
6. diskspoof.cpp: offsetof define added (newer WDK dropped it from headers).
7. CheatDriver/PreHvDriver vcxprojs: DriverType KMDF->WDM, WdfLdr/WdfDriverEntry
   removed from AdditionalDependencies, <Inf> items removed.
8. TestLoader Release|x64: added _KDMAPPED (physmeme/EneIo path; SCM path
   cannot pass USERMODE_INFO to DriverEntry).

Runtime crash fixes (all found on THIS machine, M1 attempts):
9.  pdbparse.cpp: ctor members were NEVER initialized -> any DIA failure left
    garbage pointers -> AV in GetSymbolRVA. Fixed: null-init + full retry chain
    with registration-free DIA (DllGetClassObject on VS DIA SDK\bin\amd64
    msdia140.dll — the registered COM copy may be an older msdia that rejects
    2026 PDBs) + guards in GetSymbolRVA/GetStructMemberOffset returning
    INVALID_OFFSET.
10. Setup.hpp: invalid-offset abort was #ifdef BUILD_SPOOFER only — now
    unconditional (garbage offsets reaching ClearPIDDBCacheTable = BSOD).
11. util.hpp get_piddb_lock: pattern-scan fallback stomped a failed scan (0)
    with +=16 BEFORE the null check -> deref of 0x13 (sig miss on 26100
    ntoskrnl). Fixed + both get_piddb_lock/get_piddb_table now prefer exact
    PDB symbol RVAs (g_piddbLockRva/g_piddbTableRva) fed by loader.cpp after
    InitOffsets. Pattern scan remains as fallback with correct guards.
12. TestLoader main.cpp: setvbuf unbuffered (crashes were swallowing the log).
13. loader.cpp: spooferSeed = 0 for M1 (no machine spoofing on first load).
14. eac\run-m1.ps1 + m1-stdin.txt: elevated runner — leftover random-name
    service/temp-file cleanup, launch, watch log, kill expected busy-wait.

## Next: M2 — stealth audit (see eac\HYPERVISOR-RESEARCH.md section 3)
- Audit SKLib-v Vmx exit controls: which exits are intercepted by default
  (CPUID / MSR / RDTSC / EPT violations / debug exceptions).
- Strip to passthrough: clean EPT byte-identical to bare metal; comms channel
  redesign (CPUID-vmcall IS an interception — VMAware-style cross-core
  counters make CPUID/MSR divergence detectable; move to VMFUNC/dual-EPT or
  per-exit TSC offsetting per research doc).
- Then M3 dual-EPT VMFUNC, M4 loader hardening, M5 ESP, M6 soak.
