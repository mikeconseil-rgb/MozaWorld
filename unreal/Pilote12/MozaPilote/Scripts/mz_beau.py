"""MozaPilote : passe « beau » (16 dec.). Importe les textures et modeles Poly Haven (CC0) deposes dans
unreal/Pilote12/PolyHaven-sources/, cree la collection de parametres MPC_MzNiveau (Neige, Cendre, Givre, Braise),
le materiau triplanaire texture M_MzTex et ses instances (rondins, bardeaux, muraille, roche, ecorce).
Ensuite : Scripts/mz_sapins_ph.py (sapins) puis Scripts/mz_ph_mat.py (materiaux des modeles).
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/mz_beau.py"
"""
import os
import unreal

SRC = os.path.normpath(os.path.join(unreal.Paths.project_dir(), "..", "PolyHaven-sources"))
DEST = "/Game/MozaPilote"; PH = DEST + "/PolyHaven"
lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
EAL = unreal.EditorAssetLibrary
tools = unreal.AssetToolsHelpers.get_asset_tools()
journal = []
def log(s):
    journal.append(str(s)); unreal.log("MZBEAU " + str(s))

# ---------------------------------------------------------------- textures
TEX = ["wood_trunk_wall", "roof_planks", "castle_wall_varriation", "castle_brick_07", "snow_03", "rock_wall_08", "pine_bark", "large_sandstone_blocks_01"]
taches = []
for a in TEX:
    for suf in ("_Diffuse", "_nor_gl", "_arm"):
        f = os.path.join(SRC, a + suf + ".jpg")
        if not os.path.exists(f):
            log("manque " + f); continue
        t = unreal.AssetImportTask(); t.filename = f; t.destination_path = PH; t.automated = True; t.replace_existing = True; t.save = True
        taches.append(t)
# modeles (glTF 2K)
MOD = ["tree_stump_01", "dead_tree_trunk", "boulder_01", "wooden_lantern_01"]
for a in MOD:
    f = os.path.join(SRC, "modeles", a, a + ".gltf")
    if not os.path.exists(f):
        log("manque " + f); continue
    t = unreal.AssetImportTask(); t.filename = f; t.destination_path = PH + "/Modeles/" + a; t.automated = True; t.replace_existing = True; t.save = True
    taches.append(t)
taches = [t for t in taches if not (os.path.basename(t.filename).endswith('.jpg') and EAL.does_asset_exist(PH + '/' + os.path.splitext(os.path.basename(t.filename))[0])) and not (t.filename.endswith('.gltf') and EAL.does_directory_exist(t.destination_path))]
tools.import_asset_tasks(taches)
for t in taches:
    log("importe %s -> %s" % (os.path.basename(t.filename), list(t.imported_object_paths)[:4]))

def tex(nom):
    c = PH + "/" + nom
    o = EAL.load_asset(c) if EAL.does_asset_exist(c) else None
    if o is None:
        log("texture absente " + c)
    return o

for a in TEX:
    n = tex(a + "_nor_gl")
    if n:
        n.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
        n.set_editor_property("srgb", False); EAL.save_loaded_asset(n)
    r = tex(a + "_arm")
    if r:
        r.set_editor_property("srgb", False); r.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_MASKS); EAL.save_loaded_asset(r)

# Nanite sur les modeles importes
for a in MOD:
    for d in EAL.list_assets(PH + "/Modeles/" + a, recursive=True):
        o = EAL.load_asset(d)
        if isinstance(o, unreal.StaticMesh):
            ns = o.get_editor_property("nanite_settings"); ns.enabled = True; o.set_editor_property("nanite_settings", ns)
            EAL.save_loaded_asset(o); log("nanite %s tris %d" % (d, o.get_num_triangles(0)))

# ---------------------------------------------------------------- collection de parametres (le niveau de la zone)
MPC = DEST + "/MPC_MzNiveau"
if not EAL.does_asset_exist(MPC):
    tools.create_asset("MPC_MzNiveau", DEST, unreal.MaterialParameterCollection, unreal.MaterialParameterCollectionFactoryNew())
mpc = EAL.load_asset(MPC)
# on n'ajoute que les parametres manquants : recreer la liste changerait leurs identifiants et casserait les materiaux
sc = list(mpc.get_editor_property("scalar_parameters")); deja = [str(p.get_editor_property("parameter_name")) for p in sc]
for nm, dv in (("Neige", 0.6), ("Cendre", 0.0), ("Givre", 0.0), ("Braise", 0.0), ("Chute", 0.5)):
    if nm in deja: continue
    p = unreal.CollectionScalarParameter(); p.set_editor_property("parameter_name", nm); p.set_editor_property("default_value", dv); sc.append(p)
