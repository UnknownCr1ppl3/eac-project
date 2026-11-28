#!/usr/bin/env bash
# =============================================================================
# kvm/install.sh — Stealth Windows 11 gaming VM on Linux KVM/QEMU
# Target: i7-11800H + RTX 3070 Laptop (10de:24dd / 10de:2289) + Intel iGPU host
# Companion doc: kvm/SETUP-GUIDE.md (read it first)
#
# Designed for a fresh ARCH LINUX (or CachyOS) install. Idempotent stages.
# Automates everything possible on the host side; the Windows guest install,
# Looking Glass host app and in-guest driver setup are manual (guide §7–§9).
#
# Usage:
#   sudo ./install.sh                      # all stages, in order
#   sudo ./install.sh --stage=vfio         # single stage
#   sudo ./install.sh --skip-qemu-build    # distro QEMU (bring-up only — NOT stealth)
#   sudo ./install.sh --with-lg-client     # also build the Looking Glass client
#
# Stages: preflight packages vfio kvmfr libvirt hugepages
#         qemu-build ovmf-vars disk define post
#
# The QEMU spoof patch (kvm/patches/qemu-spoof.patch) is the approved UC
# attachment "qemu_patch.zip" from thread 717202 (inner qemu.patch,
# SHA256 5f5376bb870522c8ee62cfa78c89795d5878ce2d95654e7400418965badd5624;
# zip SHA256 e8173e534718b0eea87a13829a6b6cef53487c06254e744e91cc72f676864b93).
# =============================================================================
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# ----------------------------- configuration --------------------------------
VM_NAME="${VM_NAME:-win11}"
VM_RAM_GIB="${VM_RAM_GIB:-}"            # default: auto (10 on 16 GiB hosts, else 16)
VM_VCORES="${VM_VCORES:-6}"             # guest physical cores (x2 threads)
VM_MACHINE="${VM_MACHINE:-pc-q35-8.2}"  # exists in QEMU >= 8.2 incl. current distro QEMU
DISK_GIB="${DISK_GIB:-200}"
DISK_PATH="${DISK_PATH:-/var/lib/libvirt/images/${VM_NAME}.img}"
QEMU_TAG="${QEMU_TAG:-v8.2.2}"          # patch context targets the 8.2.x/9.x file set
QEMU_PREFIX="${QEMU_PREFIX:-/usr/local}"
QEMU_PATCH="${QEMU_PATCH:-$SCRIPT_DIR/patches/qemu-spoof.patch}"
LG_MB="${LG_MB:-32}"                    # KVMFR size: 32=1080p, 64=1440p, 128=4K (SDR)
QMP_SOCK="${QMP_SOCK:-/tmp/qmp-${VM_NAME}.sock}"
WORKDIR="${WORKDIR:-/opt/kvm-build}"
NVRAM_DIR="/var/lib/libvirt/qemu/nvram"
OVMF_CODE_CANDIDATES=(
  "/usr/share/edk2/x64/OVMF_CODE.secboot.4m.fd"
  "/usr/share/edk2/ovmf/OVMF_CODE.secboot.4m.fd"
  "/usr/share/edk2/x64/OVMF_CODE.secboot.fd"
)
OVMF_VARS_CANDIDATES=(
  "/usr/share/edk2/x64/OVMF_VARS.secboot.4m.fd"
  "/usr/share/edk2/ovmf/OVMF_VARS.secboot.4m.fd"
  "/usr/share/edk2/x64/OVMF_VARS.secboot.fd"
  "/usr/share/edk2/x64/OVMF_VARS.4m.fd"
)

SKIP_QEMU_BUILD=0
WITH_LG_CLIENT=0
ONLY_STAGE=""

for arg in "$@"; do
  case "$arg" in
    --skip-qemu-build) SKIP_QEMU_BUILD=1 ;;
    --with-lg-client)  WITH_LG_CLIENT=1 ;;
    --stage=*)         ONLY_STAGE="${arg#--stage=}" ;;
    -h|--help)         sed -n '2,30p' "$0"; exit 0 ;;
    *) echo "unknown arg: $arg" >&2; exit 1 ;;
  esac
done

log()  { printf '\033[1;32m[install]\033[0m %s\n' "$*"; }
warn() { printf '\033[1;33m[warn]\033[0m %s\n' "$*" >&2; }
die()  { printf '\033[1;31m[fail]\033[0m %s\n' "$*" >&2; exit 1; }

