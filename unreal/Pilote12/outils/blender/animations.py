# Animations des heros, cles posees par script (30 images/s).
# Les rotations sont donnees dans les axes du personnage au repos : X = de gauche a droite, Y = vers l'arriere, Z = vers le haut
# (le personnage regarde vers -Y). Exemples : cuisse vers l'avant = X negatif, genou plie = X positif, buste penche en avant = X positif,
# bras gauche leve sur le cote = Y negatif (bras droit : Y positif).
import bpy, math
from mathutils import Matrix, Quaternion, Vector

AX = {"X": Vector((1, 0, 0)), "Y": Vector((0, 1, 0)), "Z": Vector((0, 0, 1))}

def rot(liste):
    R = Quaternion()
    for ax, deg in liste: R = Quaternion(AX[ax], math.radians(deg)) @ R
    return R

def appliquer_pose(arm, pose):
    for pb in arm.pose.bones:
        pb.rotation_mode = "QUATERNION"; pb.rotation_quaternion = Quaternion(); pb.location = Vector()
    for nom, val in pose.items():
        if nom == "_dep":   # deplacement du bassin (axes du personnage)
            pb = arm.pose.bones["bassin"]; M = pb.bone.matrix_local.to_3x3()
            pb.location = M.inverted() @ Vector(val); continue
        pb = arm.pose.bones[nom]; M = pb.bone.matrix_local.to_3x3().to_quaternion()
        pb.rotation_quaternion = M.inverted() @ rot(val) @ M

def cle(arm, image):
    for pb in arm.pose.bones:
        pb.keyframe_insert("rotation_quaternion", frame=image)
        if pb.name == "bassin": pb.keyframe_insert("location", frame=image)

# vent dans l'echarpe selon l'action (0 : elle pend, 1 : elle flotte a l'horizontale)
VENT = {"repos": 0.06, "marche": 0.3, "course": 0.85, "saut_elan": 0.4, "saut_air": 0.75, "saut_reception": 0.5, "visee": 0.1, "joie": 0.6}

def echarpe(vent, t):
    """Queue de l'echarpe : levee vers l'arriere par le vent (X positif = vers l'arriere), qui ondule."""
    out = {}
    for i in range(3):
        ond = math.sin(t * 2 * math.pi * (2 if vent > 0.5 else 1) - i * 1.2)
        out[f"echarpe_{i + 1}"] = [("X", vent * (55 if i == 0 else 14) + (4 + 10 * vent) * ond), ("Y", (3 + 6 * vent) * math.sin(t * 2 * math.pi - i))]
    return out

def action(arm, nom, cles):
    act = bpy.data.actions.new(nom); act.use_fake_user = True
    arm.animation_data_create(); arm.animation_data.action = act
    a_echarpe = "echarpe_1" in arm.pose.bones; duree = max(1, cles[-1][0] - cles[0][0])
    for image, pose in cles:
        if a_echarpe: pose = fusion(pose, echarpe(VENT.get(nom, 0.2), (image - cles[0][0]) / duree))
        appliquer_pose(arm, pose); cle(arm, image)
    act.frame_range = (cles[0][0], cles[-1][0])
    return act

def miroir(pose):
    """Echange gauche et droite (et le sens des rotations Y et Z)."""
    out = {}
    for nom, val in pose.items():
        if nom == "_dep": out[nom] = (-val[0], val[1], val[2]); continue
        n2 = nom[:-2] + ("_d" if nom.endswith("_g") else "_g") if nom.endswith(("_g", "_d")) else nom
        out[n2] = [(a, -d if a in "YZ" else d) for a, d in val]
    return out

def fusion(*poses):
    out = {}
    for p in poses:
        for k, v in p.items(): out[k] = (out.get(k, []) + list(v)) if k != "_dep" else v
    return out

