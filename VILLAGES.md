# Les villages des douze zones

La comparaison utilise la révision `c7815ff` comme référence. Cette passe conserve les règles, les signes, les chroniques et les six peuples. À zéro, le village disparaît. Les habitants sont des éléments de la simulation visuelle. Un achat à l’étal ne modifie ni l’inventaire ni le Lutrin.

## Construction

- **Plans**. Les dix maisons d’un quartier au septième rang apparaissent par groupes de 1, 1, 0, 2, 2, 2, 2. Le troisième rang reste réservé au gardien. Les parcelles sont choisies dans `MzHabitats.inl`. Le générateur intègre les maisons dans les maillages des rangs. Les variations comprennent la pente des versants, les lucarnes, les galeries, les étages, la largeur et l’orientation. Il s’agit de modèles procéduraux. Les portes et fenêtres restent décoratives.
- **Terrain**. Le sol de marche et le terrain utilisent la même transition irrégulière vers le relief. Les bosquets s’arrêtent avant l’axe d’entrée. Un contrôle mesure le rayon maximal des nouveaux sommets par rang et signale les groupes hors emprise. Il ne détecte pas toutes les intersections.
- **Matières**. Les coordonnées de projection sont locales et métriques. L’alpha des sommets code les familles de surface de `M_Quartiers`. 0 désigne la peinture de base, 1 le bois, 2 la maçonnerie, 3 le métal, 4 le verre épais opaque, 5 le tissu, 6 les zones lumineuses et 7 les couvertures. La recette Python régénère le matériau avec le commandlet Unreal `-run=pythonscript -AllowCommandletRendering -script=<chemin absolu de Scripts/mz_quartiers.py>`.
- **Rue**. Six villageois au rang 7. Les mains, les bras, les jambes et les charges sont modélisés. Les bras bougent ensemble sur un pivot commun. Le client traverse la place, fait halte et repart avec une charge. Son panier est animé sur un cycle de seize secondes. Deux porteurs font des allers-retours. Leurs trajets prescrits ne sont pas des itinéraires calculés par navigation. Les figurants ne bloquent pas le joueur.
- **Récits**. À Balo, les tubes de fulgurite ont une ouverture et une paroi interne. Les gerbes du tribut et l’anneau remplacent les fruits et la pancarte à Gramir. Dans la pénurie, Cezo expose une balance de corail entre les pierres et l’Exarchat suspend ses nasses à la ruche.

## Reproduire la revue

Compiler MozaPiloteEditor en Development Win64. En mode jeu, utiliser la même taille de fenêtre 960 × 540. Les commandes suivantes supposent les dossiers de captures déjà créés. Les deux séries Unreal utilisent le même préfixe et des journaux distincts.

```text
-MzQuinze -MzQuartiers -MzCapture=C:/Rendus/VillagesJ.png -abslog=C:/Rendus/VillagesJ.log
-MzVillage -MzCapture=C:/Rendus/VillagesJ.png -abslog=C:/Rendus/PortesVillagesJ.log
-MzZone=RES -MzNiveau=7 -MzCible=quartier -MzVue=sol -MzCap=90 -MzRecul=26 -MzTangage=4 -benchmark -fps=24 -MzRafale -MzCapture=C:/Rendus/MarcheJ.png
```

Depuis la racine du dépôt, avec Node et Playwright pour Edge, lancer les commandes suivantes. Jalons désigne les tenues déjà exportées et ProvincesE les vues précédentes. Garder les images près des fichiers HTML et réserver les clés JSON au responsable de la revue.

```powershell
node unreal/Pilote12/outils/revue-peuples.cjs C:/Rendus/VillagesJ C:/Rendus/VillagesJ.log C:/Rendus/Jalons - C:/Rendus/VillagesJ --village --reference C:/Rendus/ProvincesE
node unreal/Pilote12/outils/gestes-village.cjs C:/Rendus/MarcheJ
node unreal/Pilote12/outils/revue-aveugle.cjs C:/Rendus/VillagesJ C:/Rendus/JuryJ --village
node unreal/Pilote12/outils/duel-villages.cjs C:/Rendus/ProvincesE C:/Rendus/VillagesJ C:/Rendus/DuelJ
```

Dans le premier essai, donner uniquement les six planches numérotées aux trois critiques. Dans le second, demander à trois autres lecteurs de comparer les deux versions en aveugle sur cinq planches, avec A à gauche, B à droite et = pour égalité. Une paire témoin est identique. Utiliser `node unreal/Pilote12/outils/duel-villages.cjs --votes C:/Rendus/DuelJ.json` suivi des trois bulletins de 25 caractères. Les deux essais répondent à des questions différentes.

## Résultats

Les jurys sont des agents du même modèle dans des contextes séparés. Ils ne reçoivent pas les notes passées ni le seuil demandé. Les notes sur captures sont subjectives. Aucune de ces mesures ne représente une enquête auprès des joueurs.

