/* MozaWorld 2.73 : les lieux du livre à trouver, à Saint-David-de-Falardeau (nuit du 25 au 26 décembre 2026).
   Demande : « travaille toute la nuit sur la zone. Activités et beauté. Lieu du ki ré a trouvé », lu « lieux du livre à trouver ».
   Sept lieux du livre (tv/livre/falardeau.js) : la cabane du rôdeur, l'auberge de Daria, la forge, le pont du troll, la cloche tombée,
   le col de l'impératrice, et la source chaude (déjà là, zones1.js). Des sentiers de lanternes y mènent depuis les portes et les ruines.
   Une page dorée flotte à chaque lieu. S'arrêter près d'elle une seconde et demie joue la scène du lieu, sans bouton (manette, clavier,
   doigt : pareil, comme le bain). Les sept trouvés : la fête des lanternes s'élève du village.
   Gardé dans localStorage « mz-cit-lieux ». Aucun secret() ajouté : les numéros des sauvegardes ne bougent pas.
   −7 (sous −5) : feux morts, sentiers éteints, pages cachées. +7 : feux vifs, neige dorée de lumière. Les récits citent le livre. */
(function(){
const Z=CIT,vc=(o)=>M(0xffffff,Object.assign({vertexColors:true},o||{})),pol=(a,r)=>[Math.cos(a*D2R)*r,Math.sin(a*D2R)*r];
let gr=2512;const rrE=(a,b)=>{gr=(gr*16807)%2147483647;return a+(b-a)*gr/2147483647};   /* hasard propre au fichier : le reste du monde ne bouge pas */
const BO=0x6e4a30,BC=0x8a6040,BF=0x4a3222,NE=0xd6dee8,PI1=0x8a847a,PI2=0x6a645c,FER=0x2a2624;
/* Dans le vallon la grille principale est cachée sous la surface détaillée. */
function gVu(x,z){
  const fin=Z.solVallon(x,z);if(fin!==undefined)return fin;
  const fx=(x-X0)/CELL,fz=(z-Z0)/CELL,i=Math.floor(fx),j=Math.floor(fz),u=fx-i,w=fz-j,k=j*GW+i,a=tP[k*3+1],b=tP[k*3+4],c=tP[(k+GW)*3+1],d=tP[(k+GW)*3+4];
  if((i+j)&1)return u+w<1?a+(b-a)*u+(c-a)*w:d+(c-d)*(1-u)+(b-d)*(1-w);return w>u?a+(d-c)*u+(c-a)*w:a+(b-a)*u+(d-b)*w}
/* ---------- Pièces ---------- */
/* maison de rondins : murs, pignons, toit de bardeaux, neige épaisse, cheminée, porte et fenêtres (celles-ci à part, pour la lueur) */
function maison(L,l,h,pit){const P=[],a=pit*D2R,hs=l/2+.55,sl=hs/Math.cos(a),ri=hs*Math.tan(a),n=Math.round(h/.36);
  for(let i=0;i<n;i++){const y=.2+i*.36,c=i%2?BO:BC;for(const s of[-1,1]){P.push([cyl(.2,.2,L+.5,7,0,0,0).rotateZ(PI/2).translate(0,y,s*l/2),c],[cyl(.2,.2,l+.5,7,0,0,0).rotateX(PI/2).translate(s*L/2,y+.18,0),c])}}
  P.push([box(L-.1,h,l-.1,0,h/2,0),BF]);
  for(const s of[-1,1]){const t=new THREE.BufferGeometry(),x=s*(L/2+.05),v=[[x,h,-l/2],[x,h,l/2],[x,h+l/2*Math.tan(a),0]];if(s<0)v.reverse();
    t.setAttribute('position',new THREE.Float32BufferAttribute([v[0],v[2],v[1]].flat(),3));t.computeVertexNormals();P.push([t,BC])}
  for(const s of[-1,1]){const y=h+l/2*Math.tan(a)-ri/2+.12;P.push([box(L+1.3,.16,sl,0,y,s*hs/2,0,s*a),0x3a2a22],[box(L+1.15,.26,sl*.94,0,y+.2,s*hs/2*.97,0,s*a),NE]);
    for(let i=0;i<9;i++){const k=.18+((i*37)%11)*.035;P.push([new THREE.ConeGeometry(.045,k*2,4).rotateX(PI).translate(-L/2-.4+i*(L+.8)/8,h+l/2*Math.tan(a)-ri-.02-k,s*(hs+.02)),0xc8dcec])}}
  P.push([box(.95,2.4+ri,.95,L*.28,h+ri*.55,-l*.2),PI2],[box(1.1,.2,1.1,L*.28,h+ri*.55+1.25+ri/2,-l*.2),NE]);
  P.push([box(1.15,2.05,.12,0,1.05,l/2+.22),0x5a2a1e],[box(1.45,.16,.2,0,2.16,l/2+.24),BF],[box(1.6,.2,.8,0,.05,l/2+.6),PI1]);
  const F=[];for(const s of[-1,1]){F.push([box(.95,.85,.06,s*L*.31,1.5,l/2+.2)]);P.push([box(1.15,.1,.1,s*L*.31,1.98,l/2+.24),BF],[box(1.15,.12,.2,s*L*.31,1.02,l/2+.26),BF],[box(.06,.85,.09,s*L*.31,1.5,l/2+.22),BF],[box(.95,.06,.09,s*L*.31,1.5,l/2+.22),BF])}
  return{P,F,chem:[L*.28,h+ri*1.05+1.5,-l*.2]}}
const verre=c=>new THREE.MeshBasicMaterial({color:new THREE.Color(c[0],c[1],c[2])});
/* cabane du rôdeur : petite, corde de bois, écuelle et niche de Mia, raquettes au mur */
const cab=maison(5,4.2,2.5,42);
for(let i=0;i<15;i++)cab.P.push([cyl(.15,.15,1,6,0,0,0).rotateX(PI/2).translate(3.3+(i%5)*.31,.17+Math.floor(i/5)*.29,-.6),i%2?0x9a7450:0x80603e]);
cab.P.push([box(1.7,.14,1.2,3.92,1.0,-.6),NE],[box(1.1,.9,1.1,-3.5,.45,1.2),BC],[box(1.3,.12,1.4,-3.5,1.0,1.2),NE],[box(.5,.6,.05,-3.5,.36,1.77),0x17100c],[cyl(.24,.18,.13,9,-2.6,.07,2.6),0xa83a24],
  [new THREE.TorusGeometry(.28,.035,5,12).scale(1,1.7,1).translate(-.95,1.6,2.35),0xc09a60],[new THREE.TorusGeometry(.28,.035,5,12).scale(1,1.7,1).translate(-1.02,1.6,2.4),0xc09a60]);
/* auberge : deux fois plus longue, enseigne à la chope, tonneaux, bancs */
const aub=maison(9,5.6,3.1,44);
aub.P.push([box(.14,3.2,.14,3.4,1.6,4.6),BF],[box(1.3,.12,.12,2.9,3.1,4.6),BF],[box(.85,.65,.08,2.7,2.55,4.6),0x7a2a1c],[cyl(.13,.13,.3,8,2.66,2.55,4.7),0xe0b850],[box(.05,.2,.05,2.86,2.55,4.7),0xe0b850]);
for(const q of[[-3.8,3.7,0],[-3.05,3.75,0],[-3.4,3.7,.86]])aub.P.push([cyl(.36,.36,.85,9,q[0],.43+q[2],q[1]),0x7a5030],[cyl(.38,.38,.08,9,q[0],.25+q[2],q[1]),FER],[cyl(.38,.38,.08,9,q[0],.65+q[2],q[1]),FER]);
aub.P.push([box(2,.12,.45,2.9,.5,3.35),BC],[box(.12,.5,.4,2.1,.25,3.35),BF],[box(.12,.5,.4,3.7,.25,3.35),BF]);
/* forge : appentis ouvert, foyer de pierre, enclume, soufflet, et la jument Brindille */
const forP=(()=>{const P=[];for(const x of[-2.6,2.6])for(const z of[-1.9,1.9])P.push([box(.26,z>0?3:2.5,.26,x,z>0?1.5:1.25,z),BF]);
  P.push([box(6.2,.16,5,0,2.95,0,0,-.13),0x3a2a22],[box(6,.24,4.8,0,3.14,0,0,-.13),NE],[box(5.4,2.4,.2,0,1.2,-2),BC]);
  P.push([box(1.9,1,1.5,-1.4,.5,-1),PI1],[box(1.5,1.6,.9,-1.4,2.2,-1.4),PI2],[box(.8,1.9,.7,-1.4,3.6,-1.5),PI2],[box(.95,.16,.85,-1.4,4.6,-1.5),NE]);
  P.push([cyl(.34,.4,.6,8,.6,.3,.3),BO],[box(.8,.2,.32,.6,.78,.3),FER],[box(.36,.2,.26,.6,.62,.3),FER],[new THREE.ConeGeometry(.13,.4,6).rotateZ(-PI/2).translate(1.18,.78,.3),FER]);
  P.push([box(.7,.5,1,-2.9+.4,.8,.3),0x6a3a24],[cyl(.4,.34,.7,9,1.9,.35,-1.2),BO],[cyl(.36,.36,.04,9,1.9,.68,-1.2),0x3a5a6a]);
  for(let i=0;i<5;i++)P.push([new THREE.TorusGeometry(.14,.035,5,9,PI*1.4).rotateZ(-PI*.2).translate(-.1+i*.42,1.9,-1.87),0x8a8a90]);
  const X=4.6,R=0x7a4a2c,C=0x2a1a12;P.push([new THREE.SphereGeometry(.62,10,7).scale(.8,.85,1.7).translate(X,1.45,0),R],[box(.32,1.05,.42,X,2.1,1.05,0,.55),R],[new THREE.SphereGeometry(.24,8,6).scale(.75,.8,1.6).translate(X,2.5,1.55),R],[box(.1,.95,.5,X,2.25,.9,0,.55),C],[new THREE.ConeGeometry(.12,.9,5).rotateX(.25).translate(X,1.15,-1.12),C]);
  for(const s of[-1,1])P.push([new THREE.ConeGeometry(.06,.2,4).translate(X+s*.1,2.78,1.4),R],...[-.7,.7].map(z=>[cyl(.09,.07,1.2,6,X+s*.26,.6,z),R]));P.push([box(.75,.06,1.1,X,2.0,-.1),0x9a2a20]);
  return P})();
/* pont de pierre en dos d'âne (axe X, 14 m), parapets, neige ; le troll est à part */
const ARC=x=>1.7*(1-(x/7)*(x/7)),pontP=(()=>{const P=[];for(let i=0;i<14;i++){const x=-6.5+i,y=ARC(x),t=Math.atan2(ARC(x+.5)-ARC(x-.5),1);P.push([box(1.06,.5,3.6,x,y-.12,0,0,0,t),i%2?PI1:PI2],[box(1.02,.1,2.7,x,y+.17,0,0,0,t),NE]);
    for(const s of[-1,1]){P.push([box(1.06,.62,.34,x,y+.42,s*1.68,0,0,t),i%3?PI2:PI1],[box(1.06,.1,.42,x,y+.78,s*1.68,0,0,t),NE])}
    if(Math.abs(x)>3.4)P.push([box(1.02,y+1.2,3.3,x,(y-1.2)/2-.2,0),i%2?PI2:PI1])}
  for(let k=0;k<9;k++){const a=PI*(k+.5)/9;for(const s of[-1,1])P.push([box(.75,.5,.3,Math.cos(a)*3.35,-.85+Math.sin(a)*2.15,s*1.72,0,0,a-PI/2),0x9a948a])}
  /* rampes de neige tassée aux deux bouts, pour monter sans marche */
  for(const s of[-1,1])P.push([box(4.2,.5,3.5,s*8.7,-.32,0,0,0,-s*.2),NE],[box(3.6,1.6,3.3,s*8.2,-1.1,0),PI2]);return P})();
const trollP=(()=>{const P=[],c=0x8a92a0,d=0x6a7280,b=(r,x,y,z,sx,sy,sz,h)=>P.push([new THREE.IcosahedronGeometry(r,1).scale(sx,sy,sz).translate(x,y,z),h||c]);
  b(.85,0,.85,0,1.15,1,1);b(.75,0,1.5,-.05,1.35,.8,.95,d);b(.46,0,2.15,.32,1,.95,1);b(.3,0,1.92,.62,1.1,.6,.7);b(.15,0,2.12,.8,.9,1.1,1.2,d);
  for(const s of[-1,1]){b(.33,s*1.02,1.5,.1,.9,1.3,.9);b(.27,s*1.1,.85,.42,.9,1.5,.9);b(.27,s*.95,.4,.8,1,.8,1.2,d);b(.38,s*.55,.32,.75,.9,.8,1.5);b(.12,s*.5,2.2,.2,.6,1.4,.6,d);P.push([new THREE.ConeGeometry(.05,.2,5).translate(s*.17,2.02,.82),0xe8e0c8])}
  b(.72,0,1.98,-.22,1.25,.35,.8,NE);b(.36,0,2.55,.2,1.1,.4,1,NE);return P})();
const poseC=q=>q.scale(1.3,1.3,1.3).rotateX(-.42).rotateZ(.13).translate(0,-1.5,-.6);
/* la cloche tombée : sa lèvre de bronze dépasse du roc, fendue ; la corniche au-dessus */
const clocheP=(()=>{const P=[],pf=[[4.1,0],[4,.35],[3.45,1.2],[3,2.6],[2.75,4],[2.35,5],[1.4,5.6],[0,5.75]].map(q=>new THREE.Vector2(q[0],q[1])),g=new THREE.LatheGeometry(pf,30,.09,TAU-.18);
  const pose=q=>poseC(q);P.push([pose(g),0x5a4424]);
  for(const [r,y] of[[3.72,.85],[2.95,3.1],[2.72,4.15]])P.push([pose(new THREE.TorusGeometry(r,.1,5,30,TAU-.18).rotateX(PI/2).rotateY(-.09).translate(0,y,0)),0x8a6a34],[pose(new THREE.TorusGeometry(r*.995,.07,4,30,TAU-.18).rotateX(PI/2).rotateY(-.09).translate(0,y+.24,0)),0x5a8474]);
  let sd=11;const R=()=>{sd=(sd*16807)%2147483647;return sd/2147483647};
  for(let i=0;i<16;i++){const a=PI+.35+i*(PI-.7)/15+(R()-.5)*.2,r=5.7+R()*1.8,s=1.2+R()*1.7,q=new THREE.IcosahedronGeometry(1,0).scale(s*1.2,s*(1.2+R()),s).rotateY(R()*6).translate(Math.cos(a)*r,s*.3,Math.sin(a)*r);P.push([q,i%2?PI2:0x5a564e],[new THREE.IcosahedronGeometry(1,0).scale(s*.95,s*.3,s*.8).translate(Math.cos(a)*r,s*(1.25+.35*R()),Math.sin(a)*r),NE])}
  return P})();
const fenteG=(()=>{const g=new THREE.BufferGeometry(),v=[],pf=[[4.1,0],[4,.35],[3.45,1.2],[3,2.6],[2.75,4],[2.35,5]];for(let i=0;i<pf.length-1;i++){const w0=.36-i*.06,w1=.36-(i+1)*.06,A=[-w0,pf[i][1],pf[i][0]-.12],B=[w0,pf[i][1],pf[i][0]-.12],C=[-w1,pf[i+1][1],pf[i+1][0]-.12],D=[w1,pf[i+1][1],pf[i+1][0]-.12];v.push(...A,...B,...C,...B,...D,...C)}
  g.setAttribute('position',new THREE.Float32BufferAttribute(v,3));g.computeVertexNormals();return poseC(g)})();
/* le col : deux aiguilles de roc, sept pierres levées, un trône de glace vide */
const colP=(()=>{const P=[];let sd=29;const R=()=>{sd=(sd*16807)%2147483647;return sd/2147483647};
  for(const s of[-1,1])for(let i=0;i<7;i++){const h=(8.5-i*1.05)*(.85+R()*.4),w=2.1-i*.17,x=s*(8+(i%4)*1.5+R()),z=(i-3)*1.7+R()*1.4,ry=R()*6;
    for(const [k0,k1,c] of[[0,.62,i%2?0x565a62:0x686c74],[.62,1,NE]]){const g=new THREE.CylinderGeometry(w*(1-k1)*.9+.06,w*(1-k0)*.9+.06,h*(k1-k0),7,3),A=g.attributes.position;
      for(let q=0;q<A.count;q++){const y=A.getY(q)+h*(k0+k1)/2,a=Math.atan2(A.getZ(q),A.getX(q)),f=1+.2*Math.sin(a*3+i*2+y*1.7)+.12*Math.sin(a*5-y*2.3+i);A.setXYZ(q,A.getX(q)*f+Math.sin(y*.5+i)*.3,y,A.getZ(q)*f)}
      g.computeVertexNormals();P.push([g.rotateY(ry).translate(x,-.6,z),c])}}
  for(let i=0;i<7;i++){const a=(200+i*23)*D2R,h=1.5+R()*1.3;P.push([box(.7,h,.42,Math.cos(a)*5,h/2-.1,Math.sin(a)*5,-a+PI/2,0,(R()-.5)*.16),PI1],[box(.76,.12,.48,Math.cos(a)*5,h-.05,Math.sin(a)*5,-a+PI/2),NE])}
  const G=0xa8d0e8;P.push([box(1.5,.5,1.2,0,.25,-3),G],[box(1.5,2.3,.28,0,1.3,-3.5),G],[box(.22,.9,1.1,-.75,.75,-3),G],[box(.22,.9,1.1,.75,.75,-3),G]);
  for(const x of[-.6,-.2,.2,.6])P.push([new THREE.ConeGeometry(.13,.9+.35*(Math.abs(x)<.3),4).translate(x,2.8,-3.5),0xd0ecfa]);return P})();
const spectreG=merge([[new THREE.LatheGeometry([[.02,-.1],[.62,0],[.46,.5],[.3,1],[.2,1.35],[.26,1.5],[.1,1.72],[.08,1.78]].map(q=>new THREE.Vector2(q[0],q[1])),16),0xbfe4ff],[new THREE.SphereGeometry(.14,12,9).scale(1,1.15,1).translate(0,1.92,0),0xe4f4ff],
  ...[0,1,2,3,4,5].map(i=>[new THREE.ConeGeometry(.03,.17,4).translate(Math.cos(i*TAU/6)*.12,2.12,Math.sin(i*TAU/6)*.12),0xffe9a0]),...[-1,1].map(s=>[cyl(.045,.035,.62,6,0,0,0).rotateZ(s*.3).translate(s*.3,1.22,.06),0xd4ecff])]);
/* ---------- Les lieux ---------- */
const LI=[
 {id:'cabane',nom:'La cabane du rôdeur',a:112,r:104,rot:-68,pt:[0,4.6],ray:3,ran:9,geo:cab.P,img:'CIT-mia',qui:'Mia, votre chienne',
  txt:'Une écorce glissée sous la porte : « Tu me manques. » Le livre commence ici. Mia gratte à la porte ; quelqu\'un rallume le poêle.'},
 {id:'auberge',nom:'L\'auberge de Daria',a:63,r:88,rot:200,pt:[0,5.4],ray:3.2,ran:11,geo:aub.P,img:'CIT-daria',qui:'Daria, l\'aubergiste',
  txt:'« Le plus beau sort du monde, c\'est trois mots, et vous avez peur de le lancer. »'},
 {id:'forge',nom:'La forge',a:30,r:102,rot:225,pt:[.6,3.4],ray:3,ran:10,geo:forP,img:'CIT-passeur',qui:'Le vieux forgeron',
  txt:'« On s\'est chicanés trente ans. Je donnerais ma forge pour une chicane de plus. »'},
 {id:'pont',nom:'Le pont du troll',a:-5.5,r:142,rot:30,pt:[-3.4,0],ray:3,ran:12,geo:pontP,img:null,qui:'Le troll du pont',
  txt:'« Quelque chose de bon. Ou quelque chose de vrai. » Vous lui dites vrai. Une grosse larme gèle sur sa joue : « Moi aussi, une fois. Elle a dit non. » Il se pousse.'},
 {id:'cloche',nom:'La cloche tombée',a:200,r:158,rot:40,pt:[0,7],ray:3.6,ran:15,geo:clocheP,img:'CIT-tableau-imperial',qui:'Le couple impérial',
  txt:'Il l\'a fait sonner quarante jours pour qu\'elle revienne. Sous le bronze, très loin dans la montagne, quelque chose respire.'},
 {id:'col',nom:'Le col de l\'impératrice',a:236,r:188,rot:54,pt:[0,1.6],ray:3.4,ran:14,geo:colP,img:'CIT-tableau-imperial',qui:'Le spectre de l\'impératrice',
  txt:'« J\'entendais sa cloche. Une cloche, c\'est pas un mot. » Elle sourit, se défait comme de la vapeur, et une bague d\'or reste dans la neige.'},
 {id:'source',nom:'La source chaude',txt:'Mia dort dans la vapeur, Maëlle ferme les yeux. Pour une fois, personne ne cherche à avoir raison.'}];
const ACT=LI.slice(0,6),PAR={};for(const L of LI)PAR[L.id]=L;
let st={};try{st=JSON.parse(localStorage.getItem('mz-cit-lieux')||'{}')||{}}catch(_){st={}}
const garder=()=>{try{localStorage.setItem('mz-cit-lieux',JSON.stringify(st))}catch(_){}},nb=()=>LI.filter(L=>st[L.id]).length;
for(const L of ACT){[L.x,L.z]=pol(L.a,L.r);L.ry=L.rot*D2R;L.m=mesh(merge(L.geo),vc());L.geo=null;L.m.visible=false;L.y=0;L.t=-1;L.on=0;L.arme=true;
  L.w=(u,v)=>[L.x+Math.cos(L.ry)*u+Math.sin(L.ry)*v,L.z-Math.sin(L.ry)*u+Math.cos(L.ry)*v]}
const enfant=(L,g,m,sh)=>{const o=new THREE.Mesh(g,m);o.castShadow=!!sh;o.receiveShadow=!!sh;L.m.add(o);return o};
const vCab=enfant(PAR.cabane,merge(cab.F),verre([1,.6,.25])),vAub=enfant(PAR.auberge,merge(aub.F),verre([1,.6,.25])),
  brais=enfant(PAR.forge,merge([[new THREE.IcosahedronGeometry(.5,1).scale(1.3,.35,.9).translate(-1.4,1.05,-.85)],[box(.42,.07,.1,.6,.92,.3)]]),verre([3,1,.2])),
  troll=enfant(PAR.pont,merge(trollP),vc({roughness:1}),true),yeux=enfant(PAR.pont,merge([-1,1].map(s=>[new THREE.SphereGeometry(.07,7,5).translate(s*.17,2.24,.74)])),verre([2.6,2,.3])),
  fente=enfant(PAR.cloche,fenteG,new THREE.MeshBasicMaterial({color:0xffffff,side:THREE.DoubleSide})),
  spectre=enfant(PAR.col,spectreG,new THREE.MeshBasicMaterial({vertexColors:true,transparent:true,depthWrite:false,blending:THREE.AdditiveBlending,opacity:0})),
  bague=enfant(PAR.col,new THREE.TorusGeometry(.2,.045,7,18),new THREE.MeshBasicMaterial({color:new THREE.Color(2.6,1.8,.5)}));
PAR.cloche.m.material.side=THREE.DoubleSide;troll.scale.setScalar(1.15);yeux.scale.setScalar(1.15);bague.visible=false;
/* pages dorées et rais de lumière */
const pageG=merge([[box(.62,.84,.03,0,0,0),0xf4e6c0],...[0,1,2,3,4].map(i=>[box(i===4?.24:.42,.03,.04,i===4?-.09:0,.24-i*.12,0),0x7a4a20])]),pages=[],rais=[];
const raiM=new THREE.ShaderMaterial({transparent:true,depthWrite:false,fog:false,side:THREE.DoubleSide,blending:THREE.AdditiveBlending,
  vertexShader:'varying float vA;varying vec3 vN,vV;void main(){vec4 w=modelMatrix*vec4(position,1.);vec3 o=modelMatrix[3].xyz;float d=distance(o.xz,cameraPosition.xz),y=clamp(position.y/60.,0.,1.);vA=(1.-y)*(1.-y)*smoothstep(8.,30.,d)*(1.-smoothstep(170.,330.,d))*.34;vN=mat3(modelMatrix)*normal;vV=cameraPosition-w.xyz;gl_Position=projectionMatrix*viewMatrix*w;}',
  fragmentShader:'varying float vA;varying vec3 vN,vV;void main(){float f=abs(dot(normalize(vN),normalize(vV)));gl_FragColor=vec4(1.6,1.05,.42,vA*f*f);}'});
const raiG=new THREE.CylinderGeometry(1.5,.35,60,14,1,true).translate(0,30,0);
for(const L of ACT){const p=mesh(pageG,vc({emissive:0xc08a30,emissiveIntensity:.5}),false),r=mesh(raiG,raiM,false);r.receiveShadow=false;p.visible=r.visible=false;pages.push(p);rais.push(r)}
/* torrent gelé sous le pont : un ruban qui suit le sol dessiné */
const TN=44,torG=(()=>{const g=new THREE.BufferGeometry(),n=TN+1,I=[],C=[],a=LIN('#9cc4d8'),b=LIN('#e6f0f6');for(let i=0;i<n;i++)for(let k=0;k<5;k++){const c=k===0||k===4?b:a,s=k===2?.82:1;C.push(c[0]*s,c[1]*s,c[2]*s);if(i<TN&&k<4){const q=i*5+k;I.push(q,q+5,q+1,q+1,q+5,q+6)}}
  g.setAttribute('position',new THREE.BufferAttribute(new Float32Array(n*15),3));g.setAttribute('color',new THREE.Float32BufferAttribute(C,3));g.setIndex(I);return g})(),torM=mesh(torG,vc({roughness:.16,metalness:.25,side:THREE.DoubleSide,flatShading:false}),false);torM.visible=false;
/* sentiers de lanternes : poteaux, potences et fanaux ; chaque tronçon mène à un lieu et s'éclaire tout à fait quand le lieu est trouvé */
const poteauG=merge([[cyl(.07,.1,2.7,6,0,1.35,0),BF],[box(.7,.08,.08,.28,2.6,0),BF],[box(.3,.36,.3,.55,2.28,0),FER],[new THREE.ConeGeometry(.27,.2,4).rotateY(PI/4).translate(.55,2.56,0),NE],[new THREE.ConeGeometry(.34,.35,7).translate(0,.12,0),NE]]);
let poteaux=null,lueP=null;const PO=[];
const TR=[['cabane',[pol(126,78),null]],['auberge',[pol(54,68),null]],['forge',['auberge',null]],['pont',['forge',null]],['cloche',[pol(172,104),pol(184,138),null]],['col',['cloche',null]]];
/* étincelles, fumées, feu follet, lanternes de la fête */
let fum=null,etin=null,fete=null;const FN=36,EN=46,LN=64,E0=[],F0=[];let sols={},sTroll=null,ponts=[];
const vb=Z.build;
Z.build=()=>{vb();const s0=_s;
  const S=[];for(const [id,W] of TR){const L=PAR[id],fin=L.w(L.pt[0],L.pt[1]+2),pts=W.map(q=>q===null?fin:typeof q==='string'?PAR[q].w(PAR[q].pt[0],PAR[q].pt[1]+2):q);
    for(let j=0;j<pts.length-1;j++)S.push([id,pts[j],pts[j+1]])}
  const dSeg=(x,z)=>{let m=99;for(const [,a,b] of S){const dx=b[0]-a[0],dz=b[1]-a[1],t=clamp(((x-a[0])*dx+(z-a[1])*dz)/(dx*dx+dz*dz),0,1);m=Math.min(m,Math.hypot(x-a[0]-dx*t,z-a[1]-dz*t))}return m};
  const Pt=PAR.pont,torr=(x,z)=>{const dx=x-Pt.x,dz=z-Pt.z,c=Math.cos(Pt.ry),q=Math.sin(Pt.ry);return Math.abs(dx*c-dz*q)<10&&Math.abs(dx*q+dz*c)<70};
  Z.ranger((x,z)=>ACT.some(L=>Math.hypot(x-L.x,z-L.z)<L.ran+2)||dSeg(x,z)<3.6||torr(x,z));
  poteaux=inst(poteauG,vc());for(const [id,a,b] of S){const l=Math.hypot(b[0]-a[0],b[1]-a[1]),n=Math.max(1,Math.round(l/15)),ux=(b[0]-a[0])/l,uz=(b[1]-a[1])/l;
    for(let i=1;i<=n;i++){const t=(i-.35)/n*l,s=i%2?1:-1,x=a[0]+ux*t-uz*s*2.1,z=a[1]+uz*t+ux*s*2.1;if(Math.hypot(x-Z.source[0],z-Z.source[1])<27||ACT.some(L=>Math.hypot(x-L.x,z-L.z)<L.ran*.55))continue;
      const ry=Math.atan2(-uz,ux)+(s>0?PI/2:-PI/2),o={id,x,z,ry,lx:x+Math.cos(ry)*.55,lz:z-Math.sin(ry)*.55,ph:rrE(0,9),y:0};PO.push(o);poteaux.add(x,0,z,1,1,1,ry)}}
  poteaux.make();poteaux.m.name='CIT-fanaux';lueP=points(PO.length,2.5);fum=points(FN,3.6,{blending:THREE.NormalBlending,opacity:.34});etin=points(EN,.42);fete=points(LN,6.5);
  for(let i=0;i<EN;i++)E0.push([rrE(-1,1),rrE(.4,1),rrE(-1,1),rrE(0,1)]);for(let i=0;i<LN;i++)F0.push([rrE(0,TAU),rrE(6,62),rrE(0,1),rrE(.6,1.4),rrE(0,9)]);
  const B=(L,u,v,hu,hv,h)=>{const p=L.w(u,v),s=sBox(Z,p[0],p[1],hu,hv,-L.ry,-20,h);s.dh=h;s.L=L;ponts.push(s);return s},C=(L,u,v,r,h)=>{const p=L.w(u,v),s=sCyl(Z,p[0],p[1],r,-20,h);s.dh=h;s.L=L;ponts.push(s);return s};
  B(PAR.cabane,0,0,2.7,2.3,4.2);B(PAR.cabane,3.9,-.6,.9,.6,1.1);B(PAR.cabane,-3.5,1.2,.6,.6,1.1);B(PAR.auberge,0,0,4.8,3.1,5.4);C(PAR.auberge,-3.4,3.7,.8,1.6);
  B(PAR.forge,-1.4,-1,1,.8,2.9);B(PAR.forge,0,-2,2.8,.25,2.9);C(PAR.forge,.6,.3,.5,.9);C(PAR.forge,4.6,.2,1,2.3);
  for(let i=0;i<14;i++){const x=-6.5+i;B(Pt,x,0,.53,1.5,ARC(x)+.2);for(const s of[-1,1])B(Pt,x,s*1.68,.53,.2,ARC(x)+.8+1.4)}
  for(const s of[-1,1])for(let i=0;i<4;i++)B(Pt,s*(7.4+i),0,.55,1.7,.05-i*.21);sTroll=C(Pt,0,0,1.5,4.6);sTroll.on=!st.pont;
  C(PAR.cloche,0,-1.6,5,6);C(PAR.cloche,-5.6,-2,2,4);C(PAR.cloche,5.6,-2,2,4);
  for(const s of[-1,1])C(PAR.col,s*9.6,0,3.2,7);B(PAR.col,0,-3.2,.85,.7,2.4);
  _s=s0};
const vu=Z.update;let feu=0,niv=0;
Z.update=lv=>{vu(lv);niv=lv;if(!poteaux||!Z.reg)return;const n=wneg(lv),p=wpos(lv);feu=sst(-5,-3,lv)*(.65+.45*p);
  for(const L of ACT){L.y=gVu(L.x,L.z);if(L.id==='pont'){const a=L.w(-7,0),b=L.w(7,0);L.y=Math.max(L.y,gVu(a[0],a[1])-.1,gVu(b[0],b[1])-.1)}else{let m=L.y;for(const q of[[-2,-2],[2,-2],[-2,2],[2,2]]){const w=L.w(q[0],q[1]);m=Math.min(m,gVu(w[0],w[1]))}L.y=lerp(L.y,m,.6)}
    L.m.position.set(L.x,L.y,L.z);L.m.rotation.y=L.ry;L.m.visible=true;L.m.material.color.setRGB(lerp(1.15,.85,n)+.15*p,lerp(1.12,.86,n)+.1*p,lerp(1.1,.95,n));
    const q=L.w(L.pt[0],L.pt[1]);L.px=q[0];L.pz=q[1];L.py=L.id==='pont'?L.y+ARC(L.pt[0])+.2:gVu(q[0],q[1])}
  for(const s of ponts)s.y1=s.L.y+s.dh;
  PO.forEach((o,i)=>{o.y=gVu(o.x,o.z)-.05;poteaux.a[i].y=o.y});poteaux.set();
  const Pt=PAR.pont,A=torG.attributes.position.array;for(let i=0;i<=TN;i++){const v=(i/TN-.5)*130,cx=Math.sin(v*.07)*2.2*sst(4,20,Math.abs(v));for(let k=0;k<5;k++){const w=(k-2)*(1.5+.3*Math.sin(v*.21+k)),[x,z]=Pt.w(cx+w,v),q=(i*5+k)*3;A[q]=x;A[q+1]=gVu(x,z)+(k===0||k===4?-.06:.1);A[q+2]=z}}
  torG.attributes.position.needsUpdate=true;torG.computeVertexNormals();torG.computeBoundingSphere();torM.visible=true};
/* ---------- Sons (nœuds audio de main.js) ---------- */
const son=()=>typeof AX!=='undefined'&&AX&&!(typeof soundOn!=='undefined'&&!soundOn);
const nt=(d,f,dur,v,w)=>{try{note(AX.currentTime+d,f,{wave:w||'triangle'},dur,v)}catch(_){}};
const SONS={cabane(){[392,494,587,784].forEach((f,i)=>nt(i*.22,f,1.1,.06,'sine'))},
  auberge(){[587,659,740,880,740,659,587,440,494,587,659,587].forEach((f,i)=>nt(i*.17,f,.26,.07));for(let i=0;i<6;i++)nt(i*.34,i%2?220:147,.3,.07)},
  forge(){},pont(){[98,82,73].forEach((f,i)=>nt(i*.5,f,.9,.12));[659,784].forEach((f,i)=>nt(2+i*.2,f,1.4,.05,'sine'))},
  cloche(){Z.sonner(1,Math.max(-2,niv)*.5-3);for(let i=0;i<3;i++)nt(1.2+i*2.2,41,1.9,.14,'sine')},col(){[880,784,659,587,494].forEach((f,i)=>nt(i*.38,f,1.8,.04,'sine'));nt(2.6,1568,1.6,.05,'sine')}};
/* ---------- Carte du lieu ---------- */
let carte=null,carteT=0;
function montrer(L){if(!carte){carte=document.createElement('div');carte.id='mz-lieu';carte.style.cssText='position:fixed;left:2.2%;top:12%;box-sizing:border-box;width:min(94vw,350px);max-height:82vh;overflow:hidden;display:flex;gap:12px;align-items:center;padding:10px 14px;background:linear-gradient(#211a14f2,#16110df2);border:1px solid #c9a45c;border-radius:6px;color:#efe7d6;font-family:"Cormorant Garamond",Georgia,serif;box-shadow:0 6px 24px #000a;opacity:0;transition:opacity .5s;pointer-events:none;z-index:41';document.body.appendChild(carte)}
  carte.innerHTML=(L.img?'<img alt="" src="img/zones/'+(L.img==='CIT-tableau-imperial'?'':'portraits/')+L.img+'.webp" style="width:30%;max-width:80px;aspect-ratio:3/4;object-fit:cover;border:1px solid #c9a45c;border-radius:4px">':'')+
    '<div><div style="letter-spacing:.1em;text-transform:uppercase;font-size:11px;color:#e8c77f">Lieu du livre · '+nb()+' sur 7</div><div style="font-size:19px;line-height:1.15">'+L.nom+'</div><div style="font-size:13px;opacity:.75;margin-bottom:3px">'+L.qui+'</div><div style="font-style:italic;font-size:15px;line-height:1.24">'+L.txt.replace(/ ([:;!?»])/g,'\u00a0$1').replace(/« /g,'«\u00a0')+'</div></div>';
  carte.style.opacity=1;carteT=9}
let enFete=0,feteDit=false;
function trouver(L){const neuf=!st[L.id];if(neuf){if(L.id==='pont')attenteTroll=3.2;st[L.id]=1;garder();if(Z.carillon)Z.carillon()}
  if(L.m)montrer(L);else if(typeof toast==='function')toast(L.nom,'Lieu du livre · '+nb()+' sur 7',L.txt);
  if(neuf&&nb()===7)enFete=7}
/* ---------- À chaque image ---------- */
const vt=Z.tick;let ar=0,av=null,invite=22,bainT=0,frappe=0,attenteTroll=0,trollK=st.pont?1:0,bagueOK=!!st.col;
Z.tick=(t,dt)=>{vt(t,dt);if(!poteaux||!Z.reg)return;dt=dt||.016;const H=P,cam=camera.position,ok=niv>-5,jeu=typeof mode!=='undefined'&&mode==='monde',ici=Math.hypot(H.x,H.z)<330;
  const bouge=av?Math.hypot(H.x-av[0],H.z-av[1])>.02:true;av=[H.x,H.z];ar=!jeu||!ok||bouge?0:ar+dt;
  if(carteT>0){carteT-=dt;if(carteT<=0||!jeu)carte.style.opacity=0,carteT=0}
  if(jeu&&ici&&nb()<7&&ok&&invite>0){invite-=dt;if(invite<=0){if(toastT>0)invite=2;else toast('Les lieux du livre','Saint-David-de-Falardeau · '+nb()+' sur 7','Suivez les lanternes et les rais dorés. Arrêtez-vous près d\'une page pour vivre la scène.')}}
  /* la source : rester au bain compte comme lieu trouvé */
  if(jeu&&Z.auBain()&&ok){bainT+=dt;if(bainT>12&&!st.source)trouver(PAR.source)}else bainT=0;
  if(jeu&&ok&&enFete>0){enFete-=dt;if(enFete<=0){feteDit=true;if(typeof toast==='function')toast('La fête des lanternes','Les sept lieux du livre sont trouvés','Le village lâche ses lanternes. Là-haut, quelqu\'un répond. Trois mots, et l\'hiver est moins long.');Z.sonner(3,Math.max(1,niv))}}
  if(!ici){for(let i=0;i<6;i++)pages[i].visible=rais[i].visible=false;for(const q of[lueP,fum,etin,fete])q.visible=false;return}
  /* pages, rais, arrêt */
  ACT.forEach((L,i)=>{const d=Math.hypot(H.x-L.px,H.z-L.pz),pg=pages[i],v=ok&&!st[L.id];pg.visible=v;rais[i].visible=v;
    if(v){pg.position.set(L.px,L.py+1.55+Math.sin(t*1.7+i)*.12,L.pz);pg.rotation.set(0,t*.9+i,.08*Math.sin(t+i));rais[i].position.set(L.px,L.py-.3,L.pz)}
    const pres=d<L.ray&&Math.abs(H.y-L.py)<2.5;if(!pres)L.arme=true;
    if(jeu&&ok&&pres&&ar>1.4&&L.arme){L.arme=false;L.t=0;if(son()&&SONS[L.id])SONS[L.id]();trouver(L);frappe=0}
    if(jeu&&L.t>=0){L.t+=dt;if(L.t>11)L.t=-1}
    L.on+=((L.t>=0?1:0)-L.on)*Math.min(1,dt*1.8)});
  const C1=PAR.cabane,A1=PAR.auberge,F1=PAR.forge,T1=PAR.pont,K1=PAR.cloche,I1=PAR.col,vac=.92+.05*Math.sin(t*5.3)+.03*Math.sin(t*13);
  {const k=(.1+(st.cabane?.9:.1)*feu+C1.on*.8)*vac;vCab.material.color.setRGB(1.5*k,.85*k,.32*k)}{const k=(.12+.95*feu+A1.on)*vac;vAub.material.color.setRGB(1.6*k,.9*k,.34*k)}
  {const k=(.12+feu*(.8+.2*Math.sin(t*2.2))+F1.on*.8);brais.material.color.setRGB(2.6*k,.75*k,.12*k)}
  /* le troll : assis au milieu, il se pousse quand on lui a dit vrai */
  if(jeu)attenteTroll=Math.max(0,attenteTroll-dt);
  // Lorsque la page disparaît sous le gel, laisser franchir le pont sans créditer la quête.
  if(!ok)trollK=1;
  else if(jeu)trollK+=((st.pont&&attenteTroll<=0?1:0)-trollK)*Math.min(1,dt*1.1);
  sTroll.on=ok&&trollK<.6;{const u=lerp(0,8.9,trollK),v=lerp(0,4.4,trollK),q=T1.w(8.9,4.4),y=lerp(ARC(0)+.15,gVu(q[0],q[1])-T1.y,trollK),r=-PI/2+Math.sin(t*.4)*.12;for(const o of[troll,yeux]){o.position.set(u,y,v);o.rotation.set(0,r,0)}
    troll.scale.set(1.15,1.15*(1+.018*Math.sin(t*1.1)),1.15);const cl=Math.sin(t*.7)>.985?0:1;yeux.visible=ok&&cl>0}
  /* la cloche : la fente luit au rythme de ce qui respire dessous */
  {const r=.5+.5*Math.sin(t*(K1.on>.3?1.5:.62)),k=(.1+.5*r*r)*(.4+feu*.6)+K1.on*r*2;fente.material.color.setRGB(.55*k+.02,1.0*k+.03,1.35*k+.05);K1.m.rotation.z=K1.on>.02?Math.sin(t*31)*.0025*K1.on:0}
  /* l'impératrice : elle paraît quand on approche, puis se défait en vapeur */
  {const d=Math.hypot(H.x-I1.x,H.z-I1.z),q=I1.t>=0?sst(7,2.5,I1.t):1,s=(st.col&&I1.t<0?.0:1)*sst(38,12,d)*q*(ok?1:0);spectre.visible=s>.01;spectre.material.opacity=s*(.42+.1*Math.sin(t*1.3));spectre.position.set(0,.35+.15*Math.sin(t*.8)+(1-q)*3.4,-2.0);spectre.scale.set(1+(1-q)*.8,1+(1-q)*.5,1+(1-q)*.8);
    const a=Math.atan2(H.x-I1.x,H.z-I1.z)-I1.ry;spectre.rotation.y=a;if(I1.t>4.5)bagueOK=true;bague.visible=bagueOK&&ok;if(bague.visible){bague.position.set(0,.75+.06*Math.sin(t*1.6),-2.9);bague.rotation.y=t}}
  /* fanaux des sentiers */
  lueP.visible=feu>0;if(feu>0){PO.forEach((o,i)=>{const b=feu*(st[o.id]?1.25:.7)*(.9+.1*Math.sin(t*6+o.ph)+.05*Math.sin(t*15+o.ph))*fogK(o.lx,o.y+2.3,o.lz),q=i*3;lueP.P[q]=o.lx;lueP.P[q+1]=o.y+2.27;lueP.P[q+2]=o.lz;lueP.C[q]=2.4*b;lueP.C[q+1]=1.3*b;lueP.C[q+2]=.42*b});lueP.up()}
  /* fumées des trois cheminées */
  {const S=[[C1,cab.chem,(st.cabane?1:.25)+C1.on],[A1,aub.chem,1+A1.on*.5],[F1,[-1.4,4.7,-1.5],1+F1.on]];fum.visible=feu>0;if(feu>0){for(let i=0;i<FN;i++){const s=S[i%3],w=s[0].w(s[1][0],s[1][2]),h=(t*.085+i*.0277*3+i*.31)%1,q=i*3,x=w[0]+h*h*5+Math.sin(t*.5+i)*h*.6,y=s[0].y+s[1][1]+h*8,z=w[1]+h*2.4;fum.P[q]=x;fum.P[q+1]=y;fum.P[q+2]=z;
      const f=Math.sin(Math.sqrt(h)*PI)*feu*.55*Math.min(1.3,s[2])*fogK(x,y,z)*sst(3,9,Math.hypot(x-cam.x,y-cam.y,z-cam.z));fum.C[q]=.72*f;fum.C[q+1]=.72*f;fum.C[q+2]=.78*f}fum.up()}}
  /* étincelles : le forgeron frappe cinq coups */
  if(F1.t>=0&&F1.t<6){const n=Math.floor(F1.t/.95);if(n>=frappe&&n<6){frappe=n+1;if(son()){nt(0,1480,.5,.09,'square');nt(0,2217,.7,.05,'sine');nt(.0,185,.12,.1)}}}
  etin.visible=F1.t>=0&&F1.t<7||bagueOK&&I1.t>=0;if(etin.visible){const fo=F1.t>=0,L=fo?F1:I1,w=fo?F1.w(.6,.3):I1.w(0,-2),ph=fo?F1.t%.95:I1.t%2,h0=fo?.95:.8;for(let i=0;i<EN;i++){const e=E0[i],q=i*3,k=Math.max(0,1-ph/(.45+.45*e[3]))*(fo&&F1.t>5.9?0:1);etin.P[q]=w[0]+e[0]*ph*2.4;etin.P[q+1]=L.y+h0+e[1]*ph*3.6-ph*ph*4.9;etin.P[q+2]=w[1]+e[2]*ph*2.4;etin.C[q]=3*k;etin.C[q+1]=(fo?1.5:2.4)*k;etin.C[q+2]=(fo?.35:1.4)*k}etin.up()}
  /* la fête : les lanternes montent du village tant que les sept lieux sont trouvés */
  fete.visible=nb()===7&&enFete<=0&&ok;if(fete.visible){for(let i=0;i<LN;i++){const e=F0[i],h=(t*.013*e[3]+e[2])%1,q=i*3,x=Math.cos(e[0])*e[1]+h*26+Math.sin(t*.25+e[4])*2.5,y=9+h*85,z=Math.sin(e[0])*e[1]+Math.cos(t*.2+e[4])*2.5+h*9,b=sst(0,.08,h)*sst(1,.72,h)*(1.1+.2*Math.sin(t*4+e[4]))*Math.max(.35,fogK(x,y,z));fete.P[q]=x;fete.P[q+1]=y;fete.P[q+2]=z;fete.C[q]=3.2*b;fete.C[q+1]=1.35*b;fete.C[q+2]=.3*b}fete.up()}
};
Z.lieuxLivre={L:LI,etat:st,trouver,nb};   /* pour les bancs d'essai */
})();
