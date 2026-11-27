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
$env:KERNEMUL_EAC_SERVICE = "1"
$env:KERNEMUL_EAC_SERVICE_RVA = "0x46C61C"
$env:KERNEMUL_EAC_PAYLOAD = "C:\Users\kian\Desktop\EAC\eac\EasyAntiCheat_EOS_RUST_LIVE.sys"
# watch the battery frame's input slots: +0x58 (hash input), +0x1B0 (r14), +0x100
$env:KERNEMUL_WWATCH = "0xFFFFF8000474BAD8-0xFFFFF8000474BAE0:400;0xFFFFF8000474BAC30-0xFFFFF8000474BAC38:400;0xFFFFF8000474BAB80-0xFFFFF8000474BAB88:400"
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "EasyAntiCheat_EOS.sys","eacclient.exe","--max-ms=420000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run105-wwatch.log" -RedirectStandardError "run105-err.log"
"run104 PID: $($p.Id)"

