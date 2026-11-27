$manifests = @(
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\CheatDriver\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\PreHvDriver\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\SKLib\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\SKLib\SKLib-v\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\TestDll\vcpkg.json",
    "C:\Users\kian\Desktop\EAC\refs\CheatDriver\TestLoader\vcpkg.json"
)
$nl = [char]13 + [char]10
foreach ($m in $manifests) {
    if (Test-Path $m) {
        $raw = [System.IO.File]::ReadAllText($m)
        $raw = $raw.Replace(', "version>=": "3.2.1"', '')
        $raw = $raw.Replace('"overrides": [{ "name": "zydis", "version": "3.2.1" }],`r`n  "builtin-baseline"', '"builtin-baseline"')
        if ($raw -notmatch '"overrides"') {
            $raw = $raw.Replace('  "builtin-baseline"', '  "overrides": [' + $nl + '    { "name": "zydis", "version": "3.2.1" }' + $nl + '  ],' + $nl + '  "builtin-baseline"')
        }
        [System.IO.File]::WriteAllText($m, $raw)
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
} else { "SharedTypes.h not found at root install" }
