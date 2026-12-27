REM @echo off
rem Create File_structure.md en ASCII.
where python >nul 2>nul
if errorlevel 1 (
    echo [ERROR] Python was not found in PATH.
    echo [ERROR] Install Python or fix PATH.
    exit /b 3
)

rem --- 1. Каталог, в котором лежит сам скрипт ---
set "SCRIPT_DIR=%~dp0"
set "PRJ_PATH_FILE=%SCRIPT_DIR%..\..\doc\prj_path.txt"

rem --- 3. Чтение первой непустой строки из prj_path.txt ---
set "PRJ_PATH="
for /f "usebackq delims=" %%L in ("%PRJ_PATH_FILE%") do (
    if not defined PRJ_PATH ( set "PRJ_PATH=%%L" )
)

rem --- 4. Удаление обрамляющих пробелов и кавычек ---
if defined PRJ_PATH (
    set "PRJ_PATH=%PRJ_PATH:"=%"
    for /f "tokens=* delims= " %%A in ("%PRJ_PATH%") do set "PRJ_PATH=%%A"
)

if not defined PRJ_PATH (
    echo [ERROR] prj_path.txt is empty.
    exit /b 3
)

rem --- 6. Переход в каталог проекта и запуск ---
cd /d "%PRJ_PATH%"
if errorlevel 1 (
    echo [ERROR] Cannot cd to: %PRJ_PATH%
    exit /b 3
)

if not exist %~dp0gen_file_structure.py (
    echo [ERROR] gen_file_structure.py not found.
    exit /b 3
)
python %~dp0gen_file_structure.py

rem pause

exit /b %ERRORLEVEL%

