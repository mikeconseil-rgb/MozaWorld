"""Portraits des deux voyageurs, dans le repère de tenues.py (avant -Y).

Le modelé des paupières, du nez et de la barbe partage la même surface de
référence. Les traits épousent le volume du visage, même vu de trois quarts.
"""
from math import pi, sin, cos, sqrt, exp
from mathutils import Matrix, Vector as V


def fabriquer(p, enfant, corde, boule, nappe, paupieres, effort, regard, cheveux):
    rayon = p['R']
    centre = V((0, 0, p['teteC']))
    tete = 'tete'

    def monde(q):
        return centre + rayon * V(q)

    def trait(points, r, ton='Encre'):
        rayons = [a*rayon for a in r] if isinstance(r, list) else rayon*r
        return corde([monde(q) for q in points], rayons, ton, tete)

    def feuille(lignes, ton, ferme=False, encre=False):
        # La doublure des capes est de 3 mm. Pour les motifs du visage,
        # la réduire à 0,3 mm, sans toucher aux autres pièces du costume.
        e = 10 if encre else 1
        obj = nappe([[monde(q)*e for q in ligne] for ligne in lignes], ton, tete, ferme)
        if encre:
            obj.data.transform(Matrix.Scale(1/e, 4))
        return obj

    def pas(n):
        return [i/n for i in range(n+1)]

    def lisse(cles, n):
        # Interpolation de Catmull-Rom. Même trajectoire pour flanc et arête.
        trajet = []
        for i in range(len(cles)-1):
            a, b = cles[max(0,i-1)], cles[i]
            c, d = cles[i+1], cles[min(len(cles)-1,i+2)]
            for j in range(n):
                t = j/n
                trajet.append(tuple(y + .5*t*(z-x + t*(2*x-5*y+4*z-w + t*(3*(y-z)+w-x)))
                                    for x,y,z,w in zip(a,b,c,d)))
        return trajet + [cles[-1]]

    # Z, demi-largeur, profondeur du profil facial, nuque, relief du nez.
    # Le menton du garçon est plus court, l'arcade du rôdeur plus marquée.
    profil = [
        (-.99, .035, .55, -.49, 0),
        (-.94, .205, .69, -.23, 0),
        (-.83, .40, .745, .18, 0),
        (-.66, .60, .795, .51, 0),
        (-.50, .715, .846, .69, .012),
        (-.405, .77, .844, .77, .052),
        (-.355, .79, .85, .81, .147),
        (-.30, .81, .86, .84, .13),
        (-.20, .83, .856, .89, .098),
        (-.07, .85, .849, .929, .079),
        (.095, .864, .875, .96, .04),
        (.24, .862, .885, .967, 0),
        (.43, .835, .848, .922, 0),
        (.62, .763, .743, .818, 0),
        (.79, .641, .583, .68, 0),
        (.94, .404, .34, .47, 0),
        (1.01, .078, .025, .12, 0),
    ]
    if enfant:
        profil = [(z + .052*max(0, -z-.4), x*(1.035+.178*exp(-((z+.797)/.218)**2)), f, b, n*.67)
                  for z,x,f,b,n in profil]
    else:
        profil=[(z, x*(1+.13*exp(-((z+.73)/.31)**2)),f,b,n*1.02) for z,x,f,b,n in profil]
    sections = lisse(profil, 3)

    def section(z):
        for a, b in zip(sections, sections[1:]):
            if z <= b[0]:
                t = max(0, (z-a[0])/(b[0]-a[0]))
                return [u+t*(v-u) for u,v in zip(a[1:], b[1:])]
        return sections[-1][1:]

    def devant(x, z, w, f, nez):
        # Pommette, creux de l'orbite et arête nasale en continuité.
        u = abs(x)/w
        joue = .043*exp(-((abs(x)-.49)/.21)**2 - ((z+.275)/.155)**2)
        orbite = .027*exp(-((abs(x)-.386)/.25)**2 - ((z+.056)/.15)**2)
        recul = max(0., -z-.69)*1.73
        return -recul-(f-recul)*max(0, 1-u**2.55)**.5 - nez*exp(-(x/.101)**2) - joue + orbite

    def face(x, z, relief=0):
        w, f, _, n = section(z)
        return V((x, devant(x,z,w,f,n)-relief, z))

    def anneau(z, w, f, b, nez):
        ligne = []
        for i in range(80):
            a = i*pi/40
            x = w*sin(a)
            recul = max(0., -z-.69)*1.73
            y = devant(x,z,w,f,nez) if cos(a) >= 0 else -recul-(b+recul)*cos(a)
            ligne.append((x, y, z))
        return ligne

    feuille([anneau(*s) for s in sections], 'Derme', True, True)

    # La nuque remonte derrière la mâchoire, sous la masse des cheveux.
    # Le haut doit rester pris dans le crâne lorsque la tête s'incline.
    k = p['k']
    jonction = p['teteC'] - .59*rayon
    cou = []
    for z, rx, ry, recul in [
        (p['cou0']-.030*k,.088,.079,.009),
        (p['cou0']+.013*k,.073,.072,.010),
        (p['cou1'],.066,.065,.012),
        (jonction,.068,.068,.017),
        (jonction+.028*k,.058,.054,.016),
    ]:
        cou.append([(k*rx*sin(a),k*(recul-ry*cos(a)),z)
                    for a in (i*pi/20 for i in range(40))])
    nappe(cou,'Derme','cou',True)

    # Toutes les plages de dessin suivent la peau (pas de globes rapportés).
    def aplat(x0, x1, limites, ton, saillie, nx=16, nz=4, paupiere=False, expression=None):
        def ligne(t):
            x = x0+(x1-x0)*t
            bas, haut = limites(t)
            return [face(x, bas+max(.001, haut-bas)*u, saillie) for u in pas(nz)]
        ob = feuille([ligne(t) for t in pas(nx)], ton, encre=True)
        # Avant join(), conserver ces sommets pour la clé de clignement.
        # Uniquement le blanc, les iris, reflets, pupilles et traits de cils.
        if expression:
            for v in ob.data.vertices:
                q=(v.co-centre)/rayon
                if expression=='sourcil':
                    # Rapprocher les arcades au moment de viser.
                    z=q.z-.065+.11*abs(q.x)
                    cible=face(q.x*.967,z,.028)
                elif expression=='dent':
                    cible=face(q.x,-.56,-.018)
                else:
                    z=-.548-.020*(q.x/.305)**2+.38*(q.z+.553)
                    cible=face(q.x*.80,z,.021)
                effort[tuple(round(c,6) for c in v.co)]=monde(cible)
        if paupiere:
            cil = ton=='Encre' and saillie>=.047
            for v in ob.data.vertices:
                q = (v.co-centre)/rayon
                t = max(0,min(1,(abs(q.x)-interieur)/large))
                z = -.11-.012*t-.049*sin(pi*t)
                # Le bord supérieur devient le trait fermé. Le bord
                # inférieur et les iris disparaissent juste sous la peau.
                visible = cil and saillie >= .049
                if visible:
                    z += .82*(q.z-oeil(t)[1])
                elif .020 <= saillie <= .044:
                    # Glissement bref de l'iris et de ses éclats sur la joue.
                    x1=q.x+.044
                    lo,hi=oeil(max(0,min(1,(abs(x1)-interieur)/large)))
                    regard[tuple(round(c,6) for c in v.co)] = monde(
                        face(x1,max(lo,min(hi,q.z)),saillie))
                fermeture=face(q.x,z,.032 if visible else -.024)
                paupieres[tuple(round(c,6) for c in v.co)] = monde(fermeture)

    def ovale(cx, cz, rx, rz, ton, saillie, cadre=None):
        def bords(t):
            k = rz*sqrt(max(0,1-(2*t-1)**2))
            lo, hi = cz-k, cz+k
            if cadre:
                bas, haut = cadre(cx+rx*(2*t-1))
                lo, hi = max(bas,lo), min(haut,hi)
            return lo,hi
        aplat(cx-rx,cx+rx,bords,ton,saillie,20,5,paupiere=True)

    for s in (-1,1):
        # Pavillon à hélix dessiné, conque en retrait et lobe.
        contour = [(.79,-.28),(.87,-.31),(.95,-.219),(1.005,-.052),
                   (.996,.05),(.954,.088),(.886,.064),(.803,-.016)]
        def pavillon(d, y):
            return [(s*(.876+d*(x-.876)), y+.27*(x-.88), -.123+d*(z+.123)) for x,z in contour]
        feuille([pavillon(.1,.048),pavillon(.86,.03),pavillon(1,-.059),
                 pavillon(.78,-.122),pavillon(.05,-.10)], 'Derme', True)
        feuille([pavillon(.08,-.119),pavillon(.55,-.13)], 'OmbrePeau', True, True)
        trait([(s*.874,-.151,-.219),(s*.908,-.136,-.12),(s*.87,-.13,-.079)],
              [.004,.023,.004],'Derme')

        # Paupières arrondies, commissures au même niveau.
        interieur, exterieur = (.151,.567) if enfant else (.184,.577)
        large = exterieur-interieur
        hauteur = .138 if enfant else .114
        def oeil(t):
            arc = max(0,sin(pi*t))**.51
            ligne = -.068 - .023*t + (.008*s if enfant else .006*s)*arc
            return ligne - hauteur*.82*arc, ligne + hauteur*arc
        def cadre(x):
            return oeil((abs(x)-interieur)/large)
        aplat(s*interieur,s*exterieur,oeil,'IvoireOeil',.011,26,9,paupiere=True)
        iris = s*(.357 if enfant else .382) - .008
        zi = -.079 + (.014 if enfant else .007)*s
        r = .111 if enfant else .095
        ovale(iris,zi,r,1.31*r,'Encre',.021,cadre)
        ovale(iris,zi-.025,.84*r,1.01*r,'Ambre' if enfant else 'Lagon',.028,cadre)
        ovale(iris,zi+.016,.51*r,.94*r,'Encre',.035,cadre)
        ovale(iris-.039,zi+.035,.031 if enfant else .024,.028,'RefletOeil',.043,cadre)
        ovale(iris+.043,zi-.057,.013,.012,'RefletOeil',.041,cadre)
        def haut(t):
            z = oeil(t)[1]
            return z-.015, z+.002+.013*sin(t*pi*.77)
        def bas(t):
            z = oeil(t)[0]
            return z-.003-.014*t, z+.004
        aplat(s*interieur,s*exterieur,haut,'Encre',.05,26,2,paupiere=True)
        aplat(s*interieur,s*exterieur,bas,'Encre',.047,24,2,paupiere=True)
        def sourcil(t):
            z = .115+.001*t+.075*sin(pi*t) + (.011*s if enfant else .015*s)
            return z,z+.006+(.042 if enfant else .059)*sin((.12+.88*t)*pi)**.73
        aplat(s*.097,s*.707,sourcil,'Meche',.025,21,2,expression='sourcil')
        # Traits courts sous l'orbite et contour inférieur de la narine.
        if enfant:
            for k in range(3):
                aplat(s*(.446+.061*k),s*(.48+.061*k),
                      lambda t: (-.337+.045*t,-.327+.045*t),'OmbrePeau',.015,4,1)
        else:
            aplat(s*.484,s*.68,lambda t: (-.228+.105*t,-.223+.105*t+.016*sin(pi*t)),
                  'OmbrePeau',.014,10,1)
        aplat(s*.025,s*.104,lambda t: (-.402+.029*t,-.4+.028*t+.017*sin(pi*t)),
              'OmbrePeau',.014,8,2)

    # Bouche dessinée en coin. La réserve claire n'apparaît que sur le sourire.
    def sourire(t):
        z = -.557 + (.055 if enfant else .033)*(2*t-1)**2 + (.006 if enfant else .023)*(t-.5)
        return z-(.058 if enfant else .021)*sin(pi*t), z+.009+.012*sin(pi*t)
    bouche = .308 if enfant else .298
    aplat(-bouche,bouche,sourire,'Encre',.015,22,3,expression='bouche')
    if enfant:
        def eclat(t):
            z = sourire(.14+.72*t)[1]-.012
            return z-.047*sin(pi*t)**.63,z
        aplat(-.72*bouche,.72*bouche,eclat,'IvoireOeil',.025,16,2,expression='dent')
    aplat(-.106,.084,lambda t: (-.644+.018*t,-.644+.018*t+.016*sin(pi*t)),
          'OmbrePeau',.011,8,1)

    # Calotte sombre en retrait. L'implantation descend à la nuque et
    # remonte aux tempes pour dégager les oreilles et les branches des lunettes.
    def racine(a, t):
        f = max(0,cos(a))
        angle = (.032+(1.63-(.625 if enfant else .97)*f**2 + .69*max(0,-cos(a))-.032)*t)
        return (.946*sin(a)*sin(angle),.035-1.02*cos(a)*sin(angle),
                .03+1.101*cos(angle))
    feuille([[racine(i*pi/32,t) for i in range(64)] for t in pas(13)],'Racine',True)

    def meche(cles, normale, couleur, reflet=None, volume=.47):
        # Le relief des mèches est une lentille anguleuse. Un seul ruban de
        # lumière suit son arête et s'amincit avant la pointe.
        courbe = lisse(cles, 4)
        centres = [V(q[:3]) for q in courbe]
        contours, reflets = [], []
        n = V(normale).normalized()
        for i,c in enumerate(centres):
            t = i/(len(centres)-1)
            tangente = (centres[min(len(centres)-1,i+1)]-centres[max(0,i-1)]).normalized()
            axe = tangente.cross(n).normalized()
            dessus = axe.cross(tangente).normalized()
            largeur = max(.006,courbe[i][3])
            def profil_boucle(q, relief):
                return c + largeur*(axe*q + dessus*volume*relief)
            contours.append([profil_boucle(q,h) for q,h in [
                (-1,0),(-.71,.55),(-.24,1),(.24,.88),(.73,.47),(1,0),(.52,-.65),(-.51,-.65)]])
            if reflet and .18<t<.81:
                ep = .29*sin((t-.18)/.63*pi)**1.3
                gauche = -.23+.28*t
                # Le bandeau suit la facette entre -0,24 et +0,24.
                reflets.append([profil_boucle(q,1-.25*(q+.24))+dessus*.018
                                for q in (gauche, min(.24,gauche+ep))])
        morceaux=[feuille(contours,couleur,True)]
        if len(reflets)>1:
            morceaux.append(feuille(reflets,reflet,encre=True))
        for obj in morceaux:
            for v in obj.data.vertices:
                q=(v.co-centre)/rayon
                # L'implantation et les mèches devant les lunettes restent fixes.
                bas=max(0,min(1,(-q.z-.40)/1.53)) if q.y>.16 else 0.
                sommet=.21*max(0,min(1,(.62-q.z)/.43)) if enfant and q.y<-.53 else 0.
                if bas+sommet>.001:
                    cheveux[tuple(round(c,6) for c in v.co)]=monde(q+V((
                        .36*bas**2-.24*sommet, .64*bas**2+.21*sommet,
                        .29*bas**2+.095*sommet)))

    # Des touffes en retrait forment la masse arrière. Des pointes inégales
    # et un léger déhanchement interrompent la symétrie de part et d'autre.
    for j in range(-6,7):
        a = j*.232
        x, y = sin(a), cos(a)
        normal = (x,y,.14)
        if enfant:
            bout = -.876+.54*abs(x)+.121*sin(7.6*j)
            meche([(.26*x,.29*y,1.046,.132),(.78*x,.843*y,.76,.216),
                   (.976*x,1.044*y,.29,.194),(.936*x,.928*y,bout+.34,.161),
                   (.851*x+.073,.718*y,bout+.092,.088),
                   (.946*x+.104,.767*y,bout,.006)],normal,
                  'Meche' if j%3 else 'Racine','Chataigne' if j%2 else None)
        else:
            bout = -2.26+.51*abs(x)+.126*cos(2.42*j)
            meche([(.29*x,.32*y,1.06,.125),(.823*x,.801*y,.706,.206),
                   (.97*x,1.039*y,.08,.24),(.917*x,1.044*y+.166,-.859,.229),
                   (.84*x-.07,1.008*y+.457,bout+.264,.166),
                   (.92*x-.308,.95*y+.72,bout,.005)],normal,
                  'Racine' if j%3 else 'Meche','Meche' if j%3 else 'Chataigne',.58)

    if enfant:
        # Frange châtain, raie courte entre deux mèches et tempes arrondies.
        # La ligne générale est horizontale, avec une pointe qui tombe à gauche.
        for j in range(-7,8):
            u=j/7
            x=.85*u
            z=[-.032,.10,.175,.271,.146,.273,.32,.244,.308,.292,.239,.273,.204,.096,-.054][j+7]
            fin=x+.032*sin(j*4.9)-.018
            y=-1.029+.51*x*x
            meche([(-.088+.25*x,-.142,1.099,.076),
                   (.58*x-.048,-.72+.21*x*x,.873,.144),
                   (.92*x-.018,y+.028,.56,.13),
                   (x,y,z+.10,.097),
                   (fin,y+.014,z,.016)],
                  (x*.85,-1,.18),'Chataigne' if j%3 else 'Meche',
                  'CuivreFin' if j%3==1 else 'Chataigne',.39)
        for s in (-1,1):
            for j in range(4):
                y=-.46+.145*j
                meche([(-.13+.37*s,-.165,1.022,.13),
                       (.74*s,y*.84,.721,.211),(.937*s,y,.268,.147),
                       (.911*s,y,-.033-.063*j,.067),
                       (.889*s,y+.04,-.092-.054*j,.008)],
                      (s,-.55,.06),'Meche' if j%2 else 'Chataigne','Chataigne',.38)
    else:
        # Éventail de barbe poivre et sel. Les mèches démarrent haut sur
        # la joue et se rejoignent sous le menton avec une pointe décalée.
        for j in range(-6,7):
            u = j/6
            x = .699*u
            debut = -.795+.413*abs(u)**2+.016*sin(1.8*j)
            attache = face(x,debut,.009)
            bout = -1.161+.50*abs(u)**2.4+.054*sin(j*2.7)
            meche([(*attache,.025),(x*.986,attache.y-.026,debut-.097,.097),
                   (x*.883,attache.y-.043,bout+.143,.084),
                   (x*.85+.011,attache.y-.028,bout,.005)],
                  (.9*u,-1,-.16),'Cendre' if abs(j)>3 or j==0 else 'Meche',
                  'ArgentGris' if j%4 else None,.53)

        # Moustache pleine, raccords du bouc et mèches grises aux tempes.
        for s in (-1,1):
            def moustache(t):
                z=-.421-.027*t-.046*t**5
                return z-.049+.024*t,z+.021+.016*sin(t*pi)
            aplat(s*.003,s*.416,moustache,'Meche',.042,25,4)
            for i in range(3):
                aplat(s*(.022+.115*i),s*(.052+.115*i),
                      lambda t: (-.428-.043*t,-.419-.041*t),'Cendre',.052,5,2)
            meche([(*face(s*.35,-.474,.039),.052),(*face(s*.414,-.553,.045),.047),
                   (*face(s*.398,-.705,.031),.051),(*face(s*.362,-.86,.034),.016)],
                  (s*.55,-1,.04),'Meche','Cendre',.51)
        # Monture ovale en métal gris. La monture reste ouverte, afin que le
        # visage soit lisible même avec les reflets très lumineux du lac.
        for s in (-1,1):
            def cercle(a):
                x = .397+.336*cos(a)
                return s*x, -1.025+.20*x*x,-.067+.279*sin(a)
            trait([cercle(i*pi/24) for i in range(49)],.022,'Cendre')
            trait([cercle(0),(.815*s,-.836,-.057),(.904*s,-.412,-.013),
                   (.925*s,-.058,-.019),(.91*s,.041,-.11)],
                  [.027,.026,.024,.021,.01],'Ecaille')
            trait([cercle(.11),cercle(0),cercle(-.094)],.031,'Cendre')
            trait([cercle(a) for a in (1.74,1.97,2.21)],
                  [.005,.023,.003],'ArgentGris')
        trait([(-.067,-1.023,-.019),(0,-1.051,.014),(.067,-1.023,-.019)],.019,'Cendre')

        for s in (-1,1):
            # Une raie haute et des retours de boucles ouverts sur la tempe.
            for j in range(4):
                a = .475+j*.276
                x,y = s*sin(a), -cos(a)
                meche([(-.15+.11*x,.201*y,1.052,.145),
                       (.502*x-.092,.66*y,1.023,.184),
                       (.93*x,.865*y,.843,.198),
                       (.96*x+.31*s,.70*y,.472-.168*j,.011)],
                      (x,y,.38),'Meche' if j%2==0 else 'Racine',
                      'Chataigne' if j%2==0 else 'Meche')
            meche([(-.192,-.606,.922,.107),(.35*s-.053,-.78,.916,.136),
                   (.72*s,-.704,.676,.154),(.842*s,-.616,.204,.107),
                   (.867*s,-.592,-.213,.005)],(.5*s,-1,.2),'Meche','Chataigne')
            meche([(.763*s,-.498,.648,.131),(.941*s,-.343,.047,.158),
                   (.864*s,-.422,-.513,.136),(.974*s,-.485,-1.19,.121),
                   (1.135*s,-.34,-1.64,.004)],(s,-1,0),'Racine','Meche')
        # Volume au-dessus de la raie et retombée oblique sur le front.
        meche([(-.49,-.426,.95,.088),(-.207,-.49,1.132,.135),
               (.091,-.437,1.157,.109),(.548,-.217,1.014,.004)],
              (0,-1,.52),'Meche','Chataigne')
