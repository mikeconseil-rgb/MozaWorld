# Consigne : la chronique d'une zone (gabarit approuvé par l'utilisateur le 12 déc. 2026)

Modèle à suivre de près, pour le plan, le ton et la longueur : `design/histoire/chronique/RES079.md` (les Ruines de Teoco, approuvée par l'utilisateur). Lis-le deux fois avant d'écrire.

## Ce que l'utilisateur a dit

- Sur le premier jet, littéraire et dense : « Ça n'a pas de sens... L'histoire devient vite incompréhensible. »
- Sur une version très simple : claire mais trop plate.
- Ce qu'il veut : « une histoire de la zone plus détaillée. Le début de l'histoire. Une dizaine d'événements marquants. Quelques héros et exploits du temps ancien. Et les historiens du présent doivent se tenir et être cohérents. »
- Et : « Chaque histoire doit raconter par métaphore ou allégorie une leçon de vie ou de morale. »

## Le plan, dans cet ordre, avec ces titres

1. `# <Nom de la zone> : histoire de fond`, une ligne de présentation (type, biome, les deux pôles), puis l'accroche en citation (`> …`, deux ou trois phrases simples).
2. `## La leçon de <nom court>` : la leçon en une phrase en gras, puis quatre ou cinq puces qui montrent quels événements la portent, puis un court paragraphe sur les héros anciens et sur ce que −7 et +7 veulent dire par rapport à la leçon.
3. `## Les origines` : le lieu avant, ce qu'on en disait, deux paragraphes.
4. `## Dix événements marquants` : dix titres `### N. Titre (il y a X ans)`, datés à rebours depuis aujourd'hui, du plus ancien au plus récent. Chacun : quatre à sept phrases courtes. On dit qui a fait quoi et pourquoi.
5. `## Aujourd'hui` : qui est là, les dangers qui pressent (deux à quatre), et la question que le héros devra trancher.
6. `## <Trois ou Quatre> héros des temps anciens` : un tableau (Héros | Époque | Son exploit | Ce qu'il en reste aujourd'hui). Ce qu'il en reste est une chose qu'on peut VOIR dans le décor (statue, brèche, arbre, pont…).
7. `## Ce que disent les historiens d'aujourd'hui` : quatre gens de la zone, vivants aujourd'hui, chacun une citation de trois ou quatre phrases. Une phrase d'introduction dit qu'ils sont d'accord sur tous les faits et toutes les dates, mais pas sur la leçon. Leurs quatre regards : l'un amer (tout était condamné), l'un optimiste et pratique (ça marchait, on peut le refaire), l'un rusé (il y a un coup à jouer), l'un inquiet (il y a quelque chose de plus grand ou de plus vieux qu'on oublie). Aucun ne contredit un fait de la chronique.
8. `## Les deux mystères et leur réponse` (ou un seul) : la question en gras, puis la réponse complète, sans rien laisser dans le flou.
9. `## Le choix du héros` : un paragraphe `**Vers <pôle −> (−7).**` et un `**Vers <pôle +> (+7).**` : ce qui arrive, ce qu'on y gagne, ce qu'on y perd. Aucun des deux n'est une fin heureuse.

Longueur : de 9 000 à 12 000 caractères en tout.

## L'écriture : un conte dit à voix haute

- Phrases courtes. Sujet, verbe, complément. Présent ou passé composé pour les événements.
- Mots de tous les jours. Un roi s'appelle un roi, un mur un mur. **Aucun mot inventé à retenir**, aucun titre exotique sans explication. Un nom de lieu ou de chose par zone, au plus deux, expliqué en une phrase à sa première apparition.
- Quatre noms propres nouveaux au plus par événement, tous faciles à dire en français. Une quinzaine de noms au plus dans toute la chronique.
- Pas de métaphore à décoder dans les phrases : l'allégorie est dans ce qui ARRIVE, pas dans le style.
- La leçon n'est jamais dite par un personnage dans les événements. Elle n'est écrite que dans la section « La leçon ».
- Les chiffres et les dates sont les mêmes partout (vérifie : « il y a 120 ans » puis « trois ans plus tard » donne « il y a 117 ans »).
- Registre grand public : pas de mort décrite, pas de supplice, pas d'enfant en danger.
- Aucun nom réel de divinité, de roi, de légende, de monument ou d'œuvre (vérifie tes noms : pas de Quetzalcoatl, Moctezuma, Shaka, Perun, etc.).
- Français seulement.

## Le fond

- Garde le nom, le type, le biome, la culture d'inspiration et les deux pôles de la zone. Ce qui est déjà en jeu pour la zone reste vrai (voir `design/histoire/sources/existant-pilote12.json` et les fichiers cités dans ta commande).
- Tu peux puiser dans l'ancien dossier `design/histoire/<ID>.json` (personnages, lieux, secret), mais **simplifie sans pitié** : s'il faut deux phrases pour expliquer une règle, change la règle. Tu peux abandonner ce qui était trop compliqué.
- Il faut du relief à l'histoire, pas seulement de la clarté : au moins un vrai exploit, un vrai danger d'aujourd'hui, un mystère qui donne envie d'aller voir.
- Les héros anciens et les événements doivent laisser des traces visibles : l'équipe du décor Unreal s'en servira (le relief de la zone fait de 50 à 200 m de dénivelé).
- Ne reprends pas les ressorts de Teoco : pas de roi qui ne paie pas ses ouvriers, pas de pyramide à couches, pas de serpent géant sous une colline, pas de trésor pourri, pas de mur aux lames. Chaque zone a sa propre matière.

## Avant de rendre

Relis la chronique une seule fois, vite, comme un joueur pressé. Puis, sans regarder : redis l'histoire en deux phrases, dis le danger d'aujourd'hui, dis le choix du héros. Si tu hésites, récris.

## Ajout après la première lecture par un joueur pressé (12 déc. 2026)

Un lecteur pressé a lu les onze chroniques une seule fois (`design/histoire/sources/lecteur-presse-tour1.md`). Il a deviné les onze leçons, mais la clarté n'a eu que 5 à 7 sur 10. Ce qui l'a perdu, partout :

- **Trop de chiffres.** Hors les dates des titres, garde trois chiffres au plus dans toute la chronique, ceux dont l'histoire a besoin, et ne les change jamais. Pas de comptes (peaux, pas, prés, nœuds, parts) : dis « presque tout », « la moitié », « chaque hiver ».
- **Trop de noms.** Dix noms propres au plus dans toute la chronique, lieux compris. Un personnage qui n'apparaît qu'une fois n'a pas de nom : c'est « un pêcheur », « la doyenne ».
- **Un mécanisme qui bouge.** La chose étrange de la zone (un feu, un pacte, une plante, une règle) est expliquée une fois, tôt, en une ou deux phrases, puis toujours appelée du même mot. Rien d'important ne s'éclaire seulement dans la section des mystères : le mystère est une question en plus, pas l'explication de l'histoire.
- **Des objets qui s'emmêlent.** Un lieu a un seul nom. Deux portes, deux cloches ou deux coffres dans la même histoire, c'est un de trop.
- **Des histoires de comptes.** Le lecteur s'ennuie quand le danger est une dette ou un calcul. Le danger d'aujourd'hui doit se voir : quelque chose qui penche, qui monte, qui approche, qui s'éteint.
- **Des contradictions.** Relis chaque fait cité deux fois : il doit être dit pareil.

Objectif : qu'un lecteur pressé donne 8 sur 10 en clarté et en envie.
