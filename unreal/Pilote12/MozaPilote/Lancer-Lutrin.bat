@echo off
rem Le lutrin sous Unreal (13 dec. 2026). Souris et clavier. F10 pour quitter.
set UE=C:\Users\conse\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe
start "" "%UE%" "%~dp0MozaPilote.uproject" /Engine/Maps/Entry?game=/Script/MozaPilote.LzModeLutrin -game -windowed -ResX=1920 -ResY=1080
