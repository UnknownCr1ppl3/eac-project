# M1 load: EneIo -> PreHvDriver -> CheatDriver -> vmcall round-trip.
# Runs elevated. Launches TestLoader.exe with redirected stdio (pause gets
# fed blank lines from m1-stdin.txt), watches the log for the identity-map
# round-trip or any failure, then kills the expected busy-wait loop.
$ErrorActionPreference = 'Continue'
$wd  = 'C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release'
$log = "$env:TEMP\hv-m1-load.log"
$err = "$env:TEMP\hv-m1-load.err.log"
$in  = 'C:\Users\kian\Desktop\EAC\eac\m1-stdin.txt'

Set-Location $wd
Remove-Item $log, $err -ErrorAction SilentlyContinue

# clean leftovers from crashed runs: physmeme drops 16-char random-name
# driver services + images in TEMP; failed loads leave them behind
Get-CimInstance Win32_SystemDriver -ErrorAction SilentlyContinue | Where-Object {
    $_.Name -cmatch '^[0-9A-Za-z]{16}$' -and $_.PathName -match 'Temp'
} | ForEach-Object {
    "cleanup: service $($_.Name) ($($_.State))"
    if ($_.State -ne 'Stopped') { sc.exe stop $_.Name 2>&1 | Out-Null; Start-Sleep 1 }
    sc.exe delete $_.Name 2>&1 | Out-Null
}
Get-ChildItem $env:TEMP -File -ErrorAction SilentlyContinue |
    Where-Object { $_.Name -cmatch '^[0-9A-Za-z]{16}$' } |
    Remove-Item -Force -ErrorAction SilentlyContinue

$p = Start-Process -FilePath "$wd\TestLoader.exe" -WorkingDirectory $wd -PassThru `
    -RedirectStandardOutput $log -RedirectStandardError $err -RedirectStandardInput $in `
    -WindowStyle Hidden

"TestLoader PID: $($p.Id)"
$deadline = (Get-Date).AddSeconds(480)
while (-not $p.HasExited -and (Get-Date) -lt $deadline) {
    Start-Sleep -Seconds 3
    if (Test-Path $log) {
        $hit = Select-String -Path $log -Pattern 'Mapped identity|WOW|Could not|invalid|Failed' -ErrorAction SilentlyContinue
        if ($hit) { "signal at $(Get-Date -Format HH:mm:ss): $($hit[0].Line)"; break }
    }
}
Start-Sleep -Seconds 5   # let trailing lines flush
"===== loader log ====="
Get-Content $log -ErrorAction SilentlyContinue
"===== stderr ====="
Get-Content $err -ErrorAction SilentlyContinue
if (-not $p.HasExited) {
    Stop-Process -Id $p.Id -Force
    "TestLoader killed (expected: busy-waits for RustClient.exe)."
} else {
    "TestLoader exited on its own (exit code $($p.ExitCode))."
}
