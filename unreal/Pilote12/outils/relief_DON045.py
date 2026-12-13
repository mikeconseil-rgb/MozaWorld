"""Relief de la Taïga de Kobor (DON045, Mensonge / Vérité) : collines boisées de résineux, clairières de mousse, névés.
Mensonge (-7) : les collines se tordent comme un reflet, des crevasses s'ouvrent sous la forêt noircie, boue grise,
fausses clairières. Vérité (+7) : les collines s'ordonnent en terrasses nettes, lacs de givre bleu dans les creux,
bouleaux clairs et sapins d'un vert franc, neige étincelante sur les crêtes."""
import sys
from relief_commun import *
ID = 'DON045'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    w = 90 * neg * (fractal(X, Z, 300, 3, 21) - .5)                                     # le Mensonge tord le relief
    Xw, Zw = X + w, Z - w
    H = 30 + (115 + 30 * pos - 20 * neg) * (fractal(Xw, Zw, 330, 5, 4) - .38)
    H = melange(H, marches(H, 9, .3), .8 * pos)                                          # terrasses de la Vérité
    lac = 10.0; creux = H < lac + 6
    H = np.where(creux & (pos > 0), melange(H, lac - 1.5, pos), H)
    fente = lisse(.86, .95, fractal(Xw, Zw, 160, 4, 8, crete=True)) * neg
    H -= fente * 30
    # couleurs
    pt = pente(H, pas)
    canopee = lisse(.42, .6, bruit(X, Z, 11, 3) * .55 + fractal(X, Z, 140, 3, 6) * .45)
    C = melange(coul(.36, .40, .26), coul(.10, .21, .18), canopee[..., None])           # mousse / sapins
    C = peindre(C, coul(.84, .87, .90), lisse(.62, .74, (H - 30) / 120 + .3 * fractal(X, Z, 60, 3, 2)) * lisse(.5, .2, pt))  # névés sur les crêtes
    C = peindre(C, coul(.10, .30, .24), pos * canopee)
    C = peindre(C, coul(.66, .68, .54), pos * (1 - canopee) * lisse(.5, .7, bruit(X, Z, 7, 9)))  # bouleaux
    C = peindre(C, coul(.70, .86, .95), pos * lisse(.1, .4, H * 0 + (H < lac + .5)))       # lacs de givre
    C = peindre(C, coul(.20, .38, .48), pos * (H < lac - .5) * .6)
    C = peindre(C, coul(.16, .13, .18), neg * canopee * .9)                                # forêt noircie
    C = peindre(C, coul(.32, .27, .34), neg * (1 - canopee) * .9)                          # boue grise
    C = peindre(C, coul(.04, .05, .05), fente * 1.3)
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
