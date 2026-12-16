# Neige qui tombe (et cendres/braises a -7) : M_MzFlocons, materiau de particules sans Niagara.
# Chaque flocon est un quad degenere (4 sommets au meme point) ; le WPO le fait tomber, l'enroule autour de la camera
# dans un cube de 40 m (flocons fixes dans le monde quand on marche) et l'ouvre face a la camera.
# UV0 = coin du quad, UV1.x = graine. MPC_MzNiveau : Chute (part des flocons visibles), Cendre, Braise, Givre.
import unreal
EAL = unreal.EditorAssetLibrary; lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
tools = unreal.AssetToolsHelpers.get_asset_tools()
L = []
def log(m): L.append(str(m)); open(unreal.Paths.project_saved_dir() + "mz_flocons.txt", "w", encoding="utf-8").write("\n".join(L))
mpc = EAL.load_asset("/Game/MozaPilote/MPC_MzNiveau")
sc = list(mpc.get_editor_property("scalar_parameters")); deja = [str(p.get_editor_property("parameter_name")) for p in sc]
if "Chute" not in deja:
    p = unreal.CollectionScalarParameter(); p.set_editor_property("parameter_name", "Chute"); p.set_editor_property("default_value", 0.5); sc.append(p)
    mpc.set_editor_property("scalar_parameters", sc); EAL.save_loaded_asset(mpc); log("Chute ajoute")
nom = "/Game/MozaPilote/M_MzFlocons"
if EAL.does_asset_exist(nom): m = EAL.load_asset(nom); lib.delete_all_material_expressions(m)
else: m = tools.create_asset("M_MzFlocons", "/Game/MozaPilote", unreal.Material, unreal.MaterialFactoryNew())
m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
m.set_editor_property("two_sided", True)
def mp(nm, y):
    e = lib.create_material_expression(m, unreal.MaterialExpressionCollectionParameter, -1000, y)
    e.set_editor_property("parameter_name", nm); e.set_editor_property("collection", mpc); e.set_editor_property("parameter_name", nm); return e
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
ch = mp("Chute", 200); ce = mp("Cendre", 300); br = mp("Braise", 400); gi = mp("Givre", 500)
wpo = cust(-500, -200, ["Q", "UV", "G", "Cam", "T", "Chute", "Cendre"], r"""
const float S = 4000.0; float g = G.x;
float sp = lerp(60.0, 150.0, frac(g * 13.7)) * lerp(1.0, 0.45, Cendre);     // la cendre flotte plus lentement
float3 f = Q + float3(sin(T * 0.55 + g * 40.0) * 70.0 + T * 25.0, cos(T * 0.45 + g * 23.0) * 70.0, -T * sp);
float3 w = Cam + (frac((f - Cam) / S) - 0.5) * S;
float2 tc = Cam.xy - w.xy; tc = tc / max(length(tc), 1.0);
float3 r = float3(-tc.y, tc.x, 0.0);
float sz = lerp(0.9, 2.4, frac(g * 7.31)) * (g < Chute ? 1.0 : 0.0) * lerp(1.0, 1.4, Cendre);
w += (UV.x * 2.0 - 1.0) * r * sz + (UV.y * 2.0 - 1.0) * float3(0, 0, 1) * sz;
return w - Q;""")
for k, b in (("Q", wp), ("UV", uv0), ("G", uv1), ("Cam", cam), ("T", tm), ("Chute", ch), ("Cendre", ce)): lib.connect_material_expressions(b, "", wpo, k)
lib.connect_material_property(wpo, "", P.MP_WORLD_POSITION_OFFSET)
col = cust(-500, 200, ["UV", "G", "Cendre", "Braise", "Givre"], r"""
float g = G.x; float3 c = float3(0.85, 0.9, 1.0) * lerp(0.9, 1.6, Givre);
c = lerp(c, float3(0.09, 0.085, 0.08), saturate(Cendre));
if (frac(g * 31.7) < 0.18 * Braise) c = float3(9.0, 2.6, 0.5);              // braises incandescentes parmi les cendres
return c;""")
for k, b in (("UV", uv0), ("G", uv1), ("Cendre", ce), ("Braise", br), ("Givre", gi)): lib.connect_material_expressions(b, "", col, k)
lib.connect_material_property(col, "", P.MP_EMISSIVE_COLOR)
op = cust(-500, 450, ["UV"], "float d = length(UV * 2.0 - 1.0); return saturate((1.0 - d) * 2.2) * 0.9;", unreal.CustomMaterialOutputType.CMOT_FLOAT1)
lib.connect_material_expressions(uv0, "", op, "UV")
lib.connect_material_property(op, "", P.MP_OPACITY)
lib.recompile_material(m); EAL.save_loaded_asset(m); log("M_MzFlocons cree")
