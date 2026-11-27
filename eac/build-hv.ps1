# Canonical HV build: solution + PDB-path strip (EAC checks dev-build PDB
# paths, and ours literally contained "CheatDriver"). SignMode=Off lives in
# build-all.rsp permanently (drivers are manual-mapped, signatures unused).
$ErrorActionPreference = 'Stop'
$vsdev = "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\VsDevCmd.bat"
$rel = "C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release"

$out = cmd /c "`"$vsdev`" -no_logo && msbuild @C:\Users\kian\Desktop\EAC\eac\build-all.rsp" 2>&1 | Out-String
$errs = ($out -split "`r?`n") | Select-String -Pattern "error C|error LNK|fatal error" | Select-Object -First 8
if ($errs) { $errs; throw "build failed" }

foreach ($f in @("$rel\CheatDriver.sys", "$rel\PreHvDriver.sys")) {
    if (Test-Path $f) {
        powershell -NoProfile -ExecutionPolicy Bypass -File "C:\Users\kian\Desktop\EAC\eac\strip-debug-dir.ps1" -Path $f
    } else { throw "missing output: $f" }
}

"=== build OK ==="
Get-Item "$rel\CheatDriver.sys", "$rel\PreHvDriver.sys" | Select-Object Name, LastWriteTime, Length | Format-Table -AutoSize