| Passe | Art | Exécution | Récit | Lisibilité | Vie du village |
|---|---:|---:|---:|---|---:|
| F | 73 | 59 | 56 | 67 | non mesurée |
| G | 73 | 58 | 56 | 65 | 32 |
| H | 74 | 54 | 56 | orientation 67, distinction 78 | 42 |
| I | 76 | 62 | 61 | orientation 67, distinction 78 | 46 |
| J | 76 | 61 | 57 | orientation 61, distinction 80 | 42 |

F portait sur dix zones. G réintègre les deux premières et corrige le placement des maisons par rapport au centre de leur zone. H introduit les postes de travail, I les nouveaux plans et les échanges, J revoit notamment les jetées de Cezo et la lumière du Puits. Les variations de quelques points peuvent venir du jury.

Face à la référence, I recueille 66 voix sur 72 et J en recueille 71, avec unanimité dans 23 cas sur 24. L’Exarchat à −7 divise le jury sur la lisibilité de sa tour. Les trois juges ont repéré la paire identique. Les 98,6 % mesurent la préférence entre deux versions. Le seuil de qualité absolue de 98/100 reste hors d’atteinte sur cette passe.

Les deux prises au sol montrent mal les échanges. La prochaine épreuve devrait suivre un cycle complet avec les mêmes cadrages dans chaque version. À corriger en priorité, les rues trop semblables autour des monuments, les bifurcations peu visibles et les métiers difficiles à identifier sans texte.

Les tests Catalogue et Purification passent. Les 180 vues couvrent les 168 transitions. Un changement de pixels ne garantit pas une transformation perceptible. Chaque série de captures signale une saturation de la file Non-Nanite Marking Job. Le coût des ombres reste à mesurer.

## Passe M — livraison à l'étal

Le haut du corps pivote autour du bassin. Les pieds et le plan de travail restent en place. Pendant la vente, l'outil est posé et la commande passe du comptoir au panier. Les porteurs contournent l'entrée centrale. La trajectoire de la commande est prescrite, sans contrainte physique sur les doigts.

Pour isoler le geste, ajouter `-MzEtal` aux options de rafale ci-dessus et choisir successivement ANT +7, CIT −7 et RES +7. L'option synchronise le cycle et fixe le cadrage. Avec `-MzVillage -MzEtal`, contrôler aussi les vingt-quatre étals aux deux extrêmes.

La passe L a révélé un porteur devant la caméra. Ses planches superposaient aussi des images, donc ses notes sont écartées. Trois nouveaux critiques ont examiné huit instants par scène pour M. Les matières obtiennent 60/100, les personnages 68/100, les gestes 54/100 et le récit 76/100. Ces résultats concernent trois échanges, sans comparaison directe avec le village complet. Les rouleaux et le lingot sont reconnus. Le produit des jardins reste ambigu.

Priorités suivantes — dégager les mains en abaissant les paniers, stabiliser la prise jusqu'au dépôt, faire réagir les poignets à la charge, différencier la peau et le tissu. Vérifier les constructions devant les étals de Balo et du Puits. Le contrôle des 48 vues n'a pas relevé d'erreur moteur, mais l'avertissement de saturation des ombres persiste.

## Passes N et O — mains et matières

Les marchandises suivent maintenant les paumes de l'artisan jusqu'au panier du client. Le destinataire abaisse les bras sous la charge. Les paniers d'exposition sont plus bas. Les rouleaux sont couchés, le métal porte une marque et les jardins livrent des pousses en motte. Le client porte une cape fendue. La position des étals de Balo et du Puits est partagée entre le cadrage et la simulation.

Dans le matériau régénéré, les indices 8, 9 et 10 désignent la peau, le cuir et l'acier. Le tissu des figurants utilise une projection oblique par face. Les changements ne modifient ni les règles ni les modèles jouables.

| Passe | Matières | Personnages | Gestes | Récit |
|---|---:|---:|---:|---:|
| N | note artistique commune 65, 72, 60 | idem | 56 | 82 |
| O | 59, 72, 63 | 64, 69, 60 | 58 | 82 |

Ordre des scènes pour les notes détaillées — teinturerie, forge et jardins. Les deux jurys indépendants ont examiné huit images par scène. Pour O, les trois lecteurs vidéo locaux contiennent chacun 67 images sur 2,75 secondes. Les 24 variantes ont fait l'objet de 48 prises au sol. L'avertissement sur les ombres persiste.

Le résultat reste insuffisant. Les gestes sont lisibles, mais les mains masquent les rouleaux, la frappe manque de poids et le contenu de la commande des jardins est ambigu. Il faut mieux montrer le contact avec l'enclume et la réception, travailler les jambes et les poignets, épaissir les pans de la cape vus de profil et éviter le chevauchement des accessoires de Givrecloche. Le projet ne simule pas de paiement.

Catalogue et Purification ont réussi sous Unreal. Les tests locaux Web de purification et des ordres ont réussi dans Edge.

## Passes P et Q — appuis et silhouettes

Les clients et les artisans au comptoir ont désormais deux segments par bras et par jambe. Les cibles des mains commandent les angles des coudes. Les deux mains restent solidaires. Les semelles compensent la rotation du tibia et le torse descend selon la charge reçue. La pièce chaude se trouve à 88 cm au-dessus du sol. La frappe du forgeron vise ce point et déclenche une brève gerbe d'étincelles. Les coiffes, les cols et les longueurs de cape varient selon les six peuples.

