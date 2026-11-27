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
$env:KERNEMUL_BP_MAX = "500"
# dump the full VM ctx frame at the resolver stub (reg 12 = r12, 0x200 bytes)
$env:KERNEMUL_BP = "0xFFFFF80001C37D99:12:0x200"
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "EasyAntiCheat_EOS.sys","eacclient.exe","--max-ms=420000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run97-ctxdump.log" -RedirectStandardError "run97-err.log"
"run97 PID: $($p.Id)"
