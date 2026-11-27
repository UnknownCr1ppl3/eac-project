# Runs INSIDE the guest VM at C:\test.
# Loads the hypervisor (TestLoader), waits, runs VMAware, saves results.
# This is the one-shot script that does everything.
$ErrorActionPreference = 'Continue'
Set-Location C:\test

$log = "C:\test\vmtest-full.log"
"=== VM hypervisor test @ $(Get-Date -Format 'HH:mm:ss') ===" | Out-File $log

# Step 1: VMAware baseline (before hypervisor)
"`n=== VMAWARE BASELINE ===" | Out-File $log -Append
& C:\test\vmaware.exe --all 2>&1 | Out-File $log -Append
"baseline exit: $LASTEXITCODE" | Out-File $log -Append

# Step 2: Load the hypervisor
"`n=== LOADING HYPERVISOR ===" | Out-File $log -Append
$psi = New-Object System.Diagnostics.ProcessStartInfo
$psi.FileName = "C:\test\TestLoader.exe"
$psi.WorkingDirectory = "C:\test"
$psi.UseShellExecute = $false
$psi.RedirectStandardInput = $true
$psi.RedirectStandardOutput = $true
$psi.RedirectStandardError = $true
$psi.CreateNoWindow = $true
$p = [System.Diagnostics.Process]::Start($psi)
$p.add_OutputDataReceived({ param($s, $e) if ($e.Data) { $e.Data | Out-File $log -Append } })
$p.BeginOutputReadLine()
# Feed blank lines for pause prompts
1..30 | ForEach-Object { $p.StandardInput.WriteLine(''); $p.StandardInput.Flush(); Start-Sleep -Milliseconds 300 }
# Wait up to 4 min
$deadline = (Get-Date).AddSeconds(240)
while (-not $p.HasExited -and (Get-Date) -lt $deadline) { Start-Sleep -Seconds 2 }
if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue }
"`nhypervisor loader exit: $($p.ExitCode)" | Out-File $log -Append

# Step 3: Wait a moment for things to settle
Start-Sleep -Seconds 10

# Step 4: VMAware after (hypervisor should be loaded)
"`n=== VMAWARE AFTER HV ===" | Out-File $log -Append
& C:\test\vmaware.exe --all 2>&1 | Out-File $log -Append
"after exit: $LASTEXITCODE" | Out-File $log -Append

# Step 5: Compare
"`n=== COMPARISON ===" | Out-File $log -Append
$base = (Get-Content $log | Select-String -Pattern ".*" | Where-Object { $_.LineNumber -lt 500 }) -join "`n"
# Just note completion
"test complete @ $(Get-Date -Format 'HH:mm:ss')" | Out-File $log -Append
"done" | Out-File C:\test\vmtest-done.txt

Get-Content $log
