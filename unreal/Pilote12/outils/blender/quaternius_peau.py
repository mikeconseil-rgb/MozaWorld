# Repeint le visage du corps Quaternius pour Arnaud : plus de barbe ni d'ombre de rasage, peau un peu plus claire et rose.
#   python quaternius_peau.py <T_Superhero_Male_Dark.png> <sortie.png>
# Zones en pixels sur la texture 2048 (ilot du visage en haut a gauche).
import sys
import numpy as np
from PIL import Image, ImageFilter

src, out = sys.argv[1], sys.argv[2]
im = np.asarray(Image.open(src).convert("RGB")).astype(np.float32) / 255.0
H, W, _ = im.shape
yy, xx = np.mgrid[0:H, 0:W].astype(np.float32)

def ellipse(cx, cy, rx, ry, flou):
    d = np.sqrt(((xx - cx) / rx) ** 2 + ((yy - cy) / ry) ** 2)
    return np.clip((1.0 - d) / flou, 0, 1)

joue = im[310:360, 150:230].reshape(-1, 3).mean(0)           # couleur de la joue, sans barbe
barbe = np.maximum(ellipse(380, 600, 340, 150, 0.35), ellipse(380, 690, 260, 90, 0.4))
levres = ellipse(380, 545, 85, 30, 0.5)
masque = np.clip(barbe - levres * 1.2, 0, 1)[..., None]
lum = im.mean(2, keepdims=True); lj = joue.mean()
cible = joue[None, None, :] * np.clip(lum / lj, 0.85, 1.15) ** 0.35
res = im * (1 - masque * 0.9) + cible * masque * 0.9
res = res * np.array([1.04, 1.0, 0.97], dtype=np.float32) + 0.015   # peau d'enfant, un peu plus claire et rose
Image.fromarray((np.clip(res, 0, 1) * 255).astype(np.uint8)).save(out)
print("PEAU_OK", out)
