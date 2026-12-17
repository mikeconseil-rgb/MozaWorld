# Heros de MozaWorld faits dans Blender, entierement par script (rien a la main, tout se refait).
#   blender --background --factory-startup --python heros.py -- --heros arnaud|origine [--blend sortie.blend] [--fbx sortie.fbx]
# Le personnage regarde vers -Y, Z en haut, unites en metres. Sa gauche est du cote +X.
# Corps : modificateur Peau (Skin) sur un squelette de points, puis subdivision : une seule surface lisse et continue.
# Tete, visage, cheveux, mains, chaussures, col, boutons, bretelles et fusil sont des pieces modelees a part,
# puis tout est reuni en un seul maillage pese sur un squelette (poids calcules par distance aux os).
import bpy, bmesh, math, sys, os
from mathutils import Vector, Matrix, Quaternion
from mathutils.bvhtree import BVHTree

ARGS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
def arg(nom, defaut=None):
    return ARGS[ARGS.index(nom) + 1] if nom in ARGS else defaut

V = Vector

# ------------------------------------------------------------------ proportions
def proportions(enfant):
    if not enfant:   # heros d'origine : adulte d'environ 1,80 m
        P = dict(bassin=0.98, taille=1.10, poitrine=1.33, haut=1.43, cou0=1.50, cou1=1.58, teteC=1.70, R=0.125,
                 hanche=0.095, genou=0.52, cheville=0.085, epaule=(0.19, 1.445), bras=0.30, avbras=0.26, ang=33.0,
                 k=1.0, ep=1.35, km=1.15)
    else:            # Arnaud : enfant d'environ 8 ans, 1,30 m, tete un peu grande
        P = dict(bassin=0.64, taille=0.73, poitrine=0.86, haut=0.93, cou0=0.975, cou1=1.015, teteC=1.135, R=0.128,
                 hanche=0.072, genou=0.345, cheville=0.06, epaule=(0.14, 0.945), bras=0.19, avbras=0.165, ang=28.0,
                 k=0.70, ep=1.3, km=0.95)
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
def mat(nom, coul, rug=0.5, sss=0.0, sheen=0.0, coat=0.0, emis=None, metal=0.0):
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
    return m

