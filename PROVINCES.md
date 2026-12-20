# Dix architectures du pilote

Les quartiers neufs s'ajoutent au Récif de Cezo et à l’Exarchat des Lucioles. Le signe désigne le peuple, la valeur absolue commande l’extension du quartier. À zéro, les deux quartiers disparaissent. Les règles du Lutrin, les peuples et les récits sources restent inchangés. L’Ombre reste un état supplémentaire.

## De l’histoire au plan

| Zone | Branche négative | Branche positive |
|---|---|---|
| Saint-David | Les fondeurs assemblent fours et palans autour de la cloche fendue. | Les sonneurs reconstruisent une nef et son cloître entre deux flèches. |
| Puits des Neuf Édits | Les tablettes convergent vers le puits de jade et sa pagode. | Les rigoles alimentent les vasques du neuvième édit. |
| Chinampas de Tezcamixtli | Les galles gagnent le jardin puis les racines se referment sur le passage. | Un amarrage relie les cultures suspendues à l’Île-Mère. |
| Foire de Givrecloche | Les parieurs engagent le treizième lot sous un chapiteau. | Les étals de tuyaux précèdent l’orgue et sa verrière. |
| Taïga de Kobor | On noircit les peaux et on scelle le coffre. | Une balance et un registre ouvert exposent les comptes du négoce. |
| Canyon de Zima | Les bouviers abritent le troupeau sous une grange à cornes. | La charrette livre le fourrage au pied du mur des boucliers. |
| Steppe de Gramir | Les gerbes envahissent le relais et les sacs du tribut pendent à l’arbre. | Le moulin et les ballons organisent la collecte. |
| Oasis de Maulu | Les bornes cornues jalonnent la source du bœuf. | Une ramure feuillue surplombe la source du chacal. |
| Ruines de Teoco | Les eaux débordent sur l’escalier du tribut. | Le cortège gravit la pyramide de jade. |
| Dunes de Balo | Les verriers captent l’éclair sous une voûte de verre. | Les souffleurs conduisent la foudre au four sous le disque solaire. |

Ce sont des interprétations visuelles. Les outils, les récoltes et les fours ne déclenchent pas de nouvelles actions. Le rang 3 conserve le gardien articulé du peuple. Les six autres rangs utilisent les constructeurs de la zone. Les noms des étapes et les affectations sont contrôlés dans `revue-peuples.cjs`. Le générateur des images ne mesure pas la qualité.

## Reproduire les essais

Depuis le dossier du projet Unreal compilé, utiliser les arguments de lancement de [la revue des peuples](PEUPLES.md). Conserver le même format 960 × 540. Les chemins ci-dessous supposent un dossier C:/Rendus existant.

- `-MzDix -MzCapture=C:/Rendus/ProvincesE.png` produit les vues des rangs 1, 4 et 7 des deux factions et les entrées à ±7. Le mode `-MzEntrees` reprend les vingt entrées seules.
- `-MzQuinze -MzQuartiers -MzCapture=C:/Rendus/ProvincesE.png -abslog=C:/Rendus/ProvincesE.log` couvre les douze zones de −7 à +7.
- Pour la passe finale, utiliser `-MzEntrees` puis `-MzQuinze -MzQuartiers` avec le même préfixe ProvincesE et deux journaux distincts. Les commandes suivantes partent de la racine du dépôt. La commande avec Jalons suppose la série des 28 vues des tenues déjà disponible. Sans cette série, omettre les trois derniers arguments du comparateur.

```powershell
node unreal/Pilote12/outils/revue-peuples.cjs C:/Rendus/ProvincesE C:/Rendus/ProvincesE.log C:/Rendus/Jalons - C:/Rendus/ProvincesE
node unreal/Pilote12/outils/bilan-quartiers.cjs C:/Rendus/ProvincesE.log
node unreal/Pilote12/outils/revue-aveugle.cjs C:/Rendus/ProvincesE C:/Rendus/JuryE
node unreal/Pilote12/outils/essai-visuel.cjs C:/Rendus unreal/Pilote12/outils/comparaison-provinces.json ComparatifE
```

Pour dépouiller, utiliser `node unreal/Pilote12/outils/depouiller-provinces.cjs C:/Rendus/ComparatifE.cle.json` suivi des trois bulletins. Chacun contient une réponse par question, A, B ou =, dans l’ordre. L’outil contrôle le témoin, les identifiants, les signes et l’absence de doublons. Il doit refuser un bulletin si le témoin est manqué.

