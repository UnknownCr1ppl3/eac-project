# LAUNCH-READY: run this when you're back, FROM AN ELEVATED TERMINAL
# (right-click PowerShell -> Run as administrator, then run this script).
# The current harness session lost elevation (the opencode server
# restarted non-elevated after the boot loop), so the VM/VBoxSup work is
# also blocked until then - one UAC click fixes both.
$ErrorActionPreference = 'Continue'
$rel = 'C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release'
$log = 'C:\Users\kian\Desktop\EAC\eac\launch-when-back.log'

"=== LAUNCH-WHEN-BACK @ $(Get-Date) ===" | Out-File $log
function Log([string]$m) { $m | Out-File $log -Append; Write-Host $m }

Log "build: $((Get-Item "$rel\CheatDriver.sys").LastWriteTime) ($((Get-Item "$rel\CheatDriver.sys").Length) bytes)"
Log "dumps: $((Get-ItemProperty 'HKLM:\SYSTEM\CurrentControlSet\Control\CrashControl').CrashDumpEnabled) (2=full)"
Set-ItemProperty -Path 'HKLM:\SYSTEM\CurrentControlSet\Control\CrashControl' -Name CrashDumpEnabled -Value 2 -Type DWord

# 1. the controlled load (TestLoader + breadcrumbs + watchdog)
Log "--- loading (run-m1) ---"
& powershell -NoProfile -ExecutionPolicy Bypass -File 'C:\Users\kian\Desktop\EAC\eac\run-m1.ps1' *>&1 |
    ForEach-Object { "$_" | Out-File $log -Append }

Start-Sleep -Seconds 5
if (-not (& 'C:\Users\kian\Desktop\EAC\cheat\rust-esp\stats-probe.exe' 2>&1 | Select-String 'hypervisor running')) {
    Log "[-] LOAD FAILED - check the log above"
    return
}
Log "[+] HV LIVE"

# 2. verification battery (VMAware 2.8.2 - the newer probe set)
Log "--- identity ---"
& powershell -NoProfile -ExecutionPolicy Bypass -File 'C:\Users\kian\Desktop\EAC\eac\identity-snapshot.ps1' -Tag 'launch' *>&1 |
    Where-Object { $_ -match 'SerialNumber|UUID|MachineGuid' } | ForEach-Object { Log "$_" }
Log "--- VMAware 2.8.2 (target: 1/83 TIMER-only, 'bare metal') ---"
cmd /c "`"C:\Users\kian\Desktop\EAC\vm\vmaware-src\VMAware-main\build282\vmaware.exe`" --no-ansi --disable-notes < NUL 2>&1" |
    Where-Object { $_ -match 'DETECTED|CONCLUSION|VM ' } | ForEach-Object { Log "$_" }
Log "--- VMAware 2.8.1 (the shipping-binary reference) ---"
cmd /c "`"C:\Users\kian\Desktop\EAC\vm\staging\vmaware.exe`" --no-ansi --disable-notes < NUL 2>&1" |
    Where-Object { $_ -match 'DETECTED|CONCLUSION|VM ' } | ForEach-Object { Log "$_" }

# 3. next steps for the user
Log ""
Log "================================================================"
Log " HV IS LIVE. To capture EAC's probes:"
Log "   1. Run: C:\Users\kian\Desktop\EAC\cheat\rust-esp\eac-probe-monitor.exe"
Log "   2. Launch Rust normally (the monitor waits for the EAC driver,"
Log "      arms the capture, then prints everything EAC asks)"
Log "   3. Play a few minutes, then read the monitor's aggregate table"
Log " NO ESP/game injection yet - capture first, then decide."
Log "================================================================"
