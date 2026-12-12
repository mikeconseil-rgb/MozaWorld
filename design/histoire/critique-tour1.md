# Critique des douze dossiers d'histoire du pilote (fiche v3)

*12 déc. 2026. Lus en entier : CIT, DON, RES, ANT, MAR, RES122, DON045, RES345, RES212, ANT120, RES079, RES227. Les passages entre guillemets attribués à un dossier sont des citations exactes, vérifiées par script ; mes réécritures sont en italique.*

## 1. Verdict

- **Lot accepté sous corrections, refusé en l'état sur l'objectif de ressemblance.** Aucune zone illisible, mais les douze sortent du même moule : ressemblance moyenne de 18 % entre zones sur ma grille de dix traits (objectif 5 %), onze paires à 40 % ou plus.
- **Moyenne 75,9 sur 100, écart type 6,4** (de 62 à 86). Une seule zone à 85 ou plus (8 %), deux à 69 ou moins (17 %).
- **Zones renvoyées : 0 refusée (aucune sous 60), 2 à reprendre** (ANT120 à 62, RES212 à 65) **et 4 renvoyées pour ressemblance** avec une voisine (RES345, DON045, RES122, et de nouveau ANT120). Les douze ont une liste de corrections.

Je n'ai refusé aucune zone parce qu'aucune n'est du « charabia » : on peut toutes les redire en deux phrases. Le refus porte sur le lot, pas sur un texte.

## 2. Les trois défauts systémiques

### Défaut 1 : un seul squelette pour douze zones

La recette du lot : *une règle de part (un sur N) fait vivre le lieu ; un pressé de bonne foi la rompt à une date ronde ; depuis, une chose avance de tant par an, et quelqu'un qui connaît le chiffre se tait.*

| Mesure | Fréquence |
|---|---|
| Chapitre 2 bâti sur une règle ou un pacte (la consigne offrait aussi « la richesse ») | 12 sur 12 |
| Règle en forme de part ou de quota chiffré : une sur deux, sur trois, sur six, sur dix, sur treize, la quatrième | 10 sur 12 (tout sauf CIT et DON) |
| Formule « la règle tient en une phrase » ou « en deux lignes » | 6 sur 12 (CIT, ANT, RES122, RES212, RES345, RES227) |
| Bascule datée de vingt à quarante ans | 7 sur 12 ; « quarante ans » ou « quarante hivers » sert de date dans 5 (DON, MAR, RES122, DON045, RES345) |
| Le fautif est un inventeur ou un bienfaiteur nommé, qui ne voulait de mal à personne | 4 sur 12 (Zanobi, Lungo, Themba, Mkhize) |
| Une grandeur qui avance de « tant par an » ou « par génération » | 8 sur 12 |
| Un personnage sait le chiffre ou la vérité et « se tait » | 10 sur 12 (19 occurrences) |
| Une « Mère des… » au centre | 5 des 6 zones Ressource (Gerbes, Coraux, Braises, Herbes, Dunes) |

Deux exemples. RES345 : « La règle tenait en une phrase : un panier de braise pour une vache qui donne au mur. » RES227 : « La règle tient en une phrase : une poignée dans la paume, une poignée dans le feu. » Même auteur, même tournure, même fonction, à trois cents lignes d'écart.

**Consigne qui corrige.** Par lot de douze : trois règles de part au plus ; une seule « Mère » ; aucune date de bascule répétée (un tableau des dates est tenu avant d'écrire) ; au moins quatre zones dont le chapitre 2 est une richesse ou une alliance, sans proportion à respecter ; au moins quatre dont le chapitre 3 n'a pas de fautif (un accident, une victoire, une arrivée). La formule « tient en une phrase » est bannie.

### Défaut 2 : des chiffres, des noms et des règles qui changent d'un champ à l'autre

Dix zones sur douze ont au moins une incohérence interne qu'un joueur ou l'équipe du décor verra (détail en section 4). S'y ajoutent des noms en double entre zones : Gleb (le prince noyé de CIT et l'inspecteur de DON045), Mandla (le chef berger d'ANT120 et le marchand de verre de RES227), Coyal (RES) et Coyol (RES079), deux Sipho dans la seule ANT120.

Deux exemples. CIT : « La cour monta d'une main par génération » contre « vingt mètres d'écorces jetées par dix générations » (dix mains font un mètre, pas vingt). ANT120 : « elle n'en ouvre qu'une par jour » contre « Nomvula ouvre encore l'aube au lever et midi au zénith » (deux portes le même jour, et ce n'est pas elle qui tient la clé).

**Consigne qui corrige.** Avant de rendre, chaque conteur dresse en dix lignes sa table des faits (dates, durées, hauteurs, qui tient quel objet, énoncé exact de chaque règle) et vérifie chaque champ contre elle. Un registre commun des prénoms du lot interdit tout doublon. `verif.py` peut contrôler les doublons de noms ; le reste se relit.

### Défaut 3 : le gabarit de phrase et la charge de la voix haute

| Mesure | Fréquence | Seuil de la fiche |
|---|---|---|
| Chapitres qui finissent sur une phrase de 10 mots ou moins | 21 sur 60 (35 %) | un sur trois |
| Chapitre 5 qui finit ainsi | 6 sur 12 | un sur trois |
| Titre du chapitre 5 en « X ou Y » ou « Deux… » | 12 sur 12 | |
| Chapitre 5 en deux volets symétriques « Vers… Mais… Vers… Mais… » (ou « Si… Mais… Si… Mais… ») | 12 sur 12 | |
| Chapitre 4 qui dépasse trois noms propres dans son paragraphe | 6 sur 12 (ANT, MAR, RES122, RES212, RES227, RES345) | 15 % |
| Formule de la consigne recopiée : « Ce qui menace… » ou « … choses menacent » | 6 sur 12 | |
| Quêtes ouvertes par « demande au héros » | 19 fois, 11 dossiers | |
| Le mot « trois » | 133 fois, 12 dossiers | |
| Le mot « quarante » | 43 fois, 9 dossiers | |

Deux exemples. CIT finit sur « Jamais les deux. », ANT120 sur « Comptez avant elle. » : trois mots, la chute sèche que la fiche demande de compter. RES345 écrit « Ici, la pénurie n'est pas un manque d'eau ou de pain. » et RES212 « ici la pénurie ne vide pas d'abord les greniers » : deux conteurs répondent à la consigne au lieu de raconter.

**Consigne qui corrige.** Une chute de 10 mots ou moins dans un chapitre sur cinq au plus, jamais au chapitre 5. Le chapitre 5 ne prend la forme en deux volets qu'une fois sur deux : sinon il suit un personnage qui hésite, ou une journée. Au chapitre 4, deux personnes nommées au plus, sans patronyme ; les autres attendent le champ `personnages`. Aucun mot de la consigne (« ce qui menace », « pénurie », « la pente ») dans la narration.

