param([string]$Dossier, [string[]]$Quoi = @('a','b','c','d','e','f'), [switch]$SansMat)
$p='C:\MozaLave-travail\unreal\Pilote12\MozaPilote'
if (Get-Process | Where-Object { $_.Name -match 'UnrealBuildTool|^cl$|UnrealEditor' }) { "AUTRE COMPILATION EN COURS"; exit 1 }
& "C:\Users\conse\Epic Games\UE_5.9\Engine\Build\BatchFiles\Build.bat" MozaPiloteEditor Win64 Development "-Project=$p\MozaPilote.uproject" -WaitMutex 2>&1 | Select-String -Pattern ' error |error C|Result' | Select-Object -First 20
if ($LASTEXITCODE -ne 0) { exit 1 }
if (-not $SansMat) { & "C:\Users\conse\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$p\MozaPilote.uproject" -run=pythonscript "-script=$p\Scripts\mz_lave.py" -unattended -nosplash -AllowCommandletRendering 2>&1 | Select-String -Pattern 'LogPython: Error|Success -|error\(' | Select-Object -Last 8 }
git -C C:\MozaLave-travail checkout -- unreal/Pilote12/MozaPilote/Config/DefaultEngine.ini 2>$null
& "C:\Users\conse\AppData\Local\Temp\claude\s\961807924202\scratchpad\captures.ps1" -Dossier $Dossier -Quoi $Quoi
