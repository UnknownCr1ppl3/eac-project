# run69+: the live Nov-18 driver with the full post-gate force set.
# All hooks resolve the driver base dynamically, so KERNEMUL_EAC_OBJECTS
# (which shifts the load base) is safe to combine with them now.
# Usage: powershell -File run-storm.ps1 [-Log run69-storm] [-MaxMs 1800000]
param(
    [string]$Log = "run69-storm",
    [int]$MaxMs = 720000,
    # optional extra KERNEMUL_BP spec (the script clears inherited KERNEMUL_*)
    [string]$Bp = "",
    # block trace over the driver blob with live bytes (finds dispatch sites)
    [switch]$Trace,
    # extra KERNEMUL_* settings as "KEY=VALUE;KEY=VALUE" (applied last)
    [string]$Extra = ""
)
$ErrorActionPreference = "Continue"
Set-Location "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release"

# fresh process environment: nothing inherited from an earlier experiment
Get-Process kernemul -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Seconds 2
Remove-Item Env:KERNEMUL_* -ErrorAction SilentlyContinue

# environment fidelity
$env:KERNEMUL_EAC_GAME = "1"            # game processes + callback deliveries
$env:KERNEMUL_AUTO_SYMLINK = "1"
$env:KERNEMUL_EAC_SERVICE_PROC = "1"    # EasyAntiCheat_EOS.exe in the process list
$env:KERNEMUL_MODULES = "rich204.txt"   # realistic loader list
$env:KERNEMUL_EAC_OBJECTS = "1"         # the named service events + section

# service emulation: the section view materializes at the gate
$env:KERNEMUL_EAC_SERVICE = "1"
$env:KERNEMUL_EAC_SERVICE_RVA = "0x46C61C"

# the gate defeat (replay-proven) + post-gate repairs (envelope payload at
# the parser, int3 probe answered) -- all inside KERNEMUL_EAC_FORCE
$env:KERNEMUL_EAC_FORCE = "1"

# the service stand-in: signal the named events every 500 ms
$env:KERNEMUL_EAC_SIGNAL = "500"

# fault tolerance for whatever the diverted path trips over next
$env:KERNEMUL_SURVIVE_FAULTS = "1"
$env:KERNEMUL_RECOVERY_MAX = "5000"

# capture surface
$env:KERNEMUL_RDTSC_LOG = "1"
$env:KERNEMUL_STOP_DUMP = "live_storm_stacks"
# at the bound: every thread with its wait object + saved pc (a blocked
# thread is on no cpu and logs nothing -- this is how the quiet machine
# says why)
$env:KERNEMUL_THREAD_REPORT = "1"
if ($Bp -ne "") { $env:KERNEMUL_BP = $Bp }
if ($Trace) {
    $env:KERNEMUL_TEXT_TRACE = "EasyAntiCheat_EOS.sys:0x38C000:0x2C95000:200"
    $env:KERNEMUL_TEXT_BYTES = "1"
}
if ($Extra -ne "") {
    foreach ($pair in $Extra -split ";") {
        $kv = $pair -split "=", 2
        if ($kv.Count -eq 2) { Set-Item -Path ("Env:" + $kv[0]) -Value $kv[1] }
    }
}

$proc = Start-Process -FilePath ".\kernemul.exe" `
    -ArgumentList "EasyAntiCheat_EOS.sys", "eacclient.exe", "--max-ms=$MaxMs" `
    -WorkingDirectory (Get-Location).Path -PassThru `
    -RedirectStandardOutput "$Log.log" -RedirectStandardError "$Log-err.log"
Write-Output ("launched " + $Log + " pid=" + $proc.Id + " max-ms=" + $MaxMs)
