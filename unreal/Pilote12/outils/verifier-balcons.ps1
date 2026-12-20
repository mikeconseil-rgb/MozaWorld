# Après compilation de MozaPiloteEditor, lancer ./unreal/Pilote12/outils/verifier-balcons.ps1
# Pour relire uniquement les quatre journaux d'une passe, ajouter -Dossier <chemin>.
# Ajouter -Parcours guet pour les niveaux -7, -3, +3, +7 de la foire.
param(
    [string]$Dossier,
    [string]$Projet = (Join-Path $PSScriptRoot '../MozaPilote/MozaPilote.uproject'),
    [string]$Unreal = $env:UE_ROOT,
    [ValidateSet("balcon","guet")][string]$Parcours = "balcon"
)
$ErrorActionPreference = 'Stop'
$rang = if ($Parcours -eq "guet") { 3 } else { 6 }
$niveaux = @(-7, -$rang, $rang, 7)
if (!$Dossier) {
    $Projet = (Resolve-Path -LiteralPath $Projet).Path
    $version = (Get-Content -Raw -LiteralPath $Projet | ConvertFrom-Json).EngineAssociation
    if (!$Unreal) {
        $Unreal = @("$HOME/Epic Games/UE_$version","$env:ProgramFiles/Epic Games/UE_$version") |
            Where-Object { Test-Path "$_/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" } | Select-Object -First 1
    }
    $editeur = "$Unreal/Engine/Binaries/Win64/UnrealEditor-Cmd.exe"
    if (!(Test-Path $editeur)) { throw 'Indiquer le moteur avec -Unreal' }
    $Dossier = (New-Item -ItemType Directory -Path (Join-Path $env:TEMP ('Balcons-' + [guid]::NewGuid()))).FullName
    Write-Host "Journaux dans $Dossier"
    $ancien = Join-Path (Split-Path $Projet) 'Saved/MzTrajet.txt'
    if (Test-Path $ancien) { Copy-Item $ancien "$Dossier/Trajet-precedent.txt" }
    foreach ($n in $niveaux) {
        $log = Join-Path $Dossier "balcon$n.log"
        $options = @(('"'+$Projet+'"'),'-game','-nullrhi','-unattended','-NoLiveCoding','-nosound',
            '-nosplash','-benchmark','-fps=60','-MzZone=MAR',"-MzNiveau=$n","-MzTrajet=$Parcours",('-abslog="'+$log+'"'))
        $jeu = Start-Process -FilePath $editeur -ArgumentList $options -WindowStyle Hidden -PassThru
        if (!$jeu.WaitForExit(240000)) { throw "Délai dépassé au niveau $n, processus $($jeu.Id) encore actif" }
        if ($jeu.ExitCode) { throw "Erreur Unreal au niveau $n" }
    }
}
# Le rayon horizontal de validation peut accepter un passage sous la plateforme.
# Contrôler séparément le sommet et le retour sur le sol irrégulier.
$culture=[Globalization.CultureInfo]::InvariantCulture
$resultats=foreach($n in $niveaux){
    $journal=Join-Path $Dossier "balcon$n.log"
    $texte=Get-Content -LiteralPath $journal -Raw
    $points=[regex]::Matches($texte,'trajet : etape ([12]) atteinte en ([\d.]+) s : pieds a (-?[\d.]+) m \(attendu (-?[\d.]+)\)')
    $ok=$texte.Contains("debut du parcours $Parcours, niveau $n, 3 etapes") -and
        $texte -match 'FIN du parcours en [0-9]+ s, 0 echec' -and $points.Count -eq 2
    $ecarts=foreach($point in $points){
        [math]::Round([math]::Abs([double]::Parse($point.Groups[3].Value,$culture)-[double]::Parse($point.Groups[4].Value,$culture)),2)
    }
    if($points.Count -eq 2){
        $ok=$ok -and $points[0].Groups[1].Value -eq '1' -and $points[1].Groups[1].Value -eq '2'
        $ok=$ok -and $ecarts[0] -le 0.25 -and $ecarts[1] -le 0.45
    }
    [pscustomobject]@{Niveau=$n;Etapes=$points.Count;EcartsMetres=($ecarts -join ' / ');Detours=([regex]::Matches($texte,'detour a \(')).Count;Valide=$ok}
}
$resultats | Format-Table -AutoSize | Out-Host
if($resultats.Valide -contains $false){throw 'Parcours incomplet ou altitude incorrecte'}
