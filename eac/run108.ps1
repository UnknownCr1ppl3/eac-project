Set-Location "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release"
Get-Process kernemul -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 2
Remove-Item Env:KERNEMUL_* -ErrorAction SilentlyContinue
$env:KERNEMUL_EAC_GAME = "1"
$env:KERNEMUL_AUTO_SYMLINK = "1"
$env:KERNEMUL_EAC_SERVICE_PROC = "1"
$env:KERNEMUL_MODULES = "C:\Users\kian\Desktop\EAC\eac\real_modules.txt"
$env:KERNEMUL_MODULES_REAL = "1"
$env:KERNEMUL_EAC_OBJECTS = "1"
# Nov-6 build: the service emulation's ORIGINAL protocol (gate stub RVA 0x3820B9 default, +0xF0 slot)
$env:KERNEMUL_EAC_SERVICE = "1"
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "EasyAntiCheat_EOS_nov6.sys","eacclient.exe","--max-ms=420000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run108-nov6.log" -RedirectStandardError "run108-err.log"
"run108 PID: $($p.Id)"
