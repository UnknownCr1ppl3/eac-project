# New-PC identity capture — everything EAC's 18 fingerprint sources see.
# Output: EAC\eac\identity-capture\ (text + raw binaries)
$out = "C:\Users\kian\Desktop\EAC\eac\identity-capture"
New-Item -ItemType Directory -Force -Path $out | Out-Null

# --- 1. Registry identity ---
$reg = @()
foreach ($p in @(
    "HKLM:\SOFTWARE\Microsoft\Cryptography",
    "HKLM:\SYSTEM\HardwareConfig\Current",
    "HKLM:\HARDWARE\DESCRIPTION\System\BIOS",
    "HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion"
)) {
    $k = Get-Item $p -ErrorAction SilentlyContinue
    if ($k) {
        foreach ($v in $k.GetValueNames()) {
            $val = $k.GetValue($v)
            if ($val -is [byte[]]) { $val = ($val | ForEach-Object { $_.ToString("X2") }) -join "" }
            $reg += "{0} :: {1} = {2}" -f $p, $v, $val
        }
    }
}
$reg | Set-Content "$out\registry-identity.txt"

# --- 2. SMBIOS raw (RSMB firmware table) ---
Add-Type @"
using System;
using System.Runtime.InteropServices;
public static class FW {
    [DllImport("kernel32.dll", SetLastError=true)]
    public static extern uint GetSystemFirmwareTable(uint provider, uint tableId, byte[] buffer, uint size);
}
"@
$size = [FW]::GetSystemFirmwareTable(0x52534D42, 0, $null, 0)
$buf = New-Object byte[] $size
[FW]::GetSystemFirmwareTable(0x52534D42, 0, $buf, $size) | Out-Null
[IO.File]::WriteAllBytes("$out\smbios.bin", $buf)
"RSMB: $size bytes" | Set-Content "$out\smbios-info.txt"

# --- 3. SMBIOS parsed essentials ---
$smb = ""
try { $smb = Get-CimInstance Win32_ComputerSystem | Select-Object Manufacturer, Model, SystemFamily, TotalPhysicalMemory | Format-List | Out-String } catch {}
try { $smb += Get-CimInstance Win32_BaseBoard | Select-Object Manufacturer, Product, Version, SerialNumber | Format-List | Out-String } catch {}
try { $smb += Get-CimInstance Win32_BIOS | Select-Object Manufacturer, SMBIOSBIOSVersion, ReleaseDate, SerialNumber | Format-List | Out-String } catch {}
try { $smb += Get-CimInstance Win32_ComputerSystemProduct | Select-Object UUID, IdentifyingNumber | Format-List | Out-String } catch {}
$smb | Set-Content "$out\smbios-parsed.txt"

# --- 4. Disks ---
$disks = ""
try { $disks = Get-PhysicalDisk | Select-Object FriendlyName, SerialNumber, MediaType, BusType, FirmwareVersion, Size | Format-List | Out-String } catch { $disks = "Get-PhysicalDisk failed: $_" }
try { $disks += Get-Disk | Select-Object Number, FriendlyName, SerialNumber, Guid, PartitionStyle, Size | Format-List | Out-String } catch {}
$disks | Set-Content "$out\disks.txt"

# --- 5. NICs ---
$nics = ""
try { $nics = Get-NetAdapter | Select-Object Name, InterfaceDescription, MacAddress, Status, ifIndex | Format-List | Out-String } catch { $nics = "Get-NetAdapter failed: $_" }
$nics | Set-Content "$out\nics.txt"

# --- 6. Monitors (WmiMonitorID) ---
$mons = ""
try {
    $mons = Get-CimInstance Namespace root\wmi ClassName WmiMonitorID |
        ForEach-Object {
            $str = { param($a) if ($a) { ($a | Where-Object { $_ -ne 0 } | ForEach-Object { [char]$_ }) -join "" } else { "" } }
            "Mfr: {0}  Product: {1}  Serial: {2}  Yr: {3}  Wk: {4}" -f (& $str $_.ManufacturerName), (& $str $_.ProductCodeID), (& $str $_.SerialNumberID), $_.YearOfManufacture, $_.WeekOfManufacture
        } | Out-String
} catch { $mons = "WmiMonitorID failed: $_" }
# Raw EDID blocks from the registry
$edid = ""
foreach ($k in Get-ChildItem "HKLM:\SYSTEM\CurrentControlSet\Enum\DISPLAY" -ErrorAction SilentlyContinue) {
    foreach ($d in Get-ChildItem $k.PSPath) {
        $e = Get-ItemProperty $d.PSPath -ErrorAction SilentlyContinue
        if ($e.EDID) { $edid += "{0}\{1}: {2}`n" -f $k.PSChildName, $d.PSChildName, (($e.EDID | ForEach-Object { $_.ToString("X2") }) -join "") }
    }
}
$mons + "`n=== Raw EDID ===`n" + $edid | Set-Content "$out\monitors.txt"

# --- 7. TPM ---
$tpm = ""
try { $tpm = Get-Tpm | Select-Object TpmPresent, TpmReady, TpmEnabled | Format-List | Out-String } catch { $tpm = "Get-Tpm failed: $_" }
try { $tpm += Get-CimInstance -Namespace root\cimv2\Security\MicrosoftTpm ClassName Win32_Tpm -ErrorAction SilentlyContinue | Select-Object IsEnabled_InitialValue, SpecVersion | Format-List | Out-String } catch {}
$tpm | Set-Content "$out\tpm.txt"

# --- 8. GPU + CPU + OS ---
$sys = ""
try { $sys = Get-CimInstance Win32_VideoController | Select-Object Name, PNPDeviceID, DriverVersion, AdapterRAM | Format-List | Out-String } catch {}
try { $sys += Get-CimInstance Win32_Processor | Select-Object Name, ProcessorId, NumberOfCores | Format-List | Out-String } catch {}
$sys += "OS: $([Environment]::OSVersion.VersionString)`n"
$sys += "Build: $((Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion').CurrentBuildNumber).$((Get-ItemProperty 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion').UBR)`n"
$sys | Set-Content "$out\system.txt"

"Done. Files:"
Get-ChildItem $out | Select-Object Name, Length | Format-Table -AutoSize | Out-String
