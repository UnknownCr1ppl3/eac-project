$vsToolsetDir = "C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Microsoft\VC\v180\Platforms"
foreach ($plat in @("x64","Win32")) {
    $dst = "$vsToolsetDir\$plat\PlatformToolsets\WindowsKernelModeDriver10.0"
    New-Item -ItemType Directory -Force -Path $dst | Out-Null
    Copy-Item "C:\Users\kian\Desktop\EAC\refs\CheatDriver\toolset-props-template.xml" "$dst\Toolset.props" -Force
    Copy-Item "C:\Users\kian\Desktop\EAC\refs\CheatDriver\toolset-targets-template.xml" "$dst\Toolset.targets" -Force
    "updated: $dst"
}
# The WDK 26100 ships MSBuild task DLLs only for VS2022 (17.0); VS2026 is
# 18.0. The task surface is version-agnostic, so alias the DLLs.
$bin = "C:\Program Files (x86)\Windows Kits\10\build\10.0.26100.0\bin"
foreach ($dll in @("Microsoft.DriverKit.Build.Tasks.17.0.dll", "Microsoft.DriverKit.Build.Tasks.PackageVerifier.17.0.dll")) {
    $src = Join-Path $bin $dll
    $dst = Join-Path $bin ($dll -replace "17\.0", "18.0")
    if ((Test-Path $src) -and !(Test-Path $dst)) {
        Copy-Item $src $dst -Force
        "aliased: $dst"
    }
}
