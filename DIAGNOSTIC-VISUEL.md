# Pourquoi les dernières passes de MozaWorld plafonnent

Base Unreal `47561da` sur les 12 zones du pilote. Ce diagnostic distingue la préférence entre deux images, la reconnaissance spontanée et la qualité du jeu en mouvement.

## Ce que montrent les sept revues

| Revue | Art | Récit | Cohérence et lisibilité |
|---|---:|---:|---:|
| 1 | 56 | 49 | 62 |
| 2 | 70 | 65 | 68 |
| 3 | 72 | 72 | 73 |
| 4 | 75 | 76 | 74 |
| 5 | 76 | 79 | 79 |
| 6 | 77 | 81 | 78 |
| 7 | 78 | 82 | 80 |

Sur les deux premières transitions, les moyennes passent de 55,7 à 72,3. Les quatre suivantes ne donnent que 7,7 points supplémentaires. Ces notes subjectives ne mesurent ni un taux de satisfaction des joueurs ni une différence statistiquement significative. La grille et les exemples ont varié. Le seuil de 98 reste une ambition.

## Les cinq pourquoi

1. **Pourquoi les notes progressent-elles lentement ?** Les critiques voient les corrections quand elles savent quoi chercher. Les métiers et les usages restent difficiles à reconnaître spontanément.
2. **Pourquoi ces indices passent-ils inaperçus ?** Au Récif de Cezo, le bateau et les filets se lisent au rang 4. Au rang 7, la grande roue prend le dessus. À l’Exarchat, les étoffes de l’atelier de teinture se trouvent derrière une roue comparable.
3. **Pourquoi la silhouette dominante est-elle la même ?** Dans `MzQuartier.inl`, `Implantation(Cle,Rang)` ne reçoit aucun identifiant de zone. `Construire` additionne des éléments par rang. Le terrain détermine la clairière, mais le plan intérieur reste celui du peuple. Les variations locales se concentrent dans `Monument`. Dans `MzTenues.inl`, les six patrons reposent aussi sur une enveloppe commune. Le Lutrin assemble quatre primitives de base.
4. **Pourquoi le réemploi freine-t-il la progression ?** Le système vérifie ce que le rang ajoute. Il ne définit pas ce que le joueur doit encore voir, comprendre et pouvoir faire après l’ajout. Un nouvel ouvrage peut cacher le métier que le rang précédent venait d’établir.
5. **Pourquoi ce recul a-t-il survécu aux revues ?** Les contrôles précédents prouvent la présence des rangs, les bonnes factions et la différence entre fichiers. Une note globale et des questions qui révèlent la réponse récompensent aussi des détails invisibles sans indice. Il manquait un test de lecture indépendant par fonction et par rang.

Hypothèse principale à tester par retrait ciblé de la roue. La taille du bateau, son contraste et la caméra peuvent aussi expliquer une partie de la perte. Le test existant n’isole pas ces causes.

## Expérience réalisée

Trois agents ont répondu à cinq comparaisons guidées A/B avec ordre aléatoire et un témoin identique. Les trois ont préféré la nouvelle image dans les cinq cas et reconnu le témoin. Trois autres agents, sans accès aux questions précédentes, ont reçu les mêmes vues candidates recadrées et des questions ouvertes. Les deux groupes reposent sur le même modèle. C’est un diagnostic exploratoire sur cinq cas choisis, sans panel humain. Le cas des tenues compare deux générations de capelines. Les autres comparaisons portent sur les passes 6 et 7.

| Vue | Lecture spontanée | Interprétation |
|---|---|---|
| Cezo +4 | Deux ports de pêche et un embarcadère | 3/3 pour l’embarquement, 2/3 pour la pêche explicite |
| Cezo +7 | Deux moulins et un parc d’attractions | 0/3 pour l’embarquement |
| Exarchat +7 | Deux moulins et un parc d’attractions | 0/3 pour la teinture |
| Arnaud, Arpenteurs | Deux explorateurs et un garde | 0/3 pour l’arpentage |
| Lutrin | Deux robots et des insectes | 0/3 pour un arbre. Les trois signalent un trajet ambigu |

Le journal recense 168 ajouts. Pour 143 des 144 ajouts des rangs 1 à 6, une autre zone du même peuple ajoute exactement le même nombre de triangles au même rang. Au septième, ce nombre tombe à 0 sur 24. Cet indicateur porte sur les pièces de quartier, hors corps et membres des gardiens. Des nombres égaux ne prouvent pas des formes identiques. Des nombres différents ne garantissent aucune différence perceptible.

## Résultats des deux pilotes Unreal

Les mesures qui suivent complètent la référence 47561da. Les scènes sont des captures du moteur. Les groupes de trois agents lisent des séries d’images sans légende et ne constituent pas un panel humain. Les images successives d’une même série peuvent aider à reconnaître un lieu. Aucun taux global de satisfaction n’est déduit.

| Épreuve | Référence | Nouvelle lecture |
| --- | --- | --- |
| Cezo +7 en survol | 0/3 | 3/3 identifient précisément un port de pêche |
| Exarchat +7 en survol | 0/3 | 3/3 identifient la teinture textile |
| Arnaud de face, Arpenteurs | 0/3 | 3/3 nomment un arpenteur ou géomètre |
| Pièces vertes du Lutrin | 0/3 | 3/3 reconnaissent des arbres fruitiers |
| Sens des liens aux intersections | Ambigu pour 3/3 | 3/3 suivent correctement trois trajets en vue générale |

