"""MozaPilote : importe les heros faits dans Blender (outils/blender, 17 dec. 2026). A lancer dans l'editeur :
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/mz_heros.py" -unattended -AllowCommandletRendering
- /Game/MozaPilote/Heros/<heros>/ : maillage a squelette, squelette, 8 animations (repos, marche, course, saut_elan, saut_air,
  saut_reception, visee, joie), les cartes cuites dans Blender (normales, occlusion) et une instance par materiau.
- M_MzHeros (tissu, cheveux, yeux, cuir) et M_MzHerosPeau (peau ou la lumiere passe un peu) : couleur, rugosite, speculaire,
  carte de normales, occlusion, contour de lumiere. Couleurs reprises des rendus Blender."""
import unreal, os
EAL = unreal.EditorAssetLibrary
ICI = os.path.dirname(os.path.abspath(__file__))
EXPORT = os.path.normpath(os.path.join(ICI, "..", "..", "outils", "blender", "export"))
journal = []
L = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty; OUTILS = unreal.AssetToolsHelpers.get_asset_tools()

# couleurs des materiaux Blender (meme nom) : (r, g, b, rugosite, emissif)
COULEURS = {
    "Peau": (0.78, 0.50, 0.36, 0.5, 0), "Joue": (0.80, 0.49, 0.385, 0.5, 0), "BlancOeil": (0.92, 0.91, 0.88, 0.15, 0),
    "Pupille": (0.01, 0.01, 0.01, 0.1, 0), "Bouche": (0.30, 0.06, 0.06, 0.6, 0), "Levre": (0.70, 0.36, 0.32, 0.45, 0),
    "Ongle": (0.85, 0.62, 0.55, 0.25, 0),
    "CheveuxChatain": (0.16, 0.085, 0.04, 0.45, 0), "CheveuxChatainClair": (0.22, 0.12, 0.055, 0.42, 0), "CheveuxChatainFonce": (0.08, 0.04, 0.02, 0.6, 0),
    "IrisBrun": (0.32, 0.16, 0.05, 0.1, 0),
    "ChemiseGrise": (0.34, 0.35, 0.37, 0.8, 0), "PantalonNoir": (0.025, 0.025, 0.028, 0.75, 0),
    "ChaussureNoire": (0.03, 0.02, 0.015, 0.35, 0), "Semelle": (0.07, 0.06, 0.055, 0.8, 0), "BoutonNacre": (0.75, 0.74, 0.70, 0.25, 0),
    "BretelleNoire": (0.02, 0.02, 0.02, 0.6, 0), "BretelleBlanche": (0.85, 0.85, 0.82, 0.6, 0),
    "FusilRouge": (0.75, 0.08, 0.05, 0.3, 0), "FusilMetal": (0.7, 0.7, 0.72, 0.25, 0), "FusilLueur": (0.1, 0.8, 1.0, 0.3, 6.0),
    "CheveuxBruns": (0.10, 0.06, 0.035, 0.5, 0), "CheveuxBrunsClair": (0.14, 0.085, 0.05, 0.45, 0), "CheveuxBrunsFonce": (0.05, 0.03, 0.018, 0.6, 0),
    "IrisSombre": (0.14, 0.08, 0.035, 0.1, 0),
    "CombinaisonRouge": (0.50, 0.018, 0.012, 0.6, 0), "BotteBrune": (0.17, 0.08, 0.035, 0.4, 0), "EcharpeJaune": (0.92, 0.55, 0.06, 0.75, 0),
    "BoutonOr": (0.9, 0.65, 0.2, 0.25, 0), "CeintureJaune": (0.9, 0.62, 0.06, 0.4, 0), "BoucleOr": (0.9, 0.7, 0.3, 0.2, 0),
}
PEAU = {"Peau", "Joue", "Levre", "Ongle"}
# speculaire : yeux brillants, cuir et fusil lustres, tissu mat
SPEC = {"BlancOeil": 0.6, "IrisBrun": 0.25, "IrisSombre": 0.25, "Pupille": 1.0, "FusilRouge": 0.7, "ChaussureNoire": 0.6, "BotteBrune": 0.55}

