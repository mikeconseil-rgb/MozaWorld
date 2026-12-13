"""Relief des Ruines de Teoco (RES079, Pénurie / Abondance) : cité aztèque, plates-formes en damier le long d'une chaussée,
trois pyramides à degrés, une grande place.
Pénurie (-7) : les pyramides s'affaissent en buttes informes, des cénotes noirs s'ouvrent, poussière grise et fentes.
Abondance (+7) : gradins nets et plus hauts, temple au sommet, terrasses vertes, stuc rouge sur les faces."""
import sys
from relief_commun import *
ID = 'RES079'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']
s, t = axe(X, Z, cx, cz, 0.26)
pyr = [(0, 0, 72, 1.0), (-170, 60, 44, .62), (150, -40, 40, .55)]
cel = 58.0; fx, fz = (s / cel) % 1, (t / cel) % 1
def alea(a, b, g): v = np.sin(a * 12.9898 + b * 78.233 + g * 37.7) * 43758.5; return v - np.floor(v)
ix, iz = np.floor(s / cel), np.floor(t / cel)
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    H = 4 + 26 * lisse(-400, 400, t + 120 * fractal(X, Z, 400, 2, 2)) + 5 * (fractal(X, Z, 150, 3, 3) - .5)
    plate = (np.minimum(np.minimum(fx, 1 - fx), np.minimum(fz, 1 - fz)) * cel > 6) & (alea(ix, iz, 1) < .7)
    hp = (4 + 6 * alea(ix, iz, 2)) * (1 + .4 * pos - .6 * neg)
    H = H + np.where(plate, hp, 0) * (np.abs(t) > 14)                                     # plates-formes, chaussée libre
    for ps, pt_, hw, f in pyr:
        m = np.maximum(np.abs(s - ps), np.abs(t - pt_)) / hw
        h0 = (52 + 30 * pos - 30 * neg) * f
        net = marches(h0 * np.clip(1 - m, 0, 1) / .85, h0 / (6 + 3 * pos), .15) * (m < 1)
        net = np.minimum(net, h0 * .86)                                                    # plate-forme du temple
        mou = h0 * .8 * np.clip(1 - m, 0, 1) ** .6 + 5 * (fractal(X, Z, 25, 3, 5) - .5)
        H = np.maximum(H, melange(net, mou, neg ** .8) + 4 * (m < 1))
    cen = np.zeros_like(H)
    for a, b in ((-60, -150), (110, 140), (-210, -40), (220, 90)):
        cen = np.maximum(cen, lisse(18, 10, np.hypot(s - a, t - b)))
    H -= cen * 34 * neg
    fente = lisse(.9, .97, fractal(X, Z, 100, 3, 9, crete=True)) * neg
    H -= fente * 10
    # couleurs
    pt = pente(H, pas)
    C = uni(X, coul(.68, .64, .56))                                                        # calcaire
    C = peindre(C, coul(.16, .32, .26), lisse(.5, .68, fractal(X, Z, 60, 3, 6)) * (1 - pos) * (1 - neg))  # jungle sur les pierres
    C = peindre(C, coul(.32, .44, .25), pos * (~plate) * lisse(.3, .1, pt) * .45)           # terrasses vertes
    C = peindre(C, coul(.62, .34, .26), pos * lisse(.5, 1.2, pt))                          # stuc rouge des faces
    C = peindre(C, coul(.82, .78, .66), pos * plate * .9)
    C = peindre(C, coul(.30, .32, .35), neg * .85)                                         # poussière grise
    C = peindre(C, coul(.05, .07, .09), cen * neg)                                         # cénotes
    C = peindre(C, coul(.08, .07, .07), fente)
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