run_stage() { [ -z "$ONLY_STAGE" ] || [ "$ONLY_STAGE" = "$1" ]; }

pick_existing() {
  for f in "$@"; do [ -f "$f" ] && echo "$f" && return 0; done
  return 1
}

# ----------------------------- preflight ------------------------------------
stage_preflight() {
  [ "$(id -u)" -eq 0 ] || die "run as root: sudo ./install.sh"
  command -v lspci >/dev/null || die "lspci not found (install pciutils)"
  grep -q intel_iommu /proc/cmdline || warn "intel_iommu not on current cmdline yet (stage:vfio adds it; reboot after)"

  # locate the NVIDIA dGPU
  GPU_ADDR="$(lspci -nn | grep -i 'VGA compatible controller' | grep -i 'NVIDIA' | head -n1 | cut -d' ' -f1)"
  [ -n "$GPU_ADDR" ] || die "no NVIDIA VGA controller found (lspci -nn | grep -i vga)"
  GPU_BUS="0x${GPU_ADDR%%:*}"
  GPU_SLOT="0x$(echo "$GPU_ADDR" | cut -d: -f2)"
  VFIO_IDS="$(lspci -nn -s "$GPU_ADDR" | awk -F'[][]' '{print $4}' | sort -u | paste -sd, -)"
  log "GPU at $GPU_ADDR (libvirt bus $GPU_BUS slot $GPU_SLOT) — vfio ids: $VFIO_IDS"

  # RAM default: 10 GiB guest on 16 GiB hosts, else 16 GiB
  TOTAL_GIB=$(( $(grep MemTotal /proc/meminfo | awk '{print $2}') / 1024 / 1024 ))
  if [ -z "$VM_RAM_GIB" ]; then
    if [ "$TOTAL_GIB" -le 16 ]; then VM_RAM_GIB=10; else VM_RAM_GIB=16; fi
  fi
  [ "$VM_RAM_GIB" -lt "$TOTAL_GIB" ] || die "VM_RAM_GIB ($VM_RAM_GIB) >= host RAM ($TOTAL_GIB)"
  VM_THREADS=$(( VM_VCORES * 2 ))
  log "host RAM ${TOTAL_GIB} GiB → guest ${VM_RAM_GIB} GiB, ${VM_VCORES}C/${VM_THREADS}T vCPU, machine $VM_MACHINE"
}

# ----------------------------- packages -------------------------------------
stage_packages() {
  log "installing packages"
  pacman -S --needed --noconfirm \
    qemu-full qemu-img libvirt virt-manager virt-viewer edk2-ovmf swtpm \
    dnsmasq bridge-utils openbsd-netcat \
    git base-devel python python-pip ninja meson pixman \
    virt-firmware acpica pciutils dkms linux-headers \
    cmake sdl2 sdl2_ttf fontconfig freetype2 \
    || die "pacman failed"
  systemctl enable --now libvirtd.service
  systemctl enable --now virtlogd.service 2>/dev/null || true
}

# ----------------------------- vfio binding ---------------------------------
stage_vfio() {
  log "writing /etc/modprobe.d/vfio.conf (ids=$VFIO_IDS)"
  cat > /etc/modprobe.d/vfio.conf <<EOF
# RTX 3070 Laptop (GA104M) + HD audio (+ any USB-C fns on the same slot)
options vfio-pci ids=$VFIO_IDS disable_vga=1
softdep nvidia pre: vfio-pci
softdep nouveau pre: vfio-pci
softdep snd_hda_intel pre: vfio-pci
EOF

  log "writing /etc/modprobe.d/kvm.conf (nested + msrs)"
  cat > /etc/modprobe.d/kvm.conf <<EOF
options kvm_intel nested=1
options kvm report_ignored_msrs=1
EOF

  log "updating kernel cmdline (grub)"
  CMD="intel_iommu=on iommu=pt split_lock_detect=off"
  if grep -q '^GRUB_CMDLINE_LINUX_DEFAULT' /etc/default/grub; then
    grep -q "intel_iommu=on" /etc/default/grub || \
      sed -i "s/^\(GRUB_CMDLINE_LINUX_DEFAULT=\"\)\(.*\)\"/\1\2 $CMD\"/" /etc/default/grub
  else
    echo "GRUB_CMDLINE_LINUX_DEFAULT=\"$CMD\"" >> /etc/default/grub
  fi
  if [ -d /boot/grub ]; then
    grub-mkconfig -o /boot/grub/grub.cfg
  else
    warn "no /boot/grub (systemd-boot?) — add to your loader entry manually: $CMD"
  fi

  log "rebuilding initramfs (modprobe.d is copied into the image)"
  mkinitcpio -P

  warn "REBOOT REQUIRED; then verify:  lspci -nnk -s $GPU_ADDR"
  warn "expected: 'Kernel driver in use: vfio-pci'"
}

