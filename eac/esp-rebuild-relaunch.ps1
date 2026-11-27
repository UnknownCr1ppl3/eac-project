# iterate without killing the subscriber first: build to a rotating exe name
# (the running exe is locked), start the new ESP (its subscribe re-binds the
# CR3 tracking pointer), THEN kill other instances.
$runningMain = Get-Process -Name 'RustEsp' -ErrorAction SilentlyContinue
$name = if ($runningMain) { 'RustEspB.exe' } else { 'RustEsp.exe' }
cmd /c "C:\Users\kian\Desktop\EAC\cheat\rust-esp\build-esp.cmd $name" *> 'C:\Users\kian\Desktop\EAC\cheat\rust-esp\build-log.txt'
$exe = "C:\Users\kian\Desktop\EAC\cheat\rust-esp\$name"
if (-not (Test-Path $exe)) { "BUILD FAILED - keeping old instance"; exit 1 }
"built: $exe @ $((Get-Item $exe).LastWriteTime)"
& 'C:\Users\kian\Desktop\EAC\eac\run-esp-live.ps1' -ExeName $name *> 'C:\Users\kian\Desktop\EAC\eac\esp-live-out.txt'
Start-Sleep -Seconds 8
$others = Get-Process -Name 'RustEsp*' -ErrorAction SilentlyContinue | Where-Object { $_.Path -ne $exe }
if ($others) { $others | Stop-Process -Force -ErrorAction SilentlyContinue; "killed old instances after re-bind" }
