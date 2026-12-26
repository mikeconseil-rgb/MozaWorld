'use strict';
/* MozaWorld, démo « Cinq Tuiles ». Noyau : mosaïque, terrain, ciel, météo, rendu, physique du héros. */
const PI=Math.PI,TAU=PI*2,D2R=PI/180,SC=4,L=100*SC; /* SC : agrandissement des tuiles (arête 100 m → 400 m ; 2.4 : +50 % à la demande du 17 nov. ; 2.6 : +33 % à la demande du 18 nov., « zones plus grandes ») */
const clamp=(x,a,b)=>x<a?a:x>b?b:x,lerp=(a,b,t)=>a+(b-a)*t;
const sst=(a,b,x)=>{x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x)};
let _s=20261110;const rnd=()=>{_s=(_s*1664525+1013904223)>>>0;return _s/4294967296},rr=(a,b)=>a+(b-a)*rnd();
const hash=(x,y)=>{const n=Math.sin(x*127.1+y*311.7)*43758.5453;return n-Math.floor(n)};
function vnoise(x,y){const xi=Math.floor(x),yi=Math.floor(y),xf=x-xi,yf=y-yi,u=xf*xf*(3-2*xf),v=yf*yf*(3-2*yf);
  return lerp(lerp(hash(xi,yi),hash(xi+1,yi),u),lerp(hash(xi,yi+1),hash(xi+1,yi+1),u),v)}
const fbm=(x,y)=>vnoise(x,y)*.5+vnoise(x*2.03+7,y*2.03+3)*.25+vnoise(x*4.1+1,y*4.1+9)*.15+vnoise(x*8.2,y*8.2)*.1;
const N1=(x,z)=>fbm(x*.012,z*.012),N2=(x,z)=>fbm(x*.09+40,z*.09+17),N3=(x,z)=>Math.abs(fbm(x*.03+91,z*.03+55)-.5)*2;
const LIN=h=>{const c=new THREE.Color(h).convertSRGBToLinear();return[c.r,c.g,c.b]};
const KX=n=>n===5?[-7,-4,0,4,7]:[-7,0,7];
function ramp(...hex){const k=hex.map(LIN),xs=KX(k.length);
  return(lv,o)=>{let i=0;while(i<xs.length-2&&lv>xs[i+1])i++;const t=clamp((lv-xs[i])/(xs[i+1]-xs[i]),0,1),a=k[i],b=k[i+1];
    o[0]=lerp(a[0],b[0],t);o[1]=lerp(a[1],b[1],t);o[2]=lerp(a[2],b[2],t);return o}}
function nramp(...v){const xs=KX(v.length);return lv=>{let i=0;while(i<xs.length-2&&lv>xs[i+1])i++;return lerp(v[i],v[i+1],clamp((lv-xs[i])/(xs[i+1]-xs[i]),0,1))}}
const tc=[0,0,0],tc2=[0,0,0];
const mix3=(o,a,b,t)=>{o[0]=lerp(a[0],b[0],t);o[1]=lerp(a[1],b[1],t);o[2]=lerp(a[2],b[2],t);return o};

/* ---------- Mosaïque : un décagone et quatre tuiles posées sur quatre de ses arêtes ---------- */
const R10=L/(2*Math.sin(18*D2R)),VX=[];
for(let k=0;k<10;k++)VX.push([R10*Math.cos((-162+36*k)*D2R),R10*Math.sin((-162+36*k)*D2R)]);
function walk(a,b,angs){const pts=[a,b];let d=Math.atan2(b[1]-a[1],b[0]-a[0]),p=b;
  for(const al of angs){d+=(180-al)*D2R;p=[p[0]+L*Math.cos(d),p[1]+L*Math.sin(d)];pts.push(p)}return pts}
const inPoly=(P,x,z)=>{let c=false;for(let i=0,j=P.length-1;i<P.length;j=i++){const a=P[i],b=P[j];
  if((a[1]>z)!==(b[1]>z)&&x<(b[0]-a[0])*(z-a[1])/(b[1]-a[1])+a[0])c=!c}return c};
const dSeg=(x,z,a,b)=>{const dx=b[0]-a[0],dz=b[1]-a[1],t=clamp(((x-a[0])*dx+(z-a[1])*dz)/(dx*dx+dz*dz),0,1);return Math.hypot(x-a[0]-dx*t,z-a[1]-dz*t)};
const dPoly=(P,x,z)=>{let m=1e9;for(let i=0;i<P.length;i++)m=Math.min(m,dSeg(x,z,P[i],P[(i+1)%P.length]));return m};
const ZN=[];
function zone(id,poly,axFn){const c=[0,0];for(const p of poly){c[0]+=p[0]/poly.length;c[1]+=p[1]/poly.length}
  const ax=axFn?axFn(poly,c):Math.atan2(c[1],c[0]),Z={id,i:ZN.length,poly,c,ax,cs:Math.cos(ax),sn:Math.sin(ax),lv:0,lvT:0,verts:[],
    loc(x,z){const dx=x-c[0],dz=z-c[1];return[dx*this.cs+dz*this.sn,-dx*this.sn+dz*this.cs]},
    w(u,v){return[c[0]+u*this.cs-v*this.sn,c[1]+u*this.sn+v*this.cs]},
    gh(u,v,lv){const p=this.w(u,v);return groundZ(this,p[0],p[1],lv)},
    inside(u,v,m){const p=this.w(u,v);return inPoly(poly,p[0],p[1])&&dPoly(poly,p[0],p[1])>(m||0)},
    update(){},tick(){}};
  ZN.push(Z);return Z}
const CIT=zone('CIT',VX,()=>-PI/2);
const ANT=zone('ANT',walk(VX[1],VX[0],[72,216,72,72]));
const RES=zone('RES',walk(VX[2],VX[1],[144,72,144,144]));
const MAR=zone('MAR',walk(VX[3],VX[2],[72,108]),P=>Math.atan2(P[3][1]-P[1][1],P[3][0]-P[1][0]));
const DON=zone('DON',walk(VX[4],VX[3],[108,108,108]));
/* 2.0 : la carte s'agrandit, tuiles Girih exactes autour des cinq zones (carte.js, zonesplus.js) */
/* 2.15 (zones en série, 19 nov.) : le monde entier est connu (ZW, toutes les tuiles), mais seule une RÉGION autour du héros est construite (ZN).
   Une région = les tuiles dont le centre est à moins de REG_R du centre de région. Quand le héros entre dans une tuile à plus de REG_IN
   de ce centre, on enregistre et on recharge la page centrée sur cette tuile (voyage, voir main.js). Les cinq zones d'origine restent
   toujours dans ZN (beaucoup de code les nomme), mais hors de la grille de terrain quand la région est loin. */
