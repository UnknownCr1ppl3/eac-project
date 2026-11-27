@echo off
rem build-driver.cmd - msbuild the CheatDriver solution with explicit WDK
rem km include/lib paths (the plain vcvars64 environment does not add the
rem WDK km paths, which breaks ntifs.h / BufferOverflowFastFailK.lib).
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
set "INCLUDE=C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\km;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\km\crt;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\shared;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\um;C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\ucrt;%INCLUDE%"
set "LIB=C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\km\x64;C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\um\x64;C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\ucrt\x64;%LIB%"
msbuild "C:\Users\kian\Desktop\EAC\refs\CheatDriver\CheatDriver.sln" /p:Configuration=Release /p:Platform=x64 /m /v:m /nologo
exit /b %ERRORLEVEL%
