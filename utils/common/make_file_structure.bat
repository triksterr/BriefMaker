@echo off
cd ../../
tree /F /A > ./doc/file_structure.txt

rem Более подробная информация с размерами файлов - PowerShell. 
rem Get-ChildItem -Recurse | Select-Object FullName, Length | Export-Csv -Path structure_detailed.csv

rem pause