# ----------------------------- kvmfr (Looking Glass) ------------------------
stage_kvmfr() {
  log "building + installing the KVMFR module (DKMS) from Looking Glass source"
  mkdir -p "$WORKDIR"
  if [ ! -d "$WORKDIR/LookingGlass" ]; then
    git clone --depth 1 https://github.com/gnif/LookingGlass "$WORKDIR/LookingGlass"
  fi
  ( cd "$WORKDIR/LookingGlass/module" && dkms install . ) \
    || warn "dkms install failed (module already installed from a previous run?)"

  cat > /etc/modprobe.d/kvmfr.conf <<EOF
options kvmfr static_size_mb=$LG_MB
EOF
  cat > /etc/modules-load.d/kvmfr.conf <<EOF
kvmfr
EOF
  local user="${SUDO_USER:-root}"
  cat > /etc/udev/rules.d/99-kvmfr.rules <<EOF
SUBSYSTEM=="kvmfr", OWNER="$user", GROUP="kvm", MODE="0660"
EOF

  modprobe kvmfr 2>/dev/null || true
  if [ -c /dev/kvmfr0 ]; then log "/dev/kvmfr0 present (${LG_MB} MiB)";
  else warn "kvmfr not loaded yet — fine, it loads at next boot"; fi
}

# ----------------------------- libvirt config -------------------------------
stage_libvirt() {
  local user="${SUDO_USER:-root}"
  log "configuring libvirt (qemu.conf: user, cgroup_device_acl)"

  # QEMU as the invoking user: needed for pipewire/spice audio and easy /proc reads
  if ! grep -q '^user = ' /etc/libvirt/qemu.conf; then
    printf 'user = "%s"\ngroup = "kvm"\n' "$user" >> /etc/libvirt/qemu.conf
  fi

  # cgroup_device_acl += /dev/kvmfr0 + evdev nodes (Nika-style)
  python3 - <<'PYEOF'
import re, glob
p = "/etc/libvirt/qemu.conf"
s = open(p).read()
if "cgroup_device_acl" in s and not re.search(r"^cgroup_device_acl\s*=", s, re.M):
    s = re.sub(r"^#cgroup_device_acl", "cgroup_device_acl", s, count=1, flags=re.M)
extra = ["/dev/kvmfr0", "/dev/userfaultfd"] \
        + sorted(glob.glob("/dev/input/by-id/*event*")) \
        + sorted(glob.glob("/dev/input/event*"))
m = re.search(r"^cgroup_device_acl\s*=\s*\[", s, flags=re.M)
if m:
    i = s.index("]", m.end())
    block = s[m.start():i]
    add = ['"%s"' % e for e in extra if '"%s"' % e not in block]
    if add:
        s = s[:i] + ",\n        " + ",\n        ".join(add) + s[i:]
else:
    base = ['"/dev/null"','"/dev/full"','"/dev/zero"','"/dev/random"',
            '"/dev/urandom"','"/dev/ptmx"','"/dev/kvm"','"/dev/kqemu"',
            '"/dev/rtc"','"/dev/hpet"']
    lines = ",\n        ".join(base + ['"%s"' % e for e in extra])
    s += "\ncgroup_device_acl = [\n        %s\n]\n" % lines
open(p, "w").write(s)
print("qemu.conf cgroup_device_acl updated")
PYEOF

  usermod -aG libvirt,kvm,input "$user" || true
  systemctl restart libvirtd.service

  virsh net-start default 2>/dev/null || true
  virsh net-autostart default 2>/dev/null || true
}

# ----------------------------- hugepages ------------------------------------
stage_hugepages() {
  local pages=$(( VM_RAM_GIB * 512 + 16 ))   # 2 MiB pages + slack for IVSHMEM
  log "reserving $pages x 2MiB hugepages ($VM_RAM_GIB GiB + slack)"
  cat > /etc/sysctl.d/99-kvm-hugepages.conf <<EOF
vm.nr_hugepages = $pages
EOF
  sysctl -w vm.nr_hugepages="$pages" >/dev/null 2>&1 \
    || warn "runtime hugepage allocation partial — reboot guarantees it"
}

