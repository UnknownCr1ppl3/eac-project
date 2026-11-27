# STATUS - 26 Nov 2026 evening (supersedes STATUS-HWID-TPM-PERF.md)

## Machine state
HV LOADED (16:45) with the full stealth stack; machine stable through load.
Seed 7c4e2f91a8d3b560. One-time registry identity applied (flag gated).
See RETURN-RUNBOOK.md for the user procedure.

## Today's engineering (all built + the load verified live)
1. TSC redesign: persistent offset REMOVED (was: budget-capped accumulating
   skew - the multi-clock divergence class). Now: Ophion-style transient
   concealment (one-shot RDTSC trap after CPUID exits, native-cost calibrated
   at init, TSC_OFFSET permanently 0, RDMSR(0x10) coherent, monotonicity guard)
2. LBR leak fix: VM_EXIT_SAVE_DEBUG_CONTROLS + VM_ENTRY_LOAD_DEBUG_CONTROLS +
   HOST_IA32_DEBUGCTL=0 (host branches never recorded; guest LBR native)
3. SMBIOS: Type 4 processor serial NO LONGER spoofed (must match native CPUID);
   registry mirror (HARDWARE\DESCRIPTION\System\BIOS) live-verified matching
   the shadowed table exactly
4. Spoofer crash saga root-caused + fixed:
   - crash 1 (0x1E): disks::Spoof -> isalnumstr unbounded scan on a drifted
     storport pointer (dump symbolized: CheatDriver+0x12c3c)
   - crashes 2-3: hot-path EPT hook wedge (hard hang, bugcheck 0x0)
   - fixes: SEH-armored isalnumstr/isalnumstr_s/WriteProtected +
     spoofer::SafeSpoofAll SEH wrapper (both load-time and INST_SPOOF paths)
     + hot-path modules (disks/volumes/nics/gpu) compiled out pending redesign
5. Build pipeline: SignMode=Off (the vanished test cert made signtool fail
   and DELETE the outputs - the mystery "deleter"), PDB paths stripped from
   both driver images (dev-build-path check), build-hv.ps1 canonical wrapper
6. clean-opsec.ps1 extended (Prefetch, BAM/DAM, UserAssist, jump lists, DNS/ARP)
7. Exit profiling instrumentation (per-reason counters + cycles) in the HV
   + PROC_INFO + ESP readout (untested in-game - prints hv-exits every 5s)

## Research package (eac\research-*.md - all claims dated + graded)
- hv-detection.md: scorecard vs our design, EAC probe list (772181 Sep 2026),
  hvdetecc analysis, corrections for items already fixed in our source
- eac-rust-reversal.md: claim-by-claim grading of the pilott docs - CsIc/CrIc
  = hallucinated, stack-walk 1% = uncorroborated, GPU UUID = CONFIRMED
  (XXTEA chain), TPM flow = confirmed (0x810EAC00 AIK, double-read), trust
  model = confirmed (weeks-months waves, instant only for known keys)
- implementation-audit.md: every check vs our code + live verification evidence
- hyperrev.md: the Hyper-V hijack alternative (Plan B load model)
- rust-apex-scene.md: scene scan (agent still running)

## Live verification (16:44-16:46)
identity-before/after/after2.txt: SMBIOS serials+UUID spoofed, registry mirror
matching, deterministic across reads, no dumps, no bugchecks, load survived.

## Next engineering (priority order)
1. Hot-path spoofer modules (disk/volume/NIC/GPU EPT hooks) - re-enable one
   per load to find the wedge - completes the identity surface (disk serials +
   MACs + GPU UUID currently REAL - partial identity, do not EAC-test yet)
2. Intel PT interception (WRMSR RTIT_CTL trap + clear-on-exit design)
3. hvdetecc build + run vs our HV
4. BootGuid/ACPI OEM IDs/ComputerName gaps
5. ESP game-tracking root cause (create-hook) - worked around via
   start-ESP-after-game; revisit if the workaround fails tonight

## Ban account (for the record)
Account #2 (fresh): banned ~5 min into EAC play with zero local violations,
publisher ban, no kick until the backend verdict landed. The corpus evidence
(ban latency model + no passive-reader bans) supports identity correlation as
the cause: the machine ran with NO kernel spoofer that session (crash #1 had
disabled it). The current session changes that: SMBIOS+registry+TPM now
spoofed; disk/MAC pending module re-enable.
