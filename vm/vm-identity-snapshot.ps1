# VM registry identity snapshot: dumps every value the usermode spoofer
# touches, so before/after diffs show exactly what changed.
param([string]$Tag = "snap")
$out = "C:\test\identity-$Tag.txt"

"=== VM identity snapshot [$Tag] @ $(Get-Date) ===" | Out-File $out

function Dump([string]$path, [string[]]$names) {
    if (-not (Test-Path $path)) { "MISSING  $path" | Out-File $out -Append; return }
    foreach ($n in $names) {
        $v = (Get-ItemProperty -Path $path -Name $n -ErrorAction SilentlyContinue).$n
        if ($null -eq $v) { "ABSENT   $path :: $n" | Out-File $out -Append }
        else {
            $s = if ($v -is [byte[]]) { "[$($v.Length) bytes] " + [BitConverter]::ToString($v[0..([Math]::Min(15, $v.Length-1))]) } else { "$v" }
            "PRESENT  $path :: $n = $s" | Out-File $out -Append
        }
    }
}

# core identity
Dump 'HKLM:\SOFTWARE\Microsoft\Cryptography' @('MachineGuid')
Dump 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion' @('ProductId','DigitalProductId','DigitalProductId4','BuildGUID','InstallDate','InstallTime','BuildLab','BuildLabEx')
Dump 'HKLM:\SYSTEM\CurrentControlSet\Control\SystemInformation' @('ComputerHardwareId','ComputerHardwareProductId')
Dump 'HKLM:\SOFTWARE\Microsoft\SQMClient' @('MachineId','WinSqmFirstSessionStartTime')
Dump 'HKLM:\SOFTWARE\Microsoft\Windows\CurrentVersion\WindowsUpdate' @('AccountDomainSid','PingID','SusClientId','SusClientIDValidation')

# GPU
Dump 'HKLM:\SOFTWARE\NVIDIA Corporation\Global' @('ClientUUID','PersistenceIdentifier')
Dump 'HKLM:\SOFTWARE\NVIDIA Corporation\Global\CoProcManager' @('ChipsetMatchID')

# TPM
Dump 'HKLM:\SYSTEM\CurrentControlSet\Services\TPM\WMI' @('WindowsAIKHash')
Dump 'HKLM:\SYSTEM\CurrentControlSet\Services\TPM\ODUID' @('RandomSeed')

# NICs (NetworkAddress under class keys)
"--- NIC class ---" | Out-File $out -Append
Get-ChildItem 'HKLM:\SYSTEM\CurrentControlSet\Control\Class\{4d36e972-e325-11ce-bfc1-08002be10318}' -ErrorAction SilentlyContinue | ForEach-Object {
    $na = (Get-ItemProperty $_.PSPath -Name 'NetworkAddress' -ErrorAction SilentlyContinue).NetworkAddress
    $ts = (Get-ItemProperty $_.PSPath -Name 'NetworkInterfaceInstallTimestamp' -ErrorAction SilentlyContinue).NetworkInterfaceInstallTimestamp
    if ($na -or $ts) { "NIC $($_.PSChildName): NetworkAddress=$na ts=$ts" | Out-File $out -Append }
}

# hardware config / motherboard
"--- HardwareConfig ---" | Out-File $out -Append
Get-ChildItem 'HKLM:\SYSTEM\HardwareConfig' -ErrorAction SilentlyContinue | ForEach-Object { "HWCFG key: $($_.PSChildName)" | Out-File $out -Append }

# displays
"--- DISPLAY enum ---" | Out-File $out -Append
Get-ChildItem 'HKLM:\SYSTEM\CurrentControlSet\Enum\DISPLAY' -ErrorAction SilentlyContinue | ForEach-Object {
    Get-ChildItem $_.PSPath -ErrorAction SilentlyContinue | ForEach-Object {
        $dp = Get-ChildItem "$($_.PSPath)\Device Parameters" -ErrorAction SilentlyContinue
        if ($dp) { "DISPLAY $($_.PSChildName): DeviceParameters present (EDID entries)" | Out-File $out -Append }
    }
}

# BIOS registry mirror (the kernel spoofer's mirror - untouched by umspoof)
Dump 'HKLM:\HARDWARE\DESCRIPTION\System\BIOS' @('SystemSerialNumber','BaseBoardSerialNumber')

"=== snapshot complete ===" | Out-File $out -Append
Get-Content $out
