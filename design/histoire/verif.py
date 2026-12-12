#!/usr/bin/env python3
"""Contrôle du format des dossiers d'histoire (design/histoire/<ID>.json). Usage : verif.py [ID ...]"""
import json, sys, os, glob, re
D = os.path.dirname(os.path.abspath(__file__))
NIV = ["-7", "-4", "0", "4", "7"]
def verif(chemin):
    err = []
    try:
        z = json.load(open(chemin, encoding="utf-8"))
    except Exception as e:
        return ["JSON illisible : %s" % e]
    def L(val, mn, mx, nom):
        if not isinstance(val, str): err.append("%s : texte manquant" % nom); return
        n = len(val)
        if n < mn or n > mx: err.append("%s : %d caractères (attendu %d à %d)" % (nom, n, mn, mx))
    def mots(val, mx, nom):
        if not isinstance(val, str) or not val.strip(): err.append("%s : manquant" % nom); return
        if len(val.split()) > mx: err.append("%s : plus de %d mots" % (nom, mx))
    for k in ("id", "nom"):
        if not z.get(k): err.append("%s manquant" % k)
    if z.get("id") and os.path.basename(chemin) != z["id"] + ".json": err.append("id différent du nom de fichier")
    if z.get("conteur") not in ("A", "B", "C", "D"): err.append("conteur : A, B, C ou D")
    L(z.get("accroche"), 80, 170, "accroche")
    h = z.get("histoire") or []
    if len(h) != 5: err.append("histoire : %d chapitres (attendu 5)" % len(h))
    for i, c in enumerate(h):
        mots(c.get("t"), 5, "histoire[%d].t" % i); L(c.get("txt"), 450, 900, "histoire[%d].txt" % i)
    s = z.get("secret") or {}
    L(s.get("question"), 60, 200, "secret.question"); L(s.get("reponse"), 150, 450, "secret.reponse")
    lx = z.get("lieux") or []
    if not 5 <= len(lx) <= 6: err.append("lieux : %d (attendu 5 ou 6)" % len(lx))
    idl = set()
    for i, l in enumerate(lx):
        n = "lieux[%d]" % i
        if not re.fullmatch(r"[a-z0-9_]+", l.get("id") or ""): err.append(n + ".id : minuscules sans accent")
        idl.add(l.get("id"))
        if not l.get("nom"): err.append(n + ".nom manquant")
        L(l.get("relief"), 80, 300, n + ".relief"); L(l.get("pourquoi"), 80, 300, n + ".pourquoi")
        L(l.get("moins"), 60, 250, n + ".moins"); L(l.get("plus"), 60, 250, n + ".plus")
        d = l.get("denivele_m")
        if not isinstance(d, (int, float)) or not 0 <= d <= 200: err.append(n + ".denivele_m : nombre de 0 à 200")
    dn = [l.get("denivele_m") for l in lx if isinstance(l.get("denivele_m"), (int, float))]
    if dn and max(dn) - min(dn) < 50: err.append("relief : moins de 50 m entre le lieu le plus bas et le plus haut")
    ps = z.get("personnages") or []
    if not 4 <= len(ps) <= 5: err.append("personnages : %d (attendu 4 ou 5)" % len(ps))
    idp = set()
    for i, p in enumerate(ps):
        n = "personnages[%d]" % i
        if not re.fullmatch(r"[a-z0-9_]+", p.get("id") or ""): err.append(n + ".id : minuscules sans accent")
        idp.add(p.get("id"))
        if not p.get("nom"): err.append(n + ".nom manquant")
        L(p.get("role"), 15, 90, n + ".role")
        for k in ("veut", "cache", "moins", "plus"): L(p.get(k), 40, 200, n + "." + k)
        if p.get("lieu") not in idl: err.append(n + ".lieu : lieu inconnu « %s »" % p.get("lieu"))
    L(z.get("contraste"), 60, 220, "contraste")
    nv = z.get("niveaux") or {}
    if sorted(nv) != sorted(NIV): err.append("niveaux : clés attendues %s" % NIV)
    for k in NIV:
        v = nv.get(k) or {}; n = "niveaux[%s]" % k
        mots(v.get("titre"), 4, n + ".titre"); L(v.get("arrive"), 150, 400, n + ".arrive")
        L(v.get("decor"), 200, 450, n + ".decor"); L(v.get("rencontres"), 80, 300, n + ".rencontres"); L(v.get("son"), 40, 180, n + ".son")
    po = z.get("possession") or {}
    for k in ("epreuve", "moins", "plus"): L(po.get(k), 100, 350, "possession." + k)
    dn = z.get("don") or {}
    if dn.get("genre") not in ("ressource", "pouvoir", "créature"): err.append("don.genre : ressource, pouvoir ou créature")
    for k in ("moins", "plus"):
        if not (dn.get(k) or {}).get("nom"): err.append("don.%s.nom manquant" % k)
        L((dn.get(k) or {}).get("effet"), 40, 200, "don.%s.effet" % k)
    qs = z.get("quetes") or []
    if len(qs) != 3: err.append("quetes : %d (attendu 3)" % len(qs))
    for i, q in enumerate(qs):
        n = "quetes[%d]" % i
        mots(q.get("t"), 4, n + ".t")
        if q.get("palier") not in ("0", "moins", "plus"): err.append(n + ".palier : 0, moins ou plus")
        if q.get("donneur") not in idp: err.append(n + ".donneur : personnage inconnu « %s »" % q.get("donneur"))
        L(q.get("resume"), 150, 400, n + ".resume")
        for k in ("choix_moins", "prix_moins", "choix_plus", "prix_plus"): L(q.get(k), 30, 160, n + "." + k)
    tout = json.dumps(z, ensure_ascii=False)
    for mot in ("combat de cartes", "sol noirci"):
        if mot in tout.lower(): err.append("mot interdit : « %s »" % mot)
    return err
ids = sys.argv[1:]
fichiers = [os.path.join(D, i + ".json") for i in ids] if ids else sorted(glob.glob(os.path.join(D, "*.json")))
total = 0
for f in fichiers:
    if not os.path.exists(f): print("%s : fichier absent" % os.path.basename(f)); total += 1; continue
    e = verif(f); total += len(e)
    print("%s : %s" % (os.path.basename(f), "bon" if not e else "%d erreur(s)" % len(e)))
    for x in e: print("   - " + x)
print("Total : %d fichier(s), %d erreur(s)" % (len(fichiers), total))
sys.exit(1 if total else 0)
