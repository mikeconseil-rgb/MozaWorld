@echo off
cd /d "%~dp0"
node tv/tools/coherence.cjs
set "resultat=%errorlevel%"
if "%resultat%"=="0" (echo Controles reussis.) else (echo Echec. Voir le detail ci-dessus.)
pause
exit /b %resultat%
