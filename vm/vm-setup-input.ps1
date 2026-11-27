function Send-HvtestText {
    param([Parameter(Mandatory)][string]$Text)
    $vbox = 'C:\Program Files\Oracle\VirtualBox\VBoxManage.exe'
    $map = @{
        '1'=0x02; '2'=0x03; '3'=0x04; '4'=0x05; '5'=0x06; '6'=0x07; '7'=0x08; '8'=0x09; '9'=0x0a; '0'=0x0b
        'q'=0x10; 'w'=0x11; 'e'=0x12; 'r'=0x13; 't'=0x14; 'y'=0x15; 'u'=0x16; 'i'=0x17; 'o'=0x18; 'p'=0x19
        'a'=0x1e; 's'=0x1f; 'd'=0x20; 'f'=0x21; 'g'=0x22; 'h'=0x23; 'j'=0x24; 'k'=0x25; 'l'=0x26
        'z'=0x2c; 'x'=0x2d; 'c'=0x2e; 'v'=0x2f; 'b'=0x30; 'n'=0x31; 'm'=0x32
        '-'=0x0c; '='=0x0d; '['=0x1a; ']'=0x1b; ';'=0x27; "'"=0x28; '\'=0x2b
        ','=0x33; '.'=0x34; '/'=0x35; ' '=0x39
    }
    $shifted = @{ ':'=';'; '"'="'"; '<'=','; '>'='.'; '?'='/'; '|'='\'; '_'='-'; '+'='='; '@'='2'; '&'='7'; '('='9'; ')'='0' }
    $codes = @()
    foreach ($character in $Text.ToCharArray()) {
        $key = [string]$character
        $shift = [char]::IsUpper($character) -or $shifted.ContainsKey($key)
        if ($shifted.ContainsKey($key)) { $key = $shifted[$key] }
        if (-not $map.ContainsKey($key)) { throw 'Unsupported character for the guest keyboard.' }
        if ($shift) { $codes += '2a' }
        $codes += ('{0:x2}' -f $map[$key])
        $codes += ('{0:x2}' -f ($map[$key] -bor 0x80))
        if ($shift) { $codes += 'aa' }
        if ($codes.Count -ge 14) {
            & $vbox controlvm hvtest keyboardputscancode @codes
            if ($LASTEXITCODE -ne 0) { throw 'Could not send guest keyboard input.' }
            $codes = @()
            Start-Sleep -Milliseconds 90
        }
    }
    if ($codes) {
        & $vbox controlvm hvtest keyboardputscancode @codes
        if ($LASTEXITCODE -ne 0) { throw 'Could not send guest keyboard input.' }
    }
}
