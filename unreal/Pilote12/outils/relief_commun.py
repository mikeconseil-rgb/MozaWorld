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
