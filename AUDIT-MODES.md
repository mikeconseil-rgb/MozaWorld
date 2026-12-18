# MozaWorld · Audit comparé des modes

## Question examinée

Comment une tuile peut-elle rester reconnaissable quand le joueur inverse son niveau ? Les cinq avis ci-dessous ont été produits par des agents distincts. Il s'agit d'une revue de projet, sans validation universitaire externe.

| Auteur et constat | Objection | Décision |
|---|---|---|
| 1 · Chroniques. Sept fiches sans récit et 35 textes génériques. | Maulu nomme le Feu dans son histoire. | Conserver cette métaphore et donner le pôle positif à Sève. Les sept récits renvoient aux conteurs A à D dans chroniques.json. |
| 2 · Règles. La carte d'exploration montrait la faction positive à tous les niveaux. | Le mana dépend du biome. | Garder le mana géographique. Calculer la faction selon le signe dans chaque partie. |
| 3 · Unreal. Les trois captures extrêmes masquaient les paliers identiques. | L'interpolation du terrain fait déjà varier le sol. | Faire émerger des ouvrages dès le premier palier et capturer les 15 états avec -MzQuinze. Valider les deux dimensions des grilles. |
| 4 · Archives. Le Lutrin Unreal et la banque web ne chargeaient pas les mêmes mondes. | Écraser les index compromettrait les références historiques. | Utiliser les 22 mondes synchronisés dans actuel. Les anciens index restent dans [Git](https://github.com/mikeconseil-rgb/MozaWorld/tree/0a847fa/unreal/Pilote12/Donnees/lutrin). |
| 5 · Ergonomie. Le HUD montrait la cible et la jauge le niveau animé. | Tous les noms alourdiraient la vue. | Donner les deux signes à 0 et la faction active hors 0. Réserver la chronique détaillée à F1 en exploration et C sur le plateau Unreal. |

## Équité

Les 925 fiches comptaient de 117 à 194 occurrences au pôle négatif. La nouvelle répartition donne 154 ou 155 occurrences par faction et par signe. Les deux pôles ne sont jamais alliés. Les 12 couples du pilote sont conservés. Les ajustements par monde tiennent compte des fleurs de départ et de la dissipation des Ombres à moins de trois arêtes. Les deux versions consultent les mêmes ajustements.

La mesure porte sur les voies de développement offertes au départ. Elle ne garantit ni une égalité par type de bâtiment ni des chances de victoire égales. Les choix des joueurs, les distances personnalisées et les purifications peuvent faire évoluer les effectifs. Les variantes historiques sont exclues du contrôle automatique.

## Contrôle rapide

Sous Windows, double-cliquer sur **Verifier-coherence.cmd** avec Node.js installé. Depuis un terminal, lancer `node tv/tools/coherence.cjs` à la racine. Le contrôle fonctionne sans Unreal. GitHub Actions exécute la même commande à chaque envoi et demande de fusion.

La vérification compare les fichiers des deux catalogues, leur ordre, les voisins, les factions et les 110 territoires de départ. Une erreur indique la carte ou le fichier à corriger. Corriger la source puis régénérer les exports. Pour valider aussi le moteur après compilation, lancer les tests **MozaPilote.Lutrin** dans Unreal.

## Reproduire depuis la racine

```sh
node tv/tools/lutrin-zones.js
node unreal/Pilote12/outils/factions-pilote.js --write
node unreal/Pilote12/outils/exporter-lutrin.js
sh tv/build.sh
```

Le build lance node tv/tools/coherence.cjs. Ce contrôle sans écriture vérifie les fichiers assemblés, les paires, les types et les récits du pilote. Il compare les 15 niveaux des 20 121 positions du plateau, y compris l'Ombre, et les 13 875 états du catalogue web. Pour la purification, lancer aussi node tv/tools/test-purification.cjs avec Playwright et Edge. Le contrôle visuel et les essais en jeu restent nécessaires.