const REG_R=1700,REG_IN=1300;
/* 2.54.2 (29 nov., « le jeu plante direct sur Xbox… mémoire graphique » au chargement) : venir du lutrin vers une zone lointaine
   coûtait deux démarrages complets de la 3D en quelques secondes (l'ancienne région, puis un voyage et un rechargement vers la
   bonne). Sur la Xbox, ce second démarrage trouve souvent la carte graphique encore occupée. Ici, avant de construire la région,
   on lit la zone visée par le lutrin (mz-aller) et on se place tout de suite dans sa région : un seul démarrage. */
(()=>{try{const id=localStorage.getItem('mz-aller');if(!id||localStorage.getItem('mz-aller-v')||!localStorage.getItem('mz-tv-1'))return;
  let c=null;const z=ZN.find(Z=>Z.id===id);if(z)c=z.c;
  else{const d=(typeof CARTE_PLUS!=='undefined'?CARTE_PLUS:[]).find(d=>d.id===id);if(d&&d.poly&&d.poly.length){c=[0,0];for(const p of d.poly){c[0]+=p[0]*SC/2/d.poly.length;c[1]+=p[1]*SC/2/d.poly.length}}}
  if(!c)return;let r=[0,0];try{const j=JSON.parse(localStorage.getItem('mz-region')||'null');if(j&&isFinite(j[0])&&isFinite(j[1]))r=j}catch(_){}
  if(Math.hypot(c[0]-r[0],c[1]-r[1])<REG_IN)return;   /* déjà dans la bonne région */
  localStorage.setItem('mz-region',JSON.stringify([Math.round(c[0]),Math.round(c[1])]));localStorage.setItem('mz-aller-v','1')}catch(_){}})();
const REGION=(()=>{let c=[0,0];try{const j=JSON.parse(localStorage.getItem('mz-region')||'null');if(j&&isFinite(j[0])&&isFinite(j[1]))c=[+j[0],+j[1]]}catch(_){}return{c}})();
const dReg=c=>Math.hypot(c[0]-REGION.c[0],c[1]-REGION.c[1]);
for(const Z of ZN)Z.reg=dReg(Z.c)<REG_R+400;
const ZW=ZN.slice();
/* les 16 zones de la 2.0 (en tête de CARTE_PLUS) restent toutes construites dans la région d'origine */
const REG_ORIG=dReg([0,0])<1;let iPlus=0;
for(const d of (typeof CARTE_PLUS!=='undefined'?CARTE_PLUS:[])){const ancienne=iPlus++<16;const poly=d.poly.map(p=>[p[0]*SC/2,p[1]*SC/2]);
  const c=[0,0];for(const p of poly){c[0]+=p[0]/poly.length;c[1]+=p[1]/poly.length}
  if(dReg(c)<REG_R||(REG_ORIG&&ancienne&&!(typeof MONDE!=='undefined'&&MONDE))){   /* 2.54.1 : dans un monde généré, ces 16 zones sont éparpillées à 5-9 km : les forcer dans la région gonflait le sol de 1 à 14 millions de sommets (chargement de plusieurs minutes, 1,4 Go, plantages sur Xbox) */
    const Z=zone(d.id,poly);Z.mod=d.mod;Z.d=d;Z.plus=true;Z.reg=true;ZW.push(Z)}
  else ZW.push({id:d.id,mod:d.mod,d,plus:true,logique:true,poly,c,lv:0,lvT:0})}
const ZWB=Object.fromEntries(ZW.map(Z=>[Z.id,Z]));
/* Décision du 20 nov. (1 a) : d'ici le 28, hordes, rivaux, pacte, siège, caravanes et lois ne jouent que dans la région de départ.
   Loin d'elle, le monde sauvage et les maisons attendent votre retour : leurs échéances sont repoussées d'un cycle à chaque cycle (mondeAttend, economie.js). */
const mondeIci=()=>typeof MONDE!=='undefined'&&MONDE?dReg(DEP_C())<1:REG_ORIG;   /* 2.49 : dans un monde généré, « ici » = la région de votre fleur */
/* 2.27.2 : nom et fiche d'une zone, même hors de la région chargée (ZB ne contient que la région) */
const zI=id=>{let Z=null;try{Z=ZB[id]}catch(_){}Z=Z||ZWB[id];return(Z&&Z.info)||{nom:String(id),sur:"",pm:"Pénurie",pp:"Abondance",pal:["","","","",""]}};
/* 2.54.1 : boîte englobante de chaque zone, pour écarter vite les zones lointaines (le sol d'un million de sommets en dépendait au démarrage) */
const zBB=Z=>Z._bb||(Z._bb=(()=>{let a=1e9,b=-1e9,c=1e9,d=-1e9;for(const p of Z.poly){if(p[0]<a)a=p[0];if(p[0]>b)b=p[0];if(p[1]<c)c=p[1];if(p[1]>d)d=p[1]}return[a,b,c,d]})());
const zoneAt=(x,z)=>{for(let n=0;n<ZN.length;n++){const Z=ZN[n],B=Z._bb||zBB(Z);if(x<B[0]||x>B[1]||z<B[2]||z>B[3])continue;if(inPoly(Z.poly,x,z))return Z}return null};
/* distance au bord de zone le plus proche, plafonnée à cap (les zones dont la boîte est plus loin que cap sont sautées) */
const zDist=(x,z,cap)=>{let d=cap;for(let n=0;n<ZN.length;n++){const Q=ZN[n],B=Q._bb||zBB(Q),ex=Math.max(B[0]-x,0,x-B[1]),ez=Math.max(B[2]-z,0,z-B[3]);if(ex>=d||ez>=d||ex*ex+ez*ez>=d*d)continue;const e=dPoly(Q.poly,x,z);if(e<d)d=e}return d};
function groundZ(Z,x,z,lv){const d=dPoly(Z.poly,x,z),q=Z.loc(x,z);return Z.h(q[0],q[1],lv===undefined?Z.lv:lv,N1(x,z),N2(x,z),N3(x,z),x,z)*sst(0,16,d)}
/* 2.60 : cratères du fusil laser d'Arnaud (arnaud.js). CRAT : sommet du sol → profondeur creusée (m). creux() relit la profondeur
   entre les sommets, sur les mêmes triangles que le sol dessiné : on marche exactement dans le trou qu'on voit. Vide = aucun coût. */
