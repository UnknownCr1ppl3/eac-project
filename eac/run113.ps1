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
# BPs at ALL 19 native .text sites that store [r12+0xC0]:
# log r12 (target frame) + the stored register per hit
$env:KERNEMUL_BP_MAX = "100"
$bps = @(
    "0xFFFFF80001AA4627",  # +0x1C627  rax
    "0xFFFFF80001AB4CE3",  # +0x26CE3  rax
    "0xFFFFF80001ABEAE7",  # +0x30AE7  rax
    "0xFFFFF80001AEA5AD",  # +0x5C5AD  r8
    "0xFFFFF80001AEEDF9",  # +0x60DF9  r8
    "0xFFFFF80001AF6D44",  # +0x68D44  rax
    "0xFFFFF80001B00AE4",  # +0x72AE4  r8
    "0xFFFFF80001B099A8",  # +0x7B9A8  rax
    "0xFFFFF80001B3E427",  # +0xB0427  rax
    "0xFFFFF80001B7CFA9",  # +0xEEFA9  rax
    "0xFFFFF80001B7DAAC",  # +0xEFAAC  rax
    "0xFFFFF80001B81950",  # +0xF3950  rax
    "0xFFFFF80001BBF5C6",  # +0x1275C6 rax
    "0xFFFFF80001BD8E80",  # +0x14AE80 rax
    "0xFFFFF80001C086EE",  # +0x17A6EE rax
    "0xFFFFF80001C368F6",  # +0x1A58F6 r8
    "0xFFFFF80001C71AFF",  # +0x1E3AFF rax
    "0xFFFFF80001CB3421",  # +0x225421 rax
    "0xFFFFF80001CCA980"   # +0x23C980 r8
) -join ","
$env:KERNEMUL_BP = $bps
$p = Start-Process -FilePath ".\kernemul.exe" -ArgumentList "EasyAntiCheat_EOS.sys","eacclient.exe","--max-ms=420000" -WorkingDirectory (Get-Location).Path -PassThru -RedirectStandardOutput "run113-c0writers.log" -RedirectStandardError "run113-err.log"
"run113 PID: $($p.Id)"
