param([string]$ExeName = 'dwmsvc.exe')
$log = 'C:\Users\kian\Desktop\EAC\cheat\rust-esp\esp-live.log'
Remove-Item $log -ErrorAction SilentlyContinue
$wd = 'C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release'
$p = Start-Process "C:\Users\kian\Desktop\EAC\cheat\rust-esp\$ExeName" -WorkingDirectory $wd -RedirectStandardOutput $log -PassThru -WindowStyle Hidden
"ESP PID: $($p.Id)"
$deadline = (Get-Date).AddSeconds(120)
while ((Get-Date) -lt $deadline -and -not $p.HasExited) {
    Start-Sleep -Seconds 5
    if (Test-Path $log) {
        $c = Get-Content $log -Raw -ErrorAction SilentlyContinue
        if ($c -match 'waiting for RustClient|identity map|\[-\]') { break }
    }
}
if ($p.HasExited) { "ESP exited early: $($p.ExitCode)" } else { "ESP alive and waiting for the game" }
Get-Content $log -ErrorAction SilentlyContinue

