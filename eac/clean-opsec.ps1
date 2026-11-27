# Opsec cleanup - run elevated, AFTER the game is closed, BEFORE the next launch.
#
# Why this exists (UC "Full Reversal of EAC" research, Nov 2026):
#   - EAC's service globs \*.dmp, runs dbgeng.dll over them and ships the
#     results through the WER channel ("If your crash dump is lying on
#     disk, it gets read and shipped").
#   - It mines the Windows event log via wevtapi for reboots, bugchecks,
#     WER reports and service-control events.
#   - ErrRpt_* state under HKLM\SOFTWARE\EasyAntiCheat_EOS binds crash
#     history to the hardware profile.
# The 0x101 crash saga left 9 bugcheck reboots + full memory dumps
# (CrashDumpEnabled=2) on this machine - that is ban-grade telemetry.

$ErrorActionPreference = 'Continue'

# ---- crash dumps ------------------------------------------------------
foreach ($p in @("$env:SystemRoot\MEMORY.DMP",
                 "$env:SystemRoot\Minidump",
                 "$env:SystemRoot\LiveKernelReports")) {
    if (Test-Path $p) {
        Remove-Item $p -Recurse -Force -ErrorAction SilentlyContinue
        "removed: $p"
    } else { "absent:  $p" }
}

# WER report archives/queues
foreach ($p in @("$env:ProgramData\Microsoft\Windows\WER\ReportArchive",
                 "$env:ProgramData\Microsoft\Windows\WER\ReportQueue",
                 "$env:ProgramData\Microsoft\Windows\WER\Temp")) {
    if (Test-Path $p) {
        Get-ChildItem $p -ErrorAction SilentlyContinue | Remove-Item -Recurse -Force -ErrorAction SilentlyContinue
        "cleared: $p"
    }
}

# kill future dumps: a bugcheck with a custom 0xE0E00001 code + a full
# dump shipped to Epic is instant detection. Small-dump-free machine.
foreach ($k in @('HKLM:\SYSTEM\CurrentControlSet\Control\CrashControl')) {
    Set-ItemProperty -Path $k -Name CrashDumpEnabled -Value 0 -Type DWord -ErrorAction SilentlyContinue
    Set-ItemProperty -Path $k -Name DedicatedDumpFile      -Value 0 -Type DWord -ErrorAction SilentlyContinue
    "CrashDumpEnabled=0"
}

# ---- event logs -------------------------------------------------------
# The System log holds the 9 bugcheck entries + Kernel-Power 41s.
# wevtutil cannot delete selectively; a full clear leaves a "log was
# cleared" marker, which is a far weaker signal than the bugchecks.
foreach ($log in @('System', 'Application')) {
    wevtutil cl $log 2>&1 | Out-Null
    "cleared event log: $log"
}
Get-WinEvent -ListLog *WER*,*ErrorReporting* -ErrorAction SilentlyContinue |
    ForEach-Object { wevtutil cl $_.LogName 2>&1 | Out-Null; "cleared event log: $($_.LogName)" }

# ---- EAC local state --------------------------------------------------
# ErrRpt_* session bindings + their attestation cache. Server-side
# records persist regardless; this resets the local profile so the next
# session starts clean (and the per-caller TPM hide makes re-attestation
# see "no TPM").
if (Test-Path 'HKLM:\SOFTWARE\EasyAntiCheat_EOS') {
    Remove-Item 'HKLM:\SOFTWARE\EasyAntiCheat_EOS' -Recurse -Force -ErrorAction SilentlyContinue
    "removed: HKLM\SOFTWARE\EasyAntiCheat_EOS (ErrRpt_* state)"
}
foreach ($p in @("$env:ProgramData\EasyAntiCheat", "$env:AppData\EasyAntiCheat")) {
    if (Test-Path $p) { Remove-Item $p -Recurse -Force -ErrorAction SilentlyContinue; "removed: $p" }
}

# ---- OS-level artifacts (pilott 3-traces.md) --------------------------
# Prefetch records driver/tool load history
Get-ChildItem "$env:SystemRoot\Prefetch" -Filter "*.pf" -ErrorAction SilentlyContinue |
    Where-Object { $_.Name -imatch 'EASYANTICHEAT|DWMSVC|TESTLOADER|PHYSMEME|ENE|CDBG' } |
    Remove-Item -Force -ErrorAction SilentlyContinue
"prefetch: cleaned matching .pf files"

# BAM/DAM execution history
Get-ChildItem "HKLM:\SYSTEM\CurrentControlSet\Services\bam\State\UserSettings" -ErrorAction SilentlyContinue |
    ForEach-Object { Get-Item $_.PSPath | Select-Object -ExpandProperty Property -ErrorAction SilentlyContinue } |
    Where-Object { $_ -imatch 'dwmsvc|TestLoader|EasyAntiCheat' } |
    ForEach-Object { Remove-ItemProperty -Path "HKLM:\SYSTEM\CurrentControlSet\Services\bam\State\UserSettings\$($_)" -Name $_ -ErrorAction SilentlyContinue }
"bam/dam: cleaned matching entries"

# UserAssist (ROT13-encoded execution counters) - nuke the whole key set
Remove-Item "HKCU:\SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer\UserAssist" -Recurse -Force -ErrorAction SilentlyContinue
"userassist: removed"

# jump lists
Get-ChildItem "$env:AppData\Microsoft\Windows\Recent\AutomaticDestinations" -ErrorAction SilentlyContinue |
    Remove-Item -Force -ErrorAction SilentlyContinue
"jump lists: cleaned"

# DNS cache + ARP
ipconfig /flushdns 2>&1 | Out-Null
arp -d * 2>&1 | Out-Null
"network caches flushed"

# note (manual steps if going full-clean per pilott): Amcache.hve and SRUDB.dat
# require offline edits; event log already cleared above; ShimCache volatile
# entries clear on reboot.

"done - reboot or continue; load HV (run-m1), then launch the game"