const CRAT=new Map();
function creux(x,z){const fi=(x-X0)/CELL,fj=(z-Z0)/CELL,i=Math.floor(fi),j=Math.floor(fj);if(i<0||j<0||i>=GW-1||j>=GH-1)return 0;
  const k=j*GW+i,a=CRAT.get(k)||0,b=CRAT.get(k+1)||0,c=CRAT.get(k+GW)||0,d=CRAT.get(k+GW+1)||0;if(!(a||b||c||d))return 0;const u=fi-i,v=fj-j;
  if((i+j)&1)return u+v<=1?a+u*(b-a)+v*(c-a):d+(1-u)*(c-d)+(1-v)*(b-d);
  return v>=u?a+v*(c-a)+u*(d-c):a+u*(b-a)+v*(d-b)}
const ground=(x,z)=>{const Z=zoneAt(x,z);if(!Z)return -30;
  const fin=Z.solVallon&&Z.solVallon(x,z);
  return fin===undefined?groundZ(Z,x,z)-(CRAT.size?creux(x,z):0):fin};

/* ---------- Rendu ---------- */
const canvas=document.getElementById('vue');
/* 22 nov. (plantage au voyage sur Xbox : « Error creating WebGL context » au rechargement). La carte graphique de la page
   précédente n'est pas toujours rendue à temps : au lieu de s'arrêter sur l'erreur, on réessaie après un court délai
   (jusqu'à 4 fois, de plus en plus long), puis la qualité est baissée pour la séance. */
/* 22 nov. soir (« l'écran de chargement boucle sur Voyage ») : garde ferme contre les rechargements en chaîne. Tout
   rechargement automatique (voyage, contexte perdu, nouvel essai de la carte graphique) passe par rechargeAutorisee() :
   au plus 6 en 2 minutes. Au-delà, plus de rechargement : un message clair reste à l'écran, la qualité est baissée. */
function rechargeAutorisee(){let L=[];try{L=JSON.parse(sessionStorage.getItem('mz-recharges')||'[]')}catch(_){}const n=Date.now();L=L.filter(t=>n-t<120000);
  if(L.length>=6)return false;L.push(n);try{sessionStorage.setItem('mz-recharges',JSON.stringify(L))}catch(_){}return true}
function arretBoucle(pourquoi){try{sessionStorage.removeItem('mz-recharges');sessionStorage.removeItem('mz-gl-essai');
    localStorage.setItem('mz-tv-q2','0')}catch(_){}
  const vo=document.getElementById('voyage');if(vo){vo.hidden=false;vo.classList.add('on');const b=vo.querySelector('b'),sp=vo.querySelector('span');
    if(b)b.textContent='La Xbox manque de mémoire graphique';
    if(sp)sp.textContent='Le jeu a dû se recharger plusieurs fois de suite ('+pourquoi+'). Quittez Edge complètement (bouton Xbox, Edge sélectionné, bouton ≡ Menu, Quitter) ou redémarrez la console, puis rouvrez le jeu : votre partie est enregistrée et la qualité est passée à « Fluide ».'}
  const v=document.getElementById('seuil-ver');if(v)v.textContent='Carte graphique indisponible : quittez Edge puis rouvrez le jeu'}
let GL_ESSAIS=0;try{GL_ESSAIS=+sessionStorage.getItem('mz-gl-essai')||0}catch(_){}
const renderer=(()=>{try{const r=new THREE.WebGLRenderer({canvas,antialias:false,powerPreference:'high-performance'});
    try{sessionStorage.removeItem('mz-gl-essai')}catch(_){}return r}
  catch(e){if(GL_ESSAIS<4&&rechargeAutorisee()){try{sessionStorage.setItem('mz-gl-essai',String(GL_ESSAIS+1))}catch(_){}
      const v=document.getElementById('seuil-ver');if(v)v.textContent='La carte graphique se libère… nouvel essai ('+(GL_ESSAIS+1)+' sur 4)';
      const vo=document.getElementById('voyage');if(vo){vo.hidden=false;vo.classList.add('on')}
      setTimeout(()=>location.reload(),2500*(GL_ESSAIS+1));   /* 2,5 s, 5 s, 7,5 s, 10 s : Edge sur Xbox met du temps à rendre la mémoire */throw new Error('Nouvel essai de la carte graphique')}
    arretBoucle('la carte graphique refuse de démarrer');throw new Error('Nouvel essai de la carte graphique : arrêt')}})();
/* Version télé : on rend l'image à une largeur fixe (QUAL.w) puis la télé l'agrandit. Trois réglages, ajustés seuls si l'image saccade. */
const QUALS=[{nom:'Fluide',w:800,sh:0,ms:0},{nom:'Équilibrée',w:1060,sh:1024,ms:0},{nom:'Belle',w:1400,sh:2048,ms:4},{nom:'Splendide',w:1920,sh:2048,ms:4}];
/* 2.34 : téléphone (écran tactile, pas de manette) : « Équilibrée » par défaut, prudent pour la mémoire graphique */
const TACTILE=!window.Android&&!/xbox/i.test(navigator.userAgent)&&(matchMedia('(pointer:coarse)').matches||/[?&]tactile=1/.test(location.search));
/* 2.41.2 : ?qualite=fluide (ou equilibree, belle, splendide) dans l'adresse impose la qualité et la garde (Xbox qui plante avant d'atteindre le menu) */
try{const qp=(location.search.match(/[?&]qualite=([a-zA-Zéè]+)/)||[])[1];if(qp){const n=x=>x.normalize('NFD').replace(/[\u0300-\u036f]/g,'').toLowerCase(),i=QUALS.findIndex(q=>n(q.nom).startsWith(n(qp).slice(0,4)));if(i>=0)localStorage.setItem('mz-tv-q2',String(i))}}catch(_){}
let QI=window.Android?0:TACTILE?1:2;try{const q=localStorage.getItem('mz-tv-q2');if(q!==null&&+q>=0&&+q<QUALS.length)QI=+q}catch(_){}
/* 6 déc. (« ça plante vraiment partout… baisse encore la RAM utilisée », Xbox) : sur la console, « Fluide » par défaut et
   « Équilibrée » au plus (Belle et Splendide coûtaient 50 à 90 Mo de mémoire graphique de plus). Nouvelle clé pour oublier l'ancien choix. */
