# Heros de MozaWorld faits dans Blender, entierement par script (rien a la main, tout se refait).
#   blender --background --factory-startup --python heros.py -- --heros arnaud|origine [--blend sortie.blend] [--fbx sortie.fbx]
# Le personnage regarde vers -Y, Z en haut, unites en metres. Sa gauche est du cote +X.
# Corps : modificateur Peau (Skin) sur un squelette de points, puis subdivision : une seule surface lisse et continue.
# Tete, visage, cheveux, mains, chaussures, col, boutons, bretelles et fusil sont des pieces modelees a part,
# puis tout est reuni en un seul maillage pese sur un squelette (poids calcules par distance aux os).
import bpy, bmesh, math, random, sys, os
from mathutils import Vector, Matrix, Quaternion
from mathutils.bvhtree import BVHTree

ARGS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
def arg(nom, defaut=None):
    return ARGS[ARGS.index(nom) + 1] if nom in ARGS else defaut

V = Vector

# ------------------------------------------------------------------ proportions
def proportions(enfant):
    if not enfant:   # heros d'origine : adulte d'environ 1,80 m
        P = dict(bassin=0.98, taille=1.10, poitrine=1.33, haut=1.43, cou0=1.50, cou1=1.58, teteC=1.685, R=0.116,
                 hanche=0.095, genou=0.52, cheville=0.085, epaule=(0.19, 1.445), bras=0.30, avbras=0.26, ang=33.0,
                 k=1.0, ep=1.35, km=1.42)
    else:            # Arnaud : enfant d'environ 8 ans, 1,30 m, tete un peu grande
        P = dict(bassin=0.64, taille=0.73, poitrine=0.86, haut=0.93, cou0=0.975, cou1=1.015, teteC=1.135, R=0.128,
                 hanche=0.072, genou=0.345, cheville=0.06, epaule=(0.14, 0.945), bras=0.19, avbras=0.165, ang=28.0,
                 k=0.70, ep=1.3, km=1.18)
    P["echarpe_chemin"] = [V((0.02 * P["k"], y * P["k"], P["cou0"] - 0.01 * P["k"] - i * 0.085 * P["k"])) for i, y in enumerate((0.105, 0.20, 0.23, 0.24))]   # suit le dos, un peu decollee
    a = math.radians(P["ang"])
    for s, nom in ((1, "g"), (-1, "d")):
        ex, ez = P["epaule"]
        d = V((s * math.sin(a), 0, -math.cos(a)))
        P["ep_" + nom] = V((s * ex, 0, ez))
        P["co_" + nom] = P["ep_" + nom] + d * P["bras"]
        P["po_" + nom] = P["co_" + nom] + d * P["avbras"]
        P["dir_" + nom] = d
        P["ha_" + nom] = V((s * P["hanche"], 0, P["bassin"] - 0.05 * P["k"]))
        P["ge_" + nom] = V((s * P["hanche"] * 1.05, -0.01 * P["k"], P["genou"]))
        P["ch_" + nom] = V((s * P["hanche"] * 1.05, 0.01 * P["k"], P["cheville"]))
        P["or_" + nom] = V((s * P["hanche"] * 1.08, -0.10 * P["k"], 0.03 * P["k"]))
    return P

# ------------------------------------------------------------------ materiaux
def relief(m, genre):
    """Relief fin par bosselage (Cycles) : trame du tissu, pores de la peau, fibres des cheveux, grain du cuir.
    Le meme relief est cuit en carte de normales pour Unreal (cuisson.py)."""
    nt = m.node_tree; N = nt.nodes; L = nt.links; b = N.get("Principled BSDF")
    tc = N.new("ShaderNodeTexCoord"); bump = N.new("ShaderNodeBump"); bump.inputs["Distance"].default_value = 0.0006
    def bruit(echelle, detail=4.0, rugo=0.6):
        n = N.new("ShaderNodeTexNoise"); n.inputs["Scale"].default_value = echelle; n.inputs["Detail"].default_value = detail
        n.inputs["Roughness"].default_value = rugo; L.new(tc.outputs["Object"], n.inputs["Vector"]); return n
    def onde(echelle, axe):
        w = N.new("ShaderNodeTexWave"); w.wave_type = "BANDS"; w.bands_direction = axe; w.inputs["Scale"].default_value = echelle
        w.inputs["Distortion"].default_value = 1.5; w.inputs["Detail"].default_value = 1.0; L.new(tc.outputs["Object"], w.inputs["Vector"]); return w
    def somme(a, b, fa=1.0):
        mx = N.new("ShaderNodeMath"); mx.operation = "MULTIPLY_ADD"; L.new(a, mx.inputs[0]); mx.inputs[1].default_value = fa
        L.new(b, mx.inputs[2]); return mx.outputs[0]
    if genre == "tissu":      # trame croisee fine et plis doux
        h = somme(onde(180, "X").outputs["Fac"], onde(180, "Z").outputs["Fac"])
        h = somme(bruit(9, 3).outputs["Fac"], h, 2.5); bump.inputs["Strength"].default_value = 0.35
    elif genre == "peau":     # pores et petites irregularites
        h = somme(bruit(260, 2).outputs["Fac"], bruit(35, 3).outputs["Fac"]); bump.inputs["Strength"].default_value = 0.12
    elif genre == "cheveux":  # fibres
        w = onde(420, "Z"); w.inputs["Distortion"].default_value = 6.0; h = somme(w.outputs["Fac"], bruit(60, 5).outputs["Fac"])
        bump.inputs["Strength"].default_value = 0.5
    else:                     # cuir : grain
        v = N.new("ShaderNodeTexVoronoi"); v.inputs["Scale"].default_value = 160; L.new(tc.outputs["Object"], v.inputs["Vector"])
        h = somme(v.outputs["Distance"], bruit(20, 3).outputs["Fac"]); bump.inputs["Strength"].default_value = 0.25
    L.new(h, bump.inputs["Height"]); L.new(bump.outputs["Normal"], b.inputs["Normal"])
    m["relief"] = genre

def mat(nom, coul, rug=0.5, sss=0.0, sheen=0.0, coat=0.0, emis=None, metal=0.0, rel=None):
    m = bpy.data.materials.get(nom) or bpy.data.materials.new(nom)
    m.use_nodes = True
    b = m.node_tree.nodes.get("Principled BSDF")
    b.inputs["Base Color"].default_value = (*coul, 1)
    b.inputs["Roughness"].default_value = rug
    b.inputs["Metallic"].default_value = metal
    if sss:
        b.inputs["Subsurface Weight"].default_value = sss
        b.inputs["Subsurface Radius"].default_value = (1.0, 0.35, 0.2)
        b.inputs["Subsurface Scale"].default_value = 0.02
    if sheen:
        b.inputs["Sheen Weight"].default_value = sheen
        b.inputs["Sheen Roughness"].default_value = 0.4
    if coat:
        b.inputs["Coat Weight"].default_value = coat
        b.inputs["Coat Roughness"].default_value = 0.05
    if emis:
        b.inputs["Emission Color"].default_value = (*emis[0], 1)
        b.inputs["Emission Strength"].default_value = emis[1]
    m.diffuse_color = (*coul, 1)
    if rel and "relief" not in m: relief(m, rel)
    return m

