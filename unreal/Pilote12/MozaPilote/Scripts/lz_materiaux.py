"""Le lutrin : materiaux maison (13 dec. 2026, pas de Megascans ni de Fab), tous proceduraux.
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/lz_materiaux.py" -AllowCommandletRendering
M_LzEclat  : les tuiles, eclats magiques. Couleur de sommet = teinte de la faction de la zone (lineaire) ; alpha = eclat (niveau / 7).
             Alpha 0 : terne (niveau 0). Veines de lumiere en profondeur (fausse parallaxe), reflets nets, bord qui s'allume (Fresnel).
M_LzLueur  : rubans et perles lumineux (liseres des royaumes, synergies, liens, curseur). Sans eclairage.
M_LzEtain  : batiments et betes d'etain ; parametre Teinte (couleur du royaume pour les betes).
M_LzBois   : le lutrin de bois sombre ; la couleur de sommet assombrit les alveoles.
# Que l'Omnimessie benisse ces shaders : aucun octet n'y vient d'ailleurs."""
import unreal

DEST = "/Game/Lutrin"
lib = unreal.MaterialEditingLibrary
T = unreal.CustomMaterialOutputType
P = unreal.MaterialProperty

HASH = r"""
  float h3(float3 p){ p = frac(p * 0.1031); p += dot(p, p.yzx + 33.33); return frac((p.x + p.y) * p.z); }
  float n3(float3 p){ float3 i = floor(p); float3 f = frac(p); f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(lerp(h3(i), h3(i + float3(1,0,0)), f.x), lerp(h3(i + float3(0,1,0)), h3(i + float3(1,1,0)), f.x), f.y),
                lerp(lerp(h3(i + float3(0,0,1)), h3(i + float3(1,0,1)), f.x), lerp(h3(i + float3(0,1,1)), h3(i + float3(1,1,1)), f.x), f.y), f.z); }
  float fbm(float3 p){ float a = 0.5; float s = 0.0; for (int k = 0; k < 4; k++) { s += a * n3(p); p = p * 2.07 + 11.0; a *= 0.5; } return s; }
"""

ECLAT = r"""
struct LZ {
  float3 col; float rough; float spec; float3 emi;
""" + HASH + r"""
  void calc(float3 WP, float3 N, float3 VC, float A, float3 CV, float TM, float2 UV){
    float vif = saturate(A);
    float lum = dot(VC, float3(0.3, 0.59, 0.11));
    // niveau 0 : la teinte se retire, il ne reste qu'un verre gris et mat (13 dec., « les zones 0 sont ternes »)
    float allume = smoothstep(0.0, 0.2, vif);
    float3 teinte = lerp(float3(lum, lum, lum) * 0.7, VC, allume);
    // veines de lumiere au coeur de l'eclat : un bruit 3D lu un peu derriere la surface, decale par la vue
    float3 p = WP * 0.006;
    float3 q = p - CV * (0.25 + 0.35 * UV.y);
    float v1 = fbm(q * 2.2 + float3(0, 0, TM * 0.04 + UV.x * 7.0));
    float v2 = fbm(q * 5.1 - float3(TM * 0.03, 0, 0));
    float veine = smoothstep(0.52, 0.7, v1) * 0.8 + smoothstep(0.62, 0.8, v2) * 0.6;
    float coeur = pow(saturate(1.0 - abs(v1 - 0.5) * 3.0), 3.0);
    float fr = pow(1.0 - saturate(dot(N, CV)), 4.0);
    float pouls = 0.85 + 0.15 * sin(TM * 1.3 + UV.x * 6.2832);
    col = teinte * lerp(0.16, 0.05 + 0.04 * UV.y, allume);
    rough = lerp(0.62, 0.05 + 0.05 * UV.y, allume);
    spec = lerp(0.25, 1.0, allume);
    emi = teinte * (vif * vif * 7.0 * (0.25 + veine * 1.7 + coeur * 0.6) * pouls + fr * vif * 3.0 + vif * 0.25);
    emi += float3(1.0, 0.95, 0.85) * fr * 0.15 * allume;   // le fil de lumiere sur l'arete
  }
};
LZ m; m.calc(WP, N, VC, A, CV, TM, UV);
"""

BOIS = r"""
struct LB {
""" + HASH + r"""
  float3 calc(float3 WP, float3 VC){
    float3 p = WP * 0.01;
    float fil = fbm(float3(p.x * 0.08, p.y * 1.4, 0.0) * 2.0);
    float cernes = frac(p.y * 0.9 + fil * 3.0 + fbm(p * 0.3) * 1.5);
    cernes = smoothstep(0.0, 0.15, cernes) * smoothstep(1.0, 0.6, cernes);
    float3 c = lerp(float3(0.045, 0.022, 0.012), float3(0.12, 0.062, 0.03), cernes * 0.7 + fil * 0.3);
    c *= 0.85 + 0.3 * fbm(p * 4.0);
    return c * VC;
  }
};
LB m; return m.calc(WP, VC);
"""


def neuf(nom):
    chemin = DEST + "/" + nom
    if unreal.EditorAssetLibrary.does_asset_exist(chemin):
        unreal.EditorAssetLibrary.delete_asset(chemin)
    return unreal.AssetToolsHelpers.get_asset_tools().create_asset(nom, DEST, unreal.Material, unreal.MaterialFactoryNew()), chemin