La commande de capture de M avec `-MzEtal -MzRafale -benchmark -fps=24` couvre maintenant 119 images, de 4,58 à 9,50 secondes. Sans `-MzEtal`, la plage des autres rafales reste inchangée. Les vingt-quatre étals ont été contrôlés sur deux vues chacun. Les trois séries longues concernent la teinture, la forge et les cultures sur l'eau. Deux nouveaux jurys à l'aveugle ont examiné huit images par séquence en P et douze en Q. Ces différences de cadrage temporel limitent la comparaison.

| Passe | Personnages | Matières | Gestes | Récit |
|---|---:|---:|---:|---:|
| P | 54 | 42 | 48 | 61 |
| Q | 59 | 45 | 48 | 62 |

Les trois métiers sont reconnaissables. L'articulation technique des coudes ne suffit pas à rendre la charge perceptible. Le rebord du panier masque la prise, les avant-bras se déplacent ensemble et les visages ont les mêmes proportions. Prochain essai à privilégier — décaler la prise des deux mains, poser la corbeille et laisser le marchand lâcher la commande avant le retrait du client. Travailler aussi la coupe des vêtements, les plis et les expressions. L'avertissement sur les ombres subsiste. Les tests Catalogue, Purification, ordres Web et purification Web passent.

## Passes R et S — implantation des douze villages

Les 120 centres de maison sont définis dans `MzHabitats.inl`. Les deux pôles utilisent le plan de leur zone avec l'orientation et les constructions propres à leur peuple. Les maisons de Cezo suivent les quais, celles de Zima longent deux corniches et celles de Gramir dessinent un croissant. Les traverses partent des seuils et se dirigent vers la rue ou le chemin de halage. La foire reçoit des pavillons rayés, Zima des charpentes cintrées, Maulu des voûtes et Gramir des greniers à évent. Les teinturiers suspendent des coupons aux galeries.

La commande `node tv/tools/coherence.cjs` inclut désormais `unreal/Pilote12/outils/controle-parcelles.cjs`. Le test rejette deux plans identiques, même réordonnés ou inversés, des centres à moins de 7,5 m, une maison dans l'entrée sud ou un centre à plus de 28 m. Ces seuils décrivent les réserves du pilote. Ils ne garantissent ni l'absence de collisions entre les toits ni la continuité des chemins sur les pentes. Les 540 paires de centres passent, avec un minimum de 7,62 m et un rayon maximal de 26,93 m. Les quatre défauts introduits séparément en mémoire sont détectés.

Pour rejouer les deux jurys, remplacer le suffixe J par R ou S dans les commandes de revue et utiliser VillagesJ comme référence. Le duel porte sur les survols aux deux extrêmes. La révision J précède également les changements des artisans. Les notes absolues portent sur les vues aériennes et les deux poses au sol.

La passe R n'obtient que 23 préférences sur 72 contre J. Le jury indépendant attribue 69/100 à l'architecture, 58 au récit, 66 à l'orientation, 81 à la distinction et 39 à la vie des villages. Trop de maisons présentent un mur aveugle depuis l'entrée. S réoriente les pignons, travaille les fenêtres arrière et latérales, alterne les pavillons de la foire et les voûtes de Maulu.

La version S récolte 42 voix sur 72 face à J. Les trois juges reconnaissent la paire témoin et préfèrent unanimement S dans neuf cas. Ils préfèrent unanimement J pour Maulu +7, Balo +7, le Puits +7, Givrecloche +7, Saint-David −7 et Kobor −7. Revoir ces six cas avant validation artistique.

Le jury S donne 66/100 à l'architecture, 61 au récit, 62 à l'orientation, 76 à la distinction et 38 à la vie du village. Les 180 vues sont distinctes et les 168 transitions vérifiées dans le lecteur local. Les contrôles des emprises et de la purification passent. Un avertissement de saturation des ombres persiste dans chaque série. La prochaine passe doit sortir les lieux de travail de l'allée centrale et montrer une production en profondeur. Les plans diffèrent mathématiquement mais la cour centrale reste trop souvent la première impression.

## Passes T et U — les six parvis

La série cible uniquement les six variantes pour lesquelles la référence J avait remporté les trois votes contre S. Les rangs 4 et 7 reçoivent des bâtiments de travail ouverts sur le parvis. Kobor ne reçoit que le séchoir de rang 4 car une maison occupe déjà l'autre côté. Les nouvelles constructions ne sont pas comptées parmi les dix logis.

| Variante | Bâtiments et activité représentée |
|---|---|
| Maulu +7 | Terrasses fruitières, canal et roue d'irrigation |
| Balo +7 | Prismes suspendus à des râteliers sous une toile |
| Puits des Neuf Édits +7 | Canaux de lave sous des arches maçonnées |
| Givrecloche +7 | Deux galeries latérales de tuyaux et de claviers |
| Saint-David −7 | Fours à double cheminée et roues de travail |
| Kobor −7 | Peaux tendues sur les traverses d'un séchoir |

