"""MozaPilote : importe les heros faits dans Blender (outils/blender, 17 dec. 2026). A lancer dans l'editeur :
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/mz_heros.py" -unattended
- /Game/MozaPilote/Heros/<heros>/ : maillage a squelette, squelette, 8 animations (repos, marche, course, saut_elan, saut_air,
  saut_reception, visee, joie), et une instance de M_MzTeinte par materiau (couleur et rugosite reprises des rendus Blender)."""
import unreal, os
EAL = unreal.EditorAssetLibrary
ICI = os.path.dirname(os.path.abspath(__file__))
EXPORT = os.path.normpath(os.path.join(ICI, "..", "..", "outils", "blender", "export"))
TEINTE = "/Game/MozaPilote/M_MzTeinte"
journal = []

# couleurs des materiaux Blender (meme nom), pour M_MzTeinte : (r, g, b, rugosite, emissif)
COULEURS = {
    "Peau": (0.78, 0.50, 0.36, 0.5, 0), "Joue": (0.85, 0.47, 0.42, 0.5, 0), "BlancOeil": (0.92, 0.91, 0.88, 0.15, 0),
    "Pupille": (0.01, 0.01, 0.01, 0.1, 0), "Bouche": (0.30, 0.06, 0.06, 0.6, 0), "Levre": (0.70, 0.36, 0.32, 0.45, 0),
    "CheveuxChatain": (0.16, 0.085, 0.04, 0.45, 0), "IrisBrun": (0.20, 0.10, 0.04, 0.1, 0),
    "ChemiseGrise": (0.34, 0.35, 0.37, 0.8, 0), "PantalonNoir": (0.025, 0.025, 0.028, 0.75, 0),
    "ChaussureNoire": (0.03, 0.02, 0.015, 0.35, 0), "Semelle": (0.07, 0.06, 0.055, 0.8, 0), "BoutonNacre": (0.75, 0.74, 0.70, 0.25, 0),
    "BretelleNoire": (0.02, 0.02, 0.02, 0.6, 0), "BretelleBlanche": (0.85, 0.85, 0.82, 0.6, 0),
    "FusilRouge": (0.75, 0.08, 0.05, 0.3, 0), "FusilMetal": (0.7, 0.7, 0.72, 0.25, 0), "FusilLueur": (0.1, 0.8, 1.0, 0.3, 6.0),
    "CheveuxBruns": (0.10, 0.06, 0.035, 0.5, 0), "IrisSombre": (0.07, 0.045, 0.025, 0.1, 0),
    "CombinaisonRouge": (0.50, 0.018, 0.012, 0.6, 0), "BotteBrune": (0.17, 0.08, 0.035, 0.4, 0),
    "BoutonOr": (0.9, 0.65, 0.2, 0.25, 0), "CeintureJaune": (0.9, 0.62, 0.06, 0.4, 0), "BoucleOr": (0.9, 0.7, 0.3, 0.2, 0),
}

def importer(heros):
    dest = "/Game/MozaPilote/Heros/" + heros
    if EAL.does_directory_exist(dest): EAL.delete_directory(dest)
    t = unreal.AssetImportTask()
    t.filename = os.path.join(EXPORT, heros.lower() + ".fbx"); t.destination_path = dest
    t.automated = True; t.replace_existing = True; t.save = True
    o = unreal.FbxImportUI()
    o.import_mesh = True; o.import_as_skeletal = True; o.import_animations = True; o.import_materials = True; o.import_textures = False
    o.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
    o.anim_sequence_import_data.set_editor_property("animation_length", unreal.FBXAnimationLengthImportType.FBXALIT_EXPORTED_TIME)
    t.options = o
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
    noms = EAL.list_assets(dest, recursive=True)
    journal.append(heros + " : " + ", ".join(n.split("/")[-1].split(".")[0] for n in noms))
    return dest, noms

def habiller(dest, noms):
    base = EAL.load_asset(TEINTE)
    if not base.get_editor_property("used_with_skeletal_mesh"):   # sinon le jeu remplace la teinte par le materiau gris par defaut
        base.set_editor_property("used_with_skeletal_mesh", True)
        unreal.MaterialEditingLibrary.recompile_material(base); EAL.save_asset(TEINTE)
    for n in noms:
        a = EAL.load_asset(n)
        if not isinstance(a, unreal.SkeletalMesh): continue
        mats = a.get_editor_property("materials")
        neufs = []
        for sm in mats:
            nom = str(sm.get_editor_property("material_slot_name"))
            c = COULEURS.get(nom, (0.5, 0.5, 0.5, 0.6, 0))
            chemin = dest + "/MI_" + nom
            if EAL.does_asset_exist(chemin): mi = EAL.load_asset(chemin)
            else: mi = unreal.AssetToolsHelpers.get_asset_tools().create_asset("MI_" + nom, dest, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
            L = unreal.MaterialEditingLibrary
            L.set_material_instance_parent(mi, base)
            L.set_material_instance_vector_parameter_value(mi, "Couleur", unreal.LinearColor(c[0], c[1], c[2], 1))
            L.set_material_instance_scalar_parameter_value(mi, "Rugosite", c[3])
            L.set_material_instance_scalar_parameter_value(mi, "Emissif", c[4])
            L.set_material_instance_scalar_parameter_value(mi, "Contour", 0.3 if not c[4] else 0.0)
            EAL.save_asset(mi.get_path_name())
            sm.set_editor_property("material_interface", mi); neufs.append(sm)
            journal.append("  " + nom + " -> MI_" + nom)
        a.set_editor_property("materials", neufs)
        EAL.save_asset(a.get_path_name())
    # les materiaux importes du FBX ne servent plus
    for n in EAL.list_assets(dest, recursive=True):
        a = EAL.load_asset(n)
        if isinstance(a, unreal.MaterialInterface) and not n.split("/")[-1].startswith("MI_"): EAL.delete_asset(n)

for h in ("Arnaud", "Origine"):
    d, n = importer(h); habiller(d, n)
for l in journal: unreal.log("MZHEROS " + l)
