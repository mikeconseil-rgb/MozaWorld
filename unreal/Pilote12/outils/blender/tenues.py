"""Blender 5.3 en arrière-plan, --python tenues.py -- <dossier de sortie>.
Deux tenues séparées pour les squelettes existants, en mètres, avant vers -Y.
"""
import os, sys, math
from math import sin, cos, pi
import bpy, bmesh
from mathutils import Vector as V, Matrix
sys.path.insert(0, os.path.dirname(__file__))
import heros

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
        return ajouter(heros.tube(m,list(map(V,points)),r,mat(m),8),os)
    def boite(c, dims, m, os, rayon=.012):
        bm=bmesh.new()
        bmesh.ops.create_cube(bm,size=1)
        bmesh.ops.transform(bm,matrix=Matrix.Translation(c) @ Matrix.Diagonal((*dims,1)),verts=bm.verts)
        bmesh.ops.bevel(bm,geom=list(bm.edges),offset=rayon,segments=3,affect='EDGES')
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
    cuir, bleu = 'Cuir', ('Petrole' if enfant else 'Indigo')
    haut, taille, base = p['haut'],p['taille'],p['bassin']
    # Pourpoint, col et ceinturon à plusieurs épaisseurs.
    nappe([cercle(z,x*k,y*k) for z,x,y in [(base-.035*k,.184,.149),(taille,.173,.146),(p['poitrine'],.211,.164),(haut,.214,.141),(p['cou0'],.102,.112)]],bleu,'colonne')
    nappe([cercle(taille+z*k,x*k,y*k) for z,x,y in [(-.077,.192,.159),(-.061,.197,.165),(.023,.19,.16),(.03,.183,.159)]],cuir,'bassin')
    for z in (-.06,.016):
        col(taille+z*k,.196*k,.165*k,'Laiton','bassin',.005*k)
    boite((0,-.171*k,taille-.021*k),(.088*k,.024*k,.067*k),'Laiton','bassin')
    for s in (-1,1):
        boite((s*.165*k,-.086*k,taille-.08*k),(.11*k,.094*k,.134*k),cuir,'bassin')
        boite((s*.165*k,-.133*k,taille-.052*k),(.111*k,.018*k,.067*k),'Fauve','bassin')
        boule((s*.165*k,-.145*k,taille-.068*k),(.011*k,)*3,'Orfin','bassin')
        corde([(s*.139*k,-.097*k,haut+.044*k),(s*.109*k,-.163*k,p['poitrine']),(s*.076*k,-.152*k,taille+.035*k)],.018*k,cuir,'colonne')
    rosace(0,-.171*k,p['poitrine'],.075*k,'poitrine',-1)
    for i in range(3):
        z=p['cou0']+(.006-i*.032)*k
        boule((0,.01*k,z),((.132+.023*i)*k,(.142+.016*i)*k,.053*k),'Safran' if enfant else 'Grenat','poitrine')
    # Épaulières articulées, protections d'avant-bras et jambières.
    for s,nom in [(1,'g'),(-1,'d')]:
        bras='bras_'+nom
        ep=p['ep_'+nom]
        for i in range(3):
            q=ep+p['dir_'+nom]*((i*.043+.022)*k)
            boule(q,(.107*k,.114*k,(.091-.009*i)*k),'Laiton' if i==1 else bleu,bras)
        boule(ep+V((s*.106*k,0,-.055*k)),(.016*k,.034*k,.034*k),'Orfin',bras)
        d=p['dir_'+nom]
        po=p['po_'+nom]
        for a,b,r,m in [(0.07,.73,.066,cuir),(.06,.14,.069,'Laiton'),(.63,.71,.071,'Laiton'),(.42,.48,.069,'Fauve')]:
            corde([po-d*(p['avbras']*t) for t in (a,b)],r*k,m,'avantbras_'+nom)
        # La paume et le canon sont liés à la main, comme les doigts du corps.
        main='main_'+nom
        km=p['km']
        corde([po+d*km*t for t in [-.016,.019,.065,.084]], [.031*km,.039*km,.038*km,.027*km],cuir,main)
        corde([po-d*.008,po+d*.009],.041*km,'Fauve',main)
        if enfant and nom=='d':
            o=po+d*(.07*k-.02)
            for a,b,r,m in [(.069,.142,.044,'Indigo'),(.08,.091,.046,'Laiton'),(.119,.132,.046,'Laiton'),(.14,.211,.027,'Verre'),(.188,.207,.034,'Orfin')]:
                corde([o+d*a,o+d*b],r,m,main)
            for t in (-.019,.019):
                corde([o+d*.096+V((0,t,-.036)),o+d*.177+V((0,t,-.026))],.006,'Cristal',main)
        x=p['ch_'+nom].x
        z=p['cheville']
        jambe='jambe_'+nom
        nappe([cercle(z+dz*k,rx*k,ry*k,0,x) for dz,rx,ry in [(-.019,.071,.081),(.06,.064,.072),(.26,.087,.092),(.30,.09,.094)]],cuir,jambe)
        for dz,r in [(.055,.073),(.26,.09),(.295,.093)]:
            col(z+dz*k,r*k,(r+.006)*k,'Laiton' if dz>.28 else 'Fauve',jambe,.009*k,dx=x)
        boule((x,-.072*k,z+.263*k),(.066*k,.034*k,.096*k),bleu,jambe)
    if not enfant:
        # Manteau plissé, doublure sombre et broderie en relief.
        def cape(u,t):
            largeur=.207+.133*t+.024*sin(pi*t)
            return V((u*largeur,.145+.225*t-.073*u*u+.021*sin(4*pi*u+.7*t)*(.25+t),1.433-t*(.865-.118*abs(u))-.019*cos(5*pi*u)*t*t))
        def pan(a,b,m):
            nappe([[cape(j/24,a+(b-a)*i/18) for j in range(-24,25)] for i in range(19)],m,'colonne',False)
        pan(0,1,'Petrole')
        for t in [.90,.968]:
            corde([cape(j/32,t)+V((0,.006,0)) for j in range(-32,33)],.007,'Orfin','colonne')
        for s in [-1,1]:
            corde([cape(s*.967,i/32)+V((0,.006,0)) for i in range(33)],.007,'Laiton','colonne')
            for j in range(4):
                u=s*(.12+.22*j)
                corde([cape(u+du,t)+V((0,.007,0)) for du,t in [(0,.79),(.08,.852),(0,.9),(-.08,.852),(0,.79)]],.004,'Orfin','colonne')
        # Médaillon cousu sur les plis.
        def motif(a,r):
            q=cape(.56*r*sin(a),.431+.17*r*cos(a))
            return q+V((0,.011,0))
        corde([motif(i*pi/40,1) for i in range(81)],.006,'Laiton','colonne')
        corde([motif(i*pi/10,.9 if i%2==0 else .46) for i in range(21)],.009,'Orfin','colonne')
        corde([motif(i*pi/20,.27) for i in range(41)],.008,'Cristal','colonne')
        # Capuche à pointe, ouverte sur le visage.
        profil=[(1.45,.172,.157,.032),(1.52,.151,.142,.035),(1.64,.154,.165,.009),(1.75,.15,.168,.006),(1.821,.107,.128,.02),(1.866,.04,.068,.047),(1.882,.008,.013,.091)]
        lignes=[]
        for i,(z,x,y,dy) in enumerate(profil):
            angle=[.38,.70,.94,.82,.53,.14,0][i]
            lignes.append([(x*sin(a),dy-y*cos(a),z) for a in [angle+(2*pi-2*angle)*j/48 for j in range(49)]])
        nappe(lignes,'Indigo','tete',False)
        for j in [0,-1]: corde([l[j] for l in lignes],.009,'Laiton','tete')
        for a in (13,24,35): corde([l[a] for l in lignes],.003,'Petrole','tete')
    else:
        # Sac de mécanicien à bobine lumineuse et rouleau de toile.
        dos='poitrine'
        boite((0,.13,.823),(.238,.125,.275),cuir,dos,.026)
        boite((0,.195,.845),(.216,.036,.206),'Petrole',dos,.017)
        for x in (-.091,.091):
            boite((x,.209,.834),(.019,.018,.237),'Fauve',dos,.006)
            boite((x,.218,.803),(.027,.012,.035),'Orfin',dos,.004)
        rosace(0,.217,.86,.078,dos)
        corde([(-.162,.159,.994),(.162,.159,.994)],.043,'Safran',dos)
        for x in (-.098,.098):
            corde([(x-.012,.159,.994),(x+.012,.159,.994)],.046,cuir,dos)
        # Lunettes de pilote relevées sur les cheveux.
        col(1.192,.14,.149,cuir,'tete',.019)
        for s in [-1,1]:
            q=(s*.052,-.139,1.199)
            boule(q,(.053,.028,.049),'Laiton','tete')
            boule((q[0],-.159,q[2]),(.044,.018,.04),'Verre','tete')
            boule((q[0]-.013,-.174,q[2]+.014),(.009,.004,.006),'Cristal','tete')
            boule((s*.132,.009,1.129),(.029,.049,.054),cuir,'tete')
            boule((s*.151,.009,1.129),(.014,.036,.04),'Laiton','tete')
    bpy.ops.object.select_all(action='DESELECT')
    for o in pieces: o.select_set(True)
    bpy.context.view_layer.objects.active=pieces[0]
    bpy.ops.object.join()
    ob=pieces[0]
    ob.name='Equipement'
    ob.data.uv_layers.new(name='UVMap')
    for l in ob.data.loops:
        v=ob.data.vertices[l.vertex_index].co
        ob.data.uv_layers.active.data[l.index].uv=(v.x+v.y*.3,v.z+.2*v.y)
    md=ob.modifiers.new("Squelette","ARMATURE")
    md.object=arm
    ob.parent=arm
    nom="TenueArnaud" if enfant else "TenueOrigine"
    heros.exporter(ob,arm,os.path.join(sys.argv[-1],nom+'.fbx'),False)
    print(nom,len(ob.data.vertices))
for enfant in (False,True):
    construire(enfant)
