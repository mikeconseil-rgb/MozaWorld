# ATTENTION : format remplacé le 12 déc. 2026 au soir

L'utilisateur a rejeté le premier jet écrit selon la consigne ci-dessous (« incompréhensible »). Les douze fichiers JSON de ce dossier sont cet ancien jet : ne pas les utiliser tels quels. Le nouveau gabarit est la **chronique**, modèle `chronique/RES079.md` :

1. La leçon de la zone, en une phrase, et comment les événements la portent (allégorie, jamais dite par un personnage).
2. Les origines (le lieu avant, ce qu'on en disait).
3. Dix événements marquants, datés à rebours depuis aujourd'hui, chacun en quatre à six phrases courtes.
4. Aujourd'hui : qui est là, les dangers, ce qui presse.
5. Trois ou quatre héros des temps anciens : l'exploit, et ce qu'il en reste dans le décor.
6. Quatre historiens du présent, gens de la zone : d'accord sur tous les faits, en désaccord sur la leçon.
7. Les mystères, chacun avec sa réponse.
8. Le choix du héros vers chaque pôle, et son prix.

Écriture : un conte dit à voix haute. Phrases courtes, mots courants, aucun mot inventé à retenir, quatre noms propres nouveaux au plus par événement. Les personnages, les lieux en relief et les niveaux −7 à +7 se tirent de la chronique une fois qu'elle est approuvée par l'utilisateur.

---

# Histoire de fond développée des zones : consigne aux quatre conteurs

*Demande de l'utilisateur du 12 déc. 2026 : « ajouter/refaire le background histoire des zones, pour les développer ». On commence par les douze zones du pilote Unreal. Le même jour il a demandé du vrai relief dans les zones, une ressemblance entre zones de 5 % au plus, et un critique plus sévère.*

## À quoi sert ce dossier

Jusqu'ici une zone avait un récit de 80 mots et cinq phrases de palier. Ce n'est pas assez pour bâtir un décor en relief, des variations de −7 à +7 qui frappent, ni des quêtes. Chaque zone reçoit donc un **dossier d'histoire** : une histoire complète et claire, des personnages, des lieux en relief qui racontent cette histoire, ce que la zone devient à chaque niveau et pourquoi, et des graines de quêtes.

Trois lecteurs s'en serviront : l'équipe du décor Unreal (lieux, relief, niveaux), l'équipe des quêtes (personnages, secret, graines), et le joueur (accroche, chapitres lus à voix haute).

## Ce que l'utilisateur aime et rejette (ses notes à l'aveugle du 25 nov.)

- **Il aime** : une histoire qu'on comprend du premier coup, avec un danger ou un mystère, qui donne envie de savoir la suite.
- **Il rejette** : le récit oblique qu'il faut décoder, deux versions contradictoires laissées sans réponse, les documents en fragments (carnets, tablettes, inscriptions coupées), les chutes allusives. Il a traité une histoire de « charabia » quand on ne comprenait pas qui voulait quoi.
- Donc : **on raconte dans l'ordre, on dit qui a fait quoi et pourquoi, et tout mystère a sa réponse écrite dans le dossier** (champ `secret`). Le suspense vient de l'enjeu, pas du flou.

## Règles

1. **Français seulement.** Registre grand public : pas de sacrifice, de mutilation, de châtiment décrit, d'enfant en danger.
2. **Respecter l'existant.** Le nom, le type, le biome, la culture d'inspiration et les deux pôles de la zone ne changent pas. Ce qui est déjà dans le jeu pour la zone (récit court, paliers, personnages des scénarios, livre, quêtes de Kobor) reste vrai : on approfondit, on explique, on ne contredit pas. Si un ancien texte était flou, le dossier tranche clairement.
3. **Ta voix.** Lis ton profil (`design/equipe/agent_X_v2.md`) et écris dans ta voix, sans tes tics bannis. Un lecteur qui ne voit pas la signature doit te reconnaître. B ne finit pas amer comme A ; A ne s'émerveille pas ; C tend des pièges et des règles du jeu ; D inquiète sans jamais devenir illisible.
4. **Aucun nom réel** de divinité, de légende, de monument ou d'œuvre. Trois noms propres au plus par paragraphe, tous prononçables à voix haute en français.
5. **Le relief raconte.** La zone fait environ 1,2 km de large. Son relief doit avoir de 50 à 200 m de dénivelé selon le biome, et **changer avec le niveau** (un lac qui monte, une falaise qui s'effondre, une dune qui avale un quartier…). Chaque lieu donne une forme reconnaissable de loin et la raison historique de cette forme.
6. **−7 et +7 frappent.** Les deux extrêmes doivent s'opposer comme feu et glace : couleurs, lumière, matière, météo, relief, habitants, sons. Chaque niveau montré (−7, −4, 0, +4, +7) est une étape visible entre les deux. **Aucun pôle n'est une fin heureuse** : le + a un prix, le − a une vraie générosité ou une vraie raison.
7. **Unique.** Test de l'échange : si le texte marche encore avec le nom d'une autre zone, il est à refaire. Les six zones Ressource du pilote partagent l'axe Pénurie / Abondance : chacune doit lui donner un sens que les autres n'ont pas (ce qui manque, ce qui déborde, et ce que ça fait au paysage). Interdits par défaut : or, cristal et lumière dorée au +7 ; gris, noir uniforme et « sol noirci » au −7.
8. **Le joueur a sa place.** On sait ce que la zone attend de lui, comment il en prend possession, ce qu'elle lui donne, et ce que coûte chaque pôle. Le héros commence faible, perd tout à sa mort ; les pouvoirs viennent des zones possédées.
9. **Pas de combat de cartes.** Il est sorti du jeu. Les épreuves sont des actes dans le monde : battre des bêtes, finir un Donjon, tenir une place, s'enrichir, convaincre, choisir.

## Rappel des types

- **Citadelle** : on la prend puis on la garde ; elle protège ses voisines.
- **Donjon** : on le traverse jusqu'à son gardien ; il donne un pouvoir ou un artefact.
- **Antre** : on vainc ou on apprivoise ses bêtes ; il donne des créatures.
- **Assemblée (Marché)** : on y devient riche ou influent ; elle donne des lois, de l'or, de l'équipement.
- **Ressource** : on y récolte et on la défend ; elle donne une ressource.

## Format : un fichier `design/histoire/<ID>.json` par zone (JSON strict, UTF-8)

Longueurs en caractères, espaces compris. `python3 design/histoire/verif.py` les contrôle.

```
{
 "id": "RES122",
 "nom": "…",                      // inchangé
 "conteur": "A" | "B" | "C" | "D",
 "accroche": "…",                 // 80 à 170 : la phrase qui donne envie d'y aller
 "histoire": [                    // exactement 5 chapitres, dans l'ordre du temps
   {"t": "…", "txt": "…"},        // t : 5 mots au plus ; txt : 450 à 900
   …
 ],
   // 1 : avant (qui est venu ici, pourquoi, ce qu'ils ont bâti)
   // 2 : le pacte, la règle ou la richesse qui a fait vivre le lieu
   // 3 : le jour où tout a basculé (qui, quoi, pourquoi)
   // 4 : aujourd'hui, au niveau 0, quand le héros arrive (qui tient quoi, ce qui menace)
   // 5 : ce qui se joue (la pente vers chaque pôle, et pourquoi aucune n'est gratuite)
 "secret": {"question": "…", "reponse": "…"},   // 60 à 200 ; 150 à 450. Un vrai mystère et sa réponse sans ambiguïté.
 "personnages": [                 // 4 ou 5
   {"id": "minuscules", "nom": "…", "role": "…",     // role : 15 à 90
    "veut": "…", "cache": "…",                      // 40 à 200 chacun
    "lieu": "id d'un lieu",
    "moins": "…", "plus": "…"}                      // 40 à 200 : ce qu'il devient vers −7 / vers +7
 ],
 "lieux": [                       // 5 ou 6, dont au moins un point haut et un point bas
   {"id": "minuscules", "nom": "…",
    "relief": "…",                // 80 à 300 : la forme, vue de loin
    "denivele_m": 0,              // nombre : hauteur du lieu par rapport au point le plus bas de la zone (0 à 200)
    "pourquoi": "…",              // 80 à 300 : ce que l'histoire a fait de ce lieu
    "moins": "…", "plus": "…"}    // 60 à 250 : comment le lieu et son relief changent vers −7 / vers +7
 ],
 "contraste": "…",                // 60 à 220 : le couple qui oppose −7 et +7 (du genre feu et glace), propre à la zone
 "niveaux": {                     // les cinq clés "-7", "-4", "0", "4", "7"
   "-7": {"titre": "…",           // 4 mots au plus
          "arrive": "…",          // 150 à 400 : ce qui s'est passé pour en arriver là
          "decor": "…",           // 200 à 450 : couleurs nommées, lumière, matière, météo, relief
          "rencontres": "…",      // 80 à 300 : bêtes, monstres, gens ; le gardien ou la grande bête aux extrêmes
          "son": "…"},            // 40 à 180 : ce qu'on entend
   …
 },
 "possession": {"epreuve": "…", "moins": "…", "plus": "…"},   // 100 à 350 chacun : l'acte à accomplir à 0, et comment il durcit vers chaque pôle
 "don": {"genre": "ressource" | "pouvoir" | "créature",
         "moins": {"nom": "…", "effet": "…"},     // effet : 40 à 200, en mots, sans chiffres de jeu
         "plus":  {"nom": "…", "effet": "…"}},
 "quetes": [                      // exactement 3 graines
   {"t": "…",                     // 4 mots au plus
    "palier": "0" | "moins" | "plus",
    "donneur": "id d'un personnage",
    "resume": "…",                // 150 à 400 : ce qu'on demande au héros, et l'obstacle
    "choix_moins": "…", "prix_moins": "…",       // 30 à 160 chacun
    "choix_plus": "…",  "prix_plus": "…"}
 ]
}
```

## Avant de rendre

- Relis chaque chapitre à voix haute : une phrase qu'il faut relire est à récrire.
- Redis l'histoire en deux phrases sans regarder le texte. Si tu n'y arrives pas, elle n'est pas claire.
- Lance `python3 design/histoire/verif.py <ID>` : zéro erreur.
