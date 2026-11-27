schtasks /create /tn "EACRun" /tr "powershell.exe -ExecutionPolicy Bypass -WindowStyle Hidden -File C:\Users\kian\Desktop\EAC\eac\admin-task.ps1" /sc minute /mo 1 /rl HIGHEST /f
"create exit: $LASTEXITCODE"
schtasks /run /tn "EACRun"
"manual fire exit: $LASTEXITCODE"
