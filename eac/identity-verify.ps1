# Full-surface identity verification - run AFTER the HV loads.
# Checks every identifier class EAC collects (per the capability list):
# SMBIOS (table + registry mirror), disk serials (all query paths),
# NIC MACs, GPU, volume serials, MachineGuid family.
# Compare against identity-before.txt (the real/banned values).
param([string]$Tag = "verify")

$out = "C:\Users\kian\Desktop\EAC\eac\identity-verify-$Tag.txt"
"=== full-surface identity verification [$Tag] @ $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss') ===" | Out-File $out

# --- SMBIOS via firmware table (EAC path 1) ---
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public class FwTable2 {
    [DllImport("kernel32.dll")]
    public static extern uint GetSystemFirmwareTable(uint provider, uint tableId, byte[] buffer, uint size);
}
'@
$sz = [FwTable2]::GetSystemFirmwareTable(0x52534D42, 0, $null, 0)
if ($sz -gt 0) {
    $buf = New-Object byte[] $sz
    [void][FwTable2]::GetSystemFirmwareTable(0x52534D42, 0, $buf, $sz)
    $smbLen = [BitConverter]::ToUInt32($buf, 4)
    $s = $buf[8..(8+$smbLen-1)]
    $i = 0; $typeNames = @{1='SystemInfo';2='Baseboard';3='Enclosure'}
    while ($i -lt $s.Count - 4) {
        $type = $s[$i]; $len = $s[$i+1]
        if ($type -eq 127 -or $len -lt 4) { break }
        $strs = @(); $pos = $i + $len
        while ($pos -lt $s.Count) {
            $e = $pos; while ($e -lt $s.Count -and $s[$e] -ne 0) { $e++ }
            if ($e -eq $pos) { break }
            $strs += [System.Text.Encoding]::ASCII.GetString($s, $pos, $e - $pos)
            $pos = $e + 1
        }
        if ($typeNames.ContainsKey([int]$type)) {
            "SMBIOS Type $type ($($typeNames[[int]$type])): $($strs -join ' | ')" | Out-File $out -Append
        }
        $i = $pos + 1
    }
} else { "SMBIOS read FAILED" | Out-File $out -Append }

# --- registry mirror (EAC path 2) ---
"--- registry mirror ---" | Out-File $out -Append
$bios = Get-ItemProperty "HKLM:\HARDWARE\DESCRIPTION\System\BIOS" -ErrorAction SilentlyContinue
foreach ($p in @('SystemSerialNumber','BaseBoardSerialNumber','ChassisSerialNumber')) {
    if ($bios.$p) { "$p = $($bios.$p)" | Out-File $out -Append }
}

# --- disk serials (the ban-critical check: every query path) ---
"--- disk serials (physical) ---" | Out-File $out -Append
Get-PhysicalDisk -ErrorAction SilentlyContinue | ForEach-Object {
    $serial = $_.SerialNumber
    "disk $($_.DeviceId) [$($_.FriendlyName)]: serial=$serial" | Out-File $out -Append
}
"--- disk serials (WMI Win32_DiskDrive) ---" | Out-File $out -Append
Get-CimInstance Win32_DiskDrive -ErrorAction SilentlyContinue | ForEach-Object {
    "disk $($_.Index) [$($_.Model)]: serial=$($_.SerialNumber)" | Out-File $out -Append
}

# --- volume serials ---
"--- volume serials ---" | Out-File $out -Append
Get-Volume -ErrorAction SilentlyContinue | Where-Object DriveLetter | ForEach-Object {
    $serial = (Get-Volume -DriveLetter $_.DriveLetter | Select-Object -ExpandProperty UniqueId -ErrorAction SilentlyContinue)
    "volume $($_.DriveLetter): $($_.UniqueId)" | Out-File $out -Append
}
Get-CimInstance Win32_Volume -ErrorAction SilentlyContinue | Select-Object -First 6 | ForEach-Object {
    "volserial $($_.Name): $($_.SerialNumber.ToString('X8'))" | Out-File $out -Append
}

# --- NIC MACs (permanent vs current) ---
"--- NIC MACs ---" | Out-File $out -Append
Get-NetAdapter -ErrorAction SilentlyContinue | ForEach-Object {
    "nic [$($_.Name)] $($_.InterfaceDescription): MAC=$($_.MacAddress) status=$($_.Status)" | Out-File $out -Append
}

# --- registry identity ---
"--- registry identity ---" | Out-File $out -Append
foreach ($kv in @(
    @('HKLM:\SOFTWARE\Microsoft\Cryptography','MachineGuid'),
    @('HKLM:\SYSTEM\CurrentControlSet\Control\SystemInformation','ComputerHardwareId')
)) {
    $v = (Get-ItemProperty $kv[0] -Name $kv[1] -ErrorAction SilentlyContinue).($kv[1])
    "$($kv[1]) = $v" | Out-File $out -Append
}

"=== verification complete ===" | Out-File $out -Append
Get-Content $out
