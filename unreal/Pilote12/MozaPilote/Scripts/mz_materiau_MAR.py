"""MozaPilote : materiau du sol de la Foire de Givrecloche (neige, glace, roche, crevasse), entierement procedural.
  UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script="<chemin complet>/Scripts/mz_materiau_MAR.py" -AllowCommandletRendering
La couleur par sommet reste la teinte de base (elle porte l'effet du niveau) ; l'alpha du sommet donne le niveau (0 = -7, 1 = +7)."""
import unreal, os

# --- textures Poly Haven (CC0, voir unreal/Pilote12/CREDITS.md), importees depuis PolyHaven-sources a cote du projet
PH = "/Game/MozaPilote/PolyHaven"
PH_SRC = os.path.normpath(os.path.join(unreal.Paths.project_dir(), "..", "PolyHaven-sources"))
def importer_ph():
    if not os.path.isdir(PH_SRC): return   # les .uasset sont deja dans Content ; les sources se retelechargent (CREDITS.md)
    taches = []
    for f in sorted(os.listdir(PH_SRC)):
        if not (f.endswith(".jpg") or f.endswith(".hdr")): continue   # .hdr : ciel HDRI importe en cubemap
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
importer_ph()
def tex_ph(nom): return unreal.load_asset(PH + "/" + nom)

DEST = "/Game/MozaPilote"
NOM = "M_MzSol_MAR"
CHEMIN = DEST + "/" + NOM

