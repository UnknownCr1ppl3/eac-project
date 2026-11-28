# Intel KVM/QEMU Deep Dive — i7-11800H + EAC
## What ACTUALLY works on Intel (November 2026)

## ⚠️ INTEL-SPECIFIC DOCUMENT — do NOT use AMD flags

This document is for the i7-11800H (Intel Tiger Lake-H). AMD uses different
CPU flags, different timing strategy, and a different QEMU CPU model. Do not
mix them. Key differences:

| | Intel (this doc) | AMD |
|---|---|---|
| CPUID | Always exits (VT-x) | Optional (SVM passthrough) |
| QEMU CPU model | IvyBridge (NOT host-passthrough) | host-passthrough works |
| topoext | ❌ NO (AMD-only) | ✅ Yes |
| hv-vendor-id | GenuineIntel | GenuineAMD |
| Hyper-V in guest | MANDATORY | Helpful but less critical |
| KVM module | kvm_intel nested=1 | kvm_amd nested=1 |
| Timing fix | Hyper-V masquerade | Usually not needed |

---

## 1. The critical Intel difference

| | AMD (SVM) | Intel (VT-x) |
|---|---|---|
| CPUID passthrough | ✅ Optional (a bit in VMCB) | ❌ ALWAYS exits |
| Timing on KVM | "ez pz" | Requires Hyper-V masquerade |
| VMAware 0/85 | Multiple confirmations | Nika: "IvyBridge config" + Hyper-V |
| EAC on KVM | 2+ years public (ApexCV) | hitome55: "over a year, no bans" |

**The key insight:** on Intel, you DON'T try to hide the exit cost. You make the
guest think it's running on Hyper-V, because EAC relaxes timing checks when
Hyper-V is detected (VBS is normal on consumer machines).

---

## 2. What hitome55 (trust 66) confirmed for Intel

> "once you pass vmaware + swtpm-dtc then you are more than fine for EAC/BattlEye"

> "most anticheats will reduce timing detection vectors if you can hide above the
> windows hypervisor so you can get down to just the two timing detections and
> enable the windows hypervisor to handle them"

> "don't listen to anyone who says hiding virtualization on intel is impossible"

> "ive been doing it on intel for over a year with no bans in either [EAC/VGK]"

> "in many detection checks simply having hyperv enabled will pass them. you will
> add a couple detection vectors but will lose more (hyperv helps way more than
> it hinders)"

**Strategy: enable Hyper-V in the guest. The anti-cheat sees Hyper-V, expects
VM exit overhead, and relaxes timing checks.**

---

## 3. What ApexCV / Nika actually does for Intel

### CPU configuration (the critical part):

For Intel, Nika uses **NOT host-passthrough** but a specific CPU model:

```
VMAware 100% undetected with Intel (select IvyBridge configuration)
```

This means in the QEMU/libvirt XML:
```xml
<cpu mode="custom" match="exact" check="none">
  <model fallback="allow">IvyBridge</model>
  <!-- NOT host-passthrough on Intel -->
</cpu>
```

OR with host-passthrough but with specific flags:
```xml
<cpu mode="host-passthrough" check="none" migratable="off">
  <feature policy="disable" name="hypervisor"/>
  <feature policy="require" name="spec-ctrl"/>
  <feature policy="require" name="stibp"/>
  <feature policy="require" name="ssbd"/>
</cpu>
```

### The full QEMU flags for Intel (from SeasonedHobo, trust 55):
```bash
-cpu host,kvm=off,hv-relaxed=on,hv-vapic=on,hv-spinlocks=8191, \
    hv-vendor-id=GenuineIntel,hypervisor=off,rdtscp=off,+invtsc
```

### Key QEMU flags explained:

| Flag | What it does |
|---|---|
| `kvm=off` | Hides KVM signature from CPUID |
| `hypervisor=off` | Clears the hypervisor bit in CPUID leaf 1 |
| `hv-relaxed=on` | Hyper-V relaxed timing enlightenment |
| `hv-vapic=on` | Hyper-V virtual APIC |
| `hv-spinlocks=8191` | Hyper-V spinlock optimization |
| `hv-vendor-id=GenuineIntel` | Reports Intel as the hypervisor vendor |
| `rdtscp=off` | Disables RDTSCP (timing attack surface) |
| `+invtsc` | Invariant TSC (stable across P-states) |

### Libvirt XML for the i7-11800H (8 cores, 16 threads):

