# Importe les sapins Poly Haven (fir_sapling_medium, CC0) en Nanite et note leurs dimensions
import unreal, os
L=[]
def log(m): L.append(str(m)); open(unreal.Paths.project_saved_dir()+"mz_sapins_ph.txt","w",encoding="utf-8").write("\n".join(L))
SRC=r"C:\MozaPilote-travail\unreal\Pilote12\PolyHaven-sources\modeles\fir_sapling_medium\fir_sapling_medium_1k.gltf"
DEST="/Game/MozaPilote/PolyHaven/Modeles/fir_sapling_medium"
EAL=unreal.EditorAssetLibrary
if not EAL.does_directory_exist(DEST):
    t=unreal.AssetImportTask(); t.filename=SRC; t.destination_path=DEST; t.automated=True; t.save=True; t.replace_existing=True
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t]); log("importe %s" % list(t.imported_object_paths))
for p in EAL.list_assets(DEST, recursive=True):
    a=EAL.load_asset(p)
    if isinstance(a, unreal.StaticMesh):
        ns=a.get_editor_property("nanite_settings"); ns.enabled=True
        # feuillage : de loin, la simplification Nanite amincit les rameaux ; "preserve area" garde leur surface
        if "fir_sapling" in p: ns.set_editor_property("shape_preservation", unreal.NaniteShapePreservation.PRESERVE_AREA)
        a.set_editor_property("nanite_settings", ns); EAL.save_loaded_asset(a)
        b=a.get_bounds(); log("SM %s ext %s orig %s tris %d mats %s" % (p, b.box_extent, b.origin, a.get_num_triangles(0), [str(m.material_interface.get_path_name()) if m.material_interface else None for m in a.static_materials]))
    elif isinstance(a, unreal.MaterialInterface):
        log("MAT %s %s" % (p, a.get_class().get_name()))

# ---- rameaux : materiau masque deux faces (l'alpha des rameaux est une texture a part chez Poly Haven), neige sur le dessus selon MPC_MzNiveau
lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
TX = r"C:\MozaPilote-travail\unreal\Pilote12\PolyHaven-sources\modeles\fir_sapling_medium\textures"
TD = DEST + "/Rameaux"
taches = []
for n in ("twigs_alpha", "twigs_diff", "twigs_nor_gl"):
    if not EAL.does_asset_exist(TD + "/fir_sapling_medium_%s_2k" % n):
        t = unreal.AssetImportTask(); t.filename = TX + "\\fir_sapling_medium_%s_2k.jpg" % n; t.destination_path = TD; t.automated = True; t.save = True; t.replace_existing = True; taches.append(t)
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(taches)
ta = EAL.load_asset(TD + "/fir_sapling_medium_twigs_alpha_2k"); td = EAL.load_asset(TD + "/fir_sapling_medium_twigs_diff_2k"); tn = EAL.load_asset(TD + "/fir_sapling_medium_twigs_nor_gl_2k")
ta.set_editor_property("srgb", False); ta.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_GRAYSCALE)
tn.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP); tn.set_editor_property("srgb", False)
for t in (ta, td, tn): EAL.save_loaded_asset(t)
nom = DEST + "/M_MzSapinRameau"
if EAL.does_asset_exist(nom): m = EAL.load_asset(nom); lib.delete_all_material_expressions(m)
else: m = unreal.AssetToolsHelpers.get_asset_tools().create_asset("M_MzSapinRameau", DEST, unreal.Material, unreal.MaterialFactoryNew())
m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_MASKED); m.set_editor_property("two_sided", True)
m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_TWO_SIDED_FOLIAGE)
m.set_editor_property("opacity_mask_clip_value", 0.33)
sd = lib.create_material_expression(m, unreal.MaterialExpressionTextureSample, -900, -200); sd.texture = td
sa = lib.create_material_expression(m, unreal.MaterialExpressionTextureSample, -900, 200); sa.texture = ta; sa.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_GRAYSCALE)
sn = lib.create_material_expression(m, unreal.MaterialExpressionTextureSample, -900, 500); sn.texture = tn; sn.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
mpc = unreal.load_asset("/Game/MozaPilote/MPC_MzNiveau")
def pm(nm, y):
    e = lib.create_material_expression(m, unreal.MaterialExpressionCollectionParameter, -900, y); e.set_editor_property("parameter_name", nm); e.set_editor_property("collection", mpc); e.set_editor_property("parameter_name", nm); return e
