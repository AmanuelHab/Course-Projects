@echo off
cd /d "%~dp0"
"C:\Program Files\mingw64\bin\mingw32-make.exe" run
if errorlevel 1 pause
