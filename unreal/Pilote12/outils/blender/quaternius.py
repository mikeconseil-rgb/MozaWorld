# Heros « dessin anime » a partir des personnages gratuits de Quaternius (CC0) : prototype a part (17 dec. 2026).
# Corps : « Universal Base Characters » version Standard gratuite (seul le corps Superhero homme est gratuit) ;
# animations : « Universal Animation Library » version Standard gratuite (meme squelette, 65 os).
# Les paquets ne sont pas dans le depot : les telecharger (gratuit, sans compte) depuis quaternius.itch.io et les
# decompresser dans le dossier donne par MZ_QUATERNIUS (par defaut X:/quaternius/ubc et X:/quaternius/ual).
#   blender --background --factory-startup --python quaternius.py -- --heros origine|arnaud [--fbx sortie.fbx] [--blend f.blend]
# origine : adulte, tete nue, combinaison rouge a boutons, ceinture et echarpe jaunes, bottes brunes.
# arnaud : le corps adulte rajeuni (environ 8 ans : plus petit, tete plus grande, corps mince, visage sans barbe),
#          frange chatain, chemise grise, bretelles rayees noir et blanc, pantalon noir, fusil laser de dessin anime.
# Les vetements sont des copies des faces du corps, lissees (plus de muscles dessines) puis gonflees : ils gardent
# les poids du corps et suivent donc toutes les animations. Le corps cache sous les vetements est retire.
import bpy, bmesh, os, sys, math
from mathutils import Vector, Matrix, kdtree

ICI = os.path.dirname(os.path.abspath(__file__))
Q = os.environ.get("MZ_QUATERNIUS", "X:/quaternius")
UBC = Q + "/ubc/Universal Base Characters[Standard]/"
UAL = Q + "/ual/Universal Animation Library[Standard]/Unreal-Godot/UAL1_Standard.glb"
TEX = os.path.join(ICI, "export", "quaternius", "textures")

def arg(nom, defaut=None):
    a = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    return a[a.index(nom) + 1] if nom in a else defaut

TRONC = {"pelvis", "spine_01", "spine_02", "spine_03", "clavicle_l", "clavicle_r"}
BRAS = {"upperarm_l", "upperarm_r", "lowerarm_l", "lowerarm_r"}
JAMBE = {"thigh_l", "thigh_r", "calf_l", "calf_r"}
PIED = {"foot_l", "foot_r", "ball_l", "ball_r"}

# ---------------------------------------------------------------- outils
def materiau(nom, coul, rug=0.6, spec=0.4, metal=0.0, emis=None, bosse=0.0):
    m = bpy.data.materials.get(nom) or bpy.data.materials.new(nom)
    m.use_nodes = True; nt = m.node_tree; b = nt.nodes["Principled BSDF"]
    b.inputs["Base Color"].default_value = (*coul, 1); b.inputs["Roughness"].default_value = rug
    b.inputs["Metallic"].default_value = metal
    if "Specular IOR Level" in b.inputs: b.inputs["Specular IOR Level"].default_value = spec
    if emis:
        b.inputs["Emission Color"].default_value = (*emis, 1); b.inputs["Emission Strength"].default_value = 4.0
    if bosse > 0:   # trame de tissu fine pour les rendus Cycles
        tc = nt.nodes.new("ShaderNodeTexCoord"); bw = nt.nodes.new("ShaderNodeTexWave"); bw.inputs["Scale"].default_value = 900
        bw.wave_type = "BANDS"; bp = nt.nodes.new("ShaderNodeBump"); bp.inputs["Strength"].default_value = bosse; bp.inputs["Distance"].default_value = 0.0004
        nt.links.new(tc.outputs["Object"], bw.inputs["Vector"]); nt.links.new(bw.outputs["Fac"], bp.inputs["Height"]); nt.links.new(bp.outputs["Normal"], b.inputs["Normal"])
    return m

def dominant(ob):
    noms = {g.index: g.name for g in ob.vertex_groups}; out = []
    for v in ob.data.vertices:
        g = max(v.groups, key=lambda x: x.weight, default=None)
        out.append(noms.get(g.group, "") if g else "")
    return out

