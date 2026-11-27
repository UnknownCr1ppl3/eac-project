# fix-bootloop.ps1 - ELEVATED - 2026-11-27
# Boot-loop cause: the HV-Verify2 scheduled task (BootTrigger) auto-loads
# the hypervisor (EneIo -> TestLoader -> CheatDriver) ~30-35s into every
# normal boot. The 12:43 post-mortem claimed "task deleted" but never
# verified it - the task survived and fired at every boot since 11:47.
# Tonight: the friend's spoofer ran under the live HV -> hard hang, then
# every boot re-attempted the HV load -> 0x7F at ~70s / hard hangs.
# This removes every auto-load mechanism and the orphaned dropped drivers.

$ErrorActionPreference = 'Continue'
$log = 'C:\Users\kian\Desktop\EAC\eac\fix-bootloop.log'
"=== BOOT LOOP FIX $(Get-Date) ===" | Out-File $log -Encoding utf8
function L([string]$m) { "[$(Get-Date -Format 'HH:mm:ss')] $m" | Out-File $log -Append -Encoding utf8 }

# 1. TASKS FIRST - they are the boot trigger
$svc = New-Object -ComObject Schedule.Service
$svc.Connect()
$root = $svc.GetFolder('\')
$targets = @()
foreach ($t in $root.GetTasks(0)) { if ($t.Name -match '^(HV-Verify|EACRun|EACAdmin|TempSpooferRestore)') { $targets += $t.Name } }
foreach ($name in $targets) {
    try { $root.DeleteTask($name, 0); L "task DELETED: $name" } catch { L "task delete FAILED: $name - $($_.Exception.Message)" }
}
if (-not $targets) { L "no matching tasks found via COM enumeration" }
foreach ($t in 'HV-Verify2','EACAdmin','EACRun','TempSpooferRestore') {
    $out = (schtasks /Delete /TN $t /F 2>&1 | Out-String).Trim()
    L "schtasks $t : $out"
}

# 2. orphaned kernel drivers dropped in TEMP (spoofer/loader leftovers)
foreach ($s in 'dl8a87d76ca8','dl8b9a9cbca8','dlb7adadadd6','dlbd9cdb68bc','HWiNFO_217','PreHvDriver') {
    $k = Get-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\$s" -ErrorAction SilentlyContinue
    if ($k) {
        if ($k.Start -ne 4) { sc.exe stop $s 2>&1 | Out-Null; Start-Sleep -Milliseconds 500 }
        $out = (sc.exe delete $s 2>&1 | Out-String).Trim()
        L "service deleted: $s ($out)"
    } else { L "service not present: $s" }
}
# physmeme-style 16-char random-name services pointing at TEMP
Get-ChildItem HKLM:\SYSTEM\CurrentControlSet\Services -ErrorAction SilentlyContinue | ForEach-Object {
    $p = Get-ItemProperty $_.PSPath -ErrorAction SilentlyContinue
    if ($_.PSChildName -cmatch '^[0-9A-Za-z]{16}$' -and $p.ImagePath -and $p.ImagePath -match '(?i)Temp') {
        sc.exe stop $_.PSChildName 2>&1 | Out-Null
        sc.exe delete $_.PSChildName 2>&1 | Out-Null
        L "random TEMP driver deleted: $($_.PSChildName) ($($p.ImagePath))"
    }
}

# 3. remove the dropped driver images
foreach ($f in 'dl8a87d76ca8.sys','dl8b9a9cbca8.sys','dlb7adadadd6.sys','dlbd9cdb68bc.sys','HWiNFO_x64_217.sys') {
    $p = "C:\Users\kian\AppData\Local\Temp\$f"
    if (Test-Path $p) { Remove-Item $p -Force -ErrorAction SilentlyContinue; L "file removed: $f" }
}

# 4. stale admin-channel command file
Remove-Item 'C:\Users\kian\Desktop\EAC\eac\admin-cmd.txt' -Force -ErrorAction SilentlyContinue
L "admin-cmd.txt cleared"

# 5. VERIFY EVERYTHING (the 12:43 lesson: deletion claims get verified)
$remain = @()
foreach ($t in 'HV-Verify2','EACAdmin','EACRun') { if (Test-Path "C:\Windows\System32\Tasks\$t") { $remain += $t } }
if ($remain) { L "STILL PRESENT (BAD): $($remain -join ', ')" } else { L "verified: all task files gone" }
$svcRemain = @()
foreach ($s in 'dl8a87d76ca8','dl8b9a9cbca8','dlb7adadadd6','dlbd9cdb68bc','HWiNFO_217','PreHvDriver') { if (Get-ItemProperty "HKLM:\SYSTEM\CurrentControlSet\Services\$s" -ErrorAction SilentlyContinue) { $svcRemain += $s } }
if ($svcRemain) { L "services STILL PRESENT (BAD): $($svcRemain -join ', ')" } else { L "verified: all dropped driver services gone" }
L "VBoxSup start (expect 3=demand): $((Get-ItemProperty 'HKLM:\SYSTEM\CurrentControlSet\Services\VBoxSup' -ErrorAction SilentlyContinue).Start)"
L "=== FIX DONE - reboot normally now. Stable for 10 minutes = loop broken. ==="