const XB_Q=/xbox/i.test(navigator.userAgent)||/[?&](xbox|leger)=1/.test(location.search);
if(XB_Q){QI=0;try{const q=localStorage.getItem('mz-xbox-q');if(q==='1')QI=1;const qp=/[?&]qualite=([a-zA-Zéè]+)/.test(location.search)&&+localStorage.getItem('mz-tv-q2');if(qp===1)QI=1}catch(_){}}
if(GL_ESSAIS>=2&&QI>0)QI=0;   /* 22 nov. : après deux essais ratés de la carte graphique, « Fluide » pour la séance (2.41.2) */   /* 2.5 : le web part en « Belle » (la Xbox est fluide) ; nouvelle clé pour ne pas garder l'ancien réglage baissé */
const QUAL=()=>QUALS[QI];
/* Après une perte du contexte, limiter le prochain démarrage pendant 30 min. */
let gpuPrudent=false;
try{gpuPrudent=Number(localStorage.getItem('mz-gl-prudent'))>Date.now()}catch(_){}
if(gpuPrudent)QI=0;
function ratioRendu(w,h){
  const limite=QUAL().w;
  return Math.min(devicePixelRatio||1,limite/Math.max(320,w),Math.sqrt(limite*limite*.75/(w*h)))}
renderer.setPixelRatio(ratioRendu(Math.max(1,innerWidth),Math.max(1,innerHeight)));
renderer.shadowMap.enabled=QUAL().sh>0;renderer.shadowMap.type=THREE.PCFSoftShadowMap;
renderer.toneMapping=THREE.NoToneMapping;renderer.outputEncoding=THREE.LinearEncoding;
const scene=new THREE.Scene();scene.fog=new THREE.FogExp2(0x808080,.004);
const camera=new THREE.PerspectiveCamera(62,1,.3,2400);
const sun=new THREE.DirectionalLight(0xffffff,1);sun.castShadow=true;sun.shadow.mapSize.set(QUAL().sh||1024,QUAL().sh||1024);
Object.assign(sun.shadow.camera,{left:-120,right:120,top:120,bottom:-120,near:10,far:520});sun.shadow.bias=-.0006;sun.shadow.normalBias=.6;
scene.add(sun,sun.target);
const hemi=new THREE.HemisphereLight(0xffffff,0x444444,.8);scene.add(hemi);

/* Outils de géométrie */
const dummy=new THREE.Object3D(),UP=new THREE.Vector3(0,1,0),v3=new THREE.Vector3(),v3b=new THREE.Vector3(),colT=new THREE.Color();
const M=(hex,o)=>new THREE.MeshStandardMaterial(Object.assign({color:hex,roughness:.88,metalness:0,flatShading:true},o||{}));
function merge(parts){const pos=[],nor=[],col=[];
  for(const pr of parts){const g=pr[0].index?pr[0].toNonIndexed():pr[0],c=LIN(pr[1]===undefined?0xffffff:pr[1]),P=g.attributes.position.array,Nn=g.attributes.normal.array;
    for(let i=0;i<P.length;i++){pos.push(P[i]);nor.push(Nn[i])}for(let i=0;i<P.length/3;i++)col.push(c[0],c[1],c[2])}
  const g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.Float32BufferAttribute(pos,3));
  g.setAttribute('normal',new THREE.Float32BufferAttribute(nor,3));g.setAttribute('color',new THREE.Float32BufferAttribute(col,3));return g}
const box=(w,h,d,x,y,z,ry,rx,rz)=>{const g=new THREE.BoxGeometry(w,h,d);if(rx)g.rotateX(rx);if(rz)g.rotateZ(rz);if(ry)g.rotateY(ry);g.translate(x||0,y||0,z||0);return g};
const cyl=(rt,rb,h,n,x,y,z)=>{const g=new THREE.CylinderGeometry(rt,rb,h,n||8);g.translate(x||0,y||0,z||0);return g};
function IM(geo,mat,n,sh){const m=new THREE.InstancedMesh(geo,mat,n);m.castShadow=sh!==false;m.receiveShadow=true;m.frustumCulled=false;scene.add(m);return m}
function put(m,i,x,y,z,sx,sy,sz,ry,rx,rz){dummy.position.set(x,y,z);dummy.rotation.set(rx||0,ry||0,rz||0,'YXZ');
  if(sx===undefined)sx=1;dummy.scale.set(sx,sy===undefined?sx:sy,sz===undefined?sx:sz);dummy.updateMatrix();m.setMatrixAt(i,dummy.matrix)}
const tint=(m,i,c,k)=>{k=k===undefined?1:k;colT.setRGB(c[0]*k,c[1]*k,c[2]*k);m.setColorAt(i,colT)};
const done=m=>{m.instanceMatrix.needsUpdate=true;if(m.instanceColor)m.instanceColor.needsUpdate=true};
const mesh=(g,m,sh)=>{const o=new THREE.Mesh(g,m);o.castShadow=sh!==false;o.receiveShadow=true;scene.add(o);return o};
/* Texture de halo doux */
const halo=(()=>{const c=document.createElement('canvas');c.width=c.height=64;const g=c.getContext('2d'),r=g.createRadialGradient(32,32,0,32,32,32);
  r.addColorStop(0,'rgba(255,255,255,1)');r.addColorStop(.25,'rgba(255,255,255,.55)');r.addColorStop(1,'rgba(255,255,255,0)');g.fillStyle=r;g.fillRect(0,0,64,64);
  return new THREE.CanvasTexture(c)})();
function points(n,size,o){const g=new THREE.BufferGeometry(),P=new Float32Array(n*3).fill(-999),C=new Float32Array(n*3).fill(1);
  g.setAttribute('position',new THREE.BufferAttribute(P,3));g.setAttribute('color',new THREE.BufferAttribute(C,3));
  const m=new THREE.PointsMaterial(Object.assign({size,map:halo,vertexColors:true,transparent:true,depthWrite:false,blending:THREE.AdditiveBlending,sizeAttenuation:true},o||{}));
  if(m.blending===THREE.AdditiveBlending)m.fog=false;const p=new THREE.Points(g,m);p.frustumCulled=false;scene.add(p);p.P=P;p.C=C;
  p.up=()=>{g.attributes.position.needsUpdate=true;g.attributes.color.needsUpdate=true};return p}

