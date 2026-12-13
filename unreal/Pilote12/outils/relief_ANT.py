"""Relief de l'Exarchat des Lucioles (ANT, Nuit / Aurore) : delta de mangrove, chenaux ramifiés, bancs de vase,
buttes de racines-échasses, tertre de l'Exarchat au centre (dôme byzantin à gradins).
Nuit (-7) : tout s'enfonce, les chenaux s'élargissent couleur de goudron, seules luisent les larves bleu-vert.
Aurore (+7) : les bancs montent en terrasses où sont tendues des étoffes pourpres, safran et indigo, eau claire."""
import sys
from relief_commun import *
ID = 'ANT'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']; R = np.hypot(X - cx, Z - cz)
chen = fractal(X, Z, 170, 4, 3, crete=True)
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    eau = lisse(.80 - .08 * neg + .03 * pos, .9 - .06 * neg + .03 * pos, chen)            # 1 dans les chenaux
    banc = 6 + 9 * fractal(X, Z, 120, 4, 5) - 5 * neg
    racines = 2.6 * lisse(.55, .8, bruit(X, Z, 9, 7)) * (1 - eau)
    banc = melange(banc, marches(banc + 10, 5, .2), .85 * pos) + 10 * pos              # terrasses de l'Aurore
    H = melange(banc + racines, -16 - 6 * neg, eau)
    dome = (34 + 18 * pos - 14 * neg) * np.clip(1 - (R / 95) ** 2, 0, 1) ** .6
    dome = melange(dome, marches(dome, 7, .15), .7 * (1 - neg))
    H = np.maximum(H, dome)
    # couleurs
    C = uni(X, coul(.30, .22, .16))                                                     # vase
    C = peindre(C, coul(.30, .27, .16), lisse(.4, .7, fractal(X, Z, 30, 3, 8)) * (1 - eau))  # racines vert sombre
    C = peindre(C, coul(.20, .27, .30), eau)                                             # eau de mangrove
    C = peindre(C, coul(.60, .55, .45), (dome > 2) * .8)                                 # pierre de l'Exarchat
    bande = np.floor((X + Z) / 26) % 3
    etoffe = np.stack([coul(.42, .22, .42), coul(.80, .58, .22), coul(.22, .24, .48)])[bande.astype(int)]
    C = peindre(C, etoffe, .75 * pos * (1 - eau) * lisse(.5, .62, fractal(X, Z, 70, 3, 14)))
    C = peindre(C, coul(.22, .40, .50), pos * eau)
    C = peindre(C, coul(.13, .16, .20), neg * .85)                                       # nuit, goudron
    C = peindre(C, coul(.04, .05, .06), neg * eau)
    C = peindre(C, coul(.25, .95, .80), neg * lisse(.86, .9, bruit(X, Z, 6, 11)) * (1 - eau * .5))  # larves luisantes
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
