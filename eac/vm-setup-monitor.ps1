# Runs ELEVATED via the admin runner: waits for the Win11 ISO download to
# finish, then installs VirtualBox silently, creates the hvtest VM with
# nested VT-x + EFI + TPM2, attaches the ISOs, starts the unattended
# install, then polls for completion (C:\installdone.txt via guestcontrol).
$ErrorActionPreference = 'Continue'
$vmDir = "C:\Users\kian\Desktop\EAC\vm"
$iso = "$vmDir\win11-ltsc.iso"
$log = "$vmDir\vm-automation.log"
"=== vm-setup-monitor started @ $(Get-Date -Format 'HH:mm:ss') ===" | Out-File $log

# 1. wait for the ISO BITS job (max ~2h)
"waiting for ISO download..." | Out-File $log -Append
$deadline = (Get-Date).AddHours(2)
while ((Get-Date) -lt $deadline) {
    $job = Get-BitsTransfer -Name 'win11-ltsc-iso' -ErrorAction SilentlyContinue
    if ($job -and $job.JobState -eq 'Transferred') { $job | Complete-BitsTransfer; break }
    if (Test-Path $iso -and ((Get-Item $iso).Length -gt 4GB)) { break }
    Start-Sleep -Seconds 30
}
"ISO ready: $((Get-Item $iso -ErrorAction SilentlyContinue).Length) bytes" | Out-File $log -Append
if (-not (Test-Path $iso)) { "ISO MISSING - aborting" | Out-File $log -Append; exit 1 }

# 2. run the setup script (installs VBox + creates + starts the VM)
& powershell -NoProfile -ExecutionPolicy Bypass -File "$vmDir\setup-vm.ps1" *>&1 | Out-File $log -Append

# 3. poll for the install completion marker via guestcontrol
$vboxManage = "C:\Program Files\Oracle\VirtualBox\VBoxManage.exe"
"polling for install completion (guestcontrol)..." | Out-File $log -Append
$deadline = (Get-Date).AddHours(2)
while ((Get-Date) -lt $deadline) {
    Start-Sleep -Seconds 60
    $out = & $vboxManage guestcontrol "hvtest" --username admin --password hvtest1234 run --exe "C:\Windows\System32\cmd.exe" --wait-stdout --wait-stderr -- cmd /c "if exist C:\installdone.txt echo INSTALLED" 2>&1
    if ("$out" -match 'INSTALLED') {
        "INSTALL COMPLETE @ $(Get-Date -Format 'HH:mm:ss')" | Out-File $log -Append
        # take the clean snapshot for crash-revert testing
        & $vboxManage snapshot "hvtest" take "clean-os" 2>&1 | Out-File $log -Append
        break
    }
}
"=== monitor done ===" | Out-File $log -Append