PRELUDE = r"""
struct MZ {
  float3 col; float rough; float spec; float3 nor; float3 emi;
  float h(float2 p){ float3 q = frac(float3(p.x, p.y, p.x) * 0.1031); q += dot(q, q.yzx + 33.33); return frac((q.x + q.y) * q.z); }
  float n(float2 p){ float2 i = floor(p); float2 f = frac(p); f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
  float fbm(float2 p){ float a = 0.5; float s = 0.0; for (int k = 0; k < 4; k++) { s += a * n(p); p = p * 2.03 + 17.0; a *= 0.5; } return s; }
  void calc(float3 WP, float3 N, float3 VC, float LV, float3 rD, float3 rN, float3 sD, float3 sN){
    float2 p = WP.xy * 0.01; float z = WP.z * 0.01;
    float large = fbm(p * 0.12); float moyen = fbm(p * 0.7); float fin = fbm(p * 3.1);
    float lum = dot(VC, float3(0.33, 0.34, 0.33));
    float bl = (VC.b - VC.r) / (VC.b + 0.02);
    float j = (moyen - 0.47) * 0.5;
    float pente = 1.0 - N.z;
    float sombre = smoothstep(0.24, 0.13, lum + j * 0.22 + (fin - 0.5) * 0.1);   // bord neve/roche decoupe par le bruit
    float crev = sombre * smoothstep(0.34, 0.52, bl + j * 0.3);
    float roche = max(sombre * (1.0 - crev), smoothstep(0.42, 0.66, pente + j * 0.25) * smoothstep(0.62, 0.38, lum));
    roche *= (1.0 - crev);
    float glace = saturate(max(smoothstep(0.44, 0.6, bl + j * 0.3), smoothstep(0.3, 0.55, pente + j * 0.3))) * (1.0 - roche) * (1.0 - crev);
    // neige : la teinte du sommet, avec des congeres et un grain fin
    float3 cNeige = VC * (0.62 + 0.5 * dot(sD, float3(0.33, 0.34, 0.33)) + 0.12 * large) + (fin - 0.5) * 0.03;   // grain de la neige Poly Haven, teinte du niveau
    cNeige = lerp(cNeige, float3(0.93, 0.96, 1.0) * max(lum, 0.5), 0.35 * LV);
    float rNeige = 0.8;
    // glace : bleutee, veinee, lisse
    float veines = smoothstep(0.42, 0.6, fbm(float2(p.x * 0.5 + p.y * 0.3, p.y * 1.1 - p.x * 0.7)));
    float3 cGlace = lerp(VC, VC * float3(0.62, 0.86, 1.0), 0.45) * (0.86 + 0.2 * veines);
    float rGlace = 0.22 + 0.25 * fin;
    // roche : sombre, striee par des strates, saupoudree de neige sur les replats
    float strates = smoothstep(-0.3, 0.7, sin(z * 0.8 + fbm(p * 0.2) * 5.0));
    float macro = fbm(p * 0.016) * 0.65 + fbm(p * 0.05 + 7.0) * 0.35;   // grandes plages claires et sombres sur le flanc (60 m)
    float3 cRoche = (0.62 + 0.75 * macro) * lerp(dot(rD, float3(0.33, 0.34, 0.33)) * float3(0.86, 0.9, 1.0), rD, 0.25) * 0.7 * (0.8 + 0.3 * strates) * (0.85 + 0.3 * moyen);   // gris alpin    // roche Poly Haven (rock_face_03), strates en plus
    float poudre = smoothstep(0.78, 0.93, N.z + (fin - 0.5) * 0.25) * smoothstep(0.3, 0.6, moyen + LV * 0.2);
    cRoche = lerp(cRoche, float3(0.8, 0.86, 0.94), poudre * 0.85);
    float rRoche = lerp(0.93, 0.7, poudre);
    // fond de crevasse : bleu profond, legerement lumineux (fausse translucidite)
    float3 cCrev = lerp(float3(0.004, 0.014, 0.04), float3(0.02, 0.07, 0.16), fin);
    col = cNeige; rough = rNeige; spec = 0.35;
    col = lerp(col, cGlace, glace); rough = lerp(rough, rGlace, glace); spec = lerp(spec, 0.85, glace);
    col = lerp(col, cRoche, roche); rough = lerp(rough, rRoche, roche); spec = lerp(spec, 0.3, roche);
    col = lerp(col, cCrev, crev); rough = lerp(rough, 0.18, crev); spec = lerp(spec, 0.9, crev);
    // effet du niveau : -7 terne et laiteux, +7 dur et net
    float gris = dot(col, float3(0.33, 0.34, 0.33));
    col = lerp(lerp(float3(gris, gris * 1.01, gris * 0.97), col, 0.55), col, smoothstep(0.0, 0.5, LV));
    rough = lerp(max(rough, 0.72), rough, smoothstep(0.15, 0.6, LV));
    col *= lerp(1.7, 1.0, smoothstep(0.0, 0.4, LV));   // -7 : glace depolie claire sous la brume, pas un sol sombre
    col = saturate(col);
    emi = float3(0.0, 0.012, 0.035) * crev * (0.25 + LV);
    // relief fin (normale en espace monde)
    float e = 0.12;
    float sc = lerp(lerp(1.3, 0.5, glace), 2.6, roche);
    float h0 = fbm(p * sc); float hx = fbm((p + float2(e, 0)) * sc); float hy = fbm((p + float2(0, e)) * sc);
    float amp = lerp(lerp(0.35, 0.18, glace), 1.6, roche) * (0.5 + 0.5 * LV);
    float3 nt = lerp(sN * 0.6, rN * 1.3, roche) * (0.45 + 0.55 * LV);
    nor = normalize(N - float3(hx - h0, hy - h0, 0.0) / e * amp * 0.12 + nt);
  }
};
float3 rD = float3(0.1, 0.1, 0.1), rN = 0, sD = float3(0.8, 0.8, 0.8), sN = 0;
#if MZ_TEX
{
  float3 an = pow(abs(N), 4.0); an /= (an.x + an.y + an.z);
  float2 ux = WP.yz / 520.0, uy = WP.xz / 520.0, uz = WP.xy / 520.0;
  rD = Texture2DSample(TR, TRSampler, ux).rgb * an.x + Texture2DSample(TR, TRSampler, uy).rgb * an.y + Texture2DSample(TR, TRSampler, uz).rgb * an.z;
  float3 rD2 = Texture2DSample(TR, TRSampler, ux * 0.23 + 0.31).rgb * an.x + Texture2DSample(TR, TRSampler, uy * 0.23 + 0.17).rgb * an.y + Texture2DSample(TR, TRSampler, uz * 0.23 + 0.59).rgb * an.z;
  rD = lerp(rD, rD2, 0.45);   // seconde echelle (22 m) : le motif de la roche ne se repete plus sur le flanc
  float2 nx = Texture2DSample(TRN, TRNSampler, ux).rg * 2 - 1, ny = Texture2DSample(TRN, TRNSampler, uy).rg * 2 - 1, nz = Texture2DSample(TRN, TRNSampler, uz).rg * 2 - 1;
  rN = float3(0, nx.x, nx.y) * an.x + float3(ny.x, 0, ny.y) * an.y + float3(nz.x, nz.y, 0) * an.z;
  sD = Texture2DSample(TS, TSSampler, WP.xy / 380.0).rgb;
  float2 s2 = Texture2DSample(TSN, TSNSampler, WP.xy / 380.0).rg * 2 - 1; sN = float3(s2.x, s2.y, 0);
}
#endif
MZ m; m.calc(WP, N, VC, LV, rD, rN, sD, sN);
"""

