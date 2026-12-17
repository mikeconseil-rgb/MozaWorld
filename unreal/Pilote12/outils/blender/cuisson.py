# Cuisson des cartes pour Unreal : normales (relief du tissu, de la peau, des cheveux, du cuir) et occlusion ambiante.
#   blender --background --factory-startup --python cuisson.py -- --heros arnaud [--taille 2048] [--ech 48]
# Exporte aussi export/<heros>.fbx (avec les animations) dans la meme session, pour que les UV soient identiques.
# Ecrit export/textures/<heros>_normales.png et <heros>_occlusion.png (UV du maillage exporte par heros.py).
import bpy, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import heros as H

heros = H.arg("--heros", "arnaud"); taille = int(H.arg("--taille", "2048")); ech = int(H.arg("--ech", "64"))
ob, arm, P = H.construire(heros)
dossier = os.path.join(os.path.dirname(os.path.abspath(__file__)), "export", "textures"); os.makedirs(dossier, exist_ok=True)
sc = bpy.context.scene; sc.render.engine = "CYCLES"; sc.cycles.samples = ech
try:
    pr = bpy.context.preferences.addons["cycles"].preferences; pr.compute_device_type = "OPTIX"; pr.get_devices()
    for d in pr.devices: d.use = True
    sc.cycles.device = "GPU"
except Exception as e: print("CUISSON sans GPU :", e)
if not sc.world: sc.world = bpy.data.worlds.new("Monde")
sc.world.light_settings.distance = 0.06   # occlusion : creux du col, entre les doigts, sous les cheveux

def cuire(nom, genre, espace=None):
    img = bpy.data.images.new(f"{heros}_{nom}", taille, taille, alpha=False, float_buffer=False)
    img.colorspace_settings.name = "Non-Color"
    img.generated_color = (0.5, 0.5, 1.0, 1.0) if genre == "NORMAL" else (1, 1, 1, 1)
    for m in ob.data.materials:
        n = m.node_tree.nodes.get("MzCuisson") or m.node_tree.nodes.new("ShaderNodeTexImage"); n.name = "MzCuisson"
        n.image = img; m.node_tree.nodes.active = n
    bpy.ops.object.select_all(action="DESELECT"); ob.select_set(True); bpy.context.view_layer.objects.active = ob
    sc.render.bake.margin = 8
    if genre == "NORMAL":
        sc.render.bake.normal_space = "TANGENT"
        bpy.ops.object.bake(type="NORMAL", normal_space="TANGENT", margin=8)
    else:
        bpy.ops.object.bake(type="AO", margin=8)
    chemin = os.path.join(dossier, f"{heros}_{nom}.png")
    img.filepath_raw = chemin; img.file_format = "PNG"; img.save()
    print("CUISSON", chemin)

cuire("normales", "NORMAL")
cuire("occlusion", "AO")
print("CUISSON_OK", heros)

# export dans la meme session : les UV du FBX sont exactement celles de la cuisson
for m in ob.data.materials:   # le noeud de cuisson ne part pas dans le FBX
    n = m.node_tree.nodes.get("MzCuisson")
    if n: m.node_tree.nodes.remove(n)
import animations; animations.tout(arm, P)
H.exporter(ob, arm, os.path.join(os.path.dirname(os.path.abspath(__file__)), "export", heros + ".fbx"), True)
print("EXPORT_OK", heros)
