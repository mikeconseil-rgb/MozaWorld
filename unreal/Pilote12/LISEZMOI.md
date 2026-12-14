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