# ----------------------------- patched QEMU ---------------------------------
stage_qemu_build() {
  if [ "$SKIP_QEMU_BUILD" -eq 1 ]; then
    warn "--skip-qemu-build: distro QEMU — emulated-device strings are NOT spoofed (bring-up only)"
    QEMU_BIN="/usr/bin/qemu-system-x86_64"
    return
  fi
  QEMU_BIN="$QEMU_PREFIX/bin/qemu-system-x86_64"
  [ -f "$QEMU_PATCH" ] || die "patch not found: $QEMU_PATCH (kvm/patches/qemu-spoof.patch)"
  log "building stealth QEMU $QEMU_TAG → $QEMU_BIN (patch: $QEMU_PATCH)"

  mkdir -p "$WORKDIR"; cd "$WORKDIR"
  if [ ! -d qemu ]; then
    git clone --depth 1 --branch "$QEMU_TAG" https://gitlab.com/qemu-project/qemu.git \
      || die "qemu clone failed"
  fi
  cd qemu

  if git apply --check "$QEMU_PATCH" 2>/dev/null; then
    git apply "$QEMU_PATCH"
    log "patch applied cleanly"
  elif patch -p1 --fuzz=5 --no-backup-if-mismatch < "$QEMU_PATCH"; then
    warn "patch applied WITH FUZZ — review the output above"
  else
    die "patch failed on $QEMU_TAG — port the failing hunks by hand (guide §7), or try a different QEMU_TAG. Patch: $QEMU_PATCH"
  fi

  mkdir -p build && cd build
  ../configure --target-list=x86_64-softmmu --disable-docs \
    || ../configure --target-list=x86_64-softmmu --disable-docs --disable-slirp --disable-capstone --disable-fdt
  ninja
  install -m 0755 qemu-system-x86_64 "$QEMU_BIN"
  log "patched QEMU installed: $QEMU_BIN"
}

# ----------------------------- OVMF NVRAM patch -----------------------------
stage_ovmf_vars() {
  log "patching OVMF VARS (CustomMode=false, PK/KEK/db/dbx synced into *Default vars)"
  local code vars_in
  code="$(pick_existing "${OVMF_CODE_CANDIDATES[@]}")"  || die "no OVMF secboot firmware (pacman -S edk2-ovmf)"
  vars_in="$(pick_existing "${OVMF_VARS_CANDIDATES[@]}")" || die "no OVMF VARS template"
  OVMF_CODE="$code"
  log "firmware: $OVMF_CODE / $vars_in"

  mkdir -p "$NVRAM_DIR"
  local tmpdir; tmpdir="$(mktemp -d)"
  virt-fw-vars -i "$vars_in" --output-json "$tmpdir/vars.json"

  python3 - "$tmpdir/vars.json" <<'PYEOF'
import json, sys
path = sys.argv[1]
data = json.load(open(path))
v = {x['name']: x for x in data['variables']}
for name in ('PK', 'KEK', 'db', 'dbx'):
    if name in v and name + 'Default' in v:
        v[name + 'Default']['data'] = v[name]['data']
json.dump(data, open(path, 'w'))
print("defaults synced")
PYEOF

  virt-fw-vars -i "$vars_in" \
    --set-json "$tmpdir/vars.json" \
    --set-false CustomMode \
    -o "$NVRAM_DIR/${VM_NAME}_VARS.patched.fd"
  rm -rf "$tmpdir"
  log "patched VARS: $NVRAM_DIR/${VM_NAME}_VARS.patched.fd"
  log "stronger (guide §8.2 Method B): clone your real motherboard keys from /sys/firmware/efi/efivars with --set-json."
}

# ----------------------------- disk image -----------------------------------
stage_disk() {
  if [ -f "$DISK_PATH" ]; then
    log "disk exists, skipping: $DISK_PATH"
    return
  fi
  log "creating ${DISK_GIB} GiB raw image at $DISK_PATH"
  mkdir -p "$(dirname "$DISK_PATH")"
  qemu-img create -f raw "$DISK_PATH" "${DISK_GIB}G" || fallocate -l "${DISK_GIB}G" "$DISK_PATH"
  chmod 600 "$DISK_PATH"
}