def palette(heros):
    peau = mat("Peau", (0.78, 0.50, 0.36), rug=0.5, sss=0.2)
    M = dict(
        peau=peau,
        joue=mat("Joue", (0.85, 0.47, 0.42), rug=0.5, sss=0.25),
        blanc=mat("BlancOeil", (0.92, 0.91, 0.88), rug=0.15, coat=1.0),
        pupille=mat("Pupille", (0.01, 0.01, 0.01), rug=0.1, coat=1.0),
        bouche=mat("Bouche", (0.30, 0.06, 0.06), rug=0.6),
        levre=mat("Levre", (0.70, 0.36, 0.32), rug=0.45, sss=0.2),
    )
    if heros == "arnaud":
        M.update(
            cheveux=mat("CheveuxChatain", (0.16, 0.085, 0.04), rug=0.45, sheen=0.4),
            iris=mat("IrisBrun", (0.20, 0.10, 0.04), rug=0.1, coat=1.0),
            haut=mat("ChemiseGrise", (0.34, 0.35, 0.37), rug=0.8, sheen=0.5),
            bas=mat("PantalonNoir", (0.025, 0.025, 0.028), rug=0.75, sheen=0.4),
            chaussure=mat("ChaussureNoire", (0.03, 0.02, 0.015), rug=0.35, coat=0.3),
            semelle=mat("Semelle", (0.07, 0.06, 0.055), rug=0.8),
            bouton=mat("BoutonNacre", (0.75, 0.74, 0.70), rug=0.25, coat=0.5),
            bretNoir=mat("BretelleNoire", (0.02, 0.02, 0.02), rug=0.6, sheen=0.3),
            bretBlanc=mat("BretelleBlanche", (0.85, 0.85, 0.82), rug=0.6, sheen=0.3),
            fusil=mat("FusilRouge", (0.75, 0.08, 0.05), rug=0.3, coat=0.6),
            fusilMetal=mat("FusilMetal", (0.7, 0.7, 0.72), rug=0.25, metal=1.0),
            fusilLueur=mat("FusilLueur", (0.1, 0.8, 1.0), rug=0.3, emis=((0.1, 0.8, 1.0), 6.0)),
        )
    else:
        M.update(
            cheveux=mat("CheveuxBruns", (0.10, 0.06, 0.035), rug=0.5, sheen=0.4),
            iris=mat("IrisSombre", (0.07, 0.045, 0.025), rug=0.1, coat=1.0),
            haut=mat("CombinaisonRouge", (0.50, 0.018, 0.012), rug=0.6, sheen=0.3),
            bas=mat("CombinaisonRouge", (0.50, 0.018, 0.012), rug=0.6, sheen=0.3),
            chaussure=mat("BotteBrune", (0.17, 0.08, 0.035), rug=0.4, coat=0.3),
            semelle=mat("Semelle", (0.06, 0.05, 0.045), rug=0.8),
            bouton=mat("BoutonOr", (0.9, 0.65, 0.2), rug=0.25, metal=1.0),
            ceinture=mat("CeintureJaune", (0.9, 0.62, 0.06), rug=0.4, coat=0.3),
            boucle=mat("BoucleOr", (0.9, 0.7, 0.3), rug=0.2, metal=1.0),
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
    pt("cou0", V((0, 0.005 * k, P["cou0"])), (0.068 * k * (1.1 if adulte else 1.0), 0.064 * k * (1.1 if adulte else 1.0)))
    pt("cou1", V((0, 0.008 * k, P["cou1"])), (0.058 * k * (1.12 if adulte else 1.0), 0.056 * k * (1.12 if adulte else 1.0)))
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
        pieces.append(tube(f"Doigt_{s}{i}", pts, [r0, r0 * 0.95, r0 * 0.88, r0 * 0.8], M["peau"], cotes=8))
    # pouce : part du bas de la paume, vers l'avant
    b = po + d * 0.015 * k + n * 0.012 * k + lat * (-0.03 * k if s == "g" else 0.03 * k) * (1 if lat.y < 0 else -1)
    dpo = (d * 0.5 + V((0, -1, 0)) * 0.7 + n * (0.5 if poing else 0.2)).normalized()
    pts = [b, b + dpo * 0.03 * k, b + dpo * 0.055 * k + d * 0.01 * k]
    pieces.append(tube(f"Pouce_{s}", pts, [0.013 * k, 0.012 * k, 0.010 * k], M["peau"], cotes=8))
    return pieces

# ------------------------------------------------------------------ tete et visage
def tete(P, M, heros):
    R = P["R"]; C = V((0, 0, P["teteC"])); enfant = heros == "arnaud"
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=48, v_segments=32, radius=1.0)
    for v in bm.verts:
        x, y, z = v.co
        sx = 1.0 - (0.16 if not enfant else 0.10) * max(0.0, -z) ** 1.3          # machoire qui s'affine
        sy = 1.0 + 0.06 * max(0.0, -y) * max(0.0, -z)                              # menton un peu en avant
        if not enfant and z < -0.2 and y < 0: sy += 0.05 * (-z - 0.2)
        joue = 0.05 * math.exp(-((x * x - 0.45) ** 2) / 0.05 - ((z + 0.25) ** 2) / 0.05) * max(0, -y)   # joues pleines
        if not enfant and z < -0.3: sx = max(sx, 0.86)   # machoire d'adulte plus carree
        v.co = V((x * sx * (0.93 if not enfant else 1.0) * (1 + joue), y * sy * (0.98 + joue), z * (1.20 if not enfant else 1.05)))
    bmesh.ops.transform(bm, matrix=Matrix.Translation(C) @ Matrix.Scale(R, 4), verts=bm.verts)
    crane = nouvel_objet("Tete", bm); crane.data.materials.append(M["peau"]); lisse(crane)
    sd = crane.modifiers.new("L", "SUBSURF"); sd.levels = 1; appliquer(crane)
    pieces = [crane]
    bvh = BVHTree.FromObject(crane, bpy.context.evaluated_depsgraph_get())
    def surface(x, z):   # point de la surface du visage vu de face
        hit = bvh.ray_cast(C + V((x, -2 * R, z)), V((0, 1, 0)))
        return hit[0] if hit[0] else C + V((x, -R, z))
    # yeux
    re = R * (0.20 if enfant else 0.15)
    for s in (1, -1):
        surf = surface(s * 0.36 * R, 0.08 * R)
        ce = surf + V((0, re * 0.55, 0))
        dirv = V((s * 0.12, -1, 0.03)).normalized()
        pieces.append(sphere("Oeil", ce, (re, re, re), M["blanc"], 24, 16))
        q = V((0, -1, 0)).rotation_difference(dirv)
        pieces.append(sphere("Iris", ce + dirv * re * 0.80, (re * 0.56, re * 0.25, re * 0.56), M["iris"], 24, 12, rot=q))
        pieces.append(sphere("Pupille", ce + dirv * re * 0.93, (re * 0.27, re * 0.12, re * 0.27), M["pupille"], 16, 8, rot=q))
        # paupiere superieure : demi-coque au-dessus de l'oeil
        bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=24, v_segments=16, radius=re * 1.08)
        bmesh.ops.delete(bm, geom=[v for v in bm.verts if v.co.z < re * (0.62 if enfant else 0.50) or v.co.y > re * 0.4], context="VERTS")
        bmesh.ops.rotate(bm, verts=bm.verts, cent=V(), matrix=Matrix.Rotation(math.radians(-8 * s), 3, "Y"))
        bmesh.ops.translate(bm, verts=bm.verts, vec=ce)
        pl = nouvel_objet("Paupiere", bm); pl.data.materials.append(M["peau"]); lisse(pl)
        so = pl.modifiers.new("E", "SOLIDIFY"); so.thickness = re * 0.06; appliquer(pl); pieces.append(pl)
        # sourcil arque
        bpts = []
        for i in range(7):
            t = i / 6; x = s * (0.16 + 0.30 * t) * R; z = (0.36 + 0.07 * math.sin(math.pi * t) - 0.04 * t) * R
            bpts.append(surface(x, z) + V((0, -0.01 * R, 0)))
        pieces.append(tube("Sourcil", bpts, [R * r for r in (0.022, 0.032, 0.036, 0.036, 0.032, 0.026, 0.018)], M["cheveux"], cotes=8))
        # oreille : coquille aplatie, creux interieur plus fonce
        oc = C + V((s * 0.97 * R, 0.04 * R, -0.02 * R))
        rq = Quaternion(V((0, 0, 1)), math.radians(-12 * s)) @ Quaternion(V((1, 0, 0)), math.radians(-8))
        pieces.append(sphere("Oreille", oc, (0.085 * R, 0.17 * R, 0.25 * R), M["peau"], 20, 12, rot=rq))
        pieces.append(sphere("OreilleCreux", oc + V((s * 0.05 * R, -0.01 * R, 0)), (0.03 * R, 0.10 * R, 0.16 * R), M["joue"], 16, 10, rot=rq))
        # joue rosee
        pieces.append(sphere("Joue", surface(s * 0.52 * R, -0.22 * R) + V((0, 0.035 * R, 0)), (0.16 * R, 0.05 * R, 0.11 * R), M["joue"], 16, 10))
    # nez
    nz = surface(0, -0.06 * R)
    pieces.append(sphere("Nez", nz + V((0, 0.02 * R, -0.02 * R)), (0.10 * R, 0.10 * R, 0.13 * R) if enfant else (0.09 * R, 0.13 * R, 0.17 * R), M["peau"], 20, 12))
    for s in (1, -1):
        pieces.append(sphere("Narine", nz + V((s * 0.07 * R, 0.0, -0.07 * R)), (0.05 * R, 0.06 * R, 0.045 * R), M["peau"], 12, 8))
    # bouche : sourire en tube sombre, levre inferieure discrete
    mp = []
    for i in range(9):
        t = (i / 8) * 2 - 1; x = t * 0.24 * R; z = (-0.40 + 0.07 * t * t) * R
        mp.append(surface(x, z) + V((0, 0.006 * R, 0)))
    pieces.append(tube("Bouche", mp, 0.024 * R, M["bouche"], cotes=8))
    lp = [surface(t * 0.15 * R, (-0.47 + 0.02 * t * t) * R) + V((0, 0.005 * R, 0)) for t in (-1, -0.5, 0, 0.5, 1)]
    pieces.append(tube("Levre", lp, [0.012 * R, 0.022 * R, 0.026 * R, 0.022 * R, 0.012 * R], M["levre"], cotes=8))
    pieces += cheveux(P, M, heros, C, R)
    return pieces

