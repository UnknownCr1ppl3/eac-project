# Identity snapshot - reads the machine the way EAC's collectors do.
# Run BEFORE the HV loads (real values) and AFTER (spoofed values).
param([string]$Tag = "before")

$out = "C:\Users\kian\Desktop\EAC\eac\identity-$Tag.txt"

"=== identity snapshot [$Tag] @ $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss') ===" | Out-File $out

# SMBIOS via GetSystemFirmwareTable (EAC's raw firmware-table path - SmBf)
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public class FwTable {
    [DllImport("kernel32.dll")]
    public static extern uint GetSystemFirmwareTable(uint provider, uint tableId, byte[] buffer, uint size);
}
'@
$sz = [FwTable]::GetSystemFirmwareTable(0x52534D42, 0, $null, 0)   # 'RSMB'
if ($sz -gt 0) {
    $buf = New-Object byte[] $sz
    [void][FwTable]::GetSystemFirmwareTable(0x52534D42, 0, $buf, $sz)
    # RSMB header: 8 bytes (used20/len/ver...) then raw SMBIOS
    $smbLen = [BitConverter]::ToUInt32($buf, 4)
    "SMBIOS raw table: $smbLen bytes" | Out-File $out -Append
    $s = $buf[8..(8+$smbLen-1)]
    # walk SMBIOS structures, print Type 1/2/3/4/17 strings
    $i = 0
    $typeNames = @{1='SystemInfo';2='Baseboard';3='Enclosure';4='Processor';17='MemoryDevice'}
    while ($i -lt $s.Count - 4) {
        $type = $s[$i]; $len = $s[$i+1]
        if ($type -eq 127) { break }
        if ($len -lt 4) { break }
        # string set follows the formatted area; terminated by a double null
        $strs = @(); $pos = $i + $len
        while ($pos -lt $s.Count) {
            $e = $pos
            while ($e -lt $s.Count -and $s[$e] -ne 0) { $e++ }
            if ($e -eq $pos) { break }
            $strs += [System.Text.Encoding]::ASCII.GetString($s, $pos, $e - $pos)
            $pos = $e + 1
        }
        if ($typeNames.ContainsKey([int]$type)) {
            $uuid = ''
            if ($type -eq 1 -and $len -ge 0x19) {
                $u = $s[($i+8)..($i+23)]
                $uuid = ($u | ForEach-Object { $_.ToString('X2') }) -join ''
            }
            "Type $type ($($typeNames[[int]$type])): $($strs -join ' | ')$(if ($uuid) { " UUID=$uuid" })" | Out-File $out -Append
        }
        $i = $pos + 1
    }
} else { "SMBIOS read FAILED (size 0)" | Out-File $out -Append }

# Registry BIOS mirror (the second acquisition path lauralex documented)
"" | Out-File $out -Append
"=== registry HARDWARE\DESCRIPTION\System\BIOS ===" | Out-File $out -Append
$bios = Get-ItemProperty "HKLM:\HARDWARE\DESCRIPTION\System\BIOS" -ErrorAction SilentlyContinue
if ($bios) {
    foreach ($p in @('SystemManufacturer','SystemProductName','SystemVersion','SystemSerialNumber','BaseBoardManufacturer','BaseBoardProduct','BaseBoardVersion','BaseBoardSerialNumber','BIOSVendor','BIOSVersion')) {
        if ($bios.$p) { "$p = $($bios.$p)" | Out-File $out -Append }
    }
}

# Registry identity values
"" | Out-File $out -Append
"=== registry identity ===" | Out-File $out -Append
foreach ($kv in @(
    @('HKLM:\SOFTWARE\Microsoft\Cryptography','MachineGuid'),
    @('HKLM:\SOFTWARE\Microsoft\SQMClient','MachineId'),
    @('HKLM:\SYSTEM\CurrentControlSet\Control\SystemInformation','ComputerHardwareId'),
    @('HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion','ProductId')
)) {
    $v = (Get-ItemProperty $kv[0] -Name $kv[1] -ErrorAction SilentlyContinue).($kv[1])
    "$($kv[1]) = $v" | Out-File $out -Append
}

# mssmbios cached data exists?
"mssmbios SMBiosData value exists: $(if ((Get-ItemProperty 'HKLM:\SYSTEM\CurrentControlSet\Services\mssmbios\Data' -Name SMBiosData -ErrorAction SilentlyContinue)) { 'yes' } else { 'no' })" | Out-File $out -Append

# TPM presence (what EAC's Tbsi path would see)
try { $tpm = Get-Tpm -ErrorAction Stop; "TPM: present=$($tpm.TpmPresent) ready=$($tpm.TpmReady) enabled=$($tpm.TpmEnabled)" | Out-File $out -Append } catch { "TPM query failed: $($_.Exception.Message)" | Out-File $out -Append }

"=== snapshot complete ===" | Out-File $out -Append
Get-Content $out
