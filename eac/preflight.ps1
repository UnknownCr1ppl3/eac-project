# Pre-flight: clean opsec + load the full-spoofer HV + verify identity.
# One UAC prompt. Output goes to preflight.txt so nothing is lost.
$ErrorActionPreference = 'Continue'
$out = "C:\Users\kian\Desktop\EAC\eac\preflight.txt"
"=== pre-flight @ $(Get-Date -Format 'HH:mm:ss') ===" | Out-File $out

# 1. opsec cleanup (logs, EAC state, artifacts)
& powershell -NoProfile -ExecutionPolicy Bypass -File C:\Users\kian\Desktop\EAC\eac\clean-opsec.ps1 *>&1 | Out-File $out -Append

# 2. load the HV with the full spoofer surface
"`n=== HV load ===" | Out-File $out -Append
& powershell -NoProfile -ExecutionPolicy Bypass -File C:\Users\kian\Desktop\EAC\eac\run-m1.ps1 *>&1 | Out-File $out -Append

"`n=== pre-flight done @ $(Get-Date -Format 'HH:mm:ss') ===" | Out-File $out -Append
Get-Content $out
