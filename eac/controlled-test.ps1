# CONTROLLED HOST LOAD PROCEDURE - Nov 27
# Run when the user is ready. Breadcrumb logging + crash dumps active.

param([string]$Action = "load")

$ErrorActionPreference = 'Continue'
$vbox = "C:\Program Files\Oracle\VirtualBox\VBoxManage.exe"
$log = "C:\Users\kian\Desktop\EAC\eac\controlled-load.log"
$rel = "C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release"

switch ($Action) {
    "load" {
        "=== CONTROLLED LOAD @ $(Get-Date -Format 'HH:mm:ss') ===" | Out-File $log
        "crash dumps: $((Get-ItemProperty 'HKLM:\SYSTEM\CurrentControlSet\Control\CrashControl').CrashDumpEnabled)"
        "build: $((Get-Item "$rel\CheatDriver.sys").LastWriteTime) ($((Get-Item "$rel\CheatDriver.sys").Length) bytes)"
        "seed: $(Get-Content "$rel\spoofer-seed.txt" -Raw)"
        "" | Out-File $log -Append

        # Full dump on crash
        Set-ItemProperty -Path 'HKLM:\SYSTEM\CurrentControlSet\Control\CrashControl' -Name CrashDumpEnabled -Value 2 -Type DWord

        # Run the load (breadcrumb watchdog in TestLoader will log stages)
        & powershell -NoProfile -ExecutionPolicy Bypass -File "C:\Users\kian\Desktop\EAC\eac\run-m1.ps1" *>&1 | Out-File $log -Append

        # If we survived, verify
        Start-Sleep -Seconds 5
        "survived: $(Test-Path C:\Windows)" | Out-File $log -Append

        if (Test-Path C:\Windows) {
            # Check identity spoofer
            & powershell -NoProfile -ExecutionPolicy Bypass -File "C:\Users\kian\Desktop\EAC\eac\identity-snapshot.ps1" -Tag "controlled" *>&1 | Out-File $log -Append
        }

        Get-Content $log
    }

    "vmaware" {
        "=== VMAWARE ON HOST @ $(Get-Date -Format 'HH:mm:ss') ==="
        & "C:\Users\kian\Desktop\EAC\vm\staging\vmaware.exe" --all 2>&1
    }

    "verify" {
        "=== IDENTITY VERIFY @ $(Get-Date -Format 'HH:mm:ss') ==="
        & powershell -NoProfile -ExecutionPolicy Bypass -File "C:\Users\kian\Desktop\EAC\eac\identity-snapshot.ps1" -Tag "verify" 2>&1
    }
}
