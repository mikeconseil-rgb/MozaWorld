"""Gants de voyage, et lance-lumière d'Arnaud. Cotes locales en millimètres."""
from math import sin, cos, pi
from mathutils import Vector as V

def fabriquer(p, cote, enfant, corde, boule, nappe, flexion, detente):
    os = "main_" + cote
    arme = enfant and cote == "d"
    sens = 1 if cote == "d" else -1
    origine = p["po_" + cote]
    avant = p["dir_" + cote]
    haut = V((0, -1, 0))
    dedans = haut.cross(avant) * sens
    unite = .001 if enfant else .00132

    def point(f, i, h):
        return origine + (avant*f + dedans*i + haut*h)*unite

    def cible(objet, table, transformer):
        # Comme pour les yeux, mémoriser les positions avant la jonction.
        # Aucun autre sommet du gant, de l'arme ou de la manche ne suit.
        for v in objet.data.vertices:
            table[tuple(round(u, 6) for u in v.co)] = transformer(v)

    def fil(coords, r, m="Gant", pose=None):
        rayons = [v*unite for v in r] if isinstance(r, list) else r*unite
        centres = [point(*xyz) for xyz in coords]
        tube = corde(centres, rayons, m, os)
        if pose is not None:
            # Transport rigide de chaque section dans le repère de la nouvelle
            # tangente. Les volumes et les surpiqûres suivent les phalanges.
            fin = [point(*xyz) for xyz in pose]
            n = len(tube.data.vertices)//len(centres)
            assert n*len(centres)==len(tube.data.vertices) and len(fin)==len(centres)
            def axe(l, j):
                return (l[min(j+1,len(l)-1)]-l[max(0,j-1)]).normalized()
            rotations = [axe(centres,j).rotation_difference(axe(fin,j)) for j in range(len(fin))]
            def deplacer(v):
                j = v.index//n
                return fin[j] + rotations[j] @ (v.co-centres[j])
            cible(tube, detente if arme else flexion, deplacer)

    def rond(xyz, r, m, pose=None):
        objet = boule(point(*xyz), (r*unite,)*3, m, os)
        if pose is not None:
            delta = point(*pose)-point(*xyz)
            cible(objet, detente if arme else flexion, lambda v: v.co+delta)

    def anneau(f, i, h, rayon_i, rayon_h, thenar=0):
        # Le relief du pouce naît dans la paume. Quand celle-ci se referme
        # sur le manche, le muscle roule vers l'intérieur et libère le canon.
        ligne = []
        for j in range(40):
            a = sens*j*pi/20
            c, s = cos(a), sin(a)
            relief = thenar*max(0,cos(a-(.48 if arme else .68)))**5
            # Creux palmaire entre la base du pouce et le bord ulnaire.
            creux = max(0,c)**8*max(0,1-((f-44)/32)**2)
            # L'arc des métacarpiens remonte côté auriculaire.
            retrait = max(0,-s)**2*max(0,f-48)*.24
            ligne.append(point(f-retrait, i+rayon_i*c+relief-2.4*creux,
                               h+rayon_h*s+relief*(.29 if arme else .68)))
        return ligne

    # Section ovale au poignet, dos bombé, bord de paume oblique.
    profil = [(-17,0,0,25,26),(0,0,0,26,29),(10,-1,0,25,30,4),
              (19,-4,0,24,33,12),(29,-7,0,21,35,19),(37,-10,0,19,36,20),
              (44,-13,0,17,37,15),(51,-16,0,15,37,5),
              (57,-18,-1,13,37),(66,-18,-2,10,33),
              (71,-18,-2,3,26),(72,-18,-2,.6,8)] if arme else [
              (-17,0,0,25,26),(0,0,0,25,29),(10,0,0,23,31,3),
              (20,0,0,22,34,8),(31,0,0,21,36,13),(40,-1,0,20,38,13),
              (49,-1,0,19,39,9),(57,-2,0,18,40,4),(64,-2,0,17,40,1),
              (71,-3,0,13,37),(77,-3,1,7,32),(80,-3,1,1,19)]
    nappe([anneau(*ligne) for ligne in profil], "Gant", os)
    fil([(-21,0,0),(-17,0,0),(-6,0,0),(1,0,0)], [31,34,34,30], "Fauve")
    fil([(-19,0,0),(-16,0,0)], 34.4, "Laiton")
    # Dos du gant renforcé, trois nervures et un rivet de cuivre.
    for j in (-1,0,1):
        fil([(9,-24,j*10),(26,-27 if arme else -21,j*14),
             (46,-29 if arme else -18,j*17),(57,-28 if arme else -16,j*18)],
            [1,2.2,2,1.1], "Fauve")
    rond((8,-26,0),4,"Orfin")
    for j in range(16):
        a = j*pi/8
        fil([(-8,34.3*cos(b),34.3*sin(b)) for b in [a,a+.20]],1.15,"Orfin")

    def sections(coords, rayon):
        # Arrondis entre phalanges, bouts hémisphériques, cuir clair aux articulations.
        l = list(map(V, coords))
        pts = [l[0]]
        rr = [rayon*1.04]
        for j in range(1,len(l)-1):
            a,b,c = l[j-1:j+2]
            ep = rayon*(1.02-.055*j)
            pts.extend([b.lerp(a,.24), b*.88+(a+c)*.06, b.lerp(c,.24)])
            rr.extend([ep*.95,ep*1.06,ep])
        pts.append(l[-1])
        rr.append(.78*rayon)
        a,b = l[1],l[2]
        return pts,rr,[a.lerp(b,.28),a.lerp(b,.39)]

    def doigt(coords, rayon, pose=None):
        pts,rr,couture = sections(coords,rayon)
        plis,marque = None,None
        if pose is not None:
            plis,_,marque = sections(pose,rayon)
        fil(pts,rr,pose=plis)
        rond(pts[-1],rr[-1],"Gant",plis[-1] if plis else None)
        fil(couture,rayon*.98,"Fauve",marque)

    def courber(coords, angles):
        # Rotations absolues des segments dans le plan de fermeture de
        # la main. Longueurs et écarts latéraux des doigts inchangés.
        res = [V(coords[0])]
        for a,b,angle in zip(coords,coords[1:],angles):
            df,di,dh = V(b)-V(a)
            c,s = cos(angle),sin(angle)
            res.append(res[-1]+V((df*c-di*s,df*s+di*c,dh)))
        return res

    if not arme:
        for j,(longueur,r) in enumerate([(62,9.3),(68,9.6),(63,9.1),(51,8)]):
            hauteur = 28.5-j*19
            f = 67-1.3*(j-1)**2
            i = -4
            points = [(f,i,hauteur)]
            for ratio,angle in [(.45,7+4*j),(.31,27+6*j),(.24,43+7*j)]:
                a = angle*pi/180
                f += longueur*ratio*cos(a)
                i += longueur*ratio*sin(a)
                hauteur += (1.5-j)*.8
                points.append((f,i,hauteur))
            # L'auriculaire s'enroule davantage que l'index. Au maximum
            # les doigts restent décollés du gant, sans faire un poing.
            angles = [(a+j*1.5)*pi/180 for a in (19,40,54)]
            doigt(points,r,courber(points,angles))
        doigt([(14,6,15),(30,17,31),(51,28,42),(71,34,43)],12.4,
              [(14,6,15),(30,17,31),(50,32.3,38),(66,44.3,32)])
        return

    # L'âme de la poignée est centrée en (68,4). La garniture ovale
    # comble le creux palmaire sans déplacer la bouche du lance-lumière.
    # Les trois derniers doigts se referment autour, l'index sur la détente.
    for j,h in enumerate([6,-12,-29]):
        # Le bord cubital se replie en retrait. Chaque doigt épouse
        # le cylindre en finissant sa course à une profondeur distincte.
        doigt([(54-2*j,-18,h),(76-j,-18,h+.4*j),(91-.65*j,1-j,h),
               (81-.4*j,23-j,h-.52*j),(63+2*j,25.4-.45*j,h+.6*j)],9.05-.42*j)
    index = [(54,-18,22),(79,-16,21),(100,-11,19),(108,4,12)]
    course = .21
    doigt(index,8.8,courber(index,(0,.4*course,1.1*course)))
    # Le pouce s'oppose au majeur et vient s'appuyer sur la joue interne.
    doigt([(13,10,12),(30,22,22),(49,26,21),(70,27,22)],11.35)
    fil([(68,4,-44),(68,4,39)],13,"Indigo")
    def poignee(h,largeur):
        return [point(68+largeur*cos(a),4+14.2*sin(a),h)
                for a in [j*pi/16 for j in range(32)]]
    # La doublure ajoute 1,5 mm de chaque côté. Talon de cuir sous l'auriculaire.
    nappe([poignee(h,w) for h,w in [(-41,13.8),(-35,13.1),(-15,13.4),
                                     (8,13.9),(20,13.5),(28,15.2),(33,14.2)]],"Cuir",os)
    fil([(68,4,-41),(68,4,-37)],16.6,"Fauve")
    # Une petite garde sous le canon ancre la fourche pouce-index.
    fil([(40,3,34),(49,4,31),(68,4,29),(79,4,32)],
        [4.5,6,8,6],"Ecaille")
    fil([(68,4,-46),(68,4,-39)],16,"Laiton")
    # Même clé que l'index : la gâchette pivote autour de son axe supérieur.
    # Son arrondi touche la pulpe au lieu de pénétrer au centre du doigt.
    def levier(angle):
        c,s = cos(angle),sin(angle)
        return [(102.46+df*c+dh*s,4,34-df*s+dh*c)
                for df,dh in [(0,0),(-3.8,-12),(-2.9,-18)]]
    fil(levier(0),2.65,"Orfin",levier(course))
    rond(levier(0)[-1],3.25,"Orfin",levier(course)[-1])
    # Les poses et la détente partagent le même mélange linéaire dans Unreal.
    # Contrôler aussi la mi-course, dans le repère millimétrique de la main.
    pulpe0=V(index[-1])
    pulpe1=courber(index,(0,.4*course,1.1*course))[-1]
    for t in (0,.5,1):
        appui=V(levier(0)[-1]).lerp(V(levier(course)[-1]),t)
        penetration=8.8*.78+3.25-(pulpe0.lerp(pulpe1,t)-appui).length
        assert 0 <= penetration <= 1.1, penetration
    # Carénage en laque rouge, bagues de bronze, chambre en verre et ailettes.
    fil([(25,0,48),(34,0,48),(48,0,48),(117,0,48),(137,0,48),(155,0,48)],
        [9,16,17,17,30,31],"Laque")
    fil([(43,0,48),(49,0,48)],19,"Laiton")
    fil([(55,0,48),(113,0,48)],18,"Laque")
    fil([(63,0,48),(107,0,48)],18.3,"Safran")
    fil([(69,0,48),(101,0,48)],19,"Laque")
    fil([(124,0,48),(135,0,48),(167,0,48),(177,0,48)],
        [25,33,33,25],"Laque")
    for f in (135,164):
        fil([(f-3,0,48),(f+3,0,48)],34,"Orfin")
    fil([(176,0,48),(228,0,48)],19,"Verre")
    for a in (j*pi/3 for j in range(6)):
        i,h = 20*cos(a),48+20*sin(a)
        fil([(176,i,h),(226,i,h)],3.2,"Chambre")
    fil([(220,0,48),(225,0,48),(239,0,48),(249,0,48)], [23,30,30,21],"Laiton")
    fil([(229,0,48),(235,0,48)],30.6,"Indigo")
    fil([(245,0,48),(255,0,48)],19,"Indigo")
    rond((252,0,48),12,"Cristal")
    for s in (-1,1):
        fil([(149,29*s,48),(149,36*s,48)],12,"Laiton")
        rond((149,36*s,48),7,"Chambre")
    fil([(114,0,63),(124,0,87),(144,0,83)], [6,5,4], "Indigo")
    rond((144,0,83),4,"Cristal")