mpc.set_editor_property("scalar_parameters", sc)
EAL.save_loaded_asset(mpc)

def nouveau(nom):
    c = DEST + "/" + nom
    if EAL.does_asset_exist(c):
        EAL.delete_asset(c)
    return tools.create_asset(nom, DEST, unreal.Material, unreal.MaterialFactoryNew())

def param_mpc(m, nom, x, y):
    e = lib.create_material_expression(m, unreal.MaterialExpressionCollectionParameter, x, y)
    e.set_editor_property("parameter_name", nom); e.set_editor_property("collection", mpc); e.set_editor_property("parameter_name", nom)
    return e

def custom(m, x, y, entrees, code, sortie=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
    c = lib.create_material_expression(m, unreal.MaterialExpressionCustom, x, y)
    L = []
    for nm in entrees:
        e = unreal.CustomInput(); e.set_editor_property("input_name", nm); L.append(e)
    c.set_editor_property("inputs", L); c.set_editor_property("output_type", sortie); c.set_editor_property("code", code)
    return c

# ---------------------------------------------------------------- M_MzTex : triplanaire monde, teinte par sommet, neige/cendre/givre
HLSL_COUL = r"""
float3 n = normalize(N); float3 w = pow(abs(n), 4.0); w /= (w.x + w.y + w.z);
float3 p = WP * (Echelle / 100.0);
float3 cx = Dif.Sample(DifSampler, p.yz).rgb, cy = Dif.Sample(DifSampler, p.xz).rgb, cz = Dif.Sample(DifSampler, p.xy).rgb;
float3 c = cx * w.x + cy * w.y + cz * w.z;
float3 t = VC.rgb; float lt = max(dot(t, float3(0.3, 0.59, 0.11)), 0.02);
c *= lerp(float3(1, 1, 1), t / lt * 0.5 + 0.5, Teinte) * lerp(1.0, saturate(lt * 2.2), Sombre) * Gain;
float l = dot(c, float3(0.3, 0.59, 0.11));
c = lerp(c, float3(0.05, 0.045, 0.042) * (0.6 + 1.2 * l), saturate(Cendre) * 0.85);
float up = saturate(n.z * 2.2 - 1.1);
float bruit = Dif.Sample(DifSampler, p.xy * 0.37).g;
float ne = saturate(up * (Neige * 1.4) + (bruit - 0.5) * 0.6 * up);
c = lerp(c, float3(0.86, 0.9, 0.96), saturate(ne * Accroche));
c = lerp(c, float3(0.78, 0.86, 0.98), saturate(Givre) * (0.2 + 0.5 * up));
return c;
"""
HLSL_NORM = r"""
float3 n = normalize(N); float3 w = pow(abs(n), 4.0); w /= (w.x + w.y + w.z);
float3 p = WP * (Echelle / 100.0);
float3 tx = Nor.Sample(NorSampler, p.yz).rgb * 2 - 1, ty = Nor.Sample(NorSampler, p.xz).rgb * 2 - 1, tz = Nor.Sample(NorSampler, p.xy).rgb * 2 - 1;
float3 nx = float3(tx.xy + n.yz, abs(tx.z) * n.x), ny = float3(ty.xy + n.xz, abs(ty.z) * n.y), nz = float3(tz.xy + n.xy, abs(tz.z) * n.z);
float3 r = normalize(nx.zxy * w.x + ny.xzy * w.y + nz.xyz * w.z);
r = normalize(lerp(n, r, 0.7));
return normalize(lerp(r, n, saturate(n.z * 2.2 - 1.1) * saturate(Neige * 1.4) * 0.8));
"""
m = nouveau("M_MzTex")
m.set_editor_property("used_with_nanite", True); m.set_editor_property("used_with_instanced_static_meshes", True)
m.set_editor_property("tangent_space_normal", False)
dif = lib.create_material_expression(m, unreal.MaterialExpressionTextureObjectParameter, -1400, -200); dif.set_editor_property("parameter_name", "Diffuse")
nor = lib.create_material_expression(m, unreal.MaterialExpressionTextureObjectParameter, -1400, 200); nor.set_editor_property("parameter_name", "Normale")
if tex("rock_wall_08_Diffuse"): dif.set_editor_property("texture", tex("rock_wall_08_Diffuse"))
if tex("rock_wall_08_nor_gl"):
    nor.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL); nor.set_editor_property("texture", tex("rock_wall_08_nor_gl"))
