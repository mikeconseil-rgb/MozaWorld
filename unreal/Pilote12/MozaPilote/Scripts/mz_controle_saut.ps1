# Contrôle de l'axe du rayon en conditions de rendu, dans un dossier neuf.
param([string]$Unreal = $env:UE_ROOT, [ValidateRange(24,120)][int]$Images = 30,
    [ValidateSet("Vol","Pas","Mur")][string]$Scenario = "Vol",
    [ValidateRange(-180,180)][int]$CapPas = 90)
$ErrorActionPreference = 'Stop'
$Projet = (Resolve-Path (Join-Path $PSScriptRoot '..\MozaPilote.uproject')).Path
$Version = (Get-Content -Raw $Projet | ConvertFrom-Json).EngineAssociation
if (!$Unreal) {
    $Unreal = @("$env:USERPROFILE\Epic Games\UE_$Version", "$env:ProgramFiles\Epic Games\UE_$Version") |
        Where-Object { Test-Path "$_\Engine\Binaries\Win64\UnrealEditor.exe" } | Select-Object -First 1
}
$Editeur = "$Unreal\Engine\Binaries\Win64\UnrealEditor.exe"
if (!(Test-Path $Editeur)) { throw "Indiquez le dossier UE_$Version avec -Unreal." }
$Essai = Join-Path (Split-Path $Projet) ("Saved\ControleSaut\" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Essai | Out-Null
$Journal = Join-Path $Essai 'Controle.log'
$Options = @(('"' + $Projet + '"'), '-game','-RenderOffscreen','-windowed','-ResX=1280','-ResY=720',
    '-nosplash','-unattended','-nosound','-NoP4','-NoScreenMessages','-benchmark',"-fps=$Images",
    '-MzSansTexte','-MzTroisieme','-MzArnaud','-MzDuree=9','-MzRafale',
    ('-MzCapture="' + $Essai + '\' + $Scenario + '.png"'),('-abslog="' + $Journal + '"'))
switch ($Scenario) {
    Vol { $Options += @('-MzPortrait=68','-MzVisee','-MzLaserEssai','-MzSautEssai=1') }
    Pas { $Options += @('-MzPortrait=12','-MzVisee','-MzLaserEssai','-MzMarcheVisee',"-MzCapPas=$CapPas") }
    Mur { $Options += @('-MzPortrait=68','-MzCadre=360','-MzImpulsion','-MzCouvert') }
}
$Processus = Start-Process -FilePath $Editeur -ArgumentList $Options -WindowStyle Hidden -PassThru
$Processus.WaitForExit()
if ($Processus.ExitCode -ne 0) { throw "Erreur Unreal. Voir $Journal" }
$Log = Get-Content -Raw $Journal
if ($Log -match 'missing usage flag MorphTargets|Failed to compile Material|Shader compilation failures|Ensure condition failed') {
    throw "Materiau ou moteur en erreur. Voir $Journal"
}
if ($Log -notmatch 'Atelier TenueArnaud [^\r\n]+Clignement [^\r\n]*Souffle [^\r\n]*Concentration [^\r\n]*Flexion [^\r\n]*Detente') {
    throw "Expressions ou mouvements de main absents. Voir $Journal"
}
if ($Scenario -eq 'Vol' -and ($Log -notmatch 'Essai saut depart' -or $Log -notmatch 'reception t=')) {
    throw "Sequence de saut incomplete. Voir $Journal"
}
if ($Scenario -eq 'Mur') {
    if ($Log -notmatch 'Essai couvert cible=[\d.]+ m impact=[\d.]+ m muret=1' -or
        $Log -notmatch 'Essai laser charge 0.05 .+obstacle 1 cratere 0' -or
        $Log -notmatch 'Essai tir ordre=6\.\d+ emission=[67]\.\d+ poids=1\.00 animation=1') {
        throw "Obstacle ignore ou tir premature. Voir $Journal"
    }
} elseif ($Log -notmatch 'Essai laser charge 1\.00' -or $Log -notmatch 'Essai laser charge 0\.05' -or
    $Log -notmatch 'Essai tir ordre=7\.\d+ emission=7\.\d+ poids=1\.00 animation=1') {
    throw "Charge ou visee incomplete. Voir $Journal"
}
$Mesures = [regex]::Matches($Log,'Essai canon t=[67]\.\d+ ecart=([\d.]+) cm angle=([\d.]+) deg')
if ($Mesures.Count -lt [math]::Floor(.12*$Images)) { throw "Rayon trop court. Voir $Journal" }
function Get-MaximumObserve([int]$Indice) {
    ($Mesures | ForEach-Object { [double]::Parse($_.Groups[$Indice].Value,[cultureinfo]::InvariantCulture) } |
        Measure-Object -Maximum).Maximum
}
$Ecart = Get-MaximumObserve 1
$Angle = Get-MaximumObserve 2
if ($Ecart -gt 0.2 -or $Angle -gt 1) { throw "Deviation $Ecart cm et $Angle degres. Voir $Journal" }
$Nombre = @(Get-ChildItem $Essai -Filter "${Scenario}_*.png").Count
if ($Nombre -lt [math]::Floor($Images * 2.7)) { throw "Images manquantes. Voir $Essai" }
Write-Output "$Scenario, $Nombre images, ecart maximal $Ecart cm, deviation maximale $Angle degres. Examiner le contact du cristal et du faisceau dans $Essai."
