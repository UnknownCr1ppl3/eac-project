# EAC Live-Test Gap Assessment

**Date:** 2026-11-27  
**Decision:** **NO-GO in the current state.**

“Undetected” cannot be established before a live test, and one clean session
would not establish it afterward. More importantly, the present stack has
several known, concrete gaps: real identifiers already associated with this
machine's earlier banned test account, an enumerable fixed-signature overlay,
an unverified revoked-certificate loader chain, and EAC-specific probes that
VMAware does not exercise.

The `audit-sol-probe-net.md` **SEAL — READY TO TEST** result is narrowly scoped
to the final two temporary-spoofer fail-open edits. It is not an EAC
undetection verdict. It also does not close the broader high-severity VMX/EPT
findings in `audit-sol-code-review.md`.

## 1. What EAC probes that VMAware does not

VMAware is primarily a fixed, user-mode VM-presence/coherence test. EAC adds a
kernel collector, remotely selected privileged probes, process/window/driver
inspection, hardware identity, a one-second telemetry channel, and delayed
server-side correlation.

### Per-probe coverage

| EAC probe not covered, or not equivalently covered, by VMAware | Our current answer | Verdict | Risk |
|---|---|---:|---:|
| **Remotely selected executor:** arbitrary CPUID leaf/subleaf and MSR index, not a fixed checklist | Native passthrough for most CPUID/MSRs; selected exits emulate VMX instructions and timing endpoints | Architecturally coherent for many requests, but a rotating backend can reach untested states. Probe capture reduces uncertainty only after exposure. | **Medium** |
| **RDTSC pairs around CPUID plus RDTSC/RDTSCP consistency; values sent for backend analysis** | TSC offset remains zero; one-shot post-exit concealment | Better than persistent offsetting, but randomized statistics and cross-core progress still expose the Intel exit floor. A clean local VMAware result does not validate backend timing. | **High residual** |
| **Cross-processor IPI/progress measurement** | No complete answer; minimize exit time | Architecturally visible on Intel. Accepted risk is not a pass. | **High residual** |
| **Intel Processor Trace with OS+ToPA+BranchEn** | Current source has RTIT controls and a WRMSR trap | The implementation is not independently live-validated against EAC, and the broader code audit questioned PT/VMCS correctness. Not cleared merely by source presence. | **High** |
| **PMU/RDPMC, APIC-PMI masking, SMI/port I/O, WBINVD** | Mostly native and untrapped | Native behavior is the right answer. PT interaction and arbitrary executor requests remain caveats. | **Low–Medium** |
| **Alternate CR3 + INVLPG + SIDT/SGDT/RDTSC experiment** | CR3/INVLPG/descriptor exits normally off; EAC pages are not intentionally hooked | Likely native for unhooked pages, but EPT-split hooks remain detectable if the experiment aliases or times a hooked GPA. Execution has not been observed in every build. | **Medium** |
| **NMI callback and kernel stack attribution** | NMIs are not blocked | NMI delivery passes, but stack/unwind inspection can expose manual-mapped code or hook trampolines. | **Medium–High** |
| **Kernel image, driver image, export and own-image integrity** | nt/third-party read view intended to remain pristine; tpm.sys hooks use execute/read split | Ordinary byte hashing should see original bytes. This is not sufficient against execute-vs-read behavior, alternate translation, timing, or unwind-based hook attribution. | **Medium–High** |
| **Loaded/unloaded module, `\Driver`, PiDDB, big-pool, PFN and executable-page inventory** | EneIo is unloaded and service/temp entries are cleaned; mapped image is hidden | Current module snapshot may be clean, but allocation/PFN/manual-map artifacts remain. EPT-hiding bytes does not remove kernel bookkeeping. | **High residual** |
| **Driver signer, certificate stores, WDAC/SystemCodeIntegrity and vulnerable-driver policy** | No DSE patch; EneIo chain loads before EAC and unloads | DSE state should be native, but the revoked/known-vulnerable EneIo artifact remains a serious trust input. See the signature section below. | **High** |
| **Process list, path, signer, token, handles and tool-name predicates** | ESP is an elevated unsigned `dwmsvc.exe`, no game handle/injection | No-handle architecture passes its narrow check. The process as a whole is still enumerable and attributable. | **High** |
| **Top-level window enumeration and overlay correlation** | Fixed full-screen `DWMCompositor` class; empty title; layered, transparent, topmost, tool-window flags; owner is unsigned `dwmsvc.exe` | Not sufficient. See overlay section. | **High** |
| **18-source HWID and cross-source consistency** | Only SMBIOS + persistent registry identity + TPM denial are active in the kernel stability build; most hot-path spoof modules are compiled off | Partial identity is exactly the inconsistency class the research warns about. | **Critical** |
| **TPM AIK/public blob and service-side attestation** | Per-process denial for `EasyAntiCheat*` requests to tbs/tpm dispatch | Avoids returning the real blob on the intended user-mode route, but changes “real TPM” to “absent,” may not cover every kernel-side path, and is itself implemented with EPT hooks. | **High** |
| **PCI/ACPI/DMAR/IVRS and hardware topology** | Native real hardware | Generally coherent. A friend spoofer could create topology conflicts if it changes IDs without all dependent paths. | **Low now / Unknown after third-party spoofing** |
| **Crash dumps, WER and Windows event/service history** | Cleanup scripts exist; dumps can be disabled | Historical load/crash/service events are part of the collection surface. Absence of a current dump does not prove absence of prior evidence. | **Medium–High** |
| **One-second IOCTL heartbeat and EOS backend trust stream** | Stack does not intercept or forge EAC communications | Protocol operation is correct, but the heartbeat carries the anomalies gathered by all other probes. | **High as an evidence channel** |
| **Rust/Facepunch telemetry:** device hash, Steam hash, command line, convars and EOS TPM/SecureBoot/HVCI/IOMMU posture | No convar edits; native game telemetry remains active | Good on convars, but it independently correlates identity/security posture and can disagree with EAC-side TPM presentation. | **Medium–High** |
| **Behavioral/manual/server-side review and Anybrain** | ESP is read-only, but the executable includes `SendInput` aim assistance | Outside VMAware and outside the hypervisor's protection. Conservative smoothing is not a technical bypass. | **High if aim is used** |