if unreal.EditorAssetLibrary.does_asset_exist(CHEMIN):
    unreal.EditorAssetLibrary.delete_asset(CHEMIN)
mat = unreal.AssetToolsHelpers.get_asset_tools().create_asset(NOM, DEST, unreal.Material, unreal.MaterialFactoryNew())
lib = unreal.MaterialEditingLibrary
wp = lib.create_material_expression(mat, unreal.MaterialExpressionWorldPosition, -900, 0)
nw = lib.create_material_expression(mat, unreal.MaterialExpressionVertexNormalWS, -900, 200)
vc = lib.create_material_expression(mat, unreal.MaterialExpressionVertexColor, -900, 400)

TEX_SOL = (("TR", "rock_face_03_Diffuse"), ("TRN", "rock_face_03_nor_gl"), ("TS", "snow_02_Diffuse"), ("TSN", "snow_02_nor_gl"))
def sortie(fin, type_sortie, prop, y, textures=False):
    c = lib.create_material_expression(mat, unreal.MaterialExpressionCustom, -400, y)
    entrees = []
    for nom in ("WP", "N", "VC", "LV") + (tuple(t[0] for t in TEX_SOL) if textures else ()):
        e = unreal.CustomInput(); e.set_editor_property("input_name", nom); entrees.append(e)
    c.set_editor_property("inputs", entrees)
    c.set_editor_property("code", ("#define MZ_TEX 1\n" if textures else "#define MZ_TEX 0\n") + PRELUDE + fin)
    if textures:
        for i, (nom, asset) in enumerate(TEX_SOL):
            to = lib.create_material_expression(mat, unreal.MaterialExpressionTextureObject, -1300, y + i * 120)
            to.set_editor_property("texture", tex_ph(asset))
            if "nor" in asset: to.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
            lib.connect_material_expressions(to, "", c, nom)
    c.set_editor_property("output_type", type_sortie)
    c.set_editor_property("description", "MzGlacier " + str(prop))
    ok = [lib.connect_material_expressions(wp, "", c, "WP"), lib.connect_material_expressions(nw, "", c, "N"),
          lib.connect_material_expressions(vc, "", c, "VC"), lib.connect_material_expressions(vc, "A", c, "LV"),
          lib.connect_material_property(c, "", prop)]
    unreal.log("MozaPilote : branchement %s %s" % (prop, ok))

