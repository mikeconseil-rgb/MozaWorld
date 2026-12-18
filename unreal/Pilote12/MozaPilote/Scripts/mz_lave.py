"""MozaPilote : materiaux du parcours de lave et du heros (16-17 dec. 2026). A lancer une fois dans l'editeur :
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/mz_lave.py" -AllowCommandletRendering
- M_MzTeinte    : couleur unie reglee par le jeu (parametre Couleur), lueur = Couleur x Emissif. Heros, petites pieces.
- M_MzLave      : coulee lente deformee par un bruit, croutes de tailles variees, fissures rouge sombre > orange > jaune au coeur,
                  bord incandescent contre la cuve, houle (deplacement des sommets), tourbillon en spirale log qui accelere vers
                  un creux sombre. UV0 = (u, v) en metres le long du lac ; UV1 = position par rapport au centre du tourbillon, en rayons.
- M_MzBasalte   : roche triplanaire (textures Poly Haven, parametres Diffuse/Normale), desaturee en basalte ; degrade incandescent
                  sur le premier metre au-dessus de la lave (LaveZ, en cm monde) et fissures rougeoyantes (Chaleur). Sert aussi
                  au bois laque et a l'or (Teinte, Metal, Rugosite).
- M_MzFeu       : flamme additive animee (bruit 3D qui monte), pour flammes, geyser, halo.
- M_MzBoule     : surface de feu opaque animee (boules de feu, lettres du prenom, coeur du geyser).
- M_MzEtincelle : point lumineux dont la couleur et l'eclat viennent des donnees d'instance (0-2 couleur, 3 eclat).
- M_MzFumeeLave : bouffee translucide (donnee d'instance 0 = age 0..1, 1 = graine), sombre, eclairee de dessous en orange."""
import unreal
EAL = unreal.EditorAssetLibrary; lib = unreal.MaterialEditingLibrary; P = unreal.MaterialProperty
tools = unreal.AssetToolsHelpers.get_asset_tools(); DEST = "/Game/MozaPilote"; PH = DEST + "/PolyHaven"
journal = []

def neuf(nom):
    chemin = DEST + "/" + nom
    if EAL.does_asset_exist(chemin):
        m = EAL.load_asset(chemin); lib.delete_all_material_expressions(m); return m
    return tools.create_asset(nom, DEST, unreal.Material, unreal.MaterialFactoryNew())

def expr(m, cls, x, y, **props):
    e = lib.create_material_expression(m, cls, x, y)
    for k, v in props.items(): e.set_editor_property(k, v)
    return e

def scal(m, nom, dv, x, y): return expr(m, unreal.MaterialExpressionScalarParameter, x, y, parameter_name=nom, default_value=dv)
def vect(m, nom, dv, x, y): return expr(m, unreal.MaterialExpressionVectorParameter, x, y, parameter_name=nom, default_value=unreal.LinearColor(*dv))

