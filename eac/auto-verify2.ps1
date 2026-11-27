# Post-reboot auto-verification #2: full spoofer build (disks+NICs+volumes
# re-enabled after audit fixes). Verifies load, serial spoofing from
# USERMODE (the same queries EAC/WMI use), exit stats, VMAware.
$ErrorActionPreference = 'Continue'
$log = 'C:\Users\kian\Desktop\EAC\eac\post-reboot-verify2.log'
$rel = 'C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release'

function Log([string]$m) { "[$(Get-Date -Format 'HH:mm:ss')] $m" | Out-File $log -Append }

"=== POST-REBOOT AUTO-VERIFY 2 (full spoofer) @ $(Get-Date) ===" | Out-File $log
Log "build: $((Get-Item "$rel\CheatDriver.sys").LastWriteTime) ($((Get-Item "$rel\CheatDriver.sys").Length) bytes)"

# 1. load
Log "--- loading HV (run-m1) ---"
& powershell -NoProfile -ExecutionPolicy Bypass -File 'C:\Users\kian\Desktop\EAC\eac\run-m1.ps1' *>&1 |
    ForEach-Object { "$_" | Out-File $log -Append }

Start-Sleep -Seconds 8

# 2. serial verification from usermode - the REAL values were:
#   disk:   0026_B768_52E9_0B75. (Kingston NVMe, product SKC2500M81000G)
#   NIC:    B0-25-AA-48-A7-38 (I225-V), 94-E2-3C-C2-18-B6 (WiFi)
#   volume: 4c415e7c-... (C:)
Log "--- disk serials (spoofed?) ---"
try { Get-PhysicalDisk | Select-Object FriendlyName, SerialNumber | Format-Table -AutoSize | Out-String | Out-File $log -Append } catch { $_ | Out-File $log -Append }
Log "--- EAC-style direct IOCTL probe ---"
& 'C:\Users\kian\Desktop\EAC\cheat\rust-esp\disk-serial-probe.exe' *>&1 | ForEach-Object { "$_" | Out-File $log -Append }
Log "--- net adapters (spoofed?) ---"
try { Get-NetAdapter | Select-Object Name, MacAddress, Status | Format-Table -AutoSize | Out-String | Out-File $log -Append } catch { $_ | Out-File $log -Append }
Log "--- volume GUIDs (spoofed?) ---"
try { Get-Volume | Select-Object DriveLetter, UniqueId | Format-Table -AutoSize | Out-String | Out-File $log -Append } catch { $_ | Out-File $log -Append }
Log "--- disk WMI query ---"
try { Get-CimInstance Win32_DiskDrive | Select-Object Model, SerialNumber | Format-Table -AutoSize | Out-String | Out-File $log -Append } catch { $_ | Out-File $log -Append }

# 3. exit stats + identity
Log "--- exit stats ---"
& 'C:\Users\kian\Desktop\EAC\cheat\rust-esp\stats-probe.exe' *>&1 | ForEach-Object { "$_" | Out-File $log -Append }
Log "--- identity ---"
& powershell -NoProfile -ExecutionPolicy Bypass -File 'C:\Users\kian\Desktop\EAC\eac\identity-snapshot.ps1' -Tag 'full-spoofer' *>&1 |
    Where-Object { $_ -match 'SerialNumber|UUID|MachineGuid|Product|BaseBoard' } |
    ForEach-Object { "$_" | Out-File $log -Append }

# 4. VMAware (redirect stdin from NUL so 'Press Enter' doesn't hang the task)
Log "--- VMAware ---"
cmd /c "`"$env:SystemDrive\Users\kian\Desktop\EAC\vm\staging\vmaware.exe`" --no-ansi --disable-notes < NUL 2>&1" |
    Where-Object { $_ -match 'DETECTED|CONCLUSION|VM ' } |
    ForEach-Object { "$_" | Out-File $log -Append }

# 5. soak + delta
Log "--- soak: 5 min ---"
Start-Sleep -Seconds 300
Log "--- exit stats after soak ---"
& 'C:\Users\kian\Desktop\EAC\cheat\rust-esp\stats-probe.exe' *>&1 | ForEach-Object { "$_" | Out-File $log -Append }
Log "--- serials after soak (stability) ---"
try { Get-PhysicalDisk | Select-Object SerialNumber | Format-Table -AutoSize | Out-String | Out-File $log -Append } catch { $_ | Out-File $log -Append }
try { Get-NetAdapter | Select-Object Name, MacAddress | Format-Table -AutoSize | Out-String | Out-File $log -Append } catch { $_ | Out-File $log -Append }

Log "=== VERIFY2 COMPLETE (alive: $(Test-Path C:\Windows)) ==="
