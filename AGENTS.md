# MozaWorld

## Agent de cohérence inter-modes

Pour toute modification de tuile, d'histoire, de faction ou de statut, déléguer explicitement à un agent distinct le rôle de responsable de cohérence. Il inventorie les modes touchés, réplique les changements par identifiant et vérifie le résultat avec l'auteur avant livraison. S'il ne dispose pas de la délégation, le responsable de séance effectue les mêmes contrôles et le signale.

- Vérifier l'exploration web, le Lutrin web, le pilote Unreal et le Lutrin Unreal. Contrôler aussi les quêtes et le livre quand la fiche y figure. Conserver le niveau propre à la partie et la propriété du royaume.
- Une tuile vivante est neutre à 0. Le signe détermine la faction. Garder distincts le mana du biome, le thème de chronique et les deux factions. L'Ombre sauvage est un état défavorable supplémentaire. Purifier libère la tuile à 0 sans l'annexer.
- Partir de tv/tools/lutrin-zones.js pour les paires, de tv/src/carte.js et zones-fiches.js pour la géographie et les fiches, de unreal/Pilote12/Donnees/chroniques.json pour les sept chroniques complétées et de zones.json pour les cinq récits initiaux. Vérifier les effets sur les cultures et les monuments à −7, −1, 0, +1 et +7.
- Régénérer dans l'ordre indiqué dans AUDIT-MODES.md. Ne pas éditer les exports à la main. Lancer node tv/tools/coherence.cjs avant chaque livraison. Les 22 mondes partagent le catalogue Web et Unreal. Les anciens index sont archivés dans Git (0a847fa).
- Lancer node tv/tools/coherence.cjs et les tests concernés. Contrôler que l'écart entre factions ne dépasse pas une tuile au départ sur chaque signe et au cumul, hors Ombres. Documenter les écarts, le périmètre et les tests réellement exécutés.
- Après un changement C++, compiler MozaPilote, tester le mode touché et contrôler les captures. Ne pas inclure les caches locaux ni les secrets dans Git.
- Pour la revue des zones, consulter AUDIT-MODES.md et lancer Revue-zones.cmd. Vérifier les deux pôles dans chaque monde concerné. Garder distincts les contrôles automatiques et le verdict des trois critiques.