def custom(m, x, y, entrees, code, sortie=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
    c = lib.create_material_expression(m, unreal.MaterialExpressionCustom, x, y); L = []
    for nm in entrees:
        e = unreal.CustomInput(); e.set_editor_property("input_name", nm); L.append(e)
    c.set_editor_property("inputs", L); c.set_editor_property("output_type", sortie); c.set_editor_property("code", code)
    return c

def relier(c, **branches):
    for k, b in branches.items(): lib.connect_material_expressions(b, "", c, k)

def masque(m, src, x, y, r, g, b, a):
    e = expr(m, unreal.MaterialExpressionComponentMask, x, y, r=r, g=g, b=b, a=a); lib.connect_material_expressions(src, "", e, ""); return e

def finir(m, nom):
    lib.recompile_material(m); EAL.save_loaded_asset(m); journal.append(nom)

def tex(nom):
    c = PH + "/" + nom
    return EAL.load_asset(c) if EAL.does_asset_exist(c) else None

# Bruits communs (fonctions dans une structure : astuce habituelle des noeuds Custom)
BRUIT = r"""
struct MzN {
  // hachage entier exact (appele sur des points entiers) : l'ancien hachage flottant, reordonne par le compilateur,
  // donnait deux valeurs differentes au meme coin vu de deux cases voisines, d'ou des carres dans tous les bruits
  uint hu(int2 q, uint s) { uint n = uint(q.x) * 1597334677u ^ uint(q.y) * 3812015801u ^ s * 2654435769u; n ^= n >> 16; n *= 0x7feb352du; n ^= n >> 15; n *= 0x846ca68bu; n ^= n >> 16; return n; }
  float h(float2 p) { return float(hu(int2(round(p)), 0u) >> 8) * (1.0 / 16777216.0); }
  float2 h2(float2 p) { int2 q = int2(round(p)); return float2(float(hu(q, 1u) >> 8), float(hu(q, 2u) >> 8)) * (1.0 / 16777216.0); }
  float n(float2 p) { float2 i = floor(p), f = frac(p); f = f * f * (3 - 2 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
  float fbm(float2 p) { float s = 0, a = 0.5; for (int k = 0; k < 5; k++) { s += a * n(p); p = p * 2.03 + float2(17.1, 9.3); a *= 0.5; } return s; }
  float h3(float3 p) { int3 q = int3(round(p)); return float(hu(q.xy, uint(q.z + 4096) * 7919u + 3u) >> 8) * (1.0 / 16777216.0); }
  float n3(float3 p) { float3 i = floor(p), f = frac(p); f = f * f * (3 - 2 * f);
    return lerp(lerp(lerp(h3(i), h3(i + float3(1, 0, 0)), f.x), lerp(h3(i + float3(0, 1, 0)), h3(i + float3(1, 1, 0)), f.x), f.y),
                lerp(lerp(h3(i + float3(0, 0, 1)), h3(i + float3(1, 0, 1)), f.x), lerp(h3(i + float3(0, 1, 1)), h3(i + float3(1, 1, 1)), f.x), f.y), f.z); }
  float fbm3(float3 p) { float s = 0, a = 0.5; for (int k = 0; k < 4; k++) { s += a * n3(p); p = p * 2.02 + 11.7; a *= 0.5; } return s; }
  // x = distance au centre de la cellule, y = distance au bord (Voronoi a bords exacts)
  float2 vor(float2 p) { float2 i = floor(p), f = frac(p); float d1 = 8; float2 mr = 0, mg = 0;
    for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) { float2 g = float2(x, y); float2 r = g + h2(i + g) - f; float d = dot(r, r); if (d < d1) { d1 = d; mr = r; mg = g; } }
    float e = 8;
    for (int y2 = -2; y2 <= 2; y2++) for (int x2 = -2; x2 <= 2; x2++) { float2 g = mg + float2(x2, y2); float2 r = g + h2(i + g) - f; float2 dd = r - mr; if (dot(dd, dd) > 0.00001) e = min(e, dot(0.5 * (mr + r), normalize(dd))); }
    return float2(sqrt(d1), e); }
};
MzN z;
"""

# ---------------------------------------------------------------- M_MzTeinte
m = neuf("M_MzTeinte")
m.set_editor_property("used_with_instanced_static_meshes", True)   # sinon noir en jeu sur les instances
co = vect(m, "Couleur", (0.2, 0.2, 0.2, 1.0), -700, 0); em = scal(m, "Emissif", 0.0, -700, 250); ru = scal(m, "Rugosite", 0.6, -700, 400)
mu = expr(m, unreal.MaterialExpressionMultiply, -350, 200); lib.connect_material_expressions(co, "", mu, "A"); lib.connect_material_expressions(em, "", mu, "B")
# Contour : leger eclairage de contour (fresnel) pour detacher les heros du fond ; 0 par defaut (autres pieces inchangees)
ct = scal(m, "Contour", 0.0, -700, 550); fr = expr(m, unreal.MaterialExpressionFresnel, -700, 650, exponent=3.5)
m2 = expr(m, unreal.MaterialExpressionMultiply, -500, 600); lib.connect_material_expressions(fr, "", m2, "A"); lib.connect_material_expressions(ct, "", m2, "B")
m3 = expr(m, unreal.MaterialExpressionMultiply, -350, 550); lib.connect_material_expressions(co, "", m3, "A"); lib.connect_material_expressions(m2, "", m3, "B")
ad = expr(m, unreal.MaterialExpressionAdd, -200, 300); lib.connect_material_expressions(mu, "", ad, "A"); lib.connect_material_expressions(m3, "", ad, "B")
lib.connect_material_property(co, "", P.MP_BASE_COLOR); lib.connect_material_property(ad, "", P.MP_EMISSIVE_COLOR); lib.connect_material_property(ru, "", P.MP_ROUGHNESS)
finir(m, "M_MzTeinte")

# ---------------------------------------------------------------- M_MzLave
m = neuf("M_MzLave")
m.set_editor_property("two_sided", False)   # la nappe a deja ses deux faces : un materiau double face les ferait scintiller
# coordonnees du lac (U, V) en metres tirees de la position locale par pixel : les UV du maillage procedural
# sont stockes en demi-precision et decalaient le motif d'un carre de 1 m a l'autre
lp = expr(m, unreal.MaterialExpressionLocalPosition, -1500, -200)
uv0 = custom(m, -1200, -200, ["L"], "return float2(L.x, -L.y) * 0.01;", unreal.CustomMaterialOutputType.CMOT_FLOAT2)
relier(uv0, L=lp)
uv1 = custom(m, -1200, 0, ["L"], "return float2(L.x * 0.01 - 100.0, -L.y * 0.01) / 14.0;", unreal.CustomMaterialOutputType.CMOT_FLOAT2)   # TOUR_U = 100, TOUR_R = 14
relier(uv1, L=lp)
tm = expr(m, unreal.MaterialExpressionTime, -1200, 200)
ec = scal(m, "Eclat", 5.0, -1200, 350)
c = custom(m, -600, 0, ["UV", "W", "T", "Eclat"], BRUIT + r"""
float2 p = UV;
// coulee lente le long du lac, deformee par un bruit (pas de cellules figees)
float2 q = p * 0.09 + float2(-T * 0.012, T * 0.003);
float2 wv = float2(z.fbm(q * 1.4 + T * 0.015), z.fbm(q * 1.4 + float2(5.2, 1.3) - T * 0.011));
float2 pw = p * 0.11 + (wv - 0.5) * 2.0 + float2(-T * 0.025, 0);
float2 v1 = z.vor(pw);                    // grandes plaques
float2 v2 = z.vor(pw * 2.2 + 7.1);        // petites plaques
float melange = z.fbm(p * 0.04 + 3.0);    // par endroits les plaques se brisent
float edge = min(v1.y, lerp(1.0, v2.y * 0.55, smoothstep(0.5, 0.78, melange)));   // petites plaques plus rares : moins de fissures vues de haut
float wd = 0.04 + 0.1 * z.fbm(pw * 1.3 + T * 0.02);
// Le refroidissement est lié aux plaques en mouvement. Quelques bouches
// gardent un coeur jaune, reliées par des filaments de rouge sombre.
float fonte = z.n(pw * 2.9 + float2(3.45, T * 0.037));
float grain = z.fbm(p * 1.7 + 4.0);
float pression = smoothstep(0.19, 0.82, fonte * 0.83 + grain * 0.17);
wd *= lerp(0.62, 1.16, pression);
float fis = 1 - smoothstep(0.0, wd, edge);
float halo = 1 - smoothstep(0.0, wd * 2.15, edge);
float coeur = 1 - smoothstep(0.0, wd * lerp(0.1, 0.36, pression), edge);
// croute plus ou moins epaisse : certaines plaques rougeoient faiblement
float mince = saturate(z.fbm(p * 0.22 + float2(T * 0.02, 0)) * 1.6 - 0.62);
float veine = fis * lerp(0.38, 0.69, pression) + coeur * pression * 0.23;
float heat = max(max(veine, halo * lerp(0.18, 0.31, pression)), mince * 0.31);
heat += (grain - 0.5) * (0.12 - fis * 0.064);
// bord incandescent contre les parois
float bord = smoothstep(17.2, 19.9, abs(p.y));
heat = max(heat, bord * (0.43 + 0.19 * pression + 0.20 * z.n(p * 0.9 + T * 0.4)));
// le tourbillon : spirale logarithmique qui s'enroule et accelere vers un creux sombre
float r = length(W); float a = atan2(W.y, W.x);
float sw = 1 - smoothstep(0.72, 1.04, r);
float rot = T * (0.25 + 0.75 / (r + 0.22));
float s = a + 2.4 * log(max(r, 0.02)) + rot;
float bras = 0.5 + 0.5 * sin(3.0 * s + (z.fbm(W * 3.0 + T * 0.15) - 0.5) * 2.5);
float ecume = smoothstep(0.8, 0.98, bras) * (0.55 + 0.45 * z.n(float2(s * 4.0, r * 14.0 - T * 2.0)));
float vh = lerp(0.12, 0.8, smoothstep(0.25, 0.9, bras)) + ecume * 0.28;
float creux = smoothstep(0.06, 0.3, r);
vh = vh * creux;
heat = lerp(heat, vh, sw);
heat = saturate(heat);
// rampe : croute > rouge sombre > orange > jaune (seulement au coeur)
float3 c0 = float3(0.010, 0.005, 0.004), c1 = float3(0.30, 0.022, 0.004), c2 = float3(1.0, 0.17, 0.012), c3 = float3(1.0, 0.48, 0.09);
float3 col = heat < 0.3 ? lerp(c0, c1, heat / 0.3) : heat < 0.72 ? lerp(c1, c2, (heat - 0.3) / 0.42) : lerp(c2, c3, (heat - 0.72) / 0.28);
float e = lerp(0.05, 1.0, smoothstep(0.08, 0.8, heat)) * Eclat * (0.92 + 0.08 * sin(T * 1.3 + p.x * 0.21));
return float4(col * e, heat);
""", unreal.CustomMaterialOutputType.CMOT_FLOAT4)
relier(c, UV=uv0, W=uv1, T=tm, Eclat=ec)
emi = masque(m, c, -250, -100, True, True, True, False)
hh = masque(m, c, -250, 100, False, False, False, True)
cb = custom(m, -250, 250, ["UV", "H"], BRUIT + r"""
float g = z.fbm(UV * 0.9) * 0.6 + z.fbm(UV * 4.0) * 0.4;
return lerp(float3(0.035, 0.028, 0.026), float3(0.07, 0.05, 0.045), g) * (1 - saturate(H * 1.6));""")
relier(cb, UV=uv0, H=hh)
wpo = custom(m, -250, 450, ["UV", "W", "T"], r"""
float r = length(W); float amp = 4.0 + 7.0 * (1 - smoothstep(0.55, 1.0, r));
return float3(0, 0, amp * (sin(UV.x * 0.45 - T * 0.7) * 0.6 + sin(UV.y * 0.7 + UV.x * 0.21 + T * 0.53) * 0.4));""")
relier(wpo, UV=uv0, W=uv1, T=tm)
# calcul en pleine precision : en demi-precision, les bruits (hachage de grandes coordonnees) se figeaient par carres
m.set_editor_property("float_precision_mode", unreal.MaterialFloatPrecisionMode.MFPM_FULL)
lib.connect_material_property(emi, "", P.MP_EMISSIVE_COLOR); lib.connect_material_property(cb, "", P.MP_BASE_COLOR)
lib.connect_material_property(expr(m, unreal.MaterialExpressionConstant, -250, 600, r=0.92), "", P.MP_ROUGHNESS)
lib.connect_material_property(wpo, "", P.MP_WORLD_POSITION_OFFSET)
finir(m, "M_MzLave")

# ---------------------------------------------------------------- M_MzBasalte
m = neuf("M_MzBasalte")
m.set_editor_property("used_with_nanite", True); m.set_editor_property("used_with_instanced_static_meshes", True)
m.set_editor_property("tangent_space_normal", False)
dif = expr(m, unreal.MaterialExpressionTextureObjectParameter, -1400, -200, parameter_name="Diffuse")
nor = expr(m, unreal.MaterialExpressionTextureObjectParameter, -1400, 100, parameter_name="Normale")
if tex("rock_face_03_Diffuse"): dif.set_editor_property("texture", tex("rock_face_03_Diffuse"))
if tex("rock_face_03_nor_gl"):
    nor.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL); nor.set_editor_property("texture", tex("rock_face_03_nor_gl"))
