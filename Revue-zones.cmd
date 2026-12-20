@echo off
cd /d "%~dp0"
node tv/tools/audit-zones.cjs --html "%TEMP%\MozaWorld-zones.html"
if errorlevel 1 (
 pause
 exit /b 1
)
start "" "%TEMP%\MozaWorld-zones.html"