À Cezo, le retrait temporaire de la grande roue seule a donné trois lectures de chantier naval. Les trois lecteurs reconnaissent la fonction portuaire des rangs +4 à +7 en survol. Les cuves de l’Exarchat restent identifiables aux quatre rangs. À l’entrée au rang 7, les trois lecteurs identifient le débarcadère et l’activité textile. Les rangs intermédiaires à hauteur de personnage sont disponibles dans le comparateur, sans notation indépendante.

Sur la première passe du Lutrin, les trois lecteurs perdaient les liens dans les intersections malgré les contours. Un autre groupe a vérifié les courbes et couleurs sur le plateau général. Le cadrage rapproché fixe coupe le départ du lien jaune et l’arrivée du rose. Le test strict demeure donc rouge. Comparer ces deux distances avant toute extension. La lisibilité à toutes les densités de partie, la traversée complète à pied, les intersections de vêtements dans toutes les animations et le ressenti des joueurs restent à mesurer.

[Protocole de capture et variantes](PEUPLES.md#pilotes-des-métiers) · [Observations codées](unreal/Pilote12/outils/lecture-pilotes.json)

## Trois chantiers proposés lors du diagnostic initial

### 1. Préserver la lecture de Cezo et de l’Exarchat

- **Essai de causalité.** Refaire le +7 de Cezo en masquant seulement la grande roue dans une variante de test. Garder caméra, éclairage, bateau et autres bâtiments fixes. Si l’embarquement revient, remplacer le volume dominant par un treuil de quai relié à la falaise. Sinon, déplacer d’abord le bateau au premier plan puis tester son contraste séparément.
- **Plan local.** Faire dépendre les points d’implantation de la zone et du peuple. Utiliser les mêmes points pour le terrain, les chemins, les collisions et le cadrage. Réserver dès le premier rang un axe dégagé vers les filets à Cezo. À l’Exarchat, placer les bains et les étoffes devant la roue, puis faire de la roue un mécanisme secondaire. Tester un trajet réel du débarcadère au séchoir et du bassin au métier.
- **Décision proposée.** Refaire la lecture libre aux rangs 4, 5, 6 et 7 depuis la porte et en survol. Demander trois reconnaissances sur trois pour chaque métier au rang final, aucune baisse après apparition et aucun passage bloqué. Vérifier aussi le retour à zéro et le versant opposé. Ne généraliser aux dix autres zones qu’après ces essais.

### 2. Séparer les trajets et les figurines du Lutrin

- Référence fixe sur `m-4-12`, cinq tours automatiques, quatre rivaux. Tester d’abord les flèches dessinées au-dessus des figurines avec une pointe dégagée. Tester ensuite une ramure asymétrique à fruits, sans symétrie de tête et de bras. Comparer les variantes séparément puis ensemble aux deux zooms.
- Masquer les légendes et demander de désigner le départ, la destination et la nature de trois pièces. Une erreur de trajet bloque la sélection même si la variante plaît davantage. Vérifier les six peuples et les cases neutres et Ombre.

### 3. Donner une fonction lisible aux tenues

- Commencer par les Arpenteurs. Comparer la broderie actuelle à un étui de jalons oblique, puis à une chaîne de mesure manipulée au repos. Tester Arnaud et Michaël de face et de dos à distance de jeu, en couleur et en silhouette. Contrôler ensuite les intersections pendant la visée, la course et le saut.
- Demander le métier sans le nommer. Retenir une variante si les trois observateurs comprennent la mesure du terrain et que les mains, la cible et la silhouette restent lisibles. Si deux essais n’améliorent rien, changer le patron et le mouvement au lieu de multiplier les symboles.

## Reproduire les contrôles

Depuis la racine du dépôt, utiliser les captures décrites dans [PEUPLES.md](PEUPLES.md). Pour les essais historiques, conserver les séries Terroirs, MozaWorld, Plateau6, Lutrin7, Habit et Insignes dans le même dossier. Pour un nouvel essai, remplacer le tiret par un fichier JSON contenant une liste de triplets `[question, imageReference, imageCandidate]` sans extension PNG. Inclure une paire identique. Utiliser un nom de session inédit.

```powershell
node unreal/Pilote12/outils/bilan-quartiers.cjs C:/Rendus/MozaWorld.log --detail
node unreal/Pilote12/outils/essai-visuel.cjs C:/Rendus - Session01
node unreal/Pilote12/outils/bilan-lecture.cjs unreal/Pilote12/outils/lecture-47561da.json
```

L’organisateur conserve la clé JSON et distribue uniquement les vues rendues, sans les chemins de fichiers. Commencer par la page `.libre.html` sans indice. Confier la page guidée à trois autres lecteurs. Si le témoin est interprété comme différent, refaire le test avant de conclure. Préparer les critères avant le prochain essai et saisir les réponses dans une copie du fichier de référence. Le mode `--strict` renvoie un code non nul pour une régression ou un critère qui n’obtient pas trois reconnaissances. Il est volontairement rouge sur la référence. Le contrôle technique habituel reste distinct.

Ces seuils constituent une proposition de sélection de prototypes. Avant toute affirmation de satisfaction, vérifier les variantes retenues avec des joueurs humains en mouvement.
