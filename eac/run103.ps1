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
# battery pass form: [r12+0x58] = (0xdd9fc55f99cd6b8d * K^-1) ^ K, K=0x29292c6d14776913
$env:KERNEMUL_EAC_SLOT = "0x1544991:0x58:0x08C8B169634365CC"
# full-block capture for the battery (0x400 bytes per block)
$env:KERNEMUL_TEXT_TRACE = "EasyAntiCheat_EOS.sys:0x38C000:0x2C95000:1"
$env:KERNEMUL_TEXT_BYTES = "0x400"
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "EasyAntiCheat_EOS.sys","eacclient.exe","--max-ms=420000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run103-slotforce.log" -RedirectStandardError "run103-err.log"
"run102 PID: $($p.Id)"

