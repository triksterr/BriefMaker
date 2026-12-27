@echo off
chcp 65001 >nul
setlocal EnableExtensions

REM Run PVS-Studio analysis for the CMake Visual Studio solution.
REM Override PVS_STUDIO_CMD / PLOG_CONVERTER via environment if needed.

if "%PVS_STUDIO_CMD%"=="" set "PVS_STUDIO_CMD=C:\Program Files (x86)\PVS-Studio\PVS-Studio_Cmd.exe"
if not exist "%PVS_STUDIO_CMD%" (
    echo [ERROR] PVS-Studio_Cmd.exe not found: "%PVS_STUDIO_CMD%"
    echo [INFO] Set PVS_STUDIO_CMD or install PVS-Studio.
    exit /b 2
)
for %%D in ("%PVS_STUDIO_CMD%") do set "PVS_DIR=%%~dpD"
if "%PLOG_CONVERTER%"=="" set "PLOG_CONVERTER=%PVS_DIR%PlogConverter.exe"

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
set "SLN=%ROOT%\BriefMaker.sln"
if not exist "%SLN%" set "SLN=%BUILD%\BriefMaker.sln"
set "PLOG=%LOGS%\pvs_%CONFIG%.plog"

if not exist "%SLN%" (
    echo [ERROR] Solution not found: "%ROOT%\BriefMaker.sln" or "%BUILD%\BriefMaker.sln"
    echo [INFO] Run scripts\configure.bat first.
    exit /b 3
)

echo [INFO] Running PVS-Studio (%CONFIG%)...
"%PVS_STUDIO_CMD%" -t "%SLN%" -c "%CONFIG%" -o "%PLOG%"
set "RC=%ERRORLEVEL%"
if "%RC%"=="0" goto :analyzed
if "%RC%"=="256" goto :issues
echo [ERROR] PVS-Studio_Cmd failed, exit code %RC%
exit /b %RC%

:issues
echo [INFO] PVS-Studio: issues found (exit code 256).
goto :analyzed

:analyzed
if exist "%PLOG_CONVERTER%" (
    "%PLOG_CONVERTER%" -o "%LOGS%" -t Txt "%PLOG%" >nul
    if errorlevel 1 echo [WARN] PlogConverter failed, see "%PLOG%".
)
echo [OK] PVS-Studio log: "%PLOG%"
if exist "%PLOG%.txt" echo [OK] PVS-Studio text report: "%PLOG%.txt"
exit /b 0