n = lib.create_material_expression(m, unreal.MaterialExpressionVertexNormalWS, -1400, 500)
wp = lib.create_material_expression(m, unreal.MaterialExpressionWorldPosition, -1400, 600)
vc = lib.create_material_expression(m, unreal.MaterialExpressionVertexColor, -1400, 700)
sp = {}
for i, (nm, dv) in enumerate((("Echelle", 0.5), ("Teinte", 0.35), ("Sombre", 0.4), ("Accroche", 1.0), ("Rugosite", 0.8), ("Gain", 1.0))):
    e = lib.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -1400, 850 + i * 90)
    e.set_editor_property("parameter_name", nm); e.set_editor_property("default_value", dv); sp[nm] = e
mp = {nm: param_mpc(m, nm, -1100, 1300 + i * 90) for i, nm in enumerate(("Neige", "Cendre", "Givre"))}
cc = custom(m, -600, -100, ["Dif", "N", "WP", "VC", "Echelle", "Teinte", "Sombre", "Accroche", "Neige", "Cendre", "Givre", "Gain"], HLSL_COUL)
for a, b in (("Dif", dif), ("N", n), ("WP", wp), ("VC", vc)):
    lib.connect_material_expressions(b, "", cc, a)
for a in ("Echelle", "Teinte", "Sombre", "Accroche", "Gain"):
    lib.connect_material_expressions(sp[a], "", cc, a)
for a in ("Neige", "Cendre", "Givre"):
    lib.connect_material_expressions(mp[a], "", cc, a)
cn = custom(m, -600, 300, ["Nor", "N", "WP", "Echelle", "Neige"], HLSL_NORM)
for a, b in (("Nor", nor), ("N", n), ("WP", wp), ("Echelle", sp["Echelle"]), ("Neige", mp["Neige"])):
    lib.connect_material_expressions(b, "", cn, a)
lib.connect_material_property(cc, "", P.MP_BASE_COLOR)
lib.connect_material_property(cn, "", P.MP_NORMAL)
lib.connect_material_property(sp["Rugosite"], "", P.MP_ROUGHNESS)
lib.recompile_material(m); EAL.save_asset(DEST + "/M_MzTex"); log("M_MzTex cree")

def instance(nom, a, echelle, teinte, sombre, accroche=1.0, rug=0.8, gain=1.0):
    c = DEST + "/" + nom
    if EAL.does_asset_exist(c):
        EAL.delete_asset(c)
    mi = tools.create_asset(nom, DEST, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    lib.set_material_instance_parent(mi, m)
    if tex(a + "_Diffuse"): lib.set_material_instance_texture_parameter_value(mi, "Diffuse", tex(a + "_Diffuse"))
    if tex(a + "_nor_gl"): lib.set_material_instance_texture_parameter_value(mi, "Normale", tex(a + "_nor_gl"))
    for k, v in (("Echelle", echelle), ("Teinte", teinte), ("Sombre", sombre), ("Accroche", accroche), ("Rugosite", rug), ("Gain", gain)):
        lib.set_material_instance_scalar_parameter_value(mi, k, v)
    EAL.save_asset(c); log("instance " + nom)

instance("MI_MzRondins", "wood_trunk_wall", 0.55, 0.1, 0.0, 0.8, 0.75, 2.6)
instance("MI_MzBardeaux", "roof_planks", 0.45, 0.1, 0.0, 1.3, 0.85, 1.7)
instance("MI_MzMuraille", "castle_wall_varriation", 0.28, 0.2, 0.25, 1.0, 0.85)
instance("MI_MzBrique", "castle_brick_07", 0.4, 0.2, 0.3, 1.0, 0.85)
instance("MI_MzRoche", "rock_wall_08", 0.18, 0.3, 0.3, 1.2, 0.9)
instance("MI_MzEcorce", "pine_bark", 0.7, 0.0, 0.0, 0.6, 0.9)
instance("MI_MzNeige", "snow_03", 0.25, 0.0, 0.0, 0.0, 0.6)
instance("MI_MzGothique", "large_sandstone_blocks_01", 0.3, 0.0, 0.15, 1.0, 0.85, 1.35)

open(os.path.join(unreal.Paths.project_saved_dir(), "mz_beau.txt"), "w").write("\n".join(journal))
