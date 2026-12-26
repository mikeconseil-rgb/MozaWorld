/* Maëlle de Falardeau. Cotes en millimètres, axe du regard vers +Z.
   Le camp et la source partagent le visage, les mèches et les paupières. */
function creerMaelle(){
  const peau=0xe9aa94,cuivre=0xcf904f,bordeaux=0x70293d;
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
    // Seules les mèches utilisent les coordonnées UV. Zéro désigne le reste du modèle.
    const uv=new Float32Array(P.reduce((n,q)=>n+2*q.attributes.position.count,0));
    let offset=0;
    for(const q of P){
      if(q.userData.meche)uv.set(q.attributes.uv.array,offset);
      offset+=2*q.attributes.position.count
    }
    g.setAttribute('uv',new THREE.BufferAttribute(uv,2));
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
  function fil(P,pts,r,c,segments=12,aplati=1,cheveu=false){
    const ligne=new THREE.CatmullRomCurve3(pts.map(p=>new V(...p)));
    if(SOL_LEGER)segments=Math.max(6,Math.ceil(segments*.74));
    const g=new THREE.TubeGeometry(ligne,segments,r,r>6?(SOL_LEGER?5:7):4,false),a=g.attributes.position;
    const pas=a.count/(segments+1);
    for(let i=0;i<=segments;i++){
      const u=i/segments,p=ligne.getPointAt(u),k=.025+.975*Math.pow(Math.sin(PI*u),cheveu?.66:.48);
      for(let j=0;j<pas;j++){
        const q=i*pas+j;
        a.setXYZ(q,lerp(p.x,a.getX(q),k),lerp(p.y,a.getY(q),k),lerp(p.z,a.getZ(q),k*aplati))
      }
    }
    g.computeVertexNormals();
    if(cheveu){
      // Lisser la couture longitudinale sans perdre les UV qui suivent la courbe.
      const n=g.attributes.normal,uv=g.attributes.uv,v=new V(),w=new V();
      for(let i=0;i<=segments;i++){
        const j=i*pas,k=j+pas-1;
        v.fromBufferAttribute(n,j).add(w.fromBufferAttribute(n,k)).normalize();
        n.setXYZ(j,v.x,v.y,v.z);n.setXYZ(k,v.x,v.y,v.z)
      }
      for(let i=0;i<a.count;i++)uv.setX(i,1+uv.getX(i));
      g.userData.meche=true
    }
    piece(P,g,c)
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
  const crane=[[-109,1,65,63],[-104,23,80,31],[-94,42,85,-14],[-81,60,85,-49],[-65,71,86,-70],
    [-48,78,85,-90],[-30,81,85,-101],[-15,78,83,-107],[0,78,81,-110],[16,77,86,-109],
    [33,78,87,-104],[52,78,82,-98],[71,74,71,-86],[88,64,55,-72],[102,47,34,-57],[112,24,10,-37],[115,.5,-12,-13]];
  function relief(x,y){
    const a=Math.abs(x);
    return 15*G((a-44)/26)*G((y+28)/24)-6*G((a-33)/18)*G(y/11)
      +3*G((a-32)/26)*G((y-15)/8)+9*G(x/38)*G((y+60)/21)
      +8*G(x/24)*G((y+91)/13)-2*G(x/22)*G((y+78)/5)+12*G(x/12)*G((y+19)/27)
      +19*G(x/16)*G((y+37)/12)+11*G((a-16)/8.1)*G((y+38)/7)
      -3.25*G((a-37)/5)*G((y+55)/8)-2.3*G((a-28+(y+45)*.76)/4)*G((y+48)/12)
      +1.6*G((a-34)/13)*G((y+9)/4)-1.9*G((a-36)/19)*G((y+14)/4)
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
    const ax=Math.abs(x),joue=G((ax-49)/26)*G((y+29)/21)*m;
    const nez=G(x/22)*G((y+34)/14)*m,ride=G((ax-36)/17)*G((y+14)/4)*m;
    const fossette=G((ax-37)/5.5)*G((y+55)/8)*m;
    const ombre=1-.24*G((ax-33)/21)*G((y-2)/12)*m-.24*sst(53,79,y)-.25*sst(57,80,ax)
      -.12*ride-.16*fossette-.12*G(x/22)*G((y+78)/5)*m-.085*G((ax-27+(y+45)*.76)/4)*G((y+48)/12)*m;
    const chaleur=.22*joue+.16*nez;
    return [x,y,z,ombre+.035*joue,ombre*(1-chaleur),ombre*(1-.46*chaleur)]
  },peau,true);
  for(const s of [-1,1]){
    ovale(tete,0xd9997b,76*s,-16,-6,12,28,13,-s*.16);
    ovale(tete,0xb97358,s*78,-14,3,6,17,5);
    piece(tete,new THREE.TorusGeometry(11,1.5,6,24).rotateY(.48*s).translate(s*80,-48,34),cuivre);

    ovale(tete,0xa16050,s*13,-43,face(s*13,-43)+.2,3.7,1.22,1.1,s*.32);
    // L'ouverture en amande épouse la joue. Le bord de l'iris reste sous les paupières.
    const oeil=(u,v)=>{
      const q=(u-.5)*2,x=s*(33+16.9*q),arc=Math.pow(Math.max(0,1-q*q),.76);
      const y=.54*q+arc*lerp(-4.24,7.04,v)+s*.44-.88*q*q;
      const z=face(x,y)+1.15+arc*(3.5-1.5*(2*v-1)**2);
      return [x,y,z]
    };
    surface(yeux,36,14,(u,v)=>{
      const [x,y,z]=oeil(s===1?u:1-u,v),d=Math.hypot(x-32*s,y-.3);
      const k=(.38+.62*sst(1,.55,v))*(.7+.3*sst(0,.24,Math.min(u,1-u)));
      const c=d<3.55?[.011,.006,.004]:d<6.25?[.21-.022*y,.085-.011*y,.032]:d<7.22?[.033,.014,.007]:[.79,.73,.67];
      return [x,y,z,...c.map(e=>e*k)]
    },0xffffff);
    ovale(yeux,0xfff6da,32*s-2.1,2.15,oeil(.5-s*.09,.64)[2]+1.3,1.55,1.25,1.1);
    ovale(yeux,0xe3caba,32*s+2.35,-1.85,oeil(.5+s*.04,.3)[2]+1,.7,.63,.6);
    const ligne=(v,dy)=>Array.from({length:7},(_,i)=>{
      const [x,y,z]=oeil(i/6,v);return [x,y+dy,Math.max(z,face(x,y+dy))+.4]
    });
    fil(yeux,ligne(1,0),1.12,0x5c3528);
    fil(yeux,ligne(0,0),.7,0xb57865);
    fil(tete,ligne(1,4.3).map(([x,y])=>[x,y,face(x,y)+.4]),.63,0xc18472);
    const sourcil=[[13,13],[21,18],[33,22+s*1.8],[43,22+s*.8],[54,19],[63,13]];
    fil(tete,sourcil.map(([x,y])=>[x*s,y,face(x,y)+.95]),2.75,0x955f4a,14,.56);
    for(let j=0;j<(SOL_LEGER?4:9);j++){
      const x=s*(11+47*hash(j,12*s)),y=-20-14*hash(j,s)-Math.abs(x)*.08;
      ovale(tete,j%3?0xd99d84:0xcb8971,x,y,face(x,y)+.32,.46+j%4*.17,.6,.53)
    }
  }
  // Monture écaille, filet bronze et pont dégagé au-dessus du nez.
  for(const s of [-1,1]){
    const contour=[[8,-5],[17,5],[38,12],[63,13],[77,13],[73,-10],[64,-27],[51,-34],[31,-35],[18,-30],[12,-19]];
    const arc=new THREE.CatmullRomCurve3(contour.map(([x,y])=>new V(s*x,y,105-.0026*x*x)),true);
    piece(tete,new THREE.TubeGeometry(arc,56,1.19,6,true),0x473536);
    fil(tete,[[8*s,-5,106],[17*s,5,105],[38*s,12,102],[63*s,13,96],[77*s,13,91]],.75,0xe7c6a7,24);
    fil(tete,[[68*s,13,92],[77*s,13,90],[76*s,7,90],[73*s,-7,92]],2.45,0x432928);
    fil(tete,[[76*s,12,91],[76*s,11,82],[78*s,8,46],[80*s,4,6],[81*s,-8,-16]],1.85,0x532e25);
    ovale(tete,0xffce94,75*s,10,92,1.18,1.18,1.18);
    fil(tete,[[17*s,-29,105],[32*s,-35,103],[48*s,-34,100],[63*s,-27,96]],.44,0xd3a482,20);
    fil(tete,[[8*s,-6,106],[12*s,-20,106],[20*s,-31,105],[32*s,-35,103]],.63,0xc5a889,18);
    fil(tete,[[70*s,13,94],[74*s,13,93],[76*s,11,92],[76*s,8,92]],.86,0xffdbc1,10);
    const pli=[[20,-9],[34,-12],[45,-10],[54,-5]];
    fil(tete,pli.map(([x,y])=>[x*s,y,face(x,y)+.28]),.5,0xdaa28a)
  }
  piece(tete,new THREE.TubeGeometry(new THREE.CatmullRomCurve3([new V(-10,-4,105),new V(0,-2.6,106),new V(10,-4,105)]),12,1.47,6),0xd2ae89);
  // Les deux expressions ont le même maillage pour que la lèvre recouvre les dents.
  function bouche(calme){
    const pieces=[],largeur=calme?30:34;
    function point(t){
      const x=t*largeur,k=1-t*t;
      const ligne=-63+(calme?3.4:6.4)*t*t+1.34*t;
      const haut=ligne+(calme?-.6:1.1)*k,bas=ligne-(calme?.74:6.8)*k;
      return {x,k,haut,bas}
    }
    surface(pieces,72,8,(u,v)=>{
      const t=2*u-1,{x,k,haut,bas}=point(t),y=lerp(bas,haut,v);
      const fente=Math.abs(Math.cos(x*.35))**13;
      const e=(.97-.28*v-.15*fente-.25*t*t)*(.33+.67*sst(0,.18+.16*fente,v));
      const d=sst(.6,.77,Math.abs(t));
      return [x,y,face(x,y)+1+(calme?1:3)*k,lerp(e,.116,d),lerp(e*.91,.036,d),lerp(e*.82,.032,d)]
    },0xffffff);
    for(const dessus of [true,false])surface(pieces,48,6,(u,v)=>{
      const t=2*u-1,{x,k,haut,bas}=point(t);
      const y=dessus?haut+k*(v*(3.3+1.2*G((Math.abs(x)-6)/5))-.18):bas+k*((v-1)*5.82+.16);
      const h=1.2+k*(1+1.65*Math.sin(PI*v)+2*(dessus?1-v:v));
      return [x,y,face(x,y)+h,.76+.24*Math.sin(PI*v)]
    },dessus?0xb76c62:0xd4887d);
    return pieces
  }
  const debutBouche=tete.reduce((n,q)=>n+q.attributes.position.count,0);
  tete.push(...bouche(false));
  // Masse de cheveux sous les mèches. Les reflets suivent les ondulations.
  const auburn=0x683822;
  ovale(tete,0x623322,0,10,-57,99,129,80);
  // Raie souple légèrement décentrée et naissance des cheveux qui suit les tempes.
  surface(tete,48,15,(u,v)=>{
    const a=(u-.5)*TAU,t=Math.abs(a),l=1.08+.07*Math.sin(5*a+.6)+1.06*sst(.42,1.55,t);
    const q=l*(1-v)+.002;
    return [96*Math.sin(q)*Math.sin(a),48+84*Math.cos(q),-15+115*Math.sin(q)*Math.cos(a)]
  },auburn,true);
  const meche=(pts,r,c,n=22)=>fil(tete,pts,r,c,n,.81,true);
  // Nappe arrière en retrait des oreilles.
  for(const s of [-1,1])for(let i=0;i<4;i++){
    const q=22*i;
    const pts=[[19,113,38-q],[57,99,33-q],[81,62,22-q],[82,10,19-q],[85+q*.25,-55,12-q],
      [88+q*.32,-99,17-q],[86+q*.48,-141,28-q],[115+q*.55,-202,19-q],[105+q*.63,-241,21-q]];
    meche(pts.map(([x,y,z],j)=>[s*(x+7*Math.sin(2*i+j*2)),y+4*i,z+7*Math.cos(i+j)]),22+i%2*4,i%2?0x59301e:0x723926)
  }
  // Grande vague déportée sur la tempe gauche, racines relevées à droite.
  for(let j=0;j<6;j++){
    const d=j*6;
    meche([[28,87+d*.52,64-d],[3,98+d*.65,88-d],[-30,85+d,91-d],[-58,52+d*1.5,81-d],
      [-81,14+d,59-d],[-80,-35+d,55-d],[-92,-78,41-d],[-79,-128,58-d]],14+j,[0x854429,0x8c472c,0x773e28,0x9a4e2f,0x693621,0x65351e][j],26);
    meche([[20,93+d*.5,66-d],[50,99+d*.55,62-d],[71,66+d*.7,42-d],[80,28+d*.4,20-d],
      [79,-9,-13-d],[87,-52,-24-d]],13+j,j%2?0x794029:0x6e3721)
  }
  for(let j=0;j<5;j++){
    const d=j*3;
    meche([[31,91+d,64],[5,83+d,87],[-25,75+d,93],[-49,47+d,81],[-72,23+d,59],[-80,-32,58]],5+j,j%2?0x713923:0x894027);
    meche([[17,80+d,72],[39,77+d,76],[61,64+d,61],[75,37+d,41],[77,2,20]],7+j,j%2?0x733728:0x814228)
  }
  if(!SOL_LEGER)for(let j=0;j<5;j++){
    const d=j*2;
    fil(tete,[[-30,83+d,89],[-59,48+d,82],[-73-d,4,63],[-69-d,-36,65],[-85,-84+d,71],[-72-d,-123,67]],1+.24*j,j%2?0x9b5933:0x71371f,24);
    fil(tete,[[2+d,75,83],[21+d,80+d,84],[55+d,72,66],[74+d*.5,44,51],[80,6,28]],.86+j*.22,j%2?0xb16d41:0x824327,18)
  }
  for(let j=0;j<5;j++){
    const d=j*3;
    meche([[46,91+d,64],[28,78+d,78],[12,75+d,84],[-8,74+d,89],[-29,66+d,87],[-55,43+d,73]],4.4,j%2?0x834129:0x7c3d24);
    meche([[7,73+d,83],[19,77+d,85],[37,77+d,79],[56,68+d,66],[69,48+d,53]],4.8,j%2?0x924c30:0x843c24)
  }
  // Ondulations libres sur l'épaule, au premier plan à gauche et plus courtes à droite.
  for(const s of [-1,1])for(let i=0;i<(SOL_LEGER?4:7);i++){
    const pts=[],longueur=s<0?249-9*i:121+6*i,a=i*2.42;
    for(let j=0;j<=17;j++){
      const t=j/17,d=a+t*longueur*(.046+.007*(i%4));
      pts.push([s*(81+18*t+sst(0,.22,t)*(5*i-6+(9+i*.76)*Math.sin(d)+6*Math.cos(t*8))),-57-longueur*t,
        (s<0?28:5)+(s<0?161:75)*sst(.04,1,t)+11*Math.cos(d)+10*Math.sin(a)])
    }
    const c=[0x804329,0x935435,0x6e3723,0x834326,0x814326,0x723926,0x8c4c2a,0x703622][i];
    meche(pts,i%2?10:13,c,34);
    if(!SOL_LEGER)meche(pts.map(([x,y,z],j)=>[x+2,y,z+10*Math.sin(PI*j/17)**.48]),1.04,i%2?0xb9714d:0x96522f,28)
  }
  // Petites boucles à l'extérieur de la chevelure.
  for(const s of [-1,1]){
    for(let i=0;i<(SOL_LEGER?1:3);i++){
      const pts=[];
      for(let j=0;j<=22;j++){
        const t=j/22,a=i*2.2+t*(9+1.1*i)+s*2+Math.sin(t*8+i);
        pts.push([s*(80+34*t+sst(0,.22,t)*((13+3*i)*Math.sin(a)+i*6)),-33-(s<0?225:151)*t,(s<0?51:5)+10*Math.cos(a)+t*t*(s<0?106:65)])
      }
      meche(pts,1.5+i*.77,i===0?0x9d5437:0x733c24,30)
    }
  }
  if(!SOL_LEGER){
    // Mèches fines qui s'échappent des deux côtés de la coiffure.
    for(let i=0;i<3;i++){
      const d=i*2.9;
      meche([[-46,64+d,77],[-65,32+d,69],[-72-d,1,60],[-68-d,-32,65],[-81-d,-68,70],
        [-94-d,-104,52],[-82-d,-138,77],[-88-d,-164,94]],1.14+i*.42,i%2?0x874329:0xa55f3b,28);
      meche([[-85,-62,14],[-109-d,-74,29],[-128-d,-109,50],[-112-d,-145,68],
        [-107,-169,105],[-138-d,-191,112],[-139-d,-229,137],[-121-d,-238,149]],1.3+i*.38,i%2?0x975032:0x6f3723,32);
      meche([[80,8,-8],[87+d,-42,-10],[110+d,-68,10],[107+d,-104,36],[94+d,-124,67],
        [118+d,-151,73],[123+d,-175,65],[108+d,-190,75]],1.58+i*.3,i%2?0x9f5933:0x77412b,28)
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
    const k=1-(.55*G((y-222)/50)+.29*G((y-127)/10)*G((Math.abs(x)-74)/54)
      +.2*G(x/16)*G((y-136)/14)+.35*G(x/18)*G((y-55)/39)+.18*G((Math.abs(x)-137)/28)*G((y-99)/47)
      +.24*G((x+97)/39)*G((y-93)/87)+.18*G((x-93)/39)*G((y-148)/56))*Math.max(c,0);
    return [x,y,z,k]
  }
  const bord=a=>.39+.073*G((Math.abs(a)-.72)/.42)-.023*G(a/.28)-.05*sst(1,1.7,Math.abs(a));
  for(const tissu of [false,true])surface(corps,SOL_LEGER?40:60,SOL_LEGER?16:22,(u,v)=>{
    const a=(u-.5)*TAU,b=bord(a);
    const p=corpsPoint(a,tissu?v*b:lerp(b,1,v));
    if(tissu){
      const plis=G(a/.43)*G((v-.84)/.22)*Math.sin(v*48-7*Math.abs(a));
      p[2]+=1.7*plis;p[3]*=1+.19*plis
    }
    return p
  },tissu?bordeaux:peau,true);
  const liseret=Array.from({length:19},(_,i)=>{
    const a=(i-9)*.12,[x,y,z]=corpsPoint(a,bord(a));return [x,y,z+1]
  });
  fil(corps,liseret,2.8,0xb96759,32);
  for(const s of [-1,1]){
    const bras=[[-300,222,46,7],[-154,217,59,6],[-44,209,65,-1],[41,193,67,-5],[96,178,60,-8],[123,169,41,-4],[135,163,10,1]];
    surface(corps,18,16,(u,v)=>{
      const [y,x,r,z]=section(bras,v),interieur=Math.max(0,-s*Math.sin(TAU*u));
      return [x*s+r*Math.sin(TAU*u),y,z+r*Math.cos(TAU*u),1-.34*interieur-.13*G(y/56)]
    },peau,true);
    // La bretelle suit le même profil que la poitrine, puis contourne l'épaule.
    surface(corps,8,24,(u,v)=>{
      const t=lerp(.459,.659,v),x=118+6*v+s*21*(u-.5),r=section(buste,t)[1];
      const [px,y,z]=corpsPoint(Math.asin(clamp(s*x/r,-1,1)),t);
      const k=.96+.54*sst(.3,.5,Math.abs(u-.5));
      return [px,y,z+2.3,k]
    },bordeaux);
    const courbe=new THREE.CatmullRomCurve3([[124,142,33],[124,149,0],[123,144,-41],[119,84,-91],[118,25,-96]].map(p=>new V(...p)));
    surface(corps,10,16,(u,v)=>{
      const p=courbe.getPointAt(v),d=courbe.getTangentAt(v),a=u*TAU;
      return [p.x*s+11*Math.sin(a),p.y-3*d.z*Math.cos(a),p.z+3*d.y*Math.cos(a)]
    },bordeaux,true)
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
  // Reflets chauds sur les contours, atténués sur les surfaces face à la caméra.
  const detente={value:0},inverseTete={value:new THREE.Matrix3()};
  const mat=M(0xffffff,{vertexColors:true,flatShading:false,roughness:.78});
  mat.onBeforeCompile=sh=>{
    sh.uniforms.detente=detente;sh.uniforms.inverseTete=inverseTete;
    sh.vertexShader='uniform float detente; uniform mat3 inverseTete; attribute vec3 auRepos; varying vec2 vFibre;\n'+sh.vertexShader.replace('#include <begin_vertex>',`#include <begin_vertex>
      vFibre=uv;
      transformed+=auRepos*detente;
      if(uv.x>.5){
        float epaule=smoothstep(.085,.245,-position.y);
        transformed=mix(transformed,inverseTete*transformed,.91*epaule);
      }`);
    sh.fragmentShader='varying vec2 vFibre;\n'+sh.fragmentShader.replace('#include <color_fragment>',`#include <color_fragment>
      if(vFibre.x>.5){
        float t=vFibre.x-1.,a=6.2831853*vFibre.y;
        float k=1.-smoothstep(.55,2.4,length(vViewPosition));
        float f=sin(a*8.+sin(t*10.))*.14+sin(a*19.+t*7.)*.11+sin(a*4.-t*3.)*.10;
        float reflet=pow(max(0.,cos(19.*t+sin(3.*a)*.3)),6.);
        diffuseColor.rgb*=vec3(.75+.36*t)*(1.+k*f)+vec3(.19,.28,.32)*reflet;
      }`);
    sh.fragmentShader=sh.fragmentShader.replace('#include <emissivemap_fragment>',`#include <emissivemap_fragment>
      float bougie=max(0.,dot(normal,normalize(vec3(-.54,.58,.68))));
      float liseret=pow(1.-clamp(dot(normal,normalize(vViewPosition)),0.,1.),3.);
      totalEmissiveRadiance+=diffuseColor.rgb*(vec3(.13,.12,.13)+vec3(.49,.36,.25)*bougie)
        +vec3(.075,.041,.023)*liseret*max(0.,normal.x);`)
  };
  const camp=mesh(assembler(habit),mat),bain=mesh(assembler(corps),mat,false);
  camp.name='CIT-Maelle-ruines';bain.name='CIT-Maelle-bain';camp.visible=bain.visible=false;
  const visage=assembler(tete),iris=assembler(yeux);
  // Déplacement local au repos. Le nez et la monture gardent leur place.
  const xyz=visage.attributes.position,delta=new THREE.BufferAttribute(new Float32Array(xyz.array.length),3);
  let i=debutBouche;
  for(const piece of bouche(true)){
    const a=piece.attributes.position;
    for(let j=0;j<a.count;j++,i++)delta.setXYZ(i,a.getX(j)*.001-xyz.getX(i),a.getY(j)*.001-xyz.getY(i),a.getZ(j)*.001-xyz.getZ(i))
  }
  for(let j=0;j<tete[0].attributes.position.count;j++){
    const x=Math.abs(xyz.getX(j)),y=xyz.getY(j);
    const joue=G((x-.043)/.018)*G((y+.036)/.018)*sst(.015,.065,xyz.getZ(j));
    delta.setXYZ(j,0,-.0023*joue,-.0017*joue)
  }
  visage.setAttribute('auRepos',delta);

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
  for(const g of [iris,bain.geometry,silhouette,camp.geometry]){
    g.setAttribute('auRepos',new THREE.BufferAttribute(new Float32Array(g.attributes.position.array.length),3))
  }
  return {camp,bain,animer(t,assis,heros){
    const {h,e}=bain.visible?source:dehors;
    const distant=camp.visible&&heros&&Math.hypot(heros.x-camp.position.x,heros.z-camp.position.z)>18;
    h.geometry=distant?silhouette:visage;e.visible=!distant;
    e.scale.y=1-.97*sst(.989,1,Math.cos(t*1.38+.32*Math.sin(t*2.1)));
    h.rotation.x=-.05-.115*sst(3.6,6,assis)+.015*Math.sin(t*1.16);
    h.rotation.y=.041*Math.sin(t*.9);
    h.rotation.z=-.089+.025*Math.sin(.75*t+.35);
    const ciel=sst(3.8,6.8,assis),distance=heros?sst(2.8,6.5,Math.hypot(heros.x-h.parent.position.x,heros.z-h.parent.position.z)):1;
    detente.value=clamp(.035+.035*Math.sin(t*1.78)+Math.max(.88*distance,.93*ciel),0,1);
    h.updateMatrix();
    inverseTete.value.setFromMatrix4(h.matrix).transpose()
  }}
}
