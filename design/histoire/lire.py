#!/usr/bin/env python3
"""Met un dossier d'histoire en page pour la lecture. Usage : lire.py [ID ...] -> design/histoire/lecture/<ID>.md"""
import json, sys, os, glob
D = os.path.dirname(os.path.abspath(__file__))
CONTEURS = {"A": "le Chroniqueur amer", "B": "l'Explorateur marchand", "C": "le Maître du jeu sournois", "D": "le lecteur de l'étrange"}
TITRES = {"-7": "Niveau −7", "-4": "Niveau −4", "0": "Niveau 0", "4": "Niveau +4", "7": "Niveau +7"}
def page(z, src):
    pm, pp = src.get("pole_moins", "−"), src.get("pole_plus", "+")
    o = ["# " + z["nom"], "", "*%s. Pôles : %s (−7) et %s (+7). Conteur %s, %s.*" % (src.get("sur", ""), pm, pp, z["conteur"], CONTEURS[z["conteur"]]), "", "> " + z["accroche"], "", "## L'histoire", ""]
    for i, c in enumerate(z["histoire"], 1): o += ["### %d. %s" % (i, c["t"]), "", c["txt"], ""]
    o += ["## Le secret", "", "**%s**" % z["secret"]["question"], "", z["secret"]["reponse"], "", "## Les personnages", ""]
    lieux = {l["id"]: l["nom"] for l in z["lieux"]}
    for p in z["personnages"]:
        o += ["### %s" % p["nom"], "", "%s Où : %s." % (p["role"].rstrip(".") + ".", lieux.get(p["lieu"], p["lieu"])), "",
              "- **Veut** : " + p["veut"], "- **Cache** : " + p["cache"], "- **Vers %s** : %s" % (pm, p["moins"]), "- **Vers %s** : %s" % (pp, p["plus"]), ""]
    o += ["## Les lieux et le relief", ""]
    for l in z["lieux"]:
        o += ["### %s (%d m)" % (l["nom"], l["denivele_m"]), "", l["relief"], "", l["pourquoi"], "", "- **Vers %s** : %s" % (pm, l["moins"]), "- **Vers %s** : %s" % (pp, l["plus"]), ""]
    o += ["## De −7 à +7", "", "*" + z["contraste"] + "*", ""]
    for k in ("-7", "-4", "0", "4", "7"):
        n = z["niveaux"][k]
        o += ["### %s : %s" % (TITRES[k], n["titre"]), "", n["arrive"], "", "- **Ce qu'on voit** : " + n["decor"], "- **Qui on rencontre** : " + n["rencontres"], "- **Ce qu'on entend** : " + n["son"], ""]
    po, dn = z["possession"], z["don"]
    o += ["## Prendre possession de la zone", "", po["epreuve"], "", "- **Vers %s** : %s" % (pm, po["moins"]), "- **Vers %s** : %s" % (pp, po["plus"]), "",
          "## Ce que la zone donne (%s)" % dn["genre"], "", "- **%s, %s** : %s" % (pm, dn["moins"]["nom"], dn["moins"]["effet"]), "- **%s, %s** : %s" % (pp, dn["plus"]["nom"], dn["plus"]["effet"]), "", "## Trois quêtes en germe", ""]
    noms = {p["id"]: p["nom"] for p in z["personnages"]}
    ou = {"0": "au niveau 0", "moins": "du côté " + pm, "plus": "du côté " + pp}
    for q in z["quetes"]:
        o += ["### %s" % q["t"], "", "*Donnée par %s, %s.*" % (noms[q["donneur"]], ou[q["palier"]]), "", q["resume"], "",
              "- **Vers %s** : %s Prix : %s" % (pm, q["choix_moins"], q["prix_moins"]), "- **Vers %s** : %s Prix : %s" % (pp, q["choix_plus"], q["prix_plus"]), ""]
    return "\n".join(o)
src = json.load(open(os.path.join(D, "sources", "existant-pilote12.json"), encoding="utf-8"))
ids = sys.argv[1:] or [os.path.basename(f)[:-5] for f in sorted(glob.glob(os.path.join(D, "*.json")))]
os.makedirs(os.path.join(D, "lecture"), exist_ok=True)
for i in ids:
    z = json.load(open(os.path.join(D, i + ".json"), encoding="utf-8"))
    open(os.path.join(D, "lecture", i + ".md"), "w", encoding="utf-8").write(page(z, src.get(i, {})))
    print("lecture/%s.md" % i)