Les ateliers sont statiques. À chaque essai, trois critiques comparent J, S et la nouvelle version. Les colonnes sont mélangées indépendamment pour chaque site. Chaque lecteur choisit une version par lieu en examinant le survol et l'entrée. Les critères sont la direction artistique, les accès et le caractère habité. Il s'agit d'un choix parmi trois versions sur six lieux préalablement sélectionnés. Ces résultats ne sont pas une note globale.

En T, les jurés retiennent T six fois, J sept fois et S cinq fois. L'entrée de l'orgue se termine sur un mur et des blocs masquent le Puits. En U, une ouverture de 4,4 m traverse le buffet sous le clavier et la taille des débris du cratère diminue près du village. La grille des fours laisse voir les braises. Maulu retrouve deux maisons près du bassin et les terrasses se décalent sur les côtés.

Le contrôle automatique couvre les douze plans de base et la variante de Maulu, soit 585 paires de centres. Les quatre défauts simulés en mémoire restent détectés. Le contrôle ne mesure pas les débords des ateliers sur les chemins.


En U, douze choix sur dix-huit vont à U, quatre à J et deux à S. Unanimité pour U au Puits et à Givrecloche. À ANT120 +7, les trois jurés préfèrent J. Sur l’ensemble des 24 variantes, le jury indépendant attribue 68/100 à la réalisation artistique globale, 57 au récit visuel, 67 à l’orientation, 82 à la distinction des variantes et 41 à la vie. Le comptoir revient trop souvent, les ateliers restent déserts et trois silhouettes reposent sur des tuyaux monumentaux. Priorité aux gestes de production en arrière-plan.

Compilation réussie, 180 vues de progression et 48 au sol sans erreur de journal, 168 transitions contrôlées. Catalogue et purification réussis dans Unreal. Les 16 contrôles du Lutrin ne signalent aucun écart. Les performances en jeu restent à mesurer.

## Passes W et X — le deuxième poste de travail

Le rang 2 utilise les deux mains, les coudes et le bassin. Une rotation de manivelle détermine la cible des paumes. Pour 721 positions angulaires, la distance épaule–prise dans le plan du bras va de 27,53 à 64,15 cm pour une portée de 69,25 cm. Cette vérification géométrique ne mesure ni le glissement des doigts ni les intersections avec le décor.

W équipait chaque place d'un treuil. La nouvelle équipe à l'aveugle a donné 68/100 à l'ensemble artistique, 58 au récit visuel, 66 à la lisibilité et 38 à la vie. Les montants du treuil masquaient le visage, le même poste revenait dans les douze zones et les arrière-plans restaient peu occupés.

En X, le mât est reporté du côté du village et l'opérateur pivote pour laisser lire la prise. Le panier monte de 1,06 m en deux tours, reste suspendu puis redescend. Les peaux et les tissus pendent à une traverse. Les sites RES, ANT120, RES079, RES212 et RES345 emploient une meule à trémie qui tourne à demi-vitesse en sens inverse. Ces animations restent visuelles, sans effet économique sur le Lutrin.

Le jury X donne 64/100 à l'ensemble artistique, 54 au récit visuel, 67 à la lisibilité et 44 à la vie. Les jurés changent à chaque passe. L'écart de six points sur la vie ne suffit pas à démontrer un gain général. Le second poste reste masqué par certaines cuves et certains quais, notamment ANT et RES079. À traiter en priorité avec les implantations répétées et les chemins qui s'arrêtent au village.

Les deux séries ont compilé. Chacune comporte 180 vues de progression, 168 transitions contrôlées et 48 vues au sol. Catalogue et purification réussis dans Unreal, ordres et purification dans le Lutrin Web. Les journaux de capture X signalent une saturation de la file de calcul des ombres virtuelles sans erreur bloquante. La fluidité reste à mesurer.

## Passes Y et Z — continuité du terrain et accès

La lisière utilisait une pente fixe depuis le centre d'une parcelle et entrait dans le maillage de collision des maisons. En Y, un maillage indépendant sans collision reprend la hauteur de la zone aux pieds des plantes et des clôtures. Le terrain fournit sa couleur au chemin d'approche. Le virage varie avec le lieu et le signe, la route s'allonge de 4,5 m par rang. Le couvert est actualisé au changement de rang et à la stabilisation du relief. Entre ces deux instants, un décalage temporaire reste possible. Le poste de déchargement de l'Exarchat et les meules des quais se rapprochent de la rue pour éviter les cuves et les parapets.

Sur 24 survols appariés X/Y, trois jurés indépendants retiennent Y 65 fois sur 72. Ils sont unanimes sur 19 lieux et reconnaissent tous la paire témoin identique. Le Puits +7 et Zima +7 conservent deux préférences pour X. Ce résultat compare les lisières sur deux versions particulières. Les notes absolues Y restent loin de la cible. Direction artistique 74, exécution 61, récit visuel 54, orientation 72, distinction 81 et vie 46 sur 100.

Z ouvre un passage sous les pages du registre de Kobor au pôle Glace et conserve le coffre verrouillé à l'autre pôle. À Teoco, le quai des Éclusiers reçoit une passerelle entre les deux bras du canal.

