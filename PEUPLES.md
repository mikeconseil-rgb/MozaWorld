# Les six peuples de la Grande Rupture

Le détroit s’est ouvert il y a vingt-trois hivers. Une cargaison de bois devait permettre aux Éclusiers de construire des radeaux. Le procès qui s’ouvre aujourd’hui met en cause les six peuples. Les récits de chacun et les trente ordres sont dans [peuples.json](tv/src/peuples.json).

| Affinité | Peuple | Ce qu’il maîtrise | Ce que le procès menace |
|---|---|---|---|
| Glace | Les Maisons de la Dérive | Habiter et déplacer un quartier sur la banquise | La confiance dans les chefs de convoi |
| Feu | Les Forges franches | Fondre les cloches et en faire des outils de secours | Les pensions et le secret du bagne |
| Pierre | Les Arpenteurs du Roy | Faire exister une route par un acte de propriété | Le monopole des passages |
| Vent | Les Rames hautes | Ramener les absents au prix d’une place vide | La liberté de choisir qui embarque |
| Eau | Les Éclusiers du Sel | Arbitrer entre accès au port et protection des terres | Le pouvoir des survivantes du faubourg |
| Sève | Les Héritiers du Bois | Conserver une mémoire qui se consume à la première lecture | Le droit des familles à garder le silence |

## Règles et mise à jour

Les noms visibles sont distincts des clés de mana. Les ordres reprennent le vocabulaire du peuple qui les donne. La paire propre au monde détermine toujours l’identité d’une tuile vivante de niveau non nul. L’Ombre reste un état indépendant. Les changements de vocabulaire ne confèrent aucune capacité supplémentaire.

Après modification de la source, lancer `node tv/tools/peuples.cjs`, `node tv/tools/lutrin-zones.js` et `sh tv/build.sh`. Recompiler Unreal si l’inclusion C++ change. Le contrôle de cohérence vérifie les ordres du Web et la concordance du fichier généré. Les chroniques longues sont lisibles dans le menu Web et l’atlas. Le menu Unreal présente le territoire et la devise.

## Explorer les six peuples dans Unreal

Dans MozaPilote, **F5** conduit à l’entrée du quartier local et **F6** au suivant. **Page précédente** augmente le niveau et **Page suivante** le réduit. **H** change de héros. En traversant zéro, le quartier disparaît et la tenue d’origine revient. Chaque versant suit sa propre faction. L’Ombre reste un état du Lutrin.

| Peuple | Marque du chantier | Gardien au troisième rang | Drap et bordure |
| --- | --- | --- | --- |
| Maisons de la Dérive | Maisons surélevées, galerie couverte | Ours | Indigo et bleu pâle |
| Forges franches | Fours cerclés, cloches de cuivre | Phénix | Rouge et charbon |
| Arpenteurs du Roy | Gradins de pierre, viaduc | Ogre | Ardoise et grège |
| Éclusiers du Sel | Biefs, roues à aubes, écluse | Crabe | Marine et turquoise |
| Rames hautes | Coques suspendues, voiles | Fée | Violet et lilas |
| Héritiers du Bois | Ramures, feuillage pendant | Ent | Vert profond et mousse |

Hors des deux pilotes des métiers, la porte annonce le premier rang. Le logis et ses deux ateliers, le gardien, le beffroi, la seconde construction, puis la passerelle avec escalier s’ajoutent aux rangs 2 à 6. Au septième, le chantier interprète la chronique locale. À Givrecloche la cloche fendue domine la foire. À Zima la cage du treuil porte sa charge de pierres. Au Récif de Cezo les Éclusiers arment une chaloupe au quatrième rang. À l’Exarchat, le grand séchoir déploie ses tentures de pourpre au septième. À Balo le verre de foudre entoure le beffroi. Les gardiens restent décoratifs. Les ailes, les fanaux, les pinces et les bras pivotent indépendamment du corps. Le Lutrin Unreal utilise des miniatures instanciées pour les tuiles occupées hors Ombre.

### Pilotes des métiers

À Cezo et à l’Exarchat, le versant des Éclusiers a son propre plan. Les voies et les points de vue de la faune s’appuient sur les positions locales. À Cezo le quai se prolonge vers les barques et la grue. À l’Exarchat les étoffes claires se colorent au contact des bains. Le signe opposé conserve les Arpenteurs. Leurs jalons, leur étui et leur fil à plomb se montent sur le torse de chaque héros.

**Visiter** avec `-game -MzZone=RES122 -MzNiveau=7 -MzCible=quartier -MzVue=sol -MzCap=90 -MzRecul=26 -MzTroisieme -MzArnaud`. Remplacer `RES122` par `ANT` pour l’Exarchat et choisir `-MzNiveau=-7` pour les Arpenteurs.