def importer(heros):
    dest = "/Game/MozaPilote/Heros/" + heros
    if EAL.does_directory_exist(dest): EAL.delete_directory(dest)
    t = unreal.AssetImportTask()
    t.filename = os.path.join(EXPORT, heros.lower() + ".fbx"); t.destination_path = dest
    t.automated = True; t.replace_existing = True; t.save = True
    o = unreal.FbxImportUI()
    o.import_mesh = True; o.import_as_skeletal = True; o.import_animations = True; o.import_materials = True; o.import_textures = False
    o.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
    # normales et tangentes de Blender : la carte de normales cuite dans Blender se lit dans la meme base
    o.skeletal_mesh_import_data.set_editor_property("normal_import_method", unreal.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS_AND_TANGENTS)
    o.anim_sequence_import_data.set_editor_property("animation_length", unreal.FBXAnimationLengthImportType.FBXALIT_EXPORTED_TIME)
    t.options = o
    OUTILS.import_asset_tasks([t])
    noms = EAL.list_assets(dest, recursive=True)
    journal.append(heros + " : " + ", ".join(n.split("/")[-1].split(".")[0] for n in noms))
    return dest, noms

def importer_texture(fichier, dest, nom, normale):
    t = unreal.AssetImportTask(); t.filename = fichier; t.destination_path = dest; t.destination_name = nom
    t.automated = True; t.replace_existing = True; t.save = False
    OUTILS.import_asset_tasks([t])
    tx = EAL.load_asset(dest + "/" + nom)
    tx.set_editor_property("srgb", False)
    tx.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP if normale else unreal.TextureCompressionSettings.TC_MASKS)
    if normale: tx.set_editor_property("flip_green_channel", True)   # Blender : vert vers le haut ; Unreal : vert vers le bas
    EAL.save_asset(tx.get_path_name())
    return tx

def materiau_heros(nom, peau, normales, occlusion):
    chemin = "/Game/MozaPilote/" + nom
    if EAL.does_asset_exist(chemin): m = EAL.load_asset(chemin); L.delete_all_material_expressions(m)
    else: m = OUTILS.create_asset(nom, "/Game/MozaPilote", unreal.Material, unreal.MaterialFactoryNew())
    m.set_editor_property("used_with_skeletal_mesh", True)
    def ex(cls, x, y, **pr):
        e = L.create_material_expression(m, cls, x, y)
        for k, v in pr.items(): e.set_editor_property(k, v)
        return e
    def scal(n, dv, x, y): return ex(unreal.MaterialExpressionScalarParameter, x, y, parameter_name=n, default_value=dv)
    co = ex(unreal.MaterialExpressionVectorParameter, -900, 0, parameter_name="Couleur", default_value=unreal.LinearColor(0.5, 0.5, 0.5, 1))
    tn = ex(unreal.MaterialExpressionTextureSampleParameter2D, -900, 400, parameter_name="Normales", texture=normales, sampler_type=unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
    to = ex(unreal.MaterialExpressionTextureSampleParameter2D, -900, 150, parameter_name="Occlusion", texture=occlusion, sampler_type=unreal.MaterialSamplerType.SAMPLERTYPE_MASKS)
    # couleur assombrie dans les creux : l'occlusion cuite se lit aussi en plein soleil
    fo = scal("ForceOcclusion", 0.55, -900, 300)
    lo = ex(unreal.MaterialExpressionLinearInterpolate, -600, 150, const_a=1.0); L.connect_material_expressions(to, "R", lo, "B"); L.connect_material_expressions(fo, "", lo, "Alpha")
    bc = ex(unreal.MaterialExpressionMultiply, -400, 50); L.connect_material_expressions(co, "", bc, "A"); L.connect_material_expressions(lo, "", bc, "B")
    # force des normales reglable
    n0 = ex(unreal.MaterialExpressionConstant3Vector, -700, 550, constant=unreal.LinearColor(0, 0, 1, 1))
    fn = scal("ForceNormales", 1.0, -700, 650)
    ln = ex(unreal.MaterialExpressionLinearInterpolate, -450, 450)
    L.connect_material_expressions(n0, "", ln, "A"); L.connect_material_expressions(tn, "RGB", ln, "B"); L.connect_material_expressions(fn, "", ln, "Alpha")
    ru = scal("Rugosite", 0.6, -400, 250); sp = scal("Speculaire", 0.5, -400, 320)
    # emission (fusil) et contour de lumiere qui detache le heros du fond, comme M_MzTeinte
    em = scal("Emissif", 0.0, -700, -200); me = ex(unreal.MaterialExpressionMultiply, -450, -200)
    L.connect_material_expressions(co, "", me, "A"); L.connect_material_expressions(em, "", me, "B")
    ct = scal("Contour", 0.3, -700, -350); fr = ex(unreal.MaterialExpressionFresnel, -700, -450, exponent=3.5)
    m2 = ex(unreal.MaterialExpressionMultiply, -500, -400); L.connect_material_expressions(fr, "", m2, "A"); L.connect_material_expressions(ct, "", m2, "B")
    m3 = ex(unreal.MaterialExpressionMultiply, -350, -350); L.connect_material_expressions(co, "", m3, "A"); L.connect_material_expressions(m2, "", m3, "B")
    ad = ex(unreal.MaterialExpressionAdd, -200, -250); L.connect_material_expressions(me, "", ad, "A"); L.connect_material_expressions(m3, "", ad, "B")
    L.connect_material_property(bc, "", P.MP_BASE_COLOR); L.connect_material_property(ad, "", P.MP_EMISSIVE_COLOR)
    L.connect_material_property(ru, "", P.MP_ROUGHNESS); L.connect_material_property(sp, "", P.MP_SPECULAR)
    L.connect_material_property(ln, "", P.MP_NORMAL); L.connect_material_property(lo, "", P.MP_AMBIENT_OCCLUSION)
    if peau:   # la lumiere passe un peu sous la peau : oreilles, nez et doigts plus chauds a contre-jour
        m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_SUBSURFACE)
        sc = ex(unreal.MaterialExpressionConstant3Vector, -400, 700, constant=unreal.LinearColor(0.85, 0.22, 0.12, 1))
        op = ex(unreal.MaterialExpressionConstant, -400, 800, r=0.45)
        L.connect_material_property(sc, "", P.MP_SUBSURFACE_COLOR); L.connect_material_property(op, "", P.MP_OPACITY)
    L.recompile_material(m); EAL.save_asset(chemin)
    journal.append(nom + " pret")
    return m

