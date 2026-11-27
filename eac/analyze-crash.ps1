# Crash analysis: 0x1E AV at FFFF8E80B8E12C3c = CheatDriver(manual-mapped)+0x12c3c
# Runs elevated. Maps the manual-mapped image into the debugger by hand,
# resolves the faulting address + walks the stack. Output: crash-analyze.txt
$ErrorActionPreference = 'Continue'
$cdb   = "C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\cdb.exe"
$rel   = "C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release"
$out   = "C:\Users\kian\Desktop\EAC\eac\crash-analyze.txt"

# bugcheck params from the event log: AV at FFFF8E80B8E12C3C, image base
# FFFF8E80B8E00000 (TestLoader log: "Allocation at: FFFF8E80B8E00000")
$cmds = ".symopt+4094; " +                       # no network symbol servers
        ".reload /i `"$rel\CheatDriver.sys`=FFFF8E80B8E00000; " +
        "ln FFFF8E80B8E12C3C; " +
        "ub FFFF8E80B8E12C3C L24; " +            # context before the fault
        "u FFFF8E80B8E12C3C L16; " +             # the faulting instruction
        "kv; " +
        "!analyze -v; " +
        "q"
& $cdb -z "C:\Windows\MEMORY.DMP" -y "$rel" -i "$rel" -c $cmds 2>&1 |
    Out-File $out -Encoding utf8
"cdb exit: $LASTEXITCODE" | Add-Content $out
