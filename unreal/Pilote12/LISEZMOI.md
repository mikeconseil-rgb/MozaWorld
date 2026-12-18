# Pilote Unreal : les douze zones de départ

Demande de l'utilisateur du 12 déc. 2026 : « je voudrais créer un pilote avec unreal. pourrais tu créer un 12 de zones vers unreal ? »

## Jouer sous Windows avec Unreal Engine 5.9

Depuis le dossier `MozaPilote`, ouvrir PowerShell et lancer la première commande pour compiler le projet C++ et explorer les zones. Fermer le jeu avant de recompiler.

```powershell
.\Scripts\mz_exploration.ps1 -Compiler
.\Scripts\mz_exploration.ps1 -Mode Lave
.\Scripts\mz_exploration.ps1 -Mode Robot
```

Le lanceur cherche le moteur dans les dossiers Epic Games de l’utilisateur et de Program Files. Pour une installation personnalisée, ajouter `-Unreal "D:\Epic Games\UE_5.9"`.

**F1 ou Menu** affiche les commandes, les pôles et le texte du palier. La jauge sous le nom du territoire suit son évolution entre −7 et +7. Les trois marques près du nom du héros indiquent les sauts disponibles.

**L ou croix droite** ramène au départ du parcours de lave et remet le chrono à zéro. Les chutes restent comptabilisées pendant les nouvelles tentatives. Le chrono démarre en entrant sur le lac. Le mode Robot traverse le parcours sans rendu à pas fixe de 1/60 s et vérifie le journal `Saved/MzLave.txt`. Il ne mesure pas les performances graphiques.

Pour vérifier les commandes, incliner légèrement le stick gauche, puis à fond et en diagonale. Tester le retour de caméra en longeant un mur. Sur le lac, faire une chute puis repartir, vérifier les sauts et le chrono, puis essayer L en pleine course. L’option `-MzSansTexte` masque l’interface pour les captures.

## Les ascensions et les sceaux de Zima

**F2** mène aux moulins de Gramir, **F3** à la porte de Teoco et **F4** aux orgues de Zima. Alignez la caméra sur la prochaine étoile puis sautez en avançant. Chacun des trois sentiers comprend sept réceptions. Chaque degré de transformation du territoire déploie une étoile supplémentaire. La couleur indique le pôle du territoire. Les ornements environnants restent traversables.

**L** ramène au parcours de lave. Une première traversée réussie allume deux sceaux sur le portique. Le jeu conserve le meilleur temps local dans `Saved/ZimaRecord.txt`. Passer en vol interrompt la tentative. Les essais du robot et la scène de fête de démonstration ne mettent pas à jour ce record.

Depuis MozaPilote, lancer `.\Scripts\mz_exploration.ps1 -Mode Ascensions` pour contrôler les vingt et un appuis aux quinze niveaux de chaque zone, sans rendu. Le robot passe par les commandes de déplacement et de saut du marcheur et doit effectivement se poser sur chaque appui.

Pour comparer les douze territoires dans Unreal, utiliser `-game -RenderOffscreen -windowed -ResX=1280 -ResY=720 -MzSansTexte -MzAtlas -MzCapture=C:/Temp/Monde.png` avec un dossier de sortie existant. Chaque territoire produit trois vues aux niveaux −7, 0 et +7.

## Déplacements et laser

Le Voyageur et Arnaud partagent les mêmes commandes. H ou LB permet de changer de personnage. F1 ou Menu affiche les commandes.

| Action | Clavier et souris | Manette |
|---|---|---|
| Se déplacer | ZQSD, WASD ou flèches | Stick gauche |
| Courir | Maj | RT |
| Sauter, puis enchaîner jusqu’à deux sauts en l’air | Espace | A |
| Viser avec Arnaud | Clic droit maintenu | LT |
| Tirer avec Arnaud | Relâcher le clic gauche ou E | Relâcher RB ou Y |
| Voler | F | Croix gauche |
| Revenir au départ du lac | L | Croix droite |

La vitesse au sol atteint 5 m/s et le sprint 8,8 m/s. La visée et la charge limitent la course à 2,6 m/s. L’élan reste orienté dans le monde si on tourne la caméra. Le freinage est plus fort au sol qu’en l’air. Un appui dans les 95 ms après avoir quitté un rebord conserve le saut initial. Si la réserve est épuisée, le jeu mémorise un appui pendant 120 ms avant l’atterrissage.

Un clic bref déclenche une impulsion au relâchement. Maintenir pendant 0,85 s donne la pleine charge. Le trait sur la jauge marque 35 %, le seuil de déformation du terrain. La cible suit le réticule, avec un contrôle du trajet depuis l’arme pour les obstacles proches. Les bâtiments sont protégés par un test de proximité. Un impact trop proche du héros ou du bord de zone ne creuse pas. La récupération dure entre 0,19 et 0,70 s. Le tir ne blesse aucun personnage.

## Fabrication des personnages et contrôle du tir

Le pilote utilise les squelettes d’origine et les ressources prêtes à jouer de `Content/MozaPilote/Tenues`. Le maillage du corps s’arrête sous la manchette. La tenue porte la main, les cinq doigts et, chez Arnaud, le lance-lumière. Le poignet est articulé. La clé de forme `Flexion` replie les doigts libres pendant l’appel, la course et la réception. Chez Arnaud, `Detente` entraîne l’index et le levier pendant la charge. Les doigts n’ont pas de squelette indépendant.

Les visages sont construits dans `visages.py`. Les iris, les reflets et les cils suivent la surface de la joue et du front. Les clés `Clignement` et `Concentration` animent les paupières, la bouche et les sourcils. La clé `Souffle` déplace la cape, sa broderie et les pans des écharpes selon la vitesse et le saut. Le regard se décale au repos. Le bas de la cape possède une seconde déformation `Ressac` pilotée par un ressort amorti, et les deux basques suivent les cuisses. Les courbes sont portées par le maillage qui pilote la pose pour que les tenues liées les reçoivent. `M_Atelier` doit être enregistré avec la prise en charge des cibles de morphing.

