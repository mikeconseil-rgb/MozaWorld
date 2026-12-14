"""Relief de Saint-David-de-Falardeau, la Ville-Écorce (CIT, Oubli / Mémoire) : colline fortifiée décagonale au milieu de la taïga,
anneaux de remparts en terrasses, fossé, collines boisées autour.
Oubli (-7) : la neige et l'oubli arrondissent tout, les anneaux s'effacent, le fossé se comble, rondins délavés beige.
Mémoire (+7) : chaque anneau est taillé net, haut rempart à chaque gradin, fossé profond, anneaux repeints en minium,
ocre et malachite, taïga d'un vert franc."""
import sys
from relief_commun import *
ID = 'CIT'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']; R = np.hypot(X - cx, Z - cz); A = np.arctan2(Z - cz, X - cx)
sec = 2 * np.pi / 10
Rd = R * np.cos(((A + 10 * np.pi) % sec) - sec / 2) / np.cos(sec / 2)     # distance « décagonale » au centre
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    taiga = 14 + 34 * (fractal(X, Z, 300, 5, 4) - .4) * lisse(250, 420, R)
    Hm = 72 + 34 * pos - 22 * neg; Rm = 300
    colline = Hm * (.5 + .5 * np.cos(np.pi * np.clip(Rd / Rm, 0, 1)))
    nb = 4; anneau = np.clip(1 - Rd / Rm, 0, 1) * nb
    gradin = (np.floor(anneau) + lisse(.82, 1, anneau % 1)) / nb * Hm
    cime = np.clip(1 - Rd / Rm, 0, 1) * nb % 1                               # position dans l'anneau
    rempart = (3 + 6 * pos) * np.exp(-((cime - .93) / .04) ** 2) * (Rd < Rm)
    H = melange(colline, gradin + rempart, .9 * (1 - neg) ** 1.5)
    fosse = (12 + 10 * pos) * np.exp(-((Rd - 338) / (16 + 6 * pos)) ** 2) * (1 - .85 * neg)
    H = np.maximum(H, taiga * lisse(Rm - 20, Rm + 60, Rd)) - fosse
    H += neg * 6 * (fractal(X, Z, 60, 3, 9) - .5)                            # congères
    # couleurs
    pt = pente(H, pas)
    foret = lisse(.45, .62, bruit(X, Z, 13, 2) * .6 + fractal(X, Z, 120, 3, 5) * .4) * lisse(Rm, Rm + 70, Rd)
    C = uni(X, coul(.40, .37, .28))                                          # terre battue des rues
    C = peindre(C, coul(.34, .38, .20), foret)                                # sapins
    C = peindre(C, coul(.45, .32, .22), (Rd < Rm) * lisse(.6, .9, cime))      # palissades de mélèze
    C = peindre(C, coul(.86, .87, .88), lisse(.3, .1, pt) * lisse(.62, .75, fractal(X, Z, 50, 3, 7)) * (1 - pos))  # neige
    idx = np.floor(np.clip(1 - Rd / Rm, 0, 1) * nb).astype(int) % 3
    peint = np.stack([coul(.68, .30, .20), coul(.76, .58, .30), coul(.22, .50, .38)])[idx]
    C = peindre(C, peint * .85, .8 * pos * (Rd < Rm) * lisse(.7, .9, cime))           # minium, ocre, malachite
    C = peindre(C, coul(.42, .46, .20), pos * foret)                          # taïga vert franc
    C = peindre(C, coul(.72, .67, .58), neg * .75)                            # écorce morte, beige
    C = peindre(C, coul(.88, .88, .86), .55 * neg * lisse(.5, .2, pt) * lisse(.4, .6, fractal(X, Z, 80, 3, 12)))              # la neige efface
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
