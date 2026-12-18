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

## Repères pour les auteurs

Ces peuples et leurs légendes sont des inventions pour MozaWorld. Chaque emprunt a une portée précise.

- Les postes et les routes d’approvisionnement viennent de l’histoire du [poste de traite de Chicoutimi](https://www.patrimoine-culturel.gouv.qc.ca/rpcq/detail.do?id=92593&methode=consulter&type=bien), dans le Domaine du roi.
- La trace du loup et les versions familiales de la même faute font écho aux récits de métamorphose décrits dans [La tradition orale des Métis](https://atlasdespeuplesautochtonesducanada.ca/article/la-tradition-orale-des-metis/). Cette référence générale ne permet pas d’attribuer une variante particulière au Domaine du roi.
- Le retour d’Éline et le jugement porté sur une femme qui survit prennent pour point de départ la réflexion d’une artiste sur les récits inuits transmis en famille dans [Inuit Art Quarterly](https://www.inuitartfoundation.org/inuit-art-quarterly/iaq-online/how-i-choose-to-carry-on-my-family-s-artistic-legacy). L’histoire du quartier détaché est originale.
- Le canot du réveillon s’inspire de [la chasse-galerie présentée par BAnQ](https://square.banq.qc.ca/la-fabrique-de-creature-imaginaires/chasse-galerie). Le banc vide et le conflit autour de son prix appartiennent au jeu.
