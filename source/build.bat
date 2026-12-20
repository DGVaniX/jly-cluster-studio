@echo off
rem Builds the emulator. Needs Visual Studio 2019 with C++ tools.
setlocal
cd /d "%~dp0"
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set "QT=%~dp0..\tools\qt\5.14.2\msvc2017_64\bin"
if not exist build mkdir build
cd build
rem the version number is compiled in: never reuse what was built with an older one
del /q Makefile main.obj moc_updater.obj moc_updater.cpp >nul 2>nul
"%QT%\qmake.exe" ..\host.pro || exit /b 1
nmake /nologo || exit /b 1
rem A running copy cannot be overwritten, but it can be renamed
del /q "%~dp0..\emulator\old-*.exe" >nul 2>nul
if exist "%~dp0..\emulator\ClusterStudio.exe" ren "%~dp0..\emulator\ClusterStudio.exe" old-%RANDOM%.exe
copy /y ClusterStudio.exe "%~dp0..\emulator\" >nul || exit /b 1
del /q "%~dp0..\emulator\old-*.exe" >nul 2>nul
"%QT%\windeployqt.exe" --release --no-translations --qmldir "%~dp0." "%~dp0..\emulator\ClusterStudio.exe" >nul
