"""MozaPilote : materiau commun du sol des onze zones (M_MzSol), textures Poly Haven CC0 (voir unreal/Pilote12/CREDITS.md).
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/mz_materiau_sol.py" -AllowCommandletRendering
La couleur par sommet (relief_<ID>.py) reste la teinte : elle porte le biome et le niveau. Le materiau choisit la matiere
d'apres cette teinte et la pente : roche sur les pentes raides (triplanaire), sable pour les teintes chaudes, herbe pour
les vertes, neige pour les claires et grises, terre craquelee pour le reste, eau lisse pour les bleus sombres, lave et
lueurs emissives pour les teintes vives. Chaque texture ne donne que son grain (luminance) et son relief, pas sa couleur."""
import unreal, os

PH = "/Game/MozaPilote/PolyHaven"
PH_SRC = os.path.normpath(os.path.join(unreal.Paths.project_dir(), "..", "PolyHaven-sources"))
NOUVELLES = ("aerial_sand", "aerial_grass_rock", "dry_mud_field_001")
def importer():
    if not os.path.isdir(PH_SRC): return
    taches = []
    for f in sorted(os.listdir(PH_SRC)):
        if not f.endswith(".jpg") or not f.startswith(NOUVELLES): continue
        if unreal.EditorAssetLibrary.does_asset_exist(PH + "/" + f[:-4]): continue
        t = unreal.AssetImportTask(); t.set_editor_property("filename", os.path.join(PH_SRC, f))
        t.set_editor_property("destination_path", PH); t.set_editor_property("replace_existing", True)
        t.set_editor_property("automated", True); t.set_editor_property("save", False); taches.append(t)
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(taches)
    for t in taches:
        for chemin in t.get_editor_property("imported_object_paths"):
            tex = unreal.load_asset(chemin)
            if "_nor_gl" in chemin:
                tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
                tex.set_editor_property("srgb", False)
            unreal.EditorAssetLibrary.save_asset(chemin.split(".")[0])
            unreal.log("MozaPilote : texture %s" % chemin)
importer()

DEST = "/Game/MozaPilote"; NOM = "M_MzSol"; CHEMIN = DEST + "/" + NOM
TEX = (("TR", "rock_face_03_Diffuse"), ("TRN", "rock_face_03_nor_gl"), ("TS", "snow_02_Diffuse"),
       ("TA", "aerial_sand_Diffuse"), ("TAN", "aerial_sand_nor_gl"), ("TG", "aerial_grass_rock_Diffuse"),
       ("TGN", "aerial_grass_rock_nor_gl"), ("TM", "dry_mud_field_001_Diffuse"), ("TMN", "dry_mud_field_001_nor_gl"))

