/* Les Royaumes Mosaïque 2.59 : le parcours de lave (16 déc. 2026).
   Demande : « ajoute un parcours de lave. Avec des sauts de plateforme, un tourbillon de lave etc. Ajoute-le à une zone encore non
   travaillée, si possible où il y aurait de la lave. Si on tombe dans la lave on re pop up au début du parcours. À la fin on saute
   de joie et on écrit Arnaud en grand dans le ciel. »

   Où : Sabiyama-jō, le Château sur la Lave (CIT018, volcan), si elle existe dans le monde joué ; sinon la zone de volcan la plus
   proche du départ. Menu pause → « Le parcours de lave » y emmène (voyage de région si la zone est loin).
   Quoi : un lac de lave dans une cuve de basalte, à traverser d'un bout à l'autre :
     1. pierres de gué ; 2. trois marches qui apprennent le saut, le double saut, le triple saut ; 3. deux dalles qui glissent ;
     4. pierres qui s'enfoncent ; 5. le tourbillon de lave, avec ses pierres qui tournent et son geyser au centre ;
     6. boules de feu qui sautent ; 7. l'arrivée : le héros saute de joie et « Arnaud » s'écrit en lettres de feu dans le ciel.
   Toucher la lave, le geyser ou une boule de feu ramène au départ.
   Poids : une quarantaine d'objets, trois petites textures dessinées ici, aucune lumière de plus (règles Xbox). */
