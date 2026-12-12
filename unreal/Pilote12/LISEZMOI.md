# Pilote Unreal : les douze zones de départ

Demande de l'utilisateur du 12 déc. 2026 : « je voudrais créer un pilote avec unreal. pourrais tu créer un 12 de zones vers unreal ? »

État au 12 déc. : données exportées depuis la version web. Rien n'a encore tourné dans Unreal, qui n'est pas installé sur ZEUS (ni dans `C:\Program Files\Epic Games`, ni sur `D:` ou `E:`, où l'on ne trouve que Fortnite côté Epic).

## Les douze zones (choix de Claude)
Le territoire de départ du monde classique : douze zones voisines, qui couvrent les cinq types.

| Id | Nom | Type | Pôles (- / +) |
|---|---|---|---|
| CIT | Berestograd, la Ville-Écorce | Citadelle | Oubli / Mémoire |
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
