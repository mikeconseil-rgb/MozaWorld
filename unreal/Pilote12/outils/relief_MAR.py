"""Relief propre à Unreal de la Foire de Givrecloche (MAR) : glacier, crevasses, aiguilles, parvis de la cathédrale.
Brume (-7) : le glacier s'affaisse, les crevasses s'ouvrent, la glace recouvre le parvis, seules les aiguilles et le clocher dépassent.
Clarté (+7) : la cathédrale est dégagée dans un cirque à gradins, les aiguilles montent, la glace se taille en terrasses."""
import sys, numpy as np
from PIL import Image
from relief_commun import *
d, z = fiche('MAR'); pas = d['pas_m']; X, Z = grille(z, pas); D = dist_bord(z, X, Z)
cx, cz = z['centre']; R = np.hypot(X - cx, Z - cz)
# axe d'écoulement du glacier : il descend du nord-est (aiguilles) vers le sud-ouest
ax = np.array([-0.78, 0.62]); s = ((X - cx) * ax[0] + (Z - cz) * ax[1]); t = (X - cx) * -ax[1] + (Z - cz) * ax[0]
amont = lisse(-260, 220, -s)  # 0 en bas du glacier, 1 au pied des aiguilles
apercus = []
for lv in NIVEAUX:
    k = lv / 7; pos, neg = max(k, 0), max(-k, 0)
    # langue de glace : pente générale + bourrelets
    H = 18 + 95 * amont ** 1.4 + 14 * (fractal(X, Z, 180, 4, 3) - .5)
    H -= 22 * neg * (1 - amont)                                  # brume : le glacier s'affaisse en aval
    # aiguilles rocheuses au nord-est
    aig = lisse(.62, 1, amont) * fractal(X, Z, 95, 5, 7, crete=True) ** (2.2 - .6 * pos)
    H += aig * (150 + 110 * pos - 60 * neg)
    # crevasses en travers de l'écoulement, sinueuses
    onde = np.abs(np.sin((s + 38 * (fractal(X, Z, 140, 3, 11) - .5) * 4) / 34))
    fente = (1 - lisse(.08, .30 + .14 * neg, onde)) * lisse(.25, .6, bruit(X, Z, 120, 5)) * (1 - lisse(.55, .8, amont))
    H -= fente * (16 + 46 * neg - 9 * pos)
    # séracs et terrasses : la glace se taille en marches côté Clarté
    marche = 7.0; Hq = np.round(H / marche) * marche
    H = melange(H, Hq + 2.2 * lisse(.35, .5, (H / marche) % 1), .85 * pos * (1 - lisse(.7, .9, amont)))
    # parvis et cathédrale au centre
    sol = float(np.interp(0, [-1, 1], [0, 0])) + 30
    cirque = 1 - lisse(45, 150 + 40 * pos, R)
    fond = 30 - 48 * pos + 26 * neg + 4 * np.round(lisse(40, 190, R) * 7) * pos  # gradins du cirque côté Clarté, dôme de glace côté Brume
    H = melange(H, fond, cirque * (0.55 + .45 * abs(k)) if lv else cirque * .55)
    H = melange(H, 30 - 48 * pos + 26 * neg, 1 - lisse(22, 40, R))  # dalle du parvis
    # raccord avec les zones voisines : le sol revient à zéro au bord
    H = H * lisse(0, 95, D)
    H = np.where(D < -3, 0, H)
    # teinte du sol
    gz, gx = np.gradient(H, pas); pente = np.hypot(gx, gz)
    glace = np.array([.62, .80, .93]); neige = np.array([.93, .96, .99]); roc = np.array([.20, .21, .25]); abime = np.array([.03, .10, .22])
    brume = np.array([.60, .64, .60]); dur = np.array([.80, .93, 1.0])
    C = melange(glace, neige, lisse(.15, .0, pente)[..., None] * (.5 + .5 * bruit(X, Z, 30, 2))[..., None])
    C = melange(C, roc, (lisse(.55, 1.1, pente) * lisse(.5, .7, amont))[..., None])
    C = melange(C, abime, np.clip(fente * 1.4, 0, 1)[..., None])
    C = melange(C, neige, (lisse(.8, 1, amont) * lisse(.6, .3, pente))[..., None] * .8)
    C = melange(C, brume * (.75 + .25 * fractal(X, Z, 60, 3, 9))[..., None], .8 * neg)       # brume : glace dépolie, sale, sans contraste
    C = melange(C, dur, .45 * pos * lisse(.3, 0, pente)[..., None])                              # clarté : glace sablée, bleu dur
    C = melange(C, np.array([.16, .42, .22]), ((1 - lisse(18, 26, R)) * .0)[..., None])
    ecrire('MAR', d, z, lv, H, C)
    print(lv, round(float(H.min()), 1), round(float(H.max()), 1))
    apercus.append(ombrage(H, C, pas, az=132 + 180))
Image.fromarray((np.hstack(apercus) * 255).astype(np.uint8)).save(sys.argv[1] if len(sys.argv) > 1 else 'apercu_MAR.png')