(function(){
const PRENOM='Arnaud';
const LEN=146,LARG=20,TOUR={u:100,r:14};          /* longueur de la cuve, demi-largeur, tourbillon */
const plats=[],boules=[];let Z=null,site=null,Ly=0,objs=[],anim=[],dangers=[],portes={},etat={t:0,chutes:0,parti:false,fini:0,vu:false,fete:0,portes:{}},ciel=null,feux=null,flash=null,matLave=null,texLave=null,texLave2=null,tourb=null;

/* ---------- la zone hôte ---------- */
function hote(){if(typeof ZW==='undefined')return null;const ok=z=>z&&z.d&&z.d.biome==='Volcan'&&!z.d.ombre&&z.d.pret!==false;
  const pref=ZW.find(z=>z.id==='CIT018');if(ok(pref))return pref;
  const c=typeof DEP_C==='function'?DEP_C():[0,0];let b=null,bd=1e12;
  for(const z of ZW){if(!ok(z))continue;const d=Math.hypot(z.c[0]-c[0],z.c[1]-c[1]);if(d<bd){bd=d;b=z}}return b}
const construite=z=>z&&!z.logique&&typeof ZB!=='undefined'&&ZB[z.id]===z&&z.alt;

/* ---------- le terrain : un endroit dégagé et à peu près plat dans la zone ---------- */
function choisirSite(){let best=null;
  const libre=(x,z)=>zoneAt(x,z)===Z&&dPoly(Z.poly,x,z)>30;
  for(let k=0;k<10;k++)for(const R of[150,260,370])for(const tw of[PI/2,-PI/2,0]){const a0=k/10*TAU+.3,cx=Z.c[0]+Math.sin(a0)*R,cz=Z.c[1]+Math.cos(a0)*R,a=a0+tw;
    const sa=Math.sin(a),ca=Math.cos(a),x0=cx-sa*LEN/2,z0=cz-ca*LEN/2,W=(u,v)=>[x0+u*sa+v*ca,z0+u*ca-v*sa];
    let bon=true,mn=1e9,mx=-1e9;
    for(let u=-30;u<=LEN+22&&bon;u+=13)for(let v=-LARG-8;v<=LARG+8;v+=14){const p=W(u,v);if(!libre(p[0],p[1])){bon=false;break}const g=ground(p[0],p[1]);if(g<mn)mn=g;if(g>mx)mx=g}
    if(!bon)continue;
    const m=W(LEN/2,0);if(Z.alt&&Math.hypot(Z.alt.x-m[0],Z.alt.z-m[1])<LEN/2+45)continue;
    let gene=0;for(const s of solids){if(s.Z!==Z)continue;const dx=s.x-x0,dz=s.z-z0,u=dx*sa+dz*ca,v=dx*ca-dz*sa,r=s.t?s.r:Math.hypot(s.hx,s.hz);if(u>-32-r&&u<LEN+24+r&&Math.abs(v)<LARG+10+r)gene++}
    /* ni lieu ni secret de la zone sous la lave */
    const dessous=(x,z)=>{const dx=x-x0,dz=z-z0,u=dx*sa+dz*ca,v=dx*ca-dz*sa;return u>-34&&u<LEN+26&&Math.abs(v)<LARG+12};
    for(const L of Z.lieux||[])if(dessous(L.x,L.z))gene++;
    if(typeof secrets!=='undefined')for(const q of secrets)if(q.Z===Z){try{const p=q.pos();if(dessous(p[0],p[2]))gene++}catch(_){}}
    const score=(mx-mn)+gene*40;if(!best||score<best.score)best={score,x0,z0,a,sa,ca,mn,mx,W}}
  /* la lave doit couvrir le sol à tous les niveaux de la zone (le relief change de −7 à +7) : on mesure finement sous la cuve */
  if(best&&typeof groundZ==='function'){let mx=best.mx,mn=best.mn;for(let u=0;u<=LEN-8;u+=4)for(let v=-LARG;v<=LARG;v+=4){const p=best.W(u,v);for(const lv of[-7,-3.5,0,3.5,7]){const g=groundZ(Z,p[0],p[1],lv);if(g>mx)mx=g;if(g<mn)mn=g}}best.mx=mx;best.mn=mn}
  return best}

/* ---------- textures dessinées ---------- */
function texCanvas(n,f){const c=document.createElement('canvas');c.width=c.height=n;f(c.getContext('2d'),n);const t=new THREE.CanvasTexture(c);t.wrapS=t.wrapT=THREE.RepeatWrapping;return t}
function rnd(i){const x=Math.sin(i*127.1+311.7)*43758.5453;return x-Math.floor(x)}
function dessinLave(g,n,graine){g.fillStyle='#ff7a14';g.fillRect(0,0,n,n);
  /* veines claires, puis croûtes sombres qui se répètent d'un bord à l'autre */
  for(let i=0;i<26;i++){const x=rnd(i+graine)*n,y=rnd(i*3+graine+5)*n,r=18+rnd(i*7+graine)*34;for(const ox of[-n,0,n])for(const oy of[-n,0,n]){const gr=g.createRadialGradient(x+ox,y+oy,0,x+ox,y+oy,r);gr.addColorStop(0,'rgba(255,236,150,.9)');gr.addColorStop(1,'rgba(255,150,30,0)');g.fillStyle=gr;g.beginPath();g.arc(x+ox,y+oy,r,0,TAU);g.fill()}}
  for(let i=0;i<34;i++){const x=rnd(i*5+graine+9)*n,y=rnd(i*11+graine+2)*n,r=10+rnd(i*13+graine)*24,m=5+((rnd(i+graine*3)*4)|0);
    for(const ox of[-n,0,n])for(const oy of[-n,0,n]){g.beginPath();for(let k=0;k<m;k++){const a=k/m*TAU,rr=r*(.65+.5*rnd(i*17+k+graine));k?g.lineTo(x+ox+Math.cos(a)*rr,y+oy+Math.sin(a)*rr):g.moveTo(x+ox+Math.cos(a)*rr,y+oy+Math.sin(a)*rr)}g.closePath();
      g.fillStyle='rgba(44,12,6,.93)';g.fill();g.lineWidth=2.5;g.strokeStyle='rgba(150,34,8,.95)';g.stroke()}}}
function dessinTourbillon(g,n){g.fillStyle='#3a0d05';g.fillRect(0,0,n,n);const c=n/2;
  for(let b=0;b<7;b++){g.beginPath();for(let i=0;i<=120;i++){const t=i/120,r=t*c*.98,a=b/7*TAU+t*5.2;i?g.lineTo(c+Math.cos(a)*r,c+Math.sin(a)*r):g.moveTo(c,c)}
    g.lineWidth=n*.05;g.lineCap='round';g.strokeStyle='rgba(255,140,26,.95)';g.stroke();g.lineWidth=n*.018;g.strokeStyle='rgba(255,240,170,1)';g.stroke()}
  const gr=g.createRadialGradient(c,c,0,c,c,c*.3);gr.addColorStop(0,'rgba(255,250,210,1)');gr.addColorStop(1,'rgba(255,160,40,0)');g.fillStyle=gr;g.beginPath();g.arc(c,c,c*.3,0,TAU);g.fill()}

/* ---------- construction ---------- */
const basalte=()=>M(0x2a2422,{roughness:.95}),basalteC=()=>M(0x473a35,{roughness:.9}),braise=()=>M(0x5a2a1c,{roughness:.8,emissive:0x8a1c04,emissiveIntensity:.9});
const or_=()=>M(0xc9a45c,{roughness:.35,metalness:.8,emissive:0x6a4a10,emissiveIntensity:.5});
const feuMat=(r,g,b,o)=>new THREE.MeshBasicMaterial(Object.assign({color:new THREE.Color(r,g,b)},o||{}));
function poser(m){scene.add(m);objs.push(m);return m}
/* pavé : centre (u,v), demi-tailles, sommet à Ly+top, pied à Ly+bas */
function pave(u,v,hu,hv,top,bas,mat){const p=site.W(u,v),y1=Ly+top,y0=Ly+bas,m=new THREE.Mesh(new THREE.BoxGeometry(hu*2,y1-y0,hv*2),mat||basalte());
  m.position.set(p[0],(y0+y1)/2,p[1]);m.rotation.y=site.a-PI/2;poser(m);
  const s=sBox(Z,p[0],p[1],hu,hv,PI/2-site.a,y0,y1);plats.push(s);return{m,s,u,v,top}}
/* pierre ronde à sept pans */
function pierre(u,v,r,top,bas,mat){const p=site.W(u,v),y1=Ly+top,y0=Ly+bas,m=new THREE.Mesh(new THREE.CylinderGeometry(r,r*.8,y1-y0,7),mat||basalteC());
  m.position.set(p[0],(y0+y1)/2,p[1]);m.rotation.y=u*.7;poser(m);const s=sCyl(Z,p[0],p[1],r*.96,y0,y1);plats.push(s);return{m,s,u,v,top,r,h:y1-y0}}
function bouger(o,u,v,top){const p=site.W(u,v),s=o.s;s.dx=p[0]-s.x;s.dz=p[1]-s.z;s.x=p[0];s.z=p[1];if(top!==undefined){const h=s.y1-s.y0;s.y1=Ly+top;s.y0=s.y1-h}o.m.position.set(p[0],(s.y0+s.y1)/2,p[1])}
function panneau(txt,u,v,h,taille){const c=document.createElement('canvas');c.width=512;c.height=128;const g=c.getContext('2d');
  g.font='700 84px "Grenze","Cormorant Garamond",Georgia,serif';g.textAlign='center';g.textBaseline='middle';g.lineWidth=10;g.strokeStyle='rgba(20,8,4,.9)';g.strokeText(txt,256,66);g.fillStyle='#ffe2a0';g.fillText(txt,256,66);
  const sp=new THREE.Sprite(new THREE.SpriteMaterial({map:new THREE.CanvasTexture(c),transparent:true,depthWrite:false,fog:false}));const p=site.W(u,v);sp.position.set(p[0],Ly+h,p[1]);sp.scale.set(taille||9,(taille||9)/4,1);poser(sp);return sp}
const surDessus=o=>{const st=stand(P.x,P.z,P.y+.05);return P.g&&st.on===o.s};

function construire(){
  site=choisirSite();if(!site)return false;
  Ly=site.mx+.6;const W=site.W;
  /* la lave : une nappe percée d'un trou rond, où le tourbillon se creuse */
  texLave=texCanvas(256,(g,n)=>dessinLave(g,n,1));texLave2=texCanvas(256,(g,n)=>dessinLave(g,n,40));
  const sh=new THREE.Shape();sh.moveTo(5,-LARG);sh.lineTo(LEN-13,-LARG);sh.lineTo(LEN-13,LARG);sh.lineTo(5,LARG);sh.closePath();
  const trou=new THREE.Path();trou.absarc(TOUR.u,0,TOUR.r,0,TAU,true);sh.holes.push(trou);
  const gl=new THREE.ShapeGeometry(sh,40);{const uv=gl.attributes.uv,po=gl.attributes.position;
    for(let i=0;i<uv.count;i++){const u=po.getX(i),v=po.getY(i);uv.setXY(i,u/22,v/22);po.setXYZ(i,u*site.sa+v*site.ca,0,u*site.ca-v*site.sa)}gl.computeBoundingSphere();gl.computeBoundingBox()}
  matLave=new THREE.MeshBasicMaterial({map:texLave,color:new THREE.Color(1.5,1.1,.9),side:THREE.DoubleSide});
  const lave=new THREE.Mesh(gl,matLave);lave.position.set(site.x0,Ly,site.z0);poser(lave);
  const lave2=new THREE.Mesh(gl,new THREE.MeshBasicMaterial({map:texLave2,color:new THREE.Color(.9,.5,.25),transparent:true,opacity:.45,blending:THREE.AdditiveBlending,depthWrite:false,side:THREE.DoubleSide}));
  lave2.position.set(site.x0,Ly+.06,site.z0);poser(lave2);
  /* le tourbillon : un entonnoir qui tourne */
  {const N=48,Rg=10,pos=[],uv=[],idx=[];for(let j=0;j<=Rg;j++)for(let i=0;i<=N;i++){const t=j/Rg,a=i/N*TAU,r=t*TOUR.r;pos.push(Math.cos(a)*r,-5.5*Math.pow(1-t,2.2),Math.sin(a)*r);uv.push(.5+Math.cos(a)*t*.5,.5+Math.sin(a)*t*.5)}
    for(let j=0;j<Rg;j++)for(let i=0;i<N;i++){const a=j*(N+1)+i,b=a+N+1;idx.push(a,b,a+1,a+1,b,b+1)}
    const g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.Float32BufferAttribute(pos,3));g.setAttribute('uv',new THREE.Float32BufferAttribute(uv,2));g.setIndex(idx);
    const tx=texCanvas(256,dessinTourbillon);tourb=new THREE.Mesh(g,new THREE.MeshBasicMaterial({map:tx,color:new THREE.Color(1.7,1.25,1),side:THREE.DoubleSide}));
    const c=W(TOUR.u,0);tourb.position.set(c[0],Ly+.02,c[1]);poser(tourb)}
  /* la cuve de basalte, et l'escalier qui y monte */
  const fond=site.mn-Ly-3;
  pave(LEN/2-4,-LARG-1.5,LEN/2+5,1.5,.7,fond);pave(LEN/2-4,LARG+1.5,LEN/2+5,1.5,.7,fond);
  for(let i=0;i<34;i++){const u=3+i/33*(LEN-16),c=i%2?1:-1,h=1.2+rnd(i)*2.6,p=W(u,c*(LARG+1.5+rnd(i+9))),m=new THREE.Mesh(new THREE.ConeGeometry(1.3+rnd(i+3),h,5),basalte());m.position.set(p[0],Ly+.7+h/2-.2,p[1]);m.rotation.y=i;poser(m)}
  const dep=pave(-1,0,7,LARG+3,1.2,fond,basalteC());
  for(let i=1;i<=14;i++){const top=1.2-i*.85;pave(-8-(i-1)*1.7-.85,0,.85,5,top,Math.min(top-1.5,fond),basalteC());if(Ly+top<ground(...W(-8-i*1.7,0))-.4)break}
  const arr=pave(LEN-6,0,7,LARG+3,1.5,fond,basalteC());
  for(let i=1;i<=14;i++){const top=1.5-i*.85;pave(LEN+1+(i-1)*1.7+.85,0,.85,5,top,Math.min(top-1.5,fond),basalteC());if(Ly+top<ground(...W(LEN+1+i*1.7,0))-.4)break}
  /* portique du départ, flammes de l'arrivée */
  for(const v of[-4,4]){const p=W(5,v),m=new THREE.Mesh(new THREE.BoxGeometry(.9,6,.9),M(0x8a1d14,{roughness:.6}));m.position.set(p[0],Ly+4.2,p[1]);m.rotation.y=site.a;poser(m)}
  for(const[h,l]of[[7.4,11],[6.3,9]]){const p=W(5,0),m=new THREE.Mesh(new THREE.BoxGeometry(l,.6,1.1),M(0x8a1d14,{roughness:.6}));m.position.set(p[0],Ly+h,p[1]);m.rotation.y=site.a;poser(m)}
  panneau('Le parcours de lave',5,0,9.2,13);
  const flam=[];for(const v of[-5,5]){const p=W(LEN-9,v),col=new THREE.Mesh(new THREE.CylinderGeometry(.7,.9,3,6),or_());col.position.set(p[0],Ly+3,p[1]);poser(col);
    const f=new THREE.Mesh(new THREE.ConeGeometry(.8,2.2,6),feuMat(3,1.6,.4));f.position.set(p[0],Ly+5.4,p[1]);poser(f);flam.push(f)}
  const etoile=new THREE.Mesh(new THREE.OctahedronGeometry(1.1),feuMat(3,2.3,.8));{const p=W(LEN-4,0);etoile.position.set(p[0],Ly+4.2,p[1])}poser(etoile);
  anim.push((dt,T)=>{flam.forEach((f,i)=>{f.scale.set(1+.2*Math.sin(T*9+i),1+.3*Math.sin(T*7+i*2),1+.2*Math.cos(T*8+i))});etoile.rotation.y=T*1.5;etoile.position.y=Ly+4.2+.4*Math.sin(T*2);etoile.visible=!etat.fete});

  /* 1. pierres de gué */
  pierre(11,0,2.4,.9,-3);pierre(17.5,2.5,2.2,.9,-3);pierre(24,-1.5,2.2,.9,-3);
  /* 2. les trois marches : saut, double saut, triple saut */
  pave(31,0,2.6,2.6,3.1,-3);panneau('1 saut',31,0,5.6,5);
  pave(39,0,2.6,2.6,7.2,-3);panneau('2 sauts',39,0,9.7,5);
  portes.tour=pave(47.5,0,3,3,13.7,-3);panneau('3 sauts',47.5,0,16.2,5);
  /* 3. deux dalles qui glissent d'un bord à l'autre */
  const d1=pave(57,0,2.6,2.6,10.5,9.7,or_()),d2=pave(66,0,2.6,2.6,7.5,6.7,or_());
  anim.push((dt,T)=>{bouger(d1,57,Math.sin(T*.8)*7);bouger(d2,66,-Math.sin(T*.8+.6)*7)});
  /* 4. pierres qui s'enfoncent quand on s'y pose */
  [[71.5,1.5,4.6],[76.5,-1.5,3],[81.5,.5,1.6]].forEach(([u,v,top])=>{const o=pierre(u,v,2.3,top,top-5,braise());o.e=0;
    anim.push(dt=>{if(surDessus(o))o.e=Math.max(o.e,.001);if(o.e>0){o.e+=dt;if(o.e>4.2)o.e=0}
      const k=o.e<1?0:o.e<2.7?(o.e-1)*2.6:o.e<3.4?4.42:Math.max(0,4.42*(1-(o.e-3.4)/.8));bouger(o,u,v,top-k)})});
  pierre(86.6,0,1.9,1.2,-3);   /* une pierre sûre au bord du tourbillon, pour attendre la ronde sans s'enfoncer */
  /* 5. le tourbillon : quatre pierres en ronde, un geyser au milieu */
  const ronde=[0,1,2,3].map(i=>pierre(TOUR.u-9,0,2.5,1,-2.5));
  anim.push((dt,T)=>{ronde.forEach((o,i)=>{const a=T*.42+i*PI/2;bouger(o,TOUR.u-Math.cos(a)*9,Math.sin(a)*9);o.m.rotation.y=-a});tourb.rotation.y=T*1.1});
  portes.ronde=ronde;
  const gey=new THREE.Mesh(new THREE.CylinderGeometry(1.3,2.2,1,8,1,true),feuMat(3,1.3,.3,{transparent:true,opacity:.85,side:THREE.DoubleSide}));{const c=W(TOUR.u,0);gey.position.set(c[0],Ly-4,c[1])}poser(gey);
  anim.push((dt,T)=>{const ph=(T%5)/5,h=ph<.55?0:Math.sin((ph-.55)/.45*PI)*13;gey.visible=h>.2;gey.scale.set(1,Math.max(h+5,.01),1);gey.position.y=Ly-5+(h+5)/2;gey.userData.h=h});
  dangers.push(()=>{const c=W(TOUR.u,0);return gey.userData.h>1&&Math.hypot(P.x-c[0],P.z-c[1])<2.6&&P.y<Ly+gey.userData.h});
  /* 6. pierres de sortie, et les boules de feu qui sautent entre elles */
  portes.sortie=pierre(118.5,0,2.4,1,-3);pierre(125.5,0,2.4,1,-3);
  [[122,0,0],[129.3,0,1.4]].forEach(([u,v,ph])=>{const b=new THREE.Mesh(new THREE.IcosahedronGeometry(1.05,1),feuMat(3.2,1.5,.35));poser(b);const p=W(u,v);
    /* la boule bondit pendant 1,5 s, puis reste 1,3 s sous la lave : c'est le moment de passer */
    anim.push((dt,T)=>{const t=((T+ph)%2.8)/2.8,y=t<.54?Ly-2+Math.sin(t/.54*PI)*9:Ly-3;b.position.set(p[0],y,p[1]);b.rotation.x=T*3;b.scale.setScalar(1+.12*Math.sin(T*20))});
    boules.push(b);dangers.push(()=>Math.hypot(P.x-b.position.x,P.y+.9-b.position.y,P.z-b.position.z)<1.6)});
  portes.dep=dep;portes.arr=arr;

  /* le ciel de l'arrivée : le prénom en lettres de feu, et des gerbes d'étincelles */
  {const c=document.createElement('canvas');c.width=1024;c.height=320;const m=new THREE.Mesh(new THREE.PlaneGeometry(250,78),new THREE.MeshBasicMaterial({map:new THREE.CanvasTexture(c),transparent:true,depthWrite:false,fog:false,color:new THREE.Color(1.3,1.15,.95),side:THREE.DoubleSide}));
    m.material.map.generateMipmaps=false;m.material.map.minFilter=THREE.LinearFilter;   /* réécrite pendant quatre secondes : pas de mipmaps à refaire */
    m.visible=false;m.renderOrder=20;poser(m);ciel={m,c,g:c.getContext('2d'),k:-1}}
  {const N=240,pos=new Float32Array(N*3),col=new Float32Array(N*3),g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.BufferAttribute(pos,3));g.setAttribute('color',new THREE.BufferAttribute(col,3));
    const pts=new THREE.Points(g,new THREE.PointsMaterial({size:3.4,vertexColors:true,transparent:true,depthWrite:false,blending:THREE.AdditiveBlending,fog:false}));pts.frustumCulled=false;pts.visible=false;poser(pts);
    feux={pts,pos,col,N,v:new Float32Array(N*3),vie:new Float32Array(N),n:0,t:0}}
  flash=document.createElement('div');flash.style.cssText='position:fixed;inset:0;z-index:40;pointer-events:none;opacity:0;background:radial-gradient(circle,rgba(255,150,30,.55),rgba(190,30,0,.9));transition:opacity .5s';document.body.appendChild(flash);
  if(typeof CULL!=='undefined')CULL.dirty=true;
  return true}

