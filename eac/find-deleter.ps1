# Identify the CheatDriver.sys deleter: enable File System auditing with a
# SACL on the Release folder, rebuild, then read the delete events with the
# responsible process names.
$ErrorActionPreference = 'Continue'
$rel = "C:\Users\kian\Desktop\EAC\refs\CheatDriver\x64\Release"

auditpol /set /subcategory:"File System" /success:enable /failure:enable | Out-Null
$path = $rel
$acl = Get-Acl $path
$auditRule = New-Object System.Security.AccessControl.FileSystemAuditRule(
    "Everyone", "Delete,DeleteSubdirectoriesAndFiles",
    "ContainerInherit,ObjectInherit", "None", "Success,Failure")
$acl.AddAuditRule($auditRule)
Set-Acl $path $acl
"auditing armed on $path"

$vsdev = "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\VsDevCmd.bat"
cmd /c "`"$vsdev`" -no_logo && msbuild @C:\Users\kian\Desktop\EAC\eac\build-all.rsp" 2>&1 | Out-Null
"build done"

Start-Sleep -Seconds 8
"file present after build: $(Test-Path "$rel\CheatDriver.sys")"

"=== delete events (4659/4663) on the Release folder ==="
Get-WinEvent -FilterHashtable @{LogName='Security'; Id=4659,4663; StartTime=(Get-Date).AddMinutes(-2)} -MaxEvents 40 -ErrorAction SilentlyContinue |
    Where-Object { $_.Message -imatch 'CheatDriver|PreHvDriver' } |
    ForEach-Object {
        $m = $_.Message
        $proc = if ($m -match 'Process Name:\s+(.+)') { $Matches[1].Trim() } else { '?' }
        $file = if ($m -match 'Object Name:\s+(.+)') { $Matches[1].Trim() } else { '?' }
        $op = if ($m -match 'Access Mask:\s+(.+)') { $Matches[1].Trim() } else { '?' }
        "$($_.TimeCreated.ToString('HH:mm:ss.fff')) [$($_.Id)] proc=$proc file=$file op=$op"
    }
"=== done ==="