```xml
<cpu mode="host-passthrough" check="none" migratable="off">
  <topology sockets="1" cores="4" threads="2"/>
  <!-- Give the guest 4 cores, 8 threads (half the host) -->
  <cache mode="passthrough"/>
  <feature policy="disable" name="hypervisor"/>
  <feature policy="require" name="spec-ctrl"/>
  <feature policy="require" name="stibp"/>
  <feature policy="require" name="ssbd"/>
</cpu>
<features>
  <hyperv mode="custom">
    <relaxed state="on"/>
    <vapic state="on"/>
    <spinlocks state="on" retries="8191"/>
    <vpindex state="on"/>
    <runtime state="on"/>
    <synic state="on"/>
    <stimer state="on"/>
    <frequencies state="on"/>
    <ipi state="on"/>
  </hyperv>
  <kvm>
    <hidden state="on"/>
  </kvm>
</features>
```

---

## 4. The seven mandatory components

### 4.1 Patched QEMU (MANDATORY)

What the patch does:
- Replaces all QEMU/Bochs/VirtIO PCI vendor/device IDs with real Intel IDs
- Removes QEMU strings from the binary
- Renames emulated devices with real vendor names

Build from source:
```bash
# Clone QEMU
git clone https://gitlab.com/qemu-project/qemu.git
cd qemu

# Apply the UC patch (thread 717202, file id 55629)
# OR use Nika's qemupatch.sh with your lspci data
# The patch changes PCI IDs in hw/ to match your real hardware

# Build
mkdir build && cd build
../configure --target-list=x86_64-softmmu
make -j$(nproc)
sudo make install
```

Your `lspci -nn` data for the i7-11800H + RTX 3070 laptop:
```
# Example (verify with actual lspci -nn):
lpc_8086="a082"         # Tiger Lake-LP LPC Controller
smbus_8086="a0a3"       # Tiger Lake-LP SMBus
hdaudio_8086="a0c8"     # Tiger Lake-LP Audio
sata_8086="f1a8"        # NVMe controller
rootport_8086="a0b8"    # PCIe Root Port
xhci_8086="a0ed"        # USB 3.2 controller
hostbridge_8086="9a14"  # Tiger Lake-UP3/H35 Host Bridge
```

### 4.2 Patched OVMF (MANDATORY)

- Removes OVMF/edk2 identifiers
- Provides proper UEFI boot for the guest
- Patches the NVRAM default keys

```bash
# Use Nika's ovmfpatch.sh or:
sudo dnf install python3-virt-firmware
# Build patched OVMF from source
```

### 4.3 Hyper-V in guest (MANDATORY — the Intel timing fix)

This is **the key Intel strategy**. Install Hyper-V in the Windows guest:

```powershell
# In the Windows guest:
Enable-WindowsOptionalFeature -Online -FeatureName Microsoft-Hyper-V -All
bcdedit /set hypervisorlaunchtype auto
```

**Why this works:** when EAC detects Hyper-V in the guest, it relaxes timing
checks because Hyper-V's own exit overhead is expected and normal. You're not
hiding the exit — you're making it look legitimate.

### 4.4 SMBIOS spoofing (MANDATORY)

```bash
# Generate SMBIOS with real values:
# Copy from your actual dmidecode output, randomize serials
qemu-system-x86_64 -smbios file=smbios.bin
```

### 4.5 TPM: swtpm or passthrough (MANDATORY for attestation)

**ApexCV's trick for TPM (trust 83):**
> "my host motherboard allows me to select SHA-1, leaving SHA-256 banks
> zero'ed out for the guest to use. passes attestation"

Options:
1. **swtpm** (software TPM 2.0) — works for EAC, hitome55 confirmed
2. **TPM passthrough** — pass the host's discrete TPM to the guest
3. **SHA-1 banks trick** — set host BIOS to SHA-1, guest gets clean SHA-256

```xml
<!-- In libvirt XML: -->
<tpm model="tpm-crb">
  <backend type="passthrough">
    <device path="/dev/tpm0"/>
  </backend>
</tpm>
```

### 4.6 EDID spoofing (MANDATORY — "pinnacle of HWID ban")

> "Pinnacle of HWID ban (EAC case)" — Nika README

Use EDWriter to read and patch the EDID of the virtual/dummy display.

### 4.7 NIC: e1000e or USB NIC (NOT virtio/rtl8125)

**November 2026 update: virtio-net and rtl8125 are NOW FLAGGED by EAC.**

Use one of:
- **e1000e** (Intel gigabit — best default)
- **USB NIC passthrough** (a physical USB network adapter)
- **PCI NIC passthrough** (a physical PCIe card)

---

## 5. Windows guest configuration

### OS version:
```
Windows 10 20H1 + KB4598291
```
This specific version has a "stable CR3 shuffle" that works with Nika's
memory reading approach. Windows 11 works but may need different offsets.

### Post-install checklist:
1. Install NVIDIA drivers (for the RTX 3070)
2. Install Hyper-V (see 4.3)
3. Set up Steam
4. Install Rust
5. **DO NOT** install VMware Tools, VirtualBox Guest Additions, or
   spice-vdagent
