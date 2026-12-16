# Rais de lumiere des vitraux de Givrecloche : M_MzRai, additif, sans eclairage, deux faces.
# Couleur = couleur de sommet ; force = MPC Givre (0 a 0, 1 a +7) ; lueur rouge sourde par MPC Braise (-7).
# UV.x en travers du rai, UV.y le long (0 au vitrail, 1 au sol). Poussiere qui scintille avec le temps.
import unreal
EAL = unreal.EditorAssetLibrary; lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
tools = unreal.AssetToolsHelpers.get_asset_tools()
mpc = EAL.load_asset("/Game/MozaPilote/MPC_MzNiveau")
nom = "/Game/MozaPilote/M_MzRai"
if EAL.does_asset_exist(nom): m = EAL.load_asset(nom); lib.delete_all_material_expressions(m)
else: m = tools.create_asset("M_MzRai", "/Game/MozaPilote", unreal.Material, unreal.MaterialFactoryNew())
m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_ADDITIVE)
m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
m.set_editor_property("two_sided", True)
def par(nm, y):
    e = lib.create_material_expression(m, unreal.MaterialExpressionCollectionParameter, -1000, y)
    e.set_editor_property("parameter_name", nm); e.set_editor_property("collection", mpc); e.set_editor_property("parameter_name", nm); return e
uv = lib.create_material_expression(m, unreal.MaterialExpressionTextureCoordinate, -1000, -200)
vc = lib.create_material_expression(m, unreal.MaterialExpressionVertexColor, -1000, -100)
wp = lib.create_material_expression(m, unreal.MaterialExpressionWorldPosition, -1000, 0)
tm = lib.create_material_expression(m, unreal.MaterialExpressionTime, -1000, 100)
gi = par("Givre", 200); br = par("Braise", 300)
c = lib.create_material_expression(m, unreal.MaterialExpressionCustom, -500, 0)
L = []
for nm in ("UV", "VC", "WP", "T", "Givre", "Braise"):
    e = unreal.CustomInput(); e.set_editor_property("input_name", nm); L.append(e)
c.set_editor_property("inputs", L); c.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
c.set_editor_property("code", r"""
float tr = sin(saturate(UV.x) * 3.14159); tr = tr * tr;
float lo = saturate(UV.y * 6.0) * pow(saturate(1.0 - UV.y), 0.6);
float3 p = WP * 0.004;
float bande = 0.75 + 0.25 * sin(UV.x * 23.0 + sin(UV.y * 5.0) * 2.0);
float pous = frac(sin(dot(floor(WP * 0.06), float3(12.9898, 78.233, 37.719))) * 43758.5453);
pous = step(0.985, pous) * (0.5 + 0.5 * sin(T * 2.0 + pous * 60.0)) * 6.0;
float f = tr * lo * (bande + pous);
float g = pow(saturate(Givre), 1.4);
return f * (VC.rgb * g * 0.8 + float3(1.0, 0.12, 0.04) * saturate(Braise) * 0.12);
""")
for k, b in (("UV", uv), ("VC", vc), ("WP", wp), ("T", tm), ("Givre", gi), ("Braise", br)): lib.connect_material_expressions(b, "", c, k)
lib.connect_material_property(c, "", P.MP_EMISSIVE_COLOR)
lib.recompile_material(m); EAL.save_loaded_asset(m)
open(unreal.Paths.project_saved_dir() + "mz_rais.txt", "w").write("M_MzRai cree")
