$ErrorActionPreference = 'Stop'
$vm = 'hvtest'
$vbox = 'C:\Program Files\Oracle\VirtualBox\VBoxManage.exe'
$vhd = Join-Path $PSScriptRoot 'hvtest-os.vhd'
$iso = Join-Path $PSScriptRoot 'win11-ltsc.iso'
$additions = Join-Path (Split-Path $vbox) 'VBoxGuestAdditions.iso'
$transcript = Join-Path $PSScriptRoot 'vm-setup-agent.log'
$dismLog = Join-Path $PSScriptRoot 'vm-setup-dism.log'
$dismOutput = Join-Path $PSScriptRoot 'vm-setup-dism-output.txt'
$diskpartScript = Join-Path $PSScriptRoot 'vm-setup-create-vhd.txt'
$letter = 'W'

function Invoke-Checked {
    param([string]$Exe, [string[]]$Arguments)
    Write-Host "$Exe $($Arguments -join ' ')"
    & $Exe @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Exe exited with code $LASTEXITCODE." }
}

Start-Transcript -Path $transcript -Append | Out-Null
try {
    if (Test-Path -LiteralPath $vhd) { throw "Deployment disk already exists: $vhd" }
    if (Get-PSDrive -Name $letter -ErrorAction SilentlyContinue) { throw "${letter}: is in use." }
    $media = Get-DiskImage -ImagePath $iso
    if (-not $media.Attached) { $media = Mount-DiskImage -ImagePath $iso -StorageType ISO -PassThru }
    $dvd = ($media | Get-Volume).DriveLetter + ':\'
    $wim = Join-Path $dvd 'sources\install.wim'
    $bootsect = Join-Path $dvd 'boot\bootsect.exe'
    foreach ($file in @($wim, $bootsect, $additions)) {
        if (-not (Test-Path -LiteralPath $file)) { throw "Missing installation file: $file" }
    }

    # Read only the requested local account settings from the supplied file.
    $source = Get-Content -Raw -LiteralPath (Join-Path $PSScriptRoot 'autounattend.xml')
    [xml]$answer = $source.Replace('<unattend xmlns=', '<unattend xmlns:wcm="http://schemas.microsoft.com/WMIConfig/2002/State" xmlns=')
    $localAccount = $answer.SelectSingleNode("//*[local-name()='LocalAccount']")
    if (-not $localAccount.Name -or -not $localAccount.Password.Value) { throw 'No local credentials in answer file.' }
    $username = [Security.SecurityElement]::Escape([string]$localAccount.Name)
    $password = [Security.SecurityElement]::Escape([string]$localAccount.Password.Value)

    "[$(Get-Date -Format o)] Creating a separate 64 GiB expandable deployment disk."
    @("create vdisk file=`"$vhd`" maximum=65536 type=expandable", "select vdisk file=`"$vhd`"", 'attach vdisk', 'exit') |
        Set-Content -LiteralPath $diskpartScript -Encoding Ascii
    Invoke-Checked diskpart.exe @('/s', $diskpartScript)
    try {
        $disk = Get-DiskImage -ImagePath $vhd | Get-Disk
        if (@($disk).Count -ne 1 -or -not $disk -or $disk.PartitionStyle -ne 'RAW' -or $disk.Size -ne 64GB -or $disk.IsBoot -or $disk.IsSystem) {
            throw 'The mounted deployment disk did not pass the identity checks.'
        }
        Initialize-Disk -Number $disk.Number -PartitionStyle MBR
        New-Partition -DiskNumber $disk.Number -UseMaximumSize -DriveLetter $letter -IsActive |
            Format-Volume -FileSystem NTFS -NewFileSystemLabel 'HVTEST' -Confirm:$false |
            Format-List DriveLetter,FileSystem,FileSystemLabel
        $root = "${letter}:\"
        $targetPartition = Get-Partition -DriveLetter $letter
        if ($targetPartition.DiskNumber -ne $disk.Number -or -not $targetPartition.IsActive) {
            throw 'The deployment drive letter does not identify the active VHD partition.'
        }
        "[$(Get-Date -Format o)] Applying Windows 11 Enterprise LTSC Evaluation (image index 1) to $root."
        & dism.exe /English /Apply-Image "/ImageFile:$wim" /Index:1 "/ApplyDir:$root" "/LogPath:$dismLog" > $dismOutput
        $code = $LASTEXITCODE
        Get-Content -LiteralPath $dismOutput -Tail 4
        if ($code -ne 0) { throw "DISM exited with code $code. See $dismLog." }

        $panther = Join-Path $root 'Windows\Panther'
        New-Item -ItemType Directory -Force -Path $panther | Out-Null
        @"
<?xml version="1.0" encoding="utf-8"?>
<unattend xmlns="urn:schemas-microsoft-com:unattend" xmlns:wcm="http://schemas.microsoft.com/WMIConfig/2002/State">
  <settings pass="specialize">
    <component name="Microsoft-Windows-Shell-Setup" processorArchitecture="amd64" publicKeyToken="31bf3856ad364e35" language="neutral" versionScope="nonSxS">
      <ComputerName>HVTEST</ComputerName>
      <TimeZone>UTC</TimeZone>
    </component>
  </settings>
  <settings pass="oobeSystem">
    <component name="Microsoft-Windows-International-Core" processorArchitecture="amd64" publicKeyToken="31bf3856ad364e35" language="neutral" versionScope="nonSxS">
      <InputLocale>en-US</InputLocale><SystemLocale>en-US</SystemLocale>
      <UILanguage>en-US</UILanguage><UserLocale>en-US</UserLocale>
    </component>
    <component name="Microsoft-Windows-Shell-Setup" processorArchitecture="amd64" publicKeyToken="31bf3856ad364e35" language="neutral" versionScope="nonSxS">
      <OOBE>
        <HideEULAPage>true</HideEULAPage><HideOEMRegistrationScreen>true</HideOEMRegistrationScreen>
        <HideOnlineAccountScreens>true</HideOnlineAccountScreens><HideWirelessSetupInOOBE>true</HideWirelessSetupInOOBE>
        <ProtectYourPC>3</ProtectYourPC>
      </OOBE>
      <UserAccounts><LocalAccounts><LocalAccount wcm:action="add">
        <Name>$username</Name><DisplayName>$username</DisplayName><Group>Administrators</Group>
        <Password><Value>$password</Value><PlainText>true</PlainText></Password>
      </LocalAccount></LocalAccounts></UserAccounts>
      <AutoLogon>
        <Enabled>true</Enabled><Username>$username</Username><LogonCount>1</LogonCount>
        <Password><Value>$password</Value><PlainText>true</PlainText></Password>
      </AutoLogon>
    </component>
  </settings>
</unattend>
"@ | Set-Content -LiteralPath (Join-Path $panther 'unattend.xml') -Encoding UTF8
        "[$(Get-Date -Format o)] Installed guest-only OOBE settings; Windows security defaults unchanged."

        Invoke-Checked $bootsect @('/nt60', "${letter}:", '/mbr')
        Invoke-Checked bcdboot.exe @((Join-Path $root 'Windows'), '/s', "${letter}:", '/f', 'BIOS', '/v')
        if (-not (Test-Path -LiteralPath (Join-Path $root 'Boot\BCD'))) { throw 'Missing boot configuration on the deployment disk.' }
    } finally {
        if ((Get-DiskImage -ImagePath $vhd).Attached) { Dismount-DiskImage -ImagePath $vhd }
    }

    $state = & $vbox showvminfo $vm --machinereadable
    if ($LASTEXITCODE -ne 0) { throw 'Could not inspect hvtest.' }
    $state = $state | Where-Object { $_ -match '^VMState=' }
    if ($state -match '^VMState="running"$') {
        Invoke-Checked $vbox @('controlvm', $vm, 'poweroff')
    } elseif ($state -notmatch '^VMState="poweroff"$') {
        throw "Unexpected VM state: $state"
    }

    "[$(Get-Date -Format o)] Attaching deployed disk to the existing VM; leaving the original VDI intact."
    Invoke-Checked $vbox @('storageattach', $vm, '--storagectl', 'IDE', '--port', '0', '--device', '0', '--type', 'hdd', '--medium', 'none')
    Invoke-Checked $vbox @('storageattach', $vm, '--storagectl', 'IDE', '--port', '0', '--device', '0', '--type', 'hdd', '--medium', $vhd)
    Invoke-Checked $vbox @('storageattach', $vm, '--storagectl', 'IDE', '--port', '1', '--device', '0', '--type', 'dvddrive', '--medium', $additions)
    Invoke-Checked $vbox @('storageattach', $vm, '--storagectl', 'IDE', '--port', '1', '--device', '1', '--type', 'dvddrive', '--medium', 'none')
    Invoke-Checked $vbox @('modifyvm', $vm, '--boot1', 'disk', '--boot2', 'none', '--nic1', 'nat', '--cableconnected1', 'off')
    Invoke-Checked $vbox @('startvm', $vm, '--type', 'headless')
} finally {
    Stop-Transcript | Out-Null
}