Le post-traitement `M_Encre` combine les écarts de profondeur et les contrastes locaux. Pour comparer le même cadre, utiliser `-MzSansEncre` ou régler `-MzEncre=0.8`. Le matériau des personnages conserve ses aplats indépendamment de ce réglage.

Les huit clips de visée mobile couvrent les directions à intervalles de 45°. Le mélange suit la direction du déplacement réel. Le pied directeur lève la pointe, le pied suiveur rase le sol. Le rayon est aligné en résolvant la rotation autour de l’épaule avec la hauteur du cristal au-dessus du poignet. Le recul s’applique le long de l’axe corrigé.

Le saut suit la vitesse verticale du personnage. Le recul, le balancier du bras libre et la pose des jambes sont évalués séparément. Les poses de réception utilisent les longueurs de cuisse et de tibia propres au héros pour conserver les appuis sur sol plat. Le calcul est fait à la création des clips dans Blender. Le tir est validé après évaluation du squelette, puis la lumière suit le canon en conservant la première cible. Chaque impulsion modifie le terrain au plus une fois.

### Refaire les ressources

1. Dans `outils/blender`, exécuter `corps.py`, `tenues.py`, puis `visee.py` avec Blender 5.3. Exemple de commande PowerShell avec Blender dans le PATH.

```powershell
foreach ($script in 'corps.py','tenues.py','visee.py') {
    blender --background --factory-startup --python-exit-code 1 --python $script -- (Resolve-Path export).Path
    if ($LASTEXITCODE) { throw "Echec Blender $script" }
}
```

2. Depuis `MozaPilote`, lancer les scripts Python Unreal dans le projet compilé. Le matériau de tissu, de cuir et de métal martelé exige un moteur de rendu actif. Les textures intermédiaires sont générées dans `Saved/Atelier`. Conserver les matériaux de peau et les squelettes du dossier `Heros`.

```powershell
foreach ($script in 'mz_lave.py','mz_flocons.py','mz_atelier.py','mz_encre.py','mz_tenues.py','mz_visee.py') {
    & "$env:UE_ROOT\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" (Resolve-Path MozaPilote.uproject).Path -run=pythonscript "-script=$((Resolve-Path Scripts/$script).Path)" -AllowCommandletRendering -RenderOffscreen -unattended -nosound -NoP4
    if ($LASTEXITCODE) { throw "Echec Unreal $script" }
}
```

3. Depuis le même dossier, lancer `.\Scripts\mz_controle_saut.ps1`. Le script vérifie les événements du tir aérien et la distance entre la base du rayon et la bouche du canon calculée à partir du poignet. Examiner également les images car le test numérique ne détecte pas un décalage du cristal dans le modèle.

Le contrôle `-Scenario Mur` simule une impulsion derrière un obstacle. L’option `-Scenario Pas -CapPas -90` déclenche un tir en se déplaçant vers la gauche. `-Images 60` rejoue la scène à 60 pas par seconde. Les fichiers sont consignés dans `Saved/ControleSaut`. Le test vérifie les journaux et le nombre de captures, sans juger la qualité graphique.

Pour un contrôle visuel manuel, lancer l’éditeur avec le projet, `-game -MzTroisieme -MzSansTexte -MzCapture=<chemin absolu.png> -MzDuree=9 -benchmark -fps=30`, puis choisir un scénario.

| Scénario | Paramètres supplémentaires |
|---|---|
| Sept angles du Voyageur | `-MzPlanche` |
| Arnaud au repos ou en visée | `-MzPlanche -MzArnaud` avec ou sans `-MzVisee` |
| Portrait du Voyageur | `-MzOrbite=22 -MzGrosPlan=73` |
| Paupières fermées | `-MzArnaud -MzOrbite=14 -MzGrosPlan=92 -MzYeuxFermes` |
| Tir bref depuis le repos | `-MzRafale -MzPortrait=68 -MzImpulsion` |
| Tir bref derrière un muret de test | `-MzRafale -MzPortrait=68 -MzCadre=360 -MzImpulsion -MzCouvert` |
| Saut sans tir | `-MzRafale -MzPortrait=60 -MzSautEssai=1` |
| Saint-David au départ, Mémoire ou Oubli | `-MzZone=CIT -MzVue=depart -MzNiveau=7` ou `-MzNiveau=-7` |
| Peinture des bouviers | `-MzLave -MzLaveVue=11 -MzLaveCote=-10 -MzLaveHaut=5 -MzTourne=74 -MzTangage=9` |

Le pas fixe facilite les comparaisons de poses et ne mesure pas les performances.

## Historique du prototype

## Les douze zones (choix de Claude)
Le territoire de départ du monde classique : douze zones voisines, qui couvrent les cinq types.

| Id | Nom | Type | Pôles (- / +) |
|---|---|---|---|
| CIT | Saint-David-de-Falardeau, la Sorcière des ruines | Citadelle | Oubli / Mémoire |
| DON | Le Puits des Neuf Édits | Donjon | Tyrannie / Liberté |
| RES | Les Chinampas Dérivantes de Tezcamixtli | Ressource | Folie / Raison |
| ANT | L'Exarchat des Lucioles | Antre | Nuit / Aurore |
| MAR | La Foire de Givrecloche | Assemblée | Brume / Clarté |
| RES122 | Le Récif de Cezo | Ressource | Pénurie / Abondance |
| DON045 | La Taïga de Kobor | Donjon | Mensonge / Vérité |
| RES345 | Le Canyon de Zima | Ressource | Pénurie / Abondance |
| RES212 | La Steppe de Gramir | Ressource | Pénurie / Abondance |
| ANT120 | L'Oasis de Maulu | Antre | Glace / Feu |
| RES079 | Les Ruines de Teoco | Ressource | Pénurie / Abondance |
| RES227 | Les Dunes de Balo | Ressource | Pénurie / Abondance |

