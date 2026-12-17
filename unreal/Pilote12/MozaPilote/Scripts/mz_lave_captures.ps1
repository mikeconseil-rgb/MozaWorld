param([string]$Dossier, [string[]]$Quoi = @('a','b','c','d','e','f'), [string]$Extra = '')
$p='C:\MozaLave-travail\unreal\Pilote12\MozaPilote'; New-Item -ItemType Directory -Force $Dossier | Out-Null
$plans = [ordered]@{
 'a' = @('a-depart', '-MzLave -MzTroisieme');
 'b' = @('b-lac-d-en-haut', '-MzLave -MzLaveVue=60 -MzLaveHaut=30 -MzTangage=-40');
 'c' = @('c-tourbillon', '-MzLave -MzLaveVue=84 -MzLaveHaut=8 -MzTangage=-30');
 'd' = @('d-fete-arnaud', '-MzLave -MzLaveFete -MzTroisieme');
 'e' = @('e-rasant-plateforme', '-MzLave -MzLaveSur=86.6 -MzTroisieme -MzTangage=-6');
 'f' = @('f-niveau-m7', '-MzZone=RES345 -MzNiveau=-7 -MzLave -MzLaveSur=66 -MzTroisieme -MzTangage=-10')
}
foreach ($k in $Quoi) { $r=$plans[$k]; $pr=Start-Process "C:\Users\conse\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" -ArgumentList "`"$p\MozaPilote.uproject`" -game -windowed -ResX=1920 -ResY=1080 -nosplash $($r[1]) $Extra -MzCapture=$Dossier\$($r[0]).png" -PassThru; if (-not $pr.WaitForExit(300000)) { "$k trop long"; $pr.Kill() } }
Get-ChildItem $Dossier -Filter *.png | Select-Object Name,Length
