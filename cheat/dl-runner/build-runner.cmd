@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

set MP=C:\Users\kian\Desktop\EAC\cheat\mapper
set RN=C:\Users\kian\Desktop\EAC\cheat\dl-runner

cl /nologo /O2 /EHsc /std:c++17 /W3 /D _CRT_SECURE_NO_WARNINGS ^
  /I"%MP%" /I"C:\Users\kian\Desktop\EAC\cheat\payload" ^
  "%RN%\runner.cpp" "%MP%\AmdMap.cpp" "%MP%\AmdBackend.cpp" "%MP%\ServiceUtils.cpp" ^
  /Fe"%RN%\devo-runner.exe" ^
  /link /LIBPATH:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\um\x64" ^
  setupapi.lib cfgmgr32.lib psapi.lib advapi32.lib shell32.lib user32.lib
if errorlevel 1 goto :err

echo OK: %RN%\devo-runner.exe
exit /b 0

:err
echo BUILD FAILED
exit /b 1
