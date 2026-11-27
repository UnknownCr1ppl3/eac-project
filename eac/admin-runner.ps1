# Persistent elevated command runner: polls admin-cmd.txt, executes each
# command as admin, logs everything to admin-out.txt with timestamps and
# DONE markers. Started once via UAC; runs until reboot. Replaces the
# flaky scheduled-task channel entirely.
$queue = "C:\Users\kian\Desktop\EAC\eac\admin-cmd.txt"
$out = "C:\Users\kian\Desktop\EAC\eac\admin-out.txt"
$hb = "C:\Users\kian\Desktop\EAC\eac\admin-heartbeat.txt"

"[$(Get-Date -Format 'HH:mm:ss')] admin runner started (PID $PID)" | Out-File $out -Encoding utf8
$lastHb = Get-Date

while ($true) {
    try {
        if (Test-Path $queue) {
            $cmd = Get-Content $queue -Raw
            Remove-Item $queue -Force -ErrorAction SilentlyContinue
            $stamp = Get-Date -Format 'HH:mm:ss.fff'
            "[$stamp] === RUN ===`n$cmd" | Add-Content $out -Encoding utf8
            $sw = [System.Diagnostics.Stopwatch]::StartNew()
            try {
                Invoke-Expression $cmd *>&1 | Add-Content $out -Encoding utf8
            } catch {
                "[$stamp] ERROR: $($_.Exception.Message)" | Add-Content $out -Encoding utf8
            }
            "[$(Get-Date -Format 'HH:mm:ss.fff')] === DONE ($([int]$sw.ElapsedMilliseconds)ms) ===" | Add-Content $out -Encoding utf8
        }
        if (((Get-Date) - $lastHb).TotalSeconds -ge 10) {
            Set-Content $hb -Value (Get-Date -Format 'yyyy-MM-dd HH:mm:ss') -NoNewline
            $lastHb = Get-Date
        }
    } catch { }
    Start-Sleep -Milliseconds 400
}
