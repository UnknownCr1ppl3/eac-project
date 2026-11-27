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
# BP at eos's dispatcher operand check (0x1981D84: cmp r13, K):
# r13 = the PASSING operand values (base 0xFFFFF80001A8E000 + 0x1981D84)
$env:KERNEMUL_BP_MAX = "80"
$env:KERNEMUL_BP = "0xFFFFF8000340FD84:12:0x200"
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "eos.sys","eacclient.exe","--max-ms=600000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run131-eosoperand.log" -RedirectStandardError "run131-err.log"
"run131 PID: $($p.Id)"