def poids(ob, v):
    noms = {g.index: g.name for g in ob.vertex_groups}
    return {noms[g.group]: g.weight for g in v.groups if g.weight > 0.0001}

def os_seg(arm, nom):
    b = arm.data.bones[nom]; return arm.matrix_world @ b.head_local, arm.matrix_world @ b.tail_local

def proj(p, a, b):
    d = b - a; t = max(0.0, min(1.0, (p - a).dot(d) / max(1e-9, d.length_squared))); return a + d * t

def copier_poids(dest, source, kd, src_poids):
    """Donne a chaque sommet de dest les poids du sommet le plus proche de source."""
    for nom in {n for w in src_poids for n in w}:
        if nom not in dest.vertex_groups: dest.vertex_groups.new(name=nom)
    for v in dest.data.vertices:
        _, i, _ = kd.find(dest.matrix_world @ v.co)
        for nom, w in src_poids[i].items(): dest.vertex_groups[nom].add([v.index], w, "REPLACE")

def lier(ob, arm):
    ob.parent = arm; md = ob.modifiers.new("Squelette", "ARMATURE"); md.object = arm

def copie_faces(ob, garder, nom, mat):
    """Nouvel objet avec seulement les faces de ob ou garder(face) est vrai, un seul materiau."""
    o2 = ob.copy(); o2.data = ob.data.copy(); o2.name = nom; bpy.context.scene.collection.objects.link(o2)
    bm = bmesh.new(); bm.from_mesh(o2.data); bm.faces.ensure_lookup_table()
    bmesh.ops.delete(bm, geom=[f for f in bm.faces if not garder(f)], context="FACES")
    bm.to_mesh(o2.data); bm.free(); o2.data.materials.clear(); o2.data.materials.append(mat)
    for p in o2.data.polygons: p.material_index = 0
    return o2

def lisser_gonfler(o2, iterations, ep, garde=True):
    """Efface les muscles dessines (lissage, bord fixe) puis eloigne la surface de la peau."""
    bm = bmesh.new(); bm.from_mesh(o2.data); bm.verts.ensure_lookup_table(); bm.normal_update()
    avant = [(v.co.copy(), v.normal.copy()) for v in bm.verts]
    interieurs = [v for v in bm.verts if not v.is_boundary]
    for _ in range(iterations): bmesh.ops.smooth_vert(bm, verts=interieurs, factor=0.5, use_axis_x=True, use_axis_y=True, use_axis_z=True)
    for v, (c0, n0) in zip(bm.verts, avant):   # le lissage ne doit jamais rentrer sous la peau
        dn = (v.co - c0).dot(n0)
        if dn < 0 and garde: v.co -= n0 * dn
    bm.normal_update()
    for v, (c0, n0) in zip(bm.verts, avant): v.co += (v.normal + n0).normalized() * ep
    bm.to_mesh(o2.data); bm.free()
    for p in o2.data.polygons: p.use_smooth = True

def bande(o2, zmin, zmax, nom, mat, ep, xmax=0.30):
    """Bande (ceinture, col) taillee dans un vetement entre deux hauteurs, pres de l'axe du corps (pas les bras)."""
    def ok(f):
        c = o2.matrix_world @ f.calc_center_median(); return zmin <= c.z <= zmax and abs(c.x) <= xmax
    b = copie_faces(o2, ok, nom, mat)
    bm = bmesh.new(); bm.from_mesh(b.data); bm.normal_update()
    for v in bm.verts: v.co += v.normal * ep
    r = bmesh.ops.extrude_face_region(bm, geom=bm.faces[:]); vs = [e for e in r["geom"] if isinstance(e, bmesh.types.BMVert)]
    bm.normal_update()
    for v in vs: v.co -= v.normal * ep * 0.7
    bm.to_mesh(b.data); bm.free(); return b

def contour(ob, z, y0=0.0, n=40, rmax=0.5):
    """Tour du corps (ou d'un vetement) a la hauteur z, par rayons tires de l'exterieur vers l'axe."""
    pts = []
    for i in range(n):
        a = 2 * math.pi * i / n; d = Vector((math.sin(a), -math.cos(a), 0))
        p = None
        for o in (ob if isinstance(ob, (list, tuple)) else [ob]):
            q, _ = lancer(o, Vector((0, y0, z)) + d * rmax, -d)
            if q is not None and (p is None or (q - Vector((0, y0, z))).length > (p - Vector((0, y0, z))).length): p = q
        pts.append(p if p is not None else (pts[-1] if pts else Vector((0, y0, z)) + d * 0.1))
    return pts