def tout(arm, P, visee_mobile=False):
    k = P["k"]
    bras_bas = {"bras_g": [("Y", 20)], "bras_d": [("Y", -20)]}          # du A au repos : bras le long du corps
    # ---- repos : respiration
    def repos(t):
        s = math.sin(t * 2 * math.pi * 2)            # deux respirations par boucle de 4 s
        p = math.sin(t * 2 * math.pi)                # le poids passe d'une jambe a l'autre
        return fusion(bras_bas, {"poitrine": [("X", -3.0 * s)], "colonne": [("Y", 1.5 * p)], "cou": [("X", 1.5 * s)],
                                  "clavicule_g": [("Y", -2.5 * s)], "clavicule_d": [("Y", 2.5 * s)],
                                  "tete": [("X", 1.5 * s), ("Z", 4 * math.sin(t * math.pi * 2 + 1)), ("Y", -1.5 * p)],
                                  "bras_g": [("X", 3 * p), ("Y", 1.5 * s)], "bras_d": [("X", -3 * p), ("Y", -1.5 * s)],
                                  "avantbras_g": [("X", -10 - 3 * s)], "avantbras_d": [("X", -10 + 3 * s)],
                                  "cuisse_g": [("Y", 2 * p)], "cuisse_d": [("Y", 2 * p)], "jambe_g": [("X", 3 + 3 * max(0, -p))], "jambe_d": [("X", 3 + 3 * max(0, p))],
                                  "_dep": (0.006 * k * p, 0, 0.006 * k * s - 0.004 * k)})
    action(arm, "repos", [(i * 10, repos(i / 12)) for i in range(13)])
    # ---- marche et course : demi-cycle puis son miroir
    def pas(phase, ampl_c, ampl_g, ampl_b, coude, penche, rebond, tors):
        c = math.cos(phase * 2 * math.pi); s = math.sin(phase * 2 * math.pi)
        genou_g = ampl_g * max(0.0, math.sin(phase * 2 * math.pi + 0.6)) + 8
        genou_d = ampl_g * max(0.0, -math.sin(phase * 2 * math.pi + 0.6)) + 8
        return fusion(bras_bas, {
            "cuisse_g": [("X", -ampl_c * c)], "cuisse_d": [("X", ampl_c * c)],
            "jambe_g": [("X", genou_g)], "jambe_d": [("X", genou_d)],
            "pied_g": [("X", -10 * max(0, c))], "pied_d": [("X", -10 * max(0, -c))],
            "bras_g": [("X", ampl_b * c)], "bras_d": [("X", -ampl_b * c)],
            "avantbras_g": [("X", -coude - 10 * max(0, -c))], "avantbras_d": [("X", -coude - 10 * max(0, c))],
            "colonne": [("X", penche), ("Z", tors * c)], "poitrine": [("Z", -tors * c * 0.6)], "tete": [("X", -penche * 0.5)],
            "_dep": (0, 0, -rebond * k * abs(s) * 0 + rebond * k * (abs(c) - 0.5))})
    action(arm, "marche", [(i * 4, pas(i / 8, 26, 38, 22, 14, 3, 0.012, 6)) for i in range(9)])
    action(arm, "course", [(i * 3, pas(i / 6, 46, 85, 48, 80, 13, 0.03, 10)) for i in range(7)])
    # ---- saut : elan (accroupi), en l'air, reception
    accroupi = fusion(bras_bas, {"cuisse_g": [("X", -45)], "cuisse_d": [("X", -45)], "jambe_g": [("X", 75)], "jambe_d": [("X", 75)],
                                  "pied_g": [("X", -25)], "pied_d": [("X", -25)], "colonne": [("X", 18)],
                                  "bras_g": [("X", 35)], "bras_d": [("X", 35)], "avantbras_g": [("X", -20)], "avantbras_d": [("X", -20)],
                                  "_dep": (0, 0.02 * k, -0.16 * k)})
    detente = fusion(bras_bas, {"cuisse_g": [("X", 5)], "cuisse_d": [("X", 5)], "jambe_g": [("X", 5)], "jambe_d": [("X", 5)],
                                 "pied_g": [("X", 35)], "pied_d": [("X", 35)], "colonne": [("X", -5)],
                                 "bras_g": [("X", -120), ("Y", -10)], "bras_d": [("X", -120), ("Y", 10)], "_dep": (0, 0, 0.02 * k)})
    groupe = {"cuisse_g": [("X", -95)], "cuisse_d": [("X", -88)], "jambe_g": [("X", 120)], "jambe_d": [("X", 115)],
              "pied_g": [("X", 20)], "pied_d": [("X", 20)],
              "bras_g": [("X", -55), ("Y", -25)], "bras_d": [("X", -55), ("Y", 25)], "avantbras_g": [("X", -70)], "avantbras_d": [("X", -70)],
              "colonne": [("X", 22)], "poitrine": [("X", 8)], "tete": [("X", -18)], "_dep": (0, 0, 0.10 * k)}
    tendu = {"cuisse_g": [("X", -18)], "cuisse_d": [("X", 4)], "jambe_g": [("X", 12)], "jambe_d": [("X", 6)],
             "pied_g": [("X", 25)], "pied_d": [("X", 25)],
             "bras_g": [("Y", -75), ("X", -15)], "bras_d": [("Y", 75), ("X", -15)], "avantbras_g": [("X", -15)], "avantbras_d": [("X", -15)],
             "colonne": [("X", -4)], "tete": [("X", 4)], "_dep": (0, 0, 0.0)}
    def air(t):   # pour la reception : jambes tendues
        return tendu
    action(arm, "saut_elan", [(0, repos(0)), (4, accroupi), (8, detente)])
    action(arm, "saut_air", [(0, detente), (7, groupe), (16, groupe), (28, tendu), (34, tendu)])
    action(arm, "saut_reception", [(0, tendu), (3, accroupi), (12, repos(0))])
    # ---- visee a deux mains : le fusil devant, bras tendus, main gauche sous la droite
    def visee(t):
        s = math.sin(t * 2 * math.pi)
        return {"bras_d": [("Y", -24), ("X", -84), ("Z", 24)], "avantbras_d": [("X", -6)], "main_d": [("X", 4 * s * 0.2)],
                "bras_g": [("Y", 26), ("X", -76), ("Z", -40)], "avantbras_g": [("X", -18), ("Z", -8)], "main_g": [("X", 25)],
                "colonne": [("Z", -8), ("X", 4)], "poitrine": [("Z", -6)], "tete": [("Z", 10), ("X", 3)],
                "cuisse_g": [("X", -12)], "cuisse_d": [("X", 10)], "jambe_g": [("X", 12)], "jambe_d": [("X", 6)],
                "_dep": (0, 0, -0.015 * k + 0.003 * k * s)}
    action(arm, "visee", [(i * 15, visee(i / 4)) for i in range(5)])
    if visee_mobile:
        def viser_en_marchant(t):
            pose = visee(t)
            pas_tir = pas(t, 31, 46, 0, 0, 0, .015, 0)
            for n, valeur in pas_tir.items():
                if n.startswith(("cuisse_", "jambe_", "pied_", "_dep")):
                    pose[n] = valeur
            return pose
        action(arm, "ViseeMobile", [(i*3, viser_en_marchant(i/8)) for i in range(9)])
    # ---- joie : bras en V au-dessus de la tete, petits bonds, jambes repliees
    def joie(t):
        s = math.sin(t * 2 * math.pi); h = max(0.0, s)
        return {"bras_g": [("Y", -140 - 10 * s)], "bras_d": [("Y", 140 + 10 * s)], "avantbras_g": [("X", -15)], "avantbras_d": [("X", -15)],
                "main_g": [("Y", -10)], "main_d": [("Y", 10)],
                "cuisse_g": [("X", -35 * h)], "cuisse_d": [("X", -10 * h)], "jambe_g": [("X", 60 * h + 5)], "jambe_d": [("X", 40 * h + 5)],
                "colonne": [("X", -8 * h)], "tete": [("X", -14 * h)], "_dep": (0, 0, 0.12 * k * h - 0.03 * k * max(0, -s))}
    action(arm, "joie", [(i * 3, joie(i / 8)) for i in range(9)])
    arm.animation_data.action = None
    appliquer_pose(arm, {})

def poser(arm, nom, image):
    act = bpy.data.actions[nom]
    arm.animation_data.action = act
    bpy.context.scene.frame_set(int(image))
