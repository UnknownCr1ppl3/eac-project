@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

set WD=C:\Users\kian\Desktop\EAC\refs\CheatDriver
set ESP=C:\Users\kian\Desktop\EAC\cheat\rust-esp
set OUT=%1
if "%OUT%"=="" set OUT=dwmsvc.exe

cl /nologo /O2 /EHsc /std:c++20 /MT /D NDEBUG /D _CRT_SECURE_NO_WARNINGS /D UNICODE /D _UNICODE ^
  /I"%ESP%" ^
  /I"%WD%\SKLib\SKLib-v\vcpkg_installed\x64-windows-static\x64-windows-static\include" ^
  /I"%WD%\SharedCheatLibrary" ^
  /I"%WD%\SKLib\phymeme_lib" ^
  /I"%WD%\CheatDriver\include" ^
  /I"C:\Program Files\Microsoft Visual Studio\18\Community\DIA SDK\include" ^
  /I"%WD%\SKLib\SKLib\include" ^
  /I"%WD%\SKLib\Pdbparser" ^
  /I"%WD%\SKLib\SKLib-v\include" ^
  /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\km" ^
  /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\shared" ^
  /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\ucrt" ^
  /I"%WD%\TestLoader" ^
  "%ESP%\esp.cpp" "%WD%\TestLoader\loader.cpp" ^
  /Fe"%ESP%\%OUT%" ^
  /link /LIBPATH:"%WD%\x64\Release" ^
  /LIBPATH:"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\lib\x64" ^
  /LIBPATH:"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\atlmfc\lib\x64" ^
  /LIBPATH:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\km\x64" ^
  /LIBPATH:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\ucrt\x64" ^
  /LIBPATH:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\um\x64" ^
  SKLib.lib Pdbparser.lib physmeme_lib.lib user32.lib gdi32.lib

endlocal