PRELUDE = r"""
struct MZ {
  float3 col; float rough; float spec; float3 nor; float3 emi;
  float h(float2 p){ float3 q = frac(float3(p.x, p.y, p.x) * 0.1031); q += dot(q, q.yzx + 33.33); return frac((q.x + q.y) * q.z); }
  float n(float2 p){ float2 i = floor(p); float2 f = frac(p); f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
  float fbm(float2 p){ float a = 0.5; float s = 0.0; for (int k = 0; k < 4; k++) { s += a * n(p); p = p * 2.03 + 17.0; a *= 0.5; } return s; }
  float L(float3 c){ return dot(c, float3(0.3, 0.59, 0.11)); }
  void calc(float3 WP, float3 N, float3 VC, float3 rD, float3 rN, float3 sD, float3 aD, float3 aN, float3 gD, float3 gN, float3 mD, float3 mN, float4 moy){
    float2 p = WP.xy * 0.01;
    float macro = fbm(p * 0.018); float moyen = fbm(p * 0.21); float fin = fbm(p * 1.7);
    float mx = max(VC.r, max(VC.g, VC.b)), mn = min(VC.r, min(VC.g, VC.b));
    float lum = L(VC), sat = (mx - mn) / (mx + 0.01);
    float pente = 1.0 - N.z, j = (moyen - 0.47) * 0.4;
    // matieres d'apres la teinte du sommet (lineaire)
    float lave = smoothstep(0.55, 0.75, VC.r) * smoothstep(0.22, 0.12, VC.g / (VC.r + 0.01));
    float lueur = smoothstep(0.3, 0.5, VC.g - VC.r) * smoothstep(0.25, 0.4, VC.b);
    float eau = smoothstep(0.03, 0.09, VC.b - VC.r) * smoothstep(0.42, 0.25, lum) * smoothstep(0.75, 0.9, N.z) * (1.0 - lueur);
    float neige = smoothstep(0.38, 0.6, lum + j * 0.3) * smoothstep(0.3, 0.12, sat);
    float herbe = smoothstep(-0.1, 0.3, (VC.g - VC.r) / (VC.g + 0.01) + j) * smoothstep(0.1, 0.4, (VC.g - VC.b) / (VC.g + 0.01));
    float sable = smoothstep(0.45, 0.7, (VC.r - VC.b) / (VC.r + 0.01) + j) * smoothstep(0.02, 0.1, lum) * (1.0 - herbe);
    herbe *= (1.0 - neige); sable *= (1.0 - neige);
    float terre = saturate(1.0 - neige - herbe - sable);
    float roche = smoothstep(0.42, 0.66, pente + j) * (1.0 - eau);
    // grain de chaque matiere : sa luminance rapportee a sa moyenne
    float g = (L(sD) / moy.x) * neige + (L(aD) / moy.y) * sable + (L(gD) / moy.z) * herbe + (L(mD) / moy.w) * terre;
    float3 c = VC * lerp(1.0, g, 0.75);
    float3 cr = VC * (0.45 + 1.1 * L(rD)) * (0.85 + 0.3 * moyen);
    c = lerp(c, cr, roche);
    c *= 0.84 + 0.32 * macro;                                     // grandes taches : casse la repetition
    c = lerp(c, VC * (0.9 + 0.2 * fin), eau);
    col = saturate(lerp(c, VC, max(lave, lueur) * 0.6));
    rough = lerp(lerp(0.92, 0.75, neige), 0.06, eau); spec = lerp(0.35, 0.9, eau);
    emi = VC * (lave * (2.5 + 2.0 * fin) + lueur * 1.5);
    float3 nt = (aN * sable + gN * herbe + mN * terre) * 0.9 + rN * 0.6 * roche;
    float e = 0.12; float h0 = fbm(p * 1.3); float hx = fbm((p + float2(e, 0)) * 1.3); float hy = fbm((p + float2(0, e)) * 1.3);
    nor = normalize(N + (nt - float3(hx - h0, hy - h0, 0.0) / e * 0.05) * (1.0 - eau));
  }
};
float3 rD = 0.3, rN = 0, sD = 0.8, aD = 0.5, aN = 0, gD = 0.4, gN = 0, mD = 0.4, mN = 0; float4 moy = 1;
#if MZ_TEX
{
  float3 an = pow(abs(N), 4.0); an /= (an.x + an.y + an.z);
  float2 ux = WP.yz / 900.0, uy = WP.xz / 900.0, uz = WP.xy / 900.0;
  rD = Texture2DSample(TR, TRSampler, ux).rgb * an.x + Texture2DSample(TR, TRSampler, uy).rgb * an.y + Texture2DSample(TR, TRSampler, uz).rgb * an.z;
  float2 nx = Texture2DSample(TRN, TRNSampler, ux).rg * 2 - 1, ny = Texture2DSample(TRN, TRNSampler, uy).rg * 2 - 1, nz = Texture2DSample(TRN, TRNSampler, uz).rg * 2 - 1;
  rN = float3(0, nx.x, nx.y) * an.x + float3(ny.x, 0, ny.y) * an.y + float3(nz.x, nz.y, 0) * an.z;
  float2 u1 = WP.xy / 1400.0, u2 = WP.xy / 5300.0 + 0.37;   // deux echelles melangees : pas de carrelage visible
  sD = Texture2DSample(TS, TSSampler, WP.xy / 380.0).rgb;
  aD = lerp(Texture2DSample(TA, TASampler, u1).rgb, Texture2DSample(TA, TASampler, u2).rgb, 0.4);
  gD = lerp(Texture2DSample(TG, TGSampler, u1).rgb, Texture2DSample(TG, TGSampler, u2).rgb, 0.4);
  mD = lerp(Texture2DSample(TM, TMSampler, u1 * 2.0).rgb, Texture2DSample(TM, TMSampler, u2).rgb, 0.4);
  float2 a2 = Texture2DSample(TAN, TANSampler, u1).rg * 2 - 1, g2 = Texture2DSample(TGN, TGNSampler, u1).rg * 2 - 1, m2 = Texture2DSample(TMN, TMNSampler, u1 * 2.0).rg * 2 - 1;
  aN = float3(a2, 0); gN = float3(g2, 0); mN = float3(m2, 0);
  float3 dl = float3(0.3, 0.59, 0.11);   // moyenne de chaque texture : son plus petit niveau de mip
  moy = max(float4(dot(Texture2DSampleLevel(TS, TSSampler, float2(0.5, 0.5), 12).rgb, dl), dot(Texture2DSampleLevel(TA, TASampler, float2(0.5, 0.5), 12).rgb, dl),
                   dot(Texture2DSampleLevel(TG, TGSampler, float2(0.5, 0.5), 12).rgb, dl), dot(Texture2DSampleLevel(TM, TMSampler, float2(0.5, 0.5), 12).rgb, dl)), 0.05);
}
#endif
MZ m; m.calc(WP, N, VC, rD, rN, sD, aD, aN, gD, gN, mD, mN, moy);
"""