n = expr(m, unreal.MaterialExpressionVertexNormalWS, -1400, 400)
wp = expr(m, unreal.MaterialExpressionWorldPosition, -1400, 500)
tm = expr(m, unreal.MaterialExpressionTime, -1400, 600)
te = vect(m, "Teinte", (0.42, 0.40, 0.40, 1), -1400, 700)
sp = {nm: scal(m, nm, dv, -1400, 850 + i * 90) for i, (nm, dv) in enumerate((("Echelle", 0.45), ("Gain", 1.0), ("Desature", 0.75), ("LaveZ", -1e7), ("Lueur", 0.6), ("Chaleur", 0.0), ("Rugosite", 0.85), ("Metal", 0.0)))}
TRI = r"""
float3 nn = normalize(N); float3 w = pow(abs(nn), 4.0); w /= (w.x + w.y + w.z);
float3 p = WP * (Echelle / 100.0);
float3 c = Dif.Sample(DifSampler, p.yz).rgb * w.x + Dif.Sample(DifSampler, p.xz).rgb * w.y + Dif.Sample(DifSampler, p.xy).rgb * w.z;
float l = dot(c, float3(0.3, 0.59, 0.11));
"""
cc = custom(m, -600, -200, ["Dif", "N", "WP", "Echelle", "Teinte", "Gain", "Desature"], TRI + r"""
c = lerp(c, l.xxx, Desature) * Teinte * Gain * 2.0;
return c;""")
relier(cc, Dif=dif, N=n, WP=wp, Echelle=sp["Echelle"], Teinte=te, Gain=sp["Gain"], Desature=sp["Desature"])
ce = custom(m, -600, 150, ["Dif", "N", "WP", "Echelle", "LaveZ", "Lueur", "Chaleur", "T"], BRUIT + TRI + r"""
float hgt = (WP.z - LaveZ) / 100.0;                       // metres au-dessus de la lave
float pied = smoothstep(-2.5, -1.0, hgt);
float cr = saturate((0.36 - l) * 4.5);                     // les creux de la roche sont des fissures
float var = z.fbm3(WP * 0.006 + float3(0, 0, T * 0.05));
// Zones de trempe dans les creux du basalte, sans liseré incandescent
// à hauteur constante sur le pourtour entier d'une plateforme.
float trempe = smoothstep(0.28, 0.69, var + (cr - 0.62) * 0.27);
float g = pied * exp(-max(hgt, 0.0) * lerp(11.0, 3.6, trempe));
float glow = g * (0.25 + 1.65 * cr) * lerp(0.13, 1.16, trempe) + Chaleur * cr * (0.55 + 0.45 * sin(T * 1.8 + WP.x * 0.013 + WP.y * 0.009)) * (0.6 + 0.8 * var);
float3 col = lerp(float3(0.9, 0.08, 0.01), float3(1.0, 0.32, 0.04), saturate(glow * 0.6));
return col * glow * Lueur;""")
relier(ce, Dif=dif, N=n, WP=wp, Echelle=sp["Echelle"], LaveZ=sp["LaveZ"], Lueur=sp["Lueur"], Chaleur=sp["Chaleur"], T=tm)
cn = custom(m, -600, 500, ["Nor", "N", "WP", "Echelle"], r"""
float3 n = normalize(N); float3 w = pow(abs(n), 4.0); w /= (w.x + w.y + w.z);
float3 p = WP * (Echelle / 100.0);
float3 tx = Nor.Sample(NorSampler, p.yz).rgb * 2 - 1, ty = Nor.Sample(NorSampler, p.xz).rgb * 2 - 1, tz = Nor.Sample(NorSampler, p.xy).rgb * 2 - 1;
float3 nx = float3(tx.xy + n.yz, abs(tx.z) * n.x), ny = float3(ty.xy + n.xz, abs(ty.z) * n.y), nz = float3(tz.xy + n.xy, abs(tz.z) * n.z);
return normalize(lerp(n, normalize(nx.zxy * w.x + ny.xzy * w.y + nz.xyz * w.z), 0.85));""")
relier(cn, Nor=nor, N=n, WP=wp, Echelle=sp["Echelle"])
lib.connect_material_property(cc, "", P.MP_BASE_COLOR); lib.connect_material_property(ce, "", P.MP_EMISSIVE_COLOR)
lib.connect_material_property(cn, "", P.MP_NORMAL); lib.connect_material_property(sp["Rugosite"], "", P.MP_ROUGHNESS); lib.connect_material_property(sp["Metal"], "", P.MP_METALLIC)
finir(m, "M_MzBasalte")