def anneau(ob, z, haut, ep, nom, mat, y0=0.0, bombe=0.4, z_mesure=None, evase=1.0, rmax=0.5):
    """Bande lisse et bombee autour du corps (ceinture, col, echarpe), sans bord dechire."""
    me = bpy.data.meshes.new(nom); bm = bmesh.new(); couches = 5; rangs = []
    for j in range(couches):
        t = j / (couches - 1); zz = z - haut / 2 + haut * t; b = ep * (1 + bombe * math.sin(math.pi * t))
        c = Vector((0, y0, zz))
        if z_mesure is None: pts = contour(ob, zz, y0, rmax=rmax)
        else:
            base = contour(ob, z_mesure, y0, rmax=rmax); cm = Vector((0, y0, z_mesure))
            pts = [c + (p - cm) * (evase + (1 - evase) * t) for p in base]
        rangs.append([bm.verts.new(p + (p - c).normalized() * b) for p in pts])
    interieur = [[bm.verts.new(Vector((0, y0, r[0].co.z)) + (v.co - Vector((0, y0, r[0].co.z))) * 0.97) for v in r] for r in (rangs[0], rangs[-1])]
    n = len(rangs[0])
    for a, b in zip(rangs, rangs[1:]):
        for i in range(n): bm.faces.new((a[i], a[(i + 1) % n], b[(i + 1) % n], b[i]))
    for r, ri in ((rangs[0], interieur[0]), (rangs[-1], interieur[1])):
        for i in range(n): bm.faces.new((r[i], ri[i], ri[(i + 1) % n], r[(i + 1) % n]))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces[:])
    bm.to_mesh(me); bm.free(); o = bpy.data.objects.new(nom, me); bpy.context.scene.collection.objects.link(o)
    me.materials.append(mat); [setattr(p, "use_smooth", True) for p in me.polygons]
    md = o.modifiers.new("Lisse", "SUBSURF"); md.levels = 1; md.render_levels = 1
    bpy.context.view_layer.objects.active = o; bpy.ops.object.modifier_apply(modifier="Lisse"); return o

def lancer(ob, origine, direction):
    """Point de la surface de ob touche depuis origine (repere du monde)."""
    inv = ob.matrix_world.inverted(); ok, loc, nor, _ = ob.ray_cast(inv @ origine, (inv.to_3x3() @ direction).normalized())
    return (ob.matrix_world @ loc, (ob.matrix_world.to_3x3() @ nor).normalized()) if ok else (None, None)

def ruban(points, normales, largeur, ep, nom, mat):
    """Ruban plat (bretelle, pan d'echarpe) le long d'une suite de points de surface."""
    me = bpy.data.meshes.new(nom); bm = bmesh.new(); rangs = []
    for i, (p, n) in enumerate(zip(points, normales)):
        t = (points[min(i + 1, len(points) - 1)] - points[max(i - 1, 0)]).normalized()
        c = n.cross(t).normalized() * largeur / 2; base = p + n * ep
        rangs.append([bm.verts.new(base - c), bm.verts.new(base + c), bm.verts.new(base + c + n * 0.003), bm.verts.new(base - c + n * 0.003)])
    for a, b in zip(rangs, rangs[1:]):
        for k in range(4): bm.faces.new((a[k], a[(k + 1) % 4], b[(k + 1) % 4], b[k]))
    bm.faces.new(rangs[0][::-1]); bm.faces.new(rangs[-1])
    bm.to_mesh(me); bm.free(); o = bpy.data.objects.new(nom, me); bpy.context.scene.collection.objects.link(o)
    me.materials.append(mat); [setattr(p, "use_smooth", True) for p in me.polygons]; return o

def primitive(kind, nom, mat, loc, rot=(0, 0, 0), echelle=(1, 1, 1), **kw):
    getattr(bpy.ops.mesh, "primitive_" + kind + "_add")(location=loc, rotation=rot, **kw)
    o = bpy.context.active_object; o.name = nom; o.scale = echelle
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    o.data.materials.append(mat); [setattr(p, "use_smooth", True) for p in o.data.polygons]; return o

