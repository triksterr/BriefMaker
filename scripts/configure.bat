@echo off
chcp 65001 >nul
setlocal EnableExtensions

set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Debug"
if /I not "%CONFIG%"=="Debug" if /I not "%CONFIG%"=="Release" (
    echo [ERROR] Usage: %~nx0 [Debug^|Release]
    exit /b 2
)

for %%I in ("%~dp0..") do set "ROOT=%%~fI"
set "BUILD=%ROOT%\build"
set "LOGS=%BUILD%\logs"
if not exist "%LOGS%" mkdir "%LOGS%"
set "LOG=%LOGS%\configure.log"

echo [INFO] Configuring BriefMaker (%CONFIG%)...
cmake -S "%ROOT%" -B "%BUILD%" -G "Visual Studio 17 2022" -A x64 > "%LOG%" 2>&1
set "RC=%ERRORLEVEL%"
if not "%RC%"=="0" (
    echo [ERROR] CMake configure failed, exit code %RC%. Log: "%LOG%"
    type "%LOG%"
    exit /b %RC%
)

echo [OK] Configured. Log: "%LOG%"
exit /b 0