## 2. The 18 identity inputs and current answers

`EAC-DETECTION-MODEL-COMPLETE.md` calls these “all 18” but compresses several
multi-field families into one line and repeats baseboard/type-2 terminology.
The following normalizes that line with `IDENTITY-NEWPC.md` and the confirmed
GPU-UUID extension in the later reversal.

The correlation column assumes the earlier five-minute banned EAC test occurred
on this same laptop before the complete identity layer was active. Therefore,
unchanged real identifiers must be treated as already linkable.

| # | EAC identity input | What the current stack presents | State | Correlation to banned accounts |
|---:|---|---|---|---|
| 1 | MachineGuid | One-time registry-spoofed identity; the temporary spoofer can change it again but is not currently applied | **Spoofed/persistent** | Direct match only if this spoofed value was previously sent. It remains linkable in the same session through real disk/MAC/GPU sources. Repeated changes add churn. |
| 2 | SMBIOS Type-1 system UUID | Deterministic EPT-shadowed UUID | **Spoofed** | Not a direct old-value match if never previously sent, but co-occurrence with real identifiers links the new UUID to the same machine. |
| 3 | SMBIOS Type-1 system serial/system identity | EPT-shadowed with registry mirror | **Spoofed** | Same qualification as UUID. |
| 4 | SMBIOS Type-2/baseboard identity | Type-2 serial is spoofed and live-verified | **Spoofed** | Same qualification as UUID. |
| 5 | Chassis/BIOS serial identity and SMBIOS registry/cache mirrors | Code intends SMBIOS/cache/registry consistency; only selected Type-1/2 fields were live-verified | **Spoofed, partially verified** | Unknown fields left real can bridge the spoof to the banned profile. |
| 6 | Disk serial / NVMe controller serial | Current query still returns `0026_B768_52E9_0B75.` | **REAL** | **Yes—strong match** if seen in the prior banned session. |
| 7 | Disk model | `KINGSTON SKC2500M81000G` | **REAL** | Model alone is not unique, but strengthens serial/firmware correlation. |
| 8 | Disk firmware | `S7780101` | **REAL** | Not unique alone; strong composite with model and serial. |
| 9 | GPT disk GUID / partition identity | No active kernel volume/disk module; temporary spoofer does not modify GPT | **REAL** | **Yes—strong match** if previously collected. |
| 10 | Raw monitor EDID | WMI/monitor kernel module is compiled off in the stability build | **REAL** | Correlatable; the internal panel serial is weak (`0`) but product/date/EDID composite persists. |
| 11 | WMI monitor ID/product/serial | Same real SHP panel data; no active WMI spoof | **REAL** | Correlatable, moderate strength. |
| 12 | MAC/interface identities across all adapters | Wi-Fi remains real `94-E2-3C-C2-18-B6`; Bluetooth remains real; Ethernet currently differs from the old dossier but coverage is not uniform; Tailscale is Up | **Mixed/partial** | **Yes** through Wi-Fi/Bluetooth and interface topology. One changed NIC does not clear the set. |
| 13 | GPU PCI vendor | Native Intel `8086` and NVIDIA `10DE` | **REAL/native** | Weak alone; useful in the composite hardware profile. |
| 14 | GPU device/subsystem IDs | Native UHD/RTX 3070 Laptop IDs | **REAL/native** | Moderate composite signal; common but stable. |
| 15 | NVIDIA GPU UUID/unique object ID | GPU module is compiled off; registry `ClientUUID` is not the hardware GPU UUID | **REAL** | **Yes—strong match** if the prior EAC session collected it. |
| 16 | TPM public blob / EAC AIK identity | Intended answer is “TPM unavailable” only for EAC-named service requests | **Hidden, not spoofed** | The real blob is not returned on the intended route, but prior real-TPM history can correlate the state transition. Coverage of every kernel-side path is not proven. |
| 17 | NT build / OS identity | Real Windows build and security posture | **REAL/native** | Not unique, but supports timeline and posture correlation. |
| 18 | CPUID processor model/features/topology | Full native i7-11800H CPUID with no hypervisor bit | **REAL/native** | CPU model/features are not a unique serial, but remain a stable composite component. |