def rigide(o, os_nom):
    o.vertex_groups.new(name=os_nom).add(list(range(len(o.data.vertices))), 1.0, "REPLACE")

# ---------------------------------------------------------------- chargement
def charger():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.gltf(filepath=UBC + "Base Characters/Godot - UE/Superhero_Male_FullBody.gltf")
    arm = next(o for o in bpy.context.scene.objects if o.type == "ARMATURE")
    arm.name = "Squelette"; arm.data.name = "Squelette"
    R = UBC + "Hairstyles/Rigged to Head Bone/glTF (Godot -Unreal)/"
    bpy.ops.import_scene.gltf(filepath=R + "Hair_SimpleParted.gltf")
    for o in list(bpy.context.scene.objects):
        if o.type == "MESH" and o.name.startswith("Hair_"):
            o.parent = arm; o.modifiers[0].object = arm; o.matrix_parent_inverse = Matrix()
    for o in list(bpy.context.scene.objects):
        if o.name.startswith("Icosphere") or (o.type == "ARMATURE" and o != arm): bpy.data.objects.remove(o, do_unlink=True)
    corps = bpy.data.objects["SuperHero_Male"]; corps.name = "Corps"
    return arm, corps

# ---------------------------------------------------------------- rajeunir (Arnaud)
def rajeunir(arm, s=0.70, tete=1.30):
    """Enfant d'environ 8 ans : tout plus petit, tete plus grande, membres et tronc minces, machoire fine."""
    piv_t = os_seg(arm, "Head")[0]
    amincir = {}
    for n in TRONC: amincir[n] = 0.80
    for n in BRAS: amincir[n] = 0.74
    for n in JAMBE: amincir[n] = 0.78
    amincir["neck_01"] = 0.72
    segs = {n: os_seg(arm, n) for n in amincir}
    for ob in [o for o in bpy.context.scene.objects if o.type == "MESH"]:
        for v in ob.data.vertices:
            p = ob.matrix_world @ v.co; w = poids(ob, v); tot = sum(w.values()) or 1.0
            q = Vector((0, 0, 0))
            for n, x in w.items():
                if n in segs:
                    c = proj(p, *segs[n]); q += (c + (p - c) * amincir[n]) * (x / tot)
                else: q += p * (x / tot)
            wt = w.get("Head", 0.0) / tot
            if wt > 0:
                d = q - piv_t
                if ob.name == "Corps" and d.z < 0.075 and d.y < 0.03:   # bas du visage : machoire et menton plus fins (visage d'enfant)
                    d.x *= 1 - 0.18 * wt * min(1.0, (0.075 - d.z) / 0.06)
                q = piv_t + d * (1 + (tete - 1) * wt)
            v.co = ob.matrix_world.inverted() @ (q * s)
    bpy.context.view_layer.objects.active = arm; bpy.ops.object.mode_set(mode="EDIT")
    for b in arm.data.edit_bones: b.head *= s; b.tail *= s
    bpy.ops.object.mode_set(mode="OBJECT")
    return s

