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
VENT = {"repos": .14, "marche": .39, "course": .79, "saut_elan": .4, "saut_air": .75, "saut_reception": .5, "visee": .1, "joie": .6}

def echarpe(vent, t):
    """Queue de l'echarpe : levee vers l'arriere par le vent (X positif = vers l'arriere), qui ondule."""
    out = {}
    for i in range(3):
        phase = t*math.tau - .61*i
        ond = math.sin(phase*2) + .32*math.sin(phase+.5)
        out[f"echarpe_{i + 1}"] = [
            ("X", vent*(44 if i == 0 else 11) + (2.2 + i*2.7 + 3*vent)*ond),
            ("Y", (3.5 + 2*i + 2*vent)*math.sin(phase+.35)),
            ("Z", (3+i*3)*math.cos(phase))]
    return out

def action(arm, nom, cles):
    act = bpy.data.actions.new(nom); act.use_fake_user = True
    arm.animation_data_create(); arm.animation_data.action = act
    a_echarpe = "echarpe_1" in arm.pose.bones; duree = max(1, cles[-1][0] - cles[0][0])
    for image, pose in cles:
        if a_echarpe:
            t = (image - cles[0][0]) / duree
            vent = VENT.get(nom, 0.2)
            if nom == "saut_elan": vent = VENT["repos"] + (.75-VENT["repos"])*t
            if nom == "saut_reception": vent = .75 - (.75-VENT["repos"])*t
            pose = fusion(pose, echarpe(vent, t))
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
    # Les cibles de cheville sont exprimées en mètres depuis la position de repos.
    # Y augmente vers l'arrière. La flexion est résolue avec la longueur des os
    # de chaque héros, puis le roulis ramène la botte sous son appui latéral.
    def jambe(pose, cote, avance=0, levee=0, pointe=0, largeur=0, cap=0):
        lateral, recule, hauteur = pose["_dep"]
        lateral -= largeur*k
        ha, ge, ch = (P[n+"_"+cote] for n in ("ha","ge","ch"))
        cuisse, tibia = ge-ha, ch-ge
        a = math.hypot(cuisse.y, cuisse.z)
        b = math.hypot(tibia.y, tibia.z)
        y = ch.y-ha.y + avance*k - recule
        z = ha.z-ch.z + hauteur - levee*k
        v = math.sqrt(max(.001,z*z+(cuisse.x-lateral)**2-cuisse.x**2))
        roulis = math.degrees(math.atan2(cuisse.x,v)-math.atan2(cuisse.x-lateral,z))
        dist = min(a+b-.0001,math.hypot(y,v))
        def acos(x): return math.acos(max(-1,min(1,x)))
        alpha = math.atan2(y,v)-acos((a*a+dist*dist-b*b)/(2*a*dist))
        beta = acos((dist*dist-a*a-b*b)/(2*a*b))
        haut = math.degrees(alpha-math.atan2(cuisse.y,-cuisse.z))
        bas = math.degrees(alpha+beta-math.atan2(tibia.y,-tibia.z))-haut
        pose["cuisse_"+cote] = [("X",haut),("Y",roulis)]
        pose["jambe_"+cote] = [("X",bas)]
        pose["pied_"+cote] = [("Z",cap),("X",pointe),("Y",-roulis),("X",-haut-bas)]

    # Les mêmes marques au sol servent au repos, à la visée et à la réception.
    # Arnaud prend les devants du pied gauche, le Voyageur retient son poids
    # sur ce même pied en retrait, talons écartés et pointes ouvertes.
    def appuis(pose):
        if visee_mobile:
            jambe(pose,"g",-.136,largeur=.035,cap=6)
            jambe(pose,"d", .103,largeur=-.046,cap=-24)
        else:
            jambe(pose,"g", .128,largeur=.051,cap=26)
            jambe(pose,"d",-.111,largeur=-.032,cap=-7)
        return pose

    def repos(t):
        u = math.tau*t
        souffle = math.sin(2*u-.4) + .18*math.sin(4*u+.3)
        poids = math.sin(u+.32)
        regard = math.sin(u+1.3) + .4*math.cos(2*u-.3)
        angle = P["ang"]
        if visee_mobile:
            # Prêt à bondir. Canon bas en diagonale, bras libre décollé
            # du flanc et poignet devant la sacoche, doigts relâchés.
            return appuis({
                "_dep": ((.039+.022*poids)*k,(-.021+.012*poids)*k,(-.060+.006*souffle)*k),
                "colonne":[("X",11-2*souffle),("Y",-5+2*poids),("Z",9+3*poids)],
                "poitrine":[("X",-2-2.3*souffle),("Z",6+2*math.sin(u-.25))],
                "clavicule_g":[("Y",3-2*souffle),("Z",-9)],
                "clavicule_d":[("Y",1+1.7*souffle),("Z",4)],
                "cou":[("X",-6+2*souffle),("Y",2)],
                "tete":[("X",-5+2*souffle),("Y",-3+2*poids),("Z",-14+8*regard)],
                "bras_g":[("Y",angle-25),("X",-12+4*poids)],
                "avantbras_g":[("X",-39+5*math.sin(u-.1)),("Z",-8)],
                "bras_d":[("Y",15-angle),("X",11-3*poids)],
                "avantbras_d":[("X",-68+4*math.sin(u+.6)),("Z",4)],
                "main_g":[("Y",-6),("X",6+3*math.sin(u-.4))],
                "main_d":[("X",2+1.8*math.cos(u)),("Y",-5)],
            })
        # Le Voyageur relève le revers de son manteau. Rotation axiale de
        # l'humérus avant flexion pour ramener le gant devant la broche.
        return appuis({
            "_dep": ((.063+.014*poids)*k,.051*k,(-.037+.003*souffle)*k),
            "colonne":[("X",3-1.3*souffle),("Y",-6+1.4*poids),("Z",-10+2*poids)],
            "poitrine":[("X",-4-1.5*souffle),("Z",-7+1.5*math.sin(u-.4))],
            "clavicule_g":[("Y",-2-1.6*souffle),("Z",-8)],
            "clavicule_d":[("Y",-6+1.4*souffle),("Z",-6)],
            "cou":[("X",4+1.3*souffle),("Y",3)],
            "tete":[("X",3+1.6*souffle),("Y",6+1.4*poids),("Z",16+5*regard)],
            "bras_g":[("Y",angle),("Z",-46),("Y",-34),("X",-25+1.5*poids)],
            "avantbras_g":[("Y",angle),("X",-134+2*math.sin(u-.2)),("Y",-angle)],
            "main_g":[("X",-6),("Z",4)],
            "bras_d":[("Y",16-angle),("X",8-3*poids)],
            "avantbras_d":[("X",-24+3*math.sin(u+.6)),("Z",-5)],
            "main_d":[("X",4*math.cos(u)),("Y",4)],
        })

    action(arm, "repos", [(i*4,repos(i/36)) for i in range(37)])

    # Une foulée comprend deux pas. Les distances de référence sont reprises
    # dans MajMaillage. La semelle roule du talon vers la pointe durant l'appui.
    def trajet(phase, court):
        appui = .28 if court else .56
        distance = 3.0 if court else 1.22
        demi = .5*appui*distance
        def lisse(x):
            x = max(0,min(1,x))
            return x*x*(3-2*x)
        talon = -7 if court else -11
        poussee = 36 if court else 26
        if phase <= appui:
            p = phase/appui
            y = distance*phase - demi
            pointe = talon*(1-lisse(p/.25)) + poussee*lisse((p-.63)/.37)
            z = 0
        else:
            # Le pied se replie après la poussée. Tangentes imposées aux
            # extrémités pour reprendre la vitesse du sol avant le contact.
            p = (phase-appui)/(1-appui)
            y = demi*(1-2*lisse(p)) + distance*(1-appui)*p*(1-p)*(1-2*p)*(1-3.1*p*(1-p))
            z = (.246 if court else .068)*math.sin(math.pi*p)**2*(1+.37*math.sin(math.tau*p))
            # En fin de suspension, laisser la botte en avant assez haute pour
            # que le genou ne se verrouille pas, même sur les jambes d'Arnaud.
            if court: z += .145*lisse((phase-.61)/.23)*(1-lisse((phase-.915)/.085))
            pointe = poussee+(talon-poussee)*lisse((p-.2)/.65)
            pointe += (19 if court else 11)*math.sin(math.tau*p)*math.sin(math.pi*p)
        r = math.radians(pointe)
        bras = .165 if pointe > 0 else -.055
        y += bras*(math.cos(r)-1)-.085*math.sin(r)
        z += bras*math.sin(r)+.085*(math.cos(r)-1)
        return y,z,pointe

    def pas(t, court=False):
        u = t*math.tau
        appui = .28 if court else .56
        p = (t % .5)
        # Accueil du poids, extension de cheville puis brève suspension en course.
        if court:
            bas = (.124 + .021*math.sin(math.pi*p/appui)**2 if p <= appui else
                   .124 - .088*math.sin(math.pi*(p-appui)/(.5-appui))**2)
        else:
            bas = .061 + .021*math.cos(2*u-.62)
        transfert = math.cos(u-appui*math.pi)
        retour = math.cos(u-.4)
        souffle = math.sin(2*u-.45)
        torsion = (11 if court else 7)*retour
        inclinaison = (17 if court else 7) + (2.7 if court else 1.5)*souffle
        pose = {
            "_dep":((.018 if court else .027)*transfert*k,0,-bas*k),
            "colonne":[("X",inclinaison*.75),("Y",2.7*transfert),("Z",torsion*.64)],
            "poitrine":[("X",inclinaison*.25),("Z",torsion*.36)],
            "cou":[("X",-inclinaison*.34),("Y",-1.4*transfert)],
            "tete":[("X",-inclinaison*.55+1.2*math.sin(2*u-.95)),("Z",-torsion*.8)],
        }
        for cote, signe in (("g",1),("d",-1)):
            jambe(pose,cote,*trajet((t+(0 if signe>0 else .5))%1,court))
            retard = signe*math.cos(u-.54)
            angle = (39 if court else 21)*retour*signe
            # Garder la main qui porte l'arme basse, devant la hanche en course.
            arme = visee_mobile and cote == "d"
            if arme: angle *= .54
            ecarte = (16 if court else 12) + 3*retard + (4 if arme else 0)
            pose["clavicule_"+cote] = [("Z",-3.2*retour),("Y",1.8*signe*souffle)]
            pose["bras_"+cote] = [("Y",signe*(P["ang"]-ecarte)),("X",(21 if court else 8)+angle)]
            pose["avantbras_"+cote] = [("X",(-72 if court else -24)+(14 if court else 10)*retard)]
            pose["main_"+cote] = [("X",5*signe*math.sin(u-.8)),("Y",-4*signe)]
        return pose

    action(arm, "marche", [(i,pas(i/30)) for i in range(31)])
    action(arm, "course", [(i,pas(i/20,True)) for i in range(21)])
    # Poussée, suspension asymétrique puis recherche du sol par le pied droit.
    # Les bornes coïncident entre les trois clips, y compris le vent dans le dos.
    def bond(cg, cd, gg, gd, pg, pd, bg, bd, eg, ed, dos, hauteur, ouverture):
        return fusion(bras_bas, {
            "cuisse_g":[("X",cg),("Y",-4)], "cuisse_d":[("X",cd),("Y",4)],
            "jambe_g":[("X",gg)], "jambe_d":[("X",gd)],
            "pied_g":[("X",pg)], "pied_d":[("X",pd)],
            "bras_g":[("X",bg),("Y",-ouverture)], "bras_d":[("X",bd),("Y",ouverture)],
            "avantbras_g":[("X",eg)], "avantbras_d":[("X",ed)],
            "colonne":[("X",dos*.68)], "poitrine":[("X",dos*.32)],
            "tete":[("X",-dos*.72)], "_dep":(0, .0008*dos*k, hauteur*k)})
    depart = bond(-34,14,43,13,12,22,16,-56,-27,-38,-3,.018,14)
    montee = fusion(bond(-67,13,82,39,14,20,22,-70,-21,-54,4,.024,20),
                    {"colonne":[("Z",8)],"tete":[("Z",-6)],"main_g":[("X",11)]})
    sommet = fusion(bond(-80,-23,99,82,12,21,5,-51,-32,-34,15,.031,28),
                    {"colonne":[("Y",6),("Z",3)],"tete":[("Y",-5)],"main_g":[("X",-7)]})
    chute = fusion(bond(-53,-14,76,40,11,16,-9,-23,-23,-24,7,.016,40),
                   {"colonne":[("Y",3),("Z",-7)],"tete":[("Z",6)],"main_g":[("Y",8)]})
    contact = bond(-19,-5,29,9,-7,-4,-5,-12,-19,-22,3,0,29)
    def equilibrer(pose,ecart,epaule,coude,poignet):
        pose["bras_g"]=[("Y",P["ang"]-ecart),("X",epaule)]
        pose["avantbras_g"]=[("X",coude),("Z",-7)]
        pose["main_g"]=[("X",poignet),("Y",-4)]

    if visee_mobile:
        # Entre le genou levé et le canon, garder une ouverture lisible
        # de profil. Le coude mène puis le poignet accompagne la chute.
        for pose,ouverture,epaule,coude,poignet in (
                (depart,28,-8,-46,6),(montee,29,-18,-54,7),
                (sommet,32,-16,-61,-7),(chute,28,-14,-40,-3),
                (contact,23,-7,-39,4)):
            equilibrer(pose,ouverture,epaule,coude,poignet)
    else:
        # Le Voyageur garde le coude plié à la montée puis ouvre la paume
        # de côté. Le gant reste en contrebas de la main droite tendue.
        equilibrer(depart,24,5,-78,10)
        equilibrer(montee,23,7,-97,12)
        equilibrer(sommet,34,-20,-72,-3)
        equilibrer(chute,35,-19,-35,-8)
        equilibrer(contact,28,-8,-29,6)
        # La main droite termine sa poussée plus tard que la gauche.
        # L'inclinaison du poignet casse le parallélisme des deux paumes.
        montee["main_d"]=[("X",-7),("Y",10)]
        sommet["bras_d"] += [("X",-12)]
        sommet["main_d"]=[("X",-12),("Y",24)]
        chute["main_d"]=[("X",10),("Y",8)]

    def ancrer(pose, profondeur, transfert=0):
        pose = dict(pose)
        pose["_dep"] = (transfert*k, (profondeur-.042)*.39*k, -profondeur*k)
        return appuis(pose)

    def rapprocher(pose, cible, taux, os):
        for nom in os:
            pose[nom] = [(a,d*(1-taux)) for a,d in pose.get(nom,[])] + [
                (a,d*taux) for a,d in cible.get(nom,[])]

    bras_libre = ("clavicule_g","bras_g","avantbras_g","main_g")
    haut_corps = bras_libre + ("clavicule_d","bras_d","avantbras_d","main_d",
                               "colonne","poitrine","cou","tete")
    # Résoudre les quatre clés d'appui du premier quart de l'élan.
    # La durée de lecture en jeu est réglée dans MajMaillage.
    def elan(base):
        cles = [(0,base)]
        cible = ((-.036 if visee_mobile else .044)*k, .102*.39*k, -.144*k)
        for i in range(1,5):
            taux = math.sin(i*math.pi/8)
            charge = fusion(base,{
                "_dep": tuple(a+(b-a)*taux for a,b in zip(base["_dep"],cible)),
                "colonne":[("X",12*taux),("Z",(5 if visee_mobile else -5)*taux)],
                "poitrine":[("X",6*taux)],
                "tete":[("X",-10*taux)],
                "bras_g":[("X",(-10 if visee_mobile else 3)*taux)],
                "bras_d":[("X",9*taux)]})
            if not visee_mobile:
                rapprocher(charge,depart,.12*taux,bras_libre)
            cles.append((i,appuis(charge)))
        detente = ancrer(fusion(depart,{
            "colonne":[("X",9)],"tete":[("X",-5)]}),.042)
        if not visee_mobile:
            # Lâcher le revers en dépliant le coude avant de lancer le bras.
            rapprocher(detente,base,.56,bras_libre)
        return cles + [(8,detente),(16,depart)]

    contact = ancrer(contact,.042)
    def amortir(en_visee):
        # Échantillonnage à chaque image pour empêcher les pieds de déraper
        # entre deux clés d'accroupissement.
        cles=[]
        for i in range(13):
            t=i/12
            if i == 0:
                cles.append((i,contact))
                continue
            if i == 12:
                cles.append((i,visee(0) if en_visee else repos(0)))
                continue
            poids=math.sin(.5*math.pi*i/3) if i<3 else math.cos(.5*math.pi*(i-3)/9)**2
            compression=.042+.138*poids
            if en_visee:
                pose=fusion(visee(0),{
                    "colonne":[("X",15*poids),("Z",-5*poids)],
                    "poitrine":[("X",6*poids)],
                    "tete":[("X",-13*poids)],
                    "bras_g":[("X",-11*poids),("Y",-11*poids)],
                    "avantbras_g":[("X",-9*poids)]})
                if i<3: rapprocher(pose,contact,1-i/3,haut_corps)
            else:
                pose=bond(0,0,0,0,0,0,-5+41*poids,-12+35*poids,-19-2*poids,
                          -22-3*poids,3+18*poids,0,29-20*min(t*4,1))
                if not visee_mobile:
                    # Bras gauche en contrepoids du droit qui longe la cape.
                    equilibrer(pose,28+7*poids,-8-21*poids,-29-22*poids,6-11*poids)
            pose=ancrer(pose,compression,(-.038 if visee_mobile else .038)*poids)
            if not en_visee and i>4:
                taux=(i-4)/8
                taux=taux*taux*(3-2*taux)
                base=repos(0)
                rapprocher(pose,base,taux,haut_corps)
                pose["_dep"] = tuple(a*(1-taux)+b*taux for a,b in zip(pose["_dep"],base["_dep"]))
                appuis(pose)
            cles.append((i,pose))
        return cles
    action(arm, "saut_elan", elan(repos(0)))
    action(arm, "saut_air", [(0,depart),(6,montee),(14,sommet),(23,chute),(35,contact)])
    action(arm, "saut_reception", amortir(False))
    # Arme légère tenue à une main. L'épaule guide le canon, le bras
    # opposé équilibre la silhouette. Le souffle n'incline pas la bouche.
    def visee(t):
        s = math.sin(t * 2 * math.pi)
        angle = P["ang"]
        return ancrer({"bras_d":[("Y",-angle),("X",-90)],
                "colonne":[("X",6-1.6*s),("Z",5)],
                "poitrine":[("X",1+s),("Z",4)],
                "bras_g":[("Y",angle-23),("X",-7+3*s)],
                "avantbras_g":[("X",-40-3*s),("Z",-6)], "main_g":[("X",5)],
                "tete":[("Y",-6),("Z",-10),("X",-2+s)],
                },.042)
    if visee_mobile:
        action(arm,"visee_elan",elan(visee(0)))
        action(arm,"visee_reception",amortir(True))
    action(arm, "visee", [(i * 15, visee(i / 4)) for i in range(5)])
    if visee_mobile:
        def viser_en_marchant(t):
            pose = visee(t)
            pas_tir = pas(t)
            for n, valeur in pas_tir.items():
                if n.startswith(("cuisse_", "jambe_", "pied_", "_dep")):
                    pose[n] = valeur
            return pose
        action(arm, "ViseeMobile", [(i, viser_en_marchant(i/24)) for i in range(25)])
        # Même appui gauche centré à t=.28 que pas(). En reculant le pied
        # retrouve la pointe avant le talon. Le torse reste face à la cible.
        action(arm, "visee_arriere", [
            (i,viser_en_marchant((.56-i/32)%1)) for i in range(33)])

        def chasse(t, sens, avant):
            # Le repère Blender a +X à gauche, la touche droite demande donc
            # un déplacement relatif du pied d'appui vers +X.
            pose=visee(t)
            distance = .91 if avant == 0 else 1.06
            cote = sens if avant == 0 else sens*math.sqrt(.5)
            face = avant*math.sqrt(.5)
            u = math.tau*(t-.28)
            ouverture = .5+.5*sens*math.sin(u)
            bas = .088 + .035*ouverture + .005*math.cos(2*u-.31)
            # Décaler le bassin sur le pied porteur. La poitrine compense
            # avec un léger retard, le regard précède le déplacement.
            transfert = math.cos(u-.23)
            retour = math.cos(u-.56)
            pose["_dep"] = (k*(.055*transfert-.016*cote),0,-bas*k)
            pose["colonne"] += [("Y",-4.5*transfert-4*cote),("Z",4*retour)]
            pose["poitrine"] += [("Y",1.6*retour),("Z",2.5*retour)]
            pose["tete"] += [("Y",3*transfert+3*cote),("Z",-5.5*retour)]
            pose["bras_g"] += [("Y",-5.5*retour),("X",6*math.sin(u-.33))]
            pose["avantbras_g"] += [("X",-8*math.sin(u-.71))]
            for nom, signe in (("g",1),("d",-1)):
                phase = (t+.22+(0 if signe>0 else .5))%1-.5
                a=abs(phase)
                # Appui à vitesse constante, transition tangentielle puis
                # retour en suspension. Écarter les bottes avant le chassé.
                if a<=.16:
                    chemin=a
                elif a<.20:
                    chemin=a-(a-.16)**2/.08
                else:
                    chemin=.18*math.cos(.5*math.pi*(a-.20)/.30)
                chemin=math.copysign(distance*chemin,phase)
                # Le pied directeur cherche le sol du talon. Le pied qui
                # suit rase le dallage et revient plus tôt sous le bassin.
                directeur=signe*sens<0
                vol=math.sin(.5*math.pi*max(0,a-.16)/.34)**2
                levee=(.078 if directeur else .038)*vol
                pointe=(8 if directeur else 4)*vol*math.sin(phase*math.tau)
                avance=face*chemin-.06*signe+(-.039 if directeur else .020)*vol
                largeur=signe*(.038+.106*abs(cote))+cote*chemin
                jambe(pose,nom,avance,levee,pointe=pointe,
                      largeur=largeur,cap=signe*10-sens*(6 if directeur else 2)*vol)
            return pose

        for sens,nom in ((1,"droite"),(-1,"gauche")):
            for avant,prefixe in ((0,""),(1,"avant_"),(-1,"arriere_")):
                action(arm,"visee_"+prefixe+nom,[
                    (i,chasse(i/32,sens,avant)) for i in range(33)])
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