**Reproduire la revue** dans un dossier contenant les références MozaWorld, Insignes et Lutrin7 de la révision 47561da. Les captures Routes sont l’étape intermédiaire avec traits droits. La page compare des versions historiques. Ne pas mélanger les résultats de deux séances.

| Préfixe PNG | Arguments en plus du mode jeu et de la destination de capture |
| --- | --- |
| Pilotes | `-MzMetiers` avec `-MzCapture`, rangs −1 à +7 en survol puis à l’entrée |
| Jalons | `-MzCostumes -MzTroisieme`. Ajouter `-MzSansJalons` pour isoler l’équipement |
| Visee | `-MzZone=ANT -MzNiveau=-7 -MzCible=quartier -MzVue=sol -MzCap=90 -MzRecul=25 -MzArnaud -MzTroisieme -MzVisee -MzSautEssai=2 -MzPlanche` |
| Bifurcations | Lutrin avec `-LzCapture` et `-LzAuto=5 -LzRivaux=4 -LzMonde=m-4-12` |
| ZoomB | Même partie avec `-LzVue=proche` |
| Courbes | Même partie avec `-LzAncienArbre` |
| Feuillage | Même partie avec `-LzAncienTrajet` |

Lancer `node unreal/Pilote12/outils/revue-metiers.cjs C:/Rendus` et ouvrir `Metiers.html`. Pour le Lutrin, les points marquent le départ et la pointe l’arrivée. Les couleurs différencient les soutiens voisins, le rouge reste réservé aux liens coupés. Les variantes ne modifient ni les chemins calculés ni la sauvegarde.

### Contrôle des deux versants

[Diagnostic des sept revues, lecture sans indice et essais prioritaires](DIAGNOSTIC-VISUEL.md)

Ajouter les arguments suivants au lancement de MozaPilote avec UnrealEditor en mode jeu. Choisir un dossier de sortie existant.

- `-game -MzZone=ANT -MzNiveau=7 -MzCible=quartier -MzVue=sol -MzCap=90 -MzRecul=24 -MzTroisieme -MzArnaud` pour visiter les Éclusiers.
- `-game -MzCapture=C:/Rendus/Chroniques.png -MzQuinze -MzQuartiers -abslog=C:/Rendus/Chroniques.log` pour enregistrer les quinze niveaux de chaque zone.
- `-game -MzCapture=C:/Rendus/Habit.png -MzCostumes -MzTroisieme` pour les vues de face et de dos des deux héros.
- `-game -MzCapture=C:/Rendus/Faune.png -MzAtlas -MzFaune -MzBattements` pour les plans rapprochés des gardiens et des emplacements neutres. L’option `-MzBattements` enregistre aussi la pose précédente de chaque gardien.

Depuis la racine du dépôt, lancer `node unreal/Pilote12/outils/revue-peuples.cjs C:/Rendus/Chroniques C:/Rendus/Chroniques.log C:/Rendus/Habit C:/Rendus/Faune`. Les deux derniers arguments ajoutent les tenues puis les portraits au rang 7. Les omettre pour contrôler uniquement les quartiers. Garder la page HTML obtenue à côté de ses captures. Le programme vérifie les fichiers, les factions, les rangs construits et les trois parties de chaque gardien. Examiner ensuite les appuis, la silhouette, les passages et la lisibilité de chaque changement à l’écran.

## Repères pour les auteurs

Ces peuples et leurs légendes sont des inventions pour MozaWorld. Chaque emprunt a une portée précise.

- Les postes et les routes d’approvisionnement viennent de l’histoire du [poste de traite de Chicoutimi](https://www.patrimoine-culturel.gouv.qc.ca/rpcq/detail.do?id=92593&methode=consulter&type=bien), dans le Domaine du roi.
- La trace du loup et les versions familiales de la même faute font écho aux récits de métamorphose décrits dans [La tradition orale des Métis](https://atlasdespeuplesautochtonesducanada.ca/article/la-tradition-orale-des-metis/). Cette référence générale ne permet pas d’attribuer une variante particulière au Domaine du roi.
- Le retour d’Éline et le jugement porté sur une femme qui survit prennent pour point de départ la réflexion d’une artiste sur les récits inuits transmis en famille dans [Inuit Art Quarterly](https://www.inuitartfoundation.org/inuit-art-quarterly/iaq-online/how-i-choose-to-carry-on-my-family-s-artistic-legacy). L’histoire du quartier détaché est originale.
- Le canot du réveillon s’inspire de [la chasse-galerie présentée par BAnQ](https://square.banq.qc.ca/la-fabrique-de-creature-imaginaires/chasse-galerie). Le banc vide et le conflit autour de son prix appartiennent au jeu.
