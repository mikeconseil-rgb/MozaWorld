"""M_Atelier pour les tenues animées. UV0 en mètres, sans projection monde.

UnrealEditor-Cmd.exe MozaPilote.uproject -run=pythonscript -script=".../mz_atelier.py" -unattended -AllowCommandletRendering
Grain règle la force de la matière. Trame mélange cuir (0) et tissu (1).
Metal prend le dessus sur les deux et règle aussi la métallisation PBR.
Les TGA reproductibles restent dans Saved, seuls les quatre T_Atelier et
M_Atelier sont à versionner. Aucun maillage ni squelette n'est réimporté.
"""
import math
import os
import random
import struct

import unreal


N = 256
METRES = 0.16
DEST = "/Game/MozaPilote/Tenues"
EAL = unreal.EditorAssetLibrary
OUTILS = unreal.AssetToolsHelpers.get_asset_tools()
LIB = unreal.MaterialEditingLibrary
PROP = unreal.MaterialProperty


def bruit(rng, n):
    """Bruit bicubique simplifié dont la grille se referme aux deux bords."""
    grille = [[rng.uniform(-1, 1) for _ in range(n)] for _ in range(n)]

    def valeur(u, v):
        x, y = u*n, v*n
        i, j = math.floor(x), math.floor(y)
        x, y = x-i, y-j
        x, y = x*x*(3-2*x), y*y*(3-2*y)
        a, b = grille[j % n], grille[(j+1) % n]
        return ((1-y)*((1-x)*a[i % n] + x*a[(i+1) % n])
                + y*((1-x)*b[i % n] + x*b[(i+1) % n]))
    return valeur


def cellules(rng, n):
    centres = [[(rng.uniform(.12, .88), rng.uniform(.12, .88))
                for _ in range(n)] for _ in range(n)]

    def distances(u, v):
        x, y = u*n, v*n
        i, j = math.floor(x), math.floor(y)
        premier = second = 10.
        for b in range(j-1, j+2):
            ligne = centres[b % n]
            for a in range(i-1, i+2):
                dx, dy = ligne[a % n]
                d = (a+dx-x)**2 + (b+dy-y)**2
                if d < premier:
                    premier, second = d, premier
                elif d < second:
                    second = d
        return math.sqrt(premier), math.sqrt(second)
    return distances


def reliefs():
    rng = random.Random(9417)
    fond, pli, pore = (bruit(rng, n) for n in (5, 13, 96))
    peau, forge = cellules(rng, 37), cellules(rng, 12)
    tissu, cuir, metal = [], [], []
    for j in range(N):
        for i in range(N):
            u, v = (i+.5)/N, (j+.5)/N
            f, p, g = fond(u, v), pli(u, v), pore(u, v)
            # Fils alternés de 4 mm. Une légère torsion évite un damier parfait.
            x, y = math.pi*(40*u + .16*p), math.pi*(40*v + .13*f)
            dessus = .5 + .5*math.cos(x)*math.cos(y)
            tissu.append(dessus*math.cos(x)**2 + (1-dessus)*math.cos(y)**2
                         + .10*g + .13*p + .10*f)
            # Fleur du cuir : les sillons suivent les bords des cellules.
            d, e = peau(u+.007*p, v+.006*f)
            cuir.append(.72*(1-math.exp(-5*(e-d))) + .19*g + .14*f + .10*p)
            # Impacts de marteau peu profonds, au pas moyen de 13 mm.
            d, _ = forge(u+.003*p, v+.004*f)
            metal.append(1-math.exp(-3.5*d*d) + .045*g + .10*p)
    return tissu, cuir, metal


def octet(t):
    return max(0, min(255, round(255*t)))


def normales(h, force):
    # Différences centrées avec raccord périodique. TGA BGR, Y descend (DirectX).
    pixels = bytearray()
    for y in range(N):
        for x in range(N):
            dx = force*(h[y*N+(x-1) % N] - h[y*N+(x+1) % N])
            dy = force*(h[((y-1) % N)*N+x] - h[((y+1) % N)*N+x])
            k = .5/math.sqrt(dx*dx + dy*dy + 1)
            pixels.extend((octet(.5+k), octet(.5+k*dy), octet(.5+k*dx)))
    return pixels


def importer(dossier, suffixe, pixels, normale):
    nom = "T_Atelier_" + suffixe
    fichier = os.path.join(dossier, nom + ".tga")
    with open(fichier, "wb") as sortie:
        sortie.write(struct.pack("<BBB9xHHBB", 0, 0, 2, N, N, 24, 0x20))
        sortie.write(pixels)
    t = unreal.AssetImportTask()
    t.filename, t.destination_path, t.destination_name = fichier, DEST, nom
    t.automated, t.replace_existing, t.save = True, True, False
    OUTILS.import_asset_tasks([t])
    tx = EAL.load_asset(DEST + "/" + nom)
    if not isinstance(tx, unreal.Texture2D) or not t.imported_object_paths:
        raise RuntimeError("Échec de l'import de " + fichier)
    tc = unreal.TextureCompressionSettings
    tx.set_editor_property("compression_settings", tc.TC_NORMALMAP if normale else tc.TC_MASKS)
    tx.set_editor_property("srgb", False)
    tx.set_editor_property("flip_green_channel", False)
    # Les mips filtrent le tissage à distance. Pas de Frac sur les UV du shader.
    tx.set_editor_property("mip_gen_settings", unreal.TextureMipGenSettings.TMGS_SIMPLE_AVERAGE)
    if not EAL.save_loaded_asset(tx, only_if_is_dirty=False):
        raise RuntimeError("Échec de la sauvegarde de " + nom)
    return tx


