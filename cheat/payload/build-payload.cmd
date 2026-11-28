@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

set PL=C:\Users\kian\Desktop\EAC\cheat\payload
set KIT=C:\Program Files (x86)\Windows Kits\10

cl /nologo /c /O1 /GS- /Zl /W3 /kernel /D_AMD64_ /D_WIN64 /D _AMD64_ ^
  /I"%PL%" ^
  /I"%KIT%\Include\10.0.26100.0\km" ^
  /I"%KIT%\Include\10.0.26100.0\shared" ^
  /I"%KIT%\Include\10.0.26100.0\ucrt" ^
  "%PL%\util.c" "%PL%\ntkrn.c" "%PL%\physmem.c" "%PL%\cr3.c" "%PL%\reader.c" "%PL%\scrub.c" "%PL%\comms.c" "%PL%\payload.c" ^
  /Fo"%PL%\obj\\"
if errorlevel 1 goto :err

link /nologo /MACHINE:X64 /NODEFAULTLIB /SUBSYSTEM:NATIVE /ENTRY:DevoEntry ^
  /DRIVER /OPT:REF /OPT:ICF /RELEASE /FIXED:NO ^
  "%PL%\obj\util.obj" "%PL%\obj\ntkrn.obj" "%PL%\obj\physmem.obj" "%PL%\obj\cr3.obj" ^
  "%PL%\obj\reader.obj" "%PL%\obj\scrub.obj" "%PL%\obj\comms.obj" "%PL%\obj\payload.obj" ^
  /LIBPATH:"%KIT%\Lib\10.0.26100.0\km\x64" ntoskrnl.lib ^
  /OUT:"%PL%\devo.sys"
if errorlevel 1 goto :err

echo OK: %PL%\devo.sys
dir "%PL%\devo.sys" | findstr devo
exit /b 0

:err
echo BUILD FAILED
exit /b 1
