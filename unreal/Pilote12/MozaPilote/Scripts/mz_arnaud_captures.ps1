param([string]$Dossier, [string[]]$Quoi = @('face','troisquart','dos','tir','cratere'), [string]$Extra = '', [string]$Lieu = '')
$p='C:\MozaLave-travail\unreal\Pilote12\MozaPilote'; New-Item -ItemType Directory -Force $Dossier | Out-Null
$plans = [ordered]@{
 'face'       = '-MzArnaud -MzTroisieme -MzOrbite=0 -MzDistCam=260';
 'troisquart' = '-MzArnaud -MzTroisieme -MzOrbite=40 -MzDistCam=260';
 'dos'        = '-MzArnaud -MzTroisieme -MzOrbite=180 -MzDistCam=300';
 'tir'        = '-MzArnaud -MzTroisieme -MzLaserEssai -MzVueTir -MzDuree=9.1';
 'cratere'    = '-MzArnaud -MzTroisieme -MzLaserEssai -MzVueTir -MzDuree=10.6';
 'heros'      = '-MzTroisieme -MzOrbite=0 -MzDistCam=300';
 'bascule'    = '-MzArnaud -MzBascule -MzTroisieme -MzOrbite=30 -MzDistCam=320';
 'saut-h1'    = '-MzTroisieme -MzSautEssai=1 -MzDuree=12';
 'saut-h3'    = '-MzTroisieme -MzSautEssai=3 -MzDuree=14';
 'saut-a1'    = '-MzArnaud -MzTroisieme -MzSautEssai=1 -MzDuree=12';
 'saut-a3'    = '-MzArnaud -MzTroisieme -MzSautEssai=3 -MzDuree=14'
}
foreach ($k in $Quoi) { $a=$plans[$k]; Remove-Item "$p\Saved\MzTrajet.txt" -ErrorAction SilentlyContinue
 $pr=Start-Process "C:\Users\conse\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" -ArgumentList "`"$p\MozaPilote.uproject`" -game -windowed -ResX=1920 -ResY=1080 -nosplash $Lieu $a $Extra -MzCapture=$Dossier\$k.png" -PassThru
 if (-not $pr.WaitForExit(300000)) { "$k trop long"; $pr.Kill() }
 if ($k -like 'saut*' -and (Test-Path "$p\Saved\MzTrajet.txt")) { "$k :"; Get-Content "$p\Saved\MzTrajet.txt" } }
Get-ChildItem $Dossier -Filter *.png | Select-Object Name,Length