def palette(heros):
    peau = mat("Peau", (0.78, 0.50, 0.36), rug=0.5, sss=0.2, rel="peau")
    M = dict(
        peau=peau,
        joue=mat("Joue", (0.80, 0.49, 0.385), rug=0.5, sss=0.25, rel="peau"),
        blanc=mat("BlancOeil", (0.92, 0.91, 0.88), rug=0.15, coat=1.0),
        pupille=mat("Pupille", (0.01, 0.01, 0.01), rug=0.1, coat=1.0),
        bouche=mat("Bouche", (0.30, 0.06, 0.06), rug=0.6),
        levre=mat("Levre", (0.70, 0.36, 0.32), rug=0.45, sss=0.2, rel="peau"),
        ongle=mat("Ongle", (0.85, 0.62, 0.55), rug=0.25, coat=0.5),
    )
    if heros == "arnaud":
        M.update(
            cheveux=mat("CheveuxChatain", (0.16, 0.085, 0.04), rug=0.45, sheen=0.4, rel="cheveux"),
            cheveuxC=mat("CheveuxChatainClair", (0.22, 0.12, 0.055), rug=0.42, sheen=0.5, rel="cheveux"),
            cheveuxF=mat("CheveuxChatainFonce", (0.08, 0.04, 0.02), rug=0.6),
            iris=mat("IrisBrun", (0.20, 0.10, 0.04), rug=0.1, coat=1.0),
            haut=mat("ChemiseGrise", (0.34, 0.35, 0.37), rug=0.8, sheen=0.5, rel="tissu"),
            bas=mat("PantalonNoir", (0.025, 0.025, 0.028), rug=0.75, sheen=0.4, rel="tissu"),
            chaussure=mat("ChaussureNoire", (0.03, 0.02, 0.015), rug=0.35, coat=0.3, rel="cuir"),
            semelle=mat("Semelle", (0.07, 0.06, 0.055), rug=0.8),
            bouton=mat("BoutonNacre", (0.75, 0.74, 0.70), rug=0.25, coat=0.5),
            bretNoir=mat("BretelleNoire", (0.02, 0.02, 0.02), rug=0.6, sheen=0.3, rel="tissu"),
            bretBlanc=mat("BretelleBlanche", (0.85, 0.85, 0.82), rug=0.6, sheen=0.3, rel="tissu"),
            fusil=mat("FusilRouge", (0.75, 0.08, 0.05), rug=0.3, coat=0.6),
            fusilMetal=mat("FusilMetal", (0.7, 0.7, 0.72), rug=0.25, metal=1.0),
            fusilLueur=mat("FusilLueur", (0.1, 0.8, 1.0), rug=0.3, emis=((0.1, 0.8, 1.0), 6.0)),
        )
    else:
        M.update(
            cheveux=mat("CheveuxBruns", (0.10, 0.06, 0.035), rug=0.5, sheen=0.4, rel="cheveux"),
            cheveuxC=mat("CheveuxBrunsClair", (0.14, 0.085, 0.05), rug=0.45, sheen=0.5, rel="cheveux"),
            cheveuxF=mat("CheveuxBrunsFonce", (0.05, 0.03, 0.018), rug=0.6),
            iris=mat("IrisSombre", (0.07, 0.045, 0.025), rug=0.1, coat=1.0),
            haut=mat("CombinaisonRouge", (0.50, 0.018, 0.012), rug=0.6, sheen=0.3, rel="tissu"),
            bas=mat("CombinaisonRouge", (0.50, 0.018, 0.012), rug=0.6, sheen=0.3, rel="tissu"),
            chaussure=mat("BotteBrune", (0.17, 0.08, 0.035), rug=0.4, coat=0.3, rel="cuir"),
            semelle=mat("Semelle", (0.06, 0.05, 0.045), rug=0.8),
            bouton=mat("BoutonOr", (0.9, 0.65, 0.2), rug=0.25, metal=1.0),
            ceinture=mat("CeintureJaune", (0.9, 0.62, 0.06), rug=0.4, coat=0.3, rel="cuir"),
            boucle=mat("BoucleOr", (0.9, 0.7, 0.3), rug=0.2, metal=1.0),
            echarpe=mat("EcharpeJaune", (0.92, 0.55, 0.06), rug=0.75, sheen=0.6, rel="tissu"),
        )
    return M

# ------------------------------------------------------------------ outils de maillage
def nouvel_objet(nom, bm):
    me = bpy.data.meshes.new(nom); bm.to_mesh(me); bm.free()
    ob = bpy.data.objects.new(nom, me); bpy.context.collection.objects.link(ob)
    return ob

def sphere(nom, centre, echelle, m, seg=32, anneaux=16, rot=None):
    bm = bmesh.new()
    bmesh.ops.create_uvsphere(bm, u_segments=seg, v_segments=anneaux, radius=1.0)
    S = Matrix.Diagonal((*echelle, 1.0))
    if rot: S = rot.to_matrix().to_4x4() @ S
    bmesh.ops.transform(bm, matrix=Matrix.Translation(centre) @ S, verts=bm.verts)
    ob = nouvel_objet(nom, bm); ob.data.materials.append(m); lisse(ob)
    return ob

def lisse(ob):
    for p in ob.data.polygons: p.use_smooth = True

def appliquer(ob):
    bpy.context.view_layer.objects.active = ob
    for o in bpy.context.selected_objects: o.select_set(False)
    ob.select_set(True)
    for md in list(ob.modifiers):
        bpy.ops.object.modifier_apply(modifier=md.name)

def tube(nom, points, rayons, m, cotes=10, fermer=True):
    """Tube lisse le long d'une polyligne (rayon par point), bouts fermes."""
    bm = bmesh.new(); anneaux = []
    for i, p in enumerate(points):
        t = (points[min(i + 1, len(points) - 1)] - points[max(i - 1, 0)]).normalized()
        a = t.orthogonal().normalized(); b = t.cross(a)
        r = rayons[i] if isinstance(rayons, (list, tuple)) else rayons
        anneaux.append([bm.verts.new(p + (a * math.cos(2 * math.pi * k / cotes) + b * math.sin(2 * math.pi * k / cotes)) * r) for k in range(cotes)])
    for i in range(len(anneaux) - 1):
        for k in range(cotes):
            bm.faces.new((anneaux[i][k], anneaux[i][(k + 1) % cotes], anneaux[i + 1][(k + 1) % cotes], anneaux[i + 1][k]))
    if fermer:
        for an, p in ((anneaux[0], points[0]), (anneaux[-1], points[-1])):
            c = bm.verts.new(p)
            for k in range(cotes): bm.faces.new((an[k], an[(k + 1) % cotes], c) if an is anneaux[-1] else (an[(k + 1) % cotes], an[k], c))
    ob = nouvel_objet(nom, bm); ob.data.materials.append(m); lisse(ob)
    return ob

def peau_squelette(nom, points, aretes, rayons, racine=0, subdiv=2):
    me = bpy.data.meshes.new(nom); me.from_pydata([tuple(p) for p in points], aretes, [])
    ob = bpy.data.objects.new(nom, me); bpy.context.collection.objects.link(ob)
    sk = ob.modifiers.new("Peau", "SKIN"); sk.use_smooth_shade = True; sk.branch_smoothing = 0.6
    for i, r in enumerate(rayons):
        sv = me.skin_vertices[0].data[i]; sv.radius = r; sv.use_root = (i == racine)
    sd = ob.modifiers.new("Lisse", "SUBSURF"); sd.levels = subdiv; sd.render_levels = subdiv
    appliquer(ob); lisse(ob)
    return ob

def seg_dist(p, a, b):
    ab = b - a; t = max(0.0, min(1.0, (p - a).dot(ab) / max(ab.length_squared, 1e-9)))
    return (p - (a + ab * t)).length, t

# ------------------------------------------------------------------ corps
def corps(P, M, heros):
    k = P["k"]; epj = P["ep"]
    pts = []; ar = []; ray = []; noms = {}
    def pt(nom, p, r):
        noms[nom] = len(pts); pts.append(p); ray.append(r); return noms[nom]
    def lien(a, b): ar.append((noms[a], noms[b]))
    adulte = heros != "arnaud"
    # tronc (rayon x, rayon y) : plus large d'epaules pour l'adulte, ventre rond pour l'enfant
    pt("bassin", V((0, 0.006 * k, P["bassin"])), (0.150 * k * (1.0 if adulte else 1.08), 0.118 * k * (1.0 if adulte else 1.1)))
    pt("taille", V((0, -0.004 * k, P["taille"])), (0.135 * k * (1.0 if adulte else 1.1), 0.112 * k * (1.0 if adulte else 1.12)))
    pt("poitrine", V((0, -0.008 * k, P["poitrine"])), (0.165 * k * (1.12 if adulte else 1.0), 0.128 * k * (1.08 if adulte else 1.0)))
    pt("haut", V((0, 0, P["haut"])), (0.150 * k * (1.15 if adulte else 1.0), 0.112 * k * (1.08 if adulte else 1.0)))
    pt("cou0", V((0, 0.005 * k, P["cou0"])), (0.068 * k * (1.25 if adulte else 1.0), 0.064 * k * (1.2 if adulte else 1.0)))
    pt("cou1", V((0, 0.008 * k, P["cou1"])), (0.058 * k * (1.32 if adulte else 1.0), 0.056 * k * (1.25 if adulte else 1.0)))
    for a, b in (("bassin", "taille"), ("taille", "poitrine"), ("poitrine", "haut"), ("haut", "cou0"), ("cou0", "cou1")): lien(a, b)
    for s in ("g", "d"):
        ep, co, po, d = P["ep_" + s], P["co_" + s], P["po_" + s], P["dir_" + s]
        q = P["ep"]
        pt("ep_" + s, ep, (0.062 * k * q, 0.062 * k * q))
        pt("bm_" + s, (ep + co) * 0.5, (0.050 * k * q, 0.050 * k * q))
        pt("co_" + s, co, (0.040 * k * q, 0.040 * k * q))
        pt("am_" + s, co + (po - co) * 0.4, (0.042 * k * q, 0.040 * k * q))
        pt("po_" + s, po, (0.030 * k * q, 0.026 * k * q))
        pt("pa_" + s, po + d * 0.05 * P["km"], (0.036 * P["km"], 0.017 * P["km"]))   # paume aplatie
        lien("haut", "ep_" + s); lien("ep_" + s, "bm_" + s); lien("bm_" + s, "co_" + s); lien("co_" + s, "am_" + s); lien("am_" + s, "po_" + s); lien("po_" + s, "pa_" + s)
        ha, ge, ch = P["ha_" + s], P["ge_" + s], P["ch_" + s]
        pt("ha_" + s, ha, (0.088 * k * epj, 0.088 * k * epj))
        pt("cm_" + s, ha + (ge - ha) * 0.45, (0.072 * k * epj, 0.074 * k * epj))
        pt("ge_" + s, ge, (0.054 * k * epj, 0.056 * k * epj))
        pt("mo_" + s, ge + (ch - ge) * 0.35 + V((0, 0.008 * k, 0)), (0.056 * k * epj, 0.060 * k * epj))   # mollet
        pt("ch_" + s, ch, (0.040 * k * epj, 0.040 * k * epj))
        lien("bassin", "ha_" + s); lien("ha_" + s, "cm_" + s); lien("cm_" + s, "ge_" + s); lien("ge_" + s, "mo_" + s); lien("mo_" + s, "ch_" + s)
    # profondeur du tronc : la peau seule donne un torse trop plat vu de profil
    for nom in ("bassin", "taille", "poitrine", "haut"):
        rx, ry = ray[noms[nom]]; ray[noms[nom]] = (rx, ry * 1.3)
    ob = peau_squelette("Corps", pts, ar, ray, racine=0)
    return ob

