"""Réexport des corps avec les mains remplacées par les gants de tenues.py."""
import os, sys
sys.path.insert(0, os.path.dirname(__file__))
import heros

for nom in ("Origine", "Arnaud"):
    ob, arm, p = heros.construire(nom.lower(), mains_separees=True)
    heros.exporter(ob, arm, os.path.join(sys.argv[-1], "Corps" + nom + ".fbx"), False)
    print("CORPS", nom, len(ob.data.vertices))
