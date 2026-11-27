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
$env:KERNEMUL_EAC_PAYLOAD = "C:\Users\kian\Desktop\EAC\eac\EasyAntiCheat_EOS_RUST_LIVE.sys"
# BP at eos's dispatcher check (0x2382CCD: cmp rbx, 0x51d6d347c5935624):
# the PASSING operand values + the ctx frame
$env:KERNEMUL_BP_MAX = "60"
$env:KERNEMUL_BP = "0xFFFFF80003E10CCD:12:0x200"
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "eos.sys","eacclient.exe","--max-ms=600000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run130-eoscheck2.log" -RedirectStandardError "run130-err.log"
"run129 PID: $($p.Id)"

