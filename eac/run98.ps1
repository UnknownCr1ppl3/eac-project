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
$env:KERNEMUL_BP_MAX = "40"
# BP1: native resolver entry 0x1A9DDC (r12=frame, dump 0x280 covers +0x50/+0x58/+0x190/+0x1A0)
# BP2: 0x1A9E08 (after rsi=[r12+0x50] and r9=[r12+0x58] loads) - dump the TABLE at r9 (0x1000 = 32 entries x 0x128)
$env:KERNEMUL_BP = "0xFFFFF80001C37DDC:12:0x280,0xFFFFF80001C37E08:9:0x1000"
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "EasyAntiCheat_EOS.sys","eacclient.exe","--max-ms=420000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run98-resolver-native.log" -RedirectStandardError "run98-err.log"
"run98 PID: $($p.Id)"
