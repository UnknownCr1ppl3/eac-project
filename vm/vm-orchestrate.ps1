# Host-side VM test orchestrator: stages the payload into the guest,
# runs the load test, retrieves the log. Crash = VM state inspectable,
# host untouched. Revert to the 'clean-os' snapshot before each retry.
param([string]$Action = "run")

$vboxManage = "C:\Program Files\Oracle\VirtualBox\VBoxManage.exe"
$staging = "C:\Users\kian\Desktop\EAC\vm\staging"
$rel = "C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release"
$vmName = "hvtest"
$pw = "hvtest1234"

function GC-Run([string]$cmdLine, [int]$timeoutSec = 300) {
    & $vboxManage guestcontrol $vmName --username admin --password $pw run --exe "C:\Windows\System32\cmd.exe" --wait-stdout --wait-stderr --timeout $timeoutSec -- cmd /c $cmdLine 2>&1
}

if ($Action -eq "stage") {
    # stage the payload fresh from the build outputs
    New-Item -ItemType Directory -Force -Path $staging | Out-Null
    Copy-Item "$rel\TestLoader.exe" $staging -Force
    Copy-Item "$rel\CheatDriver.sys" $staging -Force
    Copy-Item "$rel\PreHvDriver.sys" $staging -Force
    Copy-Item "$rel\spoofer-seed.txt" $staging -Force
    Copy-Item "C:\Users\kian\Desktop\EAC\eac\m1-stdin.txt" $staging -Force -ErrorAction SilentlyContinue
    Copy-Item "C:\Users\kian\Desktop\EAC\vm\vm-load-test.ps1" $staging -Force
    if (-not (Test-Item "$staging\m1-stdin.txt")) {
        # ensure the pause-feed file exists
        1..20 | ForEach-Object { '' } | Out-File "$staging\m1-stdin.txt" -Encoding ascii
    }
    # push into the guest
    & $vboxManage guestcontrol $vmName --username admin --password $pw mkdir --path C:\test 2>&1
    & $vboxManage guestcontrol $vmName --username admin --password $pw copyto --target-directory C:\test $staging\TestLoader.exe $staging\CheatDriver.sys $staging\PreHvDriver.sys $staging\spoofer-seed.txt $staging\m1-stdin.txt $staging\vm-load-test.ps1 2>&1
    "staged."
}

if ($Action -eq "vmaware") {
    # VMAware stealth test in the guest. Phases: 'baseline' (before HV
    # load - the VirtualBox-VM fingerprint), 'after' (with our HV live).
    # Success = the after-run shows NO new hypervisor detections beyond
    # the VirtualBox baseline (our HV stays invisible to VMAware).
    & $vboxManage guestcontrol $vmName --username admin --password $pw copyto --target-directory C:\test "C:\Users\kian\Desktop\EAC\vm\staging\vmaware.exe" 2>&1
    $phase = $env:VMAWARE_PHASE
    if (-not $phase) { $phase = "manual" }
    GC-Run "C:\test\vmaware.exe --all" 120 | Out-File "C:\Users\kian\Desktop\EAC\vm\vmaware-$phase.txt" -Encoding utf8
    "=== vmaware output ($phase) ==="
    Get-Content "C:\Users\kian\Desktop\EAC\vm\vmaware-$phase.txt"
}

if ($Action -eq "run") {
    # revert to clean snapshot, then run the load test
    & $vboxManage controlvm $vmName poweroff 2>$null
    Start-Sleep -Seconds 3
    & $vboxManage snapshot $vmName restore "clean-os" 2>&1
    & $vboxManage startvm $vmName --type headless 2>&1
    "VM restored + started, waiting for boot..."
    Start-Sleep -Seconds 60
    # run the test
    GC-Run "del C:\test\vmtest-done.txt 2>nul" 30
    GC-Run "powershell -NoProfile -ExecutionPolicy Bypass -File C:\test\vm-load-test.ps1" 300 | Out-File "C:\Users\kian\Desktop\EAC\vm\vm-test-output.txt" -Encoding utf8
    # pull the log
    & $vboxManage guestcontrol $vmName --username admin --password $pw copyfrom --target-directory $staging C:\test\hv-load.log 2>&1
    "=== hv-load.log from the VM ==="
    Get-Content "$staging\hv-load.log" -ErrorAction SilentlyContinue
    "=== VM state: $( & $vboxManage showvminfo $vmName --machinereadable | Select-String 'VMState=' ) ==="
}
