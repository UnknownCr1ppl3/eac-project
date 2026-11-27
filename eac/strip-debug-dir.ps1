# Strip the PE debug directory (PDB path -> "C:\Users\...\CheatDriver.pdb")
# from the built driver images. EAC checks dev-build PDB paths (pilott
# 1-cheat-detection.md: "Driver with dev build path PDB: YES, ~30 encrypted
# path patterns"); our path contains "CheatDriver" verbatim. The image is
# EPT-hidden post-load so this is defense-in-depth - the string becomes
# unreachable even if a scan path ever bypasses the EPT substitute pages.
# Manual-mapped drivers never use the debug dir anyway.
param([Parameter(Mandatory=$true)][string]$Path)

$bytes = [System.IO.File]::ReadAllBytes($Path)
$peOff = [BitConverter]::ToInt32($bytes, 0x3C)
$magic = [BitConverter]::ToUInt16($bytes, $peOff + 0x18)
if ($magic -ne 0x20B) { "not PE32+ (magic 0x$($magic.ToString('X'))) - skipping"; return }
$optHdr = $peOff + 0x18
# data directories start at optional header offset 0x70 (PE32+); debug dir = index 6
$ddOff = $optHdr + 0x70 + (6 * 8)
$debugRva = [BitConverter]::ToUInt32($bytes, $ddOff)
$debugSize = [BitConverter]::ToUInt32($bytes, $ddOff + 4)
if ($debugRva -eq 0) { "no debug directory - nothing to strip"; return }

# section table to translate RVA -> file offset
$numSections = [BitConverter]::ToUInt16($bytes, $peOff + 6)
$sizeOpt = [BitConverter]::ToUInt16($bytes, $peOff + 0x14)
$secOff = $peOff + 0x18 + $sizeOpt
$fileOff = 0
for ($i = 0; $i -lt $numSections; $i++) {
    $s = $secOff + ($i * 40)
    $va = [BitConverter]::ToUInt32($bytes, $s + 12)
    $rawSize = [BitConverter]::ToUInt32($bytes, $s + 16)
    $rawPtr = [BitConverter]::ToUInt32($bytes, $s + 20)
    $virtSize = [BitConverter]::ToUInt32($bytes, $s + 8)
    if ($debugRva -ge $va -and $debugRva -lt ($va + [Math]::Max($rawSize, $virtSize))) {
        $fileOff = $debugRva - $va + $rawPtr; break
    }
}
if ($fileOff -eq 0) { "debug dir RVA 0x$($debugRva.ToString('X')) not resolvable - skipping"; return }

# wipe the RSDS data blob, then zero the directory entry itself
for ($i = 0; $i -lt $debugSize; $i++) { $bytes[$fileOff + $i] = 0 }
for ($i = 0; $i -lt 8; $i++) { $bytes[$ddOff + $i] = 0 }
[System.IO.File]::WriteAllBytes($Path, $bytes)
"stripped: $Path (debug dir RVA 0x$($debugRva.ToString('X')), $debugSize bytes zeroed)"
