"""Outils communs aux générateurs de relief des zones du pilote Unreal (numpy + Pillow)."""
import json, os, numpy as np
from PIL import Image
ICI = os.path.dirname(os.path.abspath(__file__))
DONNEES = os.path.join(ICI, '..', 'Donnees')
NIVEAUX = [-7, -4, 0, 4, 7]
nom = lambda lv: ('m%d' % -lv) if lv < 0 else ('p%d' % lv)

def fiche(idz):
    d = json.load(open(os.path.join(DONNEES, 'zones.json'), encoding='utf-8'))
    return d, [z for z in d['zones'] if z['id'] == idz][0]

def grille(z, pas):
    n = z['n']; i = np.arange(n)
    return np.meshgrid(z['x0'] + i * pas, z['z0'] + i * pas)  # X (est), Z (sud)

def dist_bord(z, X, Z):
    """Distance (m) au bord du polygone, positive dedans, négative dehors."""
    P = np.array(z['poly']); d = np.full(X.shape, 1e9); dedans = np.zeros(X.shape, bool)
    for a, b in zip(P, np.roll(P, -1, 0)):
        e = b - a; t = np.clip(((X - a[0]) * e[0] + (Z - a[1]) * e[1]) / (e @ e), 0, 1)
        d = np.minimum(d, np.hypot(X - a[0] - t * e[0], Z - a[1] - t * e[1]))
        c = ((a[1] > Z) != (b[1] > Z)) & (X < (b[0] - a[0]) * (Z - a[1]) / (b[1] - a[1] + 1e-12) + a[0])
        dedans ^= c
    return np.where(dedans, d, -d)

def bruit(X, Z, echelle, graine=0):
    """Bruit de valeur lissé, entre 0 et 1, de période `echelle` mètres."""
    u, v = X / echelle, Z / echelle; iu, iv = np.floor(u).astype(int), np.floor(v).astype(int); fu, fv = u - iu, v - iv
    fu, fv = fu * fu * (3 - 2 * fu), fv * fv * (3 - 2 * fv)
    def h(a, b):
        s = np.sin(a * 127.1 + b * 311.7 + graine * 74.7) * 43758.5453
        return s - np.floor(s)
    return (h(iu, iv) * (1 - fu) + h(iu + 1, iv) * fu) * (1 - fv) + (h(iu, iv + 1) * (1 - fu) + h(iu + 1, iv + 1) * fu) * fv

def fractal(X, Z, echelle, octaves=5, graine=0, crete=False):
    s = 0; a = 1; t = 0
    for o in range(octaves):
        b = bruit(X, Z, echelle / 2 ** o, graine + o * 13)
        if crete: b = 1 - np.abs(2 * b - 1)
        s = s + a * b; t += a; a *= 0.5
    return s / t

lisse = lambda a, b, x: (lambda t: t * t * (3 - 2 * t))(np.clip((x - a) / (b - a), 0, 1))
melange = lambda a, b, k: a + (b - a) * k

def ecrire(idz, d, z, lv, H, C):
    lo, hi = d['h_min_m'], d['h_max_m']; base = os.path.join(DONNEES, idz)
    assert H.min() >= lo and H.max() <= hi, (H.min(), H.max())
    Image.fromarray(np.round((H - lo) / (hi - lo) * 65535).astype(np.uint16)).save(os.path.join(base, 'relief_%s.png' % nom(lv)), optimize=True)
    Image.fromarray(np.clip(C * 255, 0, 255).astype(np.uint8)).save(os.path.join(base, 'couleur_%s.png' % nom(lv)), optimize=True)

def ombrage(H, C, pas, az=315, el=35):
    """Aperçu vu de dessus, éclairé, pour contrôle rapide hors Unreal."""
    gz, gx = np.gradient(H, pas); nrm = np.dstack([-gx, -gz, np.ones_like(H)]); nrm /= np.linalg.norm(nrm, axis=2, keepdims=True)
    a, e = np.radians(az), np.radians(el); L = np.array([np.sin(a) * np.cos(e), -np.cos(a) * np.cos(e), np.sin(e)])
    return np.clip(C * (0.35 + 0.9 * np.clip(nrm @ L, 0, 1))[..., None], 0, 1)

# --- aides des générateurs des onze zones (relief_<ID>.py)
def axe(X, Z, cx, cz, ang):
    """Coordonnées locales tournées : s le long de l'axe d'angle `ang` (radians), t en travers."""
    c, s_ = np.cos(ang), np.sin(ang); dx, dz = X - cx, Z - cz
    return dx * c + dz * s_, -dx * s_ + dz * c

def pente(H, pas):
    gz, gx = np.gradient(H, pas); return np.hypot(gx, gz)

def coul(*v): return np.array(v, float)
def peindre(C, c, k):
    """Mélange la couleur c (3,) ou (n,n,3) dans C avec le poids k (n,n)."""
    return melange(C, c, np.clip(k, 0, 1)[..., None])
def uni(X, c): return np.broadcast_to(np.array(c, float), X.shape + (3,)).copy()

def marches(H, h, arete=.25):
    """Quantifie H en gradins de hauteur h, avec une contremarche douce de largeur relative `arete`."""
    q = H / h; f = q - np.floor(q)
    return (np.floor(q) + lisse(1 - arete, 1, f)) * h

def finir(idz, d, z, lv, H, C, D, pas, rampe=55.0):
    """Raccord à 0 au bord (rampe de 55 m), bornes, écriture des PNG ; renvoie l'aperçu ombré."""
    anneau = (D > rampe) & (D < 2.2 * rampe)
    if anneau.any(): H = H - min(max(.8 * float(np.median(H[anneau])), 0), float(H.min()) + 60)   # pas de socle : le sol revient vers 0 avant la rampe
    H = H * lisse(0, rampe, D); H = np.where(D < 0, 0, H)
    H = np.clip(H, d['h_min_m'] + 1, d['h_max_m'] - 1)
    C = np.clip(melange((C @ np.array([.3, .59, .11]))[..., None], C, .85), 0, 1)   # palette naturelle : 15 % moins saturee
    ecrire(idz, d, z, lv, H, C)
    print(idz, lv, 'h', round(float(H.min()), 1), round(float(H.max()), 1), 'teinte', np.round(C.reshape(-1, 3).mean(0), 2))
    return ombrage(H, C, pas)

def apercu(idz, apercus, chemin=None):
    Image.fromarray((np.hstack(apercus) * 255).astype(np.uint8)).save(chemin or os.path.join(ICI, '..', 'apercus', 'relief_%s.png' % idz))
