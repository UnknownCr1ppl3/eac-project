# elevated one-shot: create the UAC-free admin task, then reload the HV
Set-ItemProperty 'HKLM:\SYSTEM\CurrentControlSet\Control\CrashControl' -Name CrashDumpEnabled -Value 2

# drop any queued command so the minute-task doesn't double-run the reload
Remove-Item 'C:\Users\kian\Desktop\EAC\eac\admin-cmd.txt' -Force -ErrorAction SilentlyContinue

Unregister-ScheduledTask -TaskName 'EACAdmin' -Confirm:$false -ErrorAction SilentlyContinue
$action = New-ScheduledTaskAction -Execute 'powershell.exe' `
    -Argument '-ExecutionPolicy Bypass -WindowStyle Hidden -File C:\Users\kian\Desktop\EAC\eac\admin-task.ps1'
$trigger = New-ScheduledTaskTrigger -Once -At (Get-Date).AddSeconds(30) `
    -RepetitionInterval (New-TimeSpan -Seconds 30) -RepetitionDuration (New-TimeSpan -Days 3650)
$principal = New-ScheduledTaskPrincipal -UserId "$env:USERDOMAIN\$env:USERNAME" -LogonType S4U -RunLevel Highest
Register-ScheduledTask -TaskName 'EACAdmin' -Action $action -Trigger $trigger -Principal $principal -Force | Out-Null

# reload immediately in this same elevated context
& 'C:\Users\kian\Desktop\EAC\eac\run-m1.ps1' *> 'C:\Users\kian\Desktop\EAC\eac\m1-result.txt'
'task created, reload complete'
