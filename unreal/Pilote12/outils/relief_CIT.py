"""Relief de Saint-David-de-Falardeau, la Sorcière des ruines (CIT, Oubli / Mémoire) : une butte au plateau plat où se dresse
l'enceinte (construite en C++ d'après Donnees/CIT/plan.json), trois collines qu'on gravit jusqu'à un point de vue, un ravin
gelé en arc franchi par le pont du troll, le chemin creux des bûcherons et son marais mal gelé, la côte aux loups,
le replat du village (cabane de rondins, auberge, forge), la forêt de conifères tout autour, des chemins de neige et de glace.
Le volume est le même à tous les niveaux (l'enceinte, les arbres et le village restent posés) : le niveau change la lumière
et les couleurs.
Oubli (-7) : cendre, écorce brûlée, neige grise sans traces, chemins de boue gelée, lumière rouge et basse.
Mémoire (+7) : givre brillant, chemins de glace bleue, neige neuve, lumière bleue.
0 : fin d'après-midi ambrée, neige tassée sur les chemins."""
import sys, json, os
from relief_commun import *
from PIL import Image
ID = 'CIT'
d, z = fiche(ID); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
R = np.hypot(X, Z)
pol = lambda r, a: (round(float(r * np.cos(np.radians(a))), 1), round(float(r * np.sin(np.radians(a))), 1))

# ---------------------------------------------------------------- plan (lu aussi par le C++)
PLATEAU, H_BUTTE = 88.0, 30.0
PORTE = -60.0                                     # azimut de la porte (vers le village)
VILLAGE = pol(290, PORTE); H_VILLAGE = 3.0
COLLINES = [dict(p=pol(400, 40), h=78.0), dict(p=pol(380, 165), h=60.0), dict(p=pol(420, 255), h=92.0)]
for c in COLLINES: c['r'] = round(c['h'] * 2.4, 1)
RAVIN = [pol(250, a) for a in range(55, 206, 10)]  # arc gelé : le chemin de glace en suit le fond
porte = pol(PLATEAU + 6, PORTE)
CHEMINS = [
    dict(type='neige', pts=[VILLAGE, pol(225, -62), pol(160, -61), porte]),
    dict(type='neige', pts=[VILLAGE, (90.0, -300.0), (20.0, -345.0), (-50.0, -385.0), COLLINES[2]['p']]),
    dict(type='neige', pts=[VILLAGE, (250.0, -170.0), (320.0, -40.0), (340.0, 100.0), COLLINES[0]['p']]),
    dict(type='neige', pts=[COLLINES[0]['p'], (220.0, 240.0), RAVIN[0]]),
    dict(type='glace', pts=RAVIN),
    dict(type='neige', pts=[pol(250, 165), (-300.0, 80.0), COLLINES[1]['p']]),
]
PONT = dict(az=130.0, r0=224.0, r1=276.0)                  # pont du troll : une arche au-dessus du torrent gele (le ravin)
CREUX = [(90.0, -300.0), (20.0, -345.0), (-50.0, -385.0)]  # chemin des bucherons : chemin creux entre de grands pins
MARAIS = dict(p=(48.0, -392.0), r=24.0)                    # en contrebas du chemin creux : le marais mal gele
LOUPS = dict(p=(286.0, -104.0), h=12.0, r=42.0)            # cote aux loups : la route de la colline du nord-est passe une bosse
plan = dict(plateau=PLATEAU, porte=PORTE, enceinte=PLATEAU - 4.0, village=VILLAGE, collines=COLLINES, chemins=CHEMINS)
plan.update(pont=PONT, creux=CREUX, marais=MARAIS, loups=LOUPS)

def dist_ligne(pts):
    dm = np.full(X.shape, 1e9)
    for a, b in zip(pts[:-1], pts[1:]):
        a, b = np.array(a), np.array(b); e = b - a; t = np.clip(((X - a[0]) * e[0] + (Z - a[1]) * e[1]) / (e @ e), 0, 1)
        dm = np.minimum(dm, np.hypot(X - a[0] - t * e[0], Z - a[1] - t * e[1]))
    return dm

# ---------------------------------------------------------------- volume (identique a tous les niveaux)
H = H_BUTTE * (1 - lisse(PLATEAU, 215, R))
H = H + 5 * (fractal(X, Z, 260, 4, 3) - .45) * lisse(230, 330, R)                 # taiga ondulee
for c in COLLINES:
    dc = np.hypot(X - c['p'][0], Z - c['p'][1])
    H = np.maximum(H, c['h'] * (.5 + .5 * np.cos(np.pi * np.clip(np.maximum(dc - 8, 0) / c['r'], 0, 1))))  # sommet plat de 8 m : le point de vue