Le jury indépendant Z attribue 74 à la direction artistique, 58 à l'exécution, 52 au récit visuel, 68 à l'orientation, 81 à la distinction et 43 à la vie. Les critiques convergent sur la répétition du client au bol et le manque de résultats visibles des gestes. Les vues confirment les deux ouvertures, sans essai de traversée à pied.

Deux compilations réussies. Pour chaque série, 180 vues distinctes, 168 transitions et 48 captures au sol, sans erreur dans les journaux. L'avertissement sur les ombres virtuelles reste présent. Les tests Catalogue et Purification réussissent sur les deux versions. Ces modifications de terrain et de décor restent propres au pilote Unreal.

## Passes AA et AB — voir la commande et reconnaître le geste

En AA le client garde les mains sur un support qui reste horizontal quelle que soit la flexion des coudes. Le lot est transféré une seule fois depuis le vendeur. Les deux mains tiennent le cadre des étoffes, le berceau des pièces de fonderie, le registre ouvert, le sac de grain ou la caissette des jardins selon le lieu. Les tuyaux, clochettes et rouleaux cachetés ont leur propre géométrie.

Le jury AA donne 73 en direction artistique, 59 en exécution, 54 en lisibilité narrative, 68 en orientation, 76 en distinction et 44 en vie. Les gros plans montrent que les tuyaux de Givrecloche cachent le musicien. Les cuves de plusieurs métiers se ressemblent encore.

AB déplace les grands tuyaux à l'arrière du clavier. Maulu reçoit un billot avec ses deux rameaux, Zima un chevalet à cornes et le Puits des rouleaux de décrets scellés. L'Exarchat garde sa cuve à teinture. Le mouvement des outils dépend de la tâche.

Les gros plans confirment que le musicien est visible et que les quatre postes se distinguent. Le jury AB note 75 en direction artistique, 62 en exécution, 48 en récit visuel, 68 en orientation, 78 en distinction et 40 en vie. L'accumulation d'objets sur la même allée ne résout pas le problème des places désertes. Les prochaines corrections doivent déplacer des habitants entre les bâtiments, montrer le produit du travail et tenir compte des créatures.

Le contrôle indépendant de cohérence ne relève pas de faction modifiée. À Zima, le sac de grain est un choix de décor sans référence explicite dans le récit, à reprendre. Chaque passe compile, avec 180 vues de progression, 168 transitions, 48 vues de rue et 48 gros plans. Les tests Catalogue et Purification réussissent. Les avertissements de saturation des ombres virtuelles persistent.

## Passes AC, AD et AE — les porteurs dans les rues

Les porteurs des rangs 6 et 7 faisaient demi-tour devant le village. Ils desservent maintenant les ateliers intérieurs en suivant deux itinéraires décalés, avec un arrêt et un demi-tour à chaque extrémité. La largeur et la distance varient entre les quais, les halles et les parvis. Les charges sont liées aux produits locaux. À Zima, le client porte une selle à deux cornes au lieu du sac de grain.

AC donne 74 en direction artistique, 59 en exécution, 47 en récit visuel, 62 en orientation, 78 en distinction et 43 en vie. Les rayons lancés sur la scène puis sur les seules pièces du quartier en AD placent certains porteurs en suspension. Le défaut reste visible à Saint-David et Givrecloche. AE utilise les cotes des marches du Nord et du quai de Teoco, et suit le terrain ailleurs. L'option de diagnostic -MzVerifierPas journalise la hauteur du terrain, la cote retenue et la position effective du corps.

Le comparateur duel-villages.cjs accepte désormais --sol pour comparer deux instants par rue. Sur les 24 rues appariées AB et AD, AD reçoit 46 préférences sur 72 avec huit unanimités. Les trois lecteurs reconnaissent le témoin identique. Les notes de la comparaison sont 64 pour la qualité artistique, 46 pour le récit et 58 pour la vie. Elles portent sur les images des deux versions.

Le duel AB et AE donne 63 préférences sur 72 à AE et 17 unanimités, témoin reconnu par les trois lecteurs. Appréciations absolues des scènes comparées, art 67, récit 54 et vie 56. Le manque de réactions entre habitants persiste. Les séries AC et AD couvrent chacune 180 paliers et 48 vues au sol. Le contrôle ciblé AE couvre les 48 vues de rue. Les 11 594 positions relevées s'écartent au maximum de 2,8 cm de la cote calculée, soit le balancement de marche. Cette mesure contrôle la position du corps, pas les intersections de chaque chaussure. Catalogue et Purification passent sur les trois versions, les 16 contrôles Web sont conformes.

## Passes AF et AG — travailler à deux

L'Exarchat et Kobor mettent leurs artisans face à face pour tendre une pièce de tissu ou une peau. À Balo, deux verriers tournent une paraison entre leurs cannes. Les artistes de Givrecloche se lancent un dé ou un grelot selon le camp. Dans chaque cas, l'objet mobile est unique et son animation est calculée après la pose des deux personnages, en prenant leurs paumes pour points de référence. Au rang 2, le premier artisan travaille seul sur le cadre. Le second le rejoint au rang 5.

