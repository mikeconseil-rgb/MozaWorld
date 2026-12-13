"""Relief des Dunes de Balo (RES227, Pénurie / Abondance) : champ de dunes transverses, dos doux au vent, face d'avalanche raide.
Pénurie (-7) : les dunes s'effondrent en une sebkha de croûte de sel et de cendre, crevassée en polygones, quelques
moignons de dunes noircies. Abondance (+7) : dunes géantes en étoile de 120 à 150 m, sable or pâle, crêtes presque
blanches, creux ocre dans l'ombre."""
import sys
from relief_commun import *
ID = 'RES227'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    s, t = axe(X, Z, cx, cz, 1.1)
    lam = 150 + 50 * pos - 30 * neg
    ph = ((s + 70 * (fractal(X, Z, 420, 3, 3) - .5) + 28 * np.sin(t / 95)) / lam) % 1
    prof = np.where(ph < .78, lisse(0, .78, ph), 1 - lisse(.78, 1, ph))        # dos long, face d'avalanche courte
    amp = (38 + 70 * pos) * (.55 + .7 * fractal(X, Z, 520, 3, 4))
    H = 6 + amp * prof ** 1.25 + 1.2 * np.sin(s / 4.5 + 3 * bruit(X, Z, 30, 2))   # rides de vent
    etoile = lisse(.6, .9, fractal(X, Z, 380, 3, 8)) * fractal(X, Z, 90, 3, 9, crete=True) ** 2
    H += etoile * 80 * pos                                                      # dunes en étoile
    # Pénurie : sebkha plate, crevassée
    fente = 1 - lisse(0, .05, np.abs(bruit(X, Z, 38, 5) - .5)) * lisse(0, .05, np.abs(bruit(X + 17, Z, 38, 6) - .5))
    fente = np.clip(fente, 0, 1)
    sebkha = lisse(.35, .55, fractal(X, Z, 300, 3, 6)) * neg
    H = melange(H, H * (1 - .8 * neg), neg)
    H = melange(H, -5 - fente * 9, sebkha)
    # couleurs : versant au soleil (dos) clair, creux et face d'avalanche plus sombres
    C = melange(coul(.62, .46, .30), coul(.80, .66, .46), lisse(.0, .7, ph)[..., None] * (1 - lisse(.8, .95, ph))[..., None] + .0)
    C = peindre(C, coul(.90, .80, .58), pos * .8)
    C = peindre(C, coul(.95, .90, .78), pos * lisse(.72, .78, ph) * (1 - lisse(.8, .86, ph)))   # crêtes presque blanches
    C = peindre(C, coul(.70, .48, .30), pos * (1 - lisse(.0, .2, ph)) * .7)                      # creux ocre
    C = peindre(C, coul(.46, .38, .44), neg * .85)                                                # sable de cendre
    C = peindre(C, coul(.86, .82, .80), sebkha * (1 - fente))                                    # croûte de sel
    C = peindre(C, coul(.09, .08, .08), sebkha * fente)
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
