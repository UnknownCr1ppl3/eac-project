# Load test: full spoofer-enabled load with crash-dump diagnosability ON.
# EAC is not running, so a dump is harmless during the test window; it gets
# disabled again before any game session.
$ErrorActionPreference = 'Continue'

Set-ItemProperty -Path 'HKLM:\SYSTEM\CurrentControlSet\Control\CrashControl' -Name CrashDumpEnabled -Value 2 -Type DWord
"crash dumps ON for the test window"

& powershell -NoProfile -ExecutionPolicy Bypass -File C:\Users\kian\Desktop\EAC\eac\run-m1.ps1