def cheveux(P, M, heros, C, R):
    enfant = heros == "arnaud"
    bm = bmesh.new(); bmesh.ops.create_uvsphere(bm, u_segments=96, v_segments=48, radius=1.0)
    def coupe(x, y, z):
        h = math.hypot(x, y) or 1e-6; c = -y / h            # 1 = devant, -1 = derriere
        if enfant:
            if c > 0.55 and abs(x) < 0.72:                   # frange droite, juste au-dessus des sourcils
                return 0.40 + 0.035 * abs(math.sin(x * 23.0)) + 0.02 * abs(math.sin(x * 61.0))
            if c > 0: return 0.40 - 0.42 * (1 - c / 0.55) ** 0.8 if c < 0.55 else 0.40
            return -0.02 - 0.42 * (-c) ** 1.2                  # nuque
        if c > 0.3: return 0.58 - 0.05 * (1 - c)              # adulte : cheveux courts, front degage
        if c > -0.2: return 0.28 - 0.25 * (0.3 - c)
        return 0.15 - 0.45 * (-c - 0.2)
    bmesh.ops.delete(bm, geom=[v for v in bm.verts if v.co.z < coupe(*v.co)], context="VERTS")
    for v in bm.verts:
        x, y, z = v.co; az = math.atan2(x, -y)
        meche = 0.005 * math.sin(az * 34 + z * 5 + 1.7 * math.sin(az * 5)) + 0.004 * math.sin(az * 71 + z * 9) + 0.004 * math.sin(az * 13)   # sillons de meches irreguliers
        vol = (1.10 if enfant else 1.055) + meche + (0.05 if enfant else 0.025) * max(0, z) ** 2   # volume sur le dessus
        if enfant and -y / (math.hypot(x, y) or 1) > 0.55 and z < 0.62: vol += 0.04 * (0.62 - z) / 0.22   # frange qui avance un peu
        v.co = V((x * vol * (0.95 if not enfant else 1.0), y * vol * (1.0 + (0.0 if enfant else 0.02)), z * vol * (1.20 if not enfant else 1.05)))
    bmesh.ops.transform(bm, matrix=Matrix.Translation(C) @ Matrix.Scale(R, 4), verts=bm.verts)
    ob = nouvel_objet("Cheveux", bm); ob.data.materials.append(M["cheveux"]); lisse(ob)
    so = ob.modifiers.new("E", "SOLIDIFY"); so.thickness = R * (0.09 if enfant else 0.05); so.offset = -1
    sd = ob.modifiers.new("L", "SUBSURF"); sd.levels = 1
    appliquer(ob)
    pieces = [ob]
    if False:
        for i, (az, el) in enumerate(((-0.4, 0.95), (0.2, 0.97), (0.7, 0.9), (2.7, 0.85), (3.0, 0.8))):
            dirn = V((math.sin(az) * math.cos(el), -math.cos(az) * math.cos(el), math.sin(el)))
            p0 = C + dirn * R * 1.12; p1 = p0 + (dirn + V((0, -0.6 if az < 1.5 else 0.6, 0.3))).normalized() * R * 0.18
            pieces.append(tube(f"Meche{i}", [p0, (p0 + p1) * 0.5 + dirn * R * 0.03, p1], [R * 0.06, R * 0.045, R * 0.01], M["cheveux"], cotes=8))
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

