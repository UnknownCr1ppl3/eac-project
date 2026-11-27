$roots = "C:\Users\kian\Desktop\EAC\refs\CheatDriver\SKLib\SKLib-v", "C:\Users\kian\Desktop\EAC\refs\CheatDriver\SKLib\SKLib"
$found = @()
foreach ($r in $roots) {
    $files = Get-ChildItem $r -Recurse -Include *.h, *.hpp, *.cpp, *.asm
    foreach ($file in $files) {
        $h1 = Select-String -Path $file.FullName -Pattern "_USERMODE_LOGS|namespace logging|LOG_FILE_PATH" -Encoding Unicode -ErrorAction SilentlyContinue
        $h2 = Select-String -Path $file.FullName -Pattern "_USERMODE_LOGS|namespace logging|LOG_FILE_PATH" -ErrorAction SilentlyContinue
        $found += $h1
        $found += $h2
    }
}
$found | Select-Object -First 12 | ForEach-Object {
    "$($_.Filename):$($_.LineNumber): $($_.Line.Trim().Substring(0, [Math]::Min(110, $_.Line.Trim().Length)))"
}