# ----------------------------- VM definition --------------------------------
stage_define() {
  log "defining VM $VM_NAME"
  QEMU_BIN="${QEMU_BIN:-$QEMU_PREFIX/bin/qemu-system-x86_64}"
  [ -x "$QEMU_BIN" ] || QEMU_BIN="/usr/bin/qemu-system-x86_64"
  OVMF_CODE="${OVMF_CODE:-$(pick_existing "${OVMF_CODE_CANDIDATES[@]}" || echo /usr/share/edk2/x64/OVMF_CODE.secboot.4m.fd)}"
  [ -f "$NVRAM_DIR/${VM_NAME}_VARS.patched.fd" ] \
    || die "run stage ovmf-vars first (missing ${VM_NAME}_VARS.patched.fd)"

  local UUID MAC SERIAL SYS_SERIAL BRD_SERIAL CHS_SERIAL
  UUID="$(cat /proc/sys/kernel/random/uuid)"
  MAC="00:1b:21:$(openssl rand -hex 3 | sed 's/../&:/g;s/:$//')"   # Intel OUI
  SERIAL="$(openssl rand -hex 10 | tr 'a-f' 'A-F' | cut -c1-20)"
  SYS_SERIAL="$(tr -dc 'A-Z0-9' </dev/urandom | head -c 10)"
  BRD_SERIAL="$(tr -dc 'A-Z0-9' </dev/urandom | head -c 10)"
  CHS_SERIAL="$(tr -dc 'A-Z0-9' </dev/urandom | head -c 8)"

  # evdev devices (override: KBD_DEV= /dev/input/by-id/... MOUSE_DEV=...)
  KBD_DEV="${KBD_DEV:-$(ls /dev/input/by-id/*event-kbd 2>/dev/null | head -n1 || true)}"
  MOUSE_DEV="${MOUSE_DEV:-$(ls /dev/input/by-id/*event-mouse 2>/dev/null | head -n1 || true)}"
  [ -n "$KBD_DEV" ]   || warn "no evdev keyboard found — pass KBD_DEV=/dev/input/by-id/...-event-kbd"
  [ -n "$MOUSE_DEV" ] || warn "no evdev mouse found — pass MOUSE_DEV=/dev/input/by-id/...-event-mouse"

  mkdir -p "$WORKDIR"
  cat > "$WORKDIR/${VM_NAME}.xml" <<EOF
<domain type='kvm' xmlns:qemu='http://libvirt.org/schemas/domain/qemu/1.0'>
  <name>$VM_NAME</name>
  <uuid>$UUID</uuid>
  <memory unit='GiB'>$VM_RAM_GIB</memory>
  <currentMemory unit='GiB'>$VM_RAM_GIB</currentMemory>
  <memoryBacking>
    <hugepages/>
    <locked/>
  </memoryBacking>
  <vcpu placement='static'>$VM_THREADS</vcpu>
  <cputune>
    <!-- i7-11800H 8C/16T; SMT pairs (0,8)(1,9)(2,10)(3,11)(4,12)(5,13)(6,14)(7,15) -->
    <!-- guest = physical cores 2..7 (12 threads); host + emulator keep cores 0,1 (+8,9) -->
    <vcpupin vcpu='0'  cpuset='2'/>
    <vcpupin vcpu='1'  cpuset='10'/>
    <vcpupin vcpu='2'  cpuset='3'/>
    <vcpupin vcpu='3'  cpuset='11'/>
    <vcpupin vcpu='4'  cpuset='4'/>
    <vcpupin vcpu='5'  cpuset='12'/>
    <vcpupin vcpu='6'  cpuset='5'/>
    <vcpupin vcpu='7'  cpuset='13'/>
    <vcpupin vcpu='8'  cpuset='6'/>
    <vcpupin vcpu='9'  cpuset='14'/>
    <vcpupin vcpu='10' cpuset='7'/>
    <vcpupin vcpu='11' cpuset='15'/>
    <emulatorpin cpuset='0-1,8-9'/>
  </cputune>

  <!-- EDIT to taste: plausible OEM identity; serials randomized per identity -->
  <sysinfo type='smbios'>
    <bios>
      <entry name='vendor'>American Megatrends Inc.</entry>
      <entry name='version'>E17G1IMS.10D</entry>
      <entry name='date'>01/12/2024</entry>
    </bios>
    <system>
      <entry name='manufacturer'>Micro-Star International Co., Ltd.</entry>
      <entry name='product'>GE76 Raider</entry>
      <entry name='version'>REV 1.0</entry>
      <entry name='serial'>$SYS_SERIAL</entry>
      <entry name='uuid'>$UUID</entry>
      <entry name='sku'>11UG</entry>
    </system>
    <baseBoard>
      <entry name='manufacturer'>Micro-Star International Co., Ltd.</entry>
      <entry name='product'>MS-1547</entry>
      <entry name='version'>REV 1.0</entry>
      <entry name='serial'>$BRD_SERIAL</entry>
    </baseBoard>
    <chassis>
      <entry name='manufacturer'>Micro-Star International Co., Ltd.</entry>
      <entry name='type'>10</entry>
      <entry name='version'>None</entry>
      <entry name='serial'>$CHS_SERIAL</entry>
    </chassis>
  </sysinfo>

  <os firmware='efi'>
    <type arch='x86_64' machine='$VM_MACHINE'>hvm</type>
    <firmware>
      <feature enabled='yes' name='secure-boot'/>
      <feature enabled='no' name='enrolled-keys'/>
    </firmware>
    <loader readonly='yes' secure='yes' type='pflash' format='raw'>$OVMF_CODE</loader>
    <nvram template='$NVRAM_DIR/${VM_NAME}_VARS.patched.fd' templateFormat='raw' format='raw'>$NVRAM_DIR/${VM_NAME}_VARS.fd</nvram>
    <boot dev='hd'/>
    <smbios mode='sysinfo'/>
  </os>

  <features>
    <acpi/>
    <apic/>
    <hyperv mode='custom'>
      <relaxed state='on'/>
      <vapic state='on'/>
      <spinlocks state='on' retries='8191'/>
      <vpindex state='on'/>
      <runtime state='on'/>
      <synic state='on'/>
      <stimer state='on'><direct state='on'/></stimer>
      <reset state='on'/>
      <frequencies state='on'/>
      <reenlightenment state='on'/>
      <tlbflush state='on'><direct state='on'/></tlbflush>
      <ipi state='on'/>
      <emsr_bitmap state='on'/>
      <xmm_input state='on'/>
    </hyperv>
    <kvm><hidden state='on'/></kvm>
    <pmu state='on'/>
    <vmport state='off'/>
    <smm state='on'/>
    <ioapic driver='kvm'/>
    <msrs unknown='fault'/>
  </features>

  <cpu mode='host-passthrough' check='none' migratable='off'>
    <topology sockets='1' dies='1' cores='$VM_VCORES' threads='2'/>
    <cache mode='passthrough'/>
    <feature policy='disable' name='hypervisor'/>
    <feature policy='require' name='invtsc'/>
    <feature policy='require' name='spec-ctrl'/>
    <feature policy='require' name='stibp'/>
    <feature policy='require' name='ssbd'/>
  </cpu>

  <clock offset='localtime'>
    <timer name='rtc' tickpolicy='catchup'/>
    <timer name='pit' tickpolicy='delay'/>
    <timer name='hpet' present='no'/>
    <timer name='hypervclock' present='yes'/>
  </clock>

  <on_poweroff>destroy</on_poweroff>
  <on_reboot>restart</on_reboot>
  <on_crash>destroy</on_crash>
  <pm>
    <suspend-to-mem enabled='no'/>
    <suspend-to-disk enabled='no'/>
  </pm>

  <devices>
    <emulator>$QEMU_BIN</emulator>

    <!-- emulated NVMe, model string spoofed by the QEMU patch, serial here -->
    <disk type='file' device='disk'>
      <driver name='qemu' type='raw' cache='none' io='native' discard='ignore' detect_zeroes='off'/>
      <source file='$DISK_PATH'/>
      <target dev='vdb' bus='nvme'/>
      <serial>$SERIAL</serial>
      <address type='pci' domain='0x0000' bus='0x05' slot='0x00' function='0x0'/>
    </disk>

    <!-- exactly the root ports we use; nothing else -->
    <controller type='pci' index='0' model='pcie-root'/>
    <controller type='pci' index='1' model='pcie-root-port'>
      <model name='pcie-root-port'/>
      <target chassis='1' port='0x8'/>
      <address type='pci' domain='0x0000' bus='0x00' slot='0x01' function='0x0' multifunction='on'/>
    </controller>
    <controller type='pci' index='2' model='pcie-root-port'>
      <model name='pcie-root-port'/>
      <target chassis='2' port='0x9'/>
      <address type='pci' domain='0x0000' bus='0x00' slot='0x01' function='0x1'/>
    </controller>
    <controller type='pci' index='3' model='pcie-root-port'>
      <model name='pcie-root-port'/>
      <target chassis='3' port='0xa'/>
      <address type='pci' domain='0x0000' bus='0x00' slot='0x01' function='0x2'/>
    </controller>
    <controller type='pci' index='4' model='pcie-root-port'>
      <model name='pcie-root-port'/>
      <target chassis='4' port='0xb'/>
      <address type='pci' domain='0x0000' bus='0x00' slot='0x01' function='0x3'/>
    </controller>
    <controller type='pci' index='5' model='pcie-root-port'>
      <model name='pcie-root-port'/>
      <target chassis='5' port='0xc'/>
      <address type='pci' domain='0x0000' bus='0x00' slot='0x01' function='0x4'/>
    </controller>

    <!-- RTX 3070 Laptop: VGA + audio functions, multifunction on one root port -->
    <hostdev mode='subsystem' type='pci' managed='yes'>
      <driver name='vfio'/>
      <source><address domain='0x0000' bus='$GPU_BUS' slot='$GPU_SLOT' function='0x0'/></source>
      <address type='pci' domain='0x0000' bus='0x01' slot='0x00' function='0x0' multifunction='on'/>
    </hostdev>
    <hostdev mode='subsystem' type='pci' managed='yes'>
      <driver name='vfio'/>
      <source><address domain='0x0000' bus='$GPU_BUS' slot='$GPU_SLOT' function='0x1'/></source>
      <address type='pci' domain='0x0000' bus='0x01' slot='0x00' function='0x1'/>
    </hostdev>

    <!-- e1000e = real Intel 82574L model. virtio/rtl8125 NICs are flagged by EAC (Nov 2026) -->
    <interface type='network'>
      <mac address='$MAC'/>
      <source network='default'/>
      <model type='e1000e'/>
      <address type='pci' domain='0x0000' bus='0x03' slot='0x00' function='0x0'/>
    </interface>

    <input type='mouse' bus='virtio'/>
    <input type='keyboard' bus='virtio'/>

    <graphics type='spice' autoport='yes'>
      <listen type='address' address='127.0.0.1'/>
    </graphics>
    <video><model type='vga'/></video>
    <sound model='ich9'><audio id='1'/></sound>
    <audio id='1' type='spice'/>

    <tpm model='tpm-crb'>
      <backend type='emulated' version='2.0'/>
    </tpm>

    <memballoon model='none'/>
  </devices>

  <qemu:commandline>
    <!-- Looking Glass IVSHMEM via KVMFR ($LG_MB MiB) -->
    <qemu:arg value='-object'/>
    <qemu:arg value='{"qom-type":"memory-backend-file","id":"looking-glass","mem-path":"/dev/kvmfr0","size":$(( LG_MB * 1024 * 1024 )),"share":true}'/>
    <qemu:arg value='-device'/>
    <qemu:arg value='{"driver":"ivshmem-plain","id":"shmem0","memdev":"looking-glass"}'/>
    <!-- evdev passthrough (toggle: press BOTH Ctrl keys) -->
    <qemu:arg value='-object'/>
    <qemu:arg value='input-linux,id=mouse1,evdev=$MOUSE_DEV'/>
    <qemu:arg value='-object'/>
    <qemu:arg value='input-linux,id=kbd1,evdev=$KBD_DEV,grab_all=on,repeat=on'/>
    <!-- host-side cheat injection device (uinput named 'cheat-mouse', guide §9.4) -->
    <qemu:arg value='-object'/>
    <qemu:arg value='input-linux,id=cheatmouse,evdev=/dev/input/by-id/cheat-mouse'/>
    <!-- dedicated QMP socket (libvirt blocks pmemsave through its own monitor) -->
    <qemu:arg value='-qmp'/>
    <qemu:arg value='unix:$QMP_SOCK,server,nowait'/>
    <qemu:arg value='-global'/>
    <qemu:arg value='kvm-pit.lost_tick_policy=delay'/>
    <qemu:arg value='-global'/>
    <qemu:arg value='ICH9-LPC.acpi-pci-hotplug-with-bridge-support=off'/>
  </qemu:commandline>
</domain>
EOF

  # drop input-linux objects whose evdev device is missing/empty
  python3 - "$WORKDIR/${VM_NAME}.xml" <<'PYEOF'
import sys, re
p = sys.argv[1]
s = open(p).read()
s = re.sub(r"\s*<qemu:arg value='-object'/>\n\s*<qemu:arg value='input-linux,id=cheatmouse[^']*'/>", "", s)
s = re.sub(r"\s*<qemu:arg value='-object'/>\n\s*<qemu:arg value='input-linux,id=mouse1,evdev='/>'", "", s)
s = re.sub(r"\s*<qemu:arg value='-object'/>\n\s*<qemu:arg value='input-linux,id=kbd1,evdev=,grab_all=on,repeat=on'/>", "", s)
open(p, "w").write(s)
PYEOF

  virsh define "$WORKDIR/${VM_NAME}.xml"
  log "VM defined. XML template kept at $WORKDIR/${VM_NAME}.xml"
}

