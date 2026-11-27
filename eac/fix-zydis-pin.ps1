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
        $new = $raw -replace '"name": "zydis", "version>=": "3\.2\.1", "version<": "4\.0\.0"', '"name": "zydis", "version>=": "3.2.1"'
        if ($new -ne $raw) { Set-Content $m $new; "patched: $m" }
    }
}
Set-Location "C:\Users\kian\Desktop\EAC\refs\CheatDriver"
$env:VCPKG_ROOT = "C:\dev\vcpkg"
& "C:\dev\vcpkg\vcpkg.exe" install --triplet x64-windows-static 2>&1 | Select-Object -Last 4
$zy = "vcpkg_installed\x64-windows-static\x64-windows-static\include\Zydis\Zydis.h"
if (Test-Path $zy) {
    $ver = (Select-String -Path $zy -Pattern "#define ZYDIS_VERSION \(" | Select-Object -First 1).Line
    "installed zydis: $ver"
}
