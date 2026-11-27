Get-Process -Name cdb -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 1
Set-Location C:\Users\kian\Desktop\EAC\eac
& 'C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\cdb.exe' -z 'C:\Windows\MEMORY.DMP' -y 'srv*C:\Users\kian\AppData\Local\Temp\sym*https://msdl.microsoft.com/download/symbols;C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release' -c '!analyze -v; q' *> C:\Users\kian\Desktop\EAC\eac\dump-analyze.txt