### Identity conclusion

The current identity answer is **not sufficient**. The active kernel build has:

```text
SPOOF_ENABLE_DISKS   0
SPOOF_ENABLE_NICS    0
SPOOF_ENABLE_VOLUMES 0
SPOOF_ENABLE_WMI     0
SPOOF_ENABLE_USB     0
SPOOF_ENABLE_EFI     0
SPOOF_ENABLE_GPU     0
```

Only SMBIOS and TPM denial remain active. The temporary user-mode spoofer
changes registry identity and NIC `NetworkAddress`; its
`SpoofDiskControllers()` only changes a volatile controller `Identifier`.
It does **not** change ATA/NVMe serial, model, firmware or GPT identity.
A friend's spoofer is **UNKNOWN** until every acquisition path above is
measured after application. It must not be credited speculatively.

## 3. Process-name detection

The name `dwmsvc.exe` avoids the three observed process-prefix predicates
(`dbgview`, `devenv.`, `tv_`) and the 13 observed driver basenames. That is only
a **name-list pass**.

It is not sufficient as a process-level answer:

- `dwmsvc.exe` is not a normal Windows service binary.
- It is an elevated, unsigned executable in a user-controlled path.
- It owns a distinctive full-screen overlay window.
- It calls `SendInput` for aim movement.
- It statically contains/uses the loader path, including the embedded EneIo
  image, before remaining alive as the ESP.
