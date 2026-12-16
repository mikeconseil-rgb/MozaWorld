# Les materiaux importes du glTF (parent Interchange du moteur) n'ont pas les usages Nanite / instances :
# on les remplace par M_MzPHModele (couleur, normale, ARM + neige du niveau) et une instance par modele.
import unreal
EAL = unreal.EditorAssetLibrary; lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
tools = unreal.AssetToolsHelpers.get_asset_tools()
L = []
def log(m): L.append(str(m)); open(unreal.Paths.project_saved_dir() + "mz_ph_mat.txt", "w", encoding="utf-8").write("\n".join(L))
BASE = "/Game/MozaPilote/PolyHaven/Modeles"
nom = "/Game/MozaPilote/M_MzPHModele"
if EAL.does_asset_exist(nom): m = EAL.load_asset(nom); lib.delete_all_material_expressions(m)
else: m = tools.create_asset("M_MzPHModele", "/Game/MozaPilote", unreal.Material, unreal.MaterialFactoryNew())
m.set_editor_property("two_sided", True)
def tp(nm, x, y, normal=False):
    e = lib.create_material_expression(m, unreal.MaterialExpressionTextureSampleParameter2D, x, y); e.set_editor_property("parameter_name", nm)
    if normal: e.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL); e.texture = unreal.load_asset("/Engine/EngineMaterials/DefaultNormal")
    else: e.texture = unreal.load_asset("/Engine/EngineResources/WhiteSquareTexture")
    if nm == "ARM":
        e.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
        e.texture = unreal.load_asset("/Game/MozaPilote/PolyHaven/Modeles/boulder_01/boulder_01/Textures/boulder_01_rough")
    return e
c = tp("Couleur", -900, -200); n = tp("Normale", -900, 200, True); a = tp("ARM", -900, 500)
mpc = unreal.load_asset("/Game/MozaPilote/MPC_MzNiveau")
cps = {}
for i, nm in enumerate(("Neige", "Cendre", "Givre")):
    e = lib.create_material_expression(m, unreal.MaterialExpressionCollectionParameter, -900, 800 + i * 100)
    e.set_editor_property("parameter_name", nm); e.set_editor_property("collection", mpc); e.set_editor_property("parameter_name", nm); cps[nm] = e
nw = lib.create_material_expression(m, unreal.MaterialExpressionVertexNormalWS, -900, 1150)
cu = lib.create_material_expression(m, unreal.MaterialExpressionCustom, -400, 0)
ins = []
for nm in ("C", "N", "Neige", "Cendre", "Givre"):
    e = unreal.CustomInput(); e.set_editor_property("input_name", nm); ins.append(e)
cu.set_editor_property("inputs", ins); cu.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
cu.set_editor_property("code", r"""
float3 c = C; float up = saturate(N.z * 2.0 - 0.9);
c = lerp(c, float3(0.86, 0.9, 0.96), saturate(up * Neige * 1.2));
c = lerp(c, float3(0.78, 0.86, 0.98), saturate(Givre) * 0.25);
float l = dot(c, float3(0.3, 0.59, 0.11));
c = lerp(c, float3(0.05, 0.045, 0.04) * (0.6 + l), saturate(Cendre) * 0.8);
return c;""")
for k, b in (("C", c), ("N", nw), ("Neige", cps["Neige"]), ("Cendre", cps["Cendre"]), ("Givre", cps["Givre"])): lib.connect_material_expressions(b, "RGB" if k == "C" else "", cu, k)
lib.connect_material_property(cu, "", P.MP_BASE_COLOR)
lib.connect_material_property(n, "RGB", P.MP_NORMAL)
lib.connect_material_property(a, "R", P.MP_AMBIENT_OCCLUSION); lib.connect_material_property(a, "G", P.MP_ROUGHNESS); lib.connect_material_property(a, "B", P.MP_METALLIC)
m.set_editor_property("used_with_nanite", True); m.set_editor_property("used_with_instanced_static_meshes", True)
lib.recompile_material(m); EAL.save_loaded_asset(m); log("M_MzPHModele cree")
verre = unreal.load_asset("/Game/MozaPilote/M_MzLanterne")
if verre:
    verre.set_editor_property("used_with_nanite", True); verre.set_editor_property("used_with_instanced_static_meshes", True)
    lib.recompile_material(verre); EAL.save_loaded_asset(verre)
for p in EAL.list_assets(BASE, recursive=True):
    sm = EAL.load_asset(p)
    if not isinstance(sm, unreal.StaticMesh) or "fir_sapling" in p: continue
    for i, s in enumerate(sm.static_materials):
        mi = s.material_interface
        if not mi or (mi.get_path_name().startswith("/Game/MozaPilote/MI_MzPH_") and "MzLanterne" not in mi.get_name()): continue
        if ("glass" in mi.get_name() or "MzLanterne" in mi.get_name()) and verre: sm.set_material(i, verre); log("verre %s" % sm.get_name()); continue
        dest = "/Game/MozaPilote/MI_MzPH_" + mi.get_name()
        if EAL.does_asset_exist(dest): inst = EAL.load_asset(dest)
        else: inst = tools.create_asset("MI_MzPH_" + mi.get_name(), "/Game/MozaPilote", unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
        inst.set_editor_property("parent", m)
        for tv in (mi.get_editor_property("texture_parameter_values") if isinstance(mi, unreal.MaterialInstance) else []):
            t = tv.get_editor_property("parameter_value"); tn = t.get_name() if t else ""
            cible = "Couleur" if "_diff" in tn else "Normale" if "_nor" in tn else "ARM" if ("_arm" in tn or "_rough" in tn) else None
            if cible: lib.set_material_instance_texture_parameter_value(inst, cible, t)
        EAL.save_loaded_asset(inst); sm.set_material(i, inst); log("%s slot %d -> %s" % (sm.get_name(), i, dest))
    EAL.save_loaded_asset(sm)
if EAL.does_asset_exist("/Game/MozaPilote/MI_MzPH_M_MzLanterne"): EAL.delete_asset("/Game/MozaPilote/MI_MzPH_M_MzLanterne")