Le jury AF donne 78 en direction artistique, 64 en exécution, 58 en récit, 81 en orientation, 88 en distinction et 62 en vie. Le duel au sol face à AE donne 50 préférences sur 72 pour AF, dont 24 sur 24 dans les huit variantes concernées par les binômes. Les trois lecteurs ont identifié le témoin. Les seize autres rues ne changent pas de métier dans cette passe. Leurs animations ne sont pas synchronisées entre les deux séries, ce qui limite l'interprétation des choix.

En AG, les bouteilles de Balo passent sur les côtés et les binômes sont réorientés. Dans les douze zones, les porteurs du rang 6 et du rang 7 se tournent l'un vers l'autre quand ils se croisent. L'un lève sa charge, le second répond à son passage.

Le jury AG note 77 en direction artistique, 65 en exécution, 63 en récit, 77 en orientation, 84 en distinction et 65 en vie. Par rapport à AE, AG obtient 53 préférences sur 72 dont 23 sur les 24 choix concernant les binômes. Quatorze rues font l'unanimité en faveur d'AG et les trois témoins sont reconnus. Les notes absolues restent loin de 98. Les gestes commerciaux répétés, le manque de contraste dans les rues bleues et la faible lisibilité des voies secondaires persistent.

L'agent de cohérence a vérifié les 22 mondes et les deux camps des quatre sites. À Givrecloche, le dé et le grelot interprètent les paris et l'orgue. À Balo, les artisans façonnent le verre après sa récolte, la foudre garde son rôle dans sa formation. Les peaux de Kobor et les tissus de l'Exarchat restent à différencier selon leur histoire aux deux pôles.

Les deux passes compilent. Chacune couvre 180 vues de progression, 168 transitions et 48 vues de rue. Catalogue et Purification réussissent. Les journaux de rendu ne signalent aucune erreur et contiennent toujours un avertissement sur la file de calcul des ombres virtuelles.

## Passes AH et AI — pesée à Cezo et paysages habités

Le marché de Cezo reprend un détail de sa chronique. Le plongeur propose une branche de corail et le souffleur ses perles de verre bleu. Le fléau de la balance s'incline et les deux plateaux restent horizontaux. Trois perles évoquent la pénurie et sept l'abondance. Ce choix visuel n'affecte pas les quantités dans le Lutrin. À Kobor, la suie du Mensonge couvre les peaux et la Vérité en révèle la doublure. À l'Exarchat, une poche est cousue sous la pièce de contrebande de la Nuit.

Le jury AH note 76 en direction artistique, 63 en exécution, 64 en récit, 79 en orientation, 86 en distinction et 68 en vie. Dans le duel AG et AH, AH est retenue 51 fois sur 72 dont 16 sur 18 à Cezo, Kobor et l'Exarchat. Les trois lecteurs ont reconnu le témoin identique. Le contraste des habitants dans les scènes bleues reste critiqué.

En AI, essai local, les groupes extérieurs suivent la pente et la polarité. Leur position varie à chaque rang. Les conifères de la taïga, les palétuviers sur racines échasses, les vergers, les sillons, les séchoirs de la lagune et les bancs rocheux prennent place dans le maillage de lisière sans collision. Le couloir d'arrivée reste réservé.

Le jury AI note 76 en direction artistique, 63 en exécution, 59 en récit, 73 en orientation, 82 en distinction et 61 en vie. En survol, AI recueille 50 choix sur 72 et 13 unanimités. Le témoin est reconnu. Les trois lecteurs préfèrent AH à Balo +7 et Zima +7. Sur les pentes, des bancs de roche trop réguliers et des herbes au flanc du canyon dégradent l'implantation. Le paysage AI reste en essai local pour corriger ces cas avant intégration.

Les deux séries ont compilé avec 180 vues distinctes, 168 transitions et 48 captures au sol par série. Catalogue et Purification réussissent. Les journaux ne signalent aucune erreur de rendu et contiennent l'avertissement de saturation des ombres virtuelles.

## AJ · 19 décembre · Lisières et relief

Les massifs de conifères, vergers, palétuviers, gerbes et bancs rocheux testent le relief dans quatre directions et la limite de la zone. Les cultures et les traverses rejettent les pentes les plus faibles. Les blocs de roche sont plus bas et irréguliers.

Comparaison à AH sur 24 survols. 49 choix sur 72 pour AJ, 10 accords unanimes, témoin reconnu par les trois lecteurs. À Zima +7 les trois s'abstiennent. À Balo +7 deux préfèrent encore AH et un s'abstient. Ne pas ajouter de rochers sur le flanc de cette dune sans revoir le relief.

Jury à l'aveugle sur les vues de rue et les survols. Direction artistique 79, exécution 66, récit 62, orientation 74, distinction 85 et vie 68 sur 100. Les accès latéraux sont difficiles à lire. Les places en demi-cercle et le client entre deux étals reviennent trop souvent.

Compilation réussie. 180 vues distinctes, 168 transitions visibles, 48 vues de rue. Catalogue et Purification réussissent. Aucune erreur dans les deux journaux de capture. Saturation ponctuelle des ombres virtuelles toujours signalée.

## AK · 19 décembre · La cloche et le sceau