def squelette(P):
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
    bpy.ops.object.mode_set(mode="OBJECT")
    return ob

def peser(ob, arm, rigides):
    """Poids par distance aux os (3 os au plus par sommet) ; les pieces rigides suivent un seul os."""
    segs = {b.name: (b.head_local.copy(), b.tail_local.copy()) for b in arm.data.bones if b.name != "racine"}
    for n in segs: ob.vertex_groups.new(name=n)
    G = {g.name: g for g in ob.vertex_groups}
    rig = {}
    for nom_os, idx in rigides.items():
        for i in idx: rig[i] = nom_os
    for v in ob.data.vertices:
        if v.index in rig: G[rig[v.index]].add([v.index], 1.0, "REPLACE"); continue
        ds = []
        for n, (a, b) in segs.items():
            if n.startswith("orteils") or n.startswith("clavicule"): pass
            d, t = seg_dist(v.co, a, b); ds.append((d, n))
        ds.sort(); top = ds[:3]
        ws = [(1.0 / (d * d + 1e-5)) ** 2 for d, _ in top]; s = sum(ws)
        for (d, n), w in zip(top, ws):
            if w / s > 0.02: G[n].add([v.index], w / s, "REPLACE")
    md = ob.modifiers.new("Squelette", "ARMATURE"); md.object = arm
    ob.parent = arm

