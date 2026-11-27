# Post-reboot auto-verification: loads the new build (TRUE-MSR controls,
# no forced CR3 interception), then measures the r28 drop + VMAware verdict.
# Runs as SYSTEM from a boot task; everything lands in post-reboot-verify.log.
$ErrorActionPreference = 'Continue'
$log = 'C:\Users\kian\Desktop\EAC\eac\post-reboot-verify.log'
$rel = 'C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release'

function Log([string]$m) { "[$(Get-Date -Format 'HH:mm:ss')] $m" | Out-File $log -Append }

"=== POST-REBOOT AUTO-VERIFY @ $(Get-Date) ===" | Out-File $log
Log "build: $((Get-Item "$rel\CheatDriver.sys").LastWriteTime) ($((Get-Item "$rel\CheatDriver.sys").Length) bytes)"
Log "boot: $((Get-CimInstance Win32_OperatingSystem).LastBootUpTime)"

# 1. load the HV (run-m1 handles EneIo cleanup, TestLoader, breadcrumbs)
Log "--- loading HV (run-m1) ---"
& powershell -NoProfile -ExecutionPolicy Bypass -File 'C:\Users\kian\Desktop\EAC\eac\run-m1.ps1' *>&1 |
    ForEach-Object { "$_" | Out-File $log -Append }

Start-Sleep -Seconds 5

# 2. exit stats right after load (baseline for the soak delta)
Log "--- exit stats (t0) ---"
& "$env:SystemDrive\Users\kian\Desktop\EAC\cheat\rust-esp\stats-probe.exe" *>&1 |
    ForEach-Object { "$_" | Out-File $log -Append }

# 3. CPUID latency probe: must stay ~native? NO - CPUID exits
#    unconditionally in VMX non-root (SDM 25.1.2). ~1600 expected. This
#    probe documents the number for the record.
Log "--- cpuid latency ---"
& "$env:SystemDrive\Users\kian\Desktop\EAC\cheat\rust-esp\cpuid-latency-probe.exe" *>&1 |
    ForEach-Object { "$_" | Out-File $log -Append }

# 4. VMAware: expect 'Running on bare metal' (TIMER 45 pts is the floor
#    for any Intel VT-x hypervisor - CPUID interception is architectural)
Log "--- VMAware ---"
& 'C:\Users\kian\Desktop\EAC\vm\staging\vmaware.exe' --no-ansi --disable-notes 2>&1 |
    Where-Object { $_ -match 'DETECTED|CONCLUSION|VM ' } |
    ForEach-Object { "$_" | Out-File $log -Append }

# 5. identity
Log "--- identity ---"
& powershell -NoProfile -ExecutionPolicy Bypass -File 'C:\Users\kian\Desktop\EAC\eac\identity-snapshot.ps1' -Tag 'post-reboot' *>&1 |
    ForEach-Object { "$_" | Out-File $log -Append }

# 6. 4-minute stability soak, then the delta (r28 must be ~0 per minute)
Log "--- soak: 4 min ---"
Start-Sleep -Seconds 240
Log "--- exit stats (t1, after soak) ---"
& "$env:SystemDrive\Users\kian\Desktop\EAC\cheat\rust-esp\stats-probe.exe" *>&1 |
    ForEach-Object { "$_" | Out-File $log -Append }

Log "=== AUTO-VERIFY COMPLETE (machine still alive: $(Test-Path C:\Windows)) ==="
