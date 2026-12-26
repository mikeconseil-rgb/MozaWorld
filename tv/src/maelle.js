/* Maëlle de Falardeau. Cotes en millimètres, axe du regard vers +Z.
   Le camp et la source partagent le visage, les mèches et les paupières. */
function creerMaelle(){
  const peau=0xeab099,cuivre=0xcf904f,sapin=0x70293d;
  const G=x=>Math.exp(-x*x),V=THREE.Vector3;
  // Surfaces paramétriques soudées sur les tours complets. Couleurs linéaires par sommet.
  function surface(P,nu,nv,point,c,ferme=false){
    const xyz=[],ind=[],cols=[],n=ferme?nu:nu+1,base=LIN(c);
    for(let j=0;j<=nv;j++)for(let i=0;i<n;i++){
      const [x,y,z,r=1,g=r,b=r]=point(i/nu,j/nv);
      xyz.push(x,y,z);cols.push(base[0]*r,base[1]*g,base[2]*b);
      if(j<nv&&i<nu){
        const a=j*n+i,h=j*n+(i+1)%n;
        ind.push(a,h,a+n,h,h+n,a+n)
      }
    }
    const geo=new THREE.BufferGeometry();
    geo.setAttribute('position',new THREE.Float32BufferAttribute(xyz,3));
    geo.setAttribute('color',new THREE.Float32BufferAttribute(cols,3));
    geo.setIndex(ind);geo.computeVertexNormals();P.push(geo)
  }
  function piece(P,g,c){
    const rgb=LIN(c),col=new Float32Array(g.attributes.position.count*3);
    for(let i=0;i<col.length;i+=3)col.set(rgb,i);
    g.setAttribute('color',new THREE.BufferAttribute(col,3));P.push(g)
  }
  function assembler(P){
    const g=new THREE.BufferGeometry(),index=[];
    for(const nom of ['position','normal','color']){
      const a=new Float32Array(P.reduce((n,q)=>n+q.attributes[nom].array.length,0));
      let k=0;
      for(const q of P){
        if(nom==='position')for(const i of q.index.array)index.push(i+k/3);
        const v=q.attributes[nom].array;a.set(v,k);k+=v.length
      }
      g.setAttribute(nom,new THREE.BufferAttribute(a,3))
    }
    g.setIndex(index);return g.scale(.001,.001,.001)
  }
  function ovale(P,c,x,y,z,w,h,d,angle=0){
    piece(P,new THREE.SphereGeometry(1,w<2?5:w<10?8:20,w<2?3:w<10?5:12).scale(w,h,d).rotateZ(angle).translate(x,y,z),c)
  }
  function fil(P,pts,r,c,segments=12,aplati=1){
    const ligne=new THREE.CatmullRomCurve3(pts.map(p=>new V(...p)));
    if(SOL_LEGER)segments=Math.max(6,Math.ceil(segments*.74));
    const g=new THREE.TubeGeometry(ligne,segments,r,r>6?(SOL_LEGER?5:7):4,false),a=g.attributes.position;
    const pas=a.count/(segments+1);
    for(let i=0;i<=segments;i++){
      const u=i/segments,p=ligne.getPointAt(u),k=.035+.965*Math.pow(Math.sin(PI*u),.48);
      for(let j=0;j<pas;j++){
        const q=i*pas+j;
        a.setXYZ(q,lerp(p.x,a.getX(q),k),lerp(p.y,a.getY(q),k),lerp(p.z,a.getZ(q),k*aplati))
      }
    }
    g.computeVertexNormals();piece(P,g,c)
  }
  // Interpolation cubique entre les sections anatomiques.
  function section(profil,t){
    const x=t*(profil.length-1),i=Math.min(profil.length-2,Math.floor(x)),u=x-i;
    return profil[i].map((b,j)=>{
      const a=profil[Math.max(0,i-1)][j],c=profil[i+1][j],d=profil[Math.min(profil.length-1,i+2)][j];
      return b+.5*u*(c-a+u*(2*a-5*b+4*c-d+u*(3*(b-c)+d-a)))
    })
  }
  const tete=[],yeux=[],corps=[],habit=[];
  // Du menton au sommet du crâne. Origine à hauteur des yeux.
  const crane=[[-105,1,66,64],[-100,24,79,30],[-91,43,84,-16],[-79,58,84,-49],[-64,70,85,-70],
    [-48,77,84,-90],[-30,79,85,-101],[-15,78,83,-107],[0,78,81,-110],[16,77,86,-109],
    [33,78,87,-104],[52,78,82,-98],[71,74,71,-86],[88,64,55,-72],[102,47,34,-57],[112,24,10,-37],[115,.5,-12,-13]];
  function relief(x,y){
    const a=Math.abs(x);
    return 13*G((a-47)/26)*G((y+31)/23)-6*G((a-33)/18)*G(y/11)
      +3*G((a-32)/26)*G((y-15)/8)+9*G(x/38)*G((y+60)/21)
      +7*G(x/26)*G((y+90)/11)+12*G(x/12)*G((y+19)/27)
      +18*G(x/15)*G((y+36)/12)+12*G((a-15)/8.1)*G((y+39)/7)
      -3*G((a-36)/6)*G((y+54)/7)-2*G((a-27+(y+44)*.68)/3.8)*G((y+46)/11)
  }
  function face(x,y){
    let i=0;while(i<crane.length-2&&crane[i+1][0]<y)i++;
    const t=clamp((y-crane[i][0])/(crane[i+1][0]-crane[i][0]),0,1);
    const [,r,f,b]=section(crane,(i+t)/(crane.length-1));
    return (f+b)/2+(f-b)/2*Math.sqrt(Math.max(0,1-x*x/(r*r)))+relief(x,y)
  }
  // Pas plus serré autour du nez et de la bouche.
  surface(tete,SOL_LEGER?60:84,SOL_LEGER?48:60,(u,v)=>{
    const a=(u-.5)*TAU-.78*Math.sin((u-.5)*TAU),[y,r,f,b]=section(crane,v);
    const x=r*Math.sin(a),m=sst(0,.5,Math.cos(a));
    const z=(f+b)/2+(f-b)/2*Math.cos(a)+m*relief(x,y);
    const joue=G((Math.abs(x)-47)/23)*G((y+30)/18)*m;
    const ombre=1-.21*G((Math.abs(x)-33)/21)*G((y-2)/10)*m-.32*sst(41,70,y)-.3*sst(55,78,Math.abs(x));
    return [x,y,z,ombre+.035*joue,ombre*(1-.155*joue),ombre*(1-.115*joue)]
  },peau,true);
  for(const s of [-1,1]){
    ovale(tete,0xd9997b,76*s,-16,-6,12,28,13,-s*.16);
    ovale(tete,0xb97358,s*78,-14,3,6,17,5);
    piece(tete,new THREE.TorusGeometry(11,1.25,6,24).rotateY(.48*s).translate(s*80,-48,9),cuivre);

    ovale(tete,0x9a5748,s*12,-43,face(s*12,-43)+.25,3.7,1.06,1.3,s*.2);
    // L'ouverture en amande épouse la joue. Le bord de l'iris reste sous les paupières.
    const oeil=(u,v)=>{
      const q=(u-.5)*2,x=s*(33+16.4*q),arc=Math.pow(Math.max(0,1-q*q),.76);
      const y=.85*q+arc*lerp(-3.85,6.25,v)+s*.45;
      const z=face(x,y)+1.15+arc*(3.5-1.5*(2*v-1)**2);
      return [x,y,z]
    };
    surface(yeux,28,10,(u,v)=>{
      const [x,y,z]=oeil(s===1?u:1-u,v),d=Math.hypot(x-32*s,y-.65);
      const k=.46+.54*sst(1,.56,v);
      const c=d<3?[.012,.005,.004]:d<5.65?[.23-.012*y,.091-.006*y,.032]:d<6.55?[.044,.016,.008]:[.81,.76,.67];
      return [x,y,z,...c.map(e=>e*k)]
    },0xffffff);
    ovale(yeux,0xfff6da,32*s-1.65,2.1,oeil(.5-s*.075,.67)[2]+1.35,1.34,1.28,1.1);
    const ligne=(v,dy)=>Array.from({length:7},(_,i)=>{
      const [x,y,z]=oeil(i/6,v);return [x,y+dy,Math.max(z,face(x,y+dy))+.4]
    });
    fil(yeux,ligne(1,0),1.18,0x502b21);
    fil(yeux,ligne(0,0),.7,0xb57865);
    fil(tete,ligne(1,4.3).map(([x,y])=>[x,y,face(x,y)+.4]),.8,0xb97d67);
    const sourcil=[[14,14],[21,20],[33,24+s*1.4],[44,24],[53,21],[62,14]];
    fil(tete,sourcil.map(([x,y])=>[x*s,y,face(x,y)+.95]),2.55,0x935d46,14,.56);
    for(let j=0;j<(SOL_LEGER?5:12);j++){
      const x=s*(11+47*hash(j,12*s)),y=-20-14*hash(j,s)-Math.abs(x)*.08;
      ovale(tete,j%3?0xd89c7d:0xc78769,x,y,face(x,y)+.32,.46+j%4*.17,.6,.53)
    }
  }
  // Monture écaille, filet bronze et pont dégagé au-dessus du nez.
  for(const s of [-1,1]){
    const contour=[[9,-5],[18,4],[38,10],[62,11],[76,12],[72,-7],[63,-24],[50,-31],[32,-32],[19,-27],[13,-16]];
    const arc=new THREE.CatmullRomCurve3(contour.map(([x,y])=>new V(s*x,y,105-.0026*x*x)),true);
    piece(tete,new THREE.TubeGeometry(arc,56,1.32,6,true),0x4c3b39);
    fil(tete,[[9*s,-5,106],[18*s,4,105],[38*s,10,102],[62*s,11,96],[76*s,12,91]],.66,0xe3b488,24);
    fil(tete,[[70*s,10,92],[76*s,12,90],[74*s,6,90],[72*s,-4,92]],2.45,0x432928);
    fil(tete,[[75*s,12,91],[76*s,11,82],[78*s,8,46],[80*s,4,6],[81*s,-8,-16]],1.85,0x532e25);
    ovale(tete,0xffce94,74*s,9,92,1.18,1.18,1.18);
    fil(tete,[[17*s,-24,105],[32*s,-32,103],[48*s,-31,100],[61*s,-25,96]],.44,0xd3a482,20);
    const pli=[[20,-9],[34,-12],[45,-10],[54,-5]];
    fil(tete,pli.map(([x,y])=>[x*s,y,face(x,y)+.28]),.5,0xdaa28a)
  }
  piece(tete,new THREE.TubeGeometry(new THREE.CatmullRomCurve3([new V(-10,-4,105),new V(0,-2.6,106),new V(10,-4,105)]),12,1.47,6),0xd2ae89);
  // Sourire en arc, commissures décalées et ombre de la lèvre sur l'émail.
  const sourire=t=>-61+6.8*t*t+1.25*t;
  surface(tete,84,10,(u,v)=>{
    const t=2*u-1,x=32*t,k=1-t*t,y=sourire(t)+k*lerp(-6.9,1.4,v);
    const fente=Math.abs(Math.cos(x*.352))**13;
    const e=(.84-.28*v-.13*fente-.26*t*t)*(.33+.67*sst(0,.18+.16*fente,v));
    const d=sst(.625,.81,Math.abs(t));
    return [x,y,face(x,y)+1+3*k,lerp(e,.116,d),lerp(e*.91,.036,d),lerp(e*.82,.032,d)]
  },0xffffff);
  for(const haut of [true,false])surface(tete,56,6,(u,v)=>{
    const t=2*u-1,x=t*32,k=1-t*t;
    const y=sourire(t)+k*(haut?1.3+v*(3.1+1.3*G((Math.abs(x)-6)/5)):-6.6+(v-1)*6.5);
    const h=1.2+k*(1+2*Math.sin(PI*v)+2*(haut?1-v:v));
    return [x,y,face(x,y)+h,.82+.18*Math.sin(PI*v)]
  },haut?0xb66d5d:0xd38a7d);
  // Masse de cheveux sous les mèches. Les reflets suivent les ondulations.
  const auburn=0x5c2b1b;
  ovale(tete,0x612a1c,0,10,-57,99,129,80);
  // Raie souple légèrement décentrée et naissance des cheveux qui suit les tempes.
  surface(tete,48,15,(u,v)=>{
    const a=(u-.5)*TAU,t=Math.abs(a),l=1.08+.11*Math.sin(3*a-.6)+.09*Math.sin(6*a+1)+.93*sst(.42,1.55,t);
    const q=l*(1-v)+.002;
    return [96*Math.sin(q)*Math.sin(a),48+84*Math.cos(q),-15+115*Math.sin(q)*Math.cos(a)]
  },auburn,true);
  const meche=(pts,r,c)=>{
    fil(tete,pts,r,c,SOL_LEGER?11:16,.77);
    if(SOL_LEGER)return;
    const brin=pts.map(([x,y,z],i)=>{
      const t=i/(pts.length-1),k=Math.sin(PI*t)**.48;
      return [x+.19*r*k,y,z+.755*r*k]
    });
    fil(tete,brin,r*.041,0xae5f37,11)
  };
  for(const s of [-1,1]){
    for(let i=0;i<4;i++){
      const q=21*i,d=s>0?18:0;
      const pts=[[26,104,53-q],[58,101,44-q],[82,64,36-q],[86,8,42-q],[85+q*.25,-55,32-q],
        [90+q*.39,-113,19-q+d],[88+q*.53,-155,36-q+d],[117+q*.65,-212,22-q+d],[104+q*.8,-270,33-q+d]];
      meche(pts.map(([x,y,z],j)=>[s*(x+8*Math.sin(2*i+j*2)),y+4*i,z+7*Math.cos(i+j)]),22+i%2*4,i%2?0x662c1d:0x804027)
    }
  }
  for(let j=0;j<4;j++)meche([[27,102,54-j*9],[0,107+j*4,72-j*8],[-42,87+j*7,77-j*7],[-76,53+j*9,58-j*5],
    [-89,1+j*6,47-j*7],[-81,-45,49-j*5],[-93,-93,32-j*6],[-83,-132,49-j*6]],14+j*2,[0x864222,0x773a21,0x954b2d,0x662919][j]);
  meche([[22,104,55],[53,89,71],[75,61,61],[81,21,39],[78,-22,36],[90,-62,35]],17,0x73301f);
  fil(tete,[[25,103,67],[-9,93,90],[-50,72,85],[-73,38,64],[-82,-11,51]],2.6,0xb96e3f,20);
  fil(tete,[[55,83,75],[71,42,69],[67,6,56],[74,-32,54],[69,-67,42]],2,0x8b371c,16);
  // Mèches souples au bord du front, un côté glissé derrière l'oreille.
  for(let j=0;j<5;j++){
    const d=4*j;
    fil(tete,[[25,91+d*.5,77],[7,77+d,91],[-14,63+d,92],[-48,50+d,76],[-66,35+d,59],[-78,12+d,48]],9-j*.5,j%2?0x76331c:0x622917,18,.86)
  }
  fil(tete,[[19,86,78],[9,68,88],[-13,55,90],[-45,44,79],[-65,23,64]],1.25,0x9a5530,18);
  fil(tete,[[28,104,58],[51,82,73],[63,61,63],[74,40,54],[83,12,37]],21,0x652816,18);
  fil(tete,[[18,95,78],[36,70,83],[52,55,72],[72,25,53],[78,-4,38]],11,0x6b2c19,18);
  fil(tete,[[23,87,77],[32,63,85],[54,45,75],[72,7,53]],2.1,0x843d24,16);
  fil(tete,[[-52,57,78],[-71,21,65],[-65,-13,68],[-73,-42,71],[-81,-86,58],[-66,-116,69]],3.1,0x6b2918,20);
  fil(tete,[[73,21,55],[69,-15,57],[80,-43,44],[94,-89,51],[102,-116,44]],3.5,0x84391d,20);
  if(!SOL_LEGER){
    for(let i=0;i<4;i++){
      const d=i*3;
      fil(tete,[[26,94+d,73],[46,77+d,83-d*.4],[68,53+d,74-d*.6],[80+d*.38,24,61-d],[78+d,-26,55-d],[93+d,-65,52-d]],1.6+i*.4,i%2?0x703020:0x934427,22);
      fil(tete,[[-65-d,51,65],[-83-d,10,52],[-79-d,-51+d,50],[-99-d,-108+d*2,42-i],[-91-d,-157+d,56],[-117-d,-202+i*12,45]],1.2+i*.19,i%2?0x773120:0x8a452b,23)
    }
  }
  // Ondulations libres sur l'épaule, au premier plan à gauche et plus courtes à droite.
  for(const s of [-1,1])for(let i=0;i<6;i++){
    const pts=[],longueur=s<0?246-10*i:124+8*i,a=i*2.42;
    for(let j=0;j<=17;j++){
      const t=j/17,d=a+t*longueur*(.046+.007*(i%4));
      pts.push([s*(76+8*i+23*t+(8+i*1.6)*Math.sin(d)+6*Math.cos(t*8)),-57-longueur*t,
        19+(s<0?174:83)*sst(.11,.99,t)+11*Math.cos(d)+8*Math.sin(a)])
    }
    const c=[0x7b3922,0x904a2e,0x682f1d,0x944d30,0x79391f,0x6a311f][i];
    fil(tete,pts,i%2?10:14,c,32,.84);
    if(!SOL_LEGER)fil(tete,pts.map(([x,y,z],j)=>[x+2,y,z+10*Math.sin(PI*j/17)**.48]),1.46,i%2?0xae653d:0x96522f,34)
  }
  // Petites boucles à l'extérieur de la chevelure.
  for(const s of [-1,1]){
    for(let i=0;i<3;i++){
      const pts=[];
      for(let j=0;j<=22;j++){
        const t=j/22,a=i*2.2+t*(11+2*i)+s*2+Math.sin(t*8+i);
        pts.push([s*(84+43*t+(9+3*i)*Math.sin(a)+i*5),-33-(s<0?225:151)*t,56+11*Math.cos(a)+t*t*(s<0?111:53)])
      }
      fil(tete,pts,2.1+i*.92,i===0?0xa55a37:0x803a22,32)
    }
  }
  // Le cou, les clavicules, le buste et le maillot forment une surface continue.
  const buste=[[-360,188,127,-119],[-211,159,121,-108],[-112,159,137,-115],[-60,175,158,-122],
    [-14,185,175,-122],[29,187,168,-116],[61,194,147,-114],[88,201,120,-106],[111,204,97,-99],
    [131,182,82,-94],[145,136,68,-84],[164,89,53,-75],[185,61,45,-69],[211,52,45,-62],[258,53,51,-53],[291,42,38,-43]];
  function corpsPoint(a,t){
    const [y,r,f,b]=section(buste,t),x=r*Math.sin(a),c=Math.cos(a);
    const galbe=G((Math.abs(x)-88)/63)*G((y-21)/71)*sst(0,.75,c);
    const clavicule=G((y-139-Math.abs(x)*.1)/9)*G((Math.abs(x)-72)/53)*Math.max(c,0);
    const z=(f+b)/2+(f-b)*c/2+49*galbe+5*clavicule;
    const k=1-(.48*G((y-224)/54)+.25*G((y-127)/10)*G((Math.abs(x)-74)/54)
      +.15*G(x/16)*G((y-136)/14)+.29*G(x/18)*G((y-55)/39)+.13*G((Math.abs(x)-137)/28)*G((y-99)/47))*Math.max(c,0);
    return [x,y,z,k]
  }
  const bord=a=>.39+.073*G((Math.abs(a)-.72)/.42)-.023*G(a/.28)-.05*sst(1,1.7,Math.abs(a));
  for(const tissu of [false,true])surface(corps,SOL_LEGER?40:60,SOL_LEGER?16:22,(u,v)=>{
    const a=(u-.5)*TAU,b=bord(a);
    return corpsPoint(a,tissu?v*b:lerp(b,1,v))
  },tissu?sapin:peau,true);
  const liseret=Array.from({length:19},(_,i)=>{
    const a=(i-9)*.12,[x,y,z]=corpsPoint(a,bord(a));return [x,y,z+1]
  });
  fil(corps,liseret,2.8,0xb96759,32);
  for(const s of [-1,1]){
    const bras=[[-300,222,46,7],[-154,217,59,6],[-44,209,65,-1],[41,193,67,-5],[96,178,60,-8],[123,169,41,-4],[135,163,10,1]];
    surface(corps,18,16,(u,v)=>{
      const [y,x,r,z]=section(bras,v);return [x*s+r*Math.sin(TAU*u),y,z+r*Math.cos(TAU*u)]
    },peau,true);
    // La bretelle suit le même profil que la poitrine, puis contourne l'épaule.
    surface(corps,8,24,(u,v)=>{
      const t=lerp(.459,.659,v),x=118+6*v+s*21*(u-.5),r=section(buste,t)[1];
      const [px,y,z]=corpsPoint(Math.asin(clamp(s*x/r,-1,1)),t);
      const k=.96+.54*sst(.3,.5,Math.abs(u-.5));
      return [px,y,z+2.3,k]
    },sapin);
    const courbe=new THREE.CatmullRomCurve3([[124,142,33],[124,149,0],[123,144,-41],[119,84,-91],[118,25,-96]].map(p=>new V(...p)));
    surface(corps,10,16,(u,v)=>{
      const p=courbe.getPointAt(v),d=courbe.getTangentAt(v),a=u*TAU;
      return [p.x*s+11*Math.sin(a),p.y-3*d.z*Math.cos(a),p.z+3*d.y*Math.cos(a)]
    },sapin,true)
    const [px,py,pz]=corpsPoint(Math.asin(s*120/section(buste,.52)[1]),.52);
    ovale(corps,cuivre,px,py,pz+2.5,3.8,3.8,2.6)
  }
  // Costume des ruines.
  const robe=[[0,415,357],[140,401,346],[510,326,288],[820,253,208],[953,187,149],[1040,171,147],[1130,181,170],[1210,193,196],[1290,199,157],[1340,180,116],[1375,105,90],[1420,61,66]];
  surface(habit,36,36,(u,v)=>{
    const [y,r,d]=section(robe,v),a=u*TAU,k=1+.032*Math.cos(17*a)*sst(920,0,y);
    return [k*r*Math.sin(a),y,k*d*Math.cos(a),...(y<955?[.31,.85,.81]:[1.4,.28,.24])]
  },0x566659,true);
  piece(habit,cyl(54,64,129,20,0,1420,0),peau);
  for(const s of [-1,1]){
    ovale(habit,0xe0c9aa,217*s,1092,12,71,244,76,s*.158);
    ovale(habit,peau,255*s,832,48,42,72,40,s*.18)
  }
  for(let i=0;i<4;i++)ovale(habit,cuivre,0,1010+i*73,[151,161,186,195][i],10,10,6);
  const mat=M(0xffffff,{vertexColors:true,flatShading:false,roughness:.78});
  mat.onBeforeCompile=sh=>{
    sh.fragmentShader=sh.fragmentShader.replace('#include <emissivemap_fragment>',`#include <emissivemap_fragment>
      float bougie=max(0.,dot(normal,normalize(vec3(-.54,.58,.68))));
      totalEmissiveRadiance+=diffuseColor.rgb*(vec3(.13,.12,.13)+vec3(.49,.36,.25)*bougie);`)
  };
  const camp=mesh(assembler(habit),mat),bain=mesh(assembler(corps),mat,false);
  camp.name='CIT-Maelle-ruines';bain.name='CIT-Maelle-bain';camp.visible=bain.visible=false;
  const visage=assembler(tete),iris=assembler(yeux);
  function portrait(parent,y){
    const h=new THREE.Mesh(visage,mat),e=new THREE.Mesh(iris,mat);
    h.position.y=y;h.name='Maelle-visage';e.name='Maelle-regard';h.add(e);parent.add(h);
    return {h,e}
  }
  const dehors=portrait(camp,1.562),source=portrait(bain,.334);
  // À distance, seuls les grands volumes restent lisibles au camp.
  const loin=[];
  piece(loin,new THREE.SphereGeometry(1,14,10).scale(79,109,90),peau);
  piece(loin,new THREE.SphereGeometry(1,12,9).scale(101,132,88).translate(0,7,-47),auburn);
  for(const s of [-1,1]){
    fil(loin,[[17,100,61],[s*67,78,63],[s*89,-20,46],[s*100,-139,54],[s*119,s<0?-282:-198,145]],34,0x783921,10);
    fil(loin,[[5*s,3,95],[34*s,2,89],[68*s,3,65]],6,0x53342a,6)
  }
  const silhouette=assembler(loin);
  return {camp,bain,animer(t,assis,heros){
    const {h,e}=bain.visible?source:dehors;
    const distant=camp.visible&&heros&&Math.hypot(heros.x-camp.position.x,heros.z-camp.position.z)>18;
    h.geometry=distant?silhouette:visage;e.visible=!distant;
    e.scale.y=1-.97*sst(.989,1,Math.cos(t*1.38+.32*Math.sin(t*2.1)));
    h.rotation.x=-.05-.115*sst(3.6,6,assis)+.015*Math.sin(t*1.16);
    h.rotation.y=.041*Math.sin(t*.9);
    h.rotation.z=-.087+.031*Math.sin(.75*t+.35)
  }}
}
