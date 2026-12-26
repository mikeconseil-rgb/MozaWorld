/* Les Royaumes Mosaïque 2.60 : le fusil laser d'Arnaud (16 déc. 2026).
   Demande : « donne-lui un fusil laser qui fait des gros trous et des explosions ». Arnaud seulement (menu pause → Héros).
   Touche F, bouton Y de la manette, sceau « Laser » au doigt. Le rayon part devant lui et touche le sol une vingtaine de mètres
   plus loin (plus près si le terrain monte) : explosion de couleurs, éclats de roche, et un vrai cratère creusé dans le sol
   (core.js : creuser, creux), dans lequel on peut descendre. On ne creuse ni sous un bâtiment, ni près d'une Pierre, ni sous le
   parcours de lave ; là, il reste l'explosion. Jouet de dessin animé : il ne blesse personne.
   Poids : un rayon, trois explosions, 320 étincelles et 14 éclats, créés une fois et réemployés ; aucune lumière de plus. */
(function(){
const PORTEE=70,RAYON=8.5,PROF=3.4;
/* Que l'Omnimessie bénisse ce rayon, et pardonne au sol ses cratères. */
let recharge=0,T=0,prets=false,rayon=null,halo=null,expl=[],etinc=null,eclats=[],braises=[],nE=0;
/* Le point touché reste celui du tir. Seul le départ du trait suit le canon,
   après la pose du bras et la mise à jour de la position du héros dans move. */
const impact=new THREE.Vector3(),depart=new THREE.Vector3(),direction=new THREE.Vector3(),axe=new THREE.Vector3(0,1,0);
function calerRayon(){
  const R=hero.userData.R;
  if(HEROS_QUI!=='arnaud'||!R||!R.bouche){rayon.visible=halo.visible=false;return}
  R.bouche.getWorldPosition(depart);
  direction.subVectors(impact,depart);
  const longueur=direction.length();
  if(longueur<1e-6){rayon.visible=halo.visible=false;return}
  rayon.position.lerpVectors(depart,impact,.5);
  rayon.quaternion.setFromUnitVectors(axe,direction.divideScalar(longueur));
  halo.position.copy(rayon.position);halo.quaternion.copy(rayon.quaternion);
  rayon.scale.y=halo.scale.y=longueur}
const basique=(r,g,b,o)=>new THREE.MeshBasicMaterial(Object.assign({color:new THREE.Color(r,g,b)},o||{}));
const additif={transparent:true,blending:THREE.AdditiveBlending,depthWrite:false,fog:false};
function preparer(){prets=true;const debut=scene.children.length;
  rayon=new THREE.Mesh(new THREE.CylinderGeometry(1,1,1,8,1,true),basique(2.6,3,3,{fog:false}));halo=new THREE.Mesh(new THREE.CylinderGeometry(1,1,1,8,1,true),basique(.2,1.6,2.2,Object.assign({opacity:.55},additif)));
  for(const m of[rayon,halo]){m.visible=false;m.frustumCulled=false;scene.add(m)}
  for(let i=0;i<3;i++){const boule=new THREE.Mesh(new THREE.SphereGeometry(1,14,10),basique(3,2,.7,additif)),onde=new THREE.Mesh(new THREE.RingGeometry(.78,1,28),basique(2.6,1.2,.3,Object.assign({side:THREE.DoubleSide},additif))),
      coeur=new THREE.Mesh(new THREE.SphereGeometry(1,10,8),basique(.5,2.4,3,additif));onde.rotation.x=-PI/2;
    for(const m of[boule,onde,coeur]){m.visible=false;scene.add(m)}expl.push({boule,onde,coeur,t:9})}
  {const N=320,pos=new Float32Array(N*3),col=new Float32Array(N*3),g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.BufferAttribute(pos,3));g.setAttribute('color',new THREE.BufferAttribute(col,3));
    const pts=new THREE.Points(g,new THREE.PointsMaterial(Object.assign({size:.6,vertexColors:true},additif)));pts.frustumCulled=false;pts.visible=false;scene.add(pts);
    etinc={pts,pos,col,N,v:new Float32Array(N*3),vie:new Float32Array(N),n:0}}
  for(let i=0;i<14;i++){const m=new THREE.Mesh(new THREE.DodecahedronGeometry(.35+((i*7)%5)*.12,0),M(0x2c2622,{roughness:.95}));m.visible=false;m.castShadow=true;scene.add(m);eclats.push({m,v:[0,0,0],r:[0,0,0],t:0})}
  for(let i=0;i<4;i++){const m=new THREE.Mesh(new THREE.SphereGeometry(1,12,8),basique(.55,.15,.02,Object.assign({opacity:0},additif)));m.visible=false;scene.add(m);braises.push({m,t:9})}
  CIT.effetsCenote.push(...scene.children.slice(debut))}
function son(f){if(typeof AX==='undefined'||!AX||!soundOn)return;try{f(AX.currentTime)}catch(_){}}
/* « piou » du rayon, puis le boum */
function sonTir(retard){son(t=>{const o=AX.createOscillator(),g=AX.createGain();o.type='sawtooth';o.frequency.setValueAtTime(1900,t);o.frequency.exponentialRampToValueAtTime(240,t+.2);
  g.gain.setValueAtTime(.0001,t);g.gain.linearRampToValueAtTime(.09,t+.01);g.gain.exponentialRampToValueAtTime(.0001,t+.24);o.connect(g);g.connect(typeof master!=='undefined'&&master?master:AX.destination);o.start(t);o.stop(t+.26);
  if(typeof perc==='function'){perc(t+retard,'t',1.5);perc(t+retard+.05,'t',1)}[196,147,98].forEach((f,i)=>note(t+retard+i*.05,f,SIN,.5,.1))})}
function exploser(x,y,z,sol){const E=expl[nE=(nE+1)%expl.length];E.t=0;E.sol=sol;for(const m of[E.boule,E.onde,E.coeur]){m.position.set(x,y+(m===E.onde?.4:1),z);m.visible=true}
  const F=etinc,teintes=[[3,1.5,.3],[3,2.6,.6],[.5,2.4,3],[3,.6,1.6],[1,3,.8]];
  for(let i=0;i<110;i++){const j=F.n=(F.n+1)%F.N,a=Math.random()*TAU,b=Math.acos(Math.random()),s=8+Math.random()*20;
    F.pos[j*3]=x;F.pos[j*3+1]=y+.5;F.pos[j*3+2]=z;F.v[j*3]=Math.sin(b)*Math.cos(a)*s;F.v[j*3+1]=Math.cos(b)*s+5;F.v[j*3+2]=Math.sin(b)*Math.sin(a)*s;F.vie[j]=.8+Math.random()*1.1;
    const c=teintes[(Math.random()*teintes.length)|0];F.col[j*3]=c[0];F.col[j*3+1]=c[1];F.col[j*3+2]=c[2]}
  if(sol)for(const e of eclats){const a=Math.random()*TAU,s=5+Math.random()*9;e.m.position.set(x,y+.6,z);e.m.visible=true;e.v=[Math.cos(a)*s,9+Math.random()*10,Math.sin(a)*s];e.r=[Math.random()*8,Math.random()*8,Math.random()*8];e.t=0}}
function animer(dt){if(recharge>0)recharge-=dt;if(!prets)return;
  if(rayon.visible){rayon.userData.t-=dt;const k=Math.max(0,rayon.userData.t/.24);rayon.scale.x=rayon.scale.z=.09*k;halo.scale.x=halo.scale.z=.32*k;if(k<=0)rayon.visible=halo.visible=false}
  for(const E of expl){if(E.t>2)continue;E.t+=dt;const t=E.t,a=Math.min(1,t/.45);
    E.boule.visible=t<.45;E.boule.scale.setScalar(1+a*8.5);E.boule.material.opacity=1-a;
    E.coeur.visible=t<.22;E.coeur.scale.setScalar(.5+t/.22*4);E.coeur.material.opacity=1-t/.22;
    const b=Math.min(1,t/.7);E.onde.visible=t<.7&&E.sol;E.onde.scale.setScalar(1+b*15);E.onde.material.opacity=.9*(1-b)}
  {const F=etinc;let vivant=false;for(let j=0;j<F.N;j++){if(F.vie[j]<=0){F.pos[j*3+1]=-9999;continue}vivant=true;F.vie[j]-=dt;F.v[j*3+1]-=22*dt;for(let k=0;k<3;k++)F.pos[j*3+k]+=F.v[j*3+k]*dt;
      if(F.vie[j]<.4){const f=Math.pow(.03,dt);F.col[j*3]*=f;F.col[j*3+1]*=f;F.col[j*3+2]*=f}}
    F.pts.visible=vivant;if(vivant){F.pts.geometry.attributes.position.needsUpdate=true;F.pts.geometry.attributes.color.needsUpdate=true}}
  for(const e of eclats){if(!e.m.visible)continue;e.t+=dt;e.v[1]-=24*dt;const p=e.m.position;p.x+=e.v[0]*dt;p.y+=e.v[1]*dt;p.z+=e.v[2]*dt;e.m.rotation.x+=e.r[0]*dt;e.m.rotation.y+=e.r[1]*dt;
    if(e.t>.3&&(p.y<ground(p.x,p.z)-.2||e.t>4))e.m.visible=false}
  for(const B of braises){if(B.t>7)continue;B.t+=dt;B.m.visible=B.t<7;B.m.material.opacity=.1*Math.max(0,1-B.t/7)*(.8+.2*Math.sin(T*9+B.t))}}
window.tirerLaser=function(){if(typeof HEROS_QUI==='undefined'||HEROS_QUI!=='arnaud'||mode!=='monde'||!started||recharge>0)return false;if(!prets)preparer();recharge=.45;
  const fx=Math.sin(P.yaw),fz=Math.cos(P.yaw);P.face=P.yaw;hero.userData.vise=.55;
  /* le rayon part du canon et descend doucement : il touche le sol à une vingtaine de mètres sur le plat */
  const x0=P.x+fx*.9,y0=P.y+.95,z0=P.z+fz*.9;let x=x0,y=y0,z=z0,touche=false;
  for(let d=1;d<=PORTEE;d+=.75){x=x0+fx*d;z=z0+fz*d;y=y0-d*.05;const g=d<3?ground(x,z):stand(x,z,y).g;if(g>=y-.05){y=Math.max(g,y-.4);touche=true;break}}
  const L=Math.hypot(x-x0,y-y0,z-z0);
  impact.set(x,y,z);rayon.scale.set(.09,L,.09);halo.scale.set(.32,L,.32);
  rayon.visible=halo.visible=true;rayon.userData.t=.24;calerRayon();
  /* le trou : seulement en terrain libre */
  let trou=false;
  if(touche&&Math.abs(y-ground(x,z))<1.2){const Z=zoneAt(x,z);let libre=!!Z&&!(typeof laveDedans==='function'&&laveDedans(x,z));
    if(libre&&Z.alt&&Math.hypot(Z.alt.x-x,Z.alt.z-z)<RAYON+12)libre=false;
    if(libre)for(const s of solids){const r=s.t?s.r:Math.hypot(s.hx,s.hz);if(Math.hypot(s.x-x,s.z-z)<RAYON+r+1.5){libre=false;break}}
    if(libre&&typeof secrets!=='undefined')for(const s of secrets)if(s.Z===Z){try{const p=s.pos();if(Math.hypot(p[0]-x,p[2]-z)<RAYON+4){libre=false;break}}catch(_){}}
    if(libre)for(const l of Z.lieux||[])if(Math.hypot(l.x-x,l.z-z)<RAYON+8){libre=false;break}
    if(libre)trou=creuser(x,z,RAYON,PROF);
    if(trou){const B=braises.reduce((a,b)=>b.t>a.t?b:a);B.t=0;B.m.scale.set(RAYON*.2,.5,RAYON*.2);B.m.position.set(x,ground(x,z)+.1,z);if(typeof CULL!=='undefined')CULL.dirty=true}}
  exploser(x,touche?ground(x,z)+(trou?PROF*.5:0):y,z,touche);sonTir(Math.min(.25,L/300));
  if(window.MZ&&window.MZ.laser)window.MZ.laser.dernier={x,y,z,touche,trou};return true};
/* l'horloge du fusil suit celle du jeu (en pause, tout s'arrête) */
const _moveArnaud=move;move=function(dt){_moveArnaud(dt);if(dt>0){T+=dt;try{animer(dt)}catch(e){console.log('fusil laser :',e)}}
  if(rayon&&rayon.visible)calerRayon()};
if(window.MZ)window.MZ.laser={tirer:()=>{recharge=0;return window.tirerLaser()},get crateres(){return CRAT.size},dernier:null};
})();