const fogK=(x,y,z)=>{const d=scene.fog.density*Math.hypot(x-camera.position.x,y-camera.position.y,z-camera.position.z);return Math.exp(-d*d)};
/* ---------- Solides : plateformes où l'on monte, murs qui arrêtent ---------- */
const solids=[];
function sBox(Z,x,z,hx,hz,rot,y0,y1){const s={Z,t:0,x,z,hx,hz,cs:Math.cos(rot||0),sn:Math.sin(rot||0),y0,y1,on:true};solids.push(s);return s}
function sCyl(Z,x,z,r,y0,y1){const s={Z,t:1,x,z,r,y0,y1,on:true};solids.push(s);return s}
const inSolid=(s,x,z)=>{const dx=x-s.x,dz=z-s.z;if(s.t)return dx*dx+dz*dz<s.r*s.r;
  return Math.abs(dx*s.cs+dz*s.sn)<s.hx&&Math.abs(-dx*s.sn+dz*s.cs)<s.hz};
/* Escalier : une suite de marches entre deux points */
function stairs(Z,x0,z0,y0,x1,z1,y1,w,geoList,hex){const n=Math.max(1,Math.ceil(Math.abs(y1-y0)/.5)),rot=Math.atan2(z1-z0,x1-x0),len=Math.hypot(x1-x0,z1-z0)/n;
  const arr=[];for(let i=0;i<n;i++){const t=(i+.5)/n,x=lerp(x0,x1,t),z=lerp(z0,z1,t),y=lerp(y0,y1,(i+1)/n);
    arr.push(sBox(Z,x,z,len*.5+.25,w*.5,rot,y-.45,y));if(geoList)geoList.push([box(len+.3,.4,w,x,y-.2,z,-rot),hex])}return arr}

/* 21 nov. (plantages) : retirer un objet de la scène ET rendre la mémoire de ses géométries à la carte graphique (les matières sont partagées, on les garde) */
function liberer(o){if(!o)return;if(o.parent)o.parent.remove(o);o.traverse(m=>{if(m.geometry)m.geometry.dispose()})}
/* ---------- Secrets ---------- */
const secrets=[];
const secGeo=new THREE.OctahedronGeometry(.55),secMat=new THREE.MeshBasicMaterial({color:new THREE.Color(3.2,2.3,.9)});
function secret(Z,pos,titre,texte,cond){const m=new THREE.Mesh(secGeo,secMat);scene.add(m);
  const s={Z,pos:typeof pos==='function'?pos:()=>pos,titre,texte,cond:cond||(()=>true),m,found:false};
  /* 2.15 : clé stable du secret (régions) : « S<n> » pour les zones d'origine (toujours chargées), « S:<zone>:<n> » pour les autres */
  s.k=Z&&Z.plus?'S:'+Z.id+':'+secrets.filter(q=>q.Z===Z).length:'S'+secrets.length;secrets.push(s);return s}
const secHalo=points(32,7,{opacity:.8});

/* ---------- Terrain ---------- */
/* 21 nov. (plantages) : sur Xbox (ou ?xbox=1), maille de 5,4 m : 40 % de sommets en moins pour le sol de la région (le plus gros
   bloc de mémoire de la page, un million de sommets en 4,2 m). Edge sur Xbox manque de mémoire ; le PC garde 4,2 m. */
const SOL_LEGER=/xbox/i.test(navigator.userAgent)||/[?&](xbox|leger)=1/.test(location.search);
const CELL=SOL_LEGER?6.6:4.2; /* 6 déc. : 6,6 m sur Xbox (5,4 avant) : 1,5 fois moins de sommets au sol */ /* 2.6 : 4,2 m avec les zones agrandies, pour garder à peu près le même nombre de sommets */ /* version télé : maille de 3 m au lieu de 2 (2,2 fois moins de sommets) */let X0=1e9,X1=-1e9,Z0=1e9,Z1=-1e9;
for(const Z of ZN)if(Z.reg)for(const p of Z.poly){X0=Math.min(X0,p[0]);X1=Math.max(X1,p[0]);Z0=Math.min(Z0,p[1]);Z1=Math.max(Z1,p[1])}
X0-=64;X1+=64;Z0-=64;Z1+=64;
const GW=Math.ceil((X1-X0)/CELL)+1,GH=Math.ceil((Z1-Z0)/CELL)+1,GN=GW*GH;
const tP=new Float32Array(GN*3),tN=new Float32Array(GN*3),tC=new Float32Array(GN*3),tG=new Float32Array(GN),
  tEf=new Float32Array(GN),tn1=new Float32Array(GN),tn2=new Float32Array(GN),tn3=new Float32Array(GN);