- EAC can inventory path, signer, token, process/window ownership and loaded
  image content independently of the basename.

The previous kick naming `RustEsp.exe` proves EAC attributed a finding to that
process; it does **not** prove the basename itself was the sole detector. A
rename alone is therefore not a sufficient fix.

**Verdict: HIGH risk.**

## 4. Overlay-window detection

The current code creates:

```text
class: DWMCompositor
title: empty
rect: exact full screen
styles: WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST |
        WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW
owner: unsigned dwmsvc.exe
```

It refreshes TOPMOST approximately every two seconds. EAC user mode can obtain
this through `EnumWindows`/`NtUserBuildHwndList`, map the HWND to its owner PID,
and inspect style, rectangle, class, title and signer/path. VMAware has no
equivalent test.

The corpus contains anecdotal evidence that plain own-process layered windows
have survived EAC, but no proof that this fixed fingerprint is ignored by the
current Rust module. The research recommendation was randomized class/title/
geometry; the actual code uses a fixed class and exact screen geometry.

**Verdict: not sufficient; HIGH risk.**

## 5. Network heartbeat

The observed `IOCTL 0x220000` cadence—roughly once per second for 1,400+
connections—is the transport/watchdog path, not a passive “is alive” ping.
Freezing or desynchronizing it can cause a challenge-response failure. Leaving
it native is correct.

The hypervisor/ESP does not directly add data to the EAC packet, but the
heartbeat can carry or trigger upload of:

- CPUID/MSR/timing results and probe hashes;
- HWID and cross-source consistency records;
- module, driver, certificate, WDAC and Code Integrity state;
- process, token, path, handle and window inventory;
- TPM/attestation outcome;
- crash/WER/event-log state;
- `IntegrityViolation`, `GameTrust`, `Theia` and ErrRpt telemetry.

Rust separately uploads its own device/account/security-posture telemetry.
Thus the heartbeat can expose every other gap even though it does not
magically read private hypervisor memory.

Tailscale is currently Up. The current default IPv4 route is Wi-Fi, so there is
no evidence that EAC necessarily receives two public source IPs on one TLS
connection. Tailscale still exposes an additional live virtual interface,
routes/DNS/topology and another stable machine-state difference. It also makes
the network baseline ambiguous.

**Verdict: protocol handling passes; telemetry content risk is HIGH.**

## 6. Kernel integrity and `error_kernel_modified`

The intended EPT design—execute from a shadow page and return original bytes on
reads—should pass ordinary byte hashing of ntoskrnl and tpm.sys. No claimed DSE
or Code Integrity patch is required for the mapped hypervisor itself.

That is not a complete answer:

- EAC has unwind/manual-stack machinery associated with hook detection.
- Its alternate-CR3/INVLPG capability and timing can distinguish split
  translation behavior in some circumstances.
- Calls through the tpm.sys/tbs.sys hook can leave return addresses in
  manual-mapped/unattributed code.
- The broader static audit reports that `HookExec` temporarily modifies live
  executable code during installation and has synchronization/trampoline
  hazards. The later probe-net seal did not review or close all those paths.

Therefore:

- **Ordinary read/hash integrity:** likely pass.
- **All EAC kernel-integrity mechanisms:** not proven.
- **`error_kernel_modified`:** no known direct nt/CI patch should trigger it,
  but the EPT-hook answer is not sufficient to call the risk eliminated.

**Verdict: MEDIUM–HIGH residual risk.**

## 7. Driver signature, revoked EneIo certificate and DSE

There are three different questions:

1. **`error_kernel_dse`:** the stack claims not to disable or patch DSE/CI.
   If that is true and SystemCodeIntegrity reports native policy, this specific
   check should pass.
