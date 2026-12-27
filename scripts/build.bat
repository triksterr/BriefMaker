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
set "LOG=%LOGS%\build_%CONFIG%.log"

if not exist "%BUILD%\CMakeCache.txt" call "%~dp0configure.bat" "%CONFIG%"
if errorlevel 1 exit /b 1

echo [INFO] Building BriefMaker (%CONFIG%)...
cmake --build "%BUILD%" --config "%CONFIG%" --parallel > "%LOG%" 2>&1
set "RC=%ERRORLEVEL%"
if not "%RC%"=="0" (
    echo [ERROR] Build failed, exit code %RC%. Log: "%LOG%"
    type "%LOG%"
    exit /b %RC%
)

echo [OK] Build succeeded. Log: "%LOG%"
exit /b 0
