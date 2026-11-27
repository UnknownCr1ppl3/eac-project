# Runs INSIDE the guest VM (C:\test). Loads the hypervisor exactly like
# the host flow: TestLoader with stdin fed from m1-stdin.txt, output to
# C:\test\hv-load.log. The stage breadcrumbs from the kernel/watchdog
# land in the same log.
$ErrorActionPreference = 'Continue'
Set-Location C:\test
"=== vm load test @ $(Get-Date -Format 'HH:mm:ss') ===" | Out-File C:\test\hv-load.log

# feed the pause prompts + capture output
$psi = New-Object System.Diagnostics.ProcessStartInfo
$psi.FileName = "C:\test\TestLoader.exe"
$psi.WorkingDirectory = "C:\test"
$psi.UseShellExecute = $false
$psi.RedirectStandardInput = $true
$psi.RedirectStandardOutput = $true
$psi.RedirectStandardError = $true
$psi.CreateNoWindow = $true
$p = [System.Diagnostics.Process]::Start($psi)
# drain output async
$p.OutputDataReceived | ForEach-Object { $_ | Add-Content C:\test\hv-load.log } -ErrorAction SilentlyContinue
Register-ObjectEvent -InputObject $p -EventName OutputDataReceived -Action { $_.Data | Add-Content C:\test\hv-load.log } | Out-Null
$p.BeginOutputReadLine()
# feed stdin (blank lines for the pause prompts)
1..40 | ForEach-Object { $p.StandardInput.WriteLine('') ; $p.StandardInput.Flush(); Start-Sleep -Milliseconds 500 }
# let it run up to 4 minutes total
$deadline = (Get-Date).AddSeconds(180)
while (-not $p.HasExited -and (Get-Date) -lt $deadline) { Start-Sleep -Seconds 2 }
if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue }
"=== loader finished/timeout @ $(Get-Date -Format 'HH:mm:ss') exit=$($p.ExitCode) ===" | Add-Content C:\test\hv-load.log
"done" | Out-File C:\test\vmtest-done.txt
Get-Content C:\test\hv-load.log
