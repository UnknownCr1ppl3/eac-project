Get-Process kernemul -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Copy-Item "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run81-payload.log" "C:\Users\kian\Desktop\EAC\eac\" -Force
Copy-Item "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run82-realmods.log" "C:\Users\kian\Desktop\EAC\eac\" -Force
Copy-Item "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run84-realpages.log" "C:\Users\kian\Desktop\EAC\eac\" -Force
Copy-Item "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run85-L5.log" "C:\Users\kian\Desktop\EAC\eac\" -Force
Copy-Item "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run86-nattrace.log" "C:\Users\kian\Desktop\EAC\eac\" -Force
Copy-Item "C:\Users\kian\Desktop\EAC\refs\kevlar-emulator\build-x64\Release\run88-exitfn.log" "C:\Users\kian\Desktop\EAC\eac\" -Force
"logs archived"