Les treuils ne remontent plus une même benne de minerai. À Falardeau, la Mémoire réunit la cloche, ses quarante clous et son battant. L'Oubli en garde des éclats suspendus. Dans le Puits des Neuf Édits, le sceau de jade descend sur la cire. La Liberté le sépare en deux au-dessus d'une fissure incandescente.

Trois critiques à l'aveugle préfèrent tous AK sur les deux versants du Puits et sur Falardeau +7. Tous s'abstiennent sur Falardeau −7. Les vingt autres rues servent de comparaison et récoltent une préférence isolée pour AK et 59 abstentions. Témoin reconnu. Direction artistique 78, exécution 63, récit 62, orientation 81, distinction 84 et vie 65 sur 100. Les mains restent dans l'ombre. La symétrie et les meules répétées affaiblissent les métiers.

Compilation, Catalogue et Purification réussis. 180 captures distinctes, 168 transitions visibles et 48 vues de rue. Aucune erreur de capture. Les deux journaux signalent une saturation des ombres virtuelles. Pilote relancé à Falardeau +7, douze zones chargées.

## AL et AM · 19 décembre · Outils et circulation

Les habitants de Teoco gardent leur meule de maïs. À Maulu une roue entraîne trois godets devant l'auge. Le dernier emplacement reste vide. À Tezcamixtli les paniers restent verticaux sur leurs axes. À Zima le maillet frappe un tambour de peau entre deux cornes. À Gramir les peignes du batteur passent devant la proclamation. Le rythme de la manivelle varie avec le métier.

AL contre AK obtient 23 choix sur 72, dont deux accords unanimes, sur des vues de rue prises à des moments différents. Les métiers restent en partie cachés derrière les palissades. Le jury note la direction artistique 78, l'exécution 65, le récit 61, l'orientation 79, la distinction 83 et la vie 62 sur 100.

AM avance quatre machines, accroche les étoffes de l'Exarchat, couvre les étals de Balo et Gramir et différencie les trajets des acheteurs. Le cap et les pas suivent la courbe. À Zima et à Kobor, le client descend de la halle entre les porteurs.

AM contre AL obtient 45 choix sur 72 et 11 accords unanimes. Les lecteurs préfèrent tous AL à Balo sur les deux versants, à Gramir +7 et à Falardeau −7. L'ombre des abris masque des gestes. Direction artistique 76, exécution 63, récit 62, orientation 78, distinction 84 et vie 59. Le témoin est reconnu dans les deux séries. Des passants à des moments différents faussent la comparaison de certaines paires. Ces préférences ne démontrent aucun gain absolu.

Chaque série a compilé. Catalogue et Purification réussissent. Par série, 180 vues distinctes, 168 transitions visibles, 48 vues de rue. Aucune erreur de capture. Saturation ponctuelle des ombres virtuelles dans les quatre journaux.

Version de travail relancée à Zima −7. Prochaine passe, dégager les mains à Balo et Gramir et synchroniser les prises de vue avant de juger la circulation.

## AN à AP · 19 décembre · Regards, exposition et reproductibilité

La commande de capture avec `-MzVillage -MzCadence` pose les personnages à 3,60 s et 7,31 s pour comparer la marche et la remise du lot sur les deux versants. Sans cette option le temps du jeu continue normalement. Cette méthode synchronise les gestes. Elle ne teste ni la fluidité ni toutes les collisions d'une marche complète.

AN établit la référence de 48 vues au sol. AO remplace la tente de Balo par des fulgurites suspendues et ouvre le toit de Gramir côté Vent. L'essai d'éclairage direct surexpose les marchands. Les trois critiques le signalent. AO reçoit 31 préférences sur 72, dont 7 rues unanimes, avec 78 en direction artistique, 63 en exécution, 62 en récit, 79 en orientation, 83 en distinction et 57 en vie.

AP conserve les abris corrigés, recule la lumière et réduit son intensité de plus de 90 %. Les têtes, mèches, coiffures et barbes suivent une articulation du cou. Le client acquiesce après la remise. Le vendeur relève les yeux à l'approche, puis suit le colis. Les porteurs répondent au salut. Les artisans suivent la charge ou le lancer.

AP est préféré à AN dans 61 votes sur 72. Les trois lecteurs reconnaissent le témoin et s'accordent sur 15 vues sur 24. Les notes absolues restent faibles. Direction artistique 76, exécution 64, récit 61, orientation 81, distinction 76, vie 58. Les rues bleues absorbent encore les costumes. Les deux ateliers et la transaction se répètent trop souvent.

AO et AP ont compilé. Chacun passe Catalogue et Purification, produit 180 vues distinctes, 168 transitions visibles et 48 vues de rue. Aucun journal de ces quatre captures ne contient d'erreur. Tous signalent une saturation ponctuelle des ombres virtuelles. Pilote relancé à Falardeau +7, douze zones chargées.

## AQ et AR · 19 décembre · Sept métiers dans la rue

Dans les sept quartiers sans atelier en binôme, le cinquième habitant quitte le bord de la place. À Falardeau il présente la cloche ou son battant. Au Puits il déroule l'édit ou ses lambeaux. À Zima il répond au tambour avec la corne. À Teoco il montre la colonne interrompue du registre. À Maulu il compte les rations sur l'outre. Les gerbes de Gramir et le boulier incomplet de Tezcamixtli complètent la série.

