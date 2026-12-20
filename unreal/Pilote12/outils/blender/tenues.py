"""Blender 5.3 en arrière-plan, --python tenues.py -- <dossier de sortie>.
Deux tenues séparées pour les squelettes existants, en mètres, avant vers -Y.
"""
import os, sys, math
from math import sin, cos, pi
import bpy, bmesh
from mathutils import Vector as V, Matrix
sys.path.insert(0, os.path.dirname(__file__))
sys.dont_write_bytecode = True
import heros, gants, visages

def construire(enfant):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    p = heros.proportions(enfant)
    k = p["k"]
    arm = heros.squelette(p, not enfant)
    pieces, mats = [], {}
    def mat(n):
        if n not in mats:
            mats[n] = bpy.data.materials.new(n)
        return mats[n]
    def ajouter(o, os):
        g = o.vertex_groups.new(name=os)
        g.add(list(range(len(o.data.vertices))), 1, 'REPLACE')
        pieces.append(o)
        return o
    def boule(c, r, m, os):
        return ajouter(heros.sphere(m,V(c),r,mat(m),24,14),os)
    def corde(points, r, m, os):
        # Repère transporté de segment en segment pour que les anneaux
        # de section ne pivotent pas au passage des axes principaux.
        pts = list(map(V,points))
        anneaux = []
        for j,q in enumerate(pts):
            t = (pts[min(j+1,len(pts)-1)] - pts[max(j-1,0)]).normalized()
            u = t.orthogonal().normalized() if j==0 else (u - u.dot(t)*t).normalized()
            v = t.cross(u)
            rayon = r[j] if isinstance(r,list) else r
            anneaux.append([q + rayon*(u*cos(a)+v*sin(a)) for a in [i*pi/10 for i in range(20)]])
        n = 20
        faces=[(j*n+i,j*n+(i+1)%n,(j+1)*n+(i+1)%n,(j+1)*n+i)
               for j in range(len(pts)-1) for i in range(n)]
        faces += [tuple(reversed(range(n))),tuple(range(n*(len(pts)-1),n*len(pts)))]
        me=bpy.data.meshes.new(m)
        me.from_pydata([v for ligne in anneaux for v in ligne],[],faces)
        ob=bpy.data.objects.new(m,me)
        bpy.context.collection.objects.link(ob)
        ob.data.materials.append(mat(m))
        heros.lisse(ob)
        return ajouter(ob,os)
    def boite(c, dims, m, os, rayon=.012):
        bm=bmesh.new()
        bmesh.ops.create_cube(bm,size=1)
        bmesh.ops.transform(bm,matrix=Matrix.Translation(c) @ Matrix.Diagonal((*dims,1)),verts=bm.verts)
        bmesh.ops.bevel(bm,geom=list(bm.edges),offset=min(rayon,min(dims)*.44),segments=4,affect='EDGES')
        ob=heros.nouvel_objet(m,bm)
        ob.data.materials.append(mat(m))
        return ajouter(ob,os)
    def nappe(lignes,m,os,ferme=True):
        n=len(lignes[0])
        verts=[v for ligne in lignes for v in ligne]
        faces=[]
        for i in range(len(lignes)-1):
            for j in range(n if ferme else n-1):
                a=i*n+j
                b=i*n+(j+1)%n
                faces.append((a,b,b+n,a+n))
        me=bpy.data.meshes.new(m)
        me.from_pydata(verts,[],faces)
        ob=bpy.data.objects.new(m,me)
        bpy.context.collection.objects.link(ob)
        ob.data.materials.append(mat(m))
        heros.lisse(ob)
        md=ob.modifiers.new("Doublure","SOLIDIFY")
        md.thickness=.003
        md.offset=0
        heros.appliquer(ob)
        return ajouter(ob,os)
    def cercle(z,x,y,dy=0,dx=0,plis=0):
        return [(dx+x*cos(a),dy+y*sin(a),z+plis*sin(3*a)) for a in [i*pi/24 for i in range(48)]]
    def col(z,x,y,m,os,ep=.006,dy=0,dx=0):
        l=cercle(z,x,y,dy,dx)
        corde(l+[l[0]],ep,m,os)
    def rosace(cx,cy,cz,r,os,sens=1):
        def pt(a,d,prof=0):
            return (cx+sin(a)*r*d,cy+prof*sens,cz+cos(a)*r*d)
        corde([pt(i*pi/24,1) for i in range(49)],r*.046,'Laiton',os)
        corde([pt(i*pi/10,.84 if i%2==0 else .45,.002) for i in range(21)],r*.058,'Orfin',os)
        boule((cx,cy+.005*sens,cz),(r*.25,r*.11,r*.25),'Cristal',os)
    cuir, bleu = 'Cuir', ('Ardoise' if enfant else 'Grenat')
    haut, taille, base = p['haut'],p['taille'],p['bassin']
    # Pourpoint, col et ceinturon à plusieurs épaisseurs.
    nappe([cercle(taille+z*k,x*k,y*k) for z,x,y in [(-.077,.177,.147),(-.061,.183,.153),(.023,.175,.148),(.03,.17,.139),(.031,.123,.096)]],cuir,'bassin')
    for z in (-.06,.016):
        col(taille+z*k,(.182 if z<0 else .175)*k,(.153 if z<0 else .147)*k,'Laiton','bassin',.005*k)
    boite((0,-.154*k,taille-.021*k),(.088*k,.024*k,.067*k),'Laiton','bassin')
    for s in (-1,1):
        # Sacoche de selle. Soufflet elliptique, rabat arrondi cousu d'une pièce.
        centre = s*.147*k
        # Le rabat gauche est rapiécé, le droit conserve sa teinte fauve.
        teinte='Fauve' if s==-1 else ('Petrole' if enfant else 'Ecaille')
        def tour_poche(dz,l,h):
            return [V((centre+k*l*cos(a),k*(-.084+h*sin(a)),taille+dz*k))
                    for a in [i*pi/20 for i in range(40)]]
        nappe([tour_poche(dz,l,h) for dz,l,h in [
            (-.151,.006,.003),(-.146,.045,.031),(-.127,.057,.046),
            (-.048,.056,.049),(-.023,.05,.038),(-.021,.008,.006)]],cuir,'bassin')
        def rabat(q,t):
            a=q*1.17
            return V((centre+.059*k*sin(a),(-.084-(.044+.012*sin(t*2.22))*cos(a))*k,
                      taille-k*(.018+(.088-.026*q*q)*t)))
        nappe([[rabat(i/14,t/8) for i in range(-14,15)] for t in range(9)],teinte,'bassin',False)
        corde([rabat(i/14,.96)+V((0,-.0025*k,0)) for i in range(-14,15)],.0023*k,'Cuir','bassin')
        if s==1:
            for i in range(4):
                u=-.76+i*.125
                corde([rabat(u,.45+.04*i)+V((0,-.003*k,0)),
                       rabat(u+.08,.57+.04*i)+V((0,-.003*k,0))],.0014*k,'Laiton','bassin')
        boule(rabat(0,.7)+V((0,-.002*k,0)),(.010*k,.006*k,.010*k),'Orfin','bassin')
    # Basques fendues du Voyageur. Le haut tient sous la ceinture,
    # le bas accompagne chaque cuisse au lieu de traverser le genou.
    if not enfant:
        for s,nom in ((1,'g'),(-1,'d')):
            longueur=.296 if s==1 else .214
            def basque(u,t,profondeur=0):
                a=-2.10+u*3.18
                rayon=.110+.016*t+.011*sin(12*u+1.6*t)*t+.007*sin(u*20-2*t)*t
                bas=longueur+.035*sin(pi*u)-.054*cos(4.1*u)
                z=1.071-(bas+.027*sin(2*pi*u))*t
                jeu=min(1,max(0,(1.023-z)/.058))
                ajustement=.90+.10*jeu*jeu*(3-2*jeu)
                return V((s*(.095+cos(a)*(rayon+profondeur))*(.84+.16*t)*ajustement,
                          (-.007+sin(a)*(rayon+.016+profondeur))*ajustement,z))
            debut=len(pieces)
            nappe([[basque(j/32,i/16) for j in range(33)] for i in range(17)],
                  'Garance','bassin',False)
            for t,m,epais in ((.935,'Laiton',.003),(.999,'Ecaille',.005)):
                corde([basque(j/48,t,.002) for j in range(49)],epais,m,'bassin')
            corde([basque(.012,i/18,.002) for i in range(19)],.004,'Fauve','bassin')
            if s==1:
                for j in range(3):
                    u=.19+j*.105
                    corde([basque(u+du,.819+dt,.004) for du,dt in
                           [(0,-.065),(.041,0),(0,.065),(-.041,0),(0,-.065)]],
                          .0026,'Orfin','bassin')
            for objet in pieces[debut:]:
                cuisse=objet.vertex_groups.new(name='cuisse_'+nom)
                for v in objet.data.vertices:
                    a=min(1,max(0,(1.04-v.co.z)/.157))
                    poids=a*a*(3-2*a)
                    cuisse.add([v.index],poids,'REPLACE')
                    objet.vertex_groups['bassin'].add([v.index],1-poids,'REPLACE')
        # Agrafe de bronze, losange en émail traversé par le fermoir.
        boite((0,-.166,taille-.021),(.064,.01,.046),'Ecaille','bassin',.004)
        corde([(0,-.175,taille+.001),(.029,-.175,taille-.021),
               (0,-.175,taille-.043),(-.029,-.175,taille-.021),(0,-.175,taille+.001)],
              .004,'Orfin','bassin')
    else:
        # Deux passants et une boucle ajourée de cuir, au pas de la sangle du sac.
        boite((0,-.118,taille-.015),(.045,.008,.027),'Cuir','bassin',.003)
        corde([(-.001,-.124,taille-.015),(.024,-.124,taille-.015)],.0027,'Orfin','bassin')
        for s in (-1,1):
            boite((s*.042,-.104,taille-.014),(.012,.011,.062),'Fauve','bassin',.003)
    # Relever le patron sur le corps avant de découper les pièces rapportées.
    from mathutils.bvhtree import BVHTree
    patron=heros.corps(p,{},'arnaud' if enfant else 'origine')
    surface=BVHTree.FromObject(patron,bpy.context.evaluated_depsgraph_get())
    bpy.data.objects.remove(patron,do_unlink=True)
    def devant(x,z,retrait):
        hit=surface.ray_cast(V((x,-1,z)),V((0,1,0)))[0]
        return V((x,(hit.y if hit is not None else -.09*k)-retrait,z))
    if enfant:
        # La chemise et les cinq rayures appartiennent au corps de base.
        # Reprendre son patron pour plaquer les pointes et les pinces.
        def nacre(point):
            boule(point,(.0055,.0028,.0055),'IvoireOeil','poitrine')
        # Pied de col jusqu'au plastron, en suivant la courbe de l'encolure.
        nappe([cercle(z,rx,ry,dy=.002,plis=.001) for z,rx,ry in [
            (.946,.074,.064),(.959,.068,.061),(.971,.063,.057),
            (.978,.059,.056),(.989,.056,.053),(.996,.055,.052),(.997,.046,.042)]],'Brume','poitrine')
        col(.992,.056,.053,'Ardoise','poitrine',.0014,.002)
        nacre(devant(0,.959,.010))
        for s in (-1,1):
            def patte(u,t):
                x=(.004+.043*u)*(1-t)+(.026+.004*u)*t
                z=(.965+.014*u)*(1-t)+(.926+.002*u)*t
                return devant(s*x,z,.012+.003*sin(pi*u))
            nappe([[patte(j/8,i/10) for j in range(9)] for i in range(11)],
                  'Brume','poitrine',False)
            corde([patte(.07,i/12)+V((0,-.0015,0)) for i in range(12)],
                  .001,'Ardoise','poitrine')
            nacre(patte(.5,.77)+V((0,-.003,0)))
            # À la hauteur de la poitrine, le patron rayé se trouve à x=69 mm.
            x=s*(.046+.038*6/11)
            a=devant(x,.838,.009)
            boite(a,(.032,.009,.010),'Orfin','poitrine',.002)
            if s==1:
                rosace(a.x,a.y-.006,a.z-.012,.010,'poitrine',-1)
            boite(a+V((0,-.004,-.004)),(.030,.003,.002),'Laiton','poitrine',.001)
        # Fichu de voyage passé sous le col, noué du côté du bras libre.
        # La pointe porte la marque brodée de deux oiseaux de passage.
        def fichu(u,t):
            x=.049*u*(1-.94*t)+.025*t+.004*sin(pi*t)
            z=.939+.013*u-(.084+.011*u)*t-.007*cos(3*u)*(1-t)
            relief=.011+.009*sin(pi*t)+.004*cos(8*u+t*3)*(1-t)
            return devant(x,z,relief)
        nappe([[fichu(j/16,i/24) for j in range(-16,17)] for i in range(25)],
              'Petrole','poitrine',False)
        for bord in (-.89,.89):
            corde([fichu(bord,i/23)+V((0,-.002,0)) for i in range(23)],
                  .0014,'Laiton','poitrine')
        for u,t,l in [(-.12,.36,.57),(.16,.54,.40)]:
            corde([fichu(u+l*v,t+.066*cos(pi*v))+V((0,-.0026,0))
                   for v in [j/8 for j in range(-8,9)]],
                  [.0006+.0011*sin(pi*i/16) for i in range(17)],'Safran','poitrine')
        # Une courte languette safran cousue à l'arrière du sac, animée au vent.
        pan_debut=len(pieces)
        def languette(u,t):
            return V((.075+.068*t,.161+.018*t+.011*sin(t*pi)+.003*u,
                      .946-.069*t+.012*u))
        nappe([[languette(j/4,i/14) for j in range(-4,5)] for i in range(15)],
              'Safran','poitrine',False)
    else:
        # La bandoulière part de la broche et rejoint la sacoche droite.
        # Les trois os du torse l'accompagnent en flexion.
        debut=len(pieces)
        def sangle(u,t):
            x=.112-.247*t+.018*sin(pi*t)+.019*u
            z=1.414-.343*t-.014*u
            return devant(x,z,.014+.004*cos(1.44*u)+.003*sin(t*7))
        nappe([[sangle(j/6,i/40) for j in range(-6,7)] for i in range(41)],
              'Cuir','poitrine',False)
        for u in (-.92,.92):
            corde([sangle(u,i/40)+V((0,-.001,0)) for i in range(41)],.0025,'Fauve','poitrine')
        # Deux passants de bronze, un cuir de renfort et une couture usée.
        nappe([[sangle(j/6,.355+.226*i/16)+V((0,-.004,0)) for j in range(-6,7)]
               for i in range(17)],'Fauve','poitrine',False)
        for t in (.37,.566):
            corde([sangle(u,t)+V((0,-.007,0)) for u in [j/10 for j in range(-11,12)]],
                  .0037,'Laiton','poitrine')
        for t in (.413,.522):
            boule(sangle(0,t)+V((0,-.007,0)),(.005,.003,.005),'Orfin','poitrine')
        for j in range(6):
            t=.635+.038*j
            corde([sangle(-.67,t+d)+V((0,-.0025,0)) for d in (0,.019)],.0016,'Cendre','poitrine')
        for ob in pieces[debut:]:
            bas=ob.vertex_groups.new(name='bassin')
            milieu=ob.vertex_groups.new(name='colonne')
            for v in ob.data.vertices:
                b=min(1,max(0,(1.18-v.co.z)/.105))
                h=min(1,max(0,(v.co.z-1.22)/.139))
                bas.add([v.index],b,'REPLACE')
                milieu.add([v.index],1-b-h,'REPLACE')
                ob.vertex_groups['poitrine'].add([v.index],h,'REPLACE')
        # Col souple en biais : plusieurs plis tendus vers le nœud.
        foulard='Vermillon'
        def drape(a,t):
            creux=t-.51+.145*cos(a-.31)
            r=(.096+.043*t+.017*sin(pi*t)+.006*cos(3*a+t*2)
               +.011*math.exp(-((creux+.105)/.124)**2)
               -.004*math.exp(-(creux/.074)**2)+.006*cos(6*a-3*t)*t)
            return V((k*r*cos(a),k*(.009+r*1.02*sin(a)),
                      p['cou0']+k*(.047-.113*t+.029*cos(a+.45)+.017*sin(2*a+t)+t*.028*sin(a))))
        def collerette(t):
            return [drape(i*pi/32,t) for i in range(64)]
        nappe([collerette(i/12) for i in range(13)],foulard,'poitrine')
        # Retour du drap sombre sous le pli rouge, effilé vers le dos.
        def retour(a,q):
            t=.51-.145*cos(a-.31)+q*(.162-.086*sin(a))
            return drape(a,t)+.004*V((cos(a),sin(a),0))
        nappe([[retour(i*pi/32,j/7) for i in range(64)] for j in range(8)],'Garance','poitrine')
        corde([retour(i*pi/32,.98) for i in range(65)],.0022,'Grenat','poitrine')
        # Le pan au vent est effilé, et s'évase à l'opposé de la main armée.
        def ruban(u,t):
            # Deux pointes d'inégale longueur, ourlet élimé.
            t=t-(.16*math.exp(-((u+.17)/.24)**2)+.045*(1-u))*t**6
            h=.045*(1-.36*t)
            return V((k*(.086+.31*t+.04*sin(pi*t)-.03*u*t*t),
                      k*(.097+.210*t+.078*sin(pi*t)+.019*u*cos(t*5)+.009*sin(4*u+2*t)),
                      p['cou0']+k*(-.031-.126*t-.056*sin(pi*t)+h*u+.041*t*t*u)))
        pan_debut=len(pieces)
        nappe([[ruban(j/6,i/26) for j in range(-6,7)] for i in range(27)],foulard,'poitrine',False)
        corde([ruban(-.8,i/32)+V((0,.002*k,0)) for i in range(33)],.0028*k,'Laiton','poitrine')
    tissus={}
    flexion,detente={},{}
    def mobile(debut,genre):
        for piece in pieces[debut:]:
            for v in piece.data.vertices:
                tissus[tuple(round(c,6) for c in v.co)]=genre
    mobile(pan_debut,'pan')
    if not enfant:
        ancre=sangle(0,.01)
        boule(ancre+V((0,-.007,0)),(.036,.012,.036),'Ecaille','poitrine')
        rosace(ancre.x,ancre.y-.019,ancre.z,.034,'poitrine',-1)
    for s,nom in [(1,'g'),(-1,'d')]:
        bras='bras_'+nom
        ep=p['ep_'+nom]
        d=p['dir_'+nom]
        po=p['po_'+nom]
        # La manche suit le deltoïde puis s'affine vers le biceps.
        # Le pli en biais reste dans la surface du tissu. Il disparaît
        # au dos plutôt que de dessiner un anneau autour du bras.
        def manche(t,r,pli,drape=False):
            centre=ep+d*(t*p['bras'])
            ligne=[]
            for i in range(40):
                a=i*pi/20
                ext=s*cos(a)
                avant=sin(a)
                plis=max(0,min(1,(t-.10)*1.8))
                r1=r*(1+plis*(.034*sin(5*a+1.1*t)+.016*sin(9*a+4*t)))
                if drape:
                    # La tension part de l'aisselle et se dissipe à mi-bras.
                    flanc=max(0,.78*avant+.62*ext)
                    biais=t-.365+.148*ext-.028*s
                    r1+=flanc*(.0068*math.exp(-(biais/.079)**2)
                               -.0037*math.exp(-((biais-.080)/.045)**2))
                    # Deux cassures plus courtes à la flexion du coude.
                    creux=t-.646-.066*ext+.021*avant
                    r1+=max(0,.82*avant-.52*ext)*(
                        .0058*math.exp(-(creux/.058)**2)
                        -.0033*math.exp(-((creux+.064)/.042)**2))
                    r1+=max(0,-avant)*.005*math.exp(-((t-.595-.087*ext)/.071)**2)
                ligne.append(centre+V((-d.z*cos(a),-avant,d.x*cos(a)))*(r1*k)+
                             d*pli*k*(.48*ext+.32*s*sin(2*a+s*t)))
            return ligne
        profil_manche=[(-.218,.001,0),(-.205,.030,.002),(-.16,.054,.004),
                       (-.10,.072,.005),(-.024,.084,.006),(.076,.088,.007)]
        # Des coupes rapprochées accompagnent le biais, sans couture rapportée.
        for j in range(23):
            t=.11+.03*j
            profil_manche.append((t,.088-.009*t+.003*math.exp(-((t-.69)/.12)**2),
                                  .007+.021*t))
        profil_manche.extend([(.84,.078,.028),(.94,.068,.012),(.97,.053,.009)])
        nappe([manche(*q,drape=True) for q in profil_manche],
              'Brume' if enfant else 'Grenat',bras)
        if enfant and nom=='g':
            # Reprise en sergé sur le bras libre. Le morceau est découpé
            # directement dans les anneaux de la manche pour garder le pli.
            lignes=[]
            for j in range(11,19):
                ligne=manche(*profil_manche[j],drape=True)
                morceau=[]
                for i in range(3,11):
                    a=i*pi/20
                    n=V((-d.z*cos(a),-sin(a),d.x*cos(a)))
                    morceau.append(ligne[i]+.003*n)
                lignes.append(morceau)
            nappe(lignes,'Ardoise',bras,False)
            for j in (1,3,5):
                corde([lignes[j][1]+V((0,-.002,0)),lignes[j+1][2]+V((0,-.002,0))],.0012,'Safran',bras)
        # Bande de laine retournée au coude et manche de dessous.
        nappe([manche(*q) for q in [(.8,.079,.026),(.82,.084,.027),(.9,.082,.025),(.93,.069,.021)]],
              'Ardoise' if enfant else 'Garance',bras)
        if enfant:
            nappe([manche(t,.085,.026) for t in (.855,.875)],'Orfin',bras)
        def revers(t,r,pli):
            return [po-d*(p['avbras']*t)+
                    V((-d.z*cos(a),-sin(a),d.x*cos(a)))*k*r*(1+.025*sin(a*4))+
                    d*pli*k*sin(2*a-.74*t) for a in [i*pi/16 for i in range(32)]]
        nappe([revers(*q) for q in [(.03,.047,.001),(.10,.055,.003),(.36,.061,.004),
              (.6,.062,.012),(.74,.069,.005),(.77,.063,.003),(.775,.045,.002)]],cuir,'avantbras_'+nom)
        # Bandage oblique ; pas de bague métallique autour du bras.
        for j in range(3):
            m='Fauve' if j==1 else 'Ecaille'
            nappe([revers(.17+.143*j+b,.059+.0026*j,.014) for b in (0,.094)],m,'avantbras_'+nom)
        gants.fabriquer(p,nom,enfant,corde,boule,nappe,flexion,detente)
        x=p['ch_'+nom].x
        z=p['cheville']
        # Semelle cousue de forme anatomique, bout large et talon resserré.
        pied = 'pied_'+nom
        def empreinte(dz,w):
            points=[]
            for j in range(48):
                a=j*pi/24
                y=sin(a)
                points.append((x+s*.005*k+.061*k*w*cos(a)*(1-.10*y), k*(-.045+.13*w*y),dz*k))
            return points
        nappe([empreinte(h,w) for h,w in [(.004,.01),(.004,.88),(.008,.96),(.018,.99),(.025,.94),(.026,.2)]],'Ecaille',pied)
        ligne=empreinte(.021,.98)
        corde(ligne+[ligne[0]],.0034*k,'Fauve',pied)
        for j in range(3):
            y=(-.113+j*.014)*k
            h=(.076+j*.0045)*k
            corde([(x+dx*k,y,h-(dx/.05)**2*.019*k) for dx in [-.044,-.024,0,.024,.044]],.004*k,'Cuir',pied)
        jambe='jambe_'+nom
        # Même tibia pour le revers et le fût. Le cuir se replie à l'intérieur
        # de la botte pour fermer le bord visible lors d'une flexion.
        profil=[(-.023,.065,.079),(.055,.063,.071),(.19,.076,.083),
                (.23,.076,.08),(.251,.073,.076),(.26,.068,.071),(.262,.049,.052),(.238,.046,.05)]
        nappe([cercle(z+dz*k,rx*k,ry*k,0,x) for dz,rx,ry in profil],cuir,jambe)
        for dz,rx,ry,m in [(.053,.064,.072,'Fauve'),(.214,.077,.083,'Fauve'),(.248,.074,.078,'Ecaille')]:
            col(z+dz*k,rx*k,ry*k,m,jambe,.004*k,dx=x)
        if enfant:
            # Guêtres souples et laçage croisé sur le devant du tibia.
            for h in (.114,.162,.210):
                for sens in (-1,1):
                    corde([(x+k*.045*sens*(2*t-1),-k*(.060+.024*sin(t*pi)),
                            z+k*(h-.025+.048*t)) for t in [i/10 for i in range(11)]],
                          .0048*k,'Fauve',jambe)
            col(z+.237*k,.078*k,.084*k,'Safran',jambe,.006*k,dx=x)
            continue
        boule((x,-.071*k,z+.229*k),(.058*k,.027*k,.079*k),'Ecaille',jambe)
        for signe in [-1,1]:
            chevron=[]
            for i in range(13):
                t = i/12
                dx = .035*(1-t)
                dz = .257-.049*t
                dy = -.073-.027*math.sqrt(max(0,1-(dx/.058)**2-((dz-.229)/.079)**2))
                chevron.append((x+signe*dx*k,dy*k,z+dz*k))
            corde(chevron,.0027*k,'Laiton',jambe)
    if not enfant:
        cape_debut=len(pieces)
        # Manteau plissé, doublure sombre et broderie en relief.
        def cape(u,t):
            largeur=.202+.174*t+.036*sin(pi*t)
            # Des plis naissent près de la broche et s'ouvrent en éventail.
            ondulation=.023*sin(4*pi*u+.7*t)+.009*sin(7*pi*u-2.2*t)
            usure=sum(h*math.exp(-((u-x)/w)**2) for x,w,h in
                      [(-.81,.041,.046),(-.56,.03,.027),(.32,.045,.066),(.79,.032,.036)])
            return V((u*largeur+.087*t*t-.034*sin(3*u)*t,
                      .145+.259*t-.073*u*u+ondulation*(.25+t),
                      1.433-t*(.998-.12*u*u*t-.15*u*t)-.019*cos(5*pi*u)*t*t+usure*t**8))
        def pan(a,b,m):
            nappe([[cape(j/52,a+(b-a)*i/36) for j in range(-52,53)] for i in range(37)],m,'colonne',False)
        pan(0,1,'Garance')
        # Parement sombre cousu à gauche, à l'abri du grand soleil brodé.
        def parement(u,t):
            bord=-.89+.090*t+.026*sin(4*t)
            return cape(-.966+u*(bord+.966),t)+V((0,.006,0))
        nappe([[parement(j/9,i/44) for j in range(10)] for i in range(45)],
              'Grenat','colonne',False)
        corde([parement(.99,i/48)+V((0,.003,0)) for i in range(49)],.003,'Fauve','colonne')
        def broder(points, epaisseur, matiere):
            # Interpoler dans le patron avant de suivre les plis du manteau.
            ligne=[]
            for (ua,ta),(ub,tb) in zip(points,points[1:]):
                n=max(1,math.ceil(max(abs(ub-ua),abs(tb-ta))*56))
                for j in range(n):
                    ligne.append(cape(ua+(ub-ua)*j/n,ta+(tb-ta)*j/n))
            ligne.append(cape(*points[-1]))
            corde([q+V((0,epaisseur*1.38+.004,0)) for q in ligne],epaisseur,matiere,'colonne')
        for t in [.932]:
            broder([(-1,t),(1,t)],.004,'Orfin')
        for s in [-1,1]:
            broder([(s*.967,0),(s*.967,1)],.006,'Laiton')
            for j in range(4):
                u=s*(.12+.196*j)
                broder([(u,.79),(u+.08,.852),(u,.9),(u-.08,.852),(u,.79)],.004,'Orfin')
        def motif(a,r):
            return (.56*r*sin(a),.431+.17*r*cos(a))
        broder([motif(i*pi/40,1) for i in range(81)],.006,'Laiton')
        broder([motif(i*pi/10,.9 if i%2==0 else .46) for i in range(21)],.005,'Orfin')
        broder([motif(i*pi/20,.27) for i in range(41)],.005,'Orfin')
        mobile(cape_debut,'cape')
    else:
        # Sac de toile de bouvier, rabat souple, ferrures asymétriques.
        dos='poitrine'
        def poche(x,t):
            return V((.121*x*(1-.12*t*t),.167-.039*x*x+.018*sin(t*pi)+.005*cos(4*x+.6*t),
                      .969-.198*t-.026*(1-x*x)*t+.009*x))
        nappe([[poche(j/18,i/14) for j in range(-18,19)] for i in range(15)],'Petrole',dos,False)
        nappe([[poche(j/18,i/14)+V((0,-.069,0)) for j in range(-18,19)] for i in range(15)],'Cuir',dos,False)
        for s in (-1,1):
            nappe([[poche(s,i/14)+V((0,-v*.069,0)) for v in (0,1)] for i in range(15)],'Ecaille',dos,False)
        for t in (0,1):
            nappe([[poche(j/18,t)+V((0,-v*.069,0)) for j in range(-18,19)] for v in [0,1]],'Cuir',dos,False)
        def rabat_sac(x,t):
            return poche(x,t*(.69-.24*abs(x)))+V((0,.008+.01*sin(t*pi),.003))
        nappe([[rabat_sac(j/18,i/12) for j in range(-18,19)] for i in range(13)],'Cuir',dos,False)
        corde([rabat_sac(j/18,1) for j in range(-18,19)],.004,'Fauve',dos)
        for x in (-.71,.71):
            corde([poche(x,i/15)+V((0,.014,0)) for i in range(6,16)],.009,'Fauve',dos)
            boule(poche(x,.6)+V((0,.026,0)),(.012,.006,.012),'Laiton',dos)
        boule((0,.203,.905),(.049,.012,.049),'Ecaille',dos)
        rosace(0,.216,.905,.046,dos)
        # Même vol brodé au dos du sac, côté opposé à la baguette.
        for t,x in ((.205,.57),(.307,.66)):
            corde([rabat_sac(x+.178*v,t+.066*cos(v*pi))+V((0,.004,0))
                   for v in [j/8 for j in range(-8,9)]],
                  [.0008+.0018*sin(pi*i/16) for i in range(17)],'Safran',dos)
        # La baguette est prise dans deux passants de la poche latérale.
        for t in (.24,.73):
            bx,by,bz=-.13-.05*t,.117+.015*t,.76+.195*t
            ancrage=poche(-.91,(.963-bz)/.202)
            nappe([[V((xx,yy,zz+dz)) for xx,yy,zz in [
               (-.089,.077,bz),(bx,.099,bz),(bx-.017,by-.004,bz),
               (bx-.015,by+.011,bz),(bx,by+.017,bz),
               (ancrage.x,ancrage.y+.007,ancrage.z),(-.083,ancrage.y-.012,bz)]]
               for dz in (-.012,.012)],'Fauve',dos,False)
            boule((bx-.017,by,bz),(.004,.006,.006),'Orfin',dos)
        corde([(-.13,.117,.76),(-.18,.132,.955)],.01,'Fauve',dos)
        corde([(-.178,.132,.943),(-.183,.134,.968)],.013,'Orfin',dos)
    paupieres,effort,regard,cheveux={},{},{},{}
    visages.fabriquer(p,enfant,corde,boule,nappe,paupieres,effort,regard,cheveux)
    bpy.ops.object.select_all(action='DESELECT')
    for o in pieces: o.select_set(True)
    bpy.context.view_layer.objects.active=pieces[0]
    bpy.ops.object.join()
    ob=pieces[0]
    ob.name='Equipement'
    ob.data.uv_layers.new(name='UVMap')
    # Projection selon la normale dominante pour éviter les étirements
    # sur les tranches du gant et des manchettes. Échelle en mètres.
    uv=ob.data.uv_layers.active.data
    for face in ob.data.polygons:
        nx,ny,nz=map(abs,face.normal)
        axe=0 if nx>ny and nx>nz else 1 if ny>nz else 2
        for idx in face.loop_indices:
            v=ob.data.vertices[ob.data.loops[idx].vertex_index].co
            uv[idx].uv=((v.y,v.z),(v.x,v.z),(v.x,v.y))[axe]
    bm=bmesh.new()
    bm.from_mesh(ob.data)
    bmesh.ops.triangulate(bm,faces=[f for f in bm.faces if len(f.verts)>4])
    bm.to_mesh(ob.data)
    bm.free()
    # Les coordonnées des aplats sont définies sur la même peau courbe
    # que les yeux ouverts. Les cils restent devant, le blanc s'efface.
    ob.shape_key_add(name='Basis')
    clin=ob.shape_key_add(name='Clignement')
    vent=ob.shape_key_add(name='Souffle')
    houle=ob.shape_key_add(name='Ressac') if not enfant else None
    tension=ob.shape_key_add(name='Concentration')
    plier=ob.shape_key_add(name='Flexion',from_mix=False)
    presser=ob.shape_key_add(name='Detente',from_mix=False) if enfant else None
    oeil=ob.shape_key_add(name='Regard',from_mix=False)
    nflex=ntir=0
    nclin=0
    for v in ob.data.vertices:
        cle=tuple(round(u,6) for u in v.co)
        if cle in paupieres:
            clin.data[v.index].co=paupieres[cle]
            nclin+=1
        if cle in regard:
            oeil.data[v.index].co=regard[cle]
        if cle in cheveux:
            vent.data[v.index].co=cheveux[cle]
        if cle in effort:
            tension.data[v.index].co=effort[cle]
        if cle in flexion:
            plier.data[v.index].co=flexion[cle]
            nflex+=1
        if cle in detente:
            presser.data[v.index].co=detente[cle]
            ntir+=1
        if cle in tissus:
            x,y,z=v.co
            if tissus[cle]=='pan':
                poids=min(1,max(0,(x/k-.098)/.317))**1.3
                delta=V((-.105,.104,.128+.02*sin(x*25)))*k*poids
            else:
                t=min(1,max(0,(1.396-z)/.955))
                houle.data[v.index].co=v.co+V((-.147*t*t,
                    t*t*(.102*sin(x*16+t*3)+.115), (.118*cos(x*9+t)+.113)*t*t))
                delta=V((.104*t*t,.264*t**1.6+.046*t*sin(x*12+2*t),
                         (.116+.052*sin(x*16))*t*t))
            vent.data[v.index].co=v.co+delta
    print("CLIGNEMENT",nclin,"VENT",len(tissus))
    print("FLEXION",nflex,"DETENTE",ntir)
    assert nflex > (1500 if enfant else 3000) and (ntir>500 if enfant else ntir==0)
    assert len(regard)>300 and len(cheveux)>60 and nclin>400 and len(tissus)>100 and len(effort)>90
    md=ob.modifiers.new("Squelette","ARMATURE")
    md.object=arm
    ob.parent=arm
    nom="TenueArnaud" if enfant else "TenueOrigine"
    heros.exporter(ob,arm,os.path.join(sys.argv[-1],nom+'.fbx'),False)
    print(nom,len(ob.data.vertices))
for enfant in (False,True):
    construire(enfant)