# ------------------------------------------------------------------ main : doigts separes, legerement replies
def main(P, M, s, poing):
    k = P["km"]; po = P["po_" + s]; d = P["dir_" + s]
    pa = po + d * 0.05 * k
    axe = V((0, 0, P["haut"])); n = (axe - pa); n = (n - d * n.dot(d)).normalized()   # vers le corps = cote paume
    lat = d.cross(n).normalized()
    pieces = []
    longueurs = (0.068, 0.078, 0.074, 0.060)
    for i, L in enumerate(longueurs):
        off = (i - 1.5) * 0.017 * k
        base = pa + d * 0.022 * k + lat * off
        pli = math.radians(75 if poing else 32) + i * math.radians(4)
        pts = [base]; dirc = d.copy(); seg = L * k / 3
        for j in range(3):
            dirc = (Quaternion(lat, -pli * (0.6 if j == 0 else 1.0)) @ dirc).normalized() if j else (Quaternion(lat, -pli * 0.4) @ d)
            pts.append(pts[-1] + dirc * seg)
        r0 = 0.0115 * k
        pts.insert(2, pts[1].lerp(pts[2], 0.5)); pts.insert(1, pts[0].lerp(pts[1], 0.5))
        pieces.append(tube(f"Doigt_{s}{i}", pts, [r0, r0 * 0.93, r0 * 1.0, r0 * 0.86, r0 * 0.9, r0 * 0.72], M["peau"], cotes=10))
        pieces.append(sphere(f"Ongle_{s}{i}", pts[-1] - (pts[-1] - pts[-2]).normalized() * r0 * 0.6 - n * r0 * 0.55, (r0 * 0.6, r0 * 0.6, r0 * 0.6), M["ongle"], 10, 6))
    # pouce : part du bas de la paume, vers l'avant
    b = po + d * 0.015 * k + n * 0.012 * k + lat * (-0.03 * k if s == "g" else 0.03 * k) * (1 if lat.y < 0 else -1)
    dpo = (d * 0.5 + V((0, -1, 0)) * 0.7 + n * (0.5 if poing else 0.2)).normalized()
    pts = [b, b + dpo * 0.03 * k, b + dpo * 0.055 * k + d * 0.01 * k]
    pieces.append(tube(f"Pouce_{s}", pts, [0.013 * k, 0.012 * k, 0.010 * k], M["peau"], cotes=8))
    return pieces

