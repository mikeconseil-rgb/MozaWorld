"""Relief du Canyon de Zima (RES345, Pénurie / Abondance) : plateau de grès rouge entaillé d'une gorge sinueuse et de ravins.
Pénurie (-7) : la gorge s'élargit en éboulis, le plateau noircit et se fend, les falaises s'effondrent, plus d'eau.
Abondance (+7) : les falaises se taillent en gradins de strates rouges et ocre, une rivière vert-bleu coule au fond,
rives et terrasses vertes, buttes témoins plus hautes."""
import sys
from relief_commun import *
ID = 'RES345'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']
s, t = axe(X, Z, cx, cz, 0.42)
mea = 75 * np.sin(s / 165) + 35 * np.sin(s / 63 + 1) + 60 * (fractal(X, Z, 320, 3, 1) - .5)
dg = np.abs(t - mea)
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    plateau = 92 + 26 * (fractal(X, Z, 260, 4, 2) - .5) + 18 * pos - 14 * neg
    plateau += lisse(.64, .72, fractal(X, Z, 170, 3, 5)) * (28 + 22 * pos)        # buttes témoins
    w = 26 + 46 * neg - 6 * pos; mur = 50 + 40 * neg
    fond = -34 - 10 * pos + 22 * neg
    prof = lisse(w, w + mur, dg)
    rav = lisse(.84 - .06 * neg, .95, fractal(X, Z, 210, 4, 7, crete=True))
    prof = prof * (1 - rav * (.55 + .3 * neg))                                    # ravins affluents
    nst = 5 + 3 * pos
    prof = melange(prof, (np.floor(prof * nst) + lisse(.78, 1, (prof * nst) % 1)) / nst, .3 + .65 * pos)
    prof = melange(prof, prof + .12 * (fractal(X, Z, 45, 4, 12) - .5), neg)       # falaises effondrées
    H = fond + (plateau - fond) * prof
    fente = lisse(.9, .97, fractal(X, Z, 110, 3, 9, crete=True)) * neg * (prof > .9)
    H -= fente * 22
    # couleurs : bandes de strates selon la hauteur
    bande = .5 + .5 * np.sin(H / 6.5 + 2.5 * fractal(X, Z, 200, 2, 3))
    C = melange(coul(.58, .33, .22), coul(.72, .50, .33), bande[..., None])
    C = peindre(C, coul(.56, .46, .32), lisse(.97, 1, prof) * .6)                  # plateau, broussaille
    riviere = (1 - lisse(w * .25, w * .55, dg)) * pos
    C = peindre(C, coul(.30, .42, .22), pos * lisse(.1, .5, prof) * (1 - lisse(.5, .6, prof)) * .8)   # terrasses vertes
    C = peindre(C, coul(.33, .45, .24), pos * lisse(.97, 1, prof) * lisse(.5, .7, fractal(X, Z, 70, 3, 4)) * .7)
    C = peindre(C, coul(.16, .36, .38), riviere)
    C = peindre(C, coul(.70, .38, .22), pos * .25)
    C = peindre(C, coul(.24, .20, .18), neg * .85)                                 # roche noircie
    C = peindre(C, coul(.40, .30, .24), neg * .3 * bande)
    C = peindre(C, coul(.05, .04, .04), fente * 1.3)
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