# ---------------------------------------------------------------- M_MzFeu (additif)
m = neuf("M_MzFeu")
m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_ADDITIVE); m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
m.set_editor_property("two_sided", True); m.set_editor_property("used_with_instanced_static_meshes", True)
wp = expr(m, unreal.MaterialExpressionWorldPosition, -1000, -200); op = expr(m, unreal.MaterialExpressionObjectPositionWS, -1000, -100)
n = expr(m, unreal.MaterialExpressionVertexNormalWS, -1000, 0); cv = expr(m, unreal.MaterialExpressionCameraVectorWS, -1000, 100)
tm = expr(m, unreal.MaterialExpressionTime, -1000, 200); co = vect(m, "Couleur", (1, 1, 1, 1), -1000, 300); it = scal(m, "Intensite", 6.0, -1000, 450)
vi = scal(m, "Vitesse", 2.2, -1000, 550)
c = custom(m, -500, 0, ["WP", "O", "N", "CV", "T", "Couleur", "Intensite", "Vitesse"], BRUIT + r"""
float3 rel = (WP - O) / 100.0;
float nz = z.fbm3(float3(rel.x * 1.5, rel.y * 1.5, rel.z * 1.1 - T * Vitesse));
float nz2 = z.n3(float3(rel.x * 4.0, rel.y * 4.0, rel.z * 3.0 - T * Vitesse * 1.7));
float fr = saturate(abs(dot(normalize(N), CV)));
float mk = saturate((nz * 0.75 + nz2 * 0.35) * 1.9 - 0.62) * pow(fr, 1.3);
float3 col = lerp(float3(1.0, 0.12, 0.01), float3(1.0, 0.62, 0.18), saturate(mk * 1.4));
return col * mk * Intensite * Couleur;""")
relier(c, WP=wp, O=op, N=n, CV=cv, T=tm, Couleur=co, Intensite=it, Vitesse=vi)
lib.connect_material_property(c, "", P.MP_EMISSIVE_COLOR)
finir(m, "M_MzFeu")

