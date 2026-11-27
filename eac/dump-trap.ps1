Get-Process -Name cdb -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 1

# re-register the elevated minute task (broken by the reboot)
schtasks /create /tn "EACRun" /tr "powershell.exe -ExecutionPolicy Bypass -WindowStyle Hidden -File C:\Users\kian\Desktop\EAC\eac\admin-task.ps1" /sc minute /mo 1 /rl HIGHEST /f | Out-Null
schtasks /run /tn EACRun | Out-Null
"task re-registered"

Set-Location C:\Users\kian\Desktop\EAC\eac
& 'C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\cdb.exe' -z 'C:\Windows\MEMORY.DMP' -y 'srv*C:\Users\kian\AppData\Local\Temp\sym*https://msdl.microsoft.com/download/symbols;C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release' -c '.trap ffffe70e2c6541a8; r; kv 25; !pool ffffad80515e3001; q' *> C:\Users\kian\Desktop\EAC\eac\dump-trap.txt