T = unreal.CustomMaterialOutputType
P = unreal.MaterialProperty
sortie("return m.col;", T.CMOT_FLOAT3, P.MP_BASE_COLOR, 0, True)
sortie("return m.rough;", T.CMOT_FLOAT1, P.MP_ROUGHNESS, 250)
sortie("return m.spec;", T.CMOT_FLOAT1, P.MP_SPECULAR, 500)
sortie("return m.nor;", T.CMOT_FLOAT3, P.MP_NORMAL, 750, True)
sortie("return m.emi;", T.CMOT_FLOAT3, P.MP_EMISSIVE_COLOR, 1000)
mat.set_editor_property("tangent_space_normal", False)
mat.set_editor_property("two_sided", True)
lib.recompile_material(mat)
unreal.EditorAssetLibrary.save_asset(CHEMIN)
unreal.log("MozaPilote : materiau %s cree" % NOM)

# --- materiaux de l'habillage : pierre de la cathedrale (enneigee sur le dessus), toile des etals, lanternes
def simple(nom, couleur, rugosite, emissif=None, code=None, prop=None, metal=None, param=None, tex=None):
    chemin = DEST + "/" + nom
    if unreal.EditorAssetLibrary.does_asset_exist(chemin):
        unreal.EditorAssetLibrary.delete_asset(chemin)
    m = unreal.AssetToolsHelpers.get_asset_tools().create_asset(nom, DEST, unreal.Material, unreal.MaterialFactoryNew())
    if code:
        w = lib.create_material_expression(m, unreal.MaterialExpressionWorldPosition, -900, 0)
        n = lib.create_material_expression(m, unreal.MaterialExpressionVertexNormalWS, -900, 200)
        c = lib.create_material_expression(m, unreal.MaterialExpressionCustom, -400, 0)
        entrees = []
        for nm in (("WP", "N", "K") if param else ("WP", "N")) + (tuple(t[0] for t in tex) if tex else ()):
            e = unreal.CustomInput(); e.set_editor_property("input_name", nm); entrees.append(e)
        c.set_editor_property("inputs", entrees); c.set_editor_property("code", code); c.set_editor_property("output_type", T.CMOT_FLOAT3)
        lib.connect_material_expressions(w, "", c, "WP"); lib.connect_material_expressions(n, "", c, "N")
        for i, (nm, asset) in enumerate(tex or ()):
            to = lib.create_material_expression(m, unreal.MaterialExpressionTextureObject, -1300, 400 + i * 120)
            to.set_editor_property("texture", tex_ph(asset)); lib.connect_material_expressions(to, "", c, nm)
        if param:   # parametre scalaire regle par le jeu (nom, valeur par defaut)
            sp = lib.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -900, 400)
            sp.set_editor_property("parameter_name", param[0]); sp.set_editor_property("default_value", param[1])
            lib.connect_material_expressions(sp, "", c, "K")
        lib.connect_material_property(c, "", prop or P.MP_BASE_COLOR)
        if prop:    # la couleur de base n'est pas calculee : presque noire (interieur sombre derriere les vitraux)
            bn = lib.create_material_expression(m, unreal.MaterialExpressionConstant3Vector, -400, 900)
            bn.set_editor_property("constant", unreal.LinearColor(0.012, 0.011, 0.012, 1)); lib.connect_material_property(bn, "", P.MP_BASE_COLOR)
    else:
        k = lib.create_material_expression(m, unreal.MaterialExpressionConstant3Vector, -400, 0)
        k.set_editor_property("constant", unreal.LinearColor(couleur[0], couleur[1], couleur[2], 1))
        lib.connect_material_property(k, "", P.MP_BASE_COLOR)
    r = lib.create_material_expression(m, unreal.MaterialExpressionConstant, -400, 300)
    r.set_editor_property("r", rugosite); lib.connect_material_property(r, "", P.MP_ROUGHNESS)
    if emissif:
        e = lib.create_material_expression(m, unreal.MaterialExpressionConstant3Vector, -400, 500)
        e.set_editor_property("constant", unreal.LinearColor(emissif[0], emissif[1], emissif[2], 1))
        lib.connect_material_property(e, "", P.MP_EMISSIVE_COLOR)
    if metal is not None:
        mt = lib.create_material_expression(m, unreal.MaterialExpressionConstant, -400, 700)
        mt.set_editor_property("r", metal); lib.connect_material_property(mt, "", P.MP_METALLIC)
    m.set_editor_property("two_sided", True)
    lib.recompile_material(m)
    unreal.EditorAssetLibrary.save_asset(chemin)
    unreal.log("MozaPilote : materiau %s cree" % nom)