# ------------------------------------------------------------------ tete et visage
def tete(P, M, heros):
    R = P["R"]; C = V((0, 0, P["teteC"])); enfant = heros == "arnaud"
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=64, v_segments=40, radius=1.0)
    def bosse(x, y, z, cx, cy, cz, l):   # bosse gaussienne centree en (cx, cy, cz)
        return math.exp(-((x - cx) ** 2 + (y - cy) ** 2 + (z - cz) ** 2) / l)
    for v in bm.verts:
        x, y, z = v.co; av = max(0.0, -y)                                          # av : 1 sur le visage, 0 derriere
        sx = 1.0 - (0.20 if not enfant else 0.13) * max(0.0, -z) ** 1.25            # machoire qui s'affine vers le menton
        sy = 1.0
        if not enfant and z < -0.15: sx = max(sx, 0.88 + 0.06 * bosse(abs(x), y, z, 0.7, -0.2, -0.55, 0.06))   # machoire d'adulte large et carree
        d = 0.0
        d += (0.05 if not enfant else 0.03) * bosse(abs(x), y, z, 0.55, -0.62, -0.02, 0.025)    # pommettes
        d -= 0.045 * bosse(abs(x), y, z, 0.34, -0.86, 0.10, 0.018)                               # orbites : les yeux s'enfoncent
        d -= 0.03 * bosse(abs(x), y, z, 0.86, -0.25, 0.22, 0.04)                                 # tempes
        d += (0.10 if not enfant else 0.05) * bosse(x, y, z, 0.0, -0.78, -0.86, 0.035)           # menton
        if not enfant: d += 0.035 * bosse(abs(x), y, z, 0.33, -0.88, 0.30, 0.03)                 # arcade sourciliere d'adulte
        d += 0.035 * bosse(x, y, z, 0.0, -0.80, 0.45, 0.10) * (0.6 if not enfant else 1.0)       # front (bombe chez l'enfant)
        d += 0.06 * bosse(x, y, z, 0.0, 0.75, 0.15, 0.15)                                         # occiput
        d -= 0.025 * bosse(abs(x), y, z, 0.42, -0.80, -0.48, 0.03)                               # creux sous les joues, de chaque cote de la bouche
        if y < 0 and z > 0.25: sy -= 0.04 * av * (z - 0.25)                                       # front moins rond vu de profil
        r = 1.0 + d
        v.co = V((x * sx * r * (0.90 if not enfant else 0.97), y * sy * r * (1.02 if not enfant else 1.0), z * r * (1.13 if not enfant else 1.06)))
    bmesh.ops.transform(bm, matrix=Matrix.Translation(C) @ Matrix.Scale(R, 4), verts=bm.verts)
    crane = nouvel_objet("Tete", bm); crane.data.materials.append(M["peau"]); lisse(crane)
    sd = crane.modifiers.new("L", "SUBSURF"); sd.levels = 1; appliquer(crane)
    pieces = [crane]
    bvh = BVHTree.FromObject(crane, bpy.context.evaluated_depsgraph_get())
    def surface(x, z):   # point de la surface du visage vu de face
        hit = bvh.ray_cast(C + V((x, -2 * R, z)), V((0, 1, 0)))
        return hit[0] if hit[0] else C + V((x, -R, z))
    # yeux : plus petits que le premier jet, poses dans les orbites
    re = R * (0.165 if enfant else 0.125)
    for s in (1, -1):
        surf = surface(s * 0.35 * R, 0.08 * R)
        ce = surf + V((0, re * 0.72, 0))
        dirv = V((s * 0.10, -1, 0.02)).normalized()
        pieces.append(sphere("Oeil", ce, (re, re, re), M["blanc"], 24, 16))
        q = V((0, -1, 0)).rotation_difference(dirv)
        pieces.append(sphere("Iris", ce + dirv * re * 0.82, (re * 0.58, re * 0.22, re * 0.58), M["iris"], 24, 12, rot=q))
        pieces.append(sphere("Pupille", ce + dirv * re * 0.94, (re * 0.26, re * 0.10, re * 0.26), M["pupille"], 16, 8, rot=q))
        pieces.append(sphere("Reflet", ce + dirv * re * 0.99 + V((s * 0.0 - 0.2 * re * s, 0, 0.25 * re)), (re * 0.09, re * 0.04, re * 0.09), M["blanc"], 8, 6))
        # paupiere superieure et inferieure : coques sur l'oeil, l'ouverture en amande
        for haut in (True, False):
            bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=28, v_segments=18, radius=re * 1.07)
            seuil = re * (0.42 if enfant else 0.30)
            if haut: garder = lambda co: co.z > seuil - 0.12 * re * (co.x * s / re) and co.y < re * 0.5
            else: garder = lambda co: co.z < -re * (0.62 if enfant else 0.55) and co.y < re * 0.3
            bmesh.ops.delete(bm, geom=[v for v in bm.verts if not garder(v.co)], context="VERTS")
            bmesh.ops.rotate(bm, verts=bm.verts, cent=V(), matrix=Matrix.Rotation(math.radians(-6 * s), 3, "Y"))
            bmesh.ops.translate(bm, verts=bm.verts, vec=ce)
            pl = nouvel_objet("Paupiere", bm); pl.data.materials.append(M["peau"]); lisse(pl)
            so = pl.modifiers.new("E", "SOLIDIFY"); so.thickness = re * (0.09 if haut else 0.06); appliquer(pl); pieces.append(pl)
        # cils : bord sombre de la paupiere superieure
        cp = [ce + V((s * re * 0.95 * math.cos(a), -re * 1.02 * math.sin(a) - re * 0.02, re * (0.42 if enfant else 0.30) + re * 0.05 * math.sin(a))) for a in [math.radians(t) for t in (15, 50, 90, 130, 165)]]
        pieces.append(tube("Cils", cp, [re * 0.03, re * 0.055, re * 0.06, re * 0.05, re * 0.025], M["pupille"], cotes=6))
        # sourcil : plus epais vers le nez, arque, un peu releve (air eveille)
        bpts = []
        for i in range(8):
            t = i / 7; x = s * (0.15 + 0.32 * t) * R; z = (0.31 + (0.08 if enfant else 0.06) * math.sin(math.pi * t ** 0.8) - 0.03 * t) * R
            bpts.append(surface(x, z) + V((0, -0.012 * R, 0)))
        ep_s = 1.0 if enfant else 1.25
        pieces.append(tube("Sourcil", bpts, [R * r * ep_s for r in (0.030, 0.036, 0.036, 0.034, 0.030, 0.025, 0.019, 0.012)], M["cheveux"], cotes=8))
        # oreille : coquille, rebord (helix) et creux
        hit = bvh.ray_cast(C + V((s * 2 * R, 0.0, -0.06 * R)), V((-s, 0, 0)))
        oc = (hit[0] if hit[0] else C + V((s * 0.9 * R, 0.05 * R, -0.06 * R))) + V((s * 0.02 * R, 0, 0))
        rq = Quaternion(V((0, 0, 1)), math.radians(-32 * s)) @ Quaternion(V((1, 0, 0)), math.radians(-10))   # pavillon tourne vers l'avant : visible de face
        oc = oc + V((0, 0.06 * R, 0))
        pieces.append(sphere("Oreille", oc, (0.085 * R, 0.17 * R, 0.25 * R), M["peau"], 20, 12, rot=rq))
        hp = [oc + rq @ V((s * 0.05 * R, 0.17 * R * math.sin(a), 0.25 * R * math.cos(a))) * 0.92 for a in [math.radians(t) for t in (-40, 0, 40, 80, 120, 160)]]
        pieces.append(tube("Helix", hp, 0.028 * R, M["peau"], cotes=8))
        pieces.append(sphere("OreilleCreux", oc + V((s * 0.05 * R, -0.01 * R, 0)), (0.03 * R, 0.09 * R, 0.14 * R), M["joue"], 16, 10, rot=rq))
        # joue rosee, discrete
        if enfant: pieces.append(sphere("Joue", surface(s * 0.50 * R, -0.22 * R) + V((0, 0.06 * R, 0)), (0.12 * R, 0.06 * R, 0.08 * R), M["joue"], 16, 10))
    # nez : arete, bout, ailes et narines
    racine = surface(0, 0.12 * R); bout = surface(0, -0.16 * R)
    sail = (0.10 if enfant else 0.19) * R
    arete = [racine + V((0, -0.01 * R, 0)), racine.lerp(bout, 0.5) + V((0, -sail * 0.55, 0)), bout + V((0, -sail, 0.02 * R))]
    pieces.append(tube("Arete", arete, [0.045 * R, 0.05 * R, 0.065 * R], M["peau"], cotes=10))
    pieces.append(sphere("Nez", bout + V((0, -sail * 0.82, -0.01 * R)), (0.075 * R, 0.075 * R, 0.07 * R) if enfant else (0.075 * R, 0.08 * R, 0.08 * R), M["peau"], 20, 12))
    for s in (1, -1):
        pieces.append(sphere("Aile", bout + V((s * 0.075 * R, -sail * 0.35, -0.03 * R)), (0.045 * R, 0.06 * R, 0.045 * R), M["peau"], 14, 10))
        pieces.append(sphere("Narine", bout + V((s * 0.04 * R, -sail * 0.55, -0.075 * R)), (0.022 * R, 0.03 * R, 0.012 * R), M["bouche"], 10, 6))
    # bouche : levres en relief, ligne sombre entre les deux, coins un peu releves (sourire)
    lg = (0.22 if enfant else 0.28) * R; zb = -0.42 * R
    def ligne(dz, creux, n=11):
        return [surface(t * lg, zb + dz + creux * t * t) for t in [(i / (n - 1)) * 2 - 1 for i in range(n)]]
    pts = [p + V((0, -0.004 * R, 0)) for p in ligne(0, 0.06 * R)]
    pieces.append(tube("Bouche", pts, [0.012 * R] + [0.016 * R] * 9 + [0.012 * R], M["bouche"], cotes=8))
    lh = [p + V((0, -0.012 * R, 0)) for p in ligne(0.04 * R, 0.035 * R, 9)]
    pieces.append(tube("LevreHaut", lh, [R * r for r in (0.008, 0.018, 0.026, 0.030, 0.028, 0.030, 0.026, 0.018, 0.008)], M["levre"], cotes=10))
    lb = [p + V((0, -0.012 * R, 0)) for p in ligne(-0.05 * R, 0.07 * R, 7)]
    pieces.append(tube("LevreBas", lb, [R * r for r in (0.010, 0.026, 0.036, 0.040, 0.036, 0.026, 0.010)], M["levre"], cotes=10))
    pieces += cheveux(P, M, heros, C, R, crane)
    return pieces