# ----------------------------- lg client (optional) -------------------------
stage_lg_client() {
  log "building Looking Glass client (host display app)"
  [ -d "$WORKDIR/LookingGlass" ] || git clone --depth 1 https://github.com/gnif/LookingGlass "$WORKDIR/LookingGlass"
  cd "$WORKDIR/LookingGlass/client"
  mkdir -p build && cd build
  cmake -DCMAKE_BUILD_TYPE=Release .. || die "cmake failed — missing client deps? (guide §9.1 / LG docs build page)"
  make -j"$(nproc)"
  install -m 0755 looking-glass-client /usr/local/bin/ || true
  log "client installed: /usr/local/bin/looking-glass-client"
}

# ----------------------------- post ----------------------------------------
stage_post() {
  cat <<'EOF'

=======================================================================
 NEXT STEPS (kvm/SETUP-GUIDE.md has the details)
=======================================================================
 1. reboot; verify:   lspci -nnk -s <GPU-ADDR>  -> "Kernel driver in use: vfio-pci"
                      ls -l /dev/kvmfr0         -> char device (c...)
 2. Windows 11 install: attach an ISO (virt-manager or virt-install),
    install onto the NVMe disk; load virtio-win drivers where offered.
 3. guest: NVIDIA driver (RTX 3070), virtio-win (vioinput, viogpudo),
    spice-guest-tools, then looking-glass-host-setup.exe AS ADMIN
    (bundles the IVSHMEM driver + virtual display service).
 4. guest: enable Hyper-V + Memory Integrity (HVCI):
    bcdedit /set hypervisorlaunchtype auto
 5. host:  looking-glass-client   (ScrollLock toggles input capture)
 6. validate stealth IN ORDER:
    VMAware (0 flags; if timing flags: start /affinity 0x1 vmaware.exe)
    -> pafish -> al-khaser -> cheap EAC title -> Rust with a FRESH identity
    (guide §9.5: new SMBIOS serials, EDID, MAC, GPU UUID, IP, account)
 7. reads: memflow 'qemu-procfs' connector (paru -S memflow-qemu-procfs-git)
    or QMP pmemsave on /tmp/qmp-win11.sock (guide §9.3).
    input injection: uinput 'cheat-mouse' + its input-linux object (§9.4).
 NOTE: Looking Glass adds an IVSHMEM PCI device (Red Hat 1af4:1110) and a
    virtual display to the guest — validate VMAware's IVSHMEM check; the
    lowest-artifact display alternative is a monitor on a dGPU-wired output.
=======================================================================
EOF
  virsh dumpxml "$VM_NAME" 2>/dev/null | grep -E '<emulator>|<source file|<serial>|<mac address' || true
}

# ----------------------------- main -----------------------------------------
stage_preflight
run_stage packages   && stage_packages
run_stage vfio       && stage_vfio
run_stage kvmfr      && stage_kvmfr
run_stage libvirt    && stage_libvirt
run_stage hugepages  && stage_hugepages
run_stage qemu-build && stage_qemu_build
run_stage ovmf-vars  && stage_ovmf_vars
run_stage disk       && stage_disk
run_stage define     && stage_define
if [ "$WITH_LG_CLIENT" -eq 1 ]; then run_stage lg-client && stage_lg_client; fi
run_stage post       && stage_post
log "done."