/* ---------- le prénom dans le ciel : il s'écrit de gauche à droite ---------- */
function ecrireCiel(k){const g=ciel.g,c=ciel.c,q=Math.round(k*100);if(q===ciel.k)return;ciel.k=q;g.clearRect(0,0,c.width,c.height);g.save();
  g.beginPath();g.rect(0,0,c.width*k,c.height);g.clip();
  g.font='700 250px "Caveat","Segoe Script","Brush Script MT",cursive';g.textAlign='center';g.textBaseline='middle';g.lineJoin='round';
  g.lineWidth=44;g.strokeStyle='rgba(58,10,2,.82)';g.strokeText(PRENOM,c.width/2,c.height/2+6);   /* liseré sombre : lisible même devant un ciel clair */
  g.shadowColor='rgba(255,120,20,.95)';g.shadowBlur=30;g.lineWidth=24;g.strokeStyle='rgba(255,96,16,.9)';g.strokeText(PRENOM,c.width/2,c.height/2+6);
  g.shadowBlur=0;g.lineWidth=9;g.strokeStyle='#fff3c4';g.strokeText(PRENOM,c.width/2,c.height/2+6);g.fillStyle='#ffd35a';g.fillText(PRENOM,c.width/2,c.height/2+6);g.restore();
  /* la plume de feu, au bout du trait */
  if(k<1){const x=c.width*k,gr=g.createRadialGradient(x,c.height/2,0,x,c.height/2,60);gr.addColorStop(0,'rgba(255,255,230,1)');gr.addColorStop(1,'rgba(255,160,40,0)');g.fillStyle=gr;g.fillRect(x-60,0,120,c.height)}
  ciel.m.material.map.needsUpdate=true}