def cheveux(P, M, heros, C, R, crane):
    """Calotte fine et sombre, puis des meches modelees une a une (epaisseur, pointes) qui suivent le crane."""
    enfant = heros == "arnaud"
    sx, sy, sz = (0.97, 1.0, 1.06) if enfant else (0.90, 1.02, 1.13)
    def coupe(x, y, z):   # hauteur (sur la sphere unite) sous laquelle il n'y a plus de cheveux
        h = math.hypot(x, y) or 1e-6; c = -y / h
        if enfant:
            if c > 0.55 and abs(x) < 0.72: return 0.40
            if c > 0: return 0.40 - 0.42 * (1 - c / 0.55) ** 0.8 if c < 0.55 else 0.40
            return -0.02 - 0.42 * (-c) ** 1.2
        if c > 0.3: return 0.56 - 0.05 * (1 - c)
        if c > -0.2: return 0.28 - 0.25 * (0.3 - c)
        return 0.15 - 0.45 * (-c - 0.2)
    def vers_monde(u, h):   # u : direction unite, h : hauteur au-dessus du crane (en R)
        return C + V((u.x * sx, u.y * sy, u.z * sz)) * R * (1.0 + 0.06 + h)
    # calotte sombre sous les meches : rien ne laisse voir le crane
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=64, v_segments=32, radius=1.0)
    bmesh.ops.delete(bm, geom=[v for v in bm.verts if v.co.z < coupe(*v.co) + 0.02], context="VERTS")
    for v in bm.verts: v.co = vers_monde(v.co.normalized(), 0.0) - C
    bmesh.ops.translate(bm, verts=bm.verts, vec=C)
    cal = nouvel_objet("Cheveux", bm); cal.data.materials.append(M["cheveuxF"] if enfant else M["cheveux"]); lisse(cal)
    if not enfant:   # adulte : cheveux courts, la coque fait le volume et les meches fines le peignage
        for v in cal.data.vertices: v.co = C + (v.co - C) * 1.025
    so = cal.modifiers.new("E", "SOLIDIFY"); so.thickness = R * (0.03 if enfant else 0.06); so.offset = -1; appliquer(cal)
    pieces = [cal]
    rnd = random.Random(7 if enfant else 11)
    # centre de l'epi : sommet arriere pour l'enfant, raie a gauche pour l'adulte
    epi = V((0.05, 0.35, 0.94)).normalized() if enfant else V((0.35, -0.1, 0.93)).normalized()
    def ruban(nom, pts, larg, ep, bout, m):
        """Meche plate : section en ellipse (large sur le cote, fine vers l'exterieur), pointe au bout (bout : largeur finale)."""
        bm = bmesh.new(); rangs = []; nc = 8
        for i, p in enumerate(pts):
            t = (pts[min(i + 1, len(pts) - 1)] - pts[max(i - 1, 0)]).normalized(); nr = (p - C).normalized()
            cote = t.cross(nr).normalized(); haut = cote.cross(t).normalized()
            f = i / (len(pts) - 1); w = larg * (1 - (1 - bout) * f ** 1.8); e = ep * (1 - 0.6 * f)
            rangs.append([bm.verts.new(p + cote * w * math.cos(2 * math.pi * k / nc) + haut * e * math.sin(2 * math.pi * k / nc)) for k in range(nc)])
        for i in range(len(rangs) - 1):
            for k in range(nc): bm.faces.new((rangs[i][k], rangs[i][(k + 1) % nc], rangs[i + 1][(k + 1) % nc], rangs[i + 1][k]))
        for an, p in ((rangs[0], pts[0]), (rangs[-1], pts[-1])):
            c = bm.verts.new(p)
            for k in range(nc): bm.faces.new((an[k], an[(k + 1) % nc], c) if an is rangs[-1] else (an[(k + 1) % nc], an[k], c))
        ob = nouvel_objet(nom, bm); ob.data.materials.append(m); lisse(ob)
        return ob
    def flux(u):   # direction de coiffage a la surface
        if enfant:
            d = u - epi * u.dot(epi)   # rayonne depuis l'epi
            if -u.y > 0.25: d = d.lerp(V((0, -0.35, -1)), 0.55)   # le devant retombe en frange
        else:
            d = V((-1.0, 0.25, -0.15)) if u.x < 0.35 else V((1.0, 0.2, -0.4))   # de la raie vers la droite, l'autre cote retombe
            d = d.lerp(V((0, 1, -0.6)), max(0.0, u.y) * 0.9)                    # vers la nuque derriere
        d = d - u * d.dot(u)
        return d.normalized() if d.length > 1e-6 else V((0, 1, 0))
    n = 230 if enfant else 280
    L0 = (0.75 if enfant else 0.70)
    for i in range(n):
        # point de depart : repartition uniforme sur la zone chevelue (Fibonacci)
        zz = 1 - (i + 0.5) / n * (1.35 if enfant else 1.15); a = i * 2.39996 + rnd.uniform(-0.15, 0.15)
        rr = math.sqrt(max(0.0, 1 - zz * zz)); u = V((rr * math.cos(a), rr * math.sin(a), zz)).normalized()
        if u.z < coupe(*u) + 0.05: continue
        pts = []; larg = R * (rnd.uniform(0.07, 0.10) if enfant else rnd.uniform(0.04, 0.055))
        long_ = L0 * rnd.uniform(0.75, 1.15); pas = long_ / 7
        for j in range(8):
            t = j / 7
            pts.append(vers_monde(u, (0.008 + 0.018 * math.sin(math.pi * min(1, t * 1.2)) if enfant else 0.028 + 0.008 * math.sin(math.pi * t) - 0.02 * t ** 3) + 0.0004 * i / n))
            u2 = (u + flux(u) * pas + V((rnd.uniform(-1, 1), rnd.uniform(-1, 1), rnd.uniform(-1, 1))) * pas * 0.12).normalized()
            if u2.z < coupe(*u2) - (0.0 if enfant else 0.03):   # coupe nette : la frange s'arrete droit au-dessus des sourcils
                if enfant and -u2.y > 0.5 and abs(u2.x) < 0.72:
                    u2 = (u2 + V((0, 0, coupe(*u2) - u2.z))).normalized()
                    pts.append(vers_monde(u2, 0.02)); break
                break
            u = u2
        if len(pts) < 3: continue
        frange = enfant and -pts[-1].y + C.y > 0.6 * R and pts[-1].z < C.z + 0.5 * R
        ob = ruban(f"Meche{i}", pts, larg, R * (0.022 if enfant else 0.014), 0.55 if frange else 0.06, M["cheveux"] if (i % 3 or not enfant) else M["cheveuxC"])
        pieces.append(ob)
    if enfant:   # quelques meches libres qui se soulevent a l'epi et sur la frange
        for j, (az, el, lv) in enumerate(((2.8, 1.15, 0.10), (3.3, 1.12, 0.12), (3.0, 1.2, 0.08), (-0.25, 0.55, 0.03), (0.35, 0.52, 0.03))):
            u = V((math.sin(az) * math.cos(el), -math.cos(az) * math.cos(el), math.sin(el))).normalized()
            p0 = vers_monde(u, 0.02); dirm = (flux(u) + u * 0.8).normalized()
            p1 = p0 + dirm * R * 0.16; p2 = p1 + (flux(u) - u * 0.2).normalized() * R * 0.10 + V((0, 0, R * lv))
            pieces.append(tube(f"MecheLibre{j}", [p0, p1, p2], [R * 0.035, R * 0.022, R * 0.004], M["cheveux"], cotes=6))
    return pieces

# ------------------------------------------------------------------ vetements
def enveloppe(nom, ob_base, centre, axe, rayon, hauteur, m, decal, seg=48, evase=0.0):
    """Anneau de tissu colle a la surface (col, poignet, ceinture), avec epaisseur."""
    bm = bmesh.new()
    bmesh.ops.create_cone(bm, cap_ends=False, cap_tris=False, segments=seg, radius1=rayon * (1 + evase), radius2=rayon, depth=hauteur)
    for i in range(2): bmesh.ops.subdivide_edges(bm, edges=[e for e in bm.edges if abs(e.verts[0].co.z - e.verts[1].co.z) > 1e-6], cuts=1)
    q = V((0, 0, 1)).rotation_difference(axe)
    bmesh.ops.transform(bm, matrix=Matrix.Translation(centre) @ q.to_matrix().to_4x4(), verts=bm.verts)
    ob = nouvel_objet(nom, bm); ob.data.materials.append(m); lisse(ob)
    sw = ob.modifiers.new("Colle", "SHRINKWRAP"); sw.target = ob_base; sw.offset = decal; sw.wrap_method = "NEAREST_SURFACEPOINT"
    so = ob.modifiers.new("E", "SOLIDIFY"); so.thickness = decal * 0.9; so.offset = 1
    sd = ob.modifiers.new("L", "SUBSURF"); sd.levels = 1
    appliquer(ob)
    return ob

def bande_rayee(nom, bvh, chemin, largeur, epaisseur, mats, bandes=5):
    """Bande posee sur la surface (bretelle), rayee dans sa longueur."""
    bm = bmesh.new(); lignes = []
    for i, p in enumerate(chemin):
        loc, nrm, _, _ = bvh.find_nearest(p)
        t = (chemin[min(i + 1, len(chemin) - 1)] - chemin[max(i - 1, 0)]).normalized()
        cote = nrm.cross(t).normalized()
        base = loc + nrm * epaisseur * 0.6
        lignes.append([(base + cote * (j / bandes - 0.5) * largeur, nrm) for j in range(bandes + 1)])
    vs = [[(bm.verts.new(p), bm.verts.new(p + n * epaisseur)) for p, n in l] for l in lignes]
    for m in mats: pass
    for i in range(len(vs) - 1):
        for j in range(bandes):
            a, b, c, d = vs[i][j], vs[i][j + 1], vs[i + 1][j + 1], vs[i + 1][j]
            f = bm.faces.new((a[1], b[1], c[1], d[1])); f.material_index = j % 2
            f = bm.faces.new((d[0], c[0], b[0], a[0])); f.material_index = j % 2
        for j in (0, bandes):
            a, d = vs[i][j], vs[i + 1][j]
            f = bm.faces.new((a[0], d[0], d[1], a[1]) if j == 0 else (a[1], d[1], d[0], a[0])); f.material_index = 0
    ob = nouvel_objet(nom, bm)
    for m in mats: ob.data.materials.append(m)
    lisse(ob); return ob