# ---------------------------------------------------------------- M_MzBoule (feu opaque)
m = neuf("M_MzBoule")
m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT); m.set_editor_property("used_with_instanced_static_meshes", True)
wp = expr(m, unreal.MaterialExpressionWorldPosition, -1000, -200); op = expr(m, unreal.MaterialExpressionObjectPositionWS, -1000, -100)
n = expr(m, unreal.MaterialExpressionVertexNormalWS, -1000, 0); cv = expr(m, unreal.MaterialExpressionCameraVectorWS, -1000, 100)
tm = expr(m, unreal.MaterialExpressionTime, -1000, 200); co = vect(m, "Couleur", (1, 1, 1, 1), -1000, 300); it = scal(m, "Intensite", 8.0, -1000, 450)
c = custom(m, -500, 0, ["WP", "O", "N", "CV", "T", "Couleur", "Intensite"], BRUIT + r"""
float3 rel = (WP - O) / 100.0;
float a = z.fbm3(rel * 1.8 + float3(0, 0, -T * 1.4));
float b = z.fbm3(rel * 5.0 + float3(T * 0.3, 0, -T * 2.6));
float h = saturate(a * 1.25 + b * 0.45 - 0.35);
float fr = saturate(abs(dot(normalize(N), CV)));
h = saturate(h * (0.55 + 0.6 * fr));                     // bord un peu plus sombre : la boule a du volume
float3 col = h < 0.45 ? lerp(float3(0.25, 0.02, 0.0), float3(1.0, 0.22, 0.02), h / 0.45) : lerp(float3(1.0, 0.22, 0.02), float3(1.0, 0.7, 0.28), (h - 0.45) / 0.55);
return col * Intensite * Couleur * (0.25 + h);""")
relier(c, WP=wp, O=op, N=n, CV=cv, T=tm, Couleur=co, Intensite=it)
lib.connect_material_property(c, "", P.MP_EMISSIVE_COLOR)
finir(m, "M_MzBoule")

