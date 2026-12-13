"""Relief du Récif de Cezo (RES122, Pénurie / Abondance) : atoll, anneau de récif autour d'une lagune, île centrale
découpée en îlots vénitiens par des canaux.
Pénurie (-7) : la lagune s'assèche, fond gris crevassé, récif mort blanchi et brisé, flaques croupies.
Abondance (+7) : lagune turquoise, récif de corail en terrasses, île haute en gradins verts et pierre claire."""
import sys
from relief_commun import *
ID = 'RES122'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']; R = np.hypot(X - cx, Z - cz)
rr = R / (R + np.maximum(D, 0) + 1e-3)
s, t = axe(X, Z, cx, cz, 0.15)
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    recif = np.exp(-((rr - .62 + .04 * (fractal(X, Z, 200, 2, 4) - .5)) / .075) ** 2) * (.7 + .6 * fractal(X, Z, 80, 4, 2))
    brise = lisse(.35, .55, bruit(X, Z, 60, 5))
    recif = recif * melange(1, brise, neg)
    lagune = -30 - 8 * fractal(X, Z, 150, 3, 3) + 22 * neg                                 # la lagune s'assèche
    H = lagune + recif * (36 + 10 * pos - 10 * neg)
    H = melange(H, marches(H + 30, 5, .2) - 30, .8 * pos * (recif > .3))                   # terrasses de corail
    ile = lisse(.3, .05, rr)
    hi = (24 + 34 * pos - 10 * neg) * ile
    hi = melange(hi, marches(hi, 6, .15), pos)
    canal = ((np.abs(((s + 20) / 46) % 1 - .5) < .07) | (np.abs(((t + 10) / 38) % 1 - .5) < .08)) & (rr < .22)
    H = np.where(ile > .02, melange(H, hi - canal * 9, lisse(.02, .25, ile)), H)
    fente = lisse(.9, .97, fractal(X, Z, 70, 3, 9, crete=True)) * neg
    H -= fente * 8
    # couleurs
    profond = lisse(-12, -28, H)
    C = melange(coul(.36, .62, .58), coul(.10, .28, .33), profond[..., None])              # lagune
    C = peindre(C, coul(.70, .62, .52), lisse(.3, .5, recif))                              # récif
    C = peindre(C, coul(.74, .56, .52), pos * lisse(.4, .6, recif) * lisse(.5, .7, bruit(X, Z, 15, 3)))  # coraux roses
    C = peindre(C, coul(.18, .55, .55), pos * (1 - lisse(.3, .5, recif)) * (ile < .05) * .8)  # turquoise
    C = peindre(C, coul(.70, .65, .58), ile > .05)                                         # pierre claire
    C = peindre(C, coul(.34, .48, .30), (ile > .05) * pos * lisse(.6, .75, fractal(X, Z, 40, 3, 6)))
    C = peindre(C, coul(.16, .34, .40), canal * (ile > .05))
    C = peindre(C, coul(.46, .44, .28), neg * .85)                                         # fond asséché
    C = peindre(C, coul(.64, .62, .58), neg * lisse(.3, .5, recif))                        # récif blanchi
    C = peindre(C, coul(.30, .26, .14), neg * lisse(-6, -12, H))                           # flaques croupies
    C = peindre(C, coul(.06, .06, .06), fente)
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
