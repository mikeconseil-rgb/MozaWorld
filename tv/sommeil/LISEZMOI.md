# En sommeil : l'ancien gameplay du monde

Rangé ici le 12 décembre 2026 (ménage du code, version 2.58). Ces fichiers ne sont **pas** dans `build.sh` : la page jouée ne les charge pas.

- `src/` : hordes, domaines, maisons rivales, tours de guet, Comptoir (commerce), Donjons aménagés, caravanes, lois des Assemblées, pouvoirs des Assemblées, pacte, siège final.
- `tools/` : leurs tests (`test-monde.js`, `test-voyage.js` et les autres), lancés chaque nuit jusqu'au 12 décembre.

Décision de l'utilisateur (12 déc., « 2a ») : ce gameplay est en sommeil ; on n'y touche pas sans une demande, le lutrin décide de la suite. Règles et chiffres : `design/REGLES.md` (sections 6 et 8) et `design/DECISIONS.md`.

**Pour en rebrancher un** : remettre le fichier dans la liste `cat` de `tv/build.sh`, après `src/scenarios-zones.js`. Les points d'accroche de `src/main.js` (menus de la Pierre, minicarte, menu pause, `window.MZ`) sont restés, protégés par `typeof`. Ces modules s'appuyaient aussi sur le combat de cartes et sur l'économie du mana, retirés le même jour : il faudra remplacer ces appels (`startCombat`, `CB`, `S.res`, `resN`, `gagner`, `S.deck`…), dont le code d'origine reste dans l'historique git (version 2.57.1).