# ---------------------------------------------------------------- M_MzEtincelle (couleur par instance)
m = neuf("M_MzEtincelle")
m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT); m.set_editor_property("used_with_instanced_static_meshes", True)
d = [expr(m, unreal.MaterialExpressionPerInstanceCustomData, -800, i * 120, data_index=i) for i in range(4)]
c = custom(m, -400, 0, ["R", "G", "B", "E"], "return float3(R, G, B) * E;")
relier(c, R=d[0], G=d[1], B=d[2], E=d[3])
lib.connect_material_property(c, "", P.MP_EMISSIVE_COLOR)
finir(m, "M_MzEtincelle")

# ---------------------------------------------------------------- M_MzFumeeLave (bouffees)
m = neuf("M_MzFumeeLave")
m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT); m.set_editor_property("two_sided", True)
m.set_editor_property("translucency_lighting_mode", unreal.TranslucencyLightingMode.TLM_VOLUMETRIC_NON_DIRECTIONAL)
m.set_editor_property("used_with_instanced_static_meshes", True)
uv = expr(m, unreal.MaterialExpressionTextureCoordinate, -1000, -200); tm = expr(m, unreal.MaterialExpressionTime, -1000, -50)
ag = expr(m, unreal.MaterialExpressionPerInstanceCustomData, -1000, 100, data_index=0); gr = expr(m, unreal.MaterialExpressionPerInstanceCustomData, -1000, 220, data_index=1)
de = scal(m, "Densite", 0.75, -1000, 350)
o = custom(m, -500, 0, ["UV", "A", "G", "T", "Densite"], BRUIT + r"""
float2 c = UV * 2 - 1; float d = length(c);
float an = G * 40.0 + T * 0.15; float2 cr = float2(c.x * cos(an) - c.y * sin(an), c.x * sin(an) + c.y * cos(an));
float nz = z.fbm(cr * 1.6 + G * 17.0 + float2(0, -T * 0.25));
float disque = saturate(1 - d);
float vie = smoothstep(0.0, 0.15, A) * (1 - smoothstep(0.55, 1.0, A));
return saturate(disque * disque * (nz * 1.7 - 0.25)) * vie * Densite;""", unreal.CustomMaterialOutputType.CMOT_FLOAT1)
relier(o, UV=uv, A=ag, G=gr, T=tm, Densite=de)
ce = custom(m, -500, 300, ["A"], "float k = pow(saturate(1 - A * 2.2), 2.0); return float3(1.0, 0.3, 0.06) * (k * 0.7 + 0.03);")   # rougeoie a la base seulement
relier(ce, A=ag)
lib.connect_material_property(o, "", P.MP_OPACITY)
lib.connect_material_property(expr(m, unreal.MaterialExpressionConstant3Vector, -500, 450, constant=unreal.LinearColor(0.42, 0.4, 0.38, 1)), "", P.MP_BASE_COLOR)   # fumee claire, qui ne salit pas le ciel
lib.connect_material_property(ce, "", P.MP_EMISSIVE_COLOR)
finir(m, "M_MzFumeeLave")

