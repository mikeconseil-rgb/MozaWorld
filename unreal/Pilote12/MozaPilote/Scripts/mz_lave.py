"""MozaPilote : materiaux du parcours de lave et du heros (16 dec. 2026). A lancer une fois dans l'editeur.
- M_MzTeinte : couleur unie reglee par le jeu (parametre Couleur), lueur = Couleur x Emissif. Plateformes, heros, feux, lettres du ciel.
- M_MzLave   : lave sans eclairage, animee. UV0 = (u, v) en metres le long du lac ; UV1 = position par rapport au centre du
               tourbillon, en rayons (moins de 1 : bras en spirale qui tournent ; au-dela : croutes sombres et fissures claires)."""
import unreal
EAL = unreal.EditorAssetLibrary; lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
tools = unreal.AssetToolsHelpers.get_asset_tools(); DEST = "/Game/MozaPilote"

def neuf(nom):
    chemin = DEST + "/" + nom
    if EAL.does_asset_exist(chemin):
        m = EAL.load_asset(chemin); lib.delete_all_material_expressions(m); return m
    return tools.create_asset(nom, DEST, unreal.Material, unreal.MaterialFactoryNew())

# ---- M_MzTeinte ----
m = neuf("M_MzTeinte")
m.set_editor_property("used_with_instanced_static_meshes", True)   # lettres du ciel et etincelles (instances) : sinon noires en jeu
co = lib.create_material_expression(m, unreal.MaterialExpressionVectorParameter, -700, 0)
co.set_editor_property("parameter_name", "Couleur"); co.set_editor_property("default_value", unreal.LinearColor(0.2, 0.2, 0.2, 1.0))
em = lib.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -700, 250)
em.set_editor_property("parameter_name", "Emissif"); em.set_editor_property("default_value", 0.0)
mu = lib.create_material_expression(m, unreal.MaterialExpressionMultiply, -350, 200)
lib.connect_material_expressions(co, "", mu, "A"); lib.connect_material_expressions(em, "", mu, "B")
ru = lib.create_material_expression(m, unreal.MaterialExpressionConstant, -350, 400); ru.set_editor_property("r", 0.85)
lib.connect_material_property(co, "", P.MP_BASE_COLOR); lib.connect_material_property(mu, "", P.MP_EMISSIVE_COLOR); lib.connect_material_property(ru, "", P.MP_ROUGHNESS)
lib.recompile_material(m); EAL.save_loaded_asset(m)

# ---- M_MzLave ----
m = neuf("M_MzLave")
m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
m.set_editor_property("two_sided", True)
uv0 = lib.create_material_expression(m, unreal.MaterialExpressionTextureCoordinate, -1000, -200); uv0.set_editor_property("coordinate_index", 0)
uv1 = lib.create_material_expression(m, unreal.MaterialExpressionTextureCoordinate, -1000, 0); uv1.set_editor_property("coordinate_index", 1)
tm = lib.create_material_expression(m, unreal.MaterialExpressionTime, -1000, 200)
c = lib.create_material_expression(m, unreal.MaterialExpressionCustom, -500, 0)
L = []
for nm in ("UV", "W", "T"):
    e = unreal.CustomInput(); e.set_editor_property("input_name", nm); L.append(e)
c.set_editor_property("inputs", L); c.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
c.set_editor_property("code", r"""
// croutes de basalte qui derivent, fissures incandescentes (cellules de Voronoi)
float2 q = UV * 0.2 + float2(T * 0.03, sin(T * 0.11) * 0.08);
float2 g = floor(q), f = frac(q); float d1 = 8.0, d2 = 8.0;
for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++)
{
    float2 o = float2(i, j);
    float2 h = frac(sin(float2(dot(g + o, float2(127.1, 311.7)), dot(g + o, float2(269.5, 183.3)))) * 43758.5453);
    h = 0.5 + 0.4 * sin(T * 0.35 + 6.2831 * h);
    float2 dv = o + h - f; float d = dot(dv, dv);
    if (d < d1) { d2 = d1; d1 = d; } else if (d < d2) { d2 = d; }
}
float e = sqrt(d2) - sqrt(d1);
float fis = 1.0 - smoothstep(0.0, 0.26, e);
float pouls = 0.85 + 0.15 * sin(T * 1.7 + UV.x * 0.3);
float3 croute = float3(0.10, 0.02, 0.01) + float3(0.9, 0.16, 0.02) * (1.0 - smoothstep(0.0, 0.6, e)) * 0.7;
float3 chaud = float3(1.0, 0.36, 0.05) * 7.0 + float3(1.0, 0.85, 0.35) * 6.0 * fis * fis;
float3 lave = lerp(croute, chaud * pouls, fis);
// le tourbillon : bras en spirale qui tournent, coeur blanc
float r = length(W);
float a = atan2(W.y, W.x);
float bras = 0.5 + 0.5 * sin(7.0 * a + 9.0 * log(r + 0.06) + T * 2.6);
float3 tour = lerp(float3(0.16, 0.03, 0.01), float3(1.0, 0.42, 0.06) * 8.0, smoothstep(0.35, 0.8, bras));
tour += float3(1.0, 0.9, 0.6) * 12.0 * (1.0 - smoothstep(0.0, 0.3, r));
return lerp(tour, lave, smoothstep(0.86, 1.0, r));
""")
lib.connect_material_expressions(uv0, "", c, "UV"); lib.connect_material_expressions(uv1, "", c, "W"); lib.connect_material_expressions(tm, "", c, "T")
lib.connect_material_property(c, "", P.MP_EMISSIVE_COLOR)
lib.recompile_material(m); EAL.save_loaded_asset(m)
open(unreal.Paths.project_saved_dir() + "mz_lave.txt", "w").write("M_MzTeinte et M_MzLave crees")