# ---------------------------------------------------------------- habiller
def habiller(arm, corps, heros):
    dom = dominant(corps); zc = os_seg(arm, "neck_01")[0].z; zh = os_seg(arm, "Head")[0].z
    pz = lambda f: (corps.matrix_world @ f.calc_center_median()).z
    def dans(f, groupes, zmax=None):
        return all(dom[v.index] in groupes for v in f.verts) and (zmax is None or pz(f) < zmax)
    habits = TRONC | BRAS | JAMBE | {"neck_01"}
    col = zc + (zh - zc) * (0.35 if heros == "origine" else 0.15)
    kdc = kdtree.KDTree(len(corps.data.vertices))
    for v in corps.data.vertices: kdc.insert(corps.matrix_world @ v.co, v.index)
    kdc.balance(); src = [poids(corps, v) for v in corps.data.vertices]
    k = 1.0 if heros == "origine" else 0.70
    if heros == "origine":
        tissu = materiau("CombiRouge", (0.62, 0.035, 0.03), 0.55, 0.35, bosse=0.25)
        g_haut = lambda f: dans(f, habits, col); couvert = [g_haut]
        haut = copie_faces(corps, g_haut, "Combinaison", tissu)
        lisser_gonfler(haut, 6, 0.007)
        bas_v = None
    else:
        chemise = materiau("ChemiseGrise", (0.36, 0.38, 0.40), 0.75, 0.3, bosse=0.3)
        pantalon = materiau("PantalonNoir", (0.025, 0.025, 0.03), 0.7, 0.3, bosse=0.3)
        zt = os_seg(arm, "pelvis")[1].z + 0.01 * k
        g_haut = lambda f: dans(f, TRONC | BRAS | {"neck_01"}, col) and pz(f) > zt - 0.07 * k
        g_bas = lambda f: dans(f, TRONC | JAMBE) and pz(f) < zt; couvert = [g_haut, g_bas]
        haut = copie_faces(corps, g_haut, "Chemise", chemise)
        lisser_gonfler(haut, 6, 0.006 * k + 0.002)
        bas_v = copie_faces(corps, g_bas, "Pantalon", pantalon)
        lisser_gonfler(bas_v, 6, 0.010 * k)
    # bottes ou chaussures : faces du pied et du bas du mollet
    zcheville = os_seg(arm, "foot_l")[0].z
    chaus = materiau("BotteBrune", (0.13, 0.055, 0.02), 0.32, 0.6) if heros == "origine" else materiau("ChaussureNoire", (0.02, 0.02, 0.022), 0.35, 0.6)
    zb = zcheville + (0.17 if heros == "origine" else 0.03) * k
    g_pied = lambda f: all(dom[v.index] in PIED | {"calf_l", "calf_r"} for v in f.verts) and pz(f) < zb; couvert.append(g_pied)
    pied = copie_faces(corps, g_pied, "Chaussures", chaus)
    lisser_gonfler(pied, 30, 0.016 * k, garde=False)
    # retirer la peau cachee
    bm = bmesh.new(); bm.from_mesh(corps.data); bm.verts.ensure_lookup_table()
    bmesh.ops.delete(bm, geom=[f for f in bm.faces if any(c(f) for c in couvert)], context="FACES")
    bm.to_mesh(corps.data); bm.free()
    pieces = []
    # boutons sur le devant
    bouton = materiau("BoutonDore", (0.85, 0.62, 0.20), 0.3, 0.6, metal=0.8) if heros == "origine" else materiau("BoutonNacre", (0.90, 0.88, 0.84), 0.25, 0.6)
    z0, z1 = os_seg(arm, "spine_01")[0].z, col - 0.05 * k
    for i in range(5 if heros == "origine" else 4):
        z = z0 + (z1 - z0) * (0.08 + i / (5 if heros == "origine" else 4))
        p, n = lancer(haut, Vector((0, -1.0, z)), Vector((0, 1, 0)))
        if p is None: continue
        b = primitive("uv_sphere", "Bouton", bouton, p + n * 0.002, echelle=(0.011 * k, 0.005 * k, 0.011 * k), segments=12, ring_count=6)
        b.rotation_euler = n.to_track_quat("Y", "Z").to_euler(); bpy.ops.object.transform_apply(rotation=True)
        pieces.append(b)
    jaune = materiau("CeintureJaune", (0.95, 0.70, 0.08), 0.4, 0.5)
    if heros == "origine":
        zw = os_seg(arm, "spine_01")[0].z - 0.015
        pieces.append(anneau(haut, zw, 0.05, 0.006, "Ceinture", jaune, os_seg(arm, "spine_01")[0].y, 0.2))
        p, n = lancer(haut, Vector((0, -1.0, zw)), Vector((0, 1, 0)))
        pieces.append(primitive("cube", "Boucle", materiau("BoucleDoree", (0.95, 0.75, 0.25), 0.25, 0.7, metal=1.0), p + n * 0.014, echelle=(0.032, 0.006, 0.026)))
        # echarpe : anneau epais autour du cou, noeud devant, pan qui tombe dans le dos
        ech = materiau("EcharpeJaune", (0.95, 0.62, 0.07), 0.8, 0.25, bosse=0.35)
        yc = os_seg(arm, "neck_01")[0].y
        zm = col + (zh - col) * 0.5
        pieces.append(anneau(corps, col - 0.025, 0.055, 0.020, "Echarpe", ech, yc, 0.8, z_mesure=zm, evase=1.35, rmax=0.2))
        pieces.append(anneau(corps, col + 0.012, 0.035, 0.013, "Echarpe2", ech, yc, 0.8, z_mesure=zm, evase=1.1, rmax=0.2))
        p, n = lancer(haut, Vector((0.03, -1.0, col - 0.05)), Vector((0, 1, 0)))
        pieces.append(primitive("uv_sphere", "Noeud", ech, p + n * 0.035, echelle=(0.045, 0.030, 0.038), segments=16, ring_count=10))
        pts, nrs = [], []
        for i in range(7):
            z = col - 0.06 - i * 0.045; pp, nn = lancer(haut, Vector((0.05 - 0.004 * i, 1.0, z)), Vector((0, -1, 0)))
            if pp is not None: pts.append(pp); nrs.append(nn)
        if len(pts) > 2: pieces.append(ruban(pts, nrs, 0.10, 0.016, "PanEcharpe", ech))
    else:
        # bretelles rayees noir et blanc : trois rubans cote a cote, du pantalon devant au pantalon derriere
        noir, blanc = materiau("BretelleNoire", (0.015, 0.015, 0.015), 0.5, 0.3), materiau("BretelleBlanche", (0.85, 0.85, 0.82), 0.5, 0.3)
        zt = os_seg(arm, "pelvis")[1].z
        for cote in (-1, 1):
            xe = cote * 0.075 * k
            for j, mat in enumerate((noir, blanc, noir)):
                dx = (j - 1) * 0.0085 * k; pts, nrs = [], []
                for i in range(12):   # devant, de la ceinture a l'epaule
                    z = zt + (col - 0.02 * k - zt) * i / 11
                    pp, nn = lancer(haut, Vector((xe + dx, -1.0, z)), Vector((0, 1, 0)))
                    if pp is not None: pts.append(pp); nrs.append(nn)
                for i in range(12):   # dos, de l'epaule a la ceinture (croisees en X)
                    z = col - 0.02 * k - (col - 0.02 * k - zt) * i / 11; x = xe * (1 - 2 * i / 11 * 0.9) + dx
                    pp, nn = lancer(haut, Vector((x, 1.0, z)), Vector((0, -1, 0)))
                    if pp is not None: pts.append(pp); nrs.append(nn)
                pieces.append(ruban(pts, nrs, 0.0085 * k + 0.0008, 0.003, "Bretelle", mat))
        pieces.append(anneau(bas_v, zt - 0.015 * k, 0.03 * k, 0.004, "Taille", pantalon, os_seg(arm, "pelvis")[0].y, 0.2))
        pieces += fusil(arm)
    # col : petite bande au bord du vetement
    if heros != "origine": pieces.append(anneau(corps, col + 0.005 * k, 0.03 * k, 0.007, "Col", haut.data.materials[0], os_seg(arm, "neck_01")[0].y, 0.3, z_mesure=col + (zh - col) * 0.5, evase=1.2, rmax=0.2))
    for o in [haut, bas_v, pied]:
        if o is not None: o.data.materials[0].name = o.data.materials[0].name
    for o in pieces:
        if not o.vertex_groups or o.name.startswith(("Bouton", "Boucle", "Noeud", "PanEcharpe", "Bretelle", "Ceinture", "Echarpe", "Col", "Taille")):
            for g in list(o.vertex_groups): o.vertex_groups.remove(g)
            if not o.name.startswith("Fusil"): copier_poids(o, corps, kdc, src)
        if not o.parent: lier(o, arm)
    return [o for o in [haut, bas_v, pied] if o] + pieces

