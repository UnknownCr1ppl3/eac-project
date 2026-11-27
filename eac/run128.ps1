Set-Location "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release"
Get-Process kernemul -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 2
Remove-Item Env:KERNEMUL_* -ErrorAction SilentlyContinue
# eos.sys: THE PASSING ORACLE - full env + the whole-blob block trace
$env:KERNEMUL_EAC_GAME = "1"
$env:KERNEMUL_AUTO_SYMLINK = "1"
$env:KERNEMUL_EAC_SERVICE_PROC = "1"
$env:KERNEMUL_MODULES = "C:\Users\kian\Desktop\EAC\eac\real_modules.txt"
$env:KERNEMUL_MODULES_REAL = "1"
$env:KERNEMUL_EAC_OBJECTS = "1"
$env:KERNEMUL_EAC_SERVICE = "1"
$env:KERNEMUL_EAC_PAYLOAD = "C:\Users\kian\Desktop\EAC\eac\EasyAntiCheat_EOS_RUST_LIVE.sys"
$env:KERNEMUL_TEXT_TRACE = "eos.sys:0x362000:0x2AD6000:1"
$env:KERNEMUL_TEXT_BYTES = "0x1000"
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "eos.sys","eacclient.exe","--max-ms=600000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run128-eoscorpus.log" -RedirectStandardError "run128-err.log"
"run128 PID: $($p.Id)"