AQ recueille 35 des 42 préférences possibles dans les 14 rues concernées, avec une majorité dans chacune. Les dix autres rues obtiennent 30 abstentions. Sur 100, direction artistique 76, exécution 63, récit 61, orientation 82, distinction 84 et vie 65. Les outils et les costumes se confondent toujours par endroits.

AR articule les coudes, genoux et chevilles des porteurs et des seconds artisans. Les témoins prennent appui avant de lever leur charge et la ramènent contre eux. Le boulier et la gerbe descendent pour dégager les visages. Les pas de Teoco côté Eau reprennent la hauteur des douze lattes de la passerelle. Sur un cycle de 16 secondes échantillonné tous les centièmes de seconde, la plus petite distance horizontale calculée entre les centres du client et du témoin est de 1,74 m. Ce contrôle des trajectoires ne couvre ni les outils ni les obstacles.

AR recueille 33 votes sur 72, dont huit accords unanimes. Témoin reconnu dans les deux comparaisons. Les trois préfèrent la correction des appuis côté Eau de Teoco et préfèrent AQ côté Pierre et dans le jardin côté Vent. Il reste à contrôler les marches pendant la traversée. Le jury donne 76 en direction artistique, 62 en exécution, 56 en récit, 82 en orientation, 76 en distinction et 58 en vie. La répétition des livraisons empêche encore d'identifier les gestes de production.

Chaque version a compilé et passé Catalogue et Purification, avec 180 captures distinctes, 168 transitions et 48 vues de rue à instants fixes. Les quatre journaux signalent une saturation ponctuelle des ombres virtuelles et aucune erreur. AR a aussi fourni 48 vues distinctes au temps du jeu, sans erreur de capture. Pilote relancé à Zima −7, douze zones chargées.

## AS et AT · 19 décembre · Des matières au comptoir

Les deux jurys comparent les essais à AR. AS incline les comptoirs vers les façades. La clientèle cache les vendeurs et leurs outils. L'essai ne recueille qu'une seule préférence sur les 72 votes et est écarté. Direction artistique 76, exécution 63, récit 58, orientation 81, distinction 84 et vie 65 sur 100.

AT inverse les angles et garde l'axe droit des deux quais. L'arrivée, le dernier pas et l'objet échangé suivent le point de remise. Six quartiers reçoivent désormais une matière à travailler avant de rendre le produit. Falardeau récupère le bronze de la cloche, l'Exarchat les murex de Zoé, Balo le verre de foudre et Kobor les peaux. Maulu et Tezcamixtli reçoivent des rameaux. Le matériau passe de la corbeille aux mains du fabricant puis sur l'établi. La substitution finale reste une transition de taille entre deux maillages.

Pour revoir le dépôt et la reprise de l'outil de près, ajouter `-MzVillage -MzCadence -MzDepot -MzEtal` aux options de capture. Les temps de 5,19 s et 6,14 s complètent l'approche et la livraison habituelles. 48 vues distinctes supplémentaires, sans erreur de capture.

AT obtient 42 préférences sur 72, dont 8 rues unanimes. Les quatre vues des quais sont indécidables pour les trois critiques. Tous préfèrent AR à l'Exarchat +7. Les témoins sont reconnus. Direction artistique 76, exécution 64, récit 58, orientation 82, distinction 86 et vie 66. Les deux étals face à face et l'allée centrale restent trop systématiques. Les objets sont difficiles à lire à distance.

AS et AT ont compilé et passé Catalogue et Purification. Par version, 180 vues distinctes, 168 passages de niveau visibles et 48 captures de rue synchronisées. Aucune erreur dans ces quatre journaux, qui signalent encore une saturation ponctuelle des ombres virtuelles.

## AU · 19 décembre · Le treizième lot de Givrecloche

La roue du Chapitre montre douze cartons percés et le carton muet. Elle ralentit, dépasse légèrement le cran puis revient au carton d'or. Le visiteur porte la mise jusqu'à la banque. Le lot revient à la Maison. La brume cache son contenu sous la glace dépolie. Dans la clarté, les tuyaux sont visibles.

Les trois lecteurs à l'aveugle préfèrent AU aux deux extrêmes de Givrecloche. Sur les 22 autres rues non ciblées, 64 abstentions et deux choix isolés. Témoin reconnu. Direction artistique 77, exécution 65, récit 61, orientation 83, distinction 86, vie 65 sur 100. Les ombres des scènes bleues, la répétition des silhouettes et les rues latérales vides restent à traiter. Les vues fixes ne mesurent pas la fluidité de la roue.

Compilation réussie. 180 vues distinctes, 168 transitions visibles et 48 prises de rue synchronisées. Les journaux de capture ne contiennent aucune erreur et signalent encore la saturation des ombres virtuelles. Le premier journal des tests s'interrompt au lancement de Catalogue. En reprise isolée, Catalogue et Purification se terminent avec succès et le code de sortie vaut zéro. Les messages de condition non satisfaite au démarrage de l'éditeur précèdent les deux tests et apparaissaient déjà dans AT.
