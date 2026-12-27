@echo off
REM Запуск интерактивного мастера настройки BriefMaker из корня проекта.
pushd "%~dp0.."
call "%~dp0all-briefs.bat" -Interactive %*
set "RC=%ERRORLEVEL%"
popd
exit /b %RC%