function gerbe(x,y,z,teinte){const F=feux;for(let i=0;i<40;i++){const j=F.n=(F.n+1)%F.N,a=Math.random()*TAU,b=Math.acos(2*Math.random()-1),s=9+Math.random()*9;
  F.pos[j*3]=x;F.pos[j*3+1]=y;F.pos[j*3+2]=z;F.v[j*3]=Math.sin(b)*Math.cos(a)*s;F.v[j*3+1]=Math.cos(b)*s+4;F.v[j*3+2]=Math.sin(b)*Math.sin(a)*s;F.vie[j]=1.6+Math.random()*.8;
  const c=[[3,1.6,.4],[3,.6,.3],[1,2.4,3],[2.6,2.6,.8],[2.4,.8,2.6]][teinte%5];F.col[j*3]=c[0];F.col[j*3+1]=c[1];F.col[j*3+2]=c[2]}}
function majFeux(dt){const F=feux;let vivant=false;for(let j=0;j<F.N;j++){if(F.vie[j]<=0){F.pos[j*3+1]=-9999;continue}vivant=true;F.vie[j]-=dt;F.v[j*3+1]-=7*dt;for(let k=0;k<3;k++)F.pos[j*3+k]+=F.v[j*3+k]*dt;
    if(F.vie[j]<.6){const f=Math.pow(.02,dt);F.col[j*3]*=f;F.col[j*3+1]*=f;F.col[j*3+2]*=f}}
  F.pts.visible=vivant;F.pts.geometry.attributes.position.needsUpdate=true;F.pts.geometry.attributes.color.needsUpdate=true}

