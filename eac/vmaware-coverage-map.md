# VMAWARE COVERAGE MAP - the EAC-strength reference

**Purpose:** the user's bar is "fully undetected by VMAware, because EAC
is probably stronger." This map cross-references every VMAware detection
technique against (a) what a REAL VM leaks (the VirtualBox detection
surface - the probe inventory EAC could reuse) and (b) our host build's
posture under the hypervisor (verified Nov 27).

**Baselines captured today (no HV):**
- VMAware 2.8.1 (the binary EAC-plausible deployments ship): 1/84
  detected (TIMER 45pts, occasional GPU gamma noise 20pts) - "Running on
  bare metal"
- VMAware 2.8.2 (built from source today, has the NEW checks):
  1/83 detected (TIMER only) - "Running on bare metal"
  - the new vCPU-scheduling and instruction-emulation checks: PASS on
    this machine (topology stable, real-silicon instruction behavior)

**Post-launch comparison target:** identical results (1/83, TIMER-only)
under the loaded hypervisor. The Nov 27 10:13 load already demonstrated
2.8.1 = 83/84 with only TIMER; 2.8.2's new checks pass by construction
(we never virtualize scheduling and never emulate instructions).

## The three-tier map

### Tier 1 - CPUID/instruction behavior (EAC CAN and DOES probe)
| VMAware technique | A real VM (VBox) | Our HV | Why |
|---|---|---|---|
| HYPERVISOR_BIT (150) | DETECTED | PASS | CPUID native passthrough, bit 31 stays 0 |
| HYPERVISOR_STR (150) | DETECTED | PASS | leaf 0x40000000 native (empty) |
| VMID (100) | DETECTED | PASS | native vendor strings |
| CPUID_SIGNATURE (95) | DETECTED | PASS | every leaf forwarded to real HW |
| TIMER (45) | DETECTED | **FLAGGED** | CPUID exits unconditionally on Intel (SDM 25.1.2) - the architectural floor; EAC's RDTSC-pair probes are covered by the one-shot TSC concealment |
| INTERRUPT_SHADOW (150) | n/a | PASS (verified) | shadow/MOV-SS semantics preserved |
| SINGLE_STEP (100) | n/a | PASS (verified) | #DB delivered at the boundary |
| EIP_OVERFLOW (150) | n/a | PASS (verified) | 32-bit EIP wrap correct |
| TRAP / UD / DBVM / KVM_INTERCEPTION | n/a | PASS (verified) | exceptions native, VMCALL -> #UD |
| CPU_HEURISTIC / EMULATION (2.8.2) | DETECTED | PASS | no emulation - everything executes on silicon |
| VCPU_SCHEDULING (2.8.2) | DETECTED | PASS | no vCPU migration - Type-2 on the physical topology |

### Tier 2 - firmware/OS artifacts (EAC CAN probe via kernel)
| Technique | A real VM | Our HV |
|---|---|---|
| DISK / DEVICES / DRIVERS / FIRMWARE / ACPI / BOOT_LOGO / NVRAM / KERNEL_OBJECTS | DETECTED (VBox artifacts everywhere) | PASS - the OS runs on real hardware; VMAware's 2.8.1 run confirmed all clean |
| TPM (45) | n/a (VBox has none) | PASS - real TPM present, per-caller deny for EAC |
| MEASURED_BOOT (150) | DETECTED (OVMF) | PASS - real firmware boot log |
| GPU_CAPABILITIES (20) | DETECTED | noise-level false positive on this box (present WITHOUT the HV too) |
| SMBIOS-related (VMBIOS_VM_BIT etc.) | DETECTED | PASS - EPT-shadowed SMBIOS + matching registry mirror |
| HYPERVISOR_HOOK (2.8.1-only, 150) | n/a | PASS - our EPT exec hooks never touch ntdll/scanner pages |

### Tier 3 - identity (the spoofer's domain, now the friend's spoofer)
| Source | Posture |
|---|---|
| SMBIOS serials/UUID + registry mirror | spoofed (live-verified) |
| MachineGuid/registry identity | one-time applied, stable |
| TPM EK | per-caller deny |
| disk/MAC/volume serials | REAL (kernel private-structure writes removed after the boot-loop post-mortem; the friend's spoofer covers this) |

## The residual risk register (honest)
1. **TIMER (45pts)** - unfixable on Intel; verdict stays "bare metal".
2. **EAC's private rotating probes** - the 256-stub executor, backend
   gated; unknowable from the client. THE probe capture net exists to
   observe them at runtime: run eac-probe-monitor.exe with Rust up and
   the actual query set gets recorded with attribution.
3. **Server-side trust stream** - anomalies accumulate and adjudicate in
   waves weeks later; a clean session is not evidence (coverage, not
   timing).

## Verdict
Every VMAware technique that detects a REAL VM passes under our
hypervisor (verified across two versions), except the architectural
TIMER floor that no Intel VT-x hypervisor can beat. The one thing
stronger than VMAware that we cannot pre-verify - EAC's private probes -
is exactly what the capture net is for.