let terrain;
function buildTerrain(){
  const rock=LIN(0x241c1a),rock2=LIN(0x0e0b0c);
  for(let j=0;j<GH;j++)for(let i=0;i<GW;i++){const k=j*GW+i,x=X0+i*CELL,z=Z0+j*CELL;tP[k*3]=x;tP[k*3+2]=z;
    const Z=zoneAt(x,z);tn2[k]=N2(x,z);if(Z){tn1[k]=N1(x,z);tn3[k]=N3(x,z)}/* 2.54.1 : hors zone, seul tn2 sert */
    if(Z){Z.verts.push(k);tEf[k]=sst(0,16,dPoly(Z.poly,x,z))}
    else{/* au-delà de 45 m du bord, la falaise est déjà au plancher (-90) et à la couleur finale : on plafonne la distance, résultat identique */const d=zDist(x,z,45);
      const h=-Math.pow(d,1.25)*1.7-(tn2[k]-.3)*Math.min(d,8)*1.5;tP[k*3+1]=Math.max(h,-90);
      const t=sst(0,45,d),s=.75+.5*hash(Math.floor(tP[k*3+1]/2.5),3);tC[k*3]=lerp(rock[0],rock2[0],t)*s;tC[k*3+1]=lerp(rock[1],rock2[1],t)*s;tC[k*3+2]=lerp(rock[2],rock2[2],t)*s}}
  const idx=new Uint32Array((GW-1)*(GH-1)*6);let q=0;
  for(let j=0;j<GH-1;j++)for(let i=0;i<GW-1;i++){const a=j*GW+i,b=a+1,c=a+GW,d=c+1;if((i+j)&1){idx[q++]=a;idx[q++]=c;idx[q++]=b;idx[q++]=b;idx[q++]=c;idx[q++]=d}else{idx[q++]=a;idx[q++]=c;idx[q++]=d;idx[q++]=a;idx[q++]=d;idx[q++]=b}}
  const g=new THREE.BufferGeometry();g.setIndex(new THREE.BufferAttribute(idx,1));
  g.setAttribute('position',new THREE.BufferAttribute(tP,3));g.setAttribute('normal',new THREE.BufferAttribute(tN,3));
  g.setAttribute('color',new THREE.BufferAttribute(tC,3));g.setAttribute('glow',new THREE.BufferAttribute(tG,1));
  const m=new THREE.MeshStandardMaterial({vertexColors:true,roughness:.93,metalness:0});
  m.onBeforeCompile=s=>{s.vertexShader='attribute float glow;varying float vGlow;\n'+s.vertexShader.replace('#include <begin_vertex>','#include <begin_vertex>\nvGlow=glow;');
    s.fragmentShader='varying float vGlow;\n'+s.fragmentShader.replace('#include <emissivemap_fragment>','#include <emissivemap_fragment>\ntotalEmissiveRadiance+=vColor.rgb*vGlow;')};
  terrain=new THREE.Mesh(g,m);terrain.receiveShadow=true;terrain.castShadow=true;terrain.frustumCulled=false;scene.add(terrain);
  for(const Z of ZN)rebuild(Z);normals(null);
}
function rebuild(Z){const lv=Z.lv,V=Z.verts,cs=Z.cs,sn=Z.sn,cx=Z.c[0],cz=Z.c[1];
  for(let n=0;n<V.length;n++){const k=V[n],x=tP[k*3],z=tP[k*3+2],dx=x-cx,dz=z-cz,u=dx*cs+dz*sn,v=-dx*sn+dz*cs;
    const h=(Z.hSol||Z.h)(u,v,lv,tn1[k],tn2[k],tn3[k],x,z)*tEf[k];tP[k*3+1]=h;   /* 2.69 : Z.hSol (facultatif) = hauteur des seuls sommets de la grande grille, quand une zone pose son propre sol fin par-dessus */
    tG[k]=Z.col(u,v,lv,h,tn1[k],tn2[k],tn3[k],x,z,tc)*Math.min(1,tEf[k]*3);tC[k*3]=tc[0];tC[k*3+1]=tc[1];tC[k*3+2]=tc[2]
    if(CRAT.size){const c=CRAT.get(k);if(c){tP[k*3+1]=h-c;const f=1-.6*Math.min(1,c/2.5);tC[k*3]*=f;tC[k*3+1]*=f;tC[k*3+2]*=f}}}   /* les cratères tiennent quand la zone change de niveau */
  if(terrain){normals(V);const a=terrain.geometry.attributes;
    /* on n'envoie à la carte graphique que la bande de sommets de cette zone, pas tout le monde */
    if(Z.vmin===undefined){let lo=1e9,hi=-1;for(const k of V){if(k<lo)lo=k;if(k>hi)hi=k}Z.vmin=lo;Z.vmax=hi}
    for(const n of['position','color','normal','glow']){const at=a[n];at.updateRange.offset=Z.vmin*at.itemSize;at.updateRange.count=(Z.vmax-Z.vmin+1)*at.itemSize;at.needsUpdate=true}}}
/* creuse un cratère de rayon r et de profondeur d autour de (x,z) : sommets abaissés et noircis, 6 m au plus au même endroit.
   Renvoie false s'il n'y a rien à creuser ici (hors zone, bord de zone, fond déjà atteint). */
function creuser(x,z,r,d){if(!terrain)return false;let lo=1e9,hi=-1;
  const i0=Math.max(1,Math.floor((x-r-X0)/CELL)),i1=Math.min(GW-2,Math.ceil((x+r-X0)/CELL)),j0=Math.max(1,Math.floor((z-r-Z0)/CELL)),j1=Math.min(GH-2,Math.ceil((z+r-Z0)/CELL));
  for(let j=j0;j<=j1;j++)for(let i=i0;i<=i1;i++){const k=j*GW+i,q=Math.hypot(tP[k*3]-x,tP[k*3+2]-z)/r;if(q>=1||tEf[k]<.9)continue;
    const old=CRAT.get(k)||0,nw=Math.min(6,old+d*(1-q*q));if(nw<=old+.01)continue;CRAT.set(k,nw);tP[k*3+1]-=nw-old;
    const f=1-.6*(1-q)*(old?.3:1);tC[k*3]*=f;tC[k*3+1]*=f;tC[k*3+2]*=f;if(k<lo)lo=k;if(k>hi)hi=k}
  if(hi<0)return false;lo-=GW+1;hi+=GW+1;
  for(let j=j0-1;j<=j1+1;j++){const V=[];for(let i=i0-1;i<=i1+1;i++)V.push(j*GW+i);normals(V)}
  const at=terrain.geometry.attributes;for(const n of['position','color','normal']){const A=at[n];A.updateRange.offset=lo*A.itemSize;A.updateRange.count=(hi-lo+1)*A.itemSize;A.needsUpdate=true}
  const zone=zoneAt(x,z);
  if(zone&&zone.recalerVallon)zone.recalerVallon(x,z,r);
  return true}
function normals(V){const f=k=>{const i=k%GW,j=(k/GW)|0,l=tP[(i>0?k-1:k)*3+1],r=tP[(i<GW-1?k+1:k)*3+1],d=tP[(j>0?k-GW:k)*3+1],u=tP[(j<GH-1?k+GW:k)*3+1];
    const nx=l-r,ny=2*CELL,nz=d-u,s=1/Math.hypot(nx,ny,nz);tN[k*3]=nx*s;tN[k*3+1]=ny*s;tN[k*3+2]=nz*s};
  if(V)for(let n=0;n<V.length;n++)f(V[n]);else for(let k=0;k<GN;k++)f(k)}

/* Bordures Girih : un filet de pierre claire et un trait de laiton lumineux le long de chaque arête */
function buildBorders(){const seen={},parts=[],lines=[];
  for(const Z of ZN)for(let i=0;i<Z.poly.length;i++){const a=Z.poly[i],b=Z.poly[(i+1)%Z.poly.length];
    const key=[Math.round(a[0]+b[0]),Math.round(a[1]+b[1])].join();if(seen[key])continue;seen[key]=1;
    const len=Math.hypot(b[0]-a[0],b[1]-a[1]),rot=Math.atan2(b[1]-a[1],b[0]-a[0]),mx=(a[0]+b[0])/2,mz=(a[1]+b[1])/2;
    parts.push([box(len+1.6,.5,2.2,mx,.02,mz,-rot),0xcdbf9f]);lines.push([box(len+.4,.1,.34,mx,.3,mz,-rot)])}
  mesh(merge(parts),M(0xffffff,{vertexColors:true,roughness:.7}),false);
  mesh(merge(lines),new THREE.MeshBasicMaterial({color:new THREE.Color(1.5,1.0,.36)}),false)}