/* ---------- sons ---------- */
function son(f){if(typeof AX==='undefined'||!AX||!soundOn)return;try{f(AX.currentTime)}catch(_){}}
const sonChute=()=>son(t=>{[330,247,185,123].forEach((f,i)=>note(t+i*.07,f,SIN,.25,.09));if(typeof perc==='function')perc(t,'t',1)});
const sonBravo=()=>son(t=>{[0,4,7,12,7,12,16,19,24].forEach((s,i)=>note(t+i*.13,392*Math.pow(2,s/12),SIN,.7,.1))});

/* ---------- le jeu ---------- */
function auDepart(){const p=site.W(-2,0);P.x=p[0];P.z=p[1];P.y=Ly+1.2;P.vy=0;P.g=true;P.saut2=2;P.yaw=site.a;P.face=site.a;P.auto=0;P.sp=0;P.px=P.x;P.pz=P.z;if(typeof camInit!=='undefined')camInit=false}
function chute(quoi){etat.chutes++;etat.portes={};auDepart();sonChute();
  flash.style.transition='none';flash.style.opacity='1';requestAnimationFrame(()=>requestAnimationFrame(()=>{flash.style.transition='opacity .7s';flash.style.opacity='0'}));
  toast('Le parcours de lave',quoi,'Retour au départ. Chute n° '+etat.chutes+'.')}