dR = dist_ligne(RAVIN)
H = H - 9 * np.exp(-(dR / 15) ** 2) * lisse(150, 200, R)                          # ravin gele
dl = np.hypot(X - LOUPS['p'][0], Z - LOUPS['p'][1])
H = H + LOUPS['h'] * np.exp(-(dl / LOUPS['r']) ** 2)                               # cote aux loups
dcr = dist_ligne(CREUX)
H = H - 2.8 * (1 - lisse(3, 8, dcr))                                               # chemin creux
dm = np.hypot(X - MARAIS['p'][0], Z - MARAIS['p'][1])
Hm = float(np.median(H[dm < MARAIS['r']])) - 2.5
H = melange(H, Hm, 1 - lisse(MARAIS['r'] - 4, MARAIS['r'] + 10, dm))               # cuvette du marais, en contrebas
pa, pb = pol(PONT['r0'] - 20, PONT['az']), pol(PONT['r1'] + 20, PONT['az'])
dpont = dist_ligne([pa, pb])
dv = np.hypot(X - VILLAGE[0], Z - VILLAGE[1])
H = melange(H, H_VILLAGE, 1 - lisse(55, 85, dv))                                  # replat du village
H = np.where(R < PLATEAU, H_BUTTE, H)                                             # plateau parfaitement plat pour l'enceinte
dch = {t: np.minimum.reduce([dist_ligne(c['pts']) for c in CHEMINS if c['type'] == t]) for t in ('neige', 'glace')}

# masque de foret (lu par le C++ pour planter les arbres) : pas sur les chemins, le village, les sommets, le fond du ravin
foret = lisse(.40, .52, fractal(X, Z, 140, 4, 21)) * lisse(205, 240, R) * lisse(15, 40, D)
foret *= lisse(5, 11, np.minimum(dch['neige'], dch['glace'])) * lisse(75, 100, dv) * lisse(9, 14, dR)
for c in COLLINES: foret *= lisse(22, 40, np.hypot(X - c['p'][0], Z - c['p'][1]))
foret = np.maximum(foret, lisse(5, 8, dcr) * (1 - lisse(14, 20, dcr)) * lisse(15, 40, D))   # grands pins le long du chemin creux
foret *= lisse(MARAIS['r'], MARAIS['r'] + 8, dm) * lisse(8, 14, dpont) * lisse(4, 7, dcr)
plan['n'] = int(z['n'])
os.makedirs(os.path.join(DONNEES, ID), exist_ok=True)
Image.fromarray(np.round(foret * 255).astype(np.uint8)).save(os.path.join(DONNEES, ID, 'foret.png'), optimize=True)
json.dump(plan, open(os.path.join(DONNEES, ID, 'plan.json'), 'w', encoding='utf-8'), ensure_ascii=False, indent=1)

apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0); mid = 1 - abs(k)
    pt = pente(H, pas)
    neige = coul(.86, .84, .80) * mid + coul(.90, .93, .97) * pos + coul(.52, .50, .49) * neg        # ambre / givre / cendre
    C = uni(X, neige)
    C = peindre(C, neige * .9 + .1 * coul(.9, .95, 1.0), .5 * fractal(X, Z, 40, 3, 4))           # neige soufflee
    C = peindre(C, coul(.40, .42, .38) * (1 - neg) + coul(.20, .19, .19) * neg, .55 * foret)      # sous-bois (cendre noire a -7)
    C = peindre(C, coul(.46, .44, .42) * (1 - .4 * neg), lisse(.55, .9, pt))                      # roche des talus
    C = peindre(C, coul(.47, .41, .33) * (1 - pos) + coul(.62, .60, .58) * pos, (R < PLATEAU) * .55)  # terre battue de la cour
    C = peindre(C, coul(.68, .64, .58) * mid + coul(.80, .84, .90) * pos + coul(.33, .29, .27) * neg, 1 - lisse(2.5, 4.5, dch['neige']))  # chemins de neige tassee
    C = peindre(C, coul(.62, .70, .76) * mid + coul(.62, .80, .96) * pos + coul(.38, .37, .37) * neg, 1 - lisse(3.5, 7, dch['glace']))   # glace du ravin
    C = peindre(C, coul(.45, .42, .40), (1 - lisse(55, 70, dv)) * .5)                              # place du village pietinee
    C = peindre(C, coul(.16, .15, .15), neg * .5 * lisse(.62, .78, fractal(X, Z, 55, 3, 17)))     # plaques brulees
    mar = 1 - lisse(MARAIS['r'] - 6, MARAIS['r'] + 4, dm); fl = lisse(.48, .6, fractal(X, Z, 18, 3, 31))
    C = peindre(C, coul(.24, .23, .18) * (1 - neg) + coul(.17, .16, .15) * neg, mar * .9)                                   # tourbe et joncs
    C = peindre(C, coul(.05, .07, .08) * mid + coul(.55, .70, .82) * pos * .6 + coul(.05, .07, .08) * pos * .4 + coul(.13, .12, .11) * neg, mar * fl)  # eau noire mal gelee
    C = peindre(C, coul(.55, .50, .44) * mid + coul(.75, .80, .88) * pos + coul(.30, .28, .27) * neg, (1 - lisse(1.5, 3.5, dcr)) * .6)  # fond du chemin creux
    apercus.append(finir(ID, d, z, lv, H, C, D, pas))
apercu(ID, apercus, sys.argv[1] if len(sys.argv) > 1 else None)
