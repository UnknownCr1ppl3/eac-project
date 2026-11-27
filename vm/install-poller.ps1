# Corrected install-completion monitor: polls the guest for the marker
# with a minimum-uptime sanity gate, then takes the real clean-os snapshot.
$vbox = "C:\Program Files\Oracle\VirtualBox\VBoxManage.exe"
$log = "C:\Users\kian\Desktop\EAC\vm\vm-automation.log"
$vmStart = Get-Date

"install poller started @ $(Get-Date -Format 'HH:mm:ss')" | Add-Content $log
$deadline = (Get-Date).AddHours(2)
while ((Get-Date) -lt $deadline) {
    Start-Sleep -Seconds 60
    $up = ((Get-Date) - $vmStart).TotalMinutes
    $state = (& $vbox showvminfo "hvtest" --machinereadable 2>$null | Select-String 'VMState=').Line
    # guestcontrol check (fails harmlessly until guest additions are up)
    $out = ""
    try {
        $out = & $vbox guestcontrol "hvtest" --username admin --password hvtest1234 run --exe "C:\Windows\System32\cmd.exe" --wait-stdout --wait-stderr --timeout 30000 -- cmd /c "if exist C:\installdone.txt (echo INSTALLED) else (echo NOPE)" 2>&1 | Out-String
    } catch { $out = "" }

    "[$(Get-Date -Format 'HH:mm:ss')] up=$([int]$up)min state=$state gc=$($out.Trim() -replace "`r`n", ' ')" | Add-Content $log

    if ($up -gt 20 -and $out -match 'INSTALLED' -and $out -notmatch 'not ready|error|NOPE') {
        "REAL INSTALL COMPLETE @ $(Get-Date -Format 'HH:mm:ss')" | Add-Content $log
        & $vbox snapshot "hvtest" take "clean-os" --live 2>&1 | Add-Content $log
        "snapshot taken" | Add-Content $log
        break
    }
    if ($state -match 'poweroff|aborted') {
        "VM STOPPED unexpectedly @ $(Get-Date -Format 'HH:mm:ss')" | Add-Content $log
        break
    }
}
"=== install poller done ===" | Add-Content $log
