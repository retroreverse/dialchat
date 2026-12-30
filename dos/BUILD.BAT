@echo off
rem Native DOS build script for dialchat (DIALCHAT.DLL)
rem No Python required. Override tool paths via environment variables:
rem   set BC_DIR=C:\BC45
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB
rem   set PHAR_DIR=C:\PHARLAP

if "%BC_DIR%"=="" set BC_DIR=C:\BC45
if "%WG_INC%"=="" set WG_INC=C:\WGSDEV\INC
if "%WG_LIB%"=="" set WG_LIB=C:\WGSDEV\LIB
if "%PHAR_DIR%"=="" set PHAR_DIR=C:\PHARLAP

if not exist obj mkdir obj
if not exist out mkdir out

echo Building DOS target DIALCHAT.DLL using %BC_DIR%\BIN\BCC.EXE ...
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -ISRC -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj SRC\DIALCHAT.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -ISRC -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj SRC\DIALXLT.C
if errorlevel 1 goto fail

%BC_DIR%\BIN\TLINK.EXE /Tw /c /C /m /n obj\DIALCHAT.obj + obj\DIALXLT.obj, out\DIALCHAT.DLL, out\DIALCHAT.map, %WG_LIB%\wgserver.lib %WG_LIB%\galgsbl.lib %BC_DIR%\LIB\cl.lib, SRC\DIALCHAT.DEF
if errorlevel 1 goto fail
echo SUCCESS: Built out\DIALCHAT.DLL
goto end

:fail
echo ERROR: DOS build of DIALCHAT.DLL failed.
exit /b 1

:end
