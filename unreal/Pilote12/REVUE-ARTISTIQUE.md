# Revue artistique du pilote Unreal

## Question

Peut-on identifier la prochaine action et reconnaître un même monde à Zima et à la Ville-Écorce, sans lire les consignes ni déplacer les obstacles ?

## Objections et réponses

**Direction artistique.** La plaine enneigée avalait le lac, les arbres formaient un semis uniforme et les deux sites partageaient peu de signes propres au jeu. Le canyon reprend les rochers du site en deux crêtes asymétriques. Des clairières et des groupes de pins rompent la régularité du versant. La rosace à dix branches reprend la géométrie de la mosaïque sur les deux séries de bannières.

**Lecture du parcours.** Depuis la rive, la tour cache les flammes d’arrivée. Le nouveau premier objectif annonce les îlots et la tour. Les trois réceptions ont une surface plane en pierre turquoise et des chants de basalte. Les positions et les volumes de collision des sauts sont conservés. Au château, un pavage et des bornes jalonnent la courbe du rempart.

**Rendu.** La lave et les lanternes perdaient leurs contours. La correction combine une réduction de l’émission, une exposition locale plus basse et un halo resserré. La lumière du ciel soutient les ombres de la citadelle. Les reliefs lointains et les réglages de lumière concernent le pilote entier. Les nouveaux repères sont propres aux deux sites.

## Protocole

Comparaison avec `6ab650b`, Unreal Engine 5.9, mode jeu hors écran, 1280 × 720, troisième personne. Captures à huit secondes. Moyenne et pire durée d’image entre neuf et dix-sept secondes, un passage par vue et version. Ces essais courts ne démontrent pas un gain durable. Le test du robot sans rendu vérifie le parcours indépendamment.

| Vue | Avant (i/s) | Après (i/s) | Pire image avant | Pire image après |
|---|---:|---:|---:|---:|
| Zima | 60,0 | 62,7 | 21,7 ms | 19,2 ms |
| Ville-Écorce | 72,9 | 73,4 | 17,3 ms | 15,1 ms |

Reproduction avec `-game -RenderOffscreen -windowed -ResX=1280 -ResY=720 -MzTroisieme -MzDuree=10 -MzMesure -MzCapture=<chemin.png>`. Ajouter `-MzLave` pour Zima. Pour les contrechamps, retirer `-MzMesure` et utiliser `-MzLave -MzLaveSur=17 -MzTourne=32` ou `-MzCapDepart=-34`.

## Discussion contradictoire

Trois agents ont examiné séparément les mêmes captures, sous les angles de la direction artistique, de la lisibilité du jeu et du rendu. Les trois ont rejeté le premier état. Leur premier accord pour garder la refonte s’accompagnait de trois réserves.

- La surface des îlots paraissait en plastique. La version révisée reprend la texture de roche des colonnes, avec une teinte et une échelle propres au gué.
- La rupture de couleur au pied de la tour rendait le premier saut difficile à viser. Un liseré turquoise marque le haut des trois marches.
- Les pavés semblaient posés sur la neige. Leurs chants descendent désormais dans le sol et le relief visible est limité à 1,2–2,7 cm.

## Limites

Les quatre cadrages couvrent deux sites. Ils ne valident ni les dix autres zones, ni tous les niveaux de transformation, ni la lisibilité en mouvement pour un nouveau joueur. Les nouvelles crêtes de Zima, les bornes et les mâts sont décoratifs, sans collision. Le regroupement des conifères modifie la présence de certains troncs. Le chemin extérieur n’a pas été parcouru intégralement en jeu.

## Décision après la seconde lecture

Les trois critiques approuvent le maintien de cette passe sur la branche de travail. Le robot a traversé le parcours en 53,6 secondes de jeu sans chute. Le vote ne vaut pas validation définitive de la direction artistique.

| Critique | Vote | Réserve |
|---|---|---|
| Direction artistique | Favorable | Les arêtes des dalles restent régulières. Le liseré évoque encore un marquage de prototype. |
| Lisibilité | Favorable | Le troisième îlot est moins distinct dans l’ombre. Vérifier le saut avec un joueur qui découvre le lac. |
| Rendu | Favorable | La lave entre les fissures paraît lisse et les gravats enneigés sont trop géométriques. |

Le contrôle sur les PNG échantillonne un pixel tous les trois pixels dans chaque direction. Sur le lac (x de 130 à 1149, y de 225 à 389), la fraction des pixels avec rouge ≥ 250 et vert ≥ 240 passe de 3,09 % à 0,94 %. Sur le mur (x de 10 à 419, y de 130 à 354), les pixels très sombres passent de 40,91 % à 10,90 % avec un seuil de 20 sur 255 pour 0,2126 R + 0,7152 V + 0,0722 B. Ces chiffres décrivent les captures, avec des éléments animés, et non une mesure de luminance physique.
