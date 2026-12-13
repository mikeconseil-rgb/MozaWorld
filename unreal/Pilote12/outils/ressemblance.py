"""Contrôle de la règle « au plus 5 % de ressemblance entre zones », sur les relief_*.png et couleur_*.png.
Pour chaque zone et chaque niveau : histogramme des couleurs (8 x 8 x 8 cases) et histogramme conjoint hauteur x pente,
pris à l'intérieur du polygone. Ressemblance de deux zones au même niveau = intersection des histogrammes de couleur
x intersection des histogrammes de relief (1 = identiques, 0 = rien en commun). On compare aussi -7 et +7 d'une même zone."""
import itertools, numpy as np
from PIL import Image
from relief_commun import *
d = json.load(open(os.path.join(DONNEES, 'zones.json'), encoding='utf-8')); lo, hi = d['h_min_m'], d['h_max_m']
def signature(idz, lv):
    b = os.path.join(DONNEES, idz); m = np.array(Image.open(os.path.join(b, 'masque.png'))) > 0
    H = np.array(Image.open(os.path.join(b, 'relief_%s.png' % nom(lv)))).astype(float) / 65535 * (hi - lo) + lo
    C = np.array(Image.open(os.path.join(b, 'couleur_%s.png' % nom(lv))).convert('RGB'))[m] // 32
    hc = np.bincount(C[:, 0] * 64 + C[:, 1] * 8 + C[:, 2], minlength=512).astype(float); hc /= hc.sum()
    p = pente(H, d['pas_m'])[m]; h = H[m]
    hr = np.histogram2d(np.clip(h, -64, 200), np.clip(p, 0, 2), bins=(16, 8), range=((-64, 200), (0, 2)))[0].ravel(); hr /= hr.sum()
    return hc, hr
ids = [z['id'] for z in d['zones']]
S = {(i, lv): signature(i, lv) for i in ids for lv in NIVEAUX}
sim = lambda a, b: float(np.minimum(a[0], b[0]).sum() * np.minimum(a[1], b[1]).sum())
pire = []
for lv in NIVEAUX:
    v = sorted(((sim(S[a, lv], S[b, lv]), a, b) for a, b in itertools.combinations(ids, 2)), reverse=True)
    pire += [(x, a, b, lv) for x, a, b in v]
    print('niveau %+d : paire la plus proche %s/%s %.1f %%, moyenne %.1f %%' % (lv, v[0][1], v[0][2], 100 * v[0][0], 100 * np.mean([x for x, _, _ in v])))
pire.sort(reverse=True)
print('au-dessus de 5 % :', [('%s/%s %+d %.1f%%' % (a, b, lv, 100 * x)) for x, a, b, lv in pire if x > .05] or 'aucune paire')
print('écart -7/+7 (ressemblance d\'une zone avec elle-même) :', ', '.join('%s %.1f%%' % (i, 100 * sim(S[i, -7], S[i, 7])) for i in ids))
