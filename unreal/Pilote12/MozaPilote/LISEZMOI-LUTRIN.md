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

Options : `-LzMonde=m-0-10 -LzFaction=Glace -LzRivaux=3 -LzDuree=20`.
Captures : `-LzAuto=6 -LzVue=monde|gestion|proche [-LzChoix] -LzCapture=C:\chemin\image.png` (6 manches jouées par l'ordinateur, image à 9 s, quitte à 11 s).

## Contrôle avant fusion (17 déc. 2026)

L'export est maintenant strict : 19 mondes de la banque web, chacun avec cinq fleurs de factions distinctes et de vrais Antres, Donjons et Citadelles ; une voisine logique par paire de tuiles. Un départ incompatible (faction absente ou trop de rivaux) est refusé, plutôt que de donner une fleur d'une autre faction. Le menu liste les factions présentes et joue un son de refus si l'on tente un départ impossible.

À la racine du dépôt :

    node unreal/Pilote12/outils/exporter-lutrin.js --check
    node unreal/Pilote12/outils/test-lutrin.js
    node --check tv/lutrin/lutrin.js

Sous Unreal, compiler le projet, puis exécuter dans Session Frontend / Automation les tests `MozaWorld.Lutrin.DepartFaction` et `MozaWorld.Lutrin.TrajetCreatures`. Vérifier ensuite le menu et les trois vues en jouant au moins 10 manches, avec un Antre neutre dont le Donjon est capturé et un Antre actif attaquant un Donjon adverse. Tester une fin de partie sur la fiche d'un Donjon.

La passe ne prétend pas achever la liaison promenade/lutrin, la sauvegarde Unreal et le retour du niveau depuis une zone, ni la parité complète des illustrations et de l'interface. Ne pas valider le rendu, les performances ou les tests C++ sans les avoir exécutés dans l'éditeur.
