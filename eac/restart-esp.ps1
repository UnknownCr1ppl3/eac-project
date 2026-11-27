# Restart the ESP while the game is running: the fresh subscribe takes over
# the tracked entry and receives the game's CR3 immediately.
$ErrorActionPreference = 'Continue'
Get-Process dwmsvc -ErrorAction SilentlyContinue | Stop-Process -Force
Start-Sleep -Seconds 2
& powershell -NoProfile -ExecutionPolicy Bypass -File C:\Users\kian\Desktop\EAC\eac\run-esp-live.ps1