PIERRE = r"""
struct MP {
  float h(float2 p){ float3 q = frac(float3(p.x, p.y, p.x) * 0.1031); q += dot(q, q.yzx + 33.33); return frac((q.x + q.y) * q.z); }
  float n(float2 p){ float2 i = floor(p); float2 f = frac(p); f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
  float3 calc(float3 WP, float3 N, float3 TX){
    float3 p = WP * 0.01;
    float2 q = abs(N.z) > 0.7 ? p.xy : (abs(N.x) > abs(N.y) ? p.yz : p.xz);
    float taches = n(q * 0.35) * 0.6 + n(q * 1.7) * 0.4;
    float assise = smoothstep(0.0, 0.08, abs(frac(p.z / 1.2) - 0.5) - 0.42);      // joints des assises de pierre
    float vert = 1.0 - abs(N.z);
    float rang = floor(p.z / 1.2);
    float joint = smoothstep(0.0, 0.05, abs(frac(q.x / 2.6 + 0.5 * frac(rang * 0.5) * 2.0) - 0.5) - 0.47);   // joints verticaux en quinconce
    float bloc = h(float2(floor(q.x / 2.6 + frac(rang * 0.5)), rang));                                      // chaque bloc a sa teinte
    float coul = n(float2(q.x * 1.4, p.z * 0.07));                                                         // coulures noires sous les rebords
    float3 c = lerp(float3(0.06, 0.056, 0.052), float3(0.12, 0.108, 0.094), taches * 0.6 + bloc * 0.4);      // gres gris-brun
    c *= lerp(0.5, 1.0, smoothstep(0.3, 0.62, coul)) * (1.0 - 0.5 * max(assise, joint) * vert);
    c *= 0.3 + 1.6 * dot(TX, float3(0.33, 0.34, 0.33));                                                  // grain de pierre reelle (medieval_blocks_02), sans sa couleur
    c = lerp(c, float3(0.7, 0.78, 0.86), 0.1 * smoothstep(0.55, 0.9, n(q * 2.3)) * vert);                 // voile de givre
    c = lerp(c, float3(0.8, 0.86, 0.93), vert * smoothstep(0.38, 0.5, frac(p.z / 1.2) - 0.5 + 0.08 * n(q * 3.0)) * 0.3); // givre accroche aux rebords d'assise
    float neige = smoothstep(0.55, 0.8, N.z + (n(p.xy * 0.8) - 0.5) * 0.3);
    return lerp(c, float3(0.82, 0.87, 0.94), neige);
  }
};
float2 uq = (abs(N.z) > 0.7 ? WP.xy : (abs(N.x) > abs(N.y) ? WP.yz : WP.xz)) / 300.0;
MP m; return m.calc(WP, N, Texture2DSample(TP, TPSampler, uq).rgb);
"""
simple("M_MzPierre", None, 0.85, code=PIERRE, tex=(("TP", "medieval_blocks_02_Diffuse"),))
simple("M_MzToile", (0.42, 0.06, 0.05), 0.9)
simple("M_MzLanterne", (0.9, 0.6, 0.2), 0.5, emissif=(14.0, 6.5, 1.6))