# ---------------------------------------------------------------- M_MzChaleur (brume de chaleur : refraction seule)
try:
    m = neuf("M_MzChaleur")
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT); m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("two_sided", True)
    try: m.set_editor_property("refraction_method", unreal.RefractionMode.RM_PIXEL_NORMAL_OFFSET)
    except Exception as e: journal.append("chaleur:refraction_method " + str(e))
    wp = expr(m, unreal.MaterialExpressionWorldPosition, -1000, -100); tm = expr(m, unreal.MaterialExpressionTime, -1000, 0)
    cv = expr(m, unreal.MaterialExpressionCameraVectorWS, -1000, 100)
    nn = custom(m, -500, 0, ["WP", "T", "CV"], BRUIT + r"""
float2 p = WP.xy / 140.0;
float a = z.fbm(p * 1.3 + float2(0, -T * 0.9)), b = z.fbm(p * 1.3 + float2(5.2, -T * 0.9 + 1.7));
float rasant = 1 - saturate(abs(CV.z));       // plus fort quand on regarde a l'horizontale, a travers la couche d'air chaud
return normalize(float3((a - 0.5) * 0.9 * rasant, (b - 0.5) * 0.9 * rasant, 1));""")
    relier(nn, WP=wp, T=tm, CV=cv)
    lib.connect_material_property(nn, "", P.MP_NORMAL)
    lib.connect_material_property(expr(m, unreal.MaterialExpressionConstant, -500, 300, r=0.0), "", P.MP_OPACITY)
    lib.connect_material_property(expr(m, unreal.MaterialExpressionConstant, -500, 400, r=1.15), "", P.MP_REFRACTION)
    finir(m, "M_MzChaleur")
except Exception as e:
    journal.append("M_MzChaleur ECHEC " + str(e))

open(unreal.Paths.project_saved_dir() + "mz_lave.txt", "w").write("crees : " + ", ".join(journal))
