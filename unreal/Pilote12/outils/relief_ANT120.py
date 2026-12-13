"""Relief de l'Oasis de Maulu (ANT120, Glace / Feu) : bassin central cerclé de palmes, dunes basses, inselbergs de granit
en dôme (kopjes).
Glace (-7) : le bassin gèle en dôme bombé, des crêtes de pression rayonnent, le givre couvre dunes et rochers, crevasses
bleues. Feu (+7) : le bassin se creuse en vasques de travertin en gradins autour d'une source chaude turquoise, sable
rouge brûlant, fissures de braise."""
import sys
from relief_commun import *
ID = 'ANT120'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']; R = np.hypot(X - cx, Z - cz); A = np.arctan2(Z - cz, X - cx)
kop = [(cx + 190 * np.cos(a), cz + 190 * np.sin(a), r) for a, r in ((.6, 48), (2.4, 62), (4.1, 40), (5.3, 55))]
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    H = 10 + (14 + 10 * pos) * fractal(X, Z, 140, 4, 3)                                  # dunes basses
    for x0, z0, r0 in kop:                                                               # kopjes de granit
        rk = np.hypot(X - x0, Z - z0)
        H = np.maximum(H, (38 + .6 * r0) * np.clip(1 - (rk / r0) ** 2, 0, 1) ** .45 + 4 * fractal(X, Z, 20, 3, 7))
    Rb = 75
    bassin = -8 - 14 * pos + 0 * neg
    vasques = marches(np.clip(R - 20, 0, Rb) / Rb * 24 - 22, 3.5, .12)                   # gradins de travertin
    cuv = melange(bassin + (H - bassin) * lisse(15, Rb + 30, R), vasques, pos)
    glace = 6 + 10 * np.clip(1 - (R / Rb) ** 2, 0, 1)                                    # dôme de glace
    pression = lisse(.8, 1, 1 - np.abs(np.cos(A * 7 + 2 * fractal(X, Z, 60, 2, 4)))) * lisse(Rb + 40, Rb, R) * 5
    cuv = melange(cuv, glace + pression, neg)
    H = np.where(R < Rb + 30, melange(H, cuv, lisse(Rb + 30, Rb, R)), H)
    fente = lisse(.9, .97, fractal(X, Z, 90, 3, 9, crete=True))
    H -= fente * (8 * neg + 3 * pos)
    # couleurs
    granit = np.zeros_like(H)
    for x0, z0, r0 in kop: granit = np.maximum(granit, lisse(r0 * 1.05, r0 * .8, np.hypot(X - x0, Z - z0)))
    C = uni(X, coul(.76, .64, .46))                                                      # sable
    C = peindre(C, coul(.55, .50, .46), granit)                                          # granit
    palmes = lisse(Rb + 70, Rb + 30, R) * lisse(Rb - 5, Rb + 15, R) * lisse(.4, .6, bruit(X, Z, 8, 3))
    C = peindre(C, coul(.30, .40, .22), palmes * (1 - neg))
    C = peindre(C, coul(.20, .42, .45), lisse(Rb, Rb - 20, R) * (1 - neg) * (1 - pos))   # eau du bassin
    C = peindre(C, coul(.78, .46, .28), pos * .8 * (1 - granit * .5))                    # sable rouge
    C = peindre(C, coul(.88, .72, .52), pos * lisse(Rb + 5, Rb - 10, R))                 # travertin
    C = peindre(C, coul(.25, .62, .60), pos * lisse(26, 16, R))                          # source chaude
    C = peindre(C, coul(.95, .38, .10), pos * fente)                                     # braise
    C = peindre(C, coul(.82, .86, .90), neg * .85)                                       # givre
    C = peindre(C, coul(.66, .80, .88), neg * lisse(Rb + 10, Rb - 10, R))                # glace
    C = peindre(C, coul(.10, .20, .30), neg * fente)
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
