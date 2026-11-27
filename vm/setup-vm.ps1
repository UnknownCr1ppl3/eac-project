# Full VM setup: silent VirtualBox install, VM creation with nested VT-x,
# unattended Windows 11 LTSC install, guest-additions via autologon.
# Runs everything through the admin runner context (already elevated).
$ErrorActionPreference = 'Continue'
$vmDir = "C:\Users\kian\Desktop\EAC\vm"
$vboxExe = "$vmDir\VirtualBox-7.2.22-Win.exe"
$vboxManage = "C:\Program Files\Oracle\VirtualBox\VBoxManage.exe"
$gaIso = "C:\Program Files\Oracle\VirtualBox\VBoxGuestAdditions.iso"
$log = "$vmDir\setup-log.txt"
"=== vm setup @ $(Get-Date -Format 'HH:mm:ss') ===" | Out-File $log

if (-not (Test-Path $vboxManage)) {
    "installing VirtualBox..." | Out-File $log -Append
    $p = Start-Process $vboxExe -ArgumentList '--silent','--ignore-reboot' -Wait -PassThru
    "installer exit: $($p.ExitCode)" | Out-File $log -Append
}
if (-not (Test-Path $vboxManage)) { throw "VirtualBox install failed" }

# clean any previous VM
& $vboxManage unregistervm "hvtest" --delete 2>$null | Out-Null
if (Test-Path "$vmDir\hvtest.vdi") { Remove-Item "$vmDir\hvtest.vdi" -Force }

"creating VM..." | Out-File $log -Append
& $vboxManage createvm --name "hvtest" --ostype "Windows11_64" --register | Out-File $log -Append
& $vboxManage modifyvm "hvtest" `
    --memory 6144 --cpus 4 --cpuexecutioncap 100 `
    --nested-hw-virt on `
    --firmware efi --tpm2.0 on `
    --vram 64 --graphicscontroller vmsvga `
    --boot1 dvd --boot2 disk --boot3 none --boot4 none `
    --nic1 nat --audio disabled --clipboard-mode disabled `
    --rtcuseutc on | Out-File $log -Append

& $vboxManage createmedium disk --filename "$vmDir\hvtest.vdi" --size 65536 | Out-File $log -Append

& $vboxManage storagectl "hvtest" --name "SATA" --add sata --controller IntelAHCI --portcount 4 | Out-File $log -Append
& $vboxManage storageattach "hvtest" --storagectl "SATA" --port 0 --device 0 --type hdd --medium "$vmDir\hvtest.vdi" | Out-File $log -Append
& $vboxManage storageattach "hvtest" --storagectl "SATA" --port 1 --device 0 --type dvddrive --medium "$vmDir\win11-ltsc.iso" | Out-File $log -Append
& $vboxManage storageattach "hvtest" --storagectl "SATA" --port 2 --device 0 --type dvddrive --medium "$vmDir\unattend.iso" | Out-File $log -Append
if (Test-Path $gaIso) {
    & $vboxManage storageattach "hvtest" --storagectl "SATA" --port 3 --device 0 --type dvddrive --medium $gaIso | Out-File $log -Append
}

"starting VM (headless install)..." | Out-File $log -Append
& $vboxManage startvm "hvtest" --type headless | Out-File $log -Append
"=== VM started - install in progress ===" | Out-File $log -Append
Get-Content $log
