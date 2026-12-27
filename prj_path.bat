@echo off

REM Создание файла doc\prj_path.txt c полным путём в корень проекта.
REM Запускать из корня проекта. 

setlocal

set "p=%~dp0"
set "p=%p:\=/%"                     & rem заменить \ на /
if "%p:~-1%"=="/" set "p=%p:~0,-1%" & rem убрать завершающий /

>doc\prj_path.txt echo(%p%

endlocal