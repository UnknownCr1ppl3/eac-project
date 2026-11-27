$log = 'C:\Users\kian\Desktop\EAC\cheat\rust-esp\esp-attach2.log'
$p = Start-Process 'C:\Users\kian\Desktop\EAC\cheat\rust-esp\RustEsp.exe' -WorkingDirectory 'C:\Users\kian\Desktop\EAC\cheat\rust-esp' -RedirectStandardOutput $log -PassThru -WindowStyle Hidden
Start-Sleep -Seconds 40
if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force; 'killed (waiting for game - expected)' } else { "exited: $($p.ExitCode)" }
Get-Content $log