## 3. Notes

Grille : clarté 30, tension 20, joueur 15, image propre 15, voix 10, voix haute 10.

| Zone | Conteur | Note | Clarté | Tension | Joueur | Image | Voix | Voix haute |
|---|---|---|---|---|---|---|---|---|
| RES079 Teoco | A | **86** | 27 | 16 | 14 | 13 | 9 | 7 |
| RES122 Cezo | B | **81** | 27 | 14 | 13 | 11 | 9 | 7 |
| RES227 Balo | D | **80** | 26 | 18 | 13 | 9 | 7 | 7 |
| ANT Lucioles | B | **80** | 26 | 13 | 14 | 12 | 9 | 6 |
| RES Tezcamixtli | D | **78** | 22 | 18 | 12 | 13 | 8 | 5 |
| DON Neuf Édits | C | **78** | 24 | 16 | 13 | 9 | 8 | 8 |
| CIT Berestograd | A | **77** | 20 | 18 | 12 | 14 | 8 | 5 |
| MAR Givrecloche | C | **76** | 21 | 14 | 14 | 12 | 8 | 7 |
| RES345 Zima | D | **76** | 25 | 16 | 12 | 8 | 7 | 8 |
| DON045 Kobor | A | **72** | 18 | 17 | 12 | 11 | 8 | 6 |
| RES212 Gramir | B | **65** | 24 | 10 | 12 | 8 | 3 | 8 |
| ANT120 Maulu | C | **62** | 15 | 14 | 12 | 7 | 8 | 6 |

Par conteur : A 78,3 ; D 78,0 ; B 75,3 ; C 72,0. Test de l'échange passé aux trois zones sous 75 : aucune ne survit avec le nom d'une autre zone du même type, donc aucune image propre plafonnée à 5. Test « et alors ? » : les douze disent ce que fait le joueur (champ `possession`), aucun plafond à 10.

### CIT, Berestograd (A) : 77

| | |
|---|---|
| Phrase la plus faible | « Au printemps, l'aîné, Gleb, se noya au gué devant trois gardes qui regardaient ailleurs, et le cadet, Vsevolod, monta au trône sous le nom de règne d'Iaropolk, celui qu'on lit sur les stèles. » |
| Réécriture | *Au printemps, l'aîné se noya au gué, devant trois gardes qui regardaient ailleurs. Le cadet, Vsevolod, monta au trône.* |
| Verdict | Le meilleur appât du lot (une lettre qu'on n'ose pas déplier), gâché à l'oreille par trois prénoms pour deux frères et par un secret qui contredit le récit déjà en jeu. |

### DON, le Puits des Neuf Édits (C) : 78

| | |
|---|---|
| Phrase la plus faible | « Les Édits n'étaient pas des caprices, et c'est là que le puits est sournois. » |
| Réécriture | *Les Édits n'étaient pas des caprices : la lave les écoutait.* |
| Verdict | La règle se comprend et le double sens de « garde » est loyal ; mais on ne sait pas qui a tenu le sceau depuis quarante ans, et le joueur ne connaît que trois Édits sur huit. |

### RES, les Chinampas de Tezcamixtli (D) : 78

| | |
|---|---|
| Phrase la plus faible | « Seules les racines qui poussent d'un dormeur retiennent une terre qui flotte. » |
| Réécriture | *On comprit alors pourquoi : la terre d'une île qui flotte ne tient que si quelqu'un dort dedans et y prend racine.* |
| Verdict | Le mystère le plus fort avec Balo, mais la loi du lieu est dite comme un axiome, le lac « monte » alors qu'il a été bu, et quatre noms ne passent pas à voix haute. |

### ANT, l'Exarchat des Lucioles (B) : 80

| | |
|---|---|
| Phrase la plus faible | « Il n'est pas venu pour le paysage : la vase de cette mangrove porte le murex, le coquillage à épines dont la glande donne la pourpre, et trois côtes attendent cette teinture. » |
| Réécriture | *Il a vu ce que porte la vase : le murex, un coquillage à épines. On lui presse la glande, il en sort la pourpre.* |
| Verdict | Publiable après trois retouches de chiffres ; six noms grecs à rallonge pour une histoire de nasses, et un enjeu plus comptable que dangereux. |

### MAR, la Foire de Givrecloche (C) : 76

