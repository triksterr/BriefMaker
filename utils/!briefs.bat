@echo off
REM Перегенерация брифов BriefMaker для src/ в doc/code/ по .briefmaker.json.
pushd "%~dp0.."
call "%~dp0all-briefs.bat" %*
set "RC=%ERRORLEVEL%"
popd
exit /b %RC%