/* ---------- Ciel ---------- */
const skyU={top:{value:new THREE.Color()},hor:{value:new THREE.Color()},sunC:{value:new THREE.Color()},sunD:{value:new THREE.Vector3(0,1,0)},
  clC:{value:new THREE.Color()},cl:{value:.3},time:{value:0}};
const sky=new THREE.Mesh(new THREE.SphereGeometry(2000,32,20),new THREE.ShaderMaterial({uniforms:skyU,side:THREE.BackSide,depthWrite:false,fog:false,
  vertexShader:'varying vec3 vd;void main(){vd=position;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}',
  fragmentShader:`varying vec3 vd;uniform vec3 top,hor,sunC,sunD,clC;uniform float cl,time;
float h(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);}
float n(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h(i),h(i+vec2(1,0)),f.x),mix(h(i+vec2(0,1)),h(i+vec2(1,1)),f.x),f.y);}
float fbm(vec2 p){float a=.5,s=0.;for(int i=0;i<5;i++){s+=a*n(p);p=p*2.03+vec2(17.,9.);a*=.5;}return s;}
void main(){vec3 d=normalize(vd);float y=max(d.y,0.);vec3 c=mix(hor,top,pow(y,.5));
float sd=max(dot(d,sunD),0.);c+=sunC*(smoothstep(.9994,.9998,sd)*5.+pow(sd,60.)*.3+pow(sd,7.)*.1);
if(d.y>.005){vec2 p=d.xz/(d.y+.14)*1.5+vec2(time*.006,time*.002);float f=fbm(p);float m=smoothstep(.72-cl*.5,.98-cl*.5,f)*smoothstep(0.,.16,d.y)*min(1.,cl*3.);
vec3 cc=mix(clC*.6,clC+sunC*(.12+.5*pow(sd,5.)),smoothstep(.4,.9,f));c=mix(c,cc,m*.92);}
c=mix(hor,c,smoothstep(-.04,.03,d.y));gl_FragColor=vec4(c,1.);}`}));
sky.frustumCulled=false;sky.renderOrder=-10;scene.add(sky);

/* ---------- Atmosphère : chaque zone donne la sienne selon son niveau, le monde glisse de l'une à l'autre ---------- */
const AK=['sunI','hI','fog','el','cl','wn','wv','wd','ws','wI','exp','bl','fh'],AC=['top','hor','sun','hs','hg','clc','wc'];
function atmo(d){const f={};for(const k of AC)f[k]=ramp(...d[k]);for(const k of AK)f[k]=nramp(...(d[k]||[0,0,0]));f.az=d.az;
  return(lv,o)=>{for(const k of AC)f[k](lv,o[k]);for(const k of AK)o[k]=f[k](lv);o.az=f.az;return o}}
const newA=()=>{const o={az:0};for(const k of AC)o[k]=[0,0,0];for(const k of AK)o[k]=0;return o};
const A=newA(),AT=newA();let Afirst=true;
const G={s:1,c:1,k:0,e:1,t:[1,1,1]},GT={s:1,c:1,k:0,e:1,t:[1,1,1]};
const WN=3600,wSeed=new Float32Array(WN*4);for(let i=0;i<WN*4;i++)wSeed[i]=Math.random();
const weather=points(WN,.3,{blending:THREE.NormalBlending,opacity:.85});
function stepAtmo(Z,dt,t,px,py,pz){
  if(Z){Z.atm(Z.lv,AT);if(Z.grade)Z.grade(Z.lv,GT)}const k=Afirst?1:1-Math.exp(-dt*1.8);Afirst=false;
  G.s=lerp(G.s,GT.s,k);G.c=lerp(G.c,GT.c,k);G.k=lerp(G.k,GT.k,k);G.e=lerp(G.e,GT.e,k);mix3(G.t,G.t,GT.t,k);
  for(const n of AC)mix3(A[n],A[n],AT[n],k);for(const n of AK)A[n]=lerp(A[n],AT[n],k);A.az=lerp(A.az,AT.az,k);
  skyU.top.value.setRGB(...A.top);skyU.hor.value.setRGB(...A.hor);skyU.clC.value.setRGB(...A.clc);skyU.cl.value=A.cl;skyU.time.value=t;
  scene.fog.color.setRGB(...A.hor);scene.fog.density=A.fog*(A.fh>.5?(camera.position.y<-1.5?.1:lerp(1,.1,sst(A.fh-5,A.fh+7,camera.position.y))):1);
  const el=A.el*D2R,az=A.az*D2R;v3.set(Math.cos(el)*Math.cos(az),Math.sin(el),Math.cos(el)*Math.sin(az));
  skyU.sunD.value.copy(v3);skyU.sunC.value.setRGB(A.sun[0]*A.sunI,A.sun[1]*A.sunI,A.sun[2]*A.sunI);
  sun.color.setRGB(...A.sun);sun.intensity=A.sunI;sun.target.position.set(px,py,pz);sun.position.set(px+v3.x*260,py+v3.y*260,pz+v3.z*260);
  hemi.color.setRGB(...A.hs);hemi.groundColor.setRGB(...A.hg);hemi.intensity=A.hI;
  sky.position.copy(camera.position);
  /* météo */
  const n=CIT.cenoteActif?0:Math.floor(clamp(A.wn,0,1)*WN),P=weather.P,cx=camera.position.x,cy=camera.position.y,cz=camera.position.z,B=70,BY=44;
  weather.geometry.setDrawRange(0,n);weather.material.size=A.ws;weather.material.color.setRGB(A.wc[0]*A.wI,A.wc[1]*A.wI,A.wc[2]*A.wI);
  for(let i=0;i<n;i++){const s0=wSeed[i*4],s1=wSeed[i*4+1],s2=wSeed[i*4+2],s3=wSeed[i*4+3];
    let x=s0*B+Math.sin(t*.4*(.5+s3)+s1*40)*A.wd,y=s1*BY-t*A.wv*(.6+.8*s3),z=s2*B+Math.cos(t*.33*(.5+s0)+s3*40)*A.wd;
    x=((x-cx)%B+B)%B-B/2+cx;y=((y-cy)%BY+BY)%BY-BY*.35+cy;z=((z-cz)%B+B)%B-B/2+cz;P[i*3]=x;P[i*3+1]=y;P[i*3+2]=z}
  weather.geometry.attributes.position.needsUpdate=true}

