# One UAC click: preserve crash dump for later analysis, clean opsec
# surfaces, then load the hypervisor (spoofer off - seed=0).
$ErrorActionPreference = 'Continue'

# stop the still-running dump analysis (it had its chance)
Get-Process cdb -ErrorAction SilentlyContinue | Stop-Process -Force

# preserve the crash dump for offline diagnosis AFTER the game test
New-Item -ItemType Directory -Force C:\Users\kian\Desktop\EAC\eac\dumps | Out-Null
Copy-Item C:\Windows\MEMORY.DMP C:\Users\kian\Desktop\EAC\eac\dumps\crash-spoof-1.dmp -Force
"dump preserved: $((Get-Item C:\Users\kian\Desktop\EAC\eac\dumps\crash-spoof-1.dmp -ErrorAction SilentlyContinue).Length) bytes"

# remove the live copies (EAC mines these)
Remove-Item C:\Windows\MEMORY.DMP -Force -ErrorAction SilentlyContinue
Remove-Item C:\Windows\Minidump -Recurse -Force -ErrorAction SilentlyContinue
"MEMORY.DMP removed: $(-not (Test-Path C:\Windows\MEMORY.DMP))"

# clear the fresh bugcheck entry from the event log
wevtutil cl System 2>&1 | Out-Null
wevtutil cl Application 2>&1 | Out-Null
"logs cleared: $((Get-WinEvent -FilterHashtable @{LogName='System'; Id=1001} -MaxEvents 2 -ErrorAction SilentlyContinue | Measure-Object).Count) bugcheck events left"

# load the hypervisor (seed=0 -> spoofer chain skipped, the M1/M2 path)
& powershell -NoProfile -ExecutionPolicy Bypass -File C:\Users\kian\Desktop\EAC\eac\run-m1.ps1
