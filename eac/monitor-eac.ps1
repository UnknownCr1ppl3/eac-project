# EAC live-test monitoring: watches for EAC service/driver events, Rust
# process lifecycle, and system stability. Writes a timestamped log.
param([string]$Tag = "eac-live")

$log = "C:\Users\kian\Desktop\EAC\eac\monitor-$Tag.log"
$stamp = { Get-Date -Format 'HH:mm:ss.fff' }
$out = { param($m) Add-Content $log "[$(& $stamp)] $m" }

Set-Content $log "[$(& $stamp)] === EAC LIVE TEST MONITORING STARTED ==="
"[$(& $stamp)] machine: i7-11800H, Win11 26100, HV loaded (full-fix build)"
"[$(& $stamp)] ESP: external, identity-map reads, zero game handles"

$seenEac = @{}
$seenRust = $false
$rustPhases = @{}
$lastCheck = Get-Date

for (;;) {
    $now = Get-Date

    # EAC processes (service, launcher, driver)
    $eac = Get-Process | Where-Object { $_.Name -match 'EasyAntiCheat' }
    foreach ($p in $eac) {
        if (-not $seenEac[$p.Id]) {
            $seenEac[$p.Id] = $true
            & $out "EAC PROCESS: $($p.ProcessName) pid=$($p.Id) started=$($p.StartTime.ToString('HH:mm:ss'))"
        }
    }
    foreach ($id in @($seenEac.Keys)) {
        if (-not (Get-Process -Id $id -ErrorAction SilentlyContinue)) {
            & $out "EAC PROCESS ENDED: pid=$id (was $($seenEac[$id]))"
            $seenEac.Remove($id)
        }
    }

    # EAC event log entries
    $eacEvents = Get-WinEvent -FilterHashtable @{LogName='Application'; StartTime=$lastCheck} -MaxEvents 20 -ErrorAction SilentlyContinue |
        Where-Object { $_.ProviderName -match 'EasyAntiCheat|EAC' }
    foreach ($e in $eacEvents) {
        & $out "EAC EVENT [lvl $($e.Level)] $($e.ProviderName): $($e.Message.Trim().Substring(0, [Math]::Min(200, $_.Message.Trim().Length)))"
    }
    $sysEvents = Get-WinEvent -FilterHashtable @{LogName='System'; StartTime=$lastCheck} -MaxEvents 20 -ErrorAction SilentlyContinue |
        Where-Object { $_.ProviderName -match 'EasyAntiCheat' -or $_.Id -eq 1001 }
    foreach ($e in $sysEvents) {
        if ($e.Id -eq 1001) {
            & $out "!!! BUGCHECK: $($e.Message.Trim().Substring(0, [Math]::Min(200, $e.Message.Trim().Length)))"
        } else {
            & $out "EAC SYS EVENT: $($e.Message.Trim().Substring(0, [Math]::Min(200, $e.Message.Trim().Length)))"
        }
    }
    $lastCheck = $now

    # Rust process lifecycle
    $rust = Get-Process -Name RustClient -ErrorAction SilentlyContinue
    if ($rust -and -not $seenRust) {
        $seenRust = $true
        & $out "RUST LAUNCHED: pid=$($rust[0].Id) started=$($rust[0].StartTime.ToString('HH:mm:ss'))"
    }
    if (-not $rust -and $seenRust) {
        $seenRust = $false
        & $out "RUST EXITED (clean or kicked - check ESP log + game)"
    }

    # ESP health
    $esp = Get-Process -Name RustEsp -ErrorAction SilentlyContinue
    if (-not $esp) {
        & $out "!!! ESP DIED - check for crash"
    }

    # TSC probe every 30s (timing drift check)
    if (($now - $script:lastProbe) -gt 30 -or -not $script:lastProbe) {
        $script:lastProbe = $now
        $probe = & "C:\Users\kian\Desktop\EAC\eac\tsc-probe.exe" 2>&1 | Select-Object -First 1
        & $out "TIMING: $probe"
    }

    Start-Sleep -Seconds 2
}