const uv=()=>{const dx=P.x-site.x0,dz=P.z-site.z0;return[dx*site.sa+dz*site.ca,dx*site.ca-dz*site.sa]};
const duree=s=>Math.floor(s/60)+' min '+String(Math.floor(s%60)).padStart(2,'0')+' s';
function arriver(){etat.fini=etat.t;etat.fete=.001;etat.parti=false;sonBravo();
  toast('Parcours de lave réussi','Bravo '+PRENOM+' !','Temps : '+duree(etat.t)+' · '+(etat.chutes?etat.chutes+' chute'+(etat.chutes>1?'s':''):'sans une seule chute'));
  if(typeof toastT!=='undefined')toastT=3.2;   /* le billet s'efface vite : le ciel est à lire */
  try{const m=+localStorage.getItem('mz-lave-record')||0;if(!m||etat.t<m)localStorage.setItem('mz-lave-record',etat.t.toFixed(1))}catch(_){}}
function apresMove(dt){if(!site||mode!=='monde'||!started)return;const[u,v]=uv();
  if(u<-60||u>LEN+60||Math.abs(v)>90){if(etat.fete){etat.fete=0;ciel.m.visible=false;for(let j=0;j<feux.N;j++)feux.vie[j]=0;feux.pts.visible=false}return}   /* parti ailleurs en pleine fête : on range le ciel */
  const dedans=u>5&&u<LEN-13&&Math.abs(v)<LARG;
  /* accueil, départ du chrono */
  if(!etat.vu&&u>-8&&u<6&&Math.abs(v)<LARG&&P.y>Ly+.8){etat.vu=true;toast('Le parcours de lave','Traversez le lac jusqu\'aux deux flammes','Sauter, puis encore en l\'air : double saut, triple saut. Toucher la lave ramène ici.')}
  if(!etat.parti&&!etat.fete&&dedans&&u<20){etat.parti=true;etat.t=0;etat.portes={}}
  if(etat.parti)etat.t+=dt;
  /* les portes : la tour des trois sauts, la ronde du tourbillon */
  /* (par la progression le long du lac, pas par la pierre touchée : un grand saut par-dessus compte aussi ; seul le tour par le bord ne compte pas) */
  if(etat.parti&&dedans){if(u>47.5)etat.portes.tour=1;if(u>TOUR.u)etat.portes.ronde=1}
  /* la lave et les feux */
  if(!etat.fete){if(dedans&&P.y<Ly+.2){chute(Math.hypot(u-TOUR.u,v)<TOUR.r?'Avalé par le tourbillon !':'Dans la lave !');return}
    for(const d of dangers)if(d()){chute('Brûlé !');return}}
  /* l'arrivée */
  if(etat.parti&&u>LEN-13&&surDessus(portes.arr)){if(etat.portes.tour&&etat.portes.ronde)arriver();else{etat.parti=false;toast('Le parcours de lave','Il faut passer par le lac','La tour des trois sauts et la ronde du tourbillon comptent.')}}
  /* la fête : sauts de joie, prénom dans le ciel, gerbes */
  if(etat.fete){etat.fete+=dt;const f=etat.fete;
    if(f<11&&P.g){P.vy=9.5+Math.random()*2;P.g=false;P.saut2=0;hero.userData.flip=1;hero.userData.vrille=Math.random()<.35?1:0;P.face+=PI/2;son(t=>note(t,[523,659,784,1047][(f*2|0)%4],SIN,.15,.05))}
    const p=site.W(LEN+150,0),m=ciel.m;m.visible=true;m.position.set(p[0],Ly+40,p[1]);m.lookAt(P.x,Ly+10,P.z);
    if(f<8){P.yaw+=(((site.a-P.yaw)%TAU+TAU+PI)%TAU-PI)*Math.min(1,dt*2.5);P.pitch+=(.06-P.pitch)*Math.min(1,dt*2.5)}   /* la caméra se tourne vers le ciel où le prénom s'écrit */
    ecrireCiel(clamp((f-2.6)/4,0,1));m.material.opacity=f>34?Math.max(0,1-(f-34)/4):1;
    feux.t-=dt;if(f<30&&feux.t<=0){feux.t=.35+Math.random()*.4;const q=site.W(LEN+90+Math.random()*40,(Math.random()-.5)*190);gerbe(q[0],Ly+25+Math.random()*60,q[1],(Math.random()*5)|0)}
    if(f>38){etat.fete=0;m.visible=false;etat.chutes=0}}
  if(feux.pts.visible||etat.fete)majFeux(dt)}
