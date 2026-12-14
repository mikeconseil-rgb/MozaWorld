"""MozaPilote : materiau M_MzCouleur de Saint-David-de-Falardeau (bois, bardeaux, coniferes, village) : couleur par sommet,
assombrie en cendre par le parametre Cendre (Oubli, -7) et givree sur les faces tournees vers le ciel par Givre (Memoire, +7).
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/mz_materiau_CIT.py" -AllowCommandletRendering"""
import unreal

DEST = "/Game/MozaPilote"; NOM = "M_MzCouleur"
lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
chemin = DEST + "/" + NOM
if unreal.EditorAssetLibrary.does_asset_exist(chemin):
    unreal.EditorAssetLibrary.delete_asset(chemin)
m = unreal.AssetToolsHelpers.get_asset_tools().create_asset(NOM, DEST, unreal.Material, unreal.MaterialFactoryNew())
vc = lib.create_material_expression(m, unreal.MaterialExpressionVertexColor, -1000, 0)
n = lib.create_material_expression(m, unreal.MaterialExpressionVertexNormalWS, -1000, 200)
wp = lib.create_material_expression(m, unreal.MaterialExpressionWorldPosition, -1000, 300)
cust = lib.create_material_expression(m, unreal.MaterialExpressionCustom, -500, 0)
entrees = []
for nm in ("VC", "N", "WP", "Cendre", "Givre"):
    e = unreal.CustomInput(); e.set_editor_property("input_name", nm); entrees.append(e)
cust.set_editor_property("inputs", entrees)
cust.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
cust.set_editor_property("code", r"""
float3 c = VC.rgb;
float2 p = WP.xy * 0.013;                                   // grain : variation douce de la teinte (m -> cm * 0.013)
float g = frac(sin(dot(floor(p * 7.0), float2(12.9898, 78.233))) * 43758.5453);
c *= 0.88 + 0.24 * g;
float l = dot(c, float3(0.3, 0.59, 0.11));
c = lerp(c, float3(0.07, 0.062, 0.058) * (0.5 + 1.5 * l) + float3(0.02, 0.004, 0.0), saturate(Cendre));   // cendre, charbon
float up = saturate(N.z * 1.6 - 0.25);
c = lerp(c, float3(0.80, 0.88, 0.98), saturate(Givre) * (0.25 + 0.65 * up));                                // givre bleute
return c;
""")
lib.connect_material_expressions(vc, "", cust, "VC"); lib.connect_material_expressions(n, "", cust, "N"); lib.connect_material_expressions(wp, "", cust, "WP")
for i, (nm, dv) in enumerate((("Cendre", 0.0), ("Givre", 0.0))):
    sp = lib.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -1000, 450 + i * 120)
    sp.set_editor_property("parameter_name", nm); sp.set_editor_property("default_value", dv)
    lib.connect_material_expressions(sp, "", cust, nm)
lib.connect_material_property(cust, "", P.MP_BASE_COLOR)
r = lib.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -500, 300)
r.set_editor_property("parameter_name", "Rugosite"); r.set_editor_property("default_value", 0.85)
lib.connect_material_property(r, "", P.MP_ROUGHNESS)
m.set_editor_property("two_sided", True)
lib.recompile_material(m)
unreal.EditorAssetLibrary.save_asset(chemin)
unreal.log("MozaPilote : materiau %s cree" % NOM)