def cartes():
    dossier = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "Saved", "Atelier"))
    os.makedirs(dossier, exist_ok=True)
    hauteurs = reliefs()
    # Centrer les nuances sur zéro dans les derniers mips pour garder la palette.
    moyennes = [sum(h)/len(h) for h in hauteurs]
    pixels = bytearray()
    for i in range(N*N):
        for c in (2, 1, 0):
            pixels.append(octet(.5 + .84*(hauteurs[c][i]-moyennes[c])))
    masques = importer(dossier, "Masques", pixels, False)
    relief = [importer(dossier, nom, normales(h, gain), True)
              for h, nom, gain in zip(hauteurs, ("Tissu_N", "Cuir_N", "Forge_N"), (.52, .44, .68))]
    return masques, relief


def materiau(masques, relief):
    nom = "M_Atelier"
    chemin = DEST + "/" + nom
    if EAL.does_asset_exist(chemin):
        m = EAL.load_asset(chemin)
        LIB.delete_all_material_expressions(m)
    else:
        m = OUTILS.create_asset(nom, DEST, unreal.Material, unreal.MaterialFactoryNew())
    m.set_editor_property("used_with_skeletal_mesh", True)
    m.set_editor_property("used_with_morph_targets", True)
    m.set_editor_property("two_sided", True)

    def ex(cls, x, y, **props):
        e = LIB.create_material_expression(m, cls, x, y)
        for k, v in props.items():
            e.set_editor_property(k, v)
        return e

    def scalaire(n, valeur, x, y):
        return ex(unreal.MaterialExpressionScalarParameter, x, y,
                  parameter_name=n, default_value=valeur)

    def lien(src, dest, entree):
        noeud, canal = src if isinstance(src, tuple) else (src, "")
        if not LIB.connect_material_expressions(noeud, canal, dest, entree):
            raise RuntimeError("Connexion impossible vers " + str(dest) + "." + entree)

    def op(cls, a, b, x, y, alpha=None):
        node = ex(cls, x, y)
        lien(a, node, "A")
        lien(b, node, "B")
        if alpha is not None:
            lien(alpha, node, "Alpha")
        return node

    mul, add = unreal.MaterialExpressionMultiply, unreal.MaterialExpressionAdd
    lerp = unreal.MaterialExpressionLinearInterpolate
    co = ex(unreal.MaterialExpressionVectorParameter, -1220, -580,
            parameter_name="Couleur", default_value=unreal.LinearColor(.14, .16, .21, 1))
    em = scalaire("Emissif", 0., -1220, -850)
    bord = scalaire("Contour", .08, -1550, -1030)
    fr = ex(unreal.MaterialExpressionFresnel, -1550, -1220, exponent=3.5)
    intensite = op(add, em, op(mul, fr, bord, -1220, -1040), -920, -850)
    emission = op(mul, co, intensite, -420, -660)

    grain = scalaire("Grain", .8, -1400, 320)
    trame = scalaire("Trame", 1., -2140, 220)
    metal = scalaire("Metal", 0., -1800, 320)
    rugosite = scalaire("Rugosite", .68, -900, 210)
    uv = ex(unreal.MaterialExpressionTextureCoordinate, -2900, 500)
    echelle = ex(mul, -2680, 500, const_b=1/METRES)
    lien(uv, echelle, "A")

    def sample(tx, y, type_):
        e = ex(unreal.MaterialExpressionTextureSample, -2440, y, texture=tx, sampler_type=type_)
        lien(echelle, e, "Coordinates")
        return e

    types = unreal.MaterialSamplerType
    t = sample(masques, -160, types.SAMPLERTYPE_MASKS)
    tissu, cuir, forge = [(sample(tx, 480+340*i, types.SAMPLERTYPE_NORMAL), "RGB")
                          for i, tx in enumerate(relief)]
    detail = op(lerp, (t, "G"), (t, "R"), -2060, -100, trame)
    hauteur = op(lerp, detail, (t, "B"), -1800, -100, metal)
    centre = ex(add, -1550, -100, const_b=-.5)
    lien(hauteur, centre, "A")
    variation = op(mul, centre, grain, -1300, -100)
    nuance = ex(mul, -1080, -280, const_b=.48)
    lien(variation, nuance, "A")
    gain = ex(add, -860, -280, const_b=1.)
    lien(nuance, gain, "A")
    couleur = op(mul, co, gain, -420, -320)
    patine = ex(mul, -1060, 20, const_b=-.26)
    lien(variation, patine, "A")
    rug = op(add, rugosite, patine, -420, 60)

    surface = op(lerp, cuir, tissu, -1900, 630, trame)
    matiere = op(lerp, surface, forge, -1500, 720, metal)
    plat = ex(unreal.MaterialExpressionConstant3Vector, -1440, 490,
              constant=unreal.LinearColor(0, 0, 1, 1))
    normale = op(lerp, plat, matiere, -920, 500, grain)
    # Aplats orientés vers la lumière haute du dessin, noyau mat et
    # ombre colorée. L'éclairage de la zone garde la main sur les valeurs.
    drap = ex(unreal.MaterialExpressionCustom, -125, -400)
    donnees = [
        ("Pigment",couleur),("Nws",ex(unreal.MaterialExpressionPixelNormalWS,-630,-950)),
        ("Vue",ex(unreal.MaterialExpressionCameraVectorWS,-640,-1130)),
        ("Matiere",metal),("Peau",scalaire("Peau",0.,-590,-1290)),("Emission",em)]
    entrees = []
    for nom, valeur in donnees:
        e = unreal.CustomInput()
        e.set_editor_property("input_name",nom)
        entrees.append(e)
    drap.set_editor_property("inputs",entrees)
    drap.set_editor_property("output_type",unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    drap.set_editor_property("code","""
float3 n = normalize(Nws);
float3 haut = float3(0,0,1);
float3 key = normalize(Vue*.52 + haut*.82 + cross(Vue,haut)*.49);
float face = saturate(dot(n,Vue));
float lumiere = dot(n,key);
// Filtrer les seuils selon la taille du pixel et la courbure de la manche.
float largeur = clamp(.80*fwidth(lumiere),.025,.095) + .029*Peau;
float penombre = smoothstep(.098-largeur,.098+largeur,lumiere);
float clair = smoothstep(.625-largeur,.625+largeur,lumiere);
float3 ombre = lerp(float3(.29,.26,.44),float3(.66,.42,.47),Peau);
float3 ton = lerp(ombre,float3(.74,.75,.85),penombre);
ton = lerp(ton,float3(1.14,1.04,.98),clair);
float bord = smoothstep(.105,.16,face);
ton = lerp(float3(.033,.026,.075),ton,bord);
float3 aplat = Pigment*ton;
float tranchant = smoothstep(.87,.89,lumiere) * Matiere;
aplat += Pigment * .27 * tranchant;
return lerp(aplat,Pigment,saturate(Emission));
""")
    for nom, valeur in donnees:
        lien(valeur,drap,nom)
    # Même à l'ombre, les paliers de valeur restent peints sur le tissu.
    # Un liseré bleu suit seulement la lumière haute, entre encre et aplat.
    rebond=ex(unreal.MaterialExpressionCustom, 130, -830)
    rebond.set_editor_property("inputs",entrees)
    rebond.set_editor_property("output_type",unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    rebond.set_editor_property("code","""
float3 n = normalize(Nws);
float3 haut = float3(0,0,1);
float3 cle = normalize(Vue*.52 + haut*.82 + cross(Vue,haut)*.49);
float face = saturate(dot(n,Vue));
float jour = dot(n,cle);
float largeur = clamp(.80*fwidth(jour),.025,.095) + .029*Peau;
float cran = .54 + .43*smoothstep(.098-largeur,.098+largeur,jour) + .47*smoothstep(.625-largeur,.625+largeur,jour);
float bord = smoothstep(.10,.16,face)*(1.-smoothstep(.31,.40,face));
float cote = smoothstep(.10,.53, dot(n, normalize(haut*.75-cross(Vue,haut))));
float encre = smoothstep(.009,.055,max(Pigment.r,max(Pigment.g,Pigment.b)));
float3 reflet = lerp(float3(.036,.049,.075),float3(.083,.040,.024),Peau)*bord*cote*encre;
return lerp(Pigment*(cran-1.)*Emission+reflet, float3(0,0,0),smoothstep(.18,.48,Emission));
""")
    for nom, valeur in donnees:
        lien(valeur,rebond,nom)
    emission=op(add,emission,rebond,400,-810)
    reflet=scalaire("Reflet",.09,-610,155)
    for node, prop in ((drap, PROP.MP_BASE_COLOR), (reflet, PROP.MP_SPECULAR), (rug, PROP.MP_ROUGHNESS),
                       (metal, PROP.MP_METALLIC), (normale, PROP.MP_NORMAL),
                       (emission, PROP.MP_EMISSIVE_COLOR)):
        if not LIB.connect_material_property(node, "", prop):
            raise RuntimeError("Sortie manquante " + str(prop))
    LIB.recompile_material(m)
    if not EAL.save_loaded_asset(m, only_if_is_dirty=False):
        raise RuntimeError("Échec de la sauvegarde de " + chemin)
    unreal.log("ATELIER_OK " + m.get_path_name())


if os.environ.get("MZ_GARDER_CARTES") == "1":
    def carte(nom):
        tx = unreal.load_asset(DEST + "/T_Atelier_" + nom)
        assert tx, nom
        return tx
    materiau(carte("Masques"), [carte(n) for n in ("Tissu_N", "Cuir_N", "Forge_N")])
else:
    materiau(*cartes())
