# Depuis le dossier MozaPilote : .\Scripts\mz_exploration.ps1 -Mode Robot
param(
    [ValidateSet('Exploration','Lave','Robot','Ascensions')]
    [string]$Mode = 'Exploration',
    [string]$Unreal = $env:UE_ROOT,
    [switch]$Compiler
)
$ErrorActionPreference = 'Stop'
$Projet = (Resolve-Path (Join-Path $PSScriptRoot '..\MozaPilote.uproject')).Path
$Version = (Get-Content -Raw $Projet | ConvertFrom-Json).EngineAssociation
if (!$Unreal) {
    $Unreal = @("$env:USERPROFILE\Epic Games\UE_$Version", "$env:ProgramFiles\Epic Games\UE_$Version") |
        Where-Object { Test-Path "$_\Engine\Binaries\Win64\UnrealEditor.exe" } | Select-Object -First 1
}
$Editeur = "$Unreal\Engine\Binaries\Win64\UnrealEditor.exe"
if (!(Test-Path $Editeur)) { throw "Indiquez le dossier UE_$Version avec -Unreal." }
if ($Compiler) {
    & "$Unreal\Engine\Build\BatchFiles\Build.bat" MozaPiloteEditor Win64 Development "-Project=$Projet" -WaitMutex -NoHotReloadFromIDE
    if ($LASTEXITCODE -ne 0) { throw "Echec de compilation" }
}
$Options = @(('"' + $Projet + '"'), '-game', '-nosplash')
if ($Mode -eq 'Lave') { $Options += '-MzLave' }
if ($Mode -eq 'Ascensions') {
    $Journal = Join-Path (Split-Path $Projet) 'Saved/Logs/Ascensions.log'
    $Debut = [datetime]::UtcNow
    $Options += @('-MzTestAscensions','-nullrhi','-benchmark','-fps=60','-unattended','-nosound',('-abslog="' + $Journal + '"'))
    $Test = Start-Process -FilePath $Editeur -ArgumentList $Options -WindowStyle Hidden -PassThru
    if (!$Test.WaitForExit(240000)) { throw 'Délai dépassé. Vérifier le journal Ascensions.log.' }
    if ($Test.ExitCode -ne 0 -or !(Test-Path $Journal) -or (Get-Item $Journal).LastWriteTimeUtc -lt $Debut) {
        throw 'Essai interrompu ou journal absent.'
    }
    $Resultat = Get-Content -Raw $Journal
    if ($Resultat -notmatch 'ASCENSIONS_OK' -or $Resultat -match 'ASCENSIONS_ECHEC') {
        throw 'Réception manquée. Voir Saved/Logs/Ascensions.log.'
    }
    Select-String -Path $Journal -Pattern 'ASCENSIONS_OK' | ForEach-Object { $_.Line }
    return
}
if ($Mode -ne 'Robot') {
    Start-Process -FilePath $Editeur -ArgumentList $Options
    return
}
$Journal = Join-Path (Split-Path $Projet) 'Saved\MzLave.txt'
$Debut = [datetime]::UtcNow
$Options += @('-MzLaveRobot','-nullrhi','-benchmark','-fps=60','-unattended','-nosound')
$Test = Start-Process -FilePath $Editeur -ArgumentList $Options -WindowStyle Hidden -PassThru
if (!$Test.WaitForExit(600000)) {
    $Test.Kill()
    throw "Le robot a depasse dix minutes."
}
if ($Test.ExitCode -ne 0 -or !(Test-Path $Journal) -or (Get-Item $Journal).LastWriteTimeUtc -lt $Debut) {
    throw "Essai interrompu ou journal absent. Voir Saved\Logs."
}
$Resultat = Get-Content -Raw $Journal
if ($Resultat -notmatch 'REUSSI' -or $Resultat -notmatch 'FIN' -or $Resultat -match 'ECHEC') {
    throw "Traversee non validee. Voir $Journal"
}
Select-String -Path $Journal -Pattern 'REUSSI' | ForEach-Object { $_.Line }
