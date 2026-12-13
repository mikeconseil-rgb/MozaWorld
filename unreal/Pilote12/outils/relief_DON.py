"""Relief du Puits des Neuf Édits (DON, Tyrannie / Liberté) : cône volcanique de basalte, cratère et puits central.
Tyrannie (-7) : le cratère est comblé par neuf gradins circulaires parfaitement plats, croûte laquée brun-violet, dalles
céladon et jade en damier, sceaux vermillon ; le puits est scellé. Liberté (+7) : le puits s'ouvre jusqu'au fond du monde,
la lèvre monte, neuf coulées de lave vermillon descendent les flancs, panaches de soufre jaune sur la lèvre."""
import sys
from relief_commun import *
ID = 'DON'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']; R = np.hypot(X - cx, Z - cz); A = np.arctan2(Z - cz, X - cx)
u = R / (R + np.maximum(D, 0) + 1e-3)            # 0 au centre, 1 au bord, quelle que soit la forme du pentagone
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    Hc = 150 + 40 * pos - 20 * neg                      # lèvre du cratère
    ur = .34 + .04 * pos                                 # rayon relatif de la lèvre
    flanc = Hc * np.clip((1 - u) / (1 - ur), 0, 1) ** 1.6
    ravin = 1 - np.abs(np.cos(A * 4.5 + 3 * (fractal(X, Z, 200, 3, 2) - .5)))   # neuf ravines rayonnantes
    flanc -= (6 + 16 * pos) * lisse(.7, 1, ravin) * lisse(ur, ur + .1, u) * lisse(1, .8, u)
    flanc += 7 * (fractal(X, Z, 70, 4, 5) - .5)
    # intérieur du cratère : cuvette vers le puits
    fondH = Hc - 70 - 60 * pos + 55 * neg
    cuv = fondH + (Hc - fondH) * lisse(.0, ur, u) ** 1.4
    puits = lisse(.12 + .03 * pos, .07, u) * (1 - neg)
    cuv = melange(cuv, -60 + 40 * (1 - pos), puits)
    # Tyrannie : neuf gradins plats imposés dans le cratère
    gradins = fondH + 2 + np.floor(lisse(0, ur, u) * 9) / 9 * (Hc - 12 - fondH)
    cuv = melange(cuv, gradins, neg ** .7)
    H = np.where(u < ur, cuv, flanc)
    H = melange(H, np.maximum(H, Hc + 4 + 6 * pos), np.exp(-((u - ur) / .025) ** 2))   # bourrelet de la lèvre
    # couleurs
    pt = pente(H, pas)
    C = uni(X, coul(.27, .23, .21))
    C = peindre(C, coul(.48, .41, .35), lisse(.55, .2, pt) * lisse(.45, .7, fractal(X, Z, 90, 3, 8)))   # tuf
    lave = lisse(.82, .96, ravin) * lisse(ur, ur + .05, u) * lisse(1, .75, u) * pos
    C = peindre(C, coul(.12, .11, .11), pos * .7)                                          # basalte noir frais
    C = peindre(C, coul(.95, .32, .08), lave)
    C = peindre(C, coul(.95, .36, .10), puits * (.35 + .65 * pos))                         # lueur du puits
    C = peindre(C, coul(.86, .72, .28), pos * np.exp(-((u - ur) / .05) ** 2) * lisse(.5, .7, fractal(X, Z, 40, 3, 3)))  # soufre
    dam = ((np.floor((X - cx) / 9) + np.floor((Z - cz) / 9)) % 2 == 0)
    tyr = neg * (u < ur)
    C = peindre(C, coul(.34, .24, .26), neg * .8)                                          # croûte laquée
    C = peindre(C, np.where(dam[..., None], coul(.50, .63, .53), coul(.40, .56, .45)), tyr)  # céladon / jade
    C = peindre(C, coul(.62, .20, .16), tyr * lisse(.8, .86, bruit(X, Z, 11, 6)))           # sceaux vermillon
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