def vetements(P, M, heros, corps_ob):
    k = P["k"]; pieces = []
    dg = bpy.context.evaluated_depsgraph_get(); bvh = BVHTree.FromObject(corps_ob, dg)
    me = corps_ob.data
    # couleurs du corps par region : peau (cou, paumes), haut (torse, bras), bas (jambes, bassin)
    for m in (M["peau"], M["haut"], M["bas"], M["chaussure"]): me.materials.append(m)
    taille = P["taille"] - (0.035 if heros == "arnaud" else 0.0) * k
    for p in me.polygons:
        c = p.center
        po = min((c - P["po_g"]).length, (c - P["po_d"]).length)
        bras = min(seg_dist(c, P["co_g"], P["po_g"])[0], seg_dist(c, P["co_d"], P["po_d"])[0])
        if c.z > P["cou0"] + 0.012 * k: p.material_index = 0
        elif po < 0.09 * k and ((c - P["po_g"]).dot(P["dir_g"]) > 0.004 * k or (c - P["po_d"]).dot(P["dir_d"]) > 0.004 * k): p.material_index = 0
        elif c.z < P["cheville"] + 0.03 * k: p.material_index = 3
        elif c.z < taille and bras > 0.07 * k: p.material_index = 2
        else: p.material_index = 1
    # plis : pli de pantalon devant, plis aux genoux et aux coudes, plis a la taille
    for v in me.vertices:
        c = v.co; n = v.normal; dep = 0.0
        for s in ("g", "d"):
            dj, tj = seg_dist(c, P["ha_" + s], P["ch_" + s])
            if dj < 0.12 * k and c.z < taille:
                ax = P["ha_" + s] + (P["ch_" + s] - P["ha_" + s]) * tj; rd = (c - ax); rd.z = 0
                if rd.length > 1e-6:
                    devant = -rd.normalized().y
                    dep += 0.0035 * k * math.exp(-((devant - 1.0) ** 2) / 0.004)                     # pli repasse
                    dg_ = (c.z - P["ge_" + s].z) / (0.06 * k)
                    dep += 0.003 * k * math.exp(-dg_ * dg_) * math.sin(c.z / (0.012 * k)) * max(0, -devant * 0.5 + 0.5)
                    if c.z < P["cheville"] + 0.10 * k: dep += 0.0025 * k * math.sin(c.z / (0.009 * k) + rd.x * 200)
            db, tb = seg_dist(c, P["ep_" + s], P["po_" + s])
            if db < 0.08 * k:
                de = (c - P["co_" + s]).length / (0.05 * k)
                dep += 0.0025 * k * math.exp(-de * de) * math.sin(c.z / (0.008 * k) + c.x * 300)
        if abs(c.z - taille) < 0.05 * k and seg_dist(c, V((0, 0, P["bassin"])), V((0, 0, P["poitrine"])))[0] < 0.2 * k:
            dep += 0.002 * k * math.sin(math.atan2(c.x, -c.y) * 14) * (1 - abs(c.z - taille) / (0.05 * k))
        v.co = c + n * dep
    # col
    col = enveloppe("Col", corps_ob, V((0, 0.005 * k, P["cou0"] + 0.006 * k)), V((0, 0.12, 1)).normalized(), 0.064 * k, 0.034 * k, M["haut"], 0.008 * k, evase=0.25)
    pieces.append(col)
    for s in (1, -1):   # pointes du col
        a = V((s * 0.012 * k, -0.062 * k, P["cou0"] - 0.002 * k)); b = V((s * 0.05 * k, -0.06 * k, P["cou0"] + 0.012 * k)); c = V((s * 0.03 * k, -0.075 * k, P["cou0"] - 0.045 * k))
        bm = bmesh.new(); vv = [bm.verts.new(p) for p in (a, b, c)]; bm.faces.new(vv)
        ob = nouvel_objet("PointeCol", bm); ob.data.materials.append(M["haut"])
        sw = ob.modifiers.new("C", "SHRINKWRAP"); sw.target = corps_ob; sw.offset = 0.012 * k
        sb = ob.modifiers.new("S", "SUBDIVIDE" if False else "SUBSURF"); sb.levels = 2; sb.subdivision_type = "SIMPLE"
        so = ob.modifiers.new("E", "SOLIDIFY"); so.thickness = 0.004 * k
        appliquer(ob); lisse(ob); pieces.append(ob)
    # poignets et ceinture de pantalon
    for s in ("g", "d"):
        pieces.append(enveloppe("Poignet", corps_ob, P["po_" + s] - P["dir_" + s] * 0.012 * k, P["dir_" + s], 0.034 * k, 0.022 * k, M["haut"], 0.004 * k))
        pieces.append(enveloppe("Ourlet", corps_ob, P["ch_" + s] + V((0, 0, 0.045 * k)), V((0, 0, 1)), 0.05 * k, 0.03 * k, M["bas"], 0.004 * k, evase=0.15))
    pieces.append(enveloppe("Taille", corps_ob, V((0, -0.004 * k, taille)), V((0, 0, 1)), 0.15 * k, 0.03 * k, M.get("ceinture", M["bas"]), 0.006 * k, seg=64))
    # boutons sur le devant
    nb = 4 if heros == "arnaud" else 5
    zs = [P["cou0"] - 0.05 * k - i * (P["cou0"] - 0.05 * k - taille - 0.03 * k) / (nb - 1 + (0 if heros == "arnaud" else 0)) for i in range(nb)]
    for z in zs:
        hit = bvh.ray_cast(V((0, -1.0, z)), V((0, 1, 0)))
        if hit[0]:
            q = V((0, 0, 1)).rotation_difference(hit[1])
            bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=16, radius1=0.0075 * k, radius2=0.0065 * k, depth=0.004 * k)
            bmesh.ops.transform(bm, matrix=Matrix.Translation(hit[0] + hit[1] * 0.004 * k) @ q.to_matrix().to_4x4(), verts=bm.verts)
            ob = nouvel_objet("Bouton", bm); ob.data.materials.append(M["bouton"]); pieces.append(ob)
    if heros != "arnaud":   # boucle de ceinture doree
        hit = bvh.ray_cast(V((0, -1.0, taille)), V((0, 1, 0)))
        if hit[0]:
            ob = sphere("Boucle", hit[0] + V((0, -0.012, 0)), (0.03, 0.008, 0.022), M["boucle"], 16, 8); pieces.append(ob)
    else:   # bretelles rayees noir et blanc : de la taille devant, par-dessus l'epaule, jusqu'a la taille derriere
        for s in (1, -1):
            ch = []
            for i in range(25):
                t = i / 24
                if t < 0.5:
                    u = t / 0.5; x = s * (0.065 + 0.03 * u) * k; z = taille + (P["haut"] + 0.03 * k - taille) * u; y = -0.3
                else:
                    u = (t - 0.5) / 0.5; x = s * (0.095 - 0.055 * u) * k; z = P["haut"] + 0.03 * k - (P["haut"] + 0.03 * k - taille) * u; y = 0.3
                ch.append(V((x, y, z)))
            # les points devant/derriere sont ramenes sur la surface par projection
            surf = []
            for p in ch:
                d = V((0, 1 if p.y < 0 else -1, 0)); hit = bvh.ray_cast(V((p.x, -1.0 if p.y < 0 else 1.0, p.z)), d)
                surf.append(hit[0] if hit[0] else p)
            # au sommet de l'epaule, on passe par-dessus
            for i in range(10, 15):
                p = surf[i]; hit = bvh.ray_cast(V((p.x, (i - 12) * 0.02 * k, P["haut"] + 0.3)), V((0, 0, -1)))
                if hit[0]: surf[i] = hit[0]
            pieces.append(bande_rayee("Bretelle", bvh, surf, 0.036 * k, 0.004 * k, [M["bretNoir"], M["bretBlanc"]], bandes=5))
            for j in (0, len(surf) - 1):   # pinces metalliques
                pieces.append(sphere("Pince", surf[j] + V((0, -0.006 if j == 0 else 0.006, 0.012 * k)), (0.012 * k, 0.004 * k, 0.010 * k), M["bouton"], 12, 8))
    # chaussures
    for s in ("g", "d"):
        ch = P["ch_" + s]; sg = 1 if s == "g" else -1
        c = V((ch.x + sg * 0.005 * k, -0.045 * k, 0.045 * k))
        bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=32, v_segments=16, radius=1.0)
        for v in bm.verts:
            x, y, z = v.co; v.co = V((x * 0.058 * k * (1 + 0.15 * max(0, -y)), y * 0.13 * k, max(z, -0.7) * 0.06 * k * (0.7 + 0.3 * max(0, y + 0.3))))
        bmesh.ops.translate(bm, verts=bm.verts, vec=c)
        ob = nouvel_objet("Chaussure", bm); ob.data.materials.append(M["chaussure"]); lisse(ob)
        sd = ob.modifiers.new("L", "SUBSURF"); sd.levels = 1; appliquer(ob); pieces.append(ob)
        bm = bmesh.new(); bmesh.ops.create_cube(bm, size=1.0)
        bmesh.ops.transform(bm, matrix=Matrix.Translation(c + V((0, 0.0, -0.036 * k))) @ Matrix.Diagonal((0.10 * k, 0.225 * k, 0.014 * k, 1)), verts=bm.verts)
        ob = nouvel_objet("Semelle", bm); ob.data.materials.append(M["semelle"])
        bv = ob.modifiers.new("B", "BEVEL"); bv.width = 0.005 * k; bv.segments = 3; appliquer(ob); pieces.append(ob)
        if heros != "arnaud":   # tige de botte
            pieces.append(enveloppe("Botte", corps_ob, ch + V((0, 0, 0.07 * k)), V((0, 0, 1)), 0.05 * k, 0.12 * k, M["chaussure"], 0.006 * k, evase=0.1))
    return pieces

