"""Relief des Chinampas Dérivantes de Tezcamixtli (RES, Folie / Raison) : jardins sur parcelles étroites entre des canaux
qui plongent dans le vide, temple à degrés de tuf rose au centre.
Folie (-7) : la grille se tord, les parcelles se brisent et basculent, des îles manquent, les canaux deviennent des gouffres,
le maïs pourrit en galles jaune bile. Raison (+7) : la grille est droite, deux fois plus dense, chaque parcelle au même
niveau en terrasse, canaux pleins d'eau claire, maïs vert acide et amarante rouge en lanières alternées."""
import sys
from relief_commun import *
ID = 'RES'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']; R = np.hypot(X - cx, Z - cz)
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    s, t = axe(X, Z, cx, cz, 0.32 + 0.25 * neg * (fractal(X, Z, 420, 2, 3) - .5))
    tord = 60 * neg * (fractal(X, Z, 260, 3, 5) - .5)                     # la Folie tord la grille
    s, t = s + tord, t + .6 * tord
    lx, lz = 64 - 22 * pos, 30 - 9 * pos                                  # Raison : deux fois plus de parcelles
    ix, iz = np.floor(s / lx), np.floor(t / lz); fx, fz = s / lx - ix, t / lz - iz
    canal = (5 + 7 * neg - 1.5 * pos)
    bordx = np.minimum(fx, 1 - fx) * lx; bordz = np.minimum(fz, 1 - fz) * lz; bc = np.minimum(bordx, bordz)
    ile = lisse(canal * .5, canal, bc)                                      # 1 sur la parcelle, 0 dans le canal
    hcel = np.sin(ix * 12.9898 + iz * 78.233) * 43758.5; hcel = hcel - np.floor(hcel)
    hcel2 = np.sin(ix * 39.3468 + iz * 11.135) * 24634.6; hcel2 = hcel2 - np.floor(hcel2)
    manque = (hcel2 < .28 * neg) & (R > 90)                                 # îles disparues
    haut = 7 + 5 * (hcel - .5) * (1 - pos) + 26 * neg * (hcel - .5)       # parcelles à des hauteurs folles
    pend = neg * 0.35 * (hcel2 - .5) * (fx - .5) * lx                      # parcelles qui basculent
    sol = haut + pend + 1.5 * (fractal(X, Z, 40, 3, 7) - .5) * (1 - pos)
    sol = melange(sol, 8.0, pos)                                           # Raison : toutes au même niveau
    fond = -12 - 46 * neg + 2 * pos - 4 * fractal(X, Z, 120, 3, 2)          # canaux : vide (Folie) ou eau (Raison)
    H = np.where(manque, fond, melange(fond, sol, ile))
    # temple à degrés de tuf rose au centre : base carrée, gradins
    m = np.maximum(*np.abs(axe(X, Z, cx, cz, 0.32)))                       # distance carrée au centre
    tH = 42 + 18 * pos - 14 * neg
    temple = tH * np.clip(1 - (m - 14) / 58, 0, 1)
    temple = marches(temple, tH / (5 + 2 * pos), .18)
    temple += 6 * neg * (fractal(X, Z, 30, 3, 4) - .5) * lisse(70, 30, m)  # gradins écroulés
    H = np.where(m < 85, np.maximum(H, temple * lisse(84, 70, m)), H)
    H = np.where(m < 76, np.maximum(H, 12), H)
    # couleurs
    C = uni(X, coul(.40, .50, .32))
    C = peindre(C, coul(.30, .42, .22), lisse(.4, .7, fractal(X, Z, 25, 3, 9)))
    rayure = (np.floor(t / lz) % 2 == 0)
    C = peindre(C, coul(.50, .60, .27), pos * rayure)                                   # maïs vert acide
    C = peindre(C, coul(.56, .25, .26), pos * (~rayure))                                # amarante
    C = peindre(C, coul(.86, .80, .52), pos * .5 * lisse(.62, .8, fractal(X, Z, 60, 3, 13)))  # nuées de pollen
    C = peindre(C, coul(.44, .44, .20), neg)                                             # jaune bile
    C = peindre(C, coul(.55, .50, .30), neg * lisse(.55, .7, bruit(X, Z, 9, 3)))         # galles gonflées
    eau = coul(.18, .36, .42) * (1 - neg) + coul(.05, .07, .05) * neg
    C = peindre(C, eau, 1 - ile + manque)
    C = peindre(C, coul(.72, .53, .49), (m < 76) * lisse(76, 68, m))                     # tuf rose
    C = peindre(C, coul(.50, .40, .38), neg * (m < 76) * lisse(.5, .7, fractal(X, Z, 20, 3, 6)))
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
