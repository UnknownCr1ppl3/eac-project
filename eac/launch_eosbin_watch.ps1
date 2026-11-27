$log = "C:\Users\kian\Desktop\EAC\eac\eosbin\watcher-launch.log"
$py = "C:\Users\kian\AppData\Local\Programs\Python\Python315\python.exe"
$script = "C:\Users\kian\Desktop\EAC\eac\eosbin_watch.py"
$p = Start-Process -FilePath $py -ArgumentList $script -WindowStyle Hidden -PassThru -RedirectStandardOutput "C:\Users\kian\Desktop\EAC\eac\eosbin\watch.out.txt" -RedirectStandardError "C:\Users\kian\Desktop\EAC\eac\eosbin\watch.err.txt"
"launched watcher pid=$($p.Id)" | Add-Content $log
Start-Sleep -Seconds 3
if ($p.HasExited) { "watcher DIED: $(Get-Content 'C:\Users\kian\Desktop\EAC\eac\eosbin\watch.err.txt' -Raw)" | Add-Content $log } else { "watcher alive" | Add-Content $log }
