# Fumee des cheminees : M_MzFumee (bouffees en quads degeneres, comme M_MzFlocons). UV0 = coin, UV1.x = graine.
# Chaque bouffee monte en boucle (10 s), grossit, derive avec le vent et s'efface. Plus noire a -7 (MPC Cendre).
import unreal
EAL = unreal.EditorAssetLibrary; lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
tools = unreal.AssetToolsHelpers.get_asset_tools()
mpc = EAL.load_asset("/Game/MozaPilote/MPC_MzNiveau")
nom = "/Game/MozaPilote/M_MzFumee"
if EAL.does_asset_exist(nom): m = EAL.load_asset(nom); lib.delete_all_material_expressions(m)
else: m = tools.create_asset("M_MzFumee", "/Game/MozaPilote", unreal.Material, unreal.MaterialFactoryNew())
m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
m.set_editor_property("two_sided", True)
m.set_editor_property("translucency_lighting_mode", unreal.TranslucencyLightingMode.TLM_VOLUMETRIC_NON_DIRECTIONAL)
def cust(x, y, ins, code, out=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
    c = lib.create_material_expression(m, unreal.MaterialExpressionCustom, x, y); L2 = []
    for nm in ins:
        e = unreal.CustomInput(); e.set_editor_property("input_name", nm); L2.append(e)
    c.set_editor_property("inputs", L2); c.set_editor_property("output_type", out); c.set_editor_property("code", code); return c
wp = lib.create_material_expression(m, unreal.MaterialExpressionWorldPosition, -1000, -300)
wp.set_editor_property("world_position_shader_offset", unreal.WorldPositionIncludedOffsets.WPT_EXCLUDE_ALL_SHADER_OFFSETS)
uv0 = lib.create_material_expression(m, unreal.MaterialExpressionTextureCoordinate, -1000, -200)
uv1 = lib.create_material_expression(m, unreal.MaterialExpressionTextureCoordinate, -1000, -100); uv1.set_editor_property("coordinate_index", 1)
cam = lib.create_material_expression(m, unreal.MaterialExpressionCameraPositionWS, -1000, 0)
tm = lib.create_material_expression(m, unreal.MaterialExpressionTime, -1000, 100)
ce = lib.create_material_expression(m, unreal.MaterialExpressionCollectionParameter, -1000, 200)
ce.set_editor_property("parameter_name", "Cendre"); ce.set_editor_property("collection", mpc); ce.set_editor_property("parameter_name", "Cendre")
AGE = "float a = frac(T * 0.1 + G.x * 7.0);"
wpo = cust(-500, -200, ["Q", "UV", "G", "Cam", "T"], AGE + r"""
float3 w = Q + float3(a * a * 700.0 + sin(G.x * 50.0) * 40.0, a * 180.0 + cos(G.x * 31.0) * 40.0, a * 900.0);
float2 tc = Cam.xy - w.xy; tc = tc / max(length(tc), 1.0); float3 r = float3(-tc.y, tc.x, 0.0);
float sz = lerp(35.0, 260.0, sqrt(a));
float an = G.x * 20.0 + a * 1.5; float2 c = float2(UV.x * 2 - 1, UV.y * 2 - 1); c = float2(c.x * cos(an) - c.y * sin(an), c.x * sin(an) + c.y * cos(an));
w += c.x * r * sz + c.y * float3(0, 0, 1) * sz;
return w - Q;""")
for k, b in (("Q", wp), ("UV", uv0), ("G", uv1), ("Cam", cam), ("T", tm)): lib.connect_material_expressions(b, "", wpo, k)
lib.connect_material_property(wpo, "", P.MP_WORLD_POSITION_OFFSET)
col = cust(-500, 200, ["Cendre"], "return lerp(float3(0.62, 0.62, 0.64), float3(0.07, 0.065, 0.06), saturate(Cendre));")
lib.connect_material_expressions(ce, "", col, "Cendre")
lib.connect_material_property(col, "", P.MP_BASE_COLOR)
op = cust(-500, 450, ["UV", "G", "T", "Cendre"], AGE + r"""
float2 c = UV * 2 - 1; float d = length(c);
float bord = saturate(1.0 - d); bord *= bord * (0.75 + 0.25 * sin(c.x * 7.0 + G.x * 9.0) * sin(c.y * 6.0 + a * 4.0));
return bord * saturate(a * 8.0) * (1.0 - a) * lerp(0.5, 0.7, Cendre);""", unreal.CustomMaterialOutputType.CMOT_FLOAT1)
for k, b in (("UV", uv0), ("G", uv1), ("T", tm), ("Cendre", ce)): lib.connect_material_expressions(b, "", op, k)
lib.connect_material_property(op, "", P.MP_OPACITY)
lib.recompile_material(m); EAL.save_loaded_asset(m)
open(unreal.Paths.project_saved_dir() + "mz_fumee.txt", "w").write("M_MzFumee cree")