# ------------------------------------------------------------------ construction complete
def construire(heros):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    enfant = heros == "arnaud"
    P = proportions(enfant); M = palette(heros)
    corps_ob = corps(P, M, heros)
    pieces = vetements(P, M, heros, corps_ob)
    groupes = {"tete": [], "main_g": [], "main_d": [], "pied_g": [], "pied_d": []}
    tete_p = tete(P, M, heros)
    mains = {s: main(P, M, s, poing=(enfant and s == "d")) for s in ("g", "d")}
    armes = fusil(P, M) if enfant else []
    # reunion en un seul maillage, en notant les sommets des pieces rigides
    tous = [corps_ob]; rigide_de = {}
    for p in tete_p: tous.append(p); rigide_de[p.name] = "tete"
    for s in ("g", "d"):
        for p in mains[s]: tous.append(p); rigide_de[p.name] = "main_" + s
    for p in armes: tous.append(p); rigide_de[p.name] = "main_d"
    for p in pieces:
        tous.append(p)
        if p.name.startswith(("Chaussure", "Semelle")):
            rigide_de[p.name] = "pied_g" if sum(v.co.x for v in p.data.vertices) > 0 else "pied_d"
    # groupes temporaires pour retrouver les sommets apres la reunion
    for p in tous:
        if p.name in rigide_de:
            g = p.vertex_groups.new(name="R_" + rigide_de[p.name]); g.add(list(range(len(p.data.vertices))), 1.0, "REPLACE")
    bpy.ops.object.select_all(action="DESELECT")
    for p in tous: p.select_set(True)
    bpy.context.view_layer.objects.active = corps_ob
    bpy.ops.object.join()
    ob = corps_ob; ob.name = "Arnaud" if enfant else "HerosOrigine"; ob.data.name = ob.name
    rig = {}
    for g in list(ob.vertex_groups):
        if g.name.startswith("R_"):
            idx = [v.index for v in ob.data.vertices if any(x.group == g.index and x.weight > 0.5 for x in v.groups)]
            rig.setdefault(g.name[2:], []).extend(idx)
    for g in list(ob.vertex_groups): ob.vertex_groups.remove(g)
    arm = squelette(P)
    peser(ob, arm, rig)
    return ob, arm, P

if __name__ == "__main__":
    heros = arg("--heros", "arnaud")
    ob, arm, P = construire(heros)
    if arg("--anim"):
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import animations; animations.tout(arm, P)
    if arg("--blend"): bpy.ops.wm.save_as_mainfile(filepath=os.path.abspath(arg("--blend")))
    if arg("--fbx"):
        bpy.ops.object.select_all(action="DESELECT"); ob.select_set(True); arm.select_set(True)
        bpy.ops.export_scene.fbx(filepath=os.path.abspath(arg("--fbx")), use_selection=True, add_leaf_bones=False,
                                 bake_anim=bool(arg("--anim")), bake_anim_use_all_actions=True, bake_anim_use_nla_strips=False,
                                 bake_anim_force_startend_keying=True, object_types={"ARMATURE", "MESH"}, mesh_smooth_type="FACE",
                                 axis_forward="-Y", axis_up="Z", apply_scale_options="FBX_SCALE_ALL")
    print("HEROS_OK", heros, len(ob.data.vertices), "sommets", len(ob.data.polygons), "faces")