ne = pm("Neige", 800); ce = pm("Cendre", 900); gi = pm("Givre", 1000)
nw = lib.create_material_expression(m, unreal.MaterialExpressionVertexNormalWS, -900, 1100)
c = lib.create_material_expression(m, unreal.MaterialExpressionCustom, -400, 0)
ins = []
for nm in ("C", "N", "Neige", "Cendre", "Givre"):
    e = unreal.CustomInput(); e.set_editor_property("input_name", nm); ins.append(e)
c.set_editor_property("inputs", ins); c.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
c.set_editor_property("code", r"""
float3 c = C * float3(0.62, 0.78, 0.7);                       // vert sombre d'hiver
float up = saturate(N.z * 1.6 - 0.2);
c = lerp(c, float3(0.86, 0.9, 0.96), saturate(up * Neige * 0.85));
c = lerp(c, float3(0.75, 0.85, 1.0), saturate(Givre) * 0.35);
float l = dot(c, float3(0.3, 0.59, 0.11));
c = lerp(c, float3(0.06, 0.05, 0.045) * (0.6 + l), saturate(Cendre) * 0.8);
return c;""")
for a, b in (("C", sd), ("N", nw), ("Neige", ne), ("Cendre", ce), ("Givre", gi)): lib.connect_material_expressions(b, "RGB" if a == "C" else "", c, a)
lib.connect_material_property(c, "", P.MP_BASE_COLOR)
# aiguilles fines : l'alpha moyenne des mips les efface de loin ; on le renforce
ad = lib.create_material_expression(m, unreal.MaterialExpressionCustom, -400, 250)
e1 = unreal.CustomInput(); e1.set_editor_property("input_name", "A"); e2 = unreal.CustomInput(); e2.set_editor_property("input_name", "D")
ad.set_editor_property("inputs", [e1, e2]); ad.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT1)
ad.set_editor_property("code", "return saturate(A * lerp(2.6, 10.0, saturate(D / 6000.0)));   // de loin, les mips moyennent l'alpha : on l'amplifie")
pd = lib.create_material_expression(m, unreal.MaterialExpressionPixelDepth, -900, 350)
lib.connect_material_expressions(sa, "R", ad, "A"); lib.connect_material_expressions(pd, "", ad, "D")
lib.connect_material_property(ad, "", P.MP_OPACITY_MASK)
lib.connect_material_property(sn, "RGB", P.MP_NORMAL)
sub = lib.create_material_expression(m, unreal.MaterialExpressionConstant3Vector, -400, 400); sub.set_editor_property("constant", unreal.LinearColor(0.12, 0.2, 0.08, 1))
lib.connect_material_property(sub, "", P.MP_SUBSURFACE_COLOR)
r = lib.create_material_expression(m, unreal.MaterialExpressionConstant, -400, 500); r.set_editor_property("r", 0.75); lib.connect_material_property(r, "", P.MP_ROUGHNESS)
m.set_editor_property("used_with_nanite", True); m.set_editor_property("used_with_instanced_static_meshes", True)
lib.recompile_material(m); EAL.save_loaded_asset(m); log("M_MzSapinRameau cree")
for p in EAL.list_assets(DEST + "/fir_sapling_medium_1k/StaticMeshes"):
    a = EAL.load_asset(p)
    if not isinstance(a, unreal.StaticMesh): continue
    mats = a.static_materials
    for i, s in enumerate(mats):
        nmi = str(s.material_slot_name)
        if "twigs" in nmi: a.set_material(i, m); log("rameaux -> %s slot %d" % (a.get_name(), i))
        elif "branches" in nmi and EAL.does_asset_exist("/Game/MozaPilote/MI_MzEcorce"): a.set_material(i, EAL.load_asset("/Game/MozaPilote/MI_MzEcorce")); log("ecorce -> %s slot %d" % (a.get_name(), i))
    EAL.save_loaded_asset(a)