def fusil(arm):
    """Fusil laser de dessin anime dans la main droite (rigide sur la main)."""
    rouge = materiau("FusilRouge", (0.75, 0.05, 0.04), 0.3, 0.6)
    metal = materiau("FusilMetal", (0.75, 0.76, 0.80), 0.25, 0.6, metal=0.9)
    lueur = materiau("FusilLueur", (0.2, 0.9, 1.0), 0.2, 0.5, emis=(0.25, 0.9, 1.0))
    h, t = os_seg(arm, "hand_r"); ax = (t - h).normalized()
    m = arm.matrix_world @ arm.data.bones["hand_r"].matrix_local
    bx, by, bz = (m.to_3x3() @ Vector((1, 0, 0))).normalized(), (m.to_3x3() @ Vector((0, 1, 0))).normalized(), (m.to_3x3() @ Vector((0, 0, 1))).normalized()
    paume = h + by * 0.045 + bz * -0.01
    canon = -bx   # en pose de repos (T), le canon pointe vers l'avant du heros : reglage fin par les rendus
    canon = Vector((0, -1, 0))
    rot = canon.to_track_quat("Z", "Y").to_euler()
    pieces = [
        primitive("cylinder", "FusilCorps", rouge, paume + canon * 0.06 + Vector((0, 0, 0.03)), rot, (0.028, 0.028, 0.08), vertices=20),
        primitive("cylinder", "FusilCanon", metal, paume + canon * 0.15 + Vector((0, 0, 0.03)), rot, (0.012, 0.012, 0.05), vertices=16),
        primitive("uv_sphere", "FusilBout", lueur, paume + canon * 0.20 + Vector((0, 0, 0.03)), (0, 0, 0), (0.016, 0.016, 0.016), segments=12, ring_count=8),
        primitive("cube", "FusilCrosse", rouge, paume + Vector((0, 0, -0.01)), (math.radians(-15), 0, 0), (0.014, 0.022, 0.045)),
    ]
    for i in range(3):
        pieces.append(primitive("torus", "FusilAnneau", metal, paume + canon * (0.03 + 0.04 * i) + Vector((0, 0, 0.03)), rot, (1, 1, 1), major_radius=0.031, minor_radius=0.004, major_segments=20, minor_segments=6))
    for o in pieces: rigide(o, "hand_r"); lier(o, arm)
    return pieces