# ------------------------------------------------------------------ fusil laser de dessin anime (main droite)
def echarpe(P, M):
    """Echarpe jaune du heros d'origine : un tour autour du cou, noeud derriere, une queue qui flotte (3 os)."""
    k = P["k"]; z0 = P["cou0"] + 0.004 * k; pieces = []
    pts = []
    for i in range(25):
        a = 2 * math.pi * i / 24 + math.pi / 2   # depart derriere
        pts.append(V((math.cos(a) * 0.082 * k, math.sin(a) * 0.078 * k + 0.004 * k, z0 + 0.008 * k * math.sin(a * 2))))
    pieces.append(tube("EcharpeTour", pts, 0.026 * k, M["echarpe"], cotes=12, fermer=False))
    pieces.append(sphere("EcharpeNoeud", V((0.02 * k, 0.088 * k, z0 - 0.008 * k)), (0.035 * k, 0.03 * k, 0.03 * k), M["echarpe"], 16, 10))
    # queue : ruban qui suit les os echarpe_1..3
    chemin = P["echarpe_chemin"]
    bm = bmesh.new(); rangs = []
    n = 13
    for i in range(n):
        t = i / (n - 1); f = t * (len(chemin) - 1); j = min(int(f), len(chemin) - 2); c = chemin[j].lerp(chemin[j + 1], f - j)
        l = 0.040 * k * (1 - 0.15 * t)
        rangs.append([bm.verts.new(c + V((-l + 0.02 * k * math.sin(t * 7), 0, 0))), bm.verts.new(c + V((0, 0.006 * k * math.sin(t * 9), 0))), bm.verts.new(c + V((l + 0.02 * k * math.sin(t * 7), 0, 0)))])
    for i in range(n - 1):
        for a in range(2): bm.faces.new((rangs[i][a], rangs[i][a + 1], rangs[i + 1][a + 1], rangs[i + 1][a]))
    for r in rangs[-1:]:   # franges au bout
        pass
    ob = nouvel_objet("EcharpeQueue", bm); ob.data.materials.append(M["echarpe"])
    so = ob.modifiers.new("E", "SOLIDIFY"); so.thickness = 0.010 * k; so.offset = 0
    sd = ob.modifiers.new("L", "SUBSURF"); sd.levels = 2
    appliquer(ob); lisse(ob); pieces.append(ob)
    return pieces

def fusil(P, M):
    k = P["k"]; po = P["po_d"]; d = P["dir_d"]
    prise = po + d * 0.07 * k
    avant = d.copy()   # le canon prolonge la main : bras tendu pour viser, il pointe droit devant
    pieces = []
    o = prise + V((0, 0, 0.0)) - avant * 0.02
    corps_c = [o + avant * t for t in (-0.06, -0.02, 0.06, 0.13)]
    pieces.append(tube("FusilCorps", corps_c, [0.022, 0.03, 0.03, 0.024], M["fusil"], cotes=16))
    canon = [corps_c[-1] + avant * t for t in (0.0, 0.05, 0.09)]
    pieces.append(tube("FusilCanon", canon, [0.012, 0.011, 0.011], M["fusilMetal"], cotes=12))
    pieces.append(sphere("FusilBout", canon[-1] + avant * 0.012, (0.02, 0.02, 0.02), M["fusilLueur"], 16, 10))
    for t in (0.02, 0.06):
        pieces.append(enveloppe_simple("FusilAnneau", o + avant * t, avant, 0.031, 0.005, M["fusilLueur"]))
    dos = V((0, 1, 0)); haut = avant.cross(dos).normalized()
    if haut.dot(V((0, -1, 0))) < 0 and haut.z < 0: haut = -haut
    pieces.append(sphere("FusilViseur", o + avant * 0.03 - dos * 0.03, (0.012, 0.012, 0.012), M["fusilMetal"], 12, 8))
    poignee = [o, o + dos * 0.035 - avant * 0.01, o + dos * 0.06 - avant * 0.02]
    pieces.append(tube("FusilPoignee", poignee, [0.016, 0.017, 0.015], M["fusil"], cotes=10))
    return pieces

def enveloppe_simple(nom, centre, axe, rayon, epaisseur, m):
    bm = bmesh.new(); bmesh.ops.create_circle(bm, cap_ends=False, segments=24, radius=rayon)
    bm2 = bm; ob = None
    q = V((0, 0, 1)).rotation_difference(axe)
    bmesh.ops.transform(bm, matrix=Matrix.Translation(centre) @ q.to_matrix().to_4x4(), verts=bm.verts)
    pts = [v.co.copy() for v in bm.verts]; bm.free()
    pts.append(pts[0])
    return tube(nom, pts, epaisseur, m, cotes=8, fermer=False)

# ------------------------------------------------------------------ squelette et poids
OS = ["bassin", "colonne", "poitrine", "cou", "tete", "clavicule_g", "bras_g", "avantbras_g", "main_g",
      "clavicule_d", "bras_d", "avantbras_d", "main_d", "cuisse_g", "jambe_g", "pied_g", "orteils_g",
      "cuisse_d", "jambe_d", "pied_d", "orteils_d"]

def squelette(P, heros_echarpe=False):
    k = P["k"]
    arm = bpy.data.armatures.new("Squelette"); ob = bpy.data.objects.new("Squelette", arm)
    bpy.context.collection.objects.link(ob); bpy.context.view_layer.objects.active = ob
    bpy.ops.object.mode_set(mode="EDIT")
    E = arm.edit_bones
    def os_(nom, a, b, parent=None):
        e = E.new(nom); e.head = a; e.tail = b; e.roll = 0.0
        if parent: e.parent = E[parent]; e.use_connect = False
        return e
    os_("racine", V((0, 0, 0)), V((0, 0.0, 0.15 * k)))
    os_("bassin", V((0, 0, P["bassin"])), V((0, 0, P["taille"])), "racine")
    os_("colonne", V((0, 0, P["taille"])), V((0, 0, P["poitrine"])), "bassin")
    os_("poitrine", V((0, 0, P["poitrine"])), V((0, 0, P["cou0"])), "colonne")
    os_("cou", V((0, 0, P["cou0"])), V((0, 0, P["cou1"])), "poitrine")
    os_("tete", V((0, 0, P["cou1"])), V((0, 0, P["teteC"] + P["R"])), "cou")
    for s in ("g", "d"):
        sg = 1 if s == "g" else -1
        os_("clavicule_" + s, V((sg * 0.03 * k, 0, P["haut"])), P["ep_" + s], "poitrine")
        os_("bras_" + s, P["ep_" + s], P["co_" + s], "clavicule_" + s)
        os_("avantbras_" + s, P["co_" + s], P["po_" + s], "bras_" + s)
        os_("main_" + s, P["po_" + s], P["po_" + s] + P["dir_" + s] * 0.12 * k, "avantbras_" + s)
        os_("cuisse_" + s, P["ha_" + s], P["ge_" + s], "bassin")
        os_("jambe_" + s, P["ge_" + s], P["ch_" + s], "cuisse_" + s)
        os_("pied_" + s, P["ch_" + s], P["or_" + s], "jambe_" + s)
        os_("orteils_" + s, P["or_" + s], P["or_" + s] + V((0, -0.06 * k, 0)), "pied_" + s)
    if heros_echarpe:
        ch = P["echarpe_chemin"]
        for i in range(3): os_(f"echarpe_{i + 1}", ch[i], ch[i + 1], "poitrine" if i == 0 else f"echarpe_{i}")
    bpy.ops.object.mode_set(mode="OBJECT")
    return ob

def peser(ob, arm, rigides, restreints=None):
    """Poids par distance aux os (3 os au plus par sommet) ; les pieces rigides suivent un seul os."""
    segs = {b.name: (b.head_local.copy(), b.tail_local.copy()) for b in arm.data.bones if b.name != "racine"}
    for n in segs: ob.vertex_groups.new(name=n)
    G = {g.name: g for g in ob.vertex_groups}
    rig = {}
    for nom_os, idx in rigides.items():
        for i in idx: rig[i] = nom_os
    res = {}
    for os_ok, idx in (restreints or {}).items():
        for i in idx: res[i] = os_ok
    for v in ob.data.vertices:
        if v.index in rig: G[rig[v.index]].add([v.index], 1.0, "REPLACE"); continue
        ds = []
        for n, (a, b) in segs.items():
            if (v.index in res) != n.startswith("echarpe") : continue
            if n.startswith("orteils") or n.startswith("clavicule"): pass
            d, t = seg_dist(v.co, a, b); ds.append((d, n))
        ds.sort(); top = ds[:3]
        ws = [(1.0 / (d * d + 1e-5)) ** 2 for d, _ in top]; s = sum(ws)
        for (d, n), w in zip(top, ws):
            if w / s > 0.02: G[n].add([v.index], w / s, "REPLACE")
    md = ob.modifiers.new("Squelette", "ARMATURE"); md.object = arm
    ob.parent = arm

