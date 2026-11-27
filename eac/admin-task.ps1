# runs elevated via the EACAdmin scheduled task: executes the command text
# from admin-cmd.txt once, guards against overlapping 30s re-fires
$cmdFile = 'C:\Users\kian\Desktop\EAC\eac\admin-cmd.txt'
$outFile = 'C:\Users\kian\Desktop\EAC\eac\admin-out.txt'

if (Test-Path $outFile) {
    $prev = Get-Content $outFile -Raw -ErrorAction SilentlyContinue
    if ($prev -and $prev -notmatch '__DONE__') { exit 0 }   # instance still running
}
if (!(Test-Path $cmdFile)) { exit 0 }

$cmd = Get-Content $cmdFile -Raw
Remove-Item $cmdFile -Force -ErrorAction SilentlyContinue
"__RUNNING__" | Out-File $outFile -Encoding utf8
Invoke-Expression $cmd *>&1 | Out-File $outFile -Encoding utf8 -Append
"__DONE__" | Add-Content $outFile