2. **`error_forbidden_driver`:** EneIo64.sys is a known vulnerable-driver
   family and its signing certificate is revoked. Loading it before EAC and
   unloading it prevents a simple live module-list match, but does not prove
   absence of its hash/name/certificate, PiDDB/unload/service/event residue,
   Code Integrity telemetry or vulnerable-driver-policy evidence.
3. **Revocation propagation:** Windows does not attach a magical permanent
   “revoked” bit to the running hypervisor. EAC can nevertheless perform its
   own Wintrust/catalog/revocation/hash evaluation when it has the driver file,
   loaded image or a known artifact. The ESP binary also embeds the raw EneIo
   image used by physmeme, so deletion of the temporary `.sys` does not prove
   the bytes/certificate are absent from the long-lived process image.

The current read-only check found no active EneIo system driver. That lowers
live-snapshot risk but does not clear the loader chain.

**Verdict:**

- `error_kernel_dse`: **likely pass**, conditional on unchanged CI policy.
- `error_forbidden_driver`: **HIGH residual risk**.
- Revoked certificate reaching EAC: **possible, not guaranteed, and not
  disproven by unloading**.

## 8. Trust stream and delayed enforcement

What accumulates:

- per-probe architectural anomalies and timing distributions;
- hardware IDs and changes across sessions;
- partial-spoofer inconsistencies;
- driver hashes, signer/certificate trust and CI/WDAC state;
- loader/manual-map/pool/PFN/stack evidence;
- process/window/tool attribution;
- TPM/security-posture outcomes;
- crash, WER, event-log and service history;
- account, Steam, device hash and network endpoint association;
- Rust/Facepunch gameplay, report, convar and Anybrain telemetry.

What adjudicates:

- Local EAC driver/service policy can produce immediate launch errors or kicks
  such as forbidden-driver, DSE, kernel-modified or VM errors.
- EOS backend analytics adjudicate `GameTrust`, `IntegrityViolation` and
  `Theia` evidence. Probe selection can rotate as trust falls.
- Facepunch can issue delayed publisher/account/HWID bans and perform manual or
  server-side behavioral adjudication.

Evidence can be retained and enforced hours, days or weeks later, including
while offline. A session with no kick is not a clean result.

## 9. Machine-state blockers that must be fixed before any test

Read-only verification at the time of this report found:

| Blocker | Current evidence | Required state before test |
|---|---|---|
| **Rust is running** | `RustClient.exe`, PID 24852 | Close Rust, EAC and Steam; then reboot so no stale subscription, loader or HV state survives. Do not load while EAC/game is active. |
| **Disk identity is real** | Kingston model, serial `0026_B768_52E9_0B75.`, firmware `S7780101` | **Blocker.** Do not proceed until the actual ATA/NVMe and GPT acquisition paths are verified to return one stable intended identity. The current temp spoofer does not do this. |
| **NIC identity is partial** | Wi-Fi Up with real `94-E2-3C-C2-18-B6`; Bluetooth real; Ethernet differs but is disconnected | **Blocker.** All enumerated adapters, cached identities and live values must be verified. A changed Ethernet MAC does not cover Wi-Fi/Bluetooth. |
| **GPU UUID remains real** | Kernel GPU module compiled off | **Blocker for banned-machine isolation.** Registry NVIDIA client GUIDs are not a hardware GPU UUID substitute. |
| **Monitor identity remains real** | WMI module compiled off | Treat as a blocker if the same panel was present during the banned session. |
| **Tailscale is Up** | Live Tailscale Tunnel adapter | Disable/stop Tailscale and verify routes/DNS before the test. It is not proven to leak two public IPs, but it destroys a clean network baseline. |
| **`\EACRun` still fires every minute** | Task is Ready and invokes highest-privilege PowerShell against `eac\admin-task.ps1` | Disable or delete the task. The current script is neutralized, but a periodic privileged PowerShell process and user-writable task target are unnecessary observable state. |
| **Overlay/process fingerprint remains fixed** | Fixed `DWMCompositor` window owned by unsigned `dwmsvc.exe` | Not cleared. At minimum, do not treat the rename as sufficient; the window/process combination needs its own decision or removal from the first controlled EAC baseline. |
| **Revoked BYOVD chain is unverified** | EneIo not currently loaded, but embedded/used by loader | Verify pre-EAC unload and absence of service/temp file, while accepting that certificate/hash/history risk remains. |
| **Broad VMX/EPT audit not closed** | `audit-sol-code-review.md` still contains high-severity findings outside the probe-net seal scope | Resolve or explicitly accept those load/stability findings before calling the stack test-ready. |

