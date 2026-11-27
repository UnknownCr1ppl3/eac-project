# VM test harness: run after Windows is installed in the VM.
# Handles: enabling nested VT-x, staging the payload, VMAware baseline,
# hypervisor load test, VMAware after, and comparison.
# Usage: powershell -File vm-test.ps1 -Phase <setup|baseline|load|after|compare>
param([string]$Phase = "setup")

$vbox = "C:\Program Files\Oracle\VirtualBox\VBoxManage.exe"
$vmName = "hvtest"
$vmDir = "C:\Users\kian\Desktop\EAC\vm"
$staging = "$vmDir\staging"
$rel = "C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release"
$guest = "admin"
$guestPw = "hvtest1234"

function GC-Run([string]$cmdLine, [int]$timeoutSec = 300) {
    & $vbox guestcontrol $vmName --username $guest --password $guestPw run --exe "C:\Windows\System32\cmd.exe" --wait-stdout --wait-stderr --timeout $timeoutSec -- cmd /c $cmdLine 2>&1
}

function GC-Copy([string]$localFile, [string]$remotePath) {
    & $vbox guestcontrol $vmName --username $guest --password $guestPw copyto --target-directory $remotePath $localFile 2>&1
}

switch ($Phase) {
    "setup" {
        # Enable nested VT-x for hypervisor testing
        & $vbox controlvm $vmName poweroff 2>$null
        Start-Sleep -Seconds 5
        & $vbox modifyvm $vmName --nested-hw-virt on --graphicscontroller vmsvga --nic1 nat
        "nested-hw-virt enabled, vmsvga, NAT"

        # Stage the payload
        New-Item -ItemType Directory -Force -Path $staging | Out-Null
        $files = @(
            "$rel\TestLoader.exe",
            "$rel\CheatDriver.sys",
            "$rel\PreHvDriver.sys",
            "$rel\spoofer-seed.txt",
            "$vmDir\staging\vmaware.exe"
        )
        foreach ($f in $files) {
            if (Test-Path $f) { Copy-Item $f $staging -Force }
        }
        # m1-stdin.txt for the pause prompt
        1..20 | ForEach-Object { '' } | Out-File "$staging\m1-stdin.txt" -Encoding ascii

        # Copy to guest
        & $vbox startvm $vmName --type headless 2>&1 | Out-Null
        Start-Sleep -Seconds 60  # wait for boot
        GC-Run "mkdir C:\test 2>nul" 30
        foreach ($f in @("TestLoader.exe","CheatDriver.sys","PreHvDriver.sys","spoofer-seed.txt","m1-stdin.txt","vmaware.exe")) {
            GC-Copy "$staging\$f" "C:\test" | Out-Null
        }
        "payload staged to C:\test in guest"
        GC-Run "dir C:\test" 30
    }

    "baseline" {
        # Run VMAware BEFORE hypervisor load - this is the VM baseline
        # (shows VirtualBox signatures, no hypervisor signatures)
        "=== VMAware BASELINE (no hypervisor) ==="
        GC-Run "C:\test\vmaware.exe --all 2>&1" 120 | Tee-Object "$vmDir\vmaware-baseline.txt"
    }

    "load" {
        # Load the hypervisor via TestLoader inside the VM
        "=== Loading hypervisor in VM ==="
        $output = GC-Run "cd C:\test && C:\test\TestLoader.exe < C:\test\m1-stdin.txt" 240
        $output | Out-File "$vmDir\hv-load-vm.txt" -Encoding utf8
        "=== load output ==="
        $output
        # Check if the machine is still running
        $state = (& $vbox showvminfo $vmName --machinereadable | Select-String 'VMState=').Line
        "VM state after load: $state"
    }

    "after" {
        # Run VMAware AFTER hypervisor load
        "=== VMAware AFTER (hypervisor loaded) ==="
        GC-Run "C:\test\vmaware.exe --all 2>&1" 120 | Tee-Object "$vmDir\vmaware-after.txt"
    }

    "compare" {
        # Compare the two VMAware outputs
        "=== VMAware COMPARISON ==="
        $base = Get-Content "$vmDir\vmaware-baseline.txt" -ErrorAction SilentlyContinue
        $after = Get-Content "$vmDir\vmaware-after.txt" -ErrorAction SilentlyContinue

        if (-not $base -or -not $after) {
            "ERROR: missing baseline or after output"
            return
        }

        # Find lines that are different (new detections)
        $baseSet = @{}
        $base | ForEach-Object { $baseSet[$_] = $true }
        $newDetections = $after | Where-Object { -not $baseSet.ContainsKey($_) -and $_ -match '\[!\]|detected|found|positive|hypervisor' }

        if ($newDetections) {
            "NEW DETECTIONS (present after HV load, not in baseline):"
            $newDetections | ForEach-Object { "  $_" }
        } else {
            "NO NEW DETECTIONS - hypervisor is INVISIBLE to VMAware"
        }

        # Also check for any 'hypervisor' related output
        "`n=== All hypervisor-related output ==="
        ($after | Select-String -Pattern 'hypervisor|vt-x|vmx|virtual' | ForEach-Object { $_.Line }) | Select-Object -First 20
    }

    default {
        "Usage: -Phase setup|baseline|load|after|compare"
        "  setup   - enable nested VT-x, stage payload in VM"
        "  baseline - run VMAware before HV load"
        "  load    - load the hypervisor in the VM"
        "  after   - run VMAware after HV load"
        "  compare - compare baseline vs after"
    }
}
