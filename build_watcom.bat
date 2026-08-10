@echo off
cd /d "%~dp0"
set "PRESET=%~1"
if "%PRESET%"=="" set "PRESET=watcom"
cmake --preset %PRESET% || exit /b 1
cmake --build --preset %PRESET% || exit /b 1
ctest --preset %PRESET%
