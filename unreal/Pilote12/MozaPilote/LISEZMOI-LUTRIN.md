# Le lutrin sous Unreal

Porté de la page web (`tv/lutrin/lutrin.js`) le 13 déc. 2026, à la demande « monte le lutrin sur unreal ».
Code : `Source/MozaPilote/Lutrin/` (préfixe `Lz`), à part du pilote des zones (préfixe `Mz`).

- `LzPartie` : les règles seules (règles 1 à 3, bêtes, soutiens par nos tuiles, synergies, IA). Texte des règles : `design/REGLES.md`, section 7.
- `LzPlateau` : le lutrin de bois, les éclats (maillage procédural facetté), les lueurs (liserés, synergies, liens, curseur, cadres), l'étain des bâtiments et des bêtes.
- `LzTitan` : la caméra. `LzHud` : l'interface. `LzSon` : sons synthétisés. `LzModeLutrin` : le mode de jeu.

## Préparer (une fois, et après chaque changement de `Scripts/lz_materiaux.py`)

    UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>\Scripts\lz_materiaux.py" -AllowCommandletRendering

Mondes : `node unreal/Pilote12/outils/exporter-lutrin.js` (depuis la racine du dépôt) refait `unreal/Pilote12/Donnees/lutrin/`.

## Jouer

`Lancer-Lutrin.bat`, ou :

    UnrealEditor.exe MozaPilote.uproject /Engine/Maps/Entry?game=/Script/MozaPilote.LzModeLutrin -game

Clic : viser une tuile, puis choisir une action à droite (ou touches 1 à 4) et toucher la cible. Espace : fin du tour.
ZQSD / WASD / flèches : glisser. Molette : approcher. Clic droit glissé : tourner. Clic du milieu glissé : pousser.
Tab : carte suivante (monde, gestion, rapprochée). Échap : annuler un choix. Page haut / bas : niveau de la tuile visée (essai). F10 : quitter.

Options : `-LzMonde=m-0-13 -LzFaction=Glace -LzRivaux=3 -LzDuree=20`.
Captures : `-LzAuto=6 -LzVue=monde|gestion|proche [-LzChoix] -LzCapture=C:\chemin\image.png` (6 manches jouées par l'ordinateur, image à 9 s, quitte à 11 s).

## Vérifier les départs du lutrin

Depuis la racine, lancer `node unreal/Pilote12/outils/exporter-lutrin.js --check`. Si la banque ou les fiches Web ont changé, relancer sans `--check` pour régénérer les mondes et `citadelles.json`. Déployer ensemble le catalogue, les mondes et le module recompilé.

Sur un monde imposé, le joueur occupe la fleur de sa faction ou la première fleur si sa faction manque. Les autres fleurs sont tirées sans remise pour les 1 à 4 rivaux. Même inoccupées, elles repoussent l’Ombre et leurs Citadelles commencent au niveau zéro. La première Citadelle du joueur prend la fiche de sa faction.

Dans les tests d’automatisation Unreal, lancer `Moza.Lutrin.Departs` pour vérifier chaque monde avec les six factions et les quatre nombres de rivaux.