6. Run VMAware in the guest to verify 0/85

---

## 6. Memory reading from the host

### memflow (Nika's approach):
```bash
# Install memflow on the host:
sudo modprobe memflow
# or use memflow-kvm for direct KVM memory access
```

### The read path:
```
Linux host → memflow → KVM guest physical memory →
  → find EPROCESS by PID → walk page tables → read game memory
```

### EAC's countermeasures (from Nika):
- EAC poisons the DTB (page tables) — reads return garbage
- Solution: use physical memory scanning to find the real EPROCESS
- Windows 10 20H1 + KB4598291 has a "stable CR3 shuffle" that makes
  the physical scan reliable

---

## 7. Display options (for the i7-11800H laptop)

| Method | Latency | Setup |
|---|---|---|
| External monitor on dGPU HDMI | 0ms | Plug directly into the RTX 3070's output |
| Looking Glass | ~1-5ms | IVSHMEM + KVMFR kernel module |
| Steam Remote Play | ~10ms | Free, but adds encoding latency |
| Capture card + dummy plug | 30-300ms | For capture card users |

For your laptop: the internal display is on the Intel iGPU. If your laptop
has an HDMI/DP port wired to the RTX 3070, use an external monitor for
zero latency. Otherwise, use Looking Glass.

---

## 8. Input (evdev passthrough)

```xml
<!-- In libvirt XML: -->
<qemu:commandline>
  <qemu:arg value="-object"/>
  <qemu:arg value="input-linux,id=kbd1,evdev=/dev/input/by-id/YOUR_KEYBOARD,grab_all=on,repeat=on"/>
  <qemu:arg value="-object"/>
  <qemu:arg value="input-linux,id=mouse1,evdev=/dev/input/by-id/YOUR_MOUSE"/>
</qemu:commandline>
```

Toggle between host and guest with LEFT_CTRL + RIGHT_CTRL.

---

## 9. Recent status (November 2026)

### What changed on Nov 10 2026:
- EAC added new detection vectors (details unclear from public posts)
- virtio-net and rtl8125 NICs are now flagged
- Multiple users banned in 1-2h even on the full Nika stack
- ApexCV: "they added something new with this update"

### Current state:
- hitome55 (Oct 31, 2026): "EAC/BattlEye class you are more than fine"
- vmenjoyer (Mar 2026): "Other EAC games still let me play, Rust doesn't"
- Rust is STRICTER than other EAC titles
- The full Nika stack (patched QEMU + OVMF + Hyper-V + TPM + EDID + NIC)
  was working for 2+ years before the Nov 2026 update

### Risk assessment for Intel:
- **Medium risk** — the full stack was proven for years but Nov 2026 tightened
- Graduated ban timings: 10-30 min → 1h → 2h → 7-10h
- Fresh identity (new Windows, new IP, new serials) is essential
- Testing on a cheap EAC game first is recommended

---

## 10. Step-by-step after booting into Arch

```bash
# 1. Connect to WiFi
iwctl
station wlan0 connect "YourWiFiName"
exit

# 2. Clone the repo
git clone https://github.com/UnknownCr1ppl3/eac-project.git
cd eac-project

# 3. Run the install script (from the existing kvm/install.sh)
sudo ./kvm/install.sh

# 4. The script handles:
#    - Package installation (qemu, libvirt, virt-manager, etc.)
#    - VFIO binding for the RTX 3070
#    - QEMU compilation with patches
#    - OVMF setup
#    - VM disk creation
#    - libvirt XML generation

# 5. After the script completes, manually:
#    - Install Windows 10 20H1 in the VM
#    - Install NVIDIA drivers
#    - Install Hyper-V in the guest
#    - Run VMAware in the guest (target: 0/85)
#    - Configure Steam + Rust
```

---

## 11. Honest comparison

| Approach | Intel timing | EAC today | Setup time | Ongoing maintenance |
|---|---|---|---|---|
| KVM + Hyper-V masquerade | ✅ (relaxed by AC) | ✅ (proven, Nov 2026 risk) | 20-40h | Medium (updates break patches) |
| KVM + kernel patch | ⚠️ (needs work) | ⚠️ (unproven for Intel) | 30-60h | High (kernel re-porting) |
| AMD KVM | ✅ ("ez pz") | ✅ (proven 2+ years) | 20-40h | Low |
| Type-1 HV (our approach) | ❌ (architectural floor) | ⚠️ (loader burned) | Already built | Already crashing |

**Recommendation for the i7-11800H: proceed with KVM + Hyper-V masquerade.**
It's the proven Intel path. The Nov 2026 risk is real but manageable with
a fresh identity and testing on cheap EAC titles first.