| | |
|---|---|
| Phrase la plus faible | « Elle la mit en jeu un soir de brume, sur trois dés, sans écouter l'orgue. » |
| Réécriture | *Elle misa la cloche sur un lot de fourrures, un soir de brume, sans écouter l'orgue.* |
| Verdict | La meilleure règle de jeu du lot (écouter le silence de l'orgue), mais le jour où tout bascule mélange dés et enchères, n'a pas de date, et les deux pôles sont blancs tous les deux. |

### RES122, le Récif de Cezo (B) : 81

| | |
|---|---|
| Phrase la plus faible | « Ils ont vite compris ce que tout planteur comprend. » |
| Réécriture | *Ils ont vu une chose : le corail de Cezo ne pousse que là où une main l'attache.* |
| Verdict | L'histoire la plus claire du lot, la voix de B intacte ; son tort est d'être la sœur d'ANT (une part vendue en une saison, une bête-mère qui cesse de donner). |

### DON045, la Taïga de Kobor (A) : 72

| | |
|---|---|
| Phrase la plus faible | « L'inspecteur dit vrai sur la vente, mais il prend la dîme deux fois, une pour le trésor et une pour lui, et il veut abattre la cheffe : elle garde, cousue dans son manteau, une plainte au tsar marquée par chaque famille, qui le nomme avec le voïévode. » |
| Réécriture | *L'inspecteur dit vrai : c'est bien elle qui a vendu. Mais il vole, lui aussi, une peau sur dix. Et Vera porte, cousue dans son manteau, la plainte du hameau qui le dénonce.* |
| Verdict | Un secret excellent (on a fait taire l'homme qui venait alléger la charge) noyé sous deux inspecteurs, deux voïévodes, un tsar, un marchand et un mort montré dans la glace. |

### RES345, le Canyon de Zima (D) : 76

| | |
|---|---|
| Phrase la plus faible | « Ici, la pénurie n'est pas un manque d'eau ou de pain. » |
| Réécriture | *À Zima, manquer, c'est avoir froid exprès.* |
| Verdict | Claire et inquiétante, mais c'est Balo avec de la bouse à la place de l'eau : même inventeur compatissant, même mesureuse solitaire, mêmes boucliers, mêmes sons. |

### RES212, la Steppe de Gramir (B) : 65

| | |
|---|---|
| Phrase la plus faible | « Gramir penche d'un côté ou de l'autre selon ce qu'on y fait pousser. » |
| Réécriture | *À Gramir, le sol suit la semence : l'orge le donne au vent, l'herbe le garde et reprend la route.* |
| Verdict | Lisible, et c'est tout : le ravin met six ans à menacer quoi que ce soit, le gardien est un loup de catalogue, et le chapitre 3 est écrit dans la voix de A. |

### ANT120, l'Oasis de Maulu (C) : 62

| | |
|---|---|
| Phrase la plus faible | « Par la porte de l'aube entrent les bêtes de la nuit, par la porte de midi les bêtes du soleil, jamais ensemble : une seule clé ouvre les deux, et elle n'en ouvre qu'une par jour. » |
| Réécriture | *Les bœufs de givre entrent par la porte de l'aube, les bêtes du soleil par la porte de midi. Une seule clé ouvre les deux, jamais en même temps.* |
| Verdict | Une zone dont tout repose sur une règle ne peut pas se tromper sur sa règle : la clé, la soif héritée et la sortie par la porte de midi changent d'un champ à l'autre. À reprendre. |

### RES079, les Ruines de Teoco (A) : 86

| | |
|---|---|
| Phrase la plus faible | « Un peuple de guerriers soumit les sept villages de la haute vallée et, pour les tenir, fonda Teoco au pied d'une colline de lave rouge, légère et pleine de bulles, qui se taille à l'herminette. » |
| Réécriture | *Des guerriers soumirent les sept villages de la haute vallée. Pour les tenir, ils fondèrent Teoco au pied d'une colline de lave rouge, si légère qu'on la taille à l'herminette.* |
| Verdict | La seule zone Ressource sans « Mère » et sans fautif compatissant ; publiable telle quelle une fois la première phrase coupée en deux. |

### RES227, les Dunes de Balo (D) : 80

| | |
|---|---|
| Phrase la plus faible | « Ce qui menace tient en deux mesures. » |
| Réécriture | *Deux chiffres font peur à Balo.* |
| Verdict | La tension la mieux chiffrée du lot (un ver qui passe de trois cents à deux cents pas), mais le compte d'eau ne tombe pas juste et l'image perd des points pour sa jumelle de Zima. |

## 4. Corrections par zone

Format : `champ` ; citation ; ce qui ne va pas ; remplacement proposé.

### CIT

1. `histoire[0].txt` ; « La cour monta d'une main par génération » ; contredit `lieux.cour.pourquoi` « vingt mètres d'écorces jetées par dix générations » ; *La cour monta de deux mètres par génération.*
2. `secret.question` ; « qui ne savait pas lire » ; la réponse dit « qui apprit seule ses lettres en raclant », alors que le récit déjà en jeu dit qu'elle ne savait pas lire et qu'on l'avait choisie pour cela. Le dossier contredit l'existant. *Ouliana ne lisait pas : elle reconnut le sceau du kniaz, qu'elle voyait sur chaque décret, et garda l'écorce pour cela.*
3. `secret.reponse` ; « Au dos, d'une main d'enfant, elle a copié les noms des trois gardes. » ; d'où les copie-t-elle, si elle ne lit pas ? *L'ordre nomme les trois gardes. Le troisième est Ilarion.*
4. `personnages.daria.cache` ; « Sa mère lui a appris les lettres en cachette » ; même contradiction ; *Un moine de passage lui a appris les lettres en cachette.*
5. `histoire[2].txt` ; phrase la plus faible ci-dessus ; trois prénoms pour deux frères ; garder « Iaropolk » pour le seul champ `role`, ou le supprimer.
6. `niveaux.7.decor` ; « sur une neige tassée dure comme un plancher » ; le −7 est déjà sous « Une neige poudreuse » : les deux pôles sont blancs au sol. *sur des rues balayées jusqu'au rondin, sans un flocon sur les toits peints.*
7. `niveaux.7.rencontres` ; « le frère noyé, juge aux cheveux mouillés » ; un mort revenu qui juge : à la limite du registre, à faire valider.
8. Nom : « Gleb » est aussi l'inspecteur de DON045. En changer un.
9. `accroche` ; « fait racler sa propre boue » ; incompréhensible à la première écoute. *Une ville qui écrivait tout sur l'écorce efface ses propres lettres pour qu'on oublie un prince noyé.*
10. `histoire[0].txt` et `histoire[4].txt` ; « C'était seulement plus commode que de brûler. » et « Jamais les deux. » ; deux maximes de chute dans un seul dossier (tic banni de A). Garder la première.

### DON

1. `secret.reponse` ; « Ceux qui ont pris le sceau après lui y sont restés aussi, gardiens de leur étage. » ; l'histoire n'en dit rien et `histoire[3].txt` montre « le sceau attend sur son coussin de basalte ». Combien sont-ils, et comment le sceau revient-il ? Ajouter au chapitre 4 : *Trois gouverneurs avant Wei sont descendus le prendre. Aucun n'est remonté, et le sceau est chaque fois revenu sur son coussin.*
2. `histoire[0].txt` ; « nul ne courra, nul ne regardera en arrière, nul ne gardera deux armes, et ainsi jusqu'au huitième » ; l'épreuve consiste à obéir à huit Édits et le dossier n'en donne que trois. Les écrire tous, dans `possession.epreuve` ou dans un champ à part.
3. `niveaux.-7.decor` et `niveaux.7.decor` ; « un ciel bas, jaune soufre » et « des panaches jaune soufre » ; « empreintes vermillon » et « fontaines de lave vermillon » : les deux pôles partagent leurs deux couleurs fortes. Au +7 : *fontaines de lave orange vif dans des panaches blancs.*
4. `histoire[3].txt` ; « Quarante ans ont passé. » ; date partagée avec quatre autres zones. *Cinquante-deux ans ont passé.* (Lu Pei, « depuis sa jeunesse, quand on achevait le quatrième étage », reste plausible.)
5. `histoire[3].txt` ; « Lan, qui porte la cangue depuis ces mêmes neuf ans » ; un châtiment corporel porté neuf ans par un personnage qu'on aime : la consigne écarte le « châtiment décrit ». À faire valider, ou alléger en *une tablette d'Édit scellée au poignet*.
6. `histoire[1].txt` ; phrase la plus faible ; le conteur commente son propre effet.
7. `histoire[0].txt` ; « Il était une fois » ; hérité du récit en jeu, mais ANT120 ouvre pareil : le changer là-bas.

### RES

1. `histoire[2].t`, `lieux.ile_du_bac.pourquoi`, `niveaux.0.arrive` ; « L'été où le lac monta », « Quand le lac est monté », « Trois cents ans après la montée du lac » ; le lac n'a pas monté, la plante l'a bu et ce sont les jardins qui ont monté. *L'été où les jardins montèrent* ; *Quand les îles sont montées* ; *après la montée des îles.*
2. `histoire[1].txt` ; « En trois siècles, il découvrit neuf marches de la pyramide. » ; `lieux.pyramide.pourquoi` dit « une marche tous les trente ans », soit dix. Et « une main par an » fait trente mètres en trois siècles, plus que la pyramide (25 m). *Le lac baissait d'un doigt par an. En trois siècles, il découvrit dix marches.* Corriger aussi « Les neuf marches du bas ».
3. `histoire[2].txt` ; phrase la plus faible : c'est la loi de la zone, elle doit être dite simplement.
4. Voix haute : « xoxolli », « Tezcamixtli », « Cuetzal », « Ilhuen ». Dire *le grain clair* partout dans la narration, et simplifier deux prénoms (*Cuetzal* en *Quetza*, *Ilhuen* en *Iluen*).
5. `quetes[2]` ; « Escorter Ameya jusqu'au sillon et rester près d'elle jusqu'à ce qu'elle dorme. » ; le joueur conduit lui-même une personne à un sommeil sans retour : c'est le geste le plus proche du sacrifice que la règle 1 interdit. À faire valider ; au minimum rappeler dans le résumé qu'« on peut encore le réveiller pendant une saison ».
6. `personnages.ameya.role` ; « Doyenne des compteurs » ; RES079 a ses « Compteurs » : *Doyenne des entailleurs.* Et `Coyal` voisine avec `Coyol` (RES079).
7. `niveaux.7.son` ; « et une femme qui chante calmement » ; même moule que RES345 et RES227 (section 5).
8. `niveaux.-7.rencontres` ; « Cartographes Sans Visage » ; CIT a son « Kniaz Sans Visage » et sa « ville sans visages » : un des deux doit changer d'épithète.

### ANT

1. `histoire[1].txt` ; « Le commis du péage tient ce marché pour le meilleur jamais signé, et les comptes lui donnent raison pendant cent soixante-dix ans. » ; un seul commis pendant cent soixante-dix ans. *Les commis du péage, l'un après l'autre, tiennent ce marché pour le meilleur jamais signé.*
2. `lieux.pilotis.pourquoi` ; « Chaque étage date d'un siècle de bonnes affaires » ; trois étages, donc trois siècles, pour cent soixante-dix ans d'histoire. *Chaque étage date d'une génération de bonnes affaires.*
3. `histoire[0].txt` ; phrase la plus faible : prose de mode d'emploi, tic banni de B.
4. « trois côtes » revient cinq fois, avec « trois barques » et « trois hivers ». En garder une.
5. Voix haute : Kallinikos, Anthémios Tiers-de-Sel, Eutropios Kéramos, Barsamé la Saumure, Théophanie, Zoé Kalliganis. Dans la narration, un seul mot par personne ; *Eutropios* devient *Tropios*.
6. `histoire[3].txt` ; « Ce qui menace tient en une ligne de registre » ; formule de consigne. *Encore un hiver de faim, et la reine s'en va.*
7. `histoire[4].t` ; « Deux façons de rouvrir » ; même titre que CIT « Deux façons de tomber ».

### MAR

1. `histoire[2].txt` ; « Tout a basculé un hiver, celui du Grand Brelan. » ; pas de date, puis `histoire[3].txt` « Il y a quarante hivers » pour le vote. Si le vote vient après, l'abbesse a plus de quatre-vingts ans et Odile taille à crédit depuis plus de quarante. *Il y a quinze hivers, l'hiver du Grand Brelan* ; puis *Trois hivers plus tard, les marchands de fourrures ont exigé…*
2. `histoire[2].txt` ; phrase la plus faible ; la règle du chapitre 2 parle de lots achetés aux enchères, et l'abbesse perd sa cloche « sur trois dés ». On ne comprend pas par quel mécanisme la Maison la prend. Réécriture ci-dessus, puis : *C'était le treizième lot : le bloc était vide, et la Maison garda la mise.*
3. `histoire[1].txt` ; « Toutes sont justes, sauf une, qui est seulement vraie » ; hérité du récit en jeu, mais c'est un paradoxe à décoder. *Toutes disent ce qu'elles font. Une seule ne dit pas tout.*
4. `niveaux.-7.decor` et `niveaux.7.decor` ; « Une brume blanc laiteux » contre « un feutre blanc sur la neige blanc de craie » ; les deux pôles sont blancs, seul le ciel change. Au +7, montrer la pierre et les vitraux que le +4 annonce : *dalles de pierre pâle balayées, vitraux rouges et bleus en plein soleil, plus un flocon dans la fosse.*
5. `histoire[3].txt` ; six noms propres dans le paragraphe (Chapitre, Assemblée, Maison, Ansgar, Hildegonde, Odile). Garder Ansgar et Odile.
6. `personnages.ansgar.moins` ; « Il achète une grille pour lire les cartons en la sachant fausse » ; on ne sait pas pourquoi. *Il achète une fausse grille pour avoir l'air de tricher comme tout le monde.*
7. `niveaux.-7.decor` ; « deux feutres presque pareils, vert de feutre et vert de mousse givrée » ; DON a déjà « deux verts presque pareils ». Les deux viennent des paliers en jeu : à signaler à l'utilisateur. Ici : *deux blancs presque pareils, blanc de givre et blanc de sel.*

### RES122

1. `personnages.alvise.cache` ; « Il garde depuis une bouture vivante dans un baquet d'eau de mer, sous ses planches. » ; quarante ans dans un baquet, sous des planches « emportées deux fois cet hiver » ; et s'il a une bouture, pourquoi n'a-t-il pas replanté ? Le secret (seule la couronne donne des boutures) en sort affaibli. *Il garde la dernière branche de la couronne, morte et rouge, dans un coffret : c'est ce qui lui interdit de se taire quand on reparle des cloches.* Adapter `quetes[2]`.
2. `histoire[2].txt` ; « Il y a quarante ans » et « quarante cloches » dans le même chapitre ; date partagée. *Il y a vingt-sept ans* ; *trente cloches*.
3. `personnages.mere.nom` ; « La Mère des Coraux » ; une des cinq « Mères » du lot. *La Grande Couronne.*
4. `accroche` ; « une épave posée sur la réponse » ; chute allusive : la réponse à quoi ? *un corail rouge qui ne repousse plus, et au fond du gouffre une épave posée sur ce qui pourrait le faire repousser.*
5. `histoire[3].txt` ; trois personnes avec patronyme (Alvise Moranzon, Nerina Sottomar, Zanobi) plus Cezo. Prénoms seuls.
6. `don.moins.effet`, `don.plus.effet` ; « Mana Eau. » ; étiquette de jeu collée en fin de phrase, que seuls RES122 et RES212 ajoutent. L'ôter ou l'imposer aux douze.
7. `histoire[1].txt` ; phrase la plus faible : une généralité à la place de la scène.
8. Ressort jumeau d'ANT : voir section 5.

### DON045

1. `histoire[3].txt` ; phrase la plus faible : cinq informations en une phrase, et « abattre » s'entend comme « tuer ». Réécriture ci-dessus.
2. Deux inspecteurs (Semion il y a quarante ans, Gleb aujourd'hui) et une `accroche` qui dit « un inspecteur attend depuis quarante ans » : à l'oreille on les confond. Gleb devient *le collecteur* partout, et change de prénom (doublon avec CIT) : *le collecteur Radim*.
3. `histoire[2].txt` ; « On brûla ses papiers » ; le secret repose sur « la lettre de mission restée dans la sacoche ». *On brûla son carnet de comptes.*
4. `secret.question` ; « que personne à Kobor ne sut lire » ; `personnages.matvei.cache` dit qu'il « n'a jamais ouvert la sacoche ». *que personne à Kobor n'a jamais ouverte.*
5. Registre. `histoire[2].txt` « Au matin, le froid l'avait pris. » ; `niveaux.4.arrive` « assis, intact, sa sacoche sur les genoux » ; `niveaux.4.rencontres` « installé près du mort » ; `possession.moins` « qui entre risque d'y passer la nuit comme un autre avant lui ». Un homme enfermé qui meurt de froid, puis son corps montré : hors du registre demandé. Garder le fait, ne montrer que la sacoche : *une sacoche de cuir prise dans la glace, et derrière elle une ombre.* Supprimer « intact » et « près du mort ».
6. `niveaux.-4.decor`, `don.plus.nom` ; « peaux mises à sécher qui déteignent sous le pouce » et « Le Pouce mouillé » ; les fausses zibelines teintes ne sont jamais racontées, donc le nom du don ne se comprend pas. Ajouter au chapitre 5 : *on teint à la suie des peaux de lièvre pour faire le compte.*
7. `histoire[1].txt` ; « Le trésor y prend sa dîme, une peau sur dix. » ; le tribut va déjà au trésor : la dîme de quoi ? *L'inspecteur, en plus, prélève pour sa peine une peau sur dix.* C'est ce qui rend clair « il prend la dîme deux fois ».
8. `niveaux.-7.rencontres`, `quetes[2].prix_moins` ; « le voïévode Borislav », « Borislav » ; un acteur nommé qui n'est pas dans `personnages`. L'y mettre ou lui ôter son nom.
9. « quarante » : quatorze fois (ans, hivers, chasseurs, charges, peaux, mètres). Ne garder que la date et le nombre de chasseurs.
10. `accroche` ; « un trappeur s'accuse à la place d'une autre » ; une autre quoi ? *un trappeur s'accuse pour couvrir sa cheffe.*

### RES345

1. `histoire[1].txt` ; « un panier de braise pour une vache qui donne au mur » ; on ne sait pas qui donne à qui. *Chaque hiver, les mineurs devaient un panier de braise par vache dont la bouse allait au mur.*
2. `niveaux.-7.arrive` ; « de trois hivers plus une galette n'a été plaquée au mur » ; tournure qu'il faut relire. *Pendant trois hivers, on n'a plus plaqué une seule galette au mur.*
3. `personnages.mere_braises.nom` ; « La Mère des Braises » ; troisième « Mère » ; l'image de la zone est la pâte levée : *le Levain rouge.*
4. `histoire[2].txt` ; « Il y a quarante ans » ; date partagée. *Il y a vingt-six hivers.*
5. Ressort : Lungo est le Themba de Balo (un compatissant qui accélère la récolte après des morts de froid ou de soif), Khwezi et son bâton sont Zanele et sa corde. Retirer l'inventeur : *le ferment a atteint de lui-même une seconde veine, plus grasse, sous les pâturages* ; et laisser la mesure aux vautours de Sibeko, que cette zone est seule à posséder.
6. `niveaux.7.son`, `niveaux.-7.son` ; « chacun à son allure », « et une femme qui chante seule », « Un seul bouclier de cuir frappé lentement, tout près » ; moule commun aux trois zones de D. Garder ici les bulles et les boucliers, ôter la femme seule.
7. `lieux.replat.relief` ; « un grand enclos rond de pierres sèches, des huttes en ruche et une rangée d'aloès » ; même décor qu'ANT120 (« Un mur rond de pierres sèches », « huttes en dôme », aloès). *un parc à bêtes en dalles de grès dressées, des huttes de bouse séchée.*
8. `histoire[4].txt` ; phrase la plus faible : réponse à la consigne.
9. `personnages.khwezi.nom` ; « Khwezi » ; ne se prononce pas d'emblée. *Kwezi.*

### RES212

1. Voix : `histoire[2].txt` ; « Gramir a donc été libérée deux fois, et chaque fois de ses habitants. » ; ironie d'annaliste, avec « tribut » (16 fois), « régence », « percepteur », « proclamation » et « cadastre », le lexique réservé à A. B raconte par la route et la marchandise : refaire le chapitre 3 depuis le relais (le jour où le dernier courrier passe, le prix du foin qui triple en aval).
2. `histoire[2].txt` ; « Puis la régence, loin au sud, manque de pain pour ses villes. » ; aucune date : on ne sait pas si l'on parle de trente ou de cent ans. *Il y a deux générations, la régence…*
3. `histoire[3].txt`, `lieux.relais.relief`, `niveaux.-4.decor` ; « Dans six ans, le relais y tombe », « au bord même du ravin », « Le relais est à trente pas du vide » après « Le ravin a pris vingt pas en un automne » (soixante moins vingt font quarante). *Dans cinq ans* ; *à cinquante pas du ravin* ; le −4 reste à trente pas.
4. Tension : six ans de délai ne pressent personne. *Le ravin a pris dix pas en une seule nuit d'orage, ce printemps : il en reste cinquante.*
5. `niveaux.-7.rencontres` ; « le grand Loup des steppes » ; gardien sans lien avec l'histoire (une terre qui s'envole). *La Dune des moulins, qui marche et ensevelit ; ou le percepteur et sa troisième proclamation.*
6. `personnages.zlata.plus` ; « Géante à cheval sous un manteau qui traîne sur la plaine » ; une cheffe humaine devient géante sans que rien l'explique. La garder humaine, ou dire que le manteau d'herbe pousse et la porte.
7. `personnages.zlata.nom` ; « la Mère des Herbes » ; quatrième « Mère ». *Zlata, la Première Faux.*
8. `histoire[1].txt` ; « quatre cents chevaux » ; DON045 compte « quatre cents peaux ». Changer l'un.
9. `histoire[3].txt` ; Darina Dorojine, Miron Lebeda, Ostap Bezmen dans un paragraphe. Prénoms seuls.
10. `histoire[3].txt` ; « Ce qui menace se mesure au pas » ; formule de consigne.

### ANT120

1. `histoire[1].txt` contre `niveaux.0.arrive` ; « elle n'en ouvre qu'une par jour » contre « Nomvula ouvre encore l'aube au lever et midi au zénith, jamais les deux » ; et `histoire[3].txt` dit « Le chef berger Mandla tient la clé ». Trancher : *une seule clé, jamais les deux portes à la fois* ; et au niveau 0 : *Mandla ouvre encore…*
2. `secret.reponse` ; « Elle ne revient à la famille que s'il sort par la porte de midi. » ; cette clause, dont dépend la quête 2 (« La règle le permet »), n'est écrite nulle part dans l'histoire. L'ajouter au chapitre 2, sur le linteau : *Une part bue se rend par l'autre porte.*
3. `quetes[1].prix_plus` ; « La soif de la famille cesse. » ; l'histoire ne dit jamais que la famille a soif. Ajouter au chapitre 3 : *et sa soif passa à ses enfants.*
4. `histoire[2].txt`, `histoire[3].txt`, `personnages.sipho.nom` ; « Le berger Sipho », « le jeune Sipho », « Sipho le jeune » ; deux personnages du même nom dans une histoire dite à voix haute. Le petit-fils devient *Bheki*.
5. Les camps ont trois noms chacun : « bêtes de la nuit », « bœufs de givre », « ceux de l'aube », « bergers de la nuit » ; « bêtes du soleil », « chacals de braise », « gens de midi ». Et les bêtes de la nuit entrent par la porte de l'aube. Un nom par camp : *l'aube* et *midi*.
6. Registre. `histoire[0].txt` « la moitié des bêtes périt dans l'auge » ; `histoire[2].txt` « Sipho mourut assoiffé à côté de l'auge pleine, en répétant qu'il n'avait pas vu le pelage de la quatrième. » ; `personnages.nomvula.moins` « prise dans les dalles bleues » ; `quetes[0].prix_plus` « La vache met bas dehors, sans eau ». Une agonie racontée, une femme gelée, un nouveau-né en danger. *Sipho garda sa soif jusqu'à son dernier jour* ; *elle quitte l'auge la dernière* ; *La vache attend dehors jusqu'au soir.*
7. `histoire[0].txt` ; « la guérisseuse Mkhize » ; imprononçable pour la voix française, et l'on ne sait pas si elle vit encore sur son piton. *Mekizé* ; et une phrase : *sa hutte est vide depuis longtemps.*
8. `personnages.mandla.nom` ; doublon avec le Mandla de RES227.
9. `histoire[2].txt` ; « à l'aube de ses quarante ans » ; encore quarante. *l'année de ses trente ans.*
10. `histoire[0].txt`, `histoire[4].txt` ; « Il était une fois » et « Comptez avant elle. » ; même ouverture et même sortie que DON. Voir section 5.

### RES079

1. `histoire[0].txt` ; phrase la plus faible : 37 mots et trois incises pour la première phrase que la narration lira.
2. `lieux.pyramide.relief`, `niveaux.0.decor` ; « Une tête de serpent à plumes gît au pied » ; c'est l'image d'une divinité réelle, même sans son nom. *une tête de serpent à crête de pierre.*
3. `personnages.nopal.role` ; « Dernier tailleur qui sache ouvrir la lave rouge » ; la carrière est abandonnée depuis « Des générations » : de qui tient-il le geste ? *Il le tient de son grand-père, qui tailla la dernière peau.*
4. `niveaux.0.arrive` ; « Des générations après le départ des tailleurs » ; donner un nombre, pour que Nopal enfant dans la chambre des capes reste possible. *Trois générations après…*
5. `histoire[3].txt` ; « selon la meule de son aïeule » ; seule mention du lien de parenté, facile à manquer. *selon la meule de Citla, son aïeule.*
6. `histoire[3].txt` ; « Trois choses menacent. » ; formule de consigne, et la même que RES122 (« Deux choses menacent. »).
7. `personnages.coyol.role` ; « Écho du crieur de corvée » ; « Écho » est un mot du jeu que le dossier ne définit pas. Une incise : *un Écho, voix restée quand son homme est parti.* Et `Coyol` voisine avec `Coyal` (RES).
8. `niveaux.-7.decor` ; « ocre lessivé », « chaux écaillée », « sang-de-bœuf passé » ; les trois mots de la palette du profil de A, recopiés. Conforme, mais le −7 ressemble alors à celui de RES212 (plaine rase, poussière jaune, vent sec) : voir section 5.

### RES227

1. `histoire[3].txt` ; « il reste quarante brasses d'eau sous Balo. Au rythme des sagaies, cela fait douze ans » ; or « La corde du Premier Puits prit un nœud par an » et les quêtes comptent en nœuds. Quarante brasses en douze ans ne tombent pas juste. *il reste douze nœuds d'eau sous Balo. Au rythme des sagaies, un nœud par an : douze ans.*
2. `personnages.jozana.cache` ; « Elle laisse chaque aube une outre percée au bord de l'Auge. » ; on ne sait pas pourquoi, et cela contredit « Garder son troupeau en vie ». *Pour tenir le ver loin de ses chèvres, elle lui laisse…*
3. `niveaux.7.decor`, `contraste` ; « une forêt de troncs de verre vert », « une forêt de verre » ; le verre est interdit au +7 par le tableau des profils. Ici c'est la matière de la zone, présente dès le niveau 0 : dérogation défendable, à faire valider. La rendre impossible à confondre avec du cristal : *troncs de verre vert sombre, dépolis par le sel.*
4. `personnages.zanele.nom` ; « la Mère des Dunes » ; cinquième « Mère ». *Zanele, la Noueuse.*
5. `personnages.mandla.nom` ; doublon avec ANT120. *Dumi.*
6. `histoire[3].txt` ; phrase la plus faible, et cinq noms à majuscule dans le paragraphe (Zanele, Mère des Dunes, Premier Puits, Themba, Balo).
7. `niveaux.0.son`, `histoire[0].txt` ; « bâtons frappés sur les boucliers », « derrière leurs boucliers de cuir plantés contre le vent » ; RES345 bat aussi des « boucliers de cuir ». Les laisser à Zima ; ici : *pare-vent de peau de chèvre.*
8. `niveaux.7.son` ; « et une voix de femme seule » ; moule de D.

## 5. Ressemblance entre zones

**Méthode.** Deux mesures. (a) Le vocabulaire commun entre dossiers (mots de plus de trois lettres) : 14,9 % en moyenne, de 12,0 à 19,9 % ; le plancher du français commun est vers 12 %, donc l'excès va de 0 à 8 points. (b) Une grille de dix traits par zone : ressort, date de bascule, figure nourrie, type de fautif, relief, palette du −7, palette du +7, mouvement d'un pôle à l'autre, culture (imposée par la liste des zones), moule du conteur. Sur 66 paires : 18 n'ont rien en commun, 13 un trait, 14 deux, 10 trois, 7 quatre, 4 cinq. **Moyenne 18 %. Objectif 5 %.** Les trois paires les plus proches par le vocabulaire sont aussi dans le haut de la grille : ANT120 et RES345 (19,9 %), RES227 et RES345 (19,6 %), ANT120 et RES227 (18,4 %), les trois zones d'inspiration zouloue.

### Paires trop proches, et ce qu'il faut changer

| Paire | Traits communs | Ce qui se répète | À changer |
|---|---|---|---|
| **RES345 et RES227** (D, D) | 5 sur 10 | Une chose très ancienne enfouie, un inventeur compatissant qui accélère la récolte, une mesureuse seule avec son bâton ou sa corde, une cadence qui s'emballe, boucliers de cuir, mêmes sons | RES345 : retirer Lungo et Khwezi (correction 5), renommer la Mère. RES227 : retirer les boucliers. |
| **ANT120 et RES345** (C, D) | 5 sur 10 | Enclos rond de pierres sèches, huttes, aloès, troupeaux ; gel blanc au −7, rouge brûlant au +7 ; « braise » dans les deux bestiaires | RES345 : autre enclos, et un −7 sans givre (un canyon éteint, brun et lie-de-vin, que le froid vide sans le blanchir). ANT120 : *chacals de zénith*. |
| **CIT et DON045** (A, A) | 5 sur 10 | Taïga, crime ancien étouffé par tout un village, page récrite, échéance « avant le dégel » dans les deux, une butte qui se creuse, un Gleb dans chacune | DON045 : échéance *avant le passage du convoi* ; renommer Gleb ; un −7 nocturne, bleu d'encre, sans blanc. |
| **RES212 et RES227** (B, D) | 5 sur 10 | Part rompue, « Mère », −7 sec et poudreux avec une dune qui marche, +7 vert qui recouvre tout | RES212 : ôter la « dune ocre de quarante mètres » du −7 et garder les seuls ravins rouges ; renommer Zlata. |
| **ANT et RES122** (B, B) | 4 sur 10 | Une part due à une grande bête (six nasses, le sixième brin), vendue en une saison ; la bête cesse de donner ; quelqu'un entretient un reste en secret ; restaurée, elle exige trop ; pilotis, péage, « trois côtes » | RES122 (ANT est déjà en jeu) : supprimer la règle du sixième brin et garder la seule règle de la marée (« On ne coupe que ce que la marée découvre ») ; le secret devient la barge qui prive la couronne de jour. |
| **DON et ANT120** (C, C) | 4 sur 10 | Une règle honnête prise à la lettre, une victime ancienne qui l'a mal lue, un chef empêché qui tend l'outil à l'étranger (le stylet, la clé), ouverture « Il était une fois », sortie à l'impératif, un pôle sûr et mort contre un pôle de feu | ANT120 : la clé se gagne au lieu d'être donnée ; ouvrir sur la soif de Sipho ; finir sur une image. |
| **CIT et RES079** (A, A) | 4 sur 10 | Un souverain fautif, une butte et une fosse, un +7 repeint (minium, ocre, malachite d'un côté, hématite et indigo de l'autre) | CIT garde sa polychromie (elle est en jeu). RES079 : un +7 de pierre neuve nue, rouge sur rouge, la peinture réservée au seul sommet. |
| **RES et RES227** (D, D) | 4 sur 10 | Une « Mère », un +7 vert qui prolifère, le compte qu'on tait, le moule sonore | Réglé par les corrections de RES227 (4 et 8). |
| **RES122 avec RES345, RES227 et RES212** | 4 sur 10 chacune | « Mère », part rompue, inventeur pressé | Réglé si RES122 perd le sixième brin et la « Mère ». |
| **DON et MAR** (C, C) | 3 sur 10 | Deux teintes presque pareilles, vertes dans les deux ; date « quarante » ; la Maison ou le puits « ne triche pas » | Hérité des paliers en jeu. MAR : deux blancs (correction 7). |
| **CIT et MAR** | 2 sur 10, mais le même +7 | Tout est affiché, les dettes avec les noms, dans un amphithéâtre en gradins (« La crête est un amphithéâtre plein », « au fond d'une fosse en amphithéâtre ») | MAR : une nef dégagée à plat, sans gradins. |
| **RES et RES079** | 2 sur 10 | Pyramide à degrés, « compteurs » et « Compteurs », Coyal et Coyol | RES : *entailleurs* ; un des deux prénoms change. |

**Ce que la liste des zones impose.** Trois zones zouloues, trois slaves, deux aztèques, six axes Pénurie et Abondance : cela coûte un trait d'office à sept paires. Les conteurs ont aggravé ce prix en reprenant les mêmes accessoires à l'intérieur d'une culture. Je ne touche pas à la liste ; je signale que l'objectif de 5 % est hors d'atteinte tant que trois zones d'un pilote de douze partagent une culture, sauf à interdire tout accessoire commun.

**Relief.** Aucune paire n'a la même silhouette générale, et c'est le point le mieux tenu du lot. Mais « gradins » revient dans 7 dossiers (24 fois), « penche » dans 8, un lieu qui « s'effondre », « s'affaisse » ou « s'éboule » dans 10 : le relief change partout de la même façon, par effondrement d'un côté et par terrasses de l'autre.

**Palettes.** Cinq −7 sont froids et clairs (CIT, MAR, ANT120, DON045, RES345), dont trois imposés par l'existant ou l'axe et deux choisis (DON045, RES345). Trois −7 sont secs et poudreux (RES079, RES212, RES227). Trois +7 sont verts (RES, RES212, RES227), trois sont rouges et brûlants (DON, ANT120, RES345). Seuls ANT, RES122 et DON045 ont un couple de pôles qu'aucune autre zone n'approche.

**Sons.** Le +7 des trois zones de D sort du même moule : « Des centaines de frottements doux entre îles neuves, chacun à son allure, des feuilles froissées par milliers, et une femme qui chante calmement. » (RES) ; « Des centaines de bulles et de craquements de croûte, chacun à son allure, des sifflements de vapeur, et une femme qui chante seule. » (RES345) ; « Des centaines de tubes qui sifflent chacun leur note, le tonnerre roulant, l'eau qui clapote, et une voix de femme seule. » (RES227). C'est la consigne du profil appliquée trois fois mot pour mot. B répète « en appel-réponse » (ANT, RES212) et la guimbarde (ANT, RES212). A et C n'ont pas de doublon sonore.

### Tics partagés

| Tic | Fréquence |
|---|---|
| « trois » | 133 fois, 12 dossiers |
| « quarante » | 43 fois, 9 dossiers ; date de bascule dans 5 |
| « demande au héros » | 19 fois, 11 dossiers |
| « se tait », « le tait », « n'en dit rien » | 19 fois, 10 dossiers |
| Lieu qui s'effondre, s'affaisse, s'éboule | 26 fois, 10 dossiers |
| « gradins » | 24 fois, 7 dossiers |
| « plus personne » | 16 fois, 7 dossiers |
| « tant par an » | 15 fois, 7 dossiers |
| « hauteur d'homme » | 5 dossiers |
| « tient en une phrase », « en deux lignes », « en une ligne » | 6 dossiers |
| « Ce qui menace », « … choses menacent » | 6 dossiers |
| « Mère des… » | 5 dossiers |
| « registre » | 25 fois, 5 dossiers |
| « trois siècles » | 4 dossiers (CIT, RES, RES122, RES227) |
| « onze » (hivers, ans, jours) | 3 dossiers (CIT, DON, RES) |
| « la pénurie » définie par une phrase de commentaire | 3 des 6 zones Ressource |
| Fin du chapitre 5 à l'impératif adressé à « vous » | 3 sur 3 chez C |
| « Sans Visage », « sans visages » | CIT et RES |
| « bleu dur » pour un ciel | MAR, RES079, RES122 |

## 6. Test à l'aveugle des voix (chapitre 3 seul)

**Réserve.** Ce n'est pas un vrai test à l'aveugle : j'avais lu le champ `conteur` avec le reste. J'ai relu les douze chapitres 3 isolés et noté ce que j'aurais répondu sur ces seuls indices. À refaire par un agent qui ne voit pas les signatures avant de publier le chiffre.

| Zone | Deviné | Indices | Signé | |
|---|---|---|---|---|
| CIT | A | Passé simple, lignée, icônes repeintes, scribes payés à la page | A | juste |
| DON | C | Sceau gravé à l'envers, deux sens d'un mot, la règle appliquée à son auteur | C | juste |
| RES | D | Une plante qui boit un lac, un dormeur qui prend racine, on compte sans chercher | D | juste |
| ANT | B | Présent, prix doublé, barils, toise vendue trois fois son prix | B | juste |
| MAR | C | Personne n'a menti puisque personne n'a demandé ; le treizième lot | C | juste |
| RES122 | B | Passé composé, un verrier nommé, trois cents barques, le prix tombé au tiers | B | juste |
| DON045 | A | Trésor, inspecteur, page récrite, maxime finale sur le mensonge | A | juste |
| RES345 | D, en hésitant avec B | Le fond qui descend « d'une hauteur de vache » ; mais tout le chapitre est le pari d'un entrepreneur | D | juste, de peu |
| RES212 | **A** | Proclamation clouée, régence, percepteur, tribut, ironie d'annaliste | **B** | **faux** |
| ANT120 | C | Fable, compter les bouches, la règle qui punit l'inattentif | C | juste |
| RES079 | A | Compteur, salaire promis, peau peinte, « Il n'y eut pas de bataille. » | A | juste |
| RES227 | D, en hésitant avec B | Le nœud par an ; mais un nouveau venu nommé arrive, observe et parie | D | juste, de peu |

**Résultat : 11 sur 12** (seuil de la fiche : 6 sur 8). Les voix tiennent au chapitre 3, surtout par le temps du verbe et le lexique.

**Qui se confond avec qui.**
- **B se confond avec A** dans RES212 : dès qu'il y a un impôt, B écrit comme A et prend son vocabulaire réservé.
- **D glisse vers B** dans RES345 et RES227 : ses deux chapitres 3 sont la recette « le pari » de B (un homme nommé mise tout sur le lieu), et D ne redevient lui-même qu'à la dernière phrase.
- **A emprunte à C** dans DON045 (la quête « Le coupable volontaire » est la recette du faux coupable) et dans CIT (« la faille de la loi »). Sans gravité pour l'attribution, mais deux zones de A sur trois reposent sur une astuce de règle.
- **C ne se confond avec personne, il se confond avec lui-même** : ses trois zones ont le même plan (section 5).

## 7. Ce qui marche

1. RES079, `accroche` : « À Teoco, le mur d'enceinte a ses lames d'obsidienne tournées vers le dedans. » Un seul objet, visible de loin, qui contient toute l'histoire : le joueur la comprend avant qu'on la lui raconte, et le décor n'a qu'à le bâtir.
2. RES227, `niveaux.-7.decor` : « On entend tonner quand même : cela vient d'en dessous. » Le prix du pôle sage, dit par un son, sans adjectif : on a gardé l'eau, donc on a gardé ce qui vit dedans.
3. MAR, `histoire[2].txt` : « Personne n'avait menti, puisque personne n'avait posé la question. » La phrase raconte la faute et apprend au joueur le geste de la zone (poser la question) sans le lui dire.

## 8. Validateur, tableau de bord, consignes

**Validateur :** `verif.py`, 12 fichiers, 0 erreur.

**Tableau de bord.** `mesures_texte.py` ne lit pas le format des dossiers ; j'ai refait ses mesures à la main. Écart type de mes notes 6,4 (vert). Zones à 69 ou moins 17 % (vert). Attribution des voix 11 sur 12, non aveugle (à confirmer). Place du joueur au chapitre 4 : 12 sur 12 (vert). Chapitre 4 à plus de trois noms propres : 6 sur 12 (rouge). Chutes de 10 mots ou moins : 35 % (rouge). Ressemblance : 18 % pour un objectif de 5 % (rouge). Trois rouges : le lot ne passe pas sans le plan ci-dessous, à dater par le meneur.

**Consignes pour la reprise, toutes vérifiables.**
1. Un tableau commun, rempli avant d'écrire : ressort, date de bascule, figure centrale, relief, deux couleurs du −7, deux du +7, deux sons, prénoms. Aucune case identique entre deux zones, sauf la culture.
2. Trois règles de part au plus sur douze, une seule « Mère », aucun « quarante ».
3. Une table des faits par dossier (dix lignes), jointe au rendu ; le critique la confronte aux champs.
4. Chapitre 4 : deux personnes nommées au plus, prénoms seuls. Chapitre 5 : pas de chute de 10 mots ou moins, pas de titre en « X ou Y » plus d'une fois sur trois.
5. Registre : aucune mort racontée ni corps montré (DON045, ANT120), aucun geste du joueur qui mène quelqu'un à un sommeil ou à une peine sans retour sans validation de l'utilisateur (RES, DON).