def custom(mat, code, entrees, sortie, y):
    c = lib.create_material_expression(mat, unreal.MaterialExpressionCustom, -400, y)
    L = []
    for nom, _ in entrees:
        e = unreal.CustomInput(); e.set_editor_property("input_name", nom); L.append(e)
    c.set_editor_property("inputs", L)
    c.set_editor_property("code", code)
    c.set_editor_property("output_type", sortie)
    for nom, (expr, broche) in entrees:
        lib.connect_material_expressions(expr, broche, c, nom)
    return c


def finir(mat, chemin):
    lib.recompile_material(mat)
    unreal.EditorAssetLibrary.save_asset(chemin)
    unreal.log("Lutrin : materiau %s cree" % chemin)


# --- M_LzEclat
mat, chemin = neuf("M_LzEclat")
wp = lib.create_material_expression(mat, unreal.MaterialExpressionWorldPosition, -1000, 0)
nw = lib.create_material_expression(mat, unreal.MaterialExpressionVertexNormalWS, -1000, 150)
vc = lib.create_material_expression(mat, unreal.MaterialExpressionVertexColor, -1000, 300)
cv = lib.create_material_expression(mat, unreal.MaterialExpressionCameraVectorWS, -1000, 450)
tm = lib.create_material_expression(mat, unreal.MaterialExpressionTime, -1000, 600)
uv = lib.create_material_expression(mat, unreal.MaterialExpressionTextureCoordinate, -1000, 750)
E = [("WP", (wp, "")), ("N", (nw, "")), ("VC", (vc, "")), ("A", (vc, "A")), ("CV", (cv, "")), ("TM", (tm, "")), ("UV", (uv, ""))]
for i, (fin, typ, prop) in enumerate([("return m.col;", T.CMOT_FLOAT3, P.MP_BASE_COLOR), ("return m.rough;", T.CMOT_FLOAT1, P.MP_ROUGHNESS),
                                       ("return m.spec;", T.CMOT_FLOAT1, P.MP_SPECULAR), ("return m.emi;", T.CMOT_FLOAT3, P.MP_EMISSIVE_COLOR)]):
    c = custom(mat, ECLAT + fin, E, typ, i * 250)
    lib.connect_material_property(c, "", prop)
finir(mat, chemin)

# --- M_LzLueur (sans eclairage)
mat, chemin = neuf("M_LzLueur")
vc = lib.create_material_expression(mat, unreal.MaterialExpressionVertexColor, -800, 0)
k = lib.create_material_expression(mat, unreal.MaterialExpressionConstant, -800, 200); k.set_editor_property("r", 9.0)
m1 = lib.create_material_expression(mat, unreal.MaterialExpressionMultiply, -500, 0)
lib.connect_material_expressions(vc, "", m1, "A"); lib.connect_material_expressions(vc, "A", m1, "B")
m2 = lib.create_material_expression(mat, unreal.MaterialExpressionMultiply, -300, 0)
lib.connect_material_expressions(m1, "", m2, "A"); lib.connect_material_expressions(k, "", m2, "B")
lib.connect_material_property(m2, "", P.MP_EMISSIVE_COLOR)
mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
mat.set_editor_property("two_sided", True)
finir(mat, chemin)

# --- M_LzEtain
mat, chemin = neuf("M_LzEtain")
te = lib.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 0)
te.set_editor_property("parameter_name", "Teinte"); te.set_editor_property("default_value", unreal.LinearColor(0.5, 0.5, 0.52, 1))
base = lib.create_material_expression(mat, unreal.MaterialExpressionConstant3Vector, -800, 200)
base.set_editor_property("constant", unreal.LinearColor(0.40, 0.41, 0.43, 1))
lp = lib.create_material_expression(mat, unreal.MaterialExpressionLinearInterpolate, -400, 0)
al = lib.create_material_expression(mat, unreal.MaterialExpressionConstant, -800, 400); al.set_editor_property("r", 0.35)
lib.connect_material_expressions(base, "", lp, "A"); lib.connect_material_expressions(te, "", lp, "B"); lib.connect_material_expressions(al, "", lp, "Alpha")
lib.connect_material_property(lp, "", P.MP_BASE_COLOR)
me = lib.create_material_expression(mat, unreal.MaterialExpressionConstant, -400, 300); me.set_editor_property("r", 0.9)
lib.connect_material_property(me, "", P.MP_METALLIC)
ro = lib.create_material_expression(mat, unreal.MaterialExpressionConstant, -400, 400); ro.set_editor_property("r", 0.36)
lib.connect_material_property(ro, "", P.MP_ROUGHNESS)
finir(mat, chemin)

# --- M_LzBois
mat, chemin = neuf("M_LzBois")
wp = lib.create_material_expression(mat, unreal.MaterialExpressionWorldPosition, -900, 0)
vc = lib.create_material_expression(mat, unreal.MaterialExpressionVertexColor, -900, 200)
c = custom(mat, BOIS, [("WP", (wp, "")), ("VC", (vc, ""))], T.CMOT_FLOAT3, 0)
lib.connect_material_property(c, "", P.MP_BASE_COLOR)
ro = lib.create_material_expression(mat, unreal.MaterialExpressionConstant, -400, 300); ro.set_editor_property("r", 0.48)
lib.connect_material_property(ro, "", P.MP_ROUGHNESS)
sp = lib.create_material_expression(mat, unreal.MaterialExpressionConstant, -400, 400); sp.set_editor_property("r", 0.4)
lib.connect_material_property(sp, "", P.MP_SPECULAR)
finir(mat, chemin)