## Contenu de `Donnees/`
- `zones.json` : pour chaque zone son nom, type, pôles, récit, textes des cinq paliers, polygone (mètres), centre, et l'ambiance (ciel, soleil, brume) aux niveaux -7, -4, 0, +4, +7.
- `<ID>/relief_m7.png … relief_p7.png` : relief en PNG 16 bits, un pixel = 2,5 m, 0 = -64 m, 65535 = +448 m.
- `<ID>/couleur_m7.png … couleur_p7.png` : teinte du sol de la version web, même grille. Sert de guide de peinture, pas de texture finale.
- `<ID>/masque.png` : intérieur du polygone de la zone.
- `planche-couleurs.png` : les douze zones (lignes) aux cinq niveaux (colonnes).
- `exporter-zones.js` : le script qui a produit ces fichiers (Playwright, depuis `tv/index.html`).

Les peintures existantes (`tv/img/zones/`) couvrent CIT, DON, RES, ANT, MAR, DON045 et ANT120 ; elles serviront d'écran de zone et de référence de style.

## Plan
1. Installer Unreal Engine 5 et Visual Studio 2022 sur ZEUS (à faire par l'utilisateur, compte Epic).
2. Projet `E:\claude\unreal\MozaPilote` (C++, Third Person). Chaque zone est un maillage dynamique construit à partir des reliefs, avec collision ; le niveau de la zone mélange deux reliefs voisins, donc le sol bouge en jeu de -7 à +7.
3. Ambiance par zone et par niveau (ciel, soleil, brume, post-traitement) lue dans zones.json, fondue quand on passe d'une zone à l'autre.
4. Habillage avec Megascans (gratuit sur Fab) : matériaux de sol, végétation, rochers, par biome et par niveau. D'abord une zone complète (Givrecloche), jugée à 80 %, puis les onze autres.
5. Touches de test : marcher, et monter ou descendre le niveau de la zone où l'on se trouve.
6. Mesure des images par seconde sur la RTX 2070 en 1080p (cible 45 à 60).

## Projet `MozaPilote/` (ajout du 12 déc.)
Projet Unreal Engine 5 en C++, écrit dans le cloud. **Jamais compilé** : à valider sur ZEUS dès qu'Unreal 5 et Visual Studio 2022 sont installés.
- `Source/MozaPilote/MzZone` : une zone ; lit ses reliefs et teintes dans `../Donnees/<ID>/`, construit son sol, le déforme quand le niveau change.
- `MzModeDeJeu` : au lancement, crée soleil, ciel, brume et les douze zones ; règle l'ambiance selon la zone et le niveau ; affiche nom, niveau et texte du palier.
- `MzMarcheur` : vue à la première personne qui suit le relief. ZQSD ou WASD pour marcher, Maj pour courir, F pour voler (Espace et Ctrl pour monter et descendre), Page précédente et Page suivante pour changer le niveau de la zone, Échap pour quitter.
- `Scripts/mz_installer.py` : crée le matériau du sol (couleur par sommet), à lancer une fois dans l'éditeur.

Mise en route prévue : clic droit sur `MozaPilote.uproject`, « Generate Visual Studio project files », ouvrir le projet (il se compile), lancer le script, puis Play.

## Relief (demande du 12 déc. au soir)
L'utilisateur : « je vais vouloir travailler la création des zones sous Unreal. Je veux des zones avec du relief. » Conséquences pour le pilote :
- Les reliefs exportés de la version web sont trop plats (souvent 10 à 20 m d'écart sur un kilomètre) : ils ne servent que de point de départ et de plan des lieux.
- Chaque zone reçoit un relief propre, fait pour Unreal, selon son biome : falaises et gorge pour le Canyon de Zima, dunes hautes pour Balo, tombants pour le Récif, etc., avec des dénivelés de l'ordre de 50 à 200 m, et un relief qui change vraiment entre -7 et +7, pas seulement la couleur.
- La création des zones se fait dans Unreal : les fichiers de `Donnees/` restent le format d'échange (un dossier par zone, cinq reliefs), mais ils sont produits et retouchés pour Unreal, et jugés dans Unreal (ressemblance de 5 % au plus entre deux zones depuis le 12 déc., au lieu de 15 % ; écart frappant entre -7 et +7).

## Givrecloche : ruine, cryptes, grottes (14 déc.)

- `MzCathedrale.cpp` : la cathédrale (silhouette de Cologne) est une ruine qu'on visite à pied, du parvis dégagé au chœur.
  - Elle a perdu son toit. Sa flèche sud est brisée, ses murs se sont écroulés par pans et une brèche ouvre le bas-côté sud.
  - Un éboulis mène à la galerie nord, qui donne sur la nef par le triforium.
- Sous le chœur, deux niveaux de cryptes :
  - en haut, une salle voûtée avec ses piles, ses tombeaux, ses niches et ses braseros ;
  - en bas, un ossuaire étroit qui finit dans une salle au sarcophage, éclairée par un puits de jour.
- Deux grottes s'ouvrent dans le pic. On entre au sud par une galerie de glace avec stalactites et cristaux. On passe ensuite par la salle sous la cloche, où l'on voit le bronze et les éboulis. On ressort au nord.
- La ruine est visitable à tous les niveaux. À -7, -4 et 0 la glace (ou la cendre) monte contre les murs, mais la nef, la brèche et les accès aux cryptes restent dégagés.
- La nef repose sur des piles fasciculées (noyau, colonnettes, chapiteaux) aux arcs plus fins ; l'ossuaire est fait d'os en vrac et de crânes posés de travers.
- Ajouts du livre :
  - dans la nef, le pilier à la gargouille (elle descend le long d'une pile nord) et la dalle centrale marquée, à un bord soulevé ; sur le parvis, la pierre blanche penchée qui la montre ;
  - dans la crypte, le gardien d'os (squelette géant assis sur un trône de pierre) et, à ses pieds, un coffret de fer au sceau impérial ;
  - sous la lèvre de la cloche, l'abri tiède : muret de pierres sèches, braises, lumière chaude et souffle de vapeur (`M_MzVapeur`) ;
  - derrière la cloche, le col : un passage entre deux épaules de roc, avec un banc de pierre et la vue sur les deux versants.
- Collisions : un maillage invisible doublé (`KC` pour la ruine, un autre pour les grottes). Le marcheur (`MzMarcheur.cpp`) glisse le long des murs, monte les marches de 45 cm et tombe.
- Piège d'Unreal 5.9 : la collision d'un maillage procédural est mise en cache (DDC) sous une clé qui ne dépend pas des triangles. Après une modification de la géométrie, le jeu rechargeait donc l'ancienne collision (murs fantômes, passages bouchés). `MzCollisionFraiche()` (dans `MzCathedrale.cpp`) donne à chaque collision une clé tirée de sa géométrie ; elle est appelée après chaque `CreateMeshSection` de collision.
- Sous terre, la lumière du ciel fuit à travers les maillages procéduraux. Le marcheur coupe donc l'éclairage indirect et borne l'exposition.
- Essais :
  - `-MzZone=MAR -MzNiveau=7 -MzTrajet=cathedrale|grottes|sommet` fait un parcours à pied et écrit son journal dans `Saved/MzTrajet.txt` ;
  - débogage : `-MzSuivi=<étape>` (position image par image), `-MzVoirKC` (montre la collision), `-MzSonde=x0_y0_x1_y1_pas` (carte des hauteurs de collision), `-MzDump=x_y_r[_z]` (triangles proches) ;
  - `-MzLieu=nef|galerie|breche|crypte_entree|crypte|ossuaire|salle|grotte_glace_entree|grotte_glace|grotte_cloche_entree|grotte_cloche|gargouille|dalle|pierre_blanche|gardien|abri|col` donne des vues fixes.

## Saint-David-de-Falardeau (CIT) : enceinte, forêt, collines, village (14 déc.)

- `outils/relief_CIT.py` construit le relief, qui a désormais le même volume à tous les niveaux :
  - une butte à plateau plat (30 m) ;
  - trois collines (78, 60 et 92 m), chacune avec un sommet plat qui sert de point de vue ;
  - un ravin gelé en arc ;
  - le replat du village ;
  - des chemins de neige et un chemin de glace.
- Le même script écrit `Donnees/CIT/plan.json` (rayon de l'enceinte, porte, village, collines, chemins) et `Donnees/CIT/foret.png` (le masque de forêt).
- `MzCitadelle.cpp` construit à partir de ce plan :
  - une enceinte de pierre en décagone de 84 m de rayon, parée de pierres de tailles inégales. Son chemin de ronde de 4 m, protégé par des machicoulis à merlons irréguliers, fait tout le tour et traverse les dix tours.
  - deux pans écroulés, franchis par des passerelles de bois à garde-corps.
  - trois tours où l'on monte jusqu'au sommet par un escalier droit depuis la cour (tours 2, 5 et 8, à partir de la porte), et deux escaliers qui montent au chemin de ronde.
  - une porte fortifiée dont les battants sont ouverts.
  - des hourds de bois.
  - un village de trois bâtiments autour d'un puits : une cabane de rondins, une auberge à étage avec balcon et une forge ouverte avec foyer. Les murs sont de vrais rondins ronds croisés aux angles, les toits en bardeaux inégaux portent de la neige et du givre.
  - environ 13 000 conifères enneigés avec du sous-bois, et des troncs en collision.
  - des cairns aux sommets des collines.
  - ajouts du livre :
    - le pont du troll : une arche de pierre en dos d'âne sur le torrent gelé, avec un troll de roc (4 m debout) assis sur le parapet, les jambes dans le vide ;
    - le chemin creux des bûcherons, encaissé entre de grands pins (20 à 30 m), où flotte lentement un feu follet bleu ;
    - plus bas, un marais mal gelé : tourbe, eaux noires, joncs et souches noyées ;
    - la côte aux loups : une bosse de la route du nord-est, gardée par six loups de pierre noire (silhouettes immobiles).
- Terrains libres pour les bâtiments à venir : quatre emplacements de 18 × 18 m, bornés de pierres, dans la cour, du côté opposé à la porte (à 42 m du centre).
- Ambiance :
  - à -7, cendre (paramètre `Cendre` de `M_MzCouleur`), feux rouges au sommet des tours, à la porte et aux maisons ;
  - à +7, givre sur le bois et les arbres (`Givre`), lanternes bleues, nuit bleue et aurores (`M_MzAurore`) ;
  - à 0, l'ambre de la fiche.
- `Scripts/mz_materiau_CIT.py` crée `M_MzCouleur`, `M_MzAurore` et `M_MzVapeur`.
- Essais :
  - `-MzZone=CIT -MzTrajet=citadelle|collines|livre|pont` pour les parcours à pied ;
  - `-MzLieu=haut|porte|cour|ronde|tour|village|foret|ravin|colline|pont|creux|marais|loups` pour les vues fixes.

## Passe « beau » (16 déc.)

- **Shader Model 6** (`Config/DefaultEngine.ini`) : sans lui Unreal tournait en SM5, Nanite était inactif et les modèles lourds tombaient sur leur maillage de secours. La RTX 2070 gère SM6. Le premier lancement recompile les shaders (plusieurs minutes).
- **Vrais assets Poly Haven (CC0)**, crédités dans `CREDITS.md` :
  - sapins `fir_sapling_medium` en Nanite, avec un matériau de rameaux masqué et enneigé (`M_MzSapinRameau`) ;
  - souches, troncs morts, rochers, lanternes ;
  - textures de rondins, bardeaux, muraille, roche et écorce, posées en triplanaire monde par `M_MzTex`.
- **Ordre des scripts** (UnrealEditor-Cmd, `-run=pythonscript`) :
  1. `Scripts/mz_beau.py` (imports, `MPC_MzNiveau`, `M_MzTex` et ses instances) ;
  2. `Scripts/mz_sapins_ph.py` (sapins) ;
  3. `Scripts/mz_ph_mat.py` (`M_MzPHModele`). Les matériaux glTF importés n'ont pas les usages Nanite et instances, ce script les remplace.
- **Niveau partagé avec les matériaux** : `MPC_MzNiveau` (Neige, Cendre, Givre, Braise) est mis à jour chaque image par `MzModeDeJeu`, avec l'étalonnage de l'image (volume de post-traitement : grain, vignette, bloom, contraste et gain selon le niveau).
- **Ciel** : nuages volumétriques. Saint-David garde un soleil d'hiver pâle et doré à 0, ce qui donne un ciel bleu au lieu du ciel brun d'avant.
- **Neige qui tombe** (`Scripts/mz_flocons.py`, `M_MzFlocons`) : 9000 flocons animés par le matériau autour de la caméra, sans Niagara. La part qui tombe suit le paramètre `Chute` : légère à 0, tempête fine à +7. À -7, ce sont des cendres et des braises.
- **Cheminées de pierre qui fument** (`Scripts/mz_fumee.py`, `M_MzFumee`) : la fumée est plus noire à -7.
- **Troll du pont** : sculpté en rochers Poly Haven, avec la même collision qu'avant.
- **Forêt dense vue de loin** : l'alpha des rameaux est renforcé avec la distance et Nanite utilise « preserve area ».
- **Givrecloche** :
  - la cathédrale est en grès taillé Poly Haven (`MI_MzGothique`), avec givre et neige selon le niveau ;
  - des rais de lumière colorés tombent des vitraux (`Scripts/mz_rais.py`, `M_MzRai`, et un projecteur par vitrail). Il n'y en a pas à 0, ils s'allument vers +7 et deviennent une lueur rouge sourde à -7 ;
  - les vitraux sont plus entiers et plus lumineux vers +7.
- **Ordre complet des scripts** : `mz_beau.py`, `mz_sapins_ph.py`, `mz_ph_mat.py`, `mz_flocons.py`, `mz_fumee.py`, `mz_rais.py`.
- **Mesure des images par seconde** : `-MzMesure` fait la moyenne de 9 à 17 s dans `Saved/MzFps.txt`, puis quitte.
- Captures avant/après : `captures/beau/`.

## Troisième personne, sauts et parcours de lave (16 déc.)

Demandes : « Ajoute le saut/double saut/triple saut. Ensuite ajoute un parcours de lave […] à la fin on saute de joie et on écrit Arnaud en grand dans le ciel », puis « c'est un jeu à la 3e personne comme sur le web ».
- `MzMarcheur` : vue à la troisième personne (la caméra recule derrière l'œil sans traverser le décor ; V repasse en première personne ; les captures et les trajets d'essai restent en première personne, sauf `-MzTroisieme`). Héros en volumes simples, animé. Espace ou A de la manette : saut, puis double et triple saut en l'air (2,7 m, 5 m, 8 m, mêmes valeurs que le web ; pesanteur 24 m/s²). Manette : sticks, A, gâchette droite pour courir.
- `MzParcoursLave` : le parcours, au bord du Canyon de Zima (RES345), posé là où le sol varie le moins à tous les niveaux ; la lave suit le relief quand le niveau change. Même tracé que la version web (`tv/src/parcours-lave.js`). L : aller au départ.
- `Scripts/mz_lave.py` : crée `M_MzTeinte` et `M_MzLave`, **à lancer une fois dans l'éditeur** (sans eux, matériaux de secours).
- Essais : `-MzLave` (démarrer au départ), `-MzLaveVue=<u> -MzLaveHaut=<m>` (se placer au-dessus du lac), `-MzLaveFete` (lancer l'arrivée), `-MzLaveRobot` (un robot traverse le parcours, journal `Saved/MzLave.txt`, `-MzLaveCapture=<fichier>` pour une image de la fête).

- Compilé et essayé sur ZEUS le 17 déc. : compile sans erreur ; robot `REUSSI` en 53,6 s sans chute ; 45,7 i/s au départ (1920x1080, 3e personne). Captures : `captures/lave/`. Corrections : `M_MzTeinte` doit servir aux instances (sinon lettres et étincelles noires en jeu), le A du prénom avait une case de trop, les lettres sont descendues (base à 24 m) pour être vues en entier depuis l'arrivée, le robot passe pendant la seconde où la boule de feu est sous la lave. `-MzLaveVue` fige la caméra (pas de chute dans la lave) ; `-MzTangage=<deg>` règle sa pente (-35 par défaut).

### Arnaud, deuxième héros (écrit le 16 déc. au soir, compilé et essayé sur ZEUS le 17 déc.)

Demandes : « Sinon sur les deux versions. Merci d'ajouter ce personnage Arnaud », « Fait de lui un héros. Il saute plus haut », « Et donne lui un fusil laser qui fait des gros trous et des explosions ». La version web l'a en 2.60.
- `MzMarcheur` : `ConstruireArnaud` (garçon à frange châtain, chemise grise, bretelles rayées, pantalon noir, fusil laser jouet au bras droit), `ChoisirHeros` : touche **H** (ou LB) pour changer de héros, `-MzArnaud` pour commencer avec lui. Les photos de référence ne sont pas dans le dépôt.
- Saut : élan × 1,2 (`SAUT_ARNAUD`). Mesuré en jeu (`-MzSautEssai=<1..3>`, chaque saut au sommet du précédent) : Arnaud 3,86 m pour un saut et 11,26 m pour trois ; le héros 7,77 m pour trois.
- Fusil laser : `Tirer` (clic gauche, **E**, ou Y de la manette), `MajLaser`. Rayon, boule de feu (`M_MzBoule`), onde de feu au sol (`M_MzFeu`), 72 étincelles de six couleurs, fumée (`M_MzFumeeLave`), éclair, éclats de roche ; dans un cratère, un tiers des étincelles reste au fond en braises qui s'éteignent en 5 à 9 s. `-MzLaserEssai` : il tire tout seul à 5, 7, 9 s...
- Cratères : `AMzZone::Creuser` et `CreuxLaser` retirent une cuvette du relief (maillage, couleur noircie, hauteur du marcheur). 16 cratères au plus par zone, 6 m de fond au plus. Pas de cratère près d'un objet à collision (ruine, parcours de lave), ni au bord de la zone.
- Cratères : un bourrelet de terre rejetée entoure la cuvette, le fond est noirci.
- Essais du 17 déc. :
  - compilé (une variable qui en masquait une autre, corrigée) ;
  - un seul corps visible après trois changements de héros (`-MzBascule`) ;
  - cratère creusé dans le sable près du parcours de lave, aucun dans la cuve ;
  - 59,8 images/s en tirant toutes les 2 s, pire image 19,2 ms : la reconstruction du sol ne fait pas sauter d'image ;
  - robot du parcours de lave `REUSSI` (53,6 s, 0 chute) ;
  - Saint-David et Givrecloche identiques aux références (écart moyen 1,2 sur 255).
- Trois tours de critique ont fait grossir sa tête (un sixième de la taille) et lui ont donné de grands yeux, des sourcils, une frange qui couvre le haut du front, une chemise vraiment grise, des bretelles à rayures franches et des jambes plus épaisses.
- Options d'essai : `-MzOrbite=<deg>` et `-MzDistCam=<cm>` (portrait), `-MzVueTir` (caméra cadrée sur le tir), `-MzCapDepart=<deg>`, `-MzTourne=<deg>`, `-MzDuree=<s>`, `-MzBascule`, `-MzSautEssai=<n>`. Script : `Scripts/mz_arnaud_captures.ps1`.
- Captures : `captures/arnaud/` (face, trois quarts, dos, changement de héros, tir, cratère).
- Reste faible : les membres restent des tubes (silhouette de jouet en bois) ; vu de loin, le tir reste petit à l'écran ; le bourrelet du cratère se voit peu en plein jour.

### Héros faits dans Blender (17 déc.)

- **Ce sont les héros par défaut depuis le 17 déc.** (choix de l'utilisateur : « Remplacer, puis affiner »). Les anciens héros en formes simples restent en secours : touche **M** pendant la partie, ou lancer avec `-MzHerosFormes`. H change toujours de héros. Physique, collisions et hauteurs de saut sont inchangées : seul l'habillage change.
- Le rayon du fusil laser part de la bouche du fusil tenu à deux mains (bras tendus).
- **Contrôles** avec les héros Blender par défaut :
  - robot `REUSSI` (53,6 s, 0 chute) ;
  - 52,8 images/s au départ, 62,1 au tourbillon, 54,9 en tirant (1920x1080) ;
  - Saint-David et Givrecloche inchangés.
- **Blender** :
  - Blender 5.3.1 portable, pris sur blender.org et vérifié par son empreinte SHA-256, décompressé dans `C:\Blender-portable` (hors du dépôt).
  - Tout se refait par script, sans geste à la main :
    - `outils/blender/heros.py` : modèle, squelette, poids, UV ;
    - `outils/blender/animations.py` : 8 animations ;
    - `outils/blender/cuisson.py` : cartes de normales et d'occlusion (2048), puis export FBX dans la même passe (les UV doivent être exactement celles de la cuisson) ;
    - `outils/blender/rendu.py` : rendus Cycles.
  - Commande, pour chaque héros : `blender --background --factory-startup --python outils/blender/cuisson.py -- --heros arnaud` (ou `--heros origine`), puis dans Unreal `Scripts/mz_heros.py`.
- **Modèle (affiné le 17 déc.)** :
  - Le corps est une seule surface lisse : modificateur Peau sur un squelette de points, puis subdivision.
  - Tête sculptée par script : mâchoire (carrée chez l'adulte), menton, pommettes, front, orbites où les yeux s'enfoncent, tempes, arcade sourcilière d'adulte. Tête de l'adulte plus petite par rapport au corps, cou plus large.
  - Yeux plus petits qu'au premier jet, avec iris, pupille et reflet ; paupières haute et basse en amande ; cils ; sourcils plus épais vers le nez.
  - Nez avec arête, bout, ailes et narines ; bouche avec lèvres en relief et coins relevés ; oreilles avec rebord, tournées vers l'avant.
  - Cheveux : une calotte puis 230 à 280 mèches plates modelées une à une, qui suivent le crâne. Arnaud : frange châtain droite faite de mèches distinctes, épi à l'arrière, quelques mèches libres. Héros d'origine : cheveux courts peignés depuis une raie à gauche.
  - Mains plus grandes (×1,2), doigts à trois phalanges et ongles.
  - Héros d'origine : écharpe jaune (tour du cou, nœud, pan qui flotte, 3 os).
  - Relief fin (trame du tissu, pores, fibres des cheveux, grain du cuir) cuit en carte de normales ; creux (col, doigts, sous les cheveux) cuits en carte d'occlusion.
  - Environ 47 000 sommets pour Arnaud, 51 000 pour le héros d'origine.
- **Animations** (squelette de 22 os, 25 avec l'écharpe) :
  - repos : deux respirations par boucle, le poids passe d'une jambe à l'autre ;
  - marche, course ;
  - saut : élan, puis en l'air groupé (genoux à la poitrine) et jambes tendues vers la réception (joué une fois, la fin est tenue), réception ;
  - visée à deux mains, joie ;
  - l'écharpe se soulève avec la vitesse et ondule.
  
  `AMzMarcheur::MajMaillage` choisit l'animation selon la vitesse, le sol, le saut, la visée et la fête ; la culbute des sauts est gardée.
- **Unreal** : `Scripts/mz_heros.py` importe les deux FBX (normales et tangentes de Blender) et les cartes dans `/Game/MozaPilote/Heros/`, crée deux matériaux parents, puis une instance par matériau Blender :
  - `M_MzHeros` : tissu, cheveux, yeux, cuir ;
  - `M_MzHerosPeau` : peau où la lumière passe un peu.
  
  Réglages : couleur, rugosité, spéculaire (yeux brillants, tissu mat), force des normales, force de l'occlusion, contour de lumière.
  
  Les parents se créent une seule fois, après les deux imports : les refaire après coup fait perdre leurs réglages aux instances déjà faites.
- **Option de capture** : `-MzGrosPlan=<cm>` avec `-MzOrbite` cadre le visage de près.
- **Planches** : dans `captures/arnaud/planches/` :
  - `perso-blender-arnaud.jpg` et `perso-blender-origine.jpg` : rendus Cycles de face, trois quarts, profil, dos et visage ;
  - `perso-affine-arnaud.jpg` et `perso-affine-origine.jpg` : en jeu, premier jet en haut et version affinée en bas ;
  - `perso-arnaud.jpg` et `perso-origine.jpg` (premier jet) : maison à gauche et nouveau à droite.
- **Contrôles après l'affinage** :
  - robot `REUSSI` (53,6 s, 0 chute). Le premier essai s'est arrêté sur une erreur de la carte graphique (« PageFault » D3D12) avant la première seconde ; le second essai, identique, est passé ;
  - 55,9 images/s au départ, 62,5 au tourbillon, 55,1 en tirant (1920x1080) ;
  - Saint-David et Givrecloche inchangés (écart moyen 1,3 et 1,2 sur 255).

### Passe « 200 % », deuxième tour (17 déc.)

**Défauts corrigés**
- **Rectangle quadrillé orange** sur le sable près du départ : c'était la nappe de lave placée sous les orgues d'une plateforme posée sur le sable, qui se voyait à travers les joints. Désormais, la nappe et les éboulis du pied ne sont mis que sous les plateformes situées dans la cuve de lave.
- **Héros doré à la fête** :
  - les lettres ARNAUD et les étincelles ne participent plus à l'éclairage global (`bAffectDynamicIndirectLighting`) ;
  - l'éclair est plus bref et moins fort ;
  - la gerbe d'arrivée est plus légère ;
  - il n'y a plus d'étincelles d'atterrissage sur le départ et l'arrivée.
- **Voile de fumée** : la fumée vient maintenant de 7 évents fixes de la lave. Elle forme des panaches clairs (gris 0,42) de 44 bouffées qui montent vite et se dissipent ; la lueur n'est plus qu'à leur base.

**Poussé plus loin**
- **Plateformes** :
  - flancs en basalte quasi noir (albédo 0,016), dont la lueur est réduite au pied ;
  - colonnes du bord de 45 cm plus basses à 30 cm plus hautes, avec des sommets cassés ;
  - éboulis hexagonaux au pied, dont la croûte rougeoie et plonge dans la lave ;
  - trois familles le long du parcours : orgues serrées, grandes dalles, blocs penchés ;
  - collision et positions inchangées.
- **Héros** :
  - Arnaud : frange en mèches droites, volume du dessus, tempes, creux des oreilles, pointes du col de chemise, ceinture et boucle, plis du pantalon ;
  - héros d'origine : blancs des yeux, sourcils, bouche, mèches, col ;
  - léger éclairage de contour (paramètre `Contour` de `M_MzTeinte`, à 0 par défaut pour le reste du jeu).
- **Brume de chaleur** : `M_MzChaleur` est une nappe à réfraction seule, 70 cm au-dessus de la lave. Elle déforme surtout ce qu'on voit en regardant à l'horizontale.
- **Rayon laser** : sa largeur grandit avec la distance à la caméra, au-delà de 25 m.

**Contrôles et captures**
- Captures en action : `captures/arnaud/action/` (course, sommet du saut, saut de joie, pour les deux héros).
- Planches `200-*` refaites, avec l'« avant » du commit 22d10e7.
- Contrôles :
  - compilation réussie ;
  - robot `REUSSI` (53,6 s, 0 chute) ;
  - en 1920x1080 : 53,9 images/s au départ (pire image 21,7 ms), 62,1 au tourbillon, 57,4 en tirant au laser ;
  - Saint-David et Givrecloche identiques aux références (écart moyen 1,21 et 1,08 sur 255, 0,04 % de pixels au-delà de 30).
- Trois tours de critique :
  1. Critique de cinéma : un amas d'étincelles dorées enveloppait le héros à la fête (étincelles d'atterrissage). Elles ne sont plus émises sur le départ ni sur l'arrivée, ni pendant la fête.
  2. Directeur artistique : une traînée d'éboulis rougeoyants courait sur le sable. C'était la même plateforme posée sur le sable, source du rectangle orange. La nappe et les éboulis sont limités à la cuve.
  3. Joueur qui découvre : la gerbe d'arrivée dorait encore le héros. Elle passe de 50 à 12 étincelles, et la lueur des lettres baisse.
- Planches :
  - `captures/arnaud/planches/200-en-action.jpg` : course, sommet du saut, saut de joie, visée à deux mains ;
  - `captures/lave/planches/200-plateformes-vue-large.jpg` et `200-plateformes-gros-plan.jpg`.
- Reste faible :
  - les héros restent faits de formes simples, et la frange d'Arnaud fait des mèches rondes plutôt que droites ;
  - la brume de chaleur ne se voit guère sur une image fixe ;
  - de loin, les flancs des plateformes restent éclairés par la lave ;
- Retouche de la fête :
  - Cause : le héros rougi virait à l'orange doré. Il saute en plein soleil couchant devant un sol sombre, et l'exposition automatique le surexposait, ce qui fait passer le rouge à l'orange et le brun à l'ocre. Ce n'était ni les lettres, ni les braseros, ni l'éclair : l'essai pièce par pièce l'a montré.
  - Correctif : pendant la fête, la caméra du héros baisse l'exposition de 1,3 cran (`BiaisExpo`), et les feux d'artifice n'allument plus d'éclair de lumière.
  - Contrôles : robot `REUSSI` (53,6 s, 0 chute), 53,3 images/s au départ.
  - Planche : `captures/lave/planches/200-d-fete-arnaud.jpg`.

### Passe « 200 % » : héros, laser, cratère, plateformes (17 déc.)

Demande : « Améliore tout à 200 % », puis « Et ses plateformes aussi ». Unreal seulement ; tracé, tailles utiles et collisions inchangés.

- **Les deux héros** (`MzMarcheur.cpp`) :
  - bras et jambes en deux segments effilés, articulés aux genoux et aux coudes (`Plis`, `PlisA`) ;
  - hanches et épaules rondes, poitrine modelée, mains avec pouce ;
  - bottes à semelle pour le héros, gros souliers à bout rond, semelle blanche et lacets pour Arnaud.
- **Animation** :
  - à la marche et à la course, la jambe qui revient plie le genou et les coudes plient ;
  - en l'air, les jambes se replient à la montée et se tendent pour la réception ;
  - saut de joie à l'arrivée, bras tendus ;
  - pose de visée : le fusil est tenu à deux mains, la main gauche sous le canon.
- **Fusil d'Arnaud** : plus gros et plus coloré (aileron rose, viseur jaune).
- **Laser** :
  - rayon épais : halo bleu et cœur blanc ;
  - éclair à la bouche du fusil ;
  - lumière qui éclaire le sol le long du tir ;
  - boule de feu et lueur plus fortes ;
  - colonne de fumée de 22 bouffées qui reste 6 s ;
  - léger tremblement de caméra.
- **Cratère** :
  - bourrelet plus haut et plus clair ;
  - anneau brûlé strié de traînées autour ;
  - dix fissures rayonnantes qui rougeoient puis s'éteignent en 9 s ;
  - braises au fond (déjà là).
- **Plateformes** (`MzParcoursLaveDecor.cpp`) :
  - flancs en basalte noir ;
  - dessus plus clair et plus chaud, pour voir où se poser ;
  - joints plus larges où rougeoie une nappe de lave cachée sous les colonnes ;
  - colonnes du bord à sommet cassé en biais ;
  - les pierres qui s'enfoncent et celles de la ronde tanguent à peine (seulement l'habit : la collision reste plate) ;
  - à l'atterrissage, la plateforme s'enfonce un peu et lâche une gerbe de braises.
- **Lave** :
  - moins de petites plaques, donc moins de fissures vues de haut ;
  - fumée plus dense, avec 96 bouffées ;
  - lumières du lac adoucies.
- **Fête** :
  - bouquet final de 25 à 30 s (gerbes toutes les 0,1 s, plus hautes) ;
  - paillettes d'or sur les lettres ARNAUD une fois écrites ;
  - 640 étincelles possibles.
- **Essai** `-MzBascule` : il change de héros en le mêlant à V (vue) et F (vol). Un seul corps reste visible. `ChoisirHeros` cache aussi tout de suite l'autre corps.
- **Contrôles du 17 déc.** :
  - compilation réussie ;
  - robot `REUSSI` (53,6 s, 0 chute) ;
  - en 1920x1080 : 55,0 images/s au départ (pire image 21 ms), 61,4 au tourbillon, 57,7 en tirant au laser ;
  - Saint-David et Givrecloche identiques aux références (écart moyen 1,2 sur 255).
- **Trois tours de critique** :
  1. Critique de cinéma : la nappe des joints débordait en disque orange et le rayon était trop fin et blanc. La nappe est réduite et cachée, le rayon élargi avec un halo bleu saturé.
  2. Directeur artistique : les fissures du cratère étaient invisibles (matière de flamme trop faible sur un objet plat). Elles passent en matière émissive opaque, plus larges, posées sur l'anneau brûlé et inclinées comme le sol.
  3. Joueur qui découvre : les fissures s'éteignaient dès le tir suivant. Elles ont maintenant leur propre minuterie et rougeoient 9 s ; la nappe est réduite encore pour ne plus déborder.
- **Captures** :
  - `captures/arnaud/` : face, trois-quarts, héros, bascule, visée, tir, cratère ;
  - `captures/lave/` ;
  - planches avant/après (avant = commit 22d10e7), en 1920 px, préfixées `200-`, dans `captures/lave/planches/` (dont `200-plateformes-gros-plan.jpg`) et `captures/arnaud/planches/`.
- **Reste faible** :
  - les héros restent faits de formes simples (boules étirées) ; pas de vrai maillage sculpté ni de squelette ;
  - pas de brume de chaleur qui déforme l'image ;
  - pendant la fête, le héros reste doré à cause de la lumière des lettres ;
  - de loin, le rayon reste mince.

### Passe graphique du parcours de lave (17 déc.)

Demande : « améliore les graphique du parcours au max ». Même tracé, mêmes collisions.

- `MzParcoursLaveDecor.cpp` ajoute le décor :
  - orgues basaltiques en colonnes hexagonales sur les plateformes (le maillage d'origine garde la collision) ;
  - rochers `boulder_01` sur les rives et dehors (dehors, sans lueur) ;
  - portique arrondi : poteaux ronds sur socles, linteau courbe, lanternes allumées ;
  - braseros à l'arrivée ;
  - lumières du lac, braises qui montent, fumées ;
  - traînées et lumières des boules de feu, gerbe et lumière du geyser, éclair et éclaboussure à la chute ;
  - volume de post-traitement et brume basse au-dessus de la lave (le ciel ailleurs ne change pas).
- `Scripts/mz_lave.py` crée `M_MzTeinte`, `M_MzLave`, `M_MzBasalte` (roche triplanaire, lueur près de la lave), `M_MzFeu`, `M_MzBoule`, `M_MzEtincelle` et `M_MzFumeeLave`. **À relancer après toute modification** :
  `UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script=Scripts/mz_lave.py -unattended -nosplash -AllowCommandletRendering`
- Lave : coulée lente, plaques de croûte inégales, fissures rouge sombre → orange, jaune seulement au cœur, houle, bord incandescent, tourbillon en spirale vers un creux sombre.
- **Carrés dans la lave, corrigé** : les bruits utilisaient un hachage en virgule flottante. Le compilateur le réordonnait, si bien que le même coin, vu de deux cases voisines, donnait deux valeurs différentes, d'où des carrés où le motif sautait. Tous les bruits du script utilisent maintenant un hachage entier exact.
- Héros arrondi, bras en V en l'air, écharpe. Lettres ARNAUD en feu avec étincelles ; feux d'artifice plus gros et plus lumineux (lisibles en plein jour).
- Option d'essai `-MzLaveSur=<u>` : le héros est posé sur la plateforme la plus proche.
- Scripts : `Scripts/mz_lave_tout.ps1` (vérifie qu'aucune autre compilation ne tourne, compile, lance mz_lave.py, captures) et `Scripts/mz_lave_captures.ps1`.
- Contrôles du 17 déc. :
  - robot `REUSSI` (53,6 s, 0 chute) ;
  - 55,1 images/s au départ (pire image 21 ms) et 62,7 au-dessus du tourbillon, en 1920x1080 ;
  - Saint-David et Givrecloche identiques aux références (`captures/lave/controle/`, écart moyen 1,2 sur 255).
- Captures : `captures/lave/` (après), `captures/lave/avant/`, et planches avant/après en 1920 px dans `captures/lave/planches/`.
- Reste faible :
  - les orgues des plateformes sont un peu claires et régulières ;
  - la fumée reste discrète ;
  - le héros est fait de formes simples ;
  - vue de très haut, la lave est chargée en fissures.