# --- vitraux eclaires de l'interieur : mosaique de verres colores sertis de plomb
VITRAIL = r"""
struct MV {
  float h(float2 p){ float3 q = frac(float3(p.x, p.y, p.x) * 0.1031); q += dot(q, q.yzx + 33.33); return frac((q.x + q.y) * q.z); }
  float n(float2 p){ float2 i = floor(p); float2 f = frac(p); f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
  float3 calc(float3 WP, float3 N, float K){
    float3 p = WP * 0.01;
    float2 u = float2(dot(p.xy, float2(-N.y, N.x)), p.z);
    float2 q = u / 0.42;
    float2 c = floor(q); float2 f = frac(q); float k = h(c);
    float3 col = k < 0.4 ? float3(0.008, 0.04, 0.5) : (k < 0.66 ? float3(0.45, 0.004, 0.012) : (k < 0.86 ? float3(0.7, 0.3, 0.015) : (k < 0.94 ? float3(0.02, 0.25, 0.07) : float3(0.6, 0.55, 0.4))));
    float plomb = smoothstep(0.03, 0.14, min(min(f.x, 1.0 - f.x), min(f.y, 1.0 - f.y)));
    float3 verre = col * plomb * (0.9 + 1.7 * h(c + 7.3)) * lerp(1.15, 0.3, K);
    // casse : chaque fenetre a son taux (certaines presque intactes, d'autres videes), les trous suivent un bruit large,
    // et leur bord est dechire panneau par panneau, avec des pointes
    float fen = h(float2(floor(u.x / 6.5), 3.0));
    float taux = saturate(K + (fen - 0.5) * 0.8);
    float b = n(u * 0.3) * 0.6 + n(u * 1.0) * 0.28 + n(u * 3.1) * 0.12 + 0.13 * (k - 0.5) + 0.09 * abs(frac((q.x + q.y) * 0.5) - 0.5);
    float seuil = 0.2 + 0.55 * taux;
    float casse = step(b, seuil);
    float bord = smoothstep(0.07, 0.0, seuil - b);                                   // givre accroche au bord des trous
    float arm = step(0.04, min(abs(frac(q.x / 4.0) - 0.5), abs(frac(q.y / 6.0) - 0.5))); // armature de plomb qui reste dans le vide
    float3 vide = (float3(0.05, 0.03, 0.012) * (0.6 + 0.8 * n(u * 0.6)) + bord * float3(0.2, 0.25, 0.3)) * lerp(0.15, 1.0, arm);
    return lerp(verre, vide, casse);
  }
};
MV m; return m.calc(WP, N, K);
"""
simple("M_MzVitrail", None, 0.3, code=VITRAIL, prop=P.MP_EMISSIVE_COLOR, param=("Casse", 0.5))

# --- bronze de la cloche : vert-de-gris, coulures brunes, neige sur l'epaule
BRONZE = r"""
struct MB {
  float h(float2 p){ float3 q = frac(float3(p.x, p.y, p.x) * 0.1031); q += dot(q, q.yzx + 33.33); return frac((q.x + q.y) * q.z); }
  float n(float2 p){ float2 i = floor(p); float2 f = frac(p); f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
  float3 calc(float3 WP, float3 N){
    float3 p = WP * 0.01;
    float2 q = float2(p.x * 0.8 + p.y * 0.6, p.z);
    float taches = n(q * 0.18) * 0.55 + n(q * 0.7) * 0.3 + n(q * 2.6) * 0.15;
    float coulures = n(float2(q.x * 1.3, q.y * 0.07));
    float3 vert = lerp(float3(0.05, 0.22, 0.17), float3(0.22, 0.5, 0.4), taches);
    float3 brun = lerp(float3(0.07, 0.035, 0.015), float3(0.2, 0.11, 0.04), taches);
    float3 c = lerp(vert, brun, smoothstep(0.52, 0.72, coulures * 0.6 + taches * 0.5));
    float neige = smoothstep(0.5, 0.75, N.z + (n(p.xy * 0.5) - 0.5) * 0.3);
    return lerp(c, float3(0.85, 0.9, 0.96), neige);
  }
};
MB m; return m.calc(WP, N);
"""
simple("M_MzBronze", None, 0.5, code=BRONZE, metal=0.35)
simple("M_MzGivre", (0.55, 0.75, 0.9), 0.15)