if unreal.EditorAssetLibrary.does_asset_exist(CHEMIN):
    unreal.EditorAssetLibrary.delete_asset(CHEMIN)
mat = unreal.AssetToolsHelpers.get_asset_tools().create_asset(NOM, DEST, unreal.Material, unreal.MaterialFactoryNew())
lib = unreal.MaterialEditingLibrary
wp = lib.create_material_expression(mat, unreal.MaterialExpressionWorldPosition, -900, 0)
nw = lib.create_material_expression(mat, unreal.MaterialExpressionVertexNormalWS, -900, 200)
vc = lib.create_material_expression(mat, unreal.MaterialExpressionVertexColor, -900, 400)
def sortie(fin, type_sortie, prop, y, textures=False):
    c = lib.create_material_expression(mat, unreal.MaterialExpressionCustom, -400, y)
    entrees = []
    for nom in ("WP", "N", "VC") + (tuple(t[0] for t in TEX) if textures else ()):
        e = unreal.CustomInput(); e.set_editor_property("input_name", nom); entrees.append(e)
    c.set_editor_property("inputs", entrees)
    c.set_editor_property("code", ("#define MZ_TEX 1\n" if textures else "#define MZ_TEX 0\n") + PRELUDE + fin)
    if textures:
        for i, (nom, asset) in enumerate(TEX):
            to = lib.create_material_expression(mat, unreal.MaterialExpressionTextureObject, -1300, y + i * 120)
            to.set_editor_property("texture", unreal.load_asset(PH + "/" + asset))
            if "nor" in asset: to.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
            lib.connect_material_expressions(to, "", c, nom)
    c.set_editor_property("output_type", type_sortie)
    c.set_editor_property("description", "MzSol " + str(prop))
    ok = [lib.connect_material_expressions(wp, "", c, "WP"), lib.connect_material_expressions(nw, "", c, "N"),
          lib.connect_material_expressions(vc, "", c, "VC"), lib.connect_material_property(c, "", prop)]
    unreal.log("MozaPilote : branchement %s %s" % (prop, ok))
T = unreal.CustomMaterialOutputType; P = unreal.MaterialProperty
sortie("return m.col;", T.CMOT_FLOAT3, P.MP_BASE_COLOR, 0, True)
sortie("return m.rough;", T.CMOT_FLOAT1, P.MP_ROUGHNESS, 1300, True)
sortie("return m.spec;", T.CMOT_FLOAT1, P.MP_SPECULAR, 2600, True)
sortie("return m.nor;", T.CMOT_FLOAT3, P.MP_NORMAL, 3900, True)
sortie("return m.emi;", T.CMOT_FLOAT3, P.MP_EMISSIVE_COLOR, 5200, True)
mat.set_editor_property("tangent_space_normal", False)
mat.set_editor_property("two_sided", True)
lib.recompile_material(mat)
unreal.EditorAssetLibrary.save_asset(CHEMIN)
unreal.log("MozaPilote : materiau %s cree" % NOM)
