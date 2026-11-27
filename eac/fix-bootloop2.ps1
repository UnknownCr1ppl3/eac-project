# fix-bootloop2.ps1 - ELEVATED - 2026-11-27
# Round 2: the Task Scheduler service does not respond in Safe Mode, so
# schtasks/COM deletions silently failed and the task files survived.
# This removes the tasks directly from the scheduler's registry cache
# and the task store folder - both writable with plain admin rights,
# with or without the service running.

$ErrorActionPreference = 'Continue'
$log = 'C:\Users\kian\Desktop\EAC\eac\fix-bootloop.log'
function L([string]$m) { "[$(Get-Date -Format 'HH:mm:ss')] $m" | Out-File $log -Append -Encoding utf8 }

L "--- ROUND 2: direct task-store removal ---"
L "Schedule service state: $((Get-Service Schedule -ErrorAction SilentlyContinue).Status)"

$tasks = 'HV-Verify2','EACAdmin','EACRun','TempSpooferRestore'
foreach ($t in $tasks) {
    $treeKey = "HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Schedule\TaskCache\Tree\$t"
    $file = "C:\Windows\System32\Tasks\$t"
    $id = $null
    if (Test-Path $treeKey) { $id = (Get-ItemProperty $treeKey -ErrorAction SilentlyContinue).Id }

    # clean path first - works if the scheduler service wakes up
    $out = (schtasks /Delete /TN $t /F 2>&1 | Out-String).Trim()
    if ($out) { L "schtasks $t : $out" }

    if (Test-Path $treeKey) {
        Remove-Item $treeKey -Recurse -Force -ErrorAction SilentlyContinue
        L "removed TaskCache Tree key: $t"
    }
    if ($id) {
        $tasksKey = "HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Schedule\TaskCache\Tasks\$id"
        if (Test-Path $tasksKey) {
            Remove-Item $tasksKey -Recurse -Force -ErrorAction SilentlyContinue
            L "removed TaskCache Tasks key: {$id} for $t"
        }
    }
    if (Test-Path $file) {
        Remove-Item $file -Force -ErrorAction SilentlyContinue
        L "removed task file: $t"
    }
}

# VERIFY - existence of either the cache key or the file counts as present
$bad = @()
foreach ($t in $tasks) {
    $treeKey = "HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\Schedule\TaskCache\Tree\$t"
    $file = "C:\Windows\System32\Tasks\$t"
    if ((Test-Path $treeKey) -or (Test-Path $file)) { $bad += $t }
}
if ($bad) { L "STILL PRESENT (BAD): $($bad -join ', ')" } else { L "verified: every task file and cache key is gone" }
L "--- ROUND 2 DONE - reboot normally to test ---"
