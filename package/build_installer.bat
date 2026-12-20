@echo off
rem Builds the setup stub and the launcher. Needs Visual Studio 2019 with C++ tools.
setlocal
cd /d "%~dp0"
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
rc /nologo /fo installer.res installer.rc || exit /b 1
cl /nologo /O2 /MT /EHsc /DUNICODE /D_UNICODE installer.cpp installer.res /link /SUBSYSTEM:WINDOWS || exit /b 1
cl /nologo /O2 /MT /EHsc /DUNICODE /D_UNICODE launcher.cpp installer.res /Fe:launcher.exe /link /SUBSYSTEM:WINDOWS || exit /b 1
del installer.obj launcher.obj installer.res