# ------------------------------------------------------------------ construction complete
def construire(heros, mains_separees=False):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    enfant = heros == "arnaud"
    P = proportions(enfant); M = palette(heros)
    corps_ob = corps(P, M, heros)
    pieces = vetements(P, M, heros, corps_ob)
    groupes = {"tete": [], "main_g": [], "main_d": [], "pied_g": [], "pied_d": []}
    tete_p = tete(P, M, heros)
    mains = {s: main(P, M, s, poing=(enfant and s == "d")) for s in ("g", "d")}
    armes = fusil(P, M) if enfant else []
    ech = [] if enfant else echarpe(P, M)
    # reunion en un seul maillage, en notant les sommets des pieces rigides
    tous = [corps_ob]; rigide_de = {}
    for p in tete_p: tous.append(p); rigide_de[p.name] = "tete"
    for s in ("g", "d"):
        for p in mains[s]: tous.append(p); rigide_de[p.name] = "main_" + s
    for p in armes: tous.append(p); rigide_de[p.name] = "main_d"
    for p in ech:
        tous.append(p)
        if p.name != "EcharpeQueue": rigide_de[p.name] = "cou"
    for p in pieces:
        tous.append(p)
        if p.name.startswith(("Chaussure", "Semelle")):
            rigide_de[p.name] = "pied_g" if sum(v.co.x for v in p.data.vertices) > 0 else "pied_d"
    # Préparer les raccords sans changer le dépliage des anciennes textures.
    corrections = {}
    if mains_separees:
        bvh = BVHTree.FromObject(corps_ob,bpy.context.evaluated_depsgraph_get())
        for obj in pieces:
            if not obj.name.startswith('Bretelle'):
                continue
            sens = 1 if obj.data.vertices[0].co.x > 0 else -1
            # Les rayons en éventail enveloppent la courbure de l'épaule.
            points = []
            for i in range(25):
                a = max(0,min(1,(i-7)/10))*math.pi
                x = sens*(.046+.038*min(1,i/11) - .05*max(0,i-14)/10)
                z = .856 - .018*max(0,7-i,i-17)
                direction = V((0,-math.cos(a),math.sin(a)))
                origine = V((x,0,z))+.45*direction
                hit, n, _, _ = bvh.ray_cast(origine,-direction)
                assert hit is not None
                points.append(hit+n*.007)
            # Même topologie que la bande d'origine, UV conservés.
            coords = []
            for i,pt in enumerate(points):
                t = (points[min(i+1,24)]-points[max(i-1,0)]).normalized()
                n = bvh.find_nearest(pt)[1]
                cote = n.cross(t).normalized()
                for j in range(6):
                    for h in (0,.003):
                        coords.append(pt+cote*(j/5-.5)*.028+n*h)
            corrections[obj.name]=coords
        for obj in tete_p:
            if obj.name.startswith("Reflet"):
                centre = sum((v.co for v in obj.data.vertices),V())/len(obj.data.vertices)
                corrections[obj.name]=[centre+(v.co-centre)*1.62+V((0,-.0017,0)) for v in obj.data.vertices]
            if obj.name.startswith("Joue"):
                # Le fard doit affleurer la peau, sans former une bille.
                corrections[obj.name]=[v.co + V((-.004 if v.co.x > 0 else .004,.005,0)) for v in obj.data.vertices]
        for obj in tous:
            if obj.name in corrections:
                g = obj.vertex_groups.new(name="C_"+obj.name)
                g.add(list(range(len(obj.data.vertices))),1,"REPLACE")
    # groupes temporaires pour retrouver les sommets apres la reunion
    for p in tous:
        if p.name in rigide_de:
            g = p.vertex_groups.new(name="R_" + rigide_de[p.name]); g.add(list(range(len(p.data.vertices))), 1.0, "REPLACE")
        if p.name == "EcharpeQueue":
            g = p.vertex_groups.new(name="Q_echarpe"); g.add(list(range(len(p.data.vertices))), 1.0, "REPLACE")
    bpy.ops.object.select_all(action="DESELECT")
    for p in tous: p.select_set(True)
    bpy.context.view_layer.objects.active = corps_ob
    bpy.ops.object.join()
    ob = corps_ob; ob.name = "Arnaud" if enfant else "HerosOrigine"; ob.data.name = ob.name
    rig = {}; restr = {}; deplacements = {}
    for g in list(ob.vertex_groups):
        if g.name.startswith("C_"):
            indices = [v.index for v in ob.data.vertices if any(x.group==g.index for x in v.groups)]
            assert len(indices)==len(corrections[g.name[2:]])
            deplacements.update(zip(indices,corrections[g.name[2:]]))
        if g.name == "Q_echarpe":
            restr["echarpe"] = [v.index for v in ob.data.vertices if any(x.group == g.index and x.weight > 0.5 for x in v.groups)]
        if g.name.startswith("R_"):
            idx = [v.index for v in ob.data.vertices if any(x.group == g.index and x.weight > 0.5 for x in v.groups)]
            rig.setdefault(g.name[2:], []).extend(idx)
    for g in list(ob.vertex_groups): ob.vertex_groups.remove(g)
    # depliage UV (cartes de normales et d'occlusion cuites pour Unreal)
    bpy.context.view_layer.objects.active = ob; bpy.ops.object.mode_set(mode="EDIT"); bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.smart_project(angle_limit=math.radians(60), island_margin=0.004, area_weight=0.0, scale_to_bounds=True)
    bpy.ops.object.mode_set(mode="OBJECT")
    for idx,co in deplacements.items(): ob.data.vertices[idx].co = co
    arm = squelette(P, heros_echarpe=not enfant)
    peser(ob, arm, rig, restr)
    if mains_separees:
        # Conserver les UV cuits du corps. Le visage est sculpté séparément. Paumes et doigts sont
        # remplacés au niveau du poignet, sous les manchettes de la tenue.
        a_retirer = set(rig["main_d"] + rig["main_g"] + rig["tete"])
        bm = bmesh.new()
        bm.from_mesh(ob.data)
        for face in bm.faces:
            if ob.data.materials[face.material_index].name == "Semelle":
                a_retirer.update(v.index for v in face.verts)
        for v in bm.verts:
            for cote in ("d", "g"):
                delta = v.co - P["po_" + cote]
                if delta.length < .145 and delta.dot(P["dir_" + cote]) > .004:
                    a_retirer.add(v.index)
        bmesh.ops.delete(bm, geom=[v for v in bm.verts if v.index in a_retirer], context="VERTS")
        bmesh.ops.triangulate(bm,faces=[face for face in bm.faces if len(face.verts)>4])
        bm.to_mesh(ob.data)
        bm.free()
        ob.data.update()
        # Le drap de la combinaison est carrelé en mètres, sans atlas.
        uv=ob.data.uv_layers.active.data
        for face in ob.data.polygons:
            if ob.data.materials[face.material_index].name != 'CombinaisonRouge':
                continue
            nx,ny,nz=map(abs,face.normal)
            for idx in face.loop_indices:
                v=ob.data.vertices[ob.data.loops[idx].vertex_index].co
                uv[idx].uv=(v.z if nz<max(nx,ny) else v.x, v.x if ny>max(nx,nz) else v.y)
    return ob, arm, P

def exporter(ob, arm, chemin, anim):
    if True:
        bpy.ops.object.select_all(action="DESELECT"); ob.select_set(True); arm.select_set(True)
        bpy.ops.export_scene.fbx(filepath=os.path.abspath(chemin), use_selection=True, add_leaf_bones=False,
                                 bake_anim=anim, bake_anim_use_all_actions=True, bake_anim_use_nla_strips=False,
                                 bake_anim_force_startend_keying=True, object_types={"ARMATURE", "MESH"}, mesh_smooth_type="FACE", use_tspace=True,
                                 axis_forward="-Y", axis_up="Z", apply_scale_options="FBX_SCALE_ALL")
    

if __name__ == "__main__":
    heros = arg("--heros", "arnaud")
    ob, arm, P = construire(heros)
    if arg("--anim"):
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import animations; animations.tout(arm, P)
    if arg("--blend"): bpy.ops.wm.save_as_mainfile(filepath=os.path.abspath(arg("--blend")))
    if arg("--fbx"): exporter(ob, arm, arg("--fbx"), bool(arg("--anim")))
    print("HEROS_OK", heros, len(ob.data.vertices), "sommets", len(ob.data.polygons), "faces")

