# PROJECT STATE — Read This First (2026-11-28)

## What this project is
Building an undetected cheat for Rust (EasyAntiCheat) using a KVM/QEMU
gaming VM on Linux with GPU passthrough. The cheat reads game memory
from the Linux host — zero code runs inside the Windows guest.

## Where we are
- **Pivoted from a Type-1 Intel hypervisor to KVM/QEMU** (architectural
  timing floor on Intel single-HV: VMAware TIMER cross-core counter is
  unfixable per community consensus)
- **Prep done on Windows side**: C: shrunk by 106GB, Arch ISO downloaded,
  bootable USB created, Secure Boot disabled
- **Next step**: Boot from the USB, install Arch, run kvm/install.sh

## Key files to read (in order)
1. `kvm/SETUP-GUIDE.md` — the complete 69KB implementation guide
2. `kvm/install.sh` — the installation script (run on fresh Arch)
3. `eac/research-2026-11-28-methods-comparison.md` — why KVM/QEMU
4. `eac/audit-sol-eac-detectability.md` — what EAC can detect

## Hardware
- i7-11800H (8C/16T, Tiger Lake-H, VT-d enabled)
- RTX 3070 Laptop 8GB (GPU passthrough target)
- Intel UHD (host display)
- 32GB RAM (16GB host + 16GB guest)
- 931GB NVMe (823GB Windows + 106GB for Linux/VM)

## Current detection state (from the hypervisor era)
- The Type-1 HV was detected by EAC (34-second kick on Nov 26)
- Root cause likely: EneIo64 loader (burned LOLDriver) + HWID correlation
- The HV's RDTSC timing was fixed (CPUID latency 124 cycles, native)
- VMAware TIMER (cross-core counter) remains 1/84 — architectural floor

## What NOT to do (from the audit)
- Don't run the cheat inside the Windows guest
- Don't use virtio-net or rtl8125 NICs (now flagged by EAC as of Nov 2026)
- Don't reuse the physical disk serial, monitor EDID, or GPU UUID
- Don't skip the QEMU patch (the Nov 2026 tightening collects device trees)

## The honest risk assessment
- KVM/QEMU full stack (patched QEMU + OVMF + Hyper-V masquerade) was
  passing EAC for 2+ years publicly (ApexCV/Nika)
- As of Nov 10 2026, EAC added new detection (details unclear)
- Graduated ban timings observed: 10-30 min, 1h, 2h, 7-10h thresholds
- HWID correlation is separate from VM detection — fresh identity needed

## Git
- Repo: https://github.com/UnknownCr1ppl3/eac-project (private)
- Latest commit includes: kvm setup guide, install script, all research
- The cheat code (ESP/aimbot from Linux) still needs to be built
