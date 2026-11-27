$manifests = @(
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\CheatDriver\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\PreHvDriver\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\SKLib\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\SKLib\SKLib-v\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\TestDll\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\TestLoader\vcpkg.json"
)
foreach ($m in $manifests) {
    if (Test-Path $m) {
        $raw = Get-Content $m -Raw
        $new = $raw -replace ', "version>=": "3\.2\.1"', ''
        if ($new -notmatch '"overrides"') {
            $new = $new -replace '"builtin-baseline"', '"overrides": [{ "name": "zydis", "version": "3.2.1" }],`r`n  "builtin-baseline"'
        }
        Set-Content $m $new
        "patched: $m"
    }
}
Set-Location "C:\Users\kian\Desktop\EAC\refs\CheatDriver"
$env:VCPKG_ROOT = "C:\dev\vcpkg"
Get-ChildItem . -Recurse -Directory -Filter "vcpkg_installed" -ErrorAction SilentlyContinue | ForEach-Object { Remove-Item $_.FullName -Recurse -Force }
& "C:\dev\vcpkg\vcpkg.exe" install --triplet x64-windows-static 2>&1 | Select-Object -Last 3
$st = "vcpkg_installed\x64-windows-static\include\Zydis\SharedTypes.h"
if (Test-Path $st) {
    $hits = Select-String -Path $st -Pattern "ADDRESS_WIDTH_64" | Select-Object -First 1
    if ($hits) { "SUCCESS: zydis 3.x installed, ADDRESS_WIDTH_64 present" } else { "still missing ADDRESS_WIDTH_64" }
}