function avantMove(dt,T){if(!site)return;
  const dx=P.x-site.x0-site.sa*LEN/2,dz=P.z-site.z0-site.ca*LEN/2;if(dx*dx+dz*dz>700*700)return;
  for(const f of anim)f(dt,T);
  texLave.offset.set(T*.012,Math.sin(T*.11)*.06);texLave2.offset.set(-T*.02,T*.017);
  /* la couleur de la lave suit le niveau de la zone : rouille vers −7, or vers +7 */
  const k=clamp((Z.lv||0)/7,-1,1),b=1+.1*Math.sin(T*1.7);matLave.color.setRGB((1.5+.25*k)*b,(1.1+.5*Math.max(k,0)+.45*Math.min(k,0))*b,(.9+.2*Math.max(k,0)+.5*Math.min(k,0))*b)}

/* ---------- branchements ---------- */
Z=hote();
let pret=false;
if(construite(Z)){try{pret=construire()}catch(e){console.log('parcours de lave :',e);pret=false}}
if(pret){let T=0;const _moveLave=move;
  /* l'horloge du parcours avance avec le jeu : en pause (menu), dalles et boules de feu s'arrêtent aussi */
  move=function(dt){T+=dt;try{avantMove(dt,T)}catch(e){console.log('parcours de lave :',e)}_moveLave(dt);if(dt>0)try{apresMove(dt)}catch(e){console.log('parcours de lave :',e)}}}