/* ---------- Post-traitement : halo des lumières, ACES, vignette, grain ---------- */
let rtS,rtA,rtB,rtC,rtD,rtE;const fsCam=new THREE.OrthographicCamera(-1,1,1,-1,0,1),fsScene=new THREE.Scene(),
  fsQuad=new THREE.Mesh(new THREE.PlaneGeometry(2,2),null);fsQuad.frustumCulled=false;fsScene.add(fsQuad);
const FV='varying vec2 vUv;void main(){vUv=uv;gl_Position=vec4(position.xy,0.,1.);}';
const mBright=new THREE.ShaderMaterial({uniforms:{t:{value:null}},vertexShader:FV,depthTest:false,
  fragmentShader:'varying vec2 vUv;uniform sampler2D t;void main(){vec3 c=min(texture2D(t,vUv).rgb,vec3(40.));float l=max(c.r,max(c.g,c.b));gl_FragColor=vec4(c*smoothstep(1.,2.2,l),1.);}'});
const mBlur=new THREE.ShaderMaterial({uniforms:{t:{value:null},d:{value:new THREE.Vector2()}},vertexShader:FV,depthTest:false,
  fragmentShader:'varying vec2 vUv;uniform sampler2D t;uniform vec2 d;void main(){vec3 c=texture2D(t,vUv).rgb*.227;c+=(texture2D(t,vUv+d*1.385).rgb+texture2D(t,vUv-d*1.385).rgb)*.316;c+=(texture2D(t,vUv+d*3.231).rgb+texture2D(t,vUv-d*3.231).rgb)*.0703;gl_FragColor=vec4(c,1.);}'});
const mFinal=new THREE.ShaderMaterial({uniforms:{t:{value:null},b1:{value:null},b2:{value:null},exp:{value:1},bl:{value:1},time:{value:0},gs:{value:1},gc:{value:1},gk:{value:0},gt:{value:new THREE.Vector3(1,1,1)}},vertexShader:FV,depthTest:false,
  fragmentShader:`varying vec2 vUv;uniform sampler2D t,b1,b2;uniform float exp,bl,time,gs,gc,gk;uniform vec3 gt;
vec3 aces(vec3 x){return clamp((x*(2.51*x+.03))/(x*(2.43*x+.59)+.14),0.,1.);}
void main(){vec3 c=texture2D(t,vUv).rgb+bl*(texture2D(b1,vUv).rgb*.55+texture2D(b2,vUv).rgb*.75);
vec2 q=vUv-.5;c*=exp*(1.-dot(q,q)*.75);c=aces(c);c=pow(c,vec3(1./2.2));
float l=dot(c,vec3(.299,.587,.114));c=mix(vec3(l),c,gs);c=(c-.5)*gc+.5;c=mix(c,gt*(l*1.25+.08),gk);c=clamp(c,0.,1.);
c+=(fract(sin(dot(vUv*vec2(1920.,1080.)+time,vec2(12.9898,78.233)))*43758.5453)-.5)*.018;gl_FragColor=vec4(c,1.);}`});
const HALF=renderer.capabilities.isWebGL2?(renderer.extensions.has('EXT_color_buffer_float')||renderer.extensions.has('EXT_color_buffer_half_float')):renderer.extensions.has('OES_texture_half_float')&&renderer.extensions.has('EXT_color_buffer_half_float');
let dernierRendu='';
function resize(){
  const w=Math.max(1,innerWidth),h=Math.max(1,innerHeight),pr=ratioRendu(w,h);
  const W=Math.max(1,Math.floor(w*pr)),H=Math.max(1,Math.floor(h*pr));
  const leger=XB_Q||gpuPrudent||QI===0;
  const cle=[w,h,pr,QUAL().ms,leger].join('/');
  if(dernierRendu===cle)return false;
  // Un seul redimensionnement du canevas, sans l'ancienne taille au nouveau ratio.
  renderer.setDrawingBufferSize(w,h,pr);camera.aspect=w/h;camera.updateProjectionMatrix();
  for(const r of[rtS,rtA,rtB,rtC,rtD,rtE])if(r)r.dispose();
  const o={type:HALF?THREE.HalfFloatType:THREE.UnsignedByteType,format:THREE.RGBAFormat,minFilter:THREE.LinearFilter,magFilter:THREE.LinearFilter};
  if(renderer.capabilities.isWebGL2&&QUAL().ms){rtS=new THREE.WebGLMultisampleRenderTarget(W,H,o);rtS.samples=QUAL().ms}else rtS=new THREE.WebGLRenderTarget(W,H,o);
  const mk=s=>new THREE.WebGLRenderTarget(Math.max(2,W>>s),Math.max(2,H>>s),Object.assign({depthBuffer:false},o));
  // Réserver la haute précision à la scène. Sur Xbox, le halo démarre au quart.
  if(leger)o.type=THREE.UnsignedByteType;
  const d=leger?1:0;
  rtA=mk(1+d);rtB=mk(2+d);rtC=mk(2+d);rtD=mk(3+d);rtE=mk(3+d);
  dernierRendu=cle;return true}
function pass(mat,target){fsQuad.material=mat;renderer.setRenderTarget(target);renderer.render(fsScene,fsCam)}
function draw(t){renderer.setRenderTarget(rtS);renderer.render(scene,camera);
  mBright.uniforms.t.value=rtS.texture;pass(mBright,rtA);
  mBlur.uniforms.t.value=rtA.texture;mBlur.uniforms.d.value.set(1/rtB.width,0);pass(mBlur,rtB);
  mBlur.uniforms.t.value=rtB.texture;mBlur.uniforms.d.value.set(0,1/rtC.height);pass(mBlur,rtC);
  mBlur.uniforms.t.value=rtC.texture;mBlur.uniforms.d.value.set(1/rtD.width,0);pass(mBlur,rtD);
  mBlur.uniforms.t.value=rtD.texture;mBlur.uniforms.d.value.set(0,1/rtE.height);pass(mBlur,rtE);
  const u=mFinal.uniforms;u.t.value=rtS.texture;u.b1.value=rtC.texture;u.b2.value=rtE.texture;u.exp.value=A.exp*G.e;u.gs.value=G.s;u.gc.value=G.c;u.gk.value=G.k;u.gt.value.set(G.t[0],G.t[1],G.t[2]);u.bl.value=A.bl;u.time.value=t%10;pass(mFinal,null)}