# ---------------------------------------------------------------- materiaux et visage
def peau_enfant(corps):
    """Visage repeint sans barbe ni ombre de rasage, peau un peu plus rose (texture a part pour Arnaud)."""
    for m in corps.data.materials:
        for n in m.node_tree.nodes:
            if n.type == "TEX_IMAGE" and n.image and "Normal" not in n.image.name and "Rough" not in n.image.name:
                os.makedirs(TEX, exist_ok=True); chemin = os.path.join(TEX, "arnaud_peau.png")
                if not os.path.exists(chemin):
                    import subprocess; subprocess.run(["python", os.path.join(ICI, "quaternius_peau.py"), bpy.path.abspath(n.image.filepath), chemin], check=True)
                n.image = bpy.data.images.load(chemin)

def renommer_materiaux(heros):
    for m in bpy.data.materials:
        if m.name.startswith("MI_Superhero"): m.name = "PeauQ"
        elif m.name.startswith("MI_Eyes"): m.name = "OeilQ"
        elif m.name.startswith("MI_Hair"): m.name = "CheveuxQ"

def teindre_cheveux(heros):
  for m in [m for m in bpy.data.materials if m.name.startswith("CheveuxQ")]:
    b = m.node_tree.nodes["Principled BSDF"]; tex = next((n for n in m.node_tree.nodes if n.type == "TEX_IMAGE" and "Normal" not in (n.image.name if n.image else "")), None)
    coul = (0.30, 0.15, 0.06) if heros == "arnaud" else (0.06, 0.035, 0.02)
    if tex:
        mix = m.node_tree.nodes.new("ShaderNodeMix"); mix.data_type = "RGBA"; mix.blend_type = "MULTIPLY"; mix.inputs["Factor"].default_value = 1.0
        mix.inputs[7].default_value = (*[c * 2.2 for c in coul], 1)
        m.node_tree.links.new(tex.outputs["Color"], mix.inputs[6]); m.node_tree.links.new(mix.outputs[2], b.inputs["Base Color"])