/* aller au départ du parcours (depuis le menu, ou au réveil d'un voyage de région) */
function allerAuParcours(){if(pret){auDepart();etat.vu=false;toMonde();return}
  if(!Z)return;
  if(construite(Z)){toMonde();toast('Le parcours de lave','Pas de place ici','La zone est trop accidentée pour y poser le lac de lave.');return}   /* la zone est là mais aucun endroit ne convient : pas de voyage en boucle */
  try{localStorage.setItem('mz-lave-aller','1')}catch(_){}toMonde();voyagerRegion(Z.c,'jeu')}
window.lavePropose=function(){if(!Z||(construite(Z)&&!pret))return null;const nom=(typeof ficheZone==='function'&&ficheZone(Z.id)||Z.info||Z.d||{}).nom||'zone de volcan';
  return{l:'Le parcours de lave',ic:'♨',d:String(nom).split(',')[0]+(pret?'':' · voyage'),go:allerAuParcours}};
(function reveil(){let v=null;try{v=localStorage.getItem('mz-lave-aller')}catch(_){}if(!v)return;
  if(!pret){try{localStorage.removeItem('mz-lave-aller')}catch(_){}return}
  /* tout de suite si la partie a déjà repris (avant la première image, sinon l'ancienne position peut relancer un voyage) */
  if(started){try{localStorage.removeItem('mz-lave-aller')}catch(_){}auDepart();etat.vu=false;S.pos=[P.x,P.z,P.yaw];return}
  let n=0;const id=setInterval(()=>{if(++n>240){clearInterval(id);return}if(started&&mode==='monde'){clearInterval(id);try{localStorage.removeItem('mz-lave-aller')}catch(_){}auDepart();etat.vu=false}},250)})();
/* le fusil laser d'Arnaud ne creuse pas sous la cuve du parcours */
window.laveDedans=function(x,z){if(!pret||!site)return false;const dx=x-site.x0,dz=z-site.z0,u=dx*site.sa+dz*site.ca,v=dx*site.ca-dz*site.sa;return u>-45&&u<LEN+40&&Math.abs(v)<LARG+16};
if(window.MZ)window.MZ.lave={get pret(){return pret},get site(){return site},get Ly(){return Ly},etat,portes,plats,boules,aller:allerAuParcours,get zone(){return Z&&Z.id},chute:()=>chute('Test'),arriver:()=>{etat.portes={tour:1,ronde:1};arriver()}};
})();
