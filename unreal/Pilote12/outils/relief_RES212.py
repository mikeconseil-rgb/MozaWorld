"""Relief de la Steppe de Gramir (RES212, Pénurie / Abondance) : plaine en longues ondulations, kourganes (tertres funéraires).
Pénurie (-7) : la steppe se ravine en bad-lands, poussière gris-brun, kourganes pillés (cratère au sommet), sol craquelé.
Abondance (+7) : herbe à plumes vert-or en vagues, kourganes intacts et plus hauts cerclés d'un fossé, une rivière
lente serpente au fond des ondulations, rives vertes."""
import sys
from relief_commun import *
ID = 'RES212'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']
s, t = axe(X, Z, cx, cz, -0.5)
# kourganes : un par cellule de 160 m, position tirée au sort
cel = 160.0; ix, iz = np.floor(X / cel), np.floor(Z / cel)
def alea(a, b, g): v = np.sin(a * 12.9898 + b * 78.233 + g * 37.7) * 43758.5; return v - np.floor(v)
kx, kz = (ix + .25 + .5 * alea(ix, iz, 1)) * cel, (iz + .25 + .5 * alea(ix, iz, 2)) * cel
rk = np.hypot(X - kx, Z - kz); r0 = 16 + 14 * alea(ix, iz, 3); garde = alea(ix, iz, 4) < .75
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    H = 24 + 20 * np.sin(s / 230 + 2.2 * fractal(X, Z, 520, 2, 1)) + 22 * (fractal(X, Z, 280, 4, 2) - .5)
    h0 = (9 + 9 * pos - 3 * neg) * (r0 / 30)
    tertre = h0 * np.clip(1 - (rk / r0) ** 2, 0, 1) ** .8 * garde
    tertre -= h0 * .9 * neg * np.clip(1 - (rk / (r0 * .45)) ** 2, 0, 1) * garde      # pillés
    fosseK = 2.5 * pos * np.exp(-((rk - r0 * 1.25) / 3) ** 2) * garde
    H += tertre - fosseK
    # rivière (Abondance)
    m = 90 * np.sin(s / 170) + 40 * np.sin(s / 61 + 1.3)
    lit = np.exp(-((t - m) / (14 + 6 * pos)) ** 2) * pos
    H -= lit * 7
    # Pénurie : ravines et bad-lands
    rav = lisse(.78, .93, fractal(X, Z, 240, 4, 7, crete=True)) * neg
    H -= rav * 26 + neg * 4 * fractal(X, Z, 35, 3, 9)
    # couleurs
    vague = .5 + .5 * np.sin(s / 23 + t / 41 + 4 * fractal(X, Z, 90, 2, 11))
    C = melange(coul(.50, .54, .36), coul(.60, .60, .40), vague[..., None])               # herbe à plumes
    C = peindre(C, coul(.46, .48, .32), (tertre > 1.5) * .7)                               # gazon des tertres
    C = peindre(C, coul(.50, .58, .30), pos * .7)
    C = peindre(C, coul(.78, .70, .42), pos * .55 * lisse(.55, .75, vague * fractal(X, Z, 200, 3, 13) * 1.6))
    C = peindre(C, coul(.32, .48, .26), pos * lisse(.0, .6, np.exp(-((t - m) / 40) ** 2)))  # rives vertes
    C = peindre(C, coul(.20, .38, .42), lit * 1.2)
    C = peindre(C, coul(.52, .37, .27), neg * .85)                                          # poussière
    C = peindre(C, coul(.34, .22, .16), rav)
    C = peindre(C, coul(.50, .37, .26), neg * (tertre > .5) * .8)                           # terre fouillée
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