def frange(arm):
    """Arnaud : les cheveux de devant descendent en frange droite sur le front."""
    h = bpy.data.objects.get("Hair_SimpleParted")
    if not h: return
    piv = os_seg(arm, "Head")[0]
    for v in h.data.vertices:
        p = h.matrix_world @ v.co; d = p - piv
        if d.y < -0.04 and d.z > 0.06:
            t = min(1.0, (-d.y - 0.04) / 0.05)
            p.z -= 0.045 * t * min(1.0, (d.z - 0.06) / 0.05 + 0.4); p.y -= 0.006 * t
            v.co = h.matrix_world.inverted() @ p

# ---------------------------------------------------------------- animations
CHOIX = {"repos": "Idle_Loop", "marche": "Walk_Loop", "course": "Jog_Fwd_Loop", "saut_elan": "Jump_Start",
         "saut_air": "Jump_Loop", "saut_reception": "Jump_Land", "visee": "Pistol_Idle_Loop", "joie": "Dance_Loop"}

def animations(arm, s):
    avant = set(bpy.data.objects)
    bpy.ops.import_scene.gltf(filepath=UAL)
    for o in set(bpy.data.objects) - avant: bpy.data.objects.remove(o, do_unlink=True)
    garder = {}
    for nom, src in CHOIX.items():
        a = bpy.data.actions[src].copy(); a.name = nom; a.use_fake_user = True; garder[nom] = a
        if abs(s - 1) > 1e-6:
            for fc in fcourbes(a):
                if fc.data_path.endswith("location"):
                    for kp in fc.keyframe_points: kp.co.y *= s; kp.handle_left.y *= s; kp.handle_right.y *= s
    for a in list(bpy.data.actions):
        if a.name not in garder: bpy.data.actions.remove(a)
    arm.animation_data_create()
    for a in garder.values():
        arm.animation_data.action = a
        if hasattr(arm.animation_data, "action_slot") and a.slots: arm.animation_data.action_slot = a.slots[0]
    arm.animation_data.action = None
    return garder

def fcourbes(a):
    if hasattr(a, "layers") and a.layers:
        for l in a.layers:
            for st in l.strips:
                for cb in st.channelbags: yield from cb.fcurves
    else: yield from a.fcurves

# ---------------------------------------------------------------- tout
def construire(heros):
    arm, corps = charger()
    s = 1.0
    if heros == "arnaud": s = rajeunir(arm)
    renommer_materiaux(heros); teindre_cheveux(heros)
    if heros == "arnaud": frange(arm); peau_enfant(corps)
    pieces = habiller(arm, corps, heros)
    return arm, corps, pieces, s

def joindre(arm):
    obs = [o for o in bpy.context.scene.objects if o.type == "MESH"]
    bpy.ops.object.select_all(action="DESELECT")
    for o in obs: o.select_set(True)
    corps = bpy.data.objects["Corps"]; bpy.context.view_layer.objects.active = corps; bpy.ops.object.join()
    corps.name = arg("--heros", "origine")
    return corps

def exporter(ob, arm, chemin):
    bpy.ops.object.select_all(action="DESELECT"); ob.select_set(True); arm.select_set(True)
    bpy.ops.export_scene.fbx(filepath=os.path.abspath(chemin), use_selection=True, add_leaf_bones=False,
                             bake_anim=True, bake_anim_use_all_actions=True, bake_anim_use_nla_strips=False,
                             bake_anim_force_startend_keying=True, object_types={"ARMATURE", "MESH"}, mesh_smooth_type="FACE", use_tspace=True,
                             axis_forward="-Y", axis_up="Z", apply_scale_options="FBX_SCALE_ALL", path_mode="COPY", embed_textures=False)

if __name__ == "__main__":
    heros = arg("--heros", "origine")
    arm, corps, pieces, s = construire(heros)
    animations(arm, s)
    if arg("--blend"): bpy.ops.wm.save_as_mainfile(filepath=os.path.abspath(arg("--blend")))
    if arg("--fbx"):
        ob = joindre(arm); exporter(ob, arm, arg("--fbx"))
    n = sum(len(o.data.vertices) for o in bpy.context.scene.objects if o.type == "MESH")
    print("QUATERNIUS_OK", heros, n, "sommets", "taille", round(max((o.matrix_world @ v.co).z for o in bpy.context.scene.objects if o.type == "MESH" for v in o.data.vertices), 3))