def cartes(dest):
    heros = dest.split("/")[-1].lower(); tex = os.path.join(EXPORT, "textures")
    return (importer_texture(os.path.join(tex, heros + "_normales.png"), dest, "T_" + heros + "_Normales", True),
            importer_texture(os.path.join(tex, heros + "_occlusion.png"), dest, "T_" + heros + "_Occlusion", False))

def habiller(dest, noms, tn, to, bases):
    for n in noms:
        a = EAL.load_asset(n)
        if not isinstance(a, unreal.SkeletalMesh): continue
        neufs = []
        for sm in a.get_editor_property("materials"):
            nom = str(sm.get_editor_property("material_slot_name"))
            c = COULEURS.get(nom, (0.5, 0.5, 0.5, 0.6, 0))
            chemin = dest + "/MI_" + nom
            if EAL.does_asset_exist(chemin): mi = EAL.load_asset(chemin)
            else: mi = OUTILS.create_asset("MI_" + nom, dest, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
            L.set_material_instance_parent(mi, bases[nom in PEAU])
            L.set_material_instance_vector_parameter_value(mi, "Couleur", unreal.LinearColor(c[0], c[1], c[2], 1))
            L.set_material_instance_scalar_parameter_value(mi, "Rugosite", ({"BlancOeil": 0.15, "Pupille": 0.08}.get(nom, 0.35) if nom in ("BlancOeil", "IrisBrun", "IrisSombre", "Pupille") else c[3]))
            L.set_material_instance_scalar_parameter_value(mi, "Speculaire", SPEC.get(nom, 0.5 if nom.startswith("Cheveux") else 0.35))
            L.set_material_instance_scalar_parameter_value(mi, "Emissif", c[4])
            L.set_material_instance_scalar_parameter_value(mi, "Contour", 0.3 if not c[4] else 0.0)
            L.set_material_instance_texture_parameter_value(mi, "Normales", tn)
            L.set_material_instance_texture_parameter_value(mi, "Occlusion", to)
            EAL.save_asset(mi.get_path_name())
            sm.set_editor_property("material_interface", mi); neufs.append(sm)
            journal.append("  " + nom + " -> MI_" + nom)
        a.set_editor_property("materials", neufs)
        EAL.save_asset(a.get_path_name())
    # les materiaux importes du FBX ne servent plus
    for n in EAL.list_assets(dest, recursive=True):
        a = EAL.load_asset(n)
        if isinstance(a, unreal.MaterialInterface) and not n.split("/")[-1].startswith("MI_"): EAL.delete_asset(n)

# les deux heros d'abord, puis les deux materiaux parents une seule fois : reconstruire un parent
# apres coup fait perdre leurs reglages aux instances deja faites
lots = []
for h in ("Arnaud", "Origine"):
    d, n = importer(h); lots.append((d, n) + cartes(d))
bases = {False: materiau_heros("M_MzHeros", False, lots[0][2], lots[0][3]), True: materiau_heros("M_MzHerosPeau", True, lots[0][2], lots[0][3])}
for d, n, tn, to in lots: habiller(d, n, tn, to, bases)
for l in journal: unreal.log("MZHEROS " + l)
