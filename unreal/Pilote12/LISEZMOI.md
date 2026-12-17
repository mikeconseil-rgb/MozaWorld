# Pilote Unreal : les douze zones de départ

Demande de l'utilisateur du 12 déc. 2026 : « je voudrais créer un pilote avec unreal. pourrais tu créer un 12 de zones vers unreal ? »

État au 12 déc. : données exportées depuis la version web. Rien n'a encore tourné dans Unreal, qui n'est pas installé sur ZEUS (ni dans `C:\Program Files\Epic Games`, ni sur `D:` ou `E:`, où l'on ne trouve que Fortnite côté Epic).

## Les douze zones (choix de Claude)
Le territoire de départ du monde classique : douze zones voisines, qui couvrent les cinq types.

| Id | Nom | Type | Pôles (- / +) |
|---|---|---|---|
| CIT | Saint-David-de-Falardeau, la Ville-Écorce | Citadelle | Oubli / Mémoire |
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

### Passe graphique du parcours de lave (17 déc., EN COURS)

Demande : « améliore les graphique du parcours au max ». Même tracé, mêmes collisions ; travail arrêté le soir (extinction de ZEUS), à reprendre.

- Nouveau fichier `MzParcoursLaveDecor.cpp` : orgues basaltiques en colonnes hexagonales sur les plateformes (le maillage d'origine garde la collision), rochers `boulder_01` sur les rives et dehors, portique arrondi (poteaux ronds sur socles, linteau courbe, lanternes allumées), braseros à l'arrivée, lumières du lac, braises qui montent, fumées, traînées et lumières des boules de feu, gerbe et lumière du geyser, éclair et éclaboussure à la chute, volume de post-traitement et brume basse locale au-dessus de la lave.
- `Scripts/mz_lave.py` crée maintenant `M_MzTeinte`, `M_MzLave`, `M_MzBasalte` (roche triplanaire et lueur près de la lave), `M_MzFeu`, `M_MzBoule`, `M_MzEtincelle`, `M_MzFumeeLave`.
- Héros arrondi, bras en V en l'air, écharpe. Lettres ARNAUD en feu avec étincelles, feux d'artifice en couleurs.
- Option d'essai `-MzLaveSur=<u>` : héros posé sur la plateforme la plus proche. Options de diagnostic : `-MzRocheGain=`, `-MzRocheLueur=`, `-MzRocheDz=`, `-MzSansBrume`, `-MzSansFumee`.
- Scripts de capture : `Scripts/mz_lave_tout.ps1` (vérifie qu'aucune autre compilation ne tourne, compile, lance mz_lave.py, captures) et `Scripts/mz_lave_captures.ps1`.
- Captures : `captures/lave/avant/` (avant la passe), `captures/lave/controle/` (Saint-David et Givrecloche avant, pour la non-régression), `captures/lave/en-cours/` (état du soir).

État des lots : 1 lave (fait, sauf un défaut) ; 2 lumières (fait) ; 3 basalte, orgues, rochers (fait, réglé en 4 tours) ; 4 effets (faits ; la fumée reste peu visible) ; 5 portique et braseros (faits) ; 6 ambiance locale (faite) ; 7 lettres et feux d'artifice (faits ; les feux d'artifice se voient mal en plein jour) ; 8 héros (fait).

Reste à faire :
1. **Carrés sur la lave** : le motif est décalé par carrés de quelques mètres. Ce ne sont ni les UV, ni la double face, ni la brume, ni la fumée. Hypothèse : la lave, éclairée, reçoit sa propre lueur par le cache de surface de Lumen. Le correctif (matériau non éclairé, croûte dans l'émissif, face du dessus seulement) est écrit mais **pas encore essayé** : `M_MzLave.uasset` committé est l'ancienne version, il faut relancer `mz_lave.py` puis vérifier les vues b et c.
2. Fumée plus visible, feux d'artifice plus vifs, héros moins orangé pendant la fête.
3. Robot `-MzLaveRobot` (doit dire REUSSI), mesure `-MzMesure` (au moins 45 i/s), Saint-David et Givrecloche identiques à `controle/`.
4. Planches avant/après en JPEG de 1920 px, captures finales dans `captures/lave/`, retirer les options de diagnostic.