## 10. Residual risks that cannot be eliminated by the present stack

1. Intel cross-core timing/IPI progress exposes a real VM-exit cost.
2. EAC's backend can rotate privileged probes and change thresholds remotely.
3. Delayed server-side adjudication means no short test proves safety.
4. The revoked/known-vulnerable EneIo loader lineage may be recognized from
   hashes, certificate data, embedded bytes or historical artifacts.
5. Manual-map allocation/PFN/stack provenance remains even when image bytes are
   hidden.
6. EPT execute/read splits can be tested behaviorally even when byte reads are
   pristine.
7. “TPM absent only for EAC” is a state inconsistency, not a replacement TPM
   identity, and direct-path coverage is not complete.
8. Facepunch/Anybrain/manual review operates outside the hypervisor detection
   model.
9. Real CPUID/OS/topology values remain stable composite signals.
10. Prior evidence already uploaded in earlier sessions cannot be withdrawn.

## 11. Final recommendation and minimum pre-test checklist

### Recommendation

**NO-GO now.** The immediate reason is not merely that 100% undetection is
unprovable: the current machine is demonstrably presenting real disk and Wi-Fi
identifiers from a machine that already had a banned test, while GPU/monitor
coverage is disabled and the overlay/loader surfaces remain unresolved.

Only consider a controlled, sacrificial instrumentation test after every item
below passes. Do not use an account or network identity that matters.

### Minimum checklist

- [ ] Close Rust/EAC/Steam and reboot.
- [ ] Disable/delete `\EACRun`.
- [ ] Stop/disable Tailscale; confirm only the intended physical adapter,
      route and DNS path are active.
- [ ] Choose one identity implementation; do not stack an unverified friend's
      spoofer over the temporary spoofer.
- [ ] Apply it before EAC starts and capture all 18 inputs from the same paths
      EAC uses.
- [ ] Confirm disk serial/model/firmware/GPT, every NIC identity, GPU UUID and
      monitor EDID are actually covered. Registry-only substitutes do not pass.
- [ ] Confirm SMBIOS firmware path, registry mirror and cached table agree and
      remain deterministic across repeated reads.
- [ ] Confirm a stable TPM policy and verify whether both service and
      kernel-side acquisition paths receive the intended answer.
- [ ] Verify native SystemCodeIntegrity/DSE state.
- [ ] Verify EneIo is unloaded and its temporary service/file are absent before
      EAC starts; explicitly accept the remaining revoked-loader risk.
- [ ] Run VMAware 2.8.2 and hvdetecc post-load against the bare-metal baseline;
      no new result other than the existing TIMER floor is acceptable.
- [ ] Validate Intel PT, LBR, RDTSC/RDTSCP and cross-core measurements on the
      exact release binary, not only by source inspection.
- [ ] Decide whether to remove the ESP/overlay from the first EAC baseline. The
      current `dwmsvc.exe` + fixed `DWMCompositor` window is not cleared.
- [ ] Resolve or explicitly accept the outstanding broad VMX/EPT load-safety
      audit; the probe-net seal alone is insufficient.
- [ ] Use only a sacrificial account and isolated network/identity, then treat
      “no kick” as telemetry collection—not as proof of undetection.