La revue ouverte requiert Playwright et Edge. Distribuer uniquement JuryE1.png à JuryE5.png, garder la clé séparée. Pour chaque ligne demander une seule fonction ou un monument. Confier à trois lecteurs distincts le récit, l'art et la lisibilité au sol. Ne leur donner ni noms, ni notes attendues, ni retours antérieurs. La comparaison guidée suppose la série historique MozaWorld dans le même dossier. Présenter les paires à d’autres lecteurs sans la clé. Écarter le jugement si la paire témoin identique n’est pas reconnue.

## Lecture à l’aveugle

Les avis proviennent d’agents du même modèle, sur des vues fixes. Le jeu en mouvement et la satisfaction de joueurs humains restent à éprouver. Les panels changent à chaque passe, les écarts de quelques points ne prouvent pas une progression.

| Passe | Direction artistique | Exécution | Récit | Lisibilité |
|---|---:|---:|---:|---:|
| A | 68 | 51 | 54 | 56 |
| B | 66 | 48 | 54 | 58 |
| C | 72 | 56 | 58 | 61 |
| D | 68 | 51 | 54 | 59 |
| E | 70 | 54 | 58 | 62 |

- A a révélé le problème des portiques devant les métiers. B a ouvert les accès et séparé la grange du mur de grès. Ses flacons géants ont fait lire Balo comme une distillerie.
- C a réduit les flacons, ajouté des ateliers, des abris et des bordures. Les trois lecteurs ont reconnu les bovins dans les deux versions de Zima. D a donné du volume à la mâchoire, matérialisé la coulée et introduit les sources locales. Les trois juges ont signalé la surexposition.
- E conserve ces formes avec une lumière réduite à 125 et 185 candelas. Les 40 vues extrêmes passent de 537 307 à 25 616 pixels très clairs dans le rectangle central de 500 × 360 à partir de (230,100) sur les rendus de 960 × 540. Seuil pondéré sur les canaux sRGB de 0 à 255, 0,2126 R + 0,7152 G + 0,0722 B > 220. Cela décrit la luminosité des images et ne mesure pas la satisfaction.
- E, sans indice, obtient trois lectures de la fonderie de cloches, trois du jardin carnivore et trois du moulin. Les trois critiques lisent le tribut de Gramir comme un marché de fruits et les marches noyées comme une station de pompage. Aucune des six réponses pour Balo ne nomme le verre. Les 98 % ne sont pas atteints.
- En comparaison guidée contre les captures historiques MozaWorld, trois autres lecteurs ont choisi E dans les vingt paires et reconnu le témoin. Leurs trois bulletins sont identiques, `BAAABBB=BAABABAABABBB`, dans l’ordre aléatoire de cette séance. La comparaison corrigée de C avait aussi donné 60/60. Une première série de C avait été invalidée car quatre questions entre la foire et les jardins étaient inversées. La clé change à chaque tirage. Le résultat guidé indique un gain relatif quand le motif est connu.

## Vérification technique

Unreal 5.9, compilation Development Editor, tests Catalogue et Purification réussis. Les 180 vues en hauteur sont distinctes. Le contrôle a lu les factions et les 168 ajouts dans le journal et les 20 entrées à hauteur du marcheur. Le comparateur, la présence des 20 liens de l’atlas et le raccourci de Balo ont été contrôlés dans Edge. Les effectifs de triangles de même taille au sein d’un peuple sont 2, 2, 24, 2, 2, 2 et 0 sur 24 selon le rang. Le troisième rang partage le socle du gardien. Un nombre de triangles différent ne suffit pas à prouver l'originalité.

Le moteur avertit d'une saturation de la file des ombres virtuelles lors du passage à la foire à −7. Vérifier le temps de trame sur place. La première série complète de C a été refusée par le contrôle de journal à cause d’un port occupé. Les séries suivantes utilisent deux ports distincts. Le contrôle inter-modes couvre 22 mondes et 301 815 états. L’audit général conserve 9 zones sans fiche, 338 à deux paliers, une hors carte et 36 hors catalogue. Cette passe porte sur les architectures des dix zones du pilote.

## Suite de la critique

Priorité aux gestes visibles en jeu. À Balo, montrer la paraison qui gonfle au bout de la canne et refroidit sur le banc. À Gramir, transférer les sacs scellés de la charrette à l’arbre. À Teoco, montrer la vague qui recouvre successivement les marches. Faire tester l’approche depuis le sentier et le passage au rang suivant par des joueurs qui ne connaissent pas le récit.
