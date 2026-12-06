# Sons d'orchestre de la musique (tv/son/orchestre.bin)

Depuis le 6 décembre 2026, les morceaux symphoniques (tv/src/musique-sym.js) sont joués avec de vrais instruments enregistrés.

- Source : VSCO-2 Community Edition, de Versilian Studios (Sam Gossner), licence **CC0** (domaine public, aucun crédit exigé). Dépôt : https://github.com/sgossner/VSCO-2-CE
- Contenu du paquet : 59 notes de 14 instruments (violons, altos, violoncelles, pizzicati, flûte, hautbois, clarinette, basson, cor, trompette, harpe, timbale, glockenspiel, cloches), en mono 22 050 Hz, 16 bits, environ 4 Mo (8 Mo une fois en mémoire).
- Les notes tenues ont une boucle avec fondu, pour pouvoir durer aussi longtemps que la partition le demande.

Pour refaire le paquet :
1. `choisir.py` lit les fichiers .sfz de VSCO-2 CE et choisit les notes (plan.json).
2. `paquet.py` télécharge ces notes, les coupe, les met en boucle, les égalise et écrit `orchestre.bin` et l'index à coller dans `MUS_ECH_INDEX` (musique-sym.js).

Si le fichier ne se charge pas (hors ligne), le jeu retombe sur les instruments de synthèse.
