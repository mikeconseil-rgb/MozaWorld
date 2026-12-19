/* Le lutrin : Arène du plateau (28 nov. 2026).
   Demandes de l'utilisateur : « un mode arène avec seulement le plateau. Pour commencer chaque joueur choisit une tuile libre et la
   sélectionne. Fin du tour. Elle est à nous. » ; « une belle interface pour jouer avec les tuiles, comme posée sur un lutrin, avec ses
   effets de verre, de magie, de synergie » ; « un gameplay pensé Pixel Pro » ; puis, après l'essai : « je veux les cartes générées avec
   les rosaces » et « ajoute un zoom convaincant ».
   Le plateau est un monde de la banque (tv/mondes, rosaces des royaumes) : chaque faction part de sa fleur, le cœur et le monde
   sauvage sont libres. Une Ombre au contact peut être purifiée en renonçant aux combats du tour.
   Partie locale dans « lutrin-partie ». L'exploration lit les réveils de chaque monde. */
(function(){
'use strict';
const NS='http://www.w3.org/2000/svg';
const ZI=window.LUTRIN_ZONES||{};
const BANQUE=(typeof MONDES_BANQUE!=='undefined'?MONDES_BANQUE:[]);
const FAC={
  ...Object.fromEntries(Object.entries(window.MZ_PEUPLES).map(([k,p])=>[k,{...p,k,mana:k,col:({Feu:'#e0643a',Pierre:'#c4407e',Vent:'#b9a6f0',Glace:'#8fd0f5',Eau:'#2f8fd0','Sève':'#62b544'})[k]}])),
  Ombre: {k:'Ombre', nom:'L\'Ombre',               col:'#7a4a9a',dev:'Le monde sauvage'}};
const ROUE=['Feu','Pierre','Vent','Glace','Eau','Sève'];
/* 28 nov. (« je veux voir aussi les factions par un code couleur ou icône ») : un sigle par faction, blanc sur sa couleur */
// Silhouettes des habitats, réservées au choix du peuple. Le sigle de jeu reste celui du plateau.
const HABITAT={
 Glace:'M5 29H87L94 23M12 35H79L86 29M21 29V17L39 9L56 17V29M26 17H51M35 29V21H42V29M59 29V19L69 14L80 19V29M68 14V4L80 7L68 10M10 38H33M51 38H72',
 Feu:'M7 34H89M14 34Q12 22 24 16V5H34V16Q45 23 44 34M22 34V29A7 7 0 0 1 36 29V34M49 34V17L61 12V5H68V15L80 10V34M54 23H76M54 28H76M21 9H37M13 24H43',
 Pierre:'M6 36H90M13 36V27H22V21H31V15H40V9H55V36M61 36V19H71V26H82V36M10 8L85 16M16 5V23M81 9V23M45 15H50M45 21H50M45 27H50',
 Vent:'M7 21Q44 34 89 13Q80 32 48 33Q20 34 7 21ZM18 21L47 6L78 15M47 6V24M29 17V24M65 13V20M12 37H58M22 32V37M34 34V37M68 6H81M79 9H92',
 Eau:'M6 36Q13 31 20 36T34 36T48 36T62 36T76 36T90 36M12 31V14H82V31M8 14L26 5H70L87 14M21 14V29M75 14V29M39 22A9 9 0 1 0 57 22A9 9 0 1 0 39 22M48 13V31M39 22H57M60 22H75M21 22H36',
 Sève:'M5 33Q50 20 91 33M17 29V19Q22 5 42 11V26M26 27V17L34 10M46 37V3M53 37V4M53 15Q76 5 83 22V30M62 13L72 22V28M17 20H42M53 22H83M35 38L46 30M53 30L63 38'
}
const habitat=k=>`<svg aria-hidden="true" viewBox="0 0 96 42" style="display:block;width:76px;height:33px;margin:auto;color:var(--c)" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linejoin="round" stroke-linecap="round"><path d="${HABITAT[k]}"/></svg>`
const SIGLE={
  Feu:   {f:'M0 -.85C.35 -.4 .6 -.15 .55 .25C.5 .65 .2 .85 0 .85C-.2 .85 -.5 .65 -.55 .25C-.6 -.1 -.35 -.3 -.2 -.55C-.1 -.25 0 -.2 .1 -.15C.15 -.4 .1 -.6 0 -.85Z'},
  Pierre:{f:'M-.62 .72H.62V.36H-.62ZM-.46 .24H.46V-.12H-.46ZM-.3 -.24H.3V-.6H-.3Z'},
  Vent:  {s:'M-.72 -.22H.3A.3 .3 0 1 0 .05 -.58M-.72 .18H.5A.3 .3 0 1 1 .28 .58'},
  Glace: {s:'M0 -.8V.8M-.69 -.4L.69 .4M-.69 .4L.69 -.4M-.2 -.65L0 -.45L.2 -.65M-.2 .65L0 .45L.2 .65'},
  Eau:   {s:'M-.75 -.25Q-.4 -.55 -.05 -.25T.75 -.25M-.75 .3Q-.4 0 -.05 .3T.75 .3'},
  Sève:  {f:'M-.6 .65C-.72 -.1 -.1 -.72 .7 -.7C.72 .1 .1 .72 -.6 .65Z',s:'M-.55 .6L.3 -.3'},
  Ombre: {f:'M.3 -.78A.8 .8 0 1 0 .3 .78A.6 .6 0 1 1 .3 -.78Z'}};
const sigleSVG=(k,cls)=>{const g=SIGLE[k]||{};return`<svg class="${cls||'sigle'}" viewBox="-1.1 -1.1 2.2 2.2" aria-hidden="true"><circle r="1" fill="${FAC[k].col}"/>`+
  (g.f?`<path d="${g.f}" transform="scale(.72)" fill="#fff8e8"/>`:'')+(g.s?`<path d="${g.s}" transform="scale(.72)" fill="none" stroke="${g.f?FAC[k].col:'#fff8e8'}" stroke-width="${g.f?.14:.2}" stroke-linecap="round" stroke-linejoin="round"/>`:'')+'</svg>'};
const opposees=(a,b)=>{const i=ROUE.indexOf(a),j=ROUE.indexOf(b);return i>=0&&j>=0&&Math.abs(i-j)===3};
/* la partie d'exploration (si elle existe) : son monde, et la zone où se trouvait le héros (figurine sur le plateau) */
const lire=k=>{try{return localStorage.getItem(k)}catch(e){return null}};
const JEU=(()=>{let s=null;try{s=JSON.parse(lire('mz-tv-1')||'null')}catch(e){}const m=lire('mz-monde');
  return{save:!!(s&&s.lv),pos:s&&s.pos,monde:m&&BANQUE.some(b=>b.id===m)?m:null,ici:lire('mz-lutrin-ici')}})();
const ROSACES=[...(JEU.monde?[['jeu','Votre monde']]:[]),['hasard','Au hasard'],['0','Les Cinq Soleils'],['1','La Rose de sang'],['2','La Grande Rosace'],['4','La Couronne de losanges'],['5','La Corolle du Sénat'],['mix','Cinq fleurs différentes']]
  .filter(r=>r[0]==='hasard'||r[0]==='jeu'||BANQUE.some(m=>m.rosace===r[0]));
const TYPES={CIT:'Citadelle',DON:'Donjon',ANT:'Antre',MAR:'Assemblée',RES:'Ressource'};
/* icônes gravées, en unités (rayon 1) */
const ICONE={
  CIT:'M-.55 .8V-.35H-.78V-.8H-.48V-.58H-.16V-.8H.16V-.58H.48V-.8H.78V-.35H.55V.8ZM-.18 .8V.35A.18 .18 0 0 1 .18 .35V.8',
  DON:'M-.7 .8V-.05A.7 .7 0 0 1 .7 -.05V.8ZM-.3 .8V.12A.3 .3 0 0 1 .3 .12V.8M-.7 .8H.7',
  ANT:'M-.62 -.72Q-.15 0 -.52 .78M-.02 -.86Q.42 0 0 .86M.58 -.72Q.98 0 .5 .78',
  MAR:'M-.82 -.38L0 -.86L.82 -.38ZM-.55 -.28V.58M0 -.28V.58M.55 -.28V.58M-.85 .76H.85',
  RES:'M0 -.86L.62 -.2L0 .86L-.62 -.2ZM-.62 -.2H.62M0 -.86L-.2 -.2L0 .86L.2 -.2Z'};

/* boucle de fluidité 1 : les dessins du plateau fixe n'ont plus d'attribut transform (chacun créait un nœud de transformation
   et un morceau de peinture à part : des milliers, recalculés à chaque image). On recalcule plutôt leurs coordonnées. */
const CACHE_TP=new Map();
function tp(d,k,x,y){const cle=d+'|'+k.toFixed(2)+'|'+x.toFixed(1)+'|'+y.toFixed(1);let r=CACHE_TP.get(cle);if(r)return r;
  const T_=d.match(/[A-Za-z]|-?\d*\.?\d+(?:e-?\d+)?/g);let o='',c='',n=[];const fx=v=>(v*k+x).toFixed(1),fy=v=>(v*k+y).toFixed(1);
  const flush=()=>{if(!c)return;const a=n.map(Number);let i=0;
    if(c==='Z'){o+='Z';}
    else if(c==='H'){for(;i<a.length;i++)o+='H'+fx(a[i])}
    else if(c==='V'){for(;i<a.length;i++)o+='V'+fy(a[i])}
    else if(c==='A'){for(;i+6<a.length+0&&i<a.length;i+=7)o+=`A${(a[i]*k).toFixed(1)} ${(a[i+1]*k).toFixed(1)} ${a[i+2]} ${a[i+3]} ${a[i+4]} ${fx(a[i+5])} ${fy(a[i+6])}`}
    else{o+=c;for(;i<a.length;i+=2)o+=(i?' ':'')+fx(a[i])+' '+fy(a[i+1])}
    n=[]};
  for(const t of T_){if(/[A-Za-z]/.test(t)){flush();c=t}else n.push(t)}flush();CACHE_TP.set(cle,o);return o}

/* ---------- état ---------- */
const S={joueurs:[],own:[],niv:[],tour:0,tourNum:1,sel:-1,fini:true,choixFac:'Feu',nbRivaux:3,duree:20,rosace:JEU.monde?'jeu':'hasard',ici:-1,son:true,portrait:null,monde:null};
const T=[];      // tuiles : {i, id, p, c, r (rayon intérieur), v (voisines), roy (fleur), mort, info}
const ARETES=[]; // arêtes partagées : {a, b, p1, p2}
let BB=null;     // boîte du monde
const cam={cx:0,cy:0,w:4000},cible={cx:0,cy:0,w:4000,actif:false};
let pxW=1,pxH=1;

/* ---------- monde ---------- */
function chargerMonde(id,suite){
  if(window.MONDE_GEN&&window.MONDE_GEN.id===id){suite();return}
  window.MONDE_GEN=null;const s=document.createElement('script');s.src='mondes/'+id+'.js';
  s.onload=()=>suite();s.onerror=()=>{alerte('Monde introuvable : '+id)};document.head.appendChild(s)}
function choisirMondeId(){if(S.rosace==='jeu'&&JEU.monde)return JEU.monde;const L0=BANQUE.filter(m=>S.rosace==='hasard'||m.rosace===S.rosace),L=L0.filter(m=>!m.facs||m.facs.includes(S.choixFac));const B=L.length?L:L0.length?L0:BANQUE;
  return B.length?B[Math.floor(Math.random()*B.length)].id:null}
function preparer(){
  const M=window.MONDE_GEN,portrait=innerHeight>innerWidth;S.portrait=portrait;
  T.length=0;ARETES.length=0;MILIEUX.clear();
  const tr=portrait?(q=>[-q[1],q[0]]):(q=>[q[0],q[1]]);
  M.tuiles.forEach((d,i)=>{const p=d.p.map(tr);let x=0,y=0;p.forEach(q=>{x+=q[0];y+=q[1]});const c=[x/p.length,y/p.length];
    let r=1e9;for(let k=0;k<p.length;k++)r=Math.min(r,distSeg(c,p[k],p[(k+1)%p.length]));
    const inf=(ZI[d.id]||ZI[d.id.replace(/\d+$/,'')]||['Zone',d.m||'RES','','']).slice();
    /* 28 nov. (« le statut de faction de la zone : soit neutre, avec les deux choix possibles de faction, soit la faction, soit l'Ombre »,
       « chaque zone doit avoir une faction pour son plus et une pour son moins », « une faction opposée mais qui tire avec le background ») :
       pôle + issu du mana avant équilibrage ; pôle − = une faction non alliée choisie d'après le fond de la zone (tv/tools/lutrin-zones.js). */
    const mana=FAC[inf[3]]&&inf[3]!=='Ombre'?inf[3]:ROUE[h(d.id)%6],im=ROUE.indexOf(mana),moins=FAC[inf[4]]&&inf[4]!=='Ombre'&&inf[4]!==mana?inf[4]:ROUE[(im+3)%6];
    T.push({i,id:d.id,p,c,r,v:[],roy:d.r,mort:!!d.m,info:inf,choix:window.MZ_POLES_MONDES?.[M.id]?.[d.id]?.slice()||[mana,moins],poles:[inf[5]||'',inf[6]||'']})});
  const key=q=>Math.round(q[0])+','+Math.round(q[1]),E={};
  T.forEach(t=>{for(let k=0;k<t.p.length;k++){const a=t.p[k],b=t.p[(k+1)%t.p.length],ka=key(a),kb=key(b),e=ka<kb?ka+'|'+kb:kb+'|'+ka;(E[e]=E[e]||[]).push({i:t.i,a,b})}});
  for(const e in E){const l=E[e];if(l.length===2&&l[0].i!==l[1].i){ARETES.push({a:l[0].i,b:l[1].i,p1:l[0].a,p2:l[0].b});T[l[0].i].v.push(l[1].i);T[l[1].i].v.push(l[0].i)}}
  garantirDepart();ecarterOmbre();
  let x0=1e9,y0=1e9,x1=-1e9,y1=-1e9;T.forEach(t=>t.p.forEach(q=>{x0=Math.min(x0,q[0]);y0=Math.min(y0,q[1]);x1=Math.max(x1,q[0]);y1=Math.max(y1,q[1])}));
  BB={x0,y0,x1,y1,w:x1-x0,h:y1-y0,cx:(x0+x1)/2,cy:(y0+y1)/2}}
/* 13 déc. (utilisateur : « il y a parité dans les factions? », puis carte « Une fleur par faction, la vôtre ») : chaque fleur garde
   une faction (le pôle + de ses zones), et vous partez dans la fleur de la faction choisie ; les rivaux prennent les autres fleurs,
   chacun avec la faction de sa fleur. perm[r] = le royaume qui part dans la fleur r (gardé dans la sauvegarde). */
function facFleurs(){const N={};T.forEach(t=>{if(t.roy===undefined||t.mort)return;const c=(N[t.roy]=N[t.roy]||{});c[t.choix[0]]=(c[t.choix[0]]||0)+1});
  const F=[];for(const r in N)F[r]=Object.keys(N[r]).sort((a,b)=>N[r][b]-N[r][a])[0];return F}
function tirerFleurs(){const F=facFleurs(),nb=F.length;let moi=F.indexOf(S.choixFac);if(moi<0)moi=0;
  const autres=[...Array(nb).keys()].filter(r=>r!==moi).sort(()=>Math.random()-.5),perm=Array(nb);perm[moi]=0;autres.forEach((r,n)=>perm[r]=n+1);
  const ordre=[moi].concat(autres);return {perm,facs:ordre.map(r=>F[r])}}
function placerFleurs(perm){if(Array.isArray(perm))T.forEach(t=>{if(t.roy!==undefined&&perm[t.roy]!==undefined)t.roy=perm[t.roy]});
  /* 13 déc. (utilisateur, carte « Ma Citadelle de départ = Saint-David-de-Falardeau ») : la première Citadelle de votre fleur prend le nom, l'histoire
     et les pôles de Saint-David-de-Falardeau (Mémoire + Glace, Oubli − Feu), et ouvre son livre dont vous êtes le héros (tv/livre.html). */
  const c=T.find(t=>t.roy===0&&t.info[1]==='CIT'&&!t.mort),id=citDepart(S.choixFac),z=ZI[id];if(!c||!z)return;
  if(id==='CIT'){c.info=ZI.CIT.slice();c.info[5]='Mémoire';c.info[6]='Oubli';c.choix=['Glace','Feu'];c.poles=['Mémoire','Oubli'];c.livre='CIT';return}
  c.chronique=id;c.info=z.slice();c.choix=[z[3],FAC[z[4]]&&z[4]!==z[3]?z[4]:ROUE[(ROUE.indexOf(z[3])+3)%6]];c.poles=[z[5]||'',z[6]||''];delete c.livre}
/* 13 déc. (utilisateur, carte « Nom au menu de départ ») : chaque faction a sa Citadelle de départ, nommée au menu ; Glace garde
   Saint-David-de-Falardeau et son livre, les autres prennent la première Citadelle de leur faction dans les fiches des zones. */
function citDepart(k){if(k==='Glace'&&ZI.CIT)return 'CIT';for(const id in ZI)if(ZI[id][1]==='CIT'&&ZI[id][3]===k&&id!=='CIT')return id;return 'CIT'}
const nomCourt=id=>((ZI[id]||[''])[0]).split(',')[0];
/* nom de la Citadelle de départ d'un royaume (le 13 déc., « 3... Non » : ne plus l'écrire dans la barre ni la fiche) */
/* … et une vague de lumière part de votre Citadelle et traverse votre fleur, tuile après tuile. */
function eveilFleur(){const c=T.find(t=>t.roy===0&&t.info[1]==='CIT'&&!t.mort);if(!c)return;son('eveil');
  const col=S.joueurs[0]?FAC[S.joueurs[0].k].col:'#ffd76a',F=T.filter(t=>S.own[t.i]===0).map(t=>[t,Math.hypot(t.c[0]-c.c[0],t.c[1]-c.c[1])]).sort((a,b)=>a[1]-b[1]),dm=F.length?F[F.length-1][1]||1:1;
  F.forEach(([t,d])=>setTimeout(()=>{eclat(t.i);if(t===c)etincelles(t,col)},120+900*d/dm))}
function nomRoyaume(o){const c=T.find(t=>t.roy===o&&t.info[1]==='CIT'&&!t.mort);return c?c.info[0]:(S.joueurs[o]?FAC[S.joueurs[o].k].nom:'')}
/* 13 déc. (utilisateur, relayé par le fil Unreal) : « une zone zéro ne produit rien », puis « Un Hobbit » ; « ce Hobbit est très
   faible » ; « il doit se rendre dans un Donjon » ; « on préfère les laisser là à rien faire. Donc signaler une Antre à développer ».
   Une Ressource au niveau 0 ne verse rien. Un Antre au niveau 0 fait naître un Hobbit : force 1, 2 une fois armé au Donjon, sans
   autre bonus (valeurs provisoires) ; il ne part que vers un Donjon, puis vise comme les autres une tuile collée au royaume.
   Un tel Antre n'a pas de lien automatique et porte un signal fixe « à développer » au lieu de clignoter. */
/* 30 nov. (utilisateur, « 1 ») : chaque fleur de départ doit avoir au moins un Antre et un Donjon.
   13 déc. (utilisateur : « j'avais un Donjon qui n'avait pas la bonne tuile, faudrait valider ») : on changeait le type d'une
   Ressource et le Donjon se retrouvait sur un hexagone. La forme fait toujours le type. La portée de quatre cases essayée ensuite
   a été refusée (« 2. non ») ; choix « Donjon dans la fleur de départ » : ce sont les mondes eux-mêmes qui ont été refaits
   (tv/tools/mondes/reparer.js). Ici on ne fait plus que marquer une fleur incomplète, pour le test de fumée. */
const COTES={RES:6,ANT:6,MAR:4,DON:5,CIT:10};
function garantirDepart(){const fleurs={};T.forEach(t=>{if(t.roy!==undefined&&!t.mort)(fleurs[t.roy]=fleurs[t.roy]||[]).push(t)});
  for(const r in fleurs){const F=fleurs[r];for(const ty of ['ANT','DON'])if(!F.some(t=>t.info[1]===ty))F[0].sansType=(F[0].sansType||'')+ty}}
/* 13 déc. (utilisateur : « les zones d'ombre devraient être à X cases des royaumes au départ ») : au début, toute zone d'Ombre à
   moins de X cases d'une fleur de départ redevient une zone libre. X = 3 (lecture « au moins X » et valeur provisoires, les mêmes
   que sous Unreal) ; ?ombre=N pour essayer. */
const OMBRE_DISTANCE=Math.max(0,Math.min(9,+(new URLSearchParams(location.search).get('ombre')||3)));
function ecarterOmbre(){let q=T.filter(t=>t.roy!==undefined).map(t=>t.i);const vu=new Set(q);
  for(let d=1;d<OMBRE_DISTANCE&&q.length;d++){const n=[];for(const i of q)for(const j of T[i].v){if(vu.has(j))continue;vu.add(j);if(T[j].mort){T[j].mort=false;T[j].reveil=true}n.push(j)}q=n}}
/* la forme d'une tuile dit son type : liste des tuiles du monde chargé qui trichent (doit rester vide) */
function formesFausses(){return T.filter(t=>!t.mort&&COTES[t.info[1]]&&t.p.length!==COTES[t.info[1]]).map(t=>t.id+' '+t.info[1]+' '+t.p.length)}
function h(s){let x=0;for(const ch of s)x=(x*31+ch.charCodeAt(0))>>>0;return x}
function distSeg(p,a,b){const dx=b[0]-a[0],dy=b[1]-a[1],L=dx*dx+dy*dy||1;let t=((p[0]-a[0])*dx+(p[1]-a[1])*dy)/L;t=Math.max(0,Math.min(1,t));
  return Math.hypot(p[0]-a[0]-t*dx,p[1]-a[1]-t*dy)}
const pts=p=>p.map(q=>q[0].toFixed(0)+','+q[1].toFixed(0)).join(' ');
const mix=(h,w,t)=>{const A=parseInt(h.slice(1),16),B=parseInt(w.slice(1),16),f=s=>Math.round(((A>>s)&255)*(1-t)+((B>>s)&255)*t);
  return'#'+((1<<24)|(f(16)<<16)|(f(8)<<8)|f(0)).toString(16).slice(1)};
const el=(n,a,par)=>{const e=document.createElementNS(NS,n);for(const k in a)e.setAttribute(k,a[k]);if(par)par.appendChild(e);return e};

/* ---------- dessin ---------- */
const svg=document.getElementById('plateau'),calque=document.getElementById('calque'),vif=document.getElementById('vif'),vue=document.getElementById('vue');
let G={};
function dessiner(){
  // Le propriétaire sauvegardé fait foi après reprise et rotation de l'écran.
  for(const t of T)if(t.mort||t.reveil){t.mort=S.own[t.i]===-2;t.reveil=!t.mort}
  svg.innerHTML='';calque.innerHTML='';vif.innerHTML='';
  const defs=el('defs',{},svg);
  /* 28 nov. (« 1. Alvéoles dans le bois », « les alvéoles c'est bien ; mais les tuiles en elles-mêmes, je n'aime pas l'effet »,
     « peut-être un léger effet 3D ») : une case libre est un creux sombre dans le bois ; une tuile prise y est posée en relief. */
  const gc=el('linearGradient',{id:'g-creux',x1:'0',y1:'0',x2:'0',y2:'1'},defs);
  el('stop',{offset:'0','stop-color':'#060201'},gc);el('stop',{offset:'.35','stop-color':'#120803'},gc);el('stop',{offset:'1','stop-color':'#24150a'},gc);
  for(const k of [...Object.keys(FAC),'Neutre']){const c=couleurPlaque(k),g=el('radialGradient',{id:'g-'+k,cx:'.36',cy:'.3',r:'.85'},defs);
    el('stop',{offset:'0','stop-color':mix(c,'#ffffff',.5)},g);el('stop',{offset:'.55','stop-color':c},g);el('stop',{offset:'1','stop-color':mix(c,'#000000',.4)},g)}
  defs.insertAdjacentHTML('beforeend','<pattern id="craq" width="90" height="90" patternUnits="userSpaceOnUse"><path d="M0 20L25 28L40 5M25 28L30 55L0 62M30 55L62 48L90 70M62 48L70 15L90 22M70 15L52 0M30 55L38 90M62 48L66 90" stroke="#1a0c04" stroke-width="1.3" fill="none"/></pattern>');
  G.verres=el('g',{},svg);G.plomb=el('g',{},svg);G.plaques=el('g',{class:'plaques'},svg);G.plat=el('g',{class:'plat'},svg);
  G.icones=el('g',{class:'icones'},svg);G.fleurs=el('g',{},svg);G.sceaux=el('g',{class:'sceaux'},svg);G.details=el('g',{class:'details'},svg);
  // ce qui bouge ou s'anime va sur un calque à part : le vitrail (des centaines de tuiles) n'est plus redessiné à chaque image
  G.envers=el('g',{class:'envers'},calque);G.acces=el('g',{class:'acces'},calque);G.liens=el('g',{},calque);G.sout=el('g',{class:'sout'},calque);
  // boucle 3 (28 nov.) : ce qui s'anime en continu (curseur, flots, étincelles, figurine) a son propre calque, pour ne plus
  // redessiner les remparts et les effets de groupe à chaque image
  G.flots=el('g',{},vif);G.bat=el('g',{class:'bat'},vif);G.curseur=el('g',{},vif);G.etin=el('g',{},vif);G.figure=el('g',{},vif);G.figs=el('g',{class:'figs'},vif);G.betes=el('g',{class:'betes'},vif);G.monde=el('g',{class:'monde'},vif);DEJA.monde=null;
  T.forEach(t=>{
    t.verre=el('polygon',{points:pts(t.p),'data-i':t.i,class:'verre',fill:'url(#g-creux)'},G.verres);t.plK=null;t.platK=undefined;t.plat=t.pion=null;t.forme=forme(t);
    decorTuile(t)});
  // les plombs : un seul tracé pour tout le vitrail, bien plus léger qu'un polygone par tuile
  let dP='';ARETES.forEach(a=>{dP+=`M${a.p1[0].toFixed(0)} ${a.p1[1].toFixed(0)}L${a.p2[0].toFixed(0)} ${a.p2[1].toFixed(0)}`});
  let dB='';const vu=new Set(ARETES.map(a=>a.a<a.b?a.a+'_'+a.b:a.b+'_'+a.a));
  T.forEach(t=>{for(let k=0;k<t.p.length;k++){const q=t.p[k],w=t.p[(k+1)%t.p.length];// bord extérieur du monde
    if(!t.v.some(j=>T[j].p.some(z=>Math.abs(z[0]-q[0])<1.5&&Math.abs(z[1]-q[1])<1.5)&&T[j].p.some(z=>Math.abs(z[0]-w[0])<1.5&&Math.abs(z[1]-w[1])<1.5)))
      dB+=`M${q[0].toFixed(0)} ${q[1].toFixed(0)}L${w[0].toFixed(0)} ${w[1].toFixed(0)}`}});
  el('path',{d:dP+dB,class:'plomb'},G.plomb);el('path',{d:dP+dB,class:'plomb-crete'},G.plomb);
  // les fleurs des royaumes : un filet d'or sur leur bord
  let dF='';ARETES.forEach(a=>{const ra=T[a.a].roy,rb=T[a.b].roy;if(ra!==rb&&(ra!==undefined||rb!==undefined))dF+=`M${a.p1[0].toFixed(0)} ${a.p1[1].toFixed(0)}L${a.p2[0].toFixed(0)} ${a.p2[1].toFixed(0)}`});
  el('path',{d:dF,class:'fleur-or halo'},G.fleurs);el('path',{d:dF,class:'fleur-or'},G.fleurs);
  poserFigurine();majTout()}
function decorTuile(t){
  t.fissure?.remove();
  if(t.mort){t.fissure=el('path',{d:fissure(t),class:'fissure'},G.icones);return}
  const s=Math.min(46,t.r*.42);
  t.icone=el('path',{d:tp(ICONE[t.info[1]]||ICONE.RES,s,t.c[0],t.c[1]),class:'icone libre',style:`stroke-width:${(s*.13).toFixed(1)}`},G.icones)
  if(t.r>100){
    const f0=Math.min(30,t.r*.15),fs=Math.max(f0*.72,Math.min(f0,1.7*t.r/(.5*t.info[0].length)))
    el('text',{class:t.livre?'nom-zone nom-livre':'nom-zone',x:t.c[0].toFixed(0),y:(t.c[1]+t.r*.72).toFixed(0),'font-size':fs.toFixed(1)},G.details).textContent=t.info[0]
  }
}

/* ---------- la figurine : vous, là où vous étiez dans l'exploration ----------
   À votre image, comme le héros du jeu (2.51) : longs cheveux bruns à raie au milieu, lunettes rondes, barbe grise au menton,
   combinaison rouge à boutons ; votre chienne noir et blanc au bandana rouge est assise à côté. */
const FIG_H=150;   // hauteur de la figurine, en unités locales (pieds en 0)
const FIGURE=`<g class="fig-ombre"><ellipse cx="6" cy="2" rx="44" ry="11"/></g>
<g class="fig-bob">
 <ellipse class="fig-socle" cx="0" cy="-2" rx="34" ry="9"/><ellipse class="fig-socle-haut" cx="0" cy="-5" rx="30" ry="7"/>
 <g class="fig-chien" transform="translate(30 -6)">
  <path class="c-noir" d="M-8 0Q-12 -14 -6 -24Q2 -30 8 -22Q12 -12 10 0Z"/><path class="c-blanc" d="M-2 0Q-4 -12 1 -18Q6 -12 5 0Z"/>
  <path class="c-noir" d="M-6 -24Q-8 -36 2 -38Q12 -38 12 -30Q12 -24 4 -23Z"/><path class="c-blanc" d="M5 -33Q14 -33 15 -28Q12 -25 6 -26Z"/>
  <path class="c-noir" d="M-4 -36L-10 -28L-5 -27Z"/><circle class="c-oeil" cx="5" cy="-32" r="1.3"/><circle class="c-nez" cx="15" cy="-29" r="1.6"/>
  <path class="c-bandana" d="M-6 -24L8 -22L2 -15Z"/><path class="c-blanc" d="M10 -2Q16 -4 16 0Z"/></g>
 <path class="f-botte" d="M-15 -4H-3V-12H-14ZM3 -4H15L14 -12H3Z"/>
 <path class="f-rouge" d="M-14 -12L-12 -52H-1L-3 -12ZM3 -12L1 -52H12L14 -12Z"/>
 <path class="f-rouge" d="M-21 -50L-23 -92Q0 -100 23 -92L21 -50Z"/>
 <path class="f-rouge" d="M-23 -91L-32 -60L-25 -57L-17 -84ZM23 -91L32 -60L25 -57L17 -84Z"/>
 <circle class="f-peau" cx="-29" cy="-56" r="4.5"/><circle class="f-peau" cx="29" cy="-56" r="4.5"/>
 <path class="f-col" d="M-8 -95L0 -86L8 -95"/>
 <g class="f-bouton"><circle cx="0" cy="-80" r="1.8"/><circle cx="0" cy="-70" r="1.8"/><circle cx="0" cy="-60" r="1.8"/></g>
 <path class="f-cheveux" d="M-15 -118Q-21 -98 -19 -84Q-12 -88 -9 -96H9Q12 -88 19 -84Q21 -98 15 -118Z"/>
 <rect class="f-peau" x="-5" y="-100" width="10" height="8"/>
 <ellipse class="f-peau" cx="0" cy="-115" rx="13" ry="15"/>
 <path class="f-cheveux" d="M-14 -114Q-15 -133 0 -132Q15 -133 14 -114Q11 -126 1 -127L0 -122L-1 -127Q-11 -126 -14 -114Z"/>
 <path class="f-barbe" d="M-10 -108Q-9 -96 0 -94Q9 -96 10 -108Q5 -104 0 -105Q-5 -104 -10 -108Z"/>
 <path class="f-moust" d="M-5 -106Q0 -108 5 -106Q0 -104.5 -5 -106Z"/>
 <g class="f-lunettes"><circle cx="-5.2" cy="-115" r="4.4"/><circle cx="5.2" cy="-115" r="4.4"/><path d="M-0.8 -115H0.8M-9.6 -115L-13 -116M9.6 -115L13 -116"/></g>
 <circle class="f-oeil" cx="-5" cy="-114.5" r="1.1"/><circle class="f-oeil" cx="5" cy="-114.5" r="1.1"/>
</g>`;
function trouverIci(){S.ici=-1;S.iciVrai=false;trouverIci0();if(S.ici>=0){S.iciVrai=true;return}
  // pas encore de partie d'exploration sur ce monde : la figurine attend au cœur de votre fleur
  const L=T.filter(t=>S.own[t.i]===0);if(!L.length)return;let x=0,y=0;L.forEach(t=>{x+=t.c[0];y+=t.c[1]});x/=L.length;y/=L.length;
  let b=L[0],bd=1e18;L.forEach(t=>{const d=(t.c[0]-x)**2+(t.c[1]-y)**2;if(d<bd){bd=d;b=t}});S.ici=b.i}
function trouverIci0(){if(!JEU.save||!JEU.monde||S.monde!==JEU.monde)return;
  if(JEU.ici){const t=T.find(t=>t.id===JEU.ici);if(t&&!t.mort){S.ici=t.i;return}}
  if(JEU.pos){const q=[JEU.pos[0]/2,JEU.pos[1]/2],r=S.portrait?[-q[1],q[0]]:q;const t=T.find(t=>dansPoly(t.p,r));if(t)S.ici=t.i}}
function dansPoly(P,q){let d=false;for(let i=0,j=P.length-1;i<P.length;j=i++){const a=P[i],b=P[j];
  if((a[1]>q[1])!==(b[1]>q[1])&&q[0]<(b[0]-a[0])*(q[1]-a[1])/(b[1]-a[1])+a[0])d=!d}return d}
function poserFigurine(){trouverIci();G.figure.innerHTML='';if(S.ici<0)return;const t=T[S.ici];
  el('polygon',{points:pts(t.p),class:'ici-halo'},G.figure);el('polygon',{points:pts(t.p),class:'ici-bord'},G.figure);
  // 28 nov. (« la figurine trop grosse ; on la voudrait monochrome, par couleur de la faction ») : un jeton d'une seule teinte
  const c=S.joueurs[0]?FAC[S.joueurs[0].k].col:'#e8c26a';
  G.fig=el('g',{class:'figurine',style:`--fc:${mix(c,'#000000',.18)};--fc-clair:${mix(c,'#ffffff',.5)};--fc-sombre:${mix(c,'#000000',.72)}`},G.figure);G.fig.innerHTML=FIGURE;placerFigurine()}
function placerFigurine(){if(!G.fig||S.ici<0)return;window.LUTRIN_FIGS&&LUTRIN_FIGS();const t=T[S.ici],px=cam.w/pxW;
  // assez grande pour se voir de loin (au moins 64 px à l'écran), sans dépasser la tuile de près
  const k=Math.max(t.r*.62/FIG_H,30*px/FIG_H);G.fig.setAttribute('transform',`translate(${t.c[0].toFixed(0)} ${(t.c[1]+t.r*.35).toFixed(0)}) scale(${k.toFixed(3)})`)}
function vueIci(anim){if(S.ici<0)return;const t=T[S.ici];viser(t.i,true);
  if(anim)viserCam(t.c[0],t.c[1],Math.max(2200,t.r*14));else{cam.cx=t.c[0];cam.cy=t.c[1];cam.w=Math.max(2200,t.r*14);appliquer()}}

/* ---------- se téléporter dans la zone : le jeu d'exploration s'ouvre devant sa Pierre d'éveil ---------- */
function aller(i){const t=T[i];if(!t||t.mort||!S.joueurs.length)return;
  if(JEU.save&&S.monde!==JEU.monde){
    voile.classList.remove('fin');
    voile.innerHTML=`<div class="carton"><h1>Autre monde</h1><p>${JEU.monde?'Ce plateau n\'est pas le monde de votre partie : la zone n\'y est pas au même endroit.':'Votre partie se joue sur la carte classique, pas sur une rosace.'}</p>
      ${JEU.monde?'<button class="btn principal" id="b-votre"><span class="tch">A</span>Jouer sur votre monde</button>':''}<button class="btn" id="b-rester" style="width:100%;margin-top:10px">Rester ici</button></div>`;
    voile.classList.remove('cache');const r=voile.querySelector('#b-rester');r.onclick=()=>{voile.classList.add('cache');focusMenu(null)};
    const v=voile.querySelector('#b-votre');if(v)v.onclick=()=>{S.rosace='jeu';commencer()};focusMenu(v||r);return}
  sauver();
  try{if(!JEU.save)localStorage.setItem('mz-monde',S.monde);localStorage.setItem('mz-aller',t.id);localStorage.removeItem('mz-aller-v')}catch(e){}
  son('aller');viser(i,true);viserCam(t.c[0],t.c[1],Math.max(1400,t.r*6));
  const c=S.own[i]>=0?FAC[S.joueurs[S.own[i]].k].col:'#fff1c4';
  for(let k=0;k<3;k++)setTimeout(()=>{const o=el('polygon',{points:pts(t.p),class:'onde',stroke:c},G.etin);
    o.animate([{transform:'scale(1)',opacity:.9},{transform:'scale(2.4)',opacity:0}],{duration:900,easing:'ease-out'}).onfinish=()=>o.remove()},k*180);
  etincelles(t,c);
  const p=document.createElement('div');p.id='portail';p.innerHTML=`<div class="portail-nom">${t.info[0]}</div>`;document.body.appendChild(p);
  /* 29 nov. (plantage au chargement sur Xbox) : on vide le vitrail avant de partir, pour rendre sa mémoire graphique au jeu qui démarre */
  setTimeout(()=>{try{for(const s_ of document.querySelectorAll('#vue svg'))s_.textContent='';document.getElementById('scene').style.display='none'}catch(_){}location.href='index.html'},1100)}

/* ---------- le livre dont vous êtes le héros (13 déc.) : on garde la partie, le livre écrit le niveau gagné dans lutrin-partie ---------- */
function lireLivre(i){const t=T[i];if(!t||!t.livre)return;sauver();son('aller');etincelles(t,'#ffd76a');
  const p=document.createElement('div');p.id='portail';p.innerHTML=`<div class="portail-nom">${t.info[0]}</div>`;document.body.appendChild(p);
  setTimeout(()=>{location.href=`livre.html?z=${t.livre}&i=${i}&monde=${encodeURIComponent(S.monde||'')}&niv=${S.niv[i]||0}`},700)}
function retourLivre(){let R=null;try{R=JSON.parse(lire('mz-livre-retour')||'null');localStorage.removeItem('mz-livre-retour')}catch(e){}
  if(!R||!T[R.i]||(R.monde&&R.monde!==S.monde))return;const i=R.i,t=T[i];
  viser(i,true);viserCam(t.c[0],t.c[1],Math.max(1800,t.r*8));
  setTimeout(()=>{eclat(i);if(!R.avant&&S.niv[i]&&S.own[i]===humain())sacre(i);else son('pose')},500)}

/* ---------- la partie du lutrin reste en mémoire (pour revenir après l'exploration) ---------- */
function publierReveils(){
  const ids=T.filter(t=>t.reveil&&!t.mort).map(t=>t.id);
  try{localStorage.setItem('mz-purifiees-'+S.monde,JSON.stringify(ids))}catch(e){}
}
function sauver(){if(!S.joueurs.length||S.fini)return;publierReveils();try{localStorage.setItem('lutrin-partie',JSON.stringify({monde:S.monde,own:S.own,niv:S.niv,joueurs:S.joueurs,tour:S.tour,tourNum:S.tourNum,duree:S.duree,sel:S.sel,perm:S.perm,choixFac:S.choixFac,nbRivaux:S.nbRivaux,rosace:S.rosace,liens:S.liens,betes:S.betes,stock:S.stock,bilan:S.bilan}))}catch(e){}}
function oublier(){try{localStorage.removeItem('lutrin-partie')}catch(e){}}
function reprendre(){let P=null;try{P=JSON.parse(lire('lutrin-partie')||'null')}catch(e){}
  if(!P||!P.monde||!Array.isArray(P.own)||!Array.isArray(P.joueurs))return false;
  voile.innerHTML='<div class="carton"><h1>…</h1><p>Le maître verrier remet la rosace en place.</p></div>';voile.classList.remove('cache');
  chargerMonde(P.monde,()=>{preparer();S.choixFac=P.choixFac||S.choixFac;placerFleurs(P.perm);S.perm=P.perm;if(T.length!==P.own.length){oublier();menu();return}
    Object.assign(S,{monde:P.monde,own:P.own,niv:Array.isArray(P.niv)&&P.niv.length===T.length?P.niv:T.map(tirerNiv),joueurs:P.joueurs,tour:P.tour||0,tourNum:P.tourNum||1,duree:P.duree,sel:P.sel>=0?P.sel:-1,choixFac:P.choixFac||S.choixFac,nbRivaux:P.nbRivaux||S.nbRivaux,rosace:P.rosace||S.rosace,liens:P.liens,betes:P.betes||[],stock:P.stock||{},bilan:P.bilan||null,fini:false});
    if(!Array.isArray(S.liens)||S.liens.length!==S.joueurs.length)initBetes();idBete=S.betes.reduce((m,b)=>Math.max(m,b.id||0),0);S.mode=null;
    dessiner();publierReveils();taille();voile.classList.add('cache');
    if(S.iciVrai)vueIci(false);else vueFleur(0,false);
    CMD=null;retourLivre();
    if(S.joueurs[S.tour]&&S.joueurs[S.tour].ia)setTimeout(jouerIA,700)});
  return true}
function fissure(t){const c=t.c,r=t.r*.8;let d=`M${(c[0]-r).toFixed(0)} ${(c[1]-r*.2).toFixed(0)}`;
  for(let k=1;k<=4;k++)d+=`L${(c[0]-r+k*r/2).toFixed(0)} ${(c[1]+(k%2?r*.35:-r*.25)).toFixed(0)}`;return d}

/* ---------- caméra : zoom et déplacement ---------- */
function taille(){const sc=document.getElementById('scene').getBoundingClientRect();
  pxW=Math.max(100,sc.width-24);pxH=Math.max(100,sc.height-28);vue.style.width=pxW+'px';vue.style.height=pxH+'px';rendu.w=0;
  document.documentElement.style.setProperty('--pente',S.portrait?'8deg':'12deg');appliquer()}
const wMax=()=>BB?Math.max(BB.w,BB.h*pxW/pxH)*1.08:4000;
const wMin=()=>700;
function borner(c){c.w=Math.max(wMin(),Math.min(wMax(),c.w));if(!BB)return;const h=c.w*pxH/pxW,mx=Math.max(0,(BB.w-c.w)/2+c.w*.35),my=Math.max(0,(BB.h-h)/2+h*.35);
  c.cx=Math.max(BB.cx-mx,Math.min(BB.cx+mx,c.cx));c.cy=Math.max(BB.cy-my,Math.min(BB.cy+my,c.cy))}
let loin=null,pres=null;
/* Fluidité (28 nov., « Ça lag ») : pendant un geste, on ne touche plus au viewBox (le navigateur redessinerait tout le vitrail
   à chaque image). Le dessin est fait une fois, un peu plus grand que l'écran (MARGE de chaque côté), puis simplement déplacé et
   agrandi par la carte graphique (transform). Il est refait net dès que le geste s'arrête, ou s'il faut montrer un bord pas encore dessiné. */
/* 2 déc. (« sur le lutrin, ça plante après quelques minutes : écran noir », Xbox) : sur la console, le vitrail est dessiné
   moins loin hors de l'écran (moins de mémoire graphique par calque) et la page ne repeint plus rien quand on ne bouge pas
   (animations sans fin, filtres et motif craquelé coupés par html.xbox-leger dans lutrin.css). ?xbox=1 pour l'essayer ailleurs. */
const XBOX=/xbox/i.test(navigator.userAgent)||/[?&]xbox=1/.test(location.search);if(XBOX)document.documentElement.classList.add('xbox-leger');
const MARGE=XBOX?.1:.25,rendu={cx:0,cy:0,w:0};let tFixe=0;
let vol=false;
function fixer(v){if(!v)vol=false;v=v||cam;clearTimeout(tFixe);rendu.cx=v.cx;rendu.cy=v.cy;rendu.w=v.w;const h=v.w*pxH/pxW,f=1+2*MARGE,W=v.w*f,H=h*f;
  const vb=`${(v.cx-W/2).toFixed(1)} ${(v.cy-H/2).toFixed(1)} ${W.toFixed(1)} ${H.toFixed(1)}`;
  const meme=vb===svg.getAttribute('viewBox');
  for(const s_ of [svg,calque,vif]){if(!meme)s_.setAttribute('viewBox',vb);s_.style.left=(-MARGE*pxW)+'px';s_.style.top=(-MARGE*pxH)+'px';s_.style.width=(pxW*f)+'px';s_.style.height=(pxH*f)+'px';s_.style.transform=''}
  const wc=vol?Math.max(cam.w,cible.w):v.w; // en vol : le décor de la vue la plus large des deux bouts
  const l=wc/pxW>9;if(l!==loin){loin=l;svg.classList.toggle('loin',l);document.body.classList.toggle('loin-vue',l)}if(loin)majMonde();
  const pr=(vol?Math.max(cam.w,cible.w):v.w)/pxW<2.1;if(pr!==pres){pres=pr;svg.classList.toggle('pres',pr);if(S.joueurs.length&&S.sel>=0)majFiche()}placerFigurine();if(G.liens&&S.joueurs.length){majLiens();if(palier(v.w/pxW)!==pxSout){majLiensSoutien();if(S.mode==='soutiens'&&S.lienDe!=null)majCurseur()}if(!animEnCours())majBetes()}}
function appliquer(){borner(cam);
  const z=document.getElementById('zoom-niveau');if(z)z.style.setProperty('--z',((wMax()-cam.w)/(wMax()-wMin())).toFixed(3));
  if(!rendu.w){fixer();return}
  const f=1+2*MARGE,s=rendu.w/cam.w,k=pxW/cam.w,hr=rendu.w*pxH/pxW,hc=cam.w*pxH/pxW;
  const tx=MARGE*pxW+((rendu.cx-rendu.w*f/2)-(cam.cx-cam.w/2))*k,ty=MARGE*pxH+((rendu.cy-hr*f/2)-(cam.cy-hc/2))*k;
  const x0=-MARGE*pxW+tx,y0=-MARGE*pxH+ty;
  // un bord non dessiné deviendrait visible, ou le zoom a trop changé (flou) : on redessine tout de suite
  // en vol (bouton « tout voir », « ici »…), on accepte un dessin un peu flou plutôt que de tout redessiner en route
  if(x0>0||y0>0||x0+s*pxW*f<pxW||y0+s*pxH*f<pxH||(!cible.actif&&!doigts.size&&(s<.55||s>1.9))||(doigts.size&&(s<.4||s>2.6))||(s>2.5&&!vol&&!doigts.size)){
    // pincement qui recule : on dessine d'avance une vue 1,8 fois plus large, pour ne pas redessiner à chaque cran
    if(doigts.size&&s<1)fixer({cx:cam.cx,cy:cam.cy,w:Math.min(wMax()*1.05,cam.w*1.8)});else fixer();if(rendu.w!==cam.w)appliquer();return}
  // boucle 4 : pendant un pincement, on tolère une image plus floue (jusqu'à ×2,6) plutôt que de tout redessiner en plein geste
  const tr=`translate(${tx.toFixed(1)}px,${ty.toFixed(1)}px) scale(${s.toFixed(4)})`;svg.style.transform=tr;calque.style.transform=tr;vif.style.transform=tr;
  clearTimeout(tFixe);tFixe=setTimeout(()=>{if(!doigts.size&&!cible.actif)fixer();else tFixe=setTimeout(fixer,160)},140)}
/* boucle de fluidité 2 (28 nov.) : un vol de caméra ne redessine le plateau qu'une fois, au départ, sur une vue qui couvre
   le départ et l'arrivée (avant : jusqu'à cinq fois en route, d'où « tout voir » saccadé), puis une fois net à l'arrivée. */
function viserCam(cx,cy,w){cible.cx=cx;cible.cy=cy;cible.w=w;borner(cible);cible.actif=true;elan.vx=elan.vy=0;
  cible.t0=0;cible.a={cx:cam.cx,cy:cam.cy,w:cam.w};
  if(!rendu.w)return;const r=pxH/pxW,h0=cam.w*r,h1=cible.w*r,
    x0=Math.min(cam.cx-cam.w/2,cible.cx-cible.w/2),x1=Math.max(cam.cx+cam.w/2,cible.cx+cible.w/2),
    y0=Math.min(cam.cy-h0/2,cible.cy-h1/2),y1=Math.max(cam.cy+h0/2,cible.cy+h1/2),
    u={cx:(x0+x1)/2,cy:(y0+y1)/2,w:Math.max(x1-x0,(y1-y0)/r)};
  if(u.w>rendu.w*1.02||Math.abs(u.cx-rendu.cx)>rendu.w*.25||Math.abs(u.cy-rendu.cy)>rendu.w*r*.25){vol=true;fixer(u);appliquer()}}
const elan={vx:0,vy:0};
function boucle(){
  if(cible.actif){
    /* boucle 5 (28 nov.) : un vol dure toujours 0,5 s, quelle que soit la cadence de l'écran (avant : 16 % du chemin par image,
       donc un vol deux fois plus long et haché sur une télé qui affiche moins d'images) ; départ vif, arrivée douce */
    if(!cible.t0)cible.t0=performance.now(); // l'horloge part à la première image : le dessin du départ ne fait pas sauter le vol
    const p=Math.min(1,(performance.now()-cible.t0)/500),e=1-Math.pow(1-p,3),a=cible.a;
    cam.cx=a.cx+(cible.cx-a.cx)*e;cam.cy=a.cy+(cible.cy-a.cy)*e;cam.w=a.w*Math.pow(cible.w/a.w,e);
    if(p>=1){cam.cx=cible.cx;cam.cy=cible.cy;cam.w=cible.w;cible.actif=false}appliquer()}
  else if(Math.abs(elan.vx)+Math.abs(elan.vy)>.02&&!doigts.size){const u=cam.w/pxW;cam.cx-=elan.vx*16*u;cam.cy-=elan.vy*16*u;elan.vx*=.92;elan.vy*=.92;appliquer()}
  manette();requestAnimationFrame(boucle)}
function ecranVersMonde(x,y){const r=vue.getBoundingClientRect(),h=cam.w*pxH/pxW;return[cam.cx-cam.w/2+(x-r.left)/r.width*cam.w,cam.cy-h/2+(y-r.top)/r.height*h]}
function zoomEn(f,x,y,anim){const r=vue.getBoundingClientRect();if(x==null){x=r.left+r.width/2;y=r.top+r.height/2}
  const m=ecranVersMonde(x,y),w=Math.max(wMin(),Math.min(wMax(),cam.w*f)),fx=(x-r.left)/r.width-.5,fy=(y-r.top)/r.height-.5;
  const cx=m[0]-fx*w,cy=m[1]-fy*w*pxH/pxW;
  if(anim)viserCam(cx,cy,w);else{cam.cx=cx;cam.cy=cy;cam.w=w;cible.actif=false;appliquer()}}
function vueFleur(n,anim){const L=T.filter(t=>S.own[t.i]===n);if(!L.length){vueTout(anim);return}
  let x0=1e9,y0=1e9,x1=-1e9,y1=-1e9;L.forEach(t=>{x0=Math.min(x0,t.c[0]);y0=Math.min(y0,t.c[1]);x1=Math.max(x1,t.c[0]);y1=Math.max(y1,t.c[1])});
  const w=Math.max((x1-x0)*1.45,(y1-y0)*1.45*pxW/pxH,1700);if(anim)viserCam((x0+x1)/2,(y0+y1)/2,w);else{cam.cx=(x0+x1)/2;cam.cy=(y0+y1)/2;cam.w=w;appliquer()}}
function vueTout(anim){if(anim)viserCam(BB.cx,BB.cy,wMax());else{cam.cx=BB.cx;cam.cy=BB.cy;cam.w=wMax();appliquer()}}
function suivre(i){const t=T[i],h=cam.w*pxH/pxW,dx=t.c[0]-cam.cx,dy=t.c[1]-cam.cy;
  if(Math.abs(dx)>cam.w*.36||Math.abs(dy)>h*.36)viserCam(t.c[0],t.c[1],cam.w)}

/* gestes : un doigt glisse, deux doigts pincent ; un toucher bref vise une tuile */
const doigts=new Map();let geste=null,dernier=null;
vue.addEventListener('pointerdown',e=>{audio();vue.setPointerCapture(e.pointerId);doigts.set(e.pointerId,{x:e.clientX,y:e.clientY,t:performance.now()});
  cible.actif=false;elan.vx=elan.vy=0;
  if(doigts.size===1){geste={type:'tap',x0:e.clientX,y0:e.clientY,cx:cam.cx,cy:cam.cy,t0:performance.now(),bouge:false};
    // mode Soutiens (« 5b ») : glisser d'une de vos Ressources, Antres ou Donjons vers la tuile à soutenir trace le lien
    if(S.mode==='soutiens'){const i=tuileSous(e.clientX,e.clientY);if(LIANT(i))geste.lien=i}
    // appui long sur une de vos Ressources, Antres ou Donjons : le lien se trace tout de suite, sans passer par le bouton Soutiens
    else{const g=geste,x=e.clientX,y=e.clientY,j=S.joueurs[S.tour];clearTimeout(tLong);if(j&&!j.ia&&!S.fini&&!S.mode&&!svg.classList.contains('territoires'))tLong=setTimeout(()=>{if(geste!==g||g.bouge||doigts.size!==1)return;
      const i=tuileSous(x,y);if(!LIANT(i))return;g.lien=i;g.tempo=true;g.selectionAvant=S.sel;g.bouge=true;S.mode='soutiens';S.lienDe=i;S.sel=i;vibre(14);majLiensSoutien();majCurseur();majFiche()},380)}}
  else if(doigts.size===2){clearTimeout(tLong);if(geste&&geste.tempo){S.mode=null;S.lienDe=null;majLiensSoutien();majCurseur();majFiche()}const [a,b]=[...doigts.values()];geste={type:'pince',d0:Math.hypot(a.x-b.x,a.y-b.y),w0:cam.w,m0:ecranVersMonde((a.x+b.x)/2,(a.y+b.y)/2)}}
  e.preventDefault()});
vue.addEventListener('pointermove',e=>{const d=doigts.get(e.pointerId);if(!d||!geste)return;const px=d.x,py=d.y,pt=d.t;d.x=e.clientX;d.y=e.clientY;d.t=performance.now();
  const r=vue.getBoundingClientRect();
  if(geste.type==='pince'&&doigts.size>=2){const [a,b]=[...doigts.values()],dist=Math.hypot(a.x-b.x,a.y-b.y),mx=(a.x+b.x)/2,my=(a.y+b.y)/2;
    cam.w=Math.max(wMin(),Math.min(wMax(),geste.w0*geste.d0/Math.max(20,dist)));const h=cam.w*pxH/pxW;
    cam.cx=geste.m0[0]-((mx-r.left)/r.width-.5)*cam.w;cam.cy=geste.m0[1]-((my-r.top)/r.height-.5)*h;appliquer();return}
  if(doigts.size!==1)return;
  const dx=e.clientX-geste.x0,dy=e.clientY-geste.y0;if(!geste.bouge&&Math.hypot(dx,dy)>12){geste.bouge=true;clearTimeout(tLong)}
  if(geste.lien!=null){if(geste.bouge){const i=tuileSous(e.clientX,e.clientY);if(i>=0&&i!==S.sel){S.lienDe=geste.lien;S.sel=i;majCurseur();majFiche();tracerTrajet(geste.lien,i)}}return}
  if(geste.bouge){const u=cam.w/r.width;cam.cx=geste.cx-dx*u;cam.cy=geste.cy-dy*u;
    const dt=Math.max(1,d.t-pt);elan.vx=(e.clientX-px)/dt;elan.vy=(e.clientY-py)/dt;appliquer()}});
/* 6 déc. (« 1 » : commandes au doigt) : le doigt est plus gros qu'une petite tuile. Un Antre ou un Donjon du joueur s'attrape par
   son bâtiment (à 26 px près), et un toucher tombé juste à côté du plateau prend la tuile la plus proche (à 18 px près). */
const tuileSous=(x,y)=>{const m=ecranVersMonde(x,y),u=cam.w/pxW,n=S.joueurs.length?humain():-9;let best=-1,bd=26*u;
  // pendant le choix d'une cible, c'est la tuile touchée qui compte : pas de priorité aux bâtiments voisins
  if(u<9&&!S.mode)for(const t of T){if(t.mort||S.own[t.i]!==n)continue;const ty=t.info[1];if(ty!=='ANT'&&ty!=='DON')continue;
    const H=Math.max(150,t.r*1.05),d=Math.hypot(m[0]-t.c[0],m[1]-(t.c[1]+Math.max(t.r*.4,H*.34)-H*.4));if(d<bd){bd=d;best=t.i}}
  if(best>=0)return best;
  const c=document.elementsFromPoint(x,y).find(q=>q.dataset&&q.dataset.i!==undefined);if(c)return +c.dataset.i;
  bd=1e9;for(const t of T){const d=Math.hypot(m[0]-t.c[0],m[1]-t.c[1])-t.r;if(d<bd){bd=d;best=t.i}}
  return bd<18*u?best:-1};
const poseOk=()=>{vibre(18);son('pose')};const vibre=ms=>{if(navigator.vibrate)try{navigator.vibrate(ms)}catch(e){}};let tLong=0,dTap={t:0,x:0,y:0};
const LIANT=i=>i>=0&&S.joueurs.length&&S.own[i]===humain()&&['RES','ANT','DON'].includes(T[i].info[1]);
function tracerTrajet(de,vers){
  if(de===vers)return;
  const n=humain(),route=lienOk(de,vers,n)&&chemin(de,vers,n);
  if(!route)return;
  const d='M'+[de,...route].map(i=>T[i].c.join(' ')).join('L');
  el('path',{d,class:'trajet-ordre fond'},G.curseur);
  el('path',{d,class:'trajet-ordre'},G.curseur)
}
function annulerGeste(e){
  if(!doigts.has(e.pointerId))return;
  clearTimeout(tLong);doigts.clear();elan.vx=elan.vy=0;
  const g=geste;geste=null;
  if(g?.lien!=null){
    S.sel=g.selectionAvant??g.lien;
    if(g.tempo)finChoix();
    else{majCurseur();majFiche()}
  }
}
function lacher(e){const d=doigts.get(e.pointerId);if(!d)return;doigts.delete(e.pointerId);clearTimeout(tLong);
  if(geste&&geste.lien!=null&&geste.bouge){const i=tuileSous(e.clientX,e.clientY),n=humain();S.lienDe=null;S.choix1=false;if(geste.tempo)S.mode=null;
    if(i>=0&&i!==geste.lien&&!S.fini&&S.tour===n){if(S.liens[n][geste.lien]===i||poserLien(geste.lien,i,n))poseOk();else son('refus');viser(i,true)}majLiensSoutien();majCurseur();majFiche();geste=null;doigts.clear();return}
  if(geste&&geste.type==='tap'&&!geste.bouge&&performance.now()-geste.t0<500){
    elan.vx=elan.vy=0;const maint=performance.now(),dbl=maint-dTap.t<320&&Math.hypot(e.clientX-dTap.x,e.clientY-dTap.y)<34;dTap={t:dbl?0:maint,x:e.clientX,y:e.clientY};
    // deux touchers rapides au même endroit : on se rapproche de ce point
    if(dbl)zoomEn(.5,e.clientX,e.clientY,true);
    else{const i=tuileSous(e.clientX,e.clientY);if(i>=0)toucher(i,e.clientX,e.clientY)}}
  if(geste&&geste.type==='pince'&&doigts.size===1){const [a]=[...doigts.values()];geste={type:'tap',x0:a.x,y0:a.y,cx:cam.cx,cy:cam.cy,t0:0,bouge:true}}
  else if(!doigts.size){if(geste&&geste.type==='pince')elan.vx=elan.vy=0;geste=null}}
vue.addEventListener('pointerup',lacher);vue.addEventListener('pointercancel',annulerGeste);vue.addEventListener('lostpointercapture',annulerGeste);
vue.addEventListener('wheel',e=>{e.preventDefault();zoomEn(Math.pow(1.0018,e.deltaY),e.clientX,e.clientY,false)},{passive:false});
vue.addEventListener('dblclick',e=>e.preventDefault());

/* ---------- affichage ---------- */
/* 28 nov. (« je vois des zones qui ne sont pas neutres, niveau 0 ; malgré cela je vois les deux choix possibles ») :
   une zone à + penche déjà vers sa faction +, une zone à − vers sa faction − ; seule une zone au niveau 0 est neutre et montre ses deux choix.
   « Quand je prends une tuile, garder la couleur de sa faction tout en gardant clair le royaume qui la possède » :
   l'émail garde la faction de la zone, le cadre et le sceau disent le royaume. */
/* pour le test (28 nov.) : « toutes les zones niveau 3, + ou − au hasard », puis « une zone sur 6 » au niveau 0 (neutre) */
const tirerNiv=t=>t.mort?0:Math.random()<1/6?0:(Math.random()<.5?3:-3);
function facZone(t,o){if(t.mort)return 'Ombre';const n=S.niv?S.niv[t.i]||0:0;if(n>0)return t.choix[0];if(n<0)return t.choix[1];return 'Neutre'}   // prise ou non, la faction de la zone ne change pas
/* 13 déc. (utilisateur : « il faut aussi voir quelle est l'autre faction. Ça permet de jouer à retourner les tuiles ») : chaque tuile
   qui penche vers une faction porte, en haut à gauche, une pastille à la couleur de l'autre, celle qu'elle prendrait une fois retournée. */
function majEnvers(){if(!G.envers)return;const D={};
  for(const t of T){if(t.mort)continue;const n=S.niv?S.niv[t.i]||0:0;if(!n)continue;const f=n>0?t.choix[1]:t.choix[0],r=Math.max(14,t.r*.13),x=t.c[0]-t.r*.5,y=t.c[1]-t.r*.46;
    D[f]=(D[f]||'')+`M${(x-r).toFixed(0)} ${y.toFixed(0)}a${r.toFixed(1)} ${r.toFixed(1)} 0 1 0 ${(2*r).toFixed(1)} 0a${r.toFixed(1)} ${r.toFixed(1)} 0 1 0 ${(-2*r).toFixed(1)} 0Z`}
  const k=JSON.stringify(D);if(pareil('envers',k)&&G.envers.firstChild)return;G.envers.innerHTML='';for(const f in D)el('path',{d:D[f],fill:FAC[f]?FAC[f].col:'#888',class:'envers-p'},G.envers)}
function majTout(){majMonde();T.forEach(t=>majTuile(t.i));majEnvers();majBatiments();majAcces();majLiens(true);majLiensSoutien();majBetes();majCurseur();majBarre();majFiche();window.LUTRIN_FIGS&&LUTRIN_FIGS()}
/* 28 nov. (« les derniers niveaux de zoom, le plus petit et le plus grand, ont un layout différent. Au niveau maximum on garde ça plat
   et on veut voir le statut des royaumes. Au plus petit, voir les mini figurines et plus de détails sur les états des zones ») :
   de loin, chaque tuile prise est un aplat à la couleur du royaume qui la tient ; de près, un pion du royaume et le nom de la zone. */
const PION='M-.34 0H.34Q.36-.1.24-.14Q.14-.2.12-.42H.2Q.22-.5.12-.52A.21.21 0 1 0-.12-.52Q-.22-.5-.2-.42H-.12Q-.14-.2-.24-.14Q-.36-.1-.34 0Z';
function majRoyaume(t,o){const k=t.mort?'Ombre':o!=null&&o>=0?S.joueurs[o].k:null;if(t.platK===k)return;t.platK=k;
  if(t.plat){t.plat.remove();t.plat=null}if(t.pion){t.pion.remove();t.pion=null}if(!k)return;
  t.plat=el('polygon',{points:pts(t.p),fill:k==='Ombre'?'#2a1638':FAC[k].col},G.plat);
  if(k!=='Ombre'){const s=Math.min(60,t.r*.36),c=FAC[k].col;
    t.pion=el('path',{d:tp(PION,s,t.c[0]+t.r*.5,t.c[1]+t.r*.5),class:'pion',fill:c,stroke:mix(c,'#000000',.6),style:`stroke-width:${(s*.06).toFixed(1)}`},G.details)}}
function majTuile(i){const t=T[i],o=S.own[i];majRoyaume(t,o);
  if(t.mort){plaque(t,'Ombre');t.verre.setAttribute('class','verre mort');sceau(t,o);return}
  if(o==null||o<0){plaque(t,null);t.verre.setAttribute('class','verre libre');t.icone.setAttribute('class','icone libre')}
  else{plaque(t,facZone(t,o),S.joueurs[o].k);t.verre.setAttribute('class','verre prise');t.icone.setAttribute('class','icone prise')}
  sceau(t,o)}
/* la tuile posée dans son alvéole (28 nov., « 1 avec un léger effet deux ») : émail épais biseauté, avec un léger craquelé de raku.
   Dessus émaillé, biseau éclairé d'en haut à gauche (faces groupées en trois teintes), épaisse tranche, ombre portée,
   bande de lumière ; le cadre extérieur prend la couleur du royaume qui tient la tuile. Pas de filtre, pour le Pixel. */
const LUM=[-.55,-.83];
function forme(t){const ins=f=>t.p.map(q=>[t.c[0]+(q[0]-t.c[0])*f,t.c[1]+(q[1]-t.c[1])*f]);
  const P=ins(.87),I=ins(.74),ep=Math.max(6,Math.min(18,t.r*.1)),f2=q=>q[0].toFixed(1)+' '+q[1].toFixed(1);
  const d={clair:'',moyen:'',sombre:'',tranche:''};
  P.forEach((a,k)=>{const b=P[(k+1)%P.length];let nx=b[1]-a[1],ny=a[0]-b[0];const L=Math.hypot(nx,ny)||1;nx/=L;ny/=L;
    if(nx*((a[0]+b[0])/2-t.c[0])+ny*((a[1]+b[1])/2-t.c[1])<0){nx=-nx;ny=-ny}
    const l=nx*LUM[0]+ny*LUM[1],a2=I[k],b2=I[(k+1)%I.length];
    d[l>.3?'clair':l<-.3?'sombre':'moyen']+=`M${f2(a)}L${f2(b)}L${f2(b2)}L${f2(a2)}Z`;
    if(ny>-.05)d.tranche+=`M${f2(a)}L${f2(b)}L${b[0].toFixed(1)} ${(b[1]+ep).toFixed(1)}L${a[0].toFixed(1)} ${(a[1]+ep).toFixed(1)}Z`});
  // bande de lumière sur le haut du dessus
  const B=ins(.64),n=B.length;let rf='',on=false;
  for(let k=0;k<n;k++){const a=B[k],b=B[(k+1)%n];const mx=(a[0]+b[0])/2-t.c[0],my=(a[1]+b[1])/2-t.c[1],L=Math.hypot(mx,my)||1;
    if((mx*LUM[0]+my*LUM[1])/L>.4){rf+=(on?'L':'M')+(on?'':f2(a)+'L')+f2(b);on=true}else on=false}
  d.reflet=rf;d.rw=Math.max(3,Math.min(9,t.r*.05)).toFixed(1);d.P=pts(P);d.I=pts(I);
  d.ombre='M'+P.map(q=>(q[0]+ep*.5).toFixed(1)+' '+(q[1]+ep*1.5).toFixed(1)).join('L')+'Z';return d}
const couleurPlaque=k=>k==='Ombre'?'#3a2250':k==='Neutre'?'#b9ab8c':FAC[k].col;
const TEINTE_PL={};
function teintePl(k){if(TEINTE_PL[k])return TEINTE_PL[k];const c=couleurPlaque(k);
  return TEINTE_PL[k]={clair:mix(c,'#ffffff',.45),moyen:mix(c,'#000000',.08),sombre:mix(c,'#000000',.45),tranche:mix(c,'#000000',.62),bord:mix(c,'#000000',.65)}}
// Filets émaillés. Le motif suit les arêtes d'origine, même sur un nœud concave.
function entrelacs(t){
  const p=t.p,xy=([x,y])=>Math.round(x)+' '+Math.round(y);
  const point=(a,b,f)=>[a[0]+f*(b[0]-a[0]),a[1]+f*(b[1]-a[1])];
  const ins=(q,s)=>point(t.c,q,s);
  const m=p.map((q,i)=>point(q,p[(i+1)%p.length],.5));
  let d='';
  for(let i=0;i<p.length;i++){
    const a=m[(i+p.length-1)%p.length],b=m[i],v=p[i];
    d+='M'+xy(ins(a,.74))+'L'+xy(ins(point(a,v,.63),.69))+'L'+
      xy(ins(v,.51))+'L'+xy(ins(point(b,v,.63),.69))+'L'+xy(ins(b,.74));
  }
  if(p.length===10){
    for(let j=0;j<2;j++)d+='M'+Array.from({length:5},(_,i)=>xy(ins(p[(j+4*i)%10],.68))).join('L')+'Z'
  }
  return d
}
// Le mode territorial conserve les contours physiques et les commandes du plateau.
let cadrageGestion=null;
function basculerCarte(recentrer=true){
  if(!BB||S.fini)return;
  const actif=svg.classList.toggle('territoires');
  const bouton=document.getElementById('z-terres');
  bouton.setAttribute('aria-pressed',String(actif));
  bouton.textContent=actif?'Vue des tuiles':'Territoires';
  document.getElementById('legende-terres').hidden=!actif;actualiserBilan();
  if(actif){
    cadrageGestion={cx:cam.cx,cy:cam.cy,w:cam.w,portrait:S.portrait,monde:S.monde};
    vueTout(true)
  }else if(recentrer&&cadrageGestion){
    const c=cadrageGestion;
    if(c.monde===S.monde&&c.portrait===S.portrait)viserCam(c.cx,c.cy,c.w);
    else vueFleur(humain(),true)
  }
}
function dessinerFronts(px){
  let conflits='',libres='';
  const moi=humain();
  for(const {a,b,p1,p2} of ARETES){
    const x=S.own[a],y=S.own[b];
    if(x===y||x!==moi&&y!==moi)continue;
    const autre=x===moi?y:x;
    if(autre< -1)continue;
    const d='M'+p1.join(' ')+'L'+p2.join(' ');
    if(autre>=0)conflits+=d;else libres+=d
  }
  for(const [d,classe] of [[libres,'libre'],[conflits,'rival']]){
    if(!d)continue;
    el('path',{d,class:'front-carte '+classe,'stroke-dasharray':classe==='rival'?(px*7)+' '+(px*5):'none','stroke-width':Math.max(5,px*(classe==='libre'?2.3:4.3))},G.liens)
  }
}
function plaque(t,k,roy){const cle=k&&k+'|'+(roy||'');if(t.plK===cle)return;t.plK=cle;if(t.pl){t.pl.remove();t.pl=null}if(!k)return;
  const d=t.forme,c=teintePl(k),g=el('g',{class:'plaque',style:'--c:'+mix(couleurPlaque(k),'#20140c',.2)},null);
  el('path',{d:d.ombre,class:'pl-ombre'},g);el('path',{d:d.tranche,fill:c.tranche},g);
  el('path',{d:d.clair+d.moyen+d.sombre,fill:c.moyen},g);el('path',{d:d.clair,fill:c.clair,class:'pl-face'},g);el('path',{d:d.sombre,fill:c.sombre,class:'pl-face'},g);
  el('polygon',{points:d.I,fill:`url(#g-${k})`,class:'pl-dessus',style:'--verre:url(#g-'+k+')'},g);
  el('polygon',{points:d.I,class:'pl-craquele'},g);                    // le léger craquelé de raku, sur le dessus seulement
  if(roy)el('path',{d:entrelacs(t),class:'entrelacs'},g);
  if(d.reflet)el('path',{d:d.reflet,class:'pl-reflet','stroke-width':d.rw},g);
  el('polygon',{points:d.P,class:'pl-bord',stroke:c.bord},g);
  if(roy)el('polygon',{points:d.P,class:'pl-royaume',stroke:FAC[roy].col},g);   // le cadre à la couleur du royaume qui la tient
  // garder l'ordre des tuiles (une tuile du bas recouvre l'ombre de celle du haut)
  let suiv=null;for(let j=t.i+1;j<T.length&&!suiv;j++)if(T[j].pl)suiv=T[j].pl;G.plaques.insertBefore(g,suiv);t.pl=g}
/* 28 nov. (« je veux voir mes tuiles ajoutées et la faction des tuiles ») : chaque tuile prise porte le sceau de sa faction,
   un losange de sa couleur ; les tuiles que vous avez ajoutées ont en plus un anneau d'or. */
const estDepart=(t,o)=>t.roy!==undefined&&t.roy===o;
function puce(g,k,x,y,s,cls){const c=FAC[k].col,G2=SIGLE[k]||{},q=el('g',{class:cls||''},g),k2=s*.72;
  el('circle',{cx:x.toFixed(1),cy:y.toFixed(1),r:s.toFixed(1),fill:c,class:'sceau-gemme'},q);if(cls==='nu')return q;if(G2.f)el('path',{d:tp(G2.f,k2,x,y),class:'sceau-plein'},q);
  if(G2.s)el('path',{d:tp(G2.s,k2,x,y),class:'sceau-trait',stroke:G2.f?c:'#fff8e8','stroke-width':((G2.f?.14:.2)*k2).toFixed(2)},q);return q}
/* 28 nov. soir (« 1b » : enlever les sigles sur les tuiles « pour l'instant ») : la faction se lit à la couleur de l'émail.
   Le code des sigles est gardé : ?sigles=1 les remet. Et « enlève le chiffre pour mettre une équivalence en visuel de tuile » :
   le niveau d'une zone libre devient une petite fleur de 7 alvéoles à la couleur de sa faction, n alvéoles pleines pour le niveau n
   (le jeu complet ira jusqu'à ±7 : fleur pleine). Autres rendus pour comparer : ?niveau=rang (n alvéoles en ligne), ?niveau=arc. */
const PQ=new URLSearchParams(location.search),SIGLES=PQ.get('sigles')==='1',NIV_VUE=PQ.get('niveau')||'rang'; // choix « 2 » du 28 nov. : alvéoles en ligne (?niveau=fleur ou arc pour comparer)
function alveole(x,y,r){let d='';for(let k=0;k<6;k++){const a=Math.PI/3*k+Math.PI/6;d+=(k?'L':'M')+(x+r*Math.cos(a)).toFixed(1)+' '+(y+r*Math.sin(a)).toFixed(1)}return d+'Z'}
function niveauVisuel(g,t,n,fac,x,y,s){const c=FAC[fac].col,m=Math.abs(n),b=el('g',{class:'niveau'},g);let pleins='',vides='';
  if(NIV_VUE==='arc'){const R=s*1.5;for(let k=0;k<7;k++){const a0=Math.PI*(.95+k*.157),a1=a0+.12;
      const p=`M${(x+R*Math.cos(a0)).toFixed(1)} ${(y+R*Math.sin(a0)).toFixed(1)}A${R.toFixed(1)} ${R.toFixed(1)} 0 0 1 ${(x+R*Math.cos(a1)).toFixed(1)} ${(y+R*Math.sin(a1)).toFixed(1)}`;
      if(k<m)pleins+=p;else vides+=p}
    if(vides)el('path',{d:vides,class:'niv-vide-arc','stroke-width':(s*.45).toFixed(1)},b);
    if(pleins)el('path',{d:pleins,class:'niv-plein-arc',stroke:c,'stroke-width':(s*.45).toFixed(1)},b);return}
  const r=s*.36;let C;
  if(NIV_VUE==='rang'){C=[];for(let k=0;k<m;k++)C.push([x+(k-(m-1)/2)*r*1.8,y])}
  else{const h=r*1.75;C=[[x,y]];for(let k=0;k<6;k++){const a=-Math.PI/2+Math.PI/3*k;C.push([x+h*Math.cos(a),y+h*Math.sin(a)])}}
  C.forEach((q,k)=>{const d=alveole(q[0],q[1],r*.94);if(k<m)pleins+=d;else vides+=d});
  if(vides)el('path',{d:vides,class:'niv-vide'},b);
  el('path',{d:pleins,class:'niv-plein',fill:c},b)}
function sceau(t,o){if(t.sc){t.sc.remove();t.sc=null}if(t.i===S.ici)return;   /* sur la tuile de la figurine, c'est elle qui fait le sceau */
  const s0=Math.max(12,Math.min(28,t.r*.24)),y0=t.c[1]-Math.min(46,t.r*.42)-s0*1.25;
  if(t.mort){const g=el('g',{class:'sceau ombre'},G.sceaux);puce(g,'Ombre',t.c[0],t.c[1],Math.max(14,Math.min(34,t.r*.3)));t.sc=g;return}
  if(o==null||o<0){/* libre : au niveau 0, neutre avec ses deux factions possibles ; sinon la seule faction vers laquelle elle penche, et son niveau */
    const s=s0*.8,n=S.niv?S.niv[t.i]||0:0,g=el('g',{class:'sceau neutre'},G.sceaux);
    if(!SIGLES){if(!n){puce(g,t.choix[0],t.c[0]-s*.75,y0,s*.55,'nu');puce(g,t.choix[1],t.c[0]+s*.75,y0,s*.55,'nu')}
      else niveauVisuel(g,t,n,t.choix[n>0?0:1],t.c[0],y0,Math.max(s0*1.1,t.r*.32));t.sc=g;return}
    if(!n){puce(g,t.choix[0],t.c[0]-s*1.05,y0,s);puce(g,t.choix[1],t.c[0]+s*1.05,y0,s)}
    else puce(g,t.choix[n>0?0:1],t.c[0],y0,s*1.15,'penche');
    if(n){const cn=FAC[t.choix[n>0?0:1]].col,s=s0*1.05,bx=t.c[0],by=t.c[1]+Math.min(46,t.r*.42)+s*1.3,b=el('g',{class:'niveau'},g);
      el('rect',{x:(bx-s*1.25).toFixed(1),y:(by-s*.75).toFixed(1),width:(s*2.5).toFixed(1),height:(s*1.5).toFixed(1),rx:(s*.5).toFixed(1),fill:mix(cn,'#1a0c04',.35),class:'niveau-fond'},b);
      el('text',{class:'niveau-txt','font-size':(s*1.15).toFixed(1),x:bx.toFixed(1),y:(by+s*.4).toFixed(1)},b).textContent=(n>0?'+':'−')+Math.abs(n)}
    t.sc=g;return}
  /* tuile prise : le sceau reste celui de la faction de la zone (elle ne change pas de faction) ; le royaume qui la tient
     se lit au cadre de la tuile, à l'anneau de sa couleur autour du sceau, et au liseré de ses groupes */
  const s=s0,x=t.c[0],y=y0,kr=S.joueurs[o].k,ajout=!estDepart(t,o),fz=facZone(t,o);
  const g=el('g',{class:'sceau'+(ajout?' ajout':'')+(o===0?' mien':'')},G.sceaux);
  if(!SIGLES){if(fz==='Neutre'){puce(g,t.choix[0],x-s*.7,y,s*.5,'nu');puce(g,t.choix[1],x+s*.7,y,s*.5,'nu')}
    else if(ajout&&o===0)el('circle',{cx:x.toFixed(0),cy:y.toFixed(0),r:(s*.5).toFixed(1),class:'sceau-anneau'},g); // vos ajouts : petit anneau d'or
    t.sc=g;return}
  if(fz==='Neutre'){puce(g,t.choix[0],x-s*.95,y,s*.8);puce(g,t.choix[1],x+s*.95,y,s*.8)}
  else{el('circle',{cx:x.toFixed(0),cy:y.toFixed(0),r:(s*1.32).toFixed(1),class:'sceau-royaume',stroke:FAC[kr].col},g);
    if(ajout&&o===0)el('circle',{cx:x.toFixed(0),cy:y.toFixed(0),r:(s*1.62).toFixed(1),class:'sceau-anneau'},g);
    puce(g,fz,x,y,s)}
  t.sc=g}
function groupes(cle){cle=cle||(i=>{const n=S.own[i];return n==null||n<0?null:n});const vu=new Set(),L=[];
  T.forEach(t=>{const n=cle(t.i);if(n==null||vu.has(t.i))return;const m=[];const st=[t.i];vu.add(t.i);
    while(st.length){const i=st.pop();m.push(i);for(const v of T[i].v)if(!vu.has(v)&&cle(v)===n){vu.add(v);st.push(v)}}L.push({n,m})});return L}
function contour(L,min){const id=new Map();L.forEach((g,k)=>{if(g.m.length>=min)g.m.forEach(i=>id.set(i,k))});const tr={};
  for(const a of ARETES){const ka=id.get(a.a),kb=id.get(a.b);if(ka===kb)continue;const d=`M${a.p1[0].toFixed(0)} ${a.p1[1].toFixed(0)}L${a.p2[0].toFixed(0)} ${a.p2[1].toFixed(0)}`;
    if(ka!==undefined)tr[ka]=(tr[ka]||'')+d;if(kb!==undefined)tr[kb]=(tr[kb]||'')+d}
  // bord du monde
  return tr}
/* ---------- les effets de groupe ----------
   28 nov. (« prends en compte qu'il faudra avoir plusieurs effets de ce type ») : chaque effet de groupe est une entrée de EFFETS.
   Chacun a son calque, sa « signature » visuelle et un rang ; les signatures se partagent des canaux distincts pour pouvoir
   se superposer sans se confondre :
     - voile : remplit les tuiles du groupe (un seul effet à la fois l'utilise : le plus haut rang)
     - rayons : relie les centres des tuiles (constellation)
     - contour : borde le groupe ; chaque effet a son propre décalage (anneau intérieur/extérieur) et son motif de trait
     - médaillon : empilé au-dessus du groupe, un par effet, dans l'ordre des rangs (pas de chevauchement)
   Pour ajouter un effet : une entrée { id, rang, min, cle(i) → valeur commune ou null, couleur(v), sigle(v), canaux:{...} }. */
const EFFETS=[
  {id:'faction',nom:'Synergie de faction',rang:1,min:3,
   cle:i=>{const o=S.own[i];if(o==null||o<0||T[i].mort)return null;const f=facZone(T[i],o);return f==='Neutre'?null:o+'|'+f},
   couleur:v=>FAC[v.split('|')[1]].col,sigle:v=>v.split('|')[1],
   canaux:{voile:true,rayons:true,contour:{decal:0,motif:'plein',etincelles:true}}}
  // d'autres effets viendront ici (canaux libres : contour décalé vers l'extérieur ou en pointillés, médaillon suivant de la pile)
];
/* boucle de fluidité 1 (28 nov.) : majLiens n'est refait que si le plateau ou l'échelle a vraiment changé (avant : à chaque arrêt
   de caméra), et les effets ne pulsent plus en continu (repeindre sans cesse de grandes surfaces coûtait cher sur le Pixel) ;
   une synergie qui naît ou grandit jette un éclat bref à la place. */
let liensCle='',tailles=new Map();
function majLiens(force){const px=(rendu.w||cam.w)/pxW,cle=(loin?'L':'')+S.own.join(',')+'|'+(S.niv||[]).join('')+'|'+Math.round(Math.log2(px)*2)+'|'+S.ici;
  if(!force&&cle===liensCle)return;liensCle=cle;G.liens.innerHTML='';
  /* le royaume : sa limite est tracée comme un rempart (trait sombre, trait à sa couleur, filet clair), lisible à tous les zooms
     (28 nov., « ajoute une meilleure visibilité de la limite du royaume ») */
  const R=groupes(),tr=contour(R,1);
  for(const k in tr){const c=FAC[S.joueurs[R[k].n].k].col;
    el('path',{d:tr[k],class:'royaume-ombre','stroke-width':Math.max(16,7*px).toFixed(1)},G.liens);
    // boucle 2 : créneaux (tirets) pour ne pas se confondre avec le contour plein de la synergie
    const w=Math.max(10,4.5*px);el('path',{d:tr[k],class:'royaume-trait',stroke:c,'stroke-width':w.toFixed(1),'stroke-dasharray':`${(w*1.7).toFixed(0)} ${(w*1.1).toFixed(0)}`},G.liens)}
  dessinerFronts(px);
  // de loin, on garde le plateau plat et lisible (statut des royaumes) : pas d'effets de groupe
  if(loin)return;
  const pile=new Map(),voileFait=new Set();
  [...EFFETS].sort((a,b)=>b.rang-a.rang).forEach(E=>{const L=groupes(E.cle),ts=contour(L,E.min),cal=el('g',{class:'effet effet-'+E.id},G.liens);
    for(const k in ts)dessinerEffet(E,L[k],ts[k],cal,px,voileFait,pile)})}
/* 28 nov. (« un effet qui montre quand 3 zones de même faction se touchent ou plus », puis « accentue l'effet de groupe de faction ») :
   voile de lumière, constellation de rayons, contour épais lisible à tous les zooms, étincelles, médaillon au sigle et « ×N ». */
function dessinerEffet(E,g,trace,cal,px,voileFait,pile){const C=E.canaux,c=E.couleur(g.n),clair=mix(c,'#ffffff',.65),dans=new Set(g.m),f2=q=>q[0].toFixed(0)+' '+q[1].toFixed(0);
  if(C.voile&&!g.m.some(i=>voileFait.has(i))){let v='';g.m.forEach(i=>{voileFait.add(i);v+='M'+T[i].p.map(f2).join('L')+'Z'});el('path',{d:v,class:'synergie voile',fill:c,style:'--f:'+Math.min(.62,.2+.045*g.m.length).toFixed(2)},cal)}
  if(C.contour){const d=C.contour.decal||0,w=x=>Math.max(x[0],x[1]*px)+d*px;const pointille=C.contour.motif==='pointille'?{'stroke-dasharray':`${(14*px).toFixed(0)} ${(10*px).toFixed(0)}`}:{};
    el('path',{d:trace,class:'synergie ombre','stroke-width':w([22,9]).toFixed(1)},cal);
    const halo=el('path',Object.assign({d:trace,class:'synergie halo',stroke:c,'stroke-width':w([46,20]).toFixed(1)},pointille),cal);
    const id=E.id+':'+g.n+':'+Math.min(...g.m),avant=tailles.get(id)||0;tailles.set(id,g.m.length);
    if(avant&&g.m.length>avant||!avant&&S.tourNum>1)halo.animate([{opacity:1,strokeWidth:w([90,40])},{opacity:.6,strokeWidth:w([46,20])}],{duration:1100,easing:'ease-out'});
    el('path',Object.assign({d:trace,class:'synergie fil',stroke:clair,'stroke-width':Math.max(9,4*px).toFixed(1)},pointille),cal);
    if(C.contour.etincelles&&0)el('path',{d:trace,class:'synergie etincelle','stroke-width':Math.max(6,3*px).toFixed(1),'stroke-dasharray':`${(5*px).toFixed(0)} ${(40*px).toFixed(0)}`},cal)}
  /* 12 déc. soir (utilisateur : « les petits points lumineux pour identifier les tuiles de même faction : enlève-les et augmente légèrement un effet plus ou moins fort pour le groupe ») : perles retirées (?liens=perles les remet), voile du groupe plus fort quand le groupe est grand. */
  const LS=new URLSearchParams(location.search).get('liens')||'aucun';   // 28 nov. : choix « 2 » (perles sur les joints) ; « les lignes, on les utilisera dans une prochaine phase » : rayons gardés en réserve (?liens=rayons)
  // 28 nov. soir (« mets les perles visibles plus bas dans le zoom ») : les perles n'apparaissent qu'en vue rapprochée (moins de 3 unités par pixel)
  if(C.rayons&&LS==='perles'&&px<3){g.m.forEach(i=>{for(const v of T[i].v)if(v>i&&dans.has(v)){const a=ARETES.find(e=>(e.a===i&&e.b===v)||(e.a===v&&e.b===i));if(!a)continue;
      const mx=(a.p1[0]+a.p2[0])/2,my=(a.p1[1]+a.p2[1])/2,rr=Math.max(14,7*px);
      el('circle',{cx:mx.toFixed(0),cy:my.toFixed(0),r:(rr*1.8).toFixed(1),fill:c,class:'synergie perle-halo'},cal);
      el('circle',{cx:mx.toFixed(0),cy:my.toFixed(0),r:rr.toFixed(1),fill:clair,stroke:c,class:'synergie noeud'},cal)}})}
  if(C.rayons&&LS==='rayons'){let ray='';g.m.forEach(i=>{for(const v of T[i].v)if(v>i&&dans.has(v))ray+=`M${f2(T[i].c)}L${f2(T[v].c)}`});
    el('path',{d:ray,class:'synergie rayon-halo',stroke:c,'stroke-width':Math.max(20,9*px).toFixed(1)},cal);
    el('path',{d:ray,class:'synergie rayon',stroke:clair,'stroke-width':Math.max(5,2.2*px).toFixed(1)},cal);
    g.m.forEach(i=>el('circle',{cx:T[i].c[0].toFixed(0),cy:T[i].c[1].toFixed(0),r:Math.max(9,4.5*px).toFixed(1),class:'synergie noeud',fill:clair,stroke:c},cal))}
  // médaillon : sur la tuile la plus centrale du groupe, empilé au-dessus des médaillons d'autres effets sur la même tuile
  let x=0,y=0;g.m.forEach(i=>{x+=T[i].c[0];y+=T[i].c[1]});x/=g.m.length;y/=g.m.length;
  let b=g.m[0],bd=1e18;g.m.forEach(i=>{if(i===S.ici)return;const d=(T[i].c[0]-x)**2+(T[i].c[1]-y)**2;if(d<bd){bd=d;b=i}});
  const t=T[b],r=Math.max(Math.min(70,t.r*.5),22*px);   // au moins 44 px à l'écran
  // boucle 2 : un médaillon ne recouvre jamais un autre (effets d'un même groupe ou groupes voisins) : on l'empile au-dessus
  let mx=t.c[0],my=t.c[1]+t.r*.15;const MED=pile.get('m')||[];pile.set('m',MED);
  for(let k=0;k<12&&MED.some(q=>Math.abs(q[0]-mx)<(q[2]+r)*1.7&&Math.abs(q[1]-my)<(q[2]+r)*1.25);k++)my-=r*2.6;MED.push([mx,my,r]);
  const m=el('g',{class:'bonus',transform:`translate(${mx.toFixed(0)} ${my.toFixed(0)})`},cal);
  el('circle',{r:(r*1.25).toFixed(1),fill:c,class:'bonus-aura'},m);
  el('circle',{r:r.toFixed(1),fill:mix(c,'#1a0c04',.3),class:'bonus-fond'},m);
  const k=E.sigle(g.n),G2=SIGLE[k]||{},sc_=`translate(0 ${(-r*.28).toFixed(1)}) scale(${(r*.42).toFixed(2)})`;
  if(G2.f)el('path',{d:G2.f,transform:sc_,fill:'#fff8e8'},m);if(G2.s)el('path',{d:G2.s,transform:sc_,fill:'none',stroke:'#fff8e8','stroke-width':.2,'stroke-linecap':'round'},m);
  el('text',{class:'bonus-txt','font-size':(r*.62).toFixed(0),y:(r*.62).toFixed(0)},m).textContent='×'+g.m.length;
  if(LS!=='rayons'){const e=el('g',{transform:`translate(0 ${(r*1.75).toFixed(0)})`},m);el('rect',{x:(-r*1.6).toFixed(0),y:(-r*.42).toFixed(0),width:(r*3.2).toFixed(0),height:(r*.8).toFixed(0),rx:(r*.4).toFixed(0),fill:mix(c,'#1a0c04',.4),class:'bonus-fond'},e);
    el('text',{class:'bonus-txt','font-size':(r*.56).toFixed(0),y:(r*.19).toFixed(0)},e).textContent='Synergie'}}
function majCurseur(){G.curseur.innerHTML='';if(S.sel<0)return;const t=T[S.sel];
  el('polygon',{points:pts(t.p),class:'curseur halo'},G.curseur);el('polygon',{points:pts(t.p),class:'curseur'},G.curseur);
  /* 6 déc. (utilisateur : « le bouton soutien me laisse perplexe, je ne sais pas trop comment lier mes tuiles ») : le mode montre
     quoi toucher. Étape 1, vos tuiles qui peuvent soutenir sont cerclées ; étape 2, seules les tuiles possibles s'allument. */
  if(S.mode){const n=humain(),de=S.mode==='sources'?S.vers:S.lienDe,px=(rendu.w||cam.w)/pxW,poly=q=>'M'+q.p.map(v=>v[0].toFixed(0)+' '+v[1].toFixed(0)).join('L')+'Z';let d='';
    const C=de==null?T.filter(q=>!q.mort&&LIANT(q.i)).map(q=>[q.i]):cibles();let dn='',db='',dg='';const dans=new Map(C.map(c=>[c[0],c]));
    for(const [k,,ok] of C)if(de!=null&&S.mode==='soutiens'&&S.own[k]===n)db+=poly(T[k]);else if(de==null||ok)d+=poly(T[k]);else dn+=poly(T[k]);
    /* 7 déc. (utilisateur : « avec le joystick sélectionner les tuiles ; soit la tuile est grisée car invalide, ou bien un encadré
       vert si c'est une attaque (pour l'instant gagnée) ou bleu si c'est un Donjon ; on affiche l'information pertinente ») */
    if(de!=null){for(const q of T)if(!q.mort&&q.i!==de&&!dans.has(q.i))dg+=poly(q);if(dg)el('path',{d:dg,class:'sout-gris'},G.curseur)
      const c=dans.get(S.sel),cl=S.sel===de?'':!c?'c-gris':S.mode==='soutiens'&&S.own[S.sel]===n?'c-bleu':c[2]?'c-vert':'c-rouge';
      if(cl)for(const e of G.curseur.querySelectorAll('.curseur')){e.classList.add(cl);e.style.strokeWidth=(e.classList.contains('halo')?Math.max(16,11*px):Math.max(7,5*px)).toFixed(1);S.curs=(S.curs||[]);S.curs.push(e)}}
    if(db)el('path',{d:db,class:'sout-choix don','stroke-width':Math.max(4,3*px).toFixed(1)},G.curseur);
    if(dn)el('path',{d:dn,class:'sout-choix faible','stroke-width':Math.max(2.5,1.8*px).toFixed(1)},G.curseur);
    if(d)el('path',{d,class:'sout-choix'+(de==null?'':' cible'),'stroke-width':Math.max(4,3*px).toFixed(1)},G.curseur);
    if(de!=null)el('polygon',{points:pts(T[de].p),class:'sout-depart','stroke-width':Math.max(6,4.5*px).toFixed(1)},G.curseur);
    // l'étiquette de chaque tuile possible : bonus du Donjon, ou force de la bête / force demandée
    if(de!=null&&px<9){const fs=15*px;/* 12 déc. (passe de finition) : quarante étiquettes « 8/4 » identiques noyaient le plateau. La force de vos bêtes est dite une fois
       dans la fiche ; chaque tuile ne porte plus qu'un chiffre : la force demandée (ou, pour choisir qui attaque, la force de la bête). */
    for(const [k,t0,ok] of C){if(!ok)continue;const txt=t0.includes('/')?t0.split('/')[S.mode==='sources'?0:1]:t0,q=T[k],y=q.c[1]-Math.max(q.r*.45,fs*1.2);
      el('rect',{x:(q.c[0]-fs*(.45+txt.length*.3)).toFixed(0),y:(y-fs*.78).toFixed(0),width:(fs*(.9+txt.length*.6)).toFixed(0),height:(fs*1.3).toFixed(0),rx:(fs*.4).toFixed(0),class:'sout-badge'+(S.mode==='soutiens'&&S.own[k]===n?' bleu':ok?' ok':' non')},G.curseur);
      el('text',{x:q.c[0].toFixed(0),y:(y+fs*.22).toFixed(0),'font-size':fs.toFixed(1),class:'sout-badge-t'},G.curseur).textContent=txt}}}
  if(S.mode==='soutiens'&&S.lienDe!=null&&S.lienDe!==S.sel){const ch=chemin(S.lienDe,S.sel,humain()),[l,q]=ch?trace([S.lienDe,...ch],Math.max(5,2.6*(rendu.w||cam.w)/pxW)):fleche(S.lienDe,S.sel,Math.max(5,2.6*(rendu.w||cam.w)/pxW));el('path',{d:l,class:'lien-sout trace'},G.curseur);el('path',{d:q,class:'lien-pointe trace'},G.curseur)}
  if(S.curs){for(const e of S.curs)G.curseur.appendChild(e);S.curs=null}}
const compte=n=>{let c=0;for(const o of S.own)if(o===n)c++;return c};
function majBarre(){
  const tour=document.getElementById('tour'),sc=document.getElementById('scores');
  if(!S.joueurs.length){tour.innerHTML='';sc.innerHTML='';return}
  const j=S.joueurs[S.tour],dur=S.duree?` · tour ${Math.min(S.tourNum,S.duree)}/${S.duree}`:` · tour ${S.tourNum}`;
  tour.innerHTML=S.fini?'<span>Partie finie</span>':`<span class="pastille" style="--c:${FAC[j.k].col}"></span><span>${j.ia?'<b>'+FAC[j.k].nom+'</b> <span class="pense">choisit…</span>':'<b>À vous</b>'+dur+(PQ.get('demo')==='1'?' · Démo':j.chantier===S.tourNum?' · Chantier utilisé':commande(S.tour)?' · 1 chantier':' · 1 chantier · Citadelle conseillée')}</span>`;
  sc.innerHTML=S.joueurs.map((p,n)=>`<span class="score${n===S.tour&&!S.fini?' actif':''}" style="--c:${FAC[p.k].col}" title="${FAC[p.k].nom}">${sigleSVG(p.k)}${compte(n)}</span>`).join('')}
function majFiche(){actualiserBilan();
  const f=document.getElementById('fiche');const j=S.joueurs[S.tour],monTour=!S.fini&&j&&!j.ia;let h='';
  if(S.sel<0){h=`<div class="nom">Le lutrin</div><div class="quoi">Touchez une tuile libre pour la viser.</div><div class="etat">&nbsp;</div>`}
  else{const t=T[S.sel],o=S.own[S.sel],inf=t.info;
    const vois=t.v.map(v=>S.own[v]),libres=vois.filter(o=>o===-1).length,amies=vois.filter(o=>o===0).length;
    const n=S.niv?S.niv[t.i]||0:0,[ca,cb]=t.choix||[];
    const fz=facZone(t,o),pz=n>0?t.poles[0]:n<0?t.poles[1]:'',niv=n?' '+(n>0?'+':'−')+Math.abs(n):'',roy=o>=0?S.joueurs[o].k:null;
    const etat=t.mort?`${sigleSVG('Ombre')}Ombre sauvage · Purifiez depuis une tuile voisine de votre royaume.`
      :o<0?(n?`${sigleSVG(fz)}${FAC[fz].nom}${niv}${pz?' ('+pz+')':''} · à l'envers : ${sigleSVG(n>0?cb:ca)}${FAC[n>0?cb:ca].nom} · libre`
        :`Neutre · libre · + ${sigleSVG(ca)}${FAC[ca].nom}${t.poles[0]?' ('+t.poles[0]+')':''} · − ${sigleSVG(cb)}${FAC[cb].nom}${t.poles[1]?' ('+t.poles[1]+')':''}`)
      :`${fz==='Neutre'?`Neutre · + ${sigleSVG(ca)}${FAC[ca].nom} · − ${sigleSVG(cb)}${FAC[cb].nom}`:sigleSVG(fz)+FAC[fz].nom+niv+' · à l\'envers : '+sigleSVG(n>0?cb:ca)+FAC[n>0?cb:ca].nom} · royaume : ${o===0?'à vous':sigleSVG(roy)+FAC[roy].nom}${estDepart(T[S.sel],o)?'':' · tuile ajoutée'}`;
    const ici=S.sel===S.ici?' · <span class="ici-txt">'+(S.iciVrai?'vous étiez ici':'vous êtes ici')+'</span>':'';
    h=`<div class="nom">${t.mort?'Zone d\'ombre (l\'Ombre)':inf[0]}</div><div class="quoi">${TYPES[inf[1]]||''}${inf[2]&&!t.mort?' · '+inf[2]:''}</div><div class="etat">${etat}${ici}</div>`}
  // règle 3 : ce que la tuile visée fait dans la chaîne des bêtes
  if(S.sel>=0&&S.liens&&S.joueurs.length&&!T[S.sel].mort){const i=S.sel,n=humain(),o=S.own[i],ty=T[i].info[1],L=S.liens[n]||{},nom=k=>T[k].info[0],
      enRoute=(S.betes||[]).filter(b=>b.n===n&&b.vers===i).length,ici=(S.betes||[]).filter(b=>b.pos===i).length;let x='';
    if(o===-1||(o>=0&&o!==n))x=visable(i,n)?`<span class="force-ok">Force demandée ${besoinDe(i,n)}</span>${enRoute?` · ${enRoute} bête${enRoute>1?'s':''} en route`:''}`:'<span class="hors">Ne touche pas votre royaume</span>';
    else if(o===n){if(ty==='ANT')x=(S.niv[i]?'Antre':'Antre à développer (niveau 0), Hobbits seulement, vers un Donjon')+` : réserve ${S.stock[i]||0} sur ${COUT_BETE} pour une bête`;else if(ty==='RES'&&!S.niv[i])x='Ressource au niveau 0 : ne produit rien';else if(ty==='CIT')x=S.niv[i]?`Citadelle : commande ${FAC[facZone(T[i])]?FAC[facZone(T[i])].nom:'sa faction'} (+1 force à ses bêtes, +1 défense à ses tuiles)`:'Citadelle à monter (niveau 0) : sans commandement';else if(ty==='DON'){const E=etatDonjon(i,n);x='Donjon '+({sans:'<span class="i-rouge">sans cible</span>',devel:'à développer (niveau 0)',attente:'en attente de bêtes : aucun Antre ne lui en envoie',ok:'au travail'})[E.e]+` : ${S.stock[i]||0} arme${(S.stock[i]||0)>1?'s':''} en réserve${E.antres?` · nourri par ${E.antres} Antre${E.antres>1?'s':''}`:''}${E.route?` · ${E.route} bête${E.route>1?'s':''} en route`:''}${E.armees?` · ${E.armees} armée${E.armees>1?'s':''} ici`:''}`};
      if(L[i]!=null)x+=(x?' · ':'')+(relie(i,L[i],humain())?`soutient ${nom(L[i])}`:`ligne coupée vers ${nom(L[i])}`);if(ici)x+=` · ${ici} bête${ici>1?'s':''} ici`}
    if(S.mode==='soutiens'&&S.lienDe!=null){const a=T[S.lienDe].info[1],nb=cibles().length;
      x='<b class="etape">'+(S.refus?S.refus+' ':'')+(!nb?'Aucune tuile possible pour l\'instant.'
        :a==='RES'?(S.niv[S.lienDe]===0?'Ressource inactive au niveau zéro.':'Touchez un Antre ou un Donjon allumé pour lui apporter +1 par tour.')
        :a==='ANT'&&S.niv[S.lienDe]===0?'Le Hobbit doit passer par un Donjon pour être armé.':a==='ANT'?`Votre Donjon (bleu) ajoute sa force à la bête. Sans lui, la bête a une force de ${forceBete(S.lienDe,null)} : le chiffre vert est la force demandée.`
        :`Vos bêtes armées ont une force de ${forceDon(S.lienDe,humain())}. Le chiffre vert est la force demandée ; contour rouge : trop faibles.`)+'</b>'}
    else if(S.mode==='sources')x='<b class="etape">'+(S.refus?S.refus+' ':'')+(cibles().length?`Force demandée : ${besoinDe(S.vers,humain())}. Le chiffre vert est la force des bêtes de cet Antre ou de ce Donjon ; contour rouge : trop faibles.`:'Aucun de vos Antres ou Donjons ne peut l\'atteindre.')+'</b>';
    if(S.mode&&(S.mode==='sources'?S.vers:S.lienDe)!=null){const de=S.mode==='sources'?S.vers:S.lienDe,c=cibles().find(q=>q[0]===i);
      if(i!==de){let y;const src=S.mode==='sources'?i:de,a=T[src].info[1],cb=S.mode==='sources'?de:i;
        if(c&&S.mode==='soutiens'&&o===n)y=a==='RES'?`<span class="i-bleu">${TYPES[ty]} à vous : la Ressource lui apporte +${c[1]} par tour.</span>`
          :`<span class="i-bleu">Donjon à vous : la bête y gagne ${c[1]} (force ${forceTuile(de)} → ${forceBete(de,i)}), puis repart armée.</span>`;
        else if(c){const [f,b]=c[1].split('/');y=c[2]?`<span class="i-vert">Attaque gagnée : bête de force ${f}, force demandée ${b}${a==='ANT'?' (sans Donjon, demi-force)':''}.</span>`
          :`<span class="i-rouge">Attaque trop faible : bête de force ${f}, il en faut ${b}${a==='ANT'?' (passez par un Donjon)':''}.</span>`}
        else y='<span class="i-gris">Tuile invalide : '+(S.mode==='sources'?(o!==n?'elle n\'est pas à vous':ty!=='ANT'&&ty!=='DON'?'ni Antre ni Donjon':'pas de chemin par vos tuiles')
          :o===n?(a==='ANT'?'ce n\'est pas un Donjon':a==='DON'?'elle est déjà à vous':'ni Antre ni Donjon'):a==='RES'?'une Ressource ne nourrit que vos tuiles':!visable(i,n)?'elle ne touche pas votre royaume':'pas de chemin par vos tuiles')+'.</span>';
        x='<b class="etape">'+y+'</b>'+(XBOX?' A : choisir · B : annuler':'')}}
    if(x)h=h.replace('<div class="etat">','<div class="etat">'+x+' · ')}
  /* 6 déc. (utilisateur : « remplace le bouton soutien ; quand on sélectionne une tuile, on aura une liste de choix priorisés à
     droite ») : la fiche propose les actions de la tuile visée, la plus utile en premier. */
  const pick=S.mode==='soutiens'||S.mode==='sources';let liste='';
  if(!pick&&S.sel>=0&&S.joueurs.length&&!S.fini)liste='<div class="choix">'+actionsDe(S.sel).map((a,k)=>`<button class="choix-b${k?'':' premier'}" data-a="${a.id}" ${(a.id==='envoi'||a.id==='attaque')&&!monTour?'disabled':''}><b>${a.t}</b>${a.s?`<small>${a.s}</small>`:''}</button>`).join('')+'</div>';
  if(pres&&liste&&S.sel>=0){const i=S.sel,G_=new Map();for(const b of S.betes||[]){if(b.pos!==i)continue;const k=b.n+'|'+forceDe(b)+'|'+(b.arme?1:0)+'|'+b.vers+'|'+(b.ch?b.ch.length:0)+'|'+(b.type||'polype');G_.set(k,(G_.get(k)||0)+1)}
    const li=[...G_].sort((a,c)=>c[0].split('|')[1]-a[0].split('|')[1]).map(([k,nb])=>{const [n,f,ar,v,d,ty]=k.split('|'),j=S.joueurs[+n],quoi=!(+v>=0&&T[+v])?'attend':(+v===i||!+d)?'attend la prochaine cible':S.own[+v]===+n?(+ar?'rejoint ':'va s\'armer à ')+T[+v].info[0]:'attaque '+T[+v].info[0];
      return `<li><i style="background:${FAC[j.k].col}"></i><span><b>${nb>1?nb+' '+(CREA[ty]||CREA.polype).pl:(CREA[ty]||CREA.polype).nom} · force ${f}</b>${+ar?' · armé'+((CREA[ty]||{}).f?'e':'')+(nb>1?'s':''):''}<small>${quoi}${+d?` · arrive dans ${d} tour${+d>1?'s':''}`:''}</small></span></li>`});
    if(li.length)liste=liste.replace(/<\/div>$/,`<ul class="creatures">${li.slice(0,4).join('')}${li.length>4?`<li class="plus">et ${li.length-4} autre${li.length>5?'s':''} groupe${li.length>5?'s':''}</li>`:''}</ul></div>`)}
  h+=liste+`<div class="actions"><button class="btn principal" id="b-prendre" ${monTour?'':'disabled'}><span class="tch">A</span>${!monTour?'Patientez…':pick?(XBOX?'Choisir':'Annuler'):'Fin du tour'}</button>
    <div class="ligne"><button id="b-ordres" class="btn petit" ${!monTour||pick?"disabled":""}>Ordres</button><button class="btn petit" id="b-menu" aria-label="Nouvelle partie"><span class="tch">≡</span>↻</button>
    <button class="btn petit" id="b-son" aria-label="Son">${S.son?'♪':'♪̸'}</button></div></div>`;
  f.innerHTML=h;f.classList.toggle('pick',pick);
  if(S.sel>=0&&!T[S.sel].mort){const t=T[S.sel];window.mzAjouterChronique?.(f.querySelector('.quoi'),t.livre||t.chronique||t.id,S.niv?.[S.sel]||0)}
  f.querySelector('#b-prendre').onclick=()=>prendreSel('doigt');
  f.querySelector('#b-ordres').onclick=ouvrirOrdres;f.querySelector('#b-menu').onclick=()=>menu();
  f.querySelectorAll('.choix-b').forEach(b=>b.onclick=()=>{audio();faireAction(b.dataset.a)});
  f.querySelector('#b-son').onclick=()=>{S.son=!S.son;try{localStorage.setItem('lutrin-son',S.son?'1':'0')}catch(e){}majFiche()}}

/* 7 déc. (« différentes cartes pour les niveaux de zoom », « 2 oui » : les autres cartes) : la vue du monde. De loin, chaque
   royaume porte un médaillon (nombre de tuiles, bêtes en marche, nom) et chaque tuile attaquée un losange à la couleur de
   l'attaquant : on lit d'un coup d'œil qui grandit et où l'on se bat. */
function majMonde(){if(!G.monde)return;if(!loin||!S.joueurs.length||!BB){if(G.monde.firstChild){G.monde.innerHTML='';DEJA.monde=null}return}
  const px=(rendu.w||cam.w)/pxW,B=S.betes||[],nb=S.joueurs.map(()=>0),sx=S.joueurs.map(()=>0),sy=S.joueurs.map(()=>0),bt=S.joueurs.map(()=>0),att=new Map();
  for(const t of T){const o=S.own[t.i];if(o>=0){nb[o]++;sx[o]+=t.c[0];sy[o]+=t.c[1]}}
  for(const b of B){bt[b.n]++;if(b.vers!=null&&S.own[b.vers]!==b.n)att.set(b.vers,b.n)}
  if(pareil('monde',palier(px)+'|'+nb+'|'+bt+'|'+[...att]+'|'+S.tour)&&G.monde.firstChild)return;G.monde.innerHTML='';
  const g=G.monde,u=px;
  for(const [i,n] of att){const c=T[i].c,r=9*u;el('path',{d:`M${c[0]} ${c[1]-r}L${c[0]+r} ${c[1]}L${c[0]} ${c[1]+r}L${c[0]-r} ${c[1]}Z`,fill:FAC[S.joueurs[n].k].col,class:'monde-front','stroke-width':(1.6*u).toFixed(1)},g)}
  S.joueurs.forEach((j,n)=>{if(!nb[n])return;const x=sx[n]/nb[n],y=sy[n]/nb[n],r=21*u,col=FAC[j.k].col,moi=n===humain();
    el('circle',{cx:x,cy:y,r,fill:mix(col,'#000000',.35),stroke:n===S.tour?'#fff6d8':'#140a04','stroke-width':((n===S.tour?3:2)*u).toFixed(1),class:'monde-med'},g);
    el('text',{x,y:y+7.5*u,'font-size':(21*u).toFixed(1),class:'monde-nb'},g).textContent=nb[n];
    el('text',{x,y:y+r+15*u,'font-size':(12.5*u).toFixed(1),class:'monde-nom','stroke-width':(3*u).toFixed(1)},g).textContent=moi?'Vous':FAC[j.k].nom;
    if(bt[n])el('text',{x,y:y+r+28*u,'font-size':(10.5*u).toFixed(1),class:'monde-nom petit','stroke-width':(2.5*u).toFixed(1)},g).textContent=bt[n]+' bête'+(bt[n]>1?'s':'')})}

/* ---------- actions de la tuile visée ---------- */
// force d'une bête née dans l'Antre a : armée au Donjon d (force des deux tuiles + points pris), ou directe à demi-force
const forceBete=(a,d)=>{const f=!S.niv[a]?(d==null?0:2):d==null?Math.ceil(forceTuile(a)/2):forceTuile(a)+forceTuile(d)+Math.min(BONUS_PRIS,S.stock[d]||0);return f?f+bonusBete(S.own[a],typeBete(a)):f};
// Priorité aux bêtes effectivement armées qui attendent ici, sinon aux Antres reliés.
const forceDon=(d,n)=>{
  let m=0;
  for(const b of S.betes||[])if(b.n===n&&b.pos===d&&b.arme&&!b.mort&&!b.ch?.length)m=Math.max(m,forceDe(b));
  if(m)return m;
  const L=S.liens[n]||{};
  for(const k in L)if(L[k]===d&&T[+k].info[1]==='ANT'&&S.own[+k]===n&&relie(+k,d,n))m=Math.max(m,forceBete(+k,d));
  return m};
// les tuiles à toucher pendant un choix, avec leur étiquette : [tuile, texte, bon ou non]
function cibles(mode=S.mode,origine=mode==='sources'?S.vers:S.lienDe){const n=humain(),R=[];
  if(mode==='soutiens'&&origine!=null){const de=origine,a=T[de].info[1];
    for(const q of T){if(q.mort||q.i===de||!lienOk(de,q.i,n)||!relie(de,q.i,n))continue;
      if(a==='RES')R.push([q.i,S.niv[de]?'+1':'+0',!!S.niv[de]]);
      else if(S.own[q.i]===n)R.push([q.i,'+'+gainArmement(typeBete(de),q.i),true]);
      else{const f=a==='ANT'?forceBete(de,null):forceDon(de,n),b=besoinDe(q.i,n);R.push([q.i,f+'/'+b,f>=b])}}}
  else if(mode==='sources'&&origine!=null){const v=origine,b=besoinDe(v,n);
    for(const q of T){if(S.own[q.i]!==n||q.mort||!lienOk(q.i,v,n)||!relie(q.i,v,n))continue;const f=q.info[1]==='ANT'?forceBete(q.i,null):forceDon(q.i,n);R.push([q.i,f+'/'+b,f>=b])}}
  return R}
function developpementPossible(i,n){return !S.fini&&S.tour===n&&S.own[i]===n&&!T[i].mort&&(PQ.get('demo')==='1'||S.joueurs[n].chantier!==S.tourNum)}
function purificationPossible(i,n){
  return !S.mode&&!S.fini&&S.tour===n&&S.joueurs[n]&&!S.joueurs[n].ia&&T[i]?.mort&&S.own[i]===-2
    &&T[i].v.some(v=>S.own[v]===n&&!T[v].mort)
}
function actionsDe(i){const n=humain(),t=T[i],o=S.own[i],ty=t.info[1],L=S.liens[n]||{},A=[],nom=k=>T[k].info[0],ordres=FAC[S.joueurs[n]?.k||S.choixFac].ordres;if(t.mort){
    if(purificationPossible(i,n))A.push({id:'purifier',t:ordres.purifier,s:'Fin du tour sans attaque. La tuile redevient libre au niveau 0.'});
    return A
  }
  if(o===n)for(const v of t.v)if(purificationPossible(v,n))A.push({id:'ombre-'+v,t:'Viser l’Ombre de '+nom(v),s:'Voir la tuile avant de purifier'})
  const cur=L[i]!=null?(relie(i,L[i],n)?'à présent : '+nom(L[i]):'⚠ ligne coupée vers '+nom(L[i])):'⚠ rien pour l\'instant',
    ici=(S.betes||[]).filter(b=>b.pos===i&&b.n===n).length,enRoute=(S.betes||[]).filter(b=>b.n===n&&b.vers===i).length;
  if(o===n&&ty==='ANT'){A.push({id:'envoi',t:ordres.ANT+'…',s:'Envoyer les créatures · '+cur});A.push({id:'voir',t:'Voir les créatures',s:`réserve ${S.stock[i]||0} sur ${COUT_BETE} · ${ici} ici`})}
  else if(o===n&&ty==='DON'){A.push({id:'envoi',t:ordres.DON+'…',s:'Attaque armée · '+cur});A.push({id:'voir',t:'Voir les créatures',s:`${S.stock[i]||0} arme${(S.stock[i]||0)>1?'s':''} · ${ici} ici`})}
  else if(o===n&&ty==='RES')A.push({id:'envoi',t:ordres.RES+'…',s:'Antre ou Donjon · '+cur});
  else if(o!==n&&visable(i,n))A.push({id:'attaque',t:ordres.attaque+'…',s:`force demandée ${besoinDe(i,n)}${enRoute?` · ${enRoute} en route`:''}`});
  if(t.livre&&o===n)A.unshift({id:'livre',t:'📖 Lire le livre de '+t.info[0],s:'un livre dont vous êtes le héros'});
  A.push({id:'aller',t:'✧ Voyager ici',s:''});
  /* 13 déc. (utilisateur : « Pour la démo. Je veux un contrôle pour changer le niveau ») : deux boutons en bas de la liste, et Page haut / Page bas au clavier */
  if(developpementPossible(i,n)){const v=S.niv[i]||0;const pf=f=>`<i class="pf" style="background:${FAC[f]?FAC[f].col:'#888'}"></i>`;if(v<7)A.push({id:'nivp',t:'▲ Développer',s:`${pf(t.choix[0])}${v} → ${v+1}`});if(v>-7)A.push({id:'nivm',t:'▼ Développer',s:`${pf(t.choix[1])}${v} → ${v-1}`})}
  return A}
function finChoix(){S.mode=null;S.lienDe=null;S.vers=null;S.choix1=false;S.refus='';majLiensSoutien();majCurseur();majFiche()}
function faireAction(id){if(svg.classList.contains('territoires')&&(id==='envoi'||id==='attaque'))basculerCarte(false);const i=S.sel;if(i<0)return;const t=T[i],j=S.joueurs[S.tour],moi=!S.fini&&j&&!j.ia;
  if(typeof id==='string'&&id.startsWith('ombre-')){
    const v=Number(id.slice(6));
    if(!t.mort&&S.own[i]===humain()&&t.v.includes(v)&&purificationPossible(v,humain()))viser(v);
    return
  }
  if(id==='purifier'){
    if(!purificationPossible(i,humain()))return;
    S.bilan=debutBilan();S.bilan.purification=i;
    resoudre(S.tour,true);
    t.mort=false;t.reveil=true;S.own[i]=-1;S.niv[i]=0;CMD=null;
    decorTuile(t);majTuile(i);majBatiments();majLiens(true);poseOk();etincelles(t,'#fff6d8');
    if(S.duree&&S.tourNum===S.duree)publierReveils();
    tourSuivant();return
  }
  if(id==='aller'){aller(i);return}
  if(id==='livre'){lireLivre(i);return}
  if(id==='nivp'||id==='nivm'){if(!moi||!developpementPossible(i,S.tour))return;const v=Math.max(-7,Math.min(7,(S.niv[i]||0)+(id==='nivp'?1:-1)));if(v===(S.niv[i]||0))return;const avant=commande(humain());j.chantier=S.tourNum;S.niv[i]=v;CMD=null;if(!avant&&commande(humain()))setTimeout(()=>sacre(i),60);const L=S.liens[humain()];if(L&&L[i]!=null&&!lienOk(i,L[i],humain()))delete L[i];son('clic');sauver();majTout();eclat(i);return}
  if(id==='voir'){viserCam(t.c[0],t.c[1],Math.max(wMin(),1.9*pxW));return}
  if(!moi)return;
  if(id==='envoi'){S.mode='soutiens';S.lienDe=i;S.choix1=true}else if(id==='attaque'){S.mode='sources';S.vers=i}else return;
  // la vue recule juste assez pour montrer toutes les tuiles possibles
  const C=cibles();if(C.length){let x0=t.c[0],x1=x0,y0=t.c[1],y1=y0;for(const [k] of C){const q=T[k];x0=Math.min(x0,q.c[0]-q.r);x1=Math.max(x1,q.c[0]+q.r);y0=Math.min(y0,q.c[1]-q.r);y1=Math.max(y1,q.c[1]+q.r)}
    const w=Math.max((x1-x0)*1.15,(y1-y0)*1.15*pxW/pxH);if(w>cam.w||Math.abs((x0+x1)/2-cam.cx)>cam.w*.3||Math.abs((y0+y1)/2-cam.cy)>cam.w*pxH/pxW*.3)viserCam((x0+x1)/2,(y0+y1)/2,Math.min(8.5*pxW,Math.max(w,Math.min(cam.w,w*1.4))))}
  son('tic');majLiensSoutien();majCurseur();majFiche()}
// manette, bouton B : la première action de la tuile, ou annuler un choix en cours
function actionB(){if(S.mode){finChoix();return}if(S.sel>=0){const A=actionsDe(S.sel);if(A.length)faireAction(A[0].id)}}

/* ---------- jeu ---------- */
function viser(i,doux){if(i===S.sel)return;S.sel=i;majCurseur();majLiensSoutien();majFiche();if(!doux)son('tic');eclat(i)}
// un éclat de lumière passe sur la tuile qu'on vient de choisir
let nEclat=0;
/* la Citadelle prend son commandement : un éclat doré court sur tout le royaume, de la Citadelle vers les bords */
function sacre(i){const n=humain(),c=T[i].c;son('aller');etincelles(T[i],'#ffd76a');if(loin)return;
  T.filter(t=>S.own[t.i]===n).map(t=>[Math.hypot(t.c[0]-c[0],t.c[1]-c[1]),t.i]).sort((a,b)=>a[0]-b[0]).slice(0,60).forEach(([d,k],r)=>setTimeout(()=>eclat(k),r*28))}
function eclat(i){const t=T[i];if(!t||!G.etin||loin)return;const id='cp-eclat-'+(++nEclat),cp=el('clipPath',{id},G.etin);el('polygon',{points:pts(t.p)},cp);
  const g=el('g',{'clip-path':`url(#${id})`},G.etin),r=t.r*1.25,w=t.r*.42,x=t.c[0],y=t.c[1];
  // une bande de lumière inclinée traverse l'émail de gauche à droite, comme un reflet sur du verre
  const b=el('path',{d:`M${x-w} ${y-r}h${w}l${-w*.9} ${2*r}h${-w}Z`,class:'eclat'},g),b2=el('path',{d:`M${x+w*.35} ${y-r}h${w*.3}l${-w*.9} ${2*r}h${-w*.3}Z`,class:'eclat fin'},g);
  const k=[{transform:`translateX(${-r*1.5}px)`,opacity:0},{opacity:.6,offset:.25},{opacity:.6,offset:.7},{transform:`translateX(${r*1.7}px)`,opacity:0}],o={duration:620,easing:'cubic-bezier(.3,.1,.3,1)'};
  b2.animate(k,o);b.animate(k,o).onfinish=()=>{g.remove();cp.remove()}}
/* 12 déc. soir (utilisateur : « un effet quand une bête arrive dans un Donjon ») : un anneau doré s'ouvre sur le Donjon, des étincelles
   jaillissent et le fer tinte ; une seule fois par Donjon même si dix bêtes y entrent ensemble. */
const vuArme=new Map();
let armeT=0,armeN=0;
function arriveeDonjon(i,n,ty){if(!S.joueurs.length||n!==humain()||loin||!G.etin)return;const m=performance.now();if(m-(vuArme.get(i)||0)<600)return;vuArme.set(i,m);
  /* pas plus de quatre arrivées fêtées à la fois, et seulement à l'écran : un grand royaume en compte des dizaines par tour */
  if(m-armeT>600){armeT=m;armeN=0}if(++armeN>4)return;{const t=T[i];if(rendu.w&&(Math.abs(t.c[0]-rendu.cx)>rendu.w*.6||Math.abs(t.c[1]-rendu.cy)>rendu.w*.6))return}
  const t=T[i],e=el('circle',{cx:t.c[0],cy:t.c[1],r:t.r*.9,class:'anneau-arme'},G.etin);
  e.animate([{transform:'scale(.25)',opacity:1},{transform:'scale(1.15)',opacity:0}],{duration:700,easing:'ease-out'}).onfinish=()=>e.remove();
  etincelles(t,'#ffd76a');son('arme');cri(ty,.18)}
document.addEventListener('click',e=>{if(e.target.closest&&e.target.closest('button')){audio();son('clic')}},true);
function toucher(i,x,y){if(S.fini)return;const j=S.joueurs[S.tour],t=T[i];
  // vue de loin : un toucher rapproche d'abord la tuile, pour bien la voir
  if(cam.w/pxW>9&&!S.mode){viser(i);viserCam(t.c[0],t.c[1],Math.min(cam.w,3200));return}
  if(S.mode==='sources'&&j&&!j.ia){const n=humain(),v=S.vers;
    if(i!==v&&S.own[i]===n&&lienOk(i,v,n)&&relie(i,v,n)){S.liens[n][i]=v;sauver();poseOk();finChoix();S.sel=-1;viser(i,true)}
    else if(i===v)finChoix();else{son('refus');S.refus='Pas possible depuis cette tuile.';majFiche();S.refus=''}return}
  if(S.mode==='soutiens'&&j&&!j.ia){clicSoutien(i);return}
  viser(i)}
/* mode Soutiens à la manette ou au toucher bref : une première tuile (Ressource, Antre ou Donjon à vous), puis la tuile à soutenir ;
   toucher deux fois la même retire son lien */
function clicSoutien(i){const n=humain();S.refus='';
  // choix lancé depuis la liste d'actions : une seule tuile à toucher, puis on revient à la tuile de départ
  if(S.choix1&&S.lienDe!=null){const de=S.lienDe;
    if(i!==de&&lienOk(de,i,n)&&relie(de,i,n)){S.liens[n][de]=i;sauver();poseOk();finChoix();S.sel=-1;viser(de,true)}
    else if(i===de)finChoix();else{son('refus');S.refus='Pas possible ici.';majFiche();S.refus=''}return}
  viser(i,true);
  if(S.lienDe==null){if(S.own[i]===n&&['RES','ANT','DON'].includes(T[i].info[1])){S.lienDe=i;son('tic')}majCurseur();majFiche();return}
  const de=S.lienDe;S.lienDe=null;if(de===i){delete S.liens[n][de];majLiensSoutien();sauver()}else if(poserLien(de,i,n))poseOk();else{son('refus');S.refus='Pas possible ici.';if(LIANT(i))S.lienDe=i;else S.lienDe=de}majCurseur();majFiche();S.refus=''}
function basculerSoutiens(){const j=S.joueurs[S.tour];if(S.fini||!j||j.ia)return;S.mode=S.mode==='soutiens'?null:'soutiens';S.lienDe=null;majLiensSoutien();majCurseur();majFiche()}
/* Règle 1 (28 nov. soir, utilisateur : « on ne prend que les tuiles collées aux nôtres ; je veux bien voir ces tuiles sur la carte ;
   les inaccessibles devraient être grisées ») : une faction ne prend qu'une tuile libre qui touche une tuile de son royaume.
   Toutes les factions, rivales comprises. Qui n'a aucune tuile accessible passe son tour ; si personne ne peut jouer, la partie finit. */
const accessible=(i,n)=>S.own[i]===-1&&!T[i].mort&&T[i].v.some(v=>S.own[v]===n);
/* 29 nov. (utilisateur, « 1 ») : pour couper les lignes de ravitaillement, une bête peut aussi prendre une tuile adverse qui touche
   votre royaume, avec la même force demandée qu'une tuile libre. */
const visable=(i,n)=>!T[i].mort&&S.own[i]!==n&&S.own[i]>=-1&&T[i].v.some(v=>S.own[v]===n);
/* Règle 2 (29 nov., utilisateur : « 1c » ; lignes pour « illustrer le soutien et sa direction » ; « plus de force pour prendre des
   tuiles plus fortes » ; « seules les tuiles de soutien donnent un type de soutien ») : seule une Citadelle, un Antre ou un Donjon
   de votre royaume, touchant la tuile visée, peut la prendre (force 1). Les Ressources et les Assemblées soutiennent, chacune à sa
   façon **(essai, à valider)** :
   - Ressource : +1 de force à l'attaquante qu'elle touche (ligne de la Ressource vers l'attaquante) ;
   - Assemblée : −1 à la force demandée pour une tuile visée qu'elle touche (ligne de l'Assemblée vers la cible), 1 au moins.
   Force demandée : 1 + le niveau de la tuile visée, sans signe (BESOIN). */
// 29 nov. (« Citadelle devrait avoir un rôle de défense de royaume ; on n'attaque plus avec ») : seuls l'Antre et le Donjon attaquent.
// Rôle de défense de la Citadelle à préciser : rien ne reprend encore une tuile prise.
const ATTAQUE={ANT:'Antre',DON:'Donjon'},NOM_ATT=ATTAQUE;
const FORCE_BASE=2;const BESOIN=niv=>1+Math.ceil(Math.abs(niv)/3);
/* 29 nov. (« la voie 1 » ; « une tuile Ressource devrait apporter de la portée pour les Donjons et de la force pour les Antres ») :
   une attaquante vise au contact ou à deux tuiles en passant par vos tuiles (force −1 de loin). Une Ressource qui touche
   l'attaquante lui donne : Antre +1 de force ; Donjon +1 de portée. */
function force(i,n){const t=T[i];let best=null,moins=0;const LM=[];
  const touche=t.v.some(v=>S.own[v]===n);if(!touche)return{touche,best,moins,besoin:BESOIN(S.niv?S.niv[i]||0:0)};
  for(const v of t.v)if(S.own[v]===n&&T[v].info[1]==='MAR'){moins++;LM.push([v,i,'mar'])}
  // distances depuis la cible à travers vos tuiles (1 = touche la cible)
  const dist=new Map(),par=new Map();let front=[];for(const v of t.v)if(S.own[v]===n){dist.set(v,1);par.set(v,i);front.push(v)}
  for(let d=2;d<=9&&front.length;d++){const nx=[];for(const u of front)for(const w of T[u].v)if(S.own[w]===n&&!dist.has(w)&&w!==i){dist.set(w,d);par.set(w,u);nx.push(w)}front=nx}
  for(const [a,d] of dist){const ty=T[a].info[1];if(!ATTAQUE[ty])continue;const R=[];for(const v of T[a].v)if(S.own[v]===n&&T[v].info[1]==='RES')R.push(v);
    const portee=2+(ty==='DON'?R.length:0);if(d>portee)continue;
    const f=FORCE_BASE-(d>1?1:0)+(ty==='DON'?0:R.length),L=[];let u=a;while(u!==i){const p=par.get(u);L.push([u,p,'att']);u=p}
    R.forEach(v=>L.push([v,a,'res']));const F={a,type:ty,f,d,portee,L};if(!best||F.f>best.f||(F.f===best.f&&F.d<best.d))best=F}
  if(best)best.L=best.L.concat(LM);
  return{touche,best,moins,besoin:Math.max(1,BESOIN(S.niv?S.niv[i]||0:0)-moins)}}
const prenable=(i,n)=>{if(!accessible(i,n))return false;const F=force(i,n);return !!F.best&&F.best.f>=F.besoin};
const peutJouer=n=>T.some(t=>prenable(t.i,n));
const humain=()=>{const k=S.joueurs.findIndex(j=>!j.ia);return k<0?0:k};
/* 6 déc. (utilisateur : « la carte flashe un peu lors du fin de tour ») : chaque passage de tour (quatre par manche) vidait puis
   redessinait le voile gris des tuiles hors de portée, les liens et les bâtiments, même inchangés ; sur téléphone, le calque peut
   s'afficher vide le temps d'une image. Ces couches ne sont plus touchées que si leur dessin a vraiment changé. */
const DEJA={};const pareil=(k,v)=>{if(DEJA[k]===v)return true;DEJA[k]=v;return false};
function majAcces(){if(!G.acces)return;if(S.fini||!S.joueurs.length){G.acces.innerHTML='';DEJA.acces=null;return}const n=humain();let ok='',gris='';
  for(const t of T){if(S.own[t.i]!==-1||t.mort)continue;const d='M'+t.p.map(q=>q[0].toFixed(0)+' '+q[1].toFixed(0)).join('L')+'Z';if(accessible(t.i,n))ok+=d;else gris+=d}
  if(pareil('acces',n+ok+'|'+gris)&&G.acces.firstChild)return;G.acces.innerHTML='';
  if(gris)el('path',{d:gris,class:'inaccessible'},G.acces);
  if(ok){const c=FAC[S.joueurs[n].k].col;el('path',{d:ok,class:'accessible-halo',stroke:c},G.acces);el('path',{d:ok,class:'accessible',stroke:mix(c,'#ffffff',.3)},G.acces)}}
function prendreSel(e){if(S.mode){if(!XBOX&&e==='doigt')finChoix();else if(S.sel>=0)toucher(S.sel);return}finTour()}
function prendre(i,n){capturer(i,n);tourSuivant()}
function capturer(i,n){CMD=null;
  S.own[i]=n;const t=T[i],c=FAC[S.joueurs[n].k].col;
  // la couleur monte du centre de la tuile, comme une lumière qui s'allume
  const cp=el('clipPath',{id:'cp-flot-'+i},G.flots);el('polygon',{points:pts(t.p)},cp);
  const g=el('g',{'clip-path':`url(#cp-flot-${i})`},G.flots);
  const fl=el('circle',{cx:t.c[0],cy:t.c[1],r:t.r*2.6,fill:mix(c,'#ffffff',.6),class:'flot'},g);
  fl.animate([{transform:'scale(.05)',opacity:1},{transform:'scale(1)',opacity:.85,offset:.55},{transform:'scale(1.05)',opacity:0}],{duration:900,easing:'cubic-bezier(.2,.7,.3,1)'}).onfinish=()=>{g.remove();cp.remove()};
  etincelles(t,c);
  setTimeout(()=>{if(T[i]){majTuile(i);majLiens();batSale()}},180);
  son('prise',n);if(!S.joueurs[n].ia&&navigator.vibrate)try{navigator.vibrate(18)}catch(e){}}
/* règle 3 : un tour ne se joue plus en prenant une tuile, mais en finissant son tour (les bêtes marchent) ; chacun peut donc
   toujours jouer, plus besoin de passer */
function tourSuivant(){
  S.tour=(S.tour+1)%S.joueurs.length;if(S.tour===0){S.tourNum++;terminerBilan()}
  majAcces();majBetes(true);majLiensSoutien();batSale();majMonde();
  if(!S.own.some(o=>o===-1)||(S.duree&&S.tourNum>S.duree)){S.fini=true;oublier();majBarre();majFiche();setTimeout(fin,1300);return}
  majBarre();majFiche();majCurseur();sauver();
  if(S.joueurs[S.tour].ia)setTimeout(jouerIA,520+Math.random()*300)}
function etincelles(t,c){const n=Math.round(Math.min(22,6+t.r/(cam.w/pxW)));for(let k=0;k<n;k++){const a=Math.random()*Math.PI*2,d=t.r*(.6+Math.random()*1.4),s=t.r*(.05+Math.random()*.08);
  const e=el('circle',{cx:t.c[0],cy:t.c[1],r:s,fill:k%3?mix(c,'#ffffff',.6):'#fff6d8',class:'etin'},G.etin);
  e.animate([{transform:'translate(0,0) scale(1)',opacity:1},{transform:`translate(${Math.cos(a)*d}px,${Math.sin(a)*d}px) scale(.2)`,opacity:0}],{duration:700+Math.random()*600,easing:'cubic-bezier(.15,.7,.3,1)'}).onfinish=()=>e.remove()}}
/* ---------- Règle 3 : les bêtes (29 nov., réponses de l'utilisateur) ----------
   « Les Antres envoient leurs bêtes à un Donjon ; le Donjon arme la bête puis envoie ses bêtes vers la tuile choisie ;
   les bêtes se déplacent de 1 par tour. »
   1. « Une bête par tour pour l'instant » ; « chaque Antre a un coût pour faire naître une bête, donc dépend des ressources
      fournies » : une Ressource liée à un Antre lui apporte 1 par tour ; une bête coûte COUT_BETE (provisoire : 2).
   2. Le trajet se choisit par des lignes de soutien : Antre → Donjon, ou Antre → tuile directement, « mais beaucoup moins fort
      sans passer par un Donjon » (force de l'Antre divisée par deux, provisoire).
   3. « Force de la tuile Antre plus force de la tuile Donjon ; le Donjon accumule des points de bonus de ses Ressources ; une bête
      vient et prend X bonus (selon la créature) puis repart » : force d'une tuile = 1 + son niveau sans signe ; une bête ordinaire
      prend BONUS_PRIS points (provisoire : 2).
   4. « 4a » : on ne prend plus de tuile directement ; à la fin de votre tour, vos Ressources produisent, vos Antres font naître,
      et toutes vos bêtes avancent d'une tuile. À l'arrivée, une bête prend la tuile si sa force atteint la force de la tuile
      (1 + niveau, −1 par Assemblée à vous qui la touche, 1 au moins) ; sinon elle tombe.
   5. « 5b » : un mode « Soutiens » à part, où l'on trace les liens en glissant d'une tuile à l'autre. */
const COUT_BETE=2,BONUS_PRIS=2;let idBete=0;
/* 12 déc. soir (utilisateur : « j'aime les voir se déplacer d'une case par tour, bien que je veuille pouvoir augmenter ou diminuer ce
   nombre avec des règles de gameplay ») : le nombre de cases par tour est un réglage. Il reste à 1 tant qu'aucune règle ne le change
   (?pas=2 pour essayer). */
const PAS_BETE=Math.max(1,Math.min(4,+new URLSearchParams(location.search).get('pas')||1));
const forceTuile=i=>1+Math.abs(S.niv?S.niv[i]||0:0);
const gainArmement=(type,d)=>type==='hobbit'?1:forceTuile(d)+Math.min(BONUS_PRIS,S.stock[d]||0);
const donjonAllie=(i,n)=>T[i].info[1]==='DON'&&S.own[i]===n;
/* 13 déc. (utilisateur, dicté dans le fil Unreal puis « 3 » ici) : la Citadelle « prend un rôle de commandement », « un bonus à la
   faction de la Citadelle », « première action à faire : monter sa Citadelle ». Les Citadelles des fleurs de départ commencent au
   niveau 0, sans commandement. Chaque Citadelle tenue et montée (niveau différent de 0) commande la faction de sa zone : +1 de force
   à nos bêtes de cette faction (comptée à l'arrivée et dans les affichages) et +1 de défense à nos tuiles de cette faction (un rival
   doit avoir 1 de plus pour les prendre). Cumulable par Citadelle. Valeurs et lecture alignées sur Unreal, provisoires. */
/* 13 déc. (utilisateur : « affiche également un état pour les Donjons ») : l'état d'un Donjon du joueur, pour le signal posé sur
   la tuile et pour la fiche. sans = pas de cible ou ligne coupée (clignote) ; devel = niveau 0, à développer ; attente = une cible,
   mais aucun Antre ne lui envoie de bête et aucune n'est là ni en route ; ok = il travaille. */
function etatDonjon(i,n){const L=S.liens[n]||{},v=L[i],ici=(S.betes||[]).filter(b=>b.n===n&&b.pos===i),route=(S.betes||[]).filter(b=>b.n===n&&b.vers===i&&b.pos!==i).length;
  let antres=0;for(const k in L)if(L[k]===i&&T[+k].info[1]==='ANT'&&S.own[+k]===n)antres++;
  const armees=ici.filter(b=>b.arme).length,e=v==null||!relie(i,v,n)?'sans':!S.niv[i]?'devel':!antres&&!ici.length&&!route?'attente':'ok';
  return{e,antres,ici:ici.length,armees,route,v}}
let CMD=null;const FAC_CREA={};
function commandement(n){if(!CMD){CMD=S.joueurs.map(()=>({}));for(const t of T){const o=S.own[t.i];if(o>=0&&!t.mort&&t.info[1]==='CIT'&&S.niv[t.i]&&CMD[o]){const f=facZone(t);CMD[o][f]=(CMD[o][f]||0)+1}}}return CMD[n]||{}}
const bonusBete=(n,ty)=>{if(!FAC_CREA.fee)for(const f in CREA_FAC)FAC_CREA[CREA_FAC[f]]=f;return commandement(n)[FAC_CREA[ty]]||0};
const forceDe=b=>b.force+bonusBete(b.n,b.type);
const commande=n=>Object.keys(commandement(n)).length>0;
const besoinDe=(i,n)=>{let m=0;for(const v of T[i].v)if(S.own[v]===n&&T[v].info[1]==='MAR')m++;const o=S.own[i],def=o>=0&&o!==n?commandement(o)[facZone(T[i])]||0:0;return Math.max(1,forceTuile(i)-m)+def};
function initBetes(){S.liens=S.joueurs.map(()=>({}));S.betes=[];S.stock={};S.joueurs.forEach((j,n)=>liensAuto(n,true))}
function lienOk(de,vers,n){if(de===vers||S.own[de]!==n||T[de].mort)return false;const a=T[de].info[1],tv=T[vers].info[1];
  if(a==='RES')return S.own[vers]===n&&(tv==='ANT'||tv==='DON');
  if(a==='ANT')return (S.own[vers]===n&&tv==='DON')||(!!S.niv[de]&&visable(vers,n));   // 13 déc. : le Hobbit d'un Antre au niveau 0 ne part que vers un Donjon
  if(a==='DON')return visable(vers,n);
  return false}
function poserLien(de,vers,n){const L=S.liens[n];if(vers==null||L[de]===vers)delete L[de];else if(lienOk(de,vers,n)&&relie(de,vers,n))L[de]=vers;else return false;
  majLiensSoutien();majFiche();sauver();return true}
// chemin le plus court à travers vos tuiles (la dernière étape peut entrer dans la tuile visée, libre)
function chemin(de,vers,n){if(de===vers)return[];const par=new Map([[de,-1]]);let f=[de];
  while(f.length){const nx=[];for(const u of f)for(const w of T[u].v){if(par.has(w))continue;
      if(w===vers){const ch=[w];let x=u;while(x!==de){ch.unshift(x);x=par.get(x)}return ch}
      if(S.own[w]===n){par.set(w,u);nx.push(w)}}f=nx}
  return null}
/* 28 nov. soir (utilisateur) : « je veux que le soutien passe obligatoirement par nos tuiles, comme ça on peut couper des lignes
   de ravitaillement de ses adversaires ». Un lien n'existe que par un chemin continu de vos tuiles ; si ce chemin est rompu,
   le lien reste tracé mais coupé : il ne porte plus rien jusqu'à ce que le chemin revienne. */
const relie=(de,vers,n)=>!!chemin(de,vers,n);
function liensAuto(n,tous){const L=S.liens[n],mes=T.filter(t=>S.own[t.i]===n),d2=(a,b)=>(T[a].c[0]-T[b].c[0])**2+(T[a].c[1]-T[b].c[1])**2,
    proche=(i,f)=>{let b=-1,bd=1e18;for(const t of mes)if(f(t)){const d=d2(i,t.i);if(d<bd&&relie(i,t.i,n)){bd=d;b=t.i}}return b};
  for(const t of mes){const ty=t.info[1];if(!tous&&L[t.i]!=null&&lienOk(t.i,L[t.i],n)&&relie(t.i,L[t.i],n))continue;
    if(ty==='RES'){const v=proche(t.i,u=>u.info[1]==='ANT'||u.info[1]==='DON');if(v>=0)L[t.i]=v}
    else if(ty==='ANT'&&!S.niv[t.i]){if(L[t.i]!=null)delete L[t.i]}   // 13 déc. (« on préfère les laisser là à rien faire ») : pas de lien automatique pour un Antre à développer
    else if(ty==='ANT'){const v=proche(t.i,u=>u.info[1]==='DON');if(v>=0)L[t.i]=v;else{const c=meilleureCible(t.i,n);if(c>=0)L[t.i]=c;else delete L[t.i]}}
    else if(ty==='DON'){const c=meilleureCible(t.i,n);if(c>=0)L[t.i]=c;else delete L[t.i]}}}
function meilleureCible(de,n){
  // La frontière du royaume peut appartenir à plusieurs îlots. Explorer seulement celui du départ.
  const vus=new Set([de]),file=[de],bord=new Set();
  for(let i=0;i<file.length;i++)for(const v of T[file[i]].v){
    if(vus.has(v))continue;
    vus.add(v);
    if(S.own[v]===n)file.push(v);else if(visable(v,n))bord.add(v)}
  let b=-1,bs=1e18;
  for(const i of bord){const t=T[i],s=besoinDe(i,n)*1e6+(T[de].c[0]-t.c[0])**2+(T[de].c[1]-t.c[1])**2;
    if(s<bs||(s===bs&&i<b)){bs=s;b=i}}
  return b}
// Un chantier par tour. Remettre en service les filières avant de les renforcer.
function developperIA(n){
  const priorite=t=>({ANT:4,RES:3,DON:2,CIT:1}[t.info[1]]||0);
  const candidats=T.filter(t=>S.own[t.i]===n&&!t.mort&&priorite(t)&&Math.abs(S.niv[t.i])<7);
  candidats.sort((a,b)=>Math.abs(S.niv[a.i])-Math.abs(S.niv[b.i])||priorite(b)-priorite(a));
  if(!candidats.length||S.joueurs[n].chantier===S.tourNum)return;
  const i=candidats[0].i;
  S.niv[i]+=S.niv[i]<0?-1:1;
  S.joueurs[n].chantier=S.tourNum;CMD=null;return i
}
function resoudre(n,sansAttaque=false){const bilan=S.bilan&&n===humain()?S.bilan:null;const L=S.liens[n],pris=[],perdus=[];
  for(const k in L){const de=+k,v=L[k];if(S.own[de]!==n||!lienOk(de,v,n)){delete L[k];perdus.push(de);continue}
    if(T[de].info[1]==='RES'&&S.niv[de]&&relie(de,v,n)){S.stock[v]=(S.stock[v]||0)+1;if(bilan)bilan.apports++}}
  // une cible prise (par vous ou un rival) : l'Antre ou le Donjon vise de lui-même la tuile la plus facile à côté (provisoire)
  for(const de of perdus)if(S.own[de]===n&&(T[de].info[1]==='DON'||T[de].info[1]==='ANT')){const c=T[de].info[1]==='ANT'&&T.some(t=>S.own[t.i]===n&&t.info[1]==='DON')?-1:meilleureCible(de,n);if(c>=0&&lienOk(de,c,n))L[de]=c}
  for(const k in L){const a=+k,v=L[k];if(T[a].info[1]!=='ANT'||(S.stock[a]||0)<COUT_BETE)continue;const ch=chemin(a,v,n);if(!ch)continue;
    const transfert=donjonAllie(v,n);if(!transfert&&!S.niv[a])continue;S.stock[a]-=COUT_BETE;
    if(bilan)bilan.naissances++;S.betes.push({id:++idBete,n,pos:a,ch,vers:v,transfert,force:transfert?forceTuile(a):Math.ceil(forceTuile(a)/2),arme:false,ne:true,type:typeBete(a)})}
  // un pas d'une bête ; renvoie vrai si elle peut encore avancer ce tour
  const unPas=b=>{
    if(S.own[b.pos]!==n){if(bilan)bilan.coupures.push(b.pos);b.mort=true;return false}
    // Le dernier maillon d'un transfert est allié, comme les maillons intermédiaires.
    // Le type protège aussi les Hobbits des sauvegardes antérieures à ce marqueur.
    if(!b.arme&&(b.transfert||b.type==='hobbit')&&!donjonAllie(b.vers,n)){if(bilan)bilan.coupures.push(b.pos);b.mort=true;return false}
    if(!b.ch.length){if(S.own[b.pos]===n&&T[b.pos].info[1]==='DON')armer(b);else if(!rediriger(b))b.mort=true;return false}
    // la tuile visée a été prise entre-temps : la bête cherche la tuile libre la plus facile à côté d'elle (provisoire)
    if(!visable(b.vers,n)&&!(S.own[b.vers]===n&&T[b.vers].info[1]==='DON')&&!rediriger(b)){if(bilan)bilan.coupures.push(b.pos);b.mort=true;return false}
    const nx=b.ch[0];
    if(S.own[nx]!==n&&nx!==b.vers){if(bilan)bilan.coupures.push(b.pos);b.mort=true;return false}  // le chemin est coupé
    // Pendant une purification, les bêtes gardent leur ordre au seuil du combat.
    if(sansAttaque&&S.own[nx]!==n)return false;
    b.ch.shift();b.pos=nx;
    if(!b.ch.length){if(nx===b.vers&&visable(nx,n)){const force=forceDe(b),defense=besoinDe(nx,n);
      if(bilan)bilan.combats.push({i:nx,force,defense});
      if(force>=defense){
        if(S.bilan&&S.own[nx]===humain())S.bilan.pertes.push({i:nx,n,force,defense});
        pris.push(nx);if(S.own[nx]>=0)delete S.stock[nx];capturer(nx,n);if(S.joueurs.length&&n===humain())cri(b.type,.3)}b.mort=true}
      else if(S.own[nx]===n&&T[nx].info[1]==='DON')armer(b);else if(S.own[nx]!==n)b.mort=true;return false}
    return true};
  for(const b of S.betes){if(b.n!==n)continue;if(b.ne){b.ne=false;continue}   // une bête née ce tour attend le suivant pour partir
    for(let k=0;k<PAS_BETE;k++)if(!unPas(b))break}
  S.betes=S.betes.filter(b=>!b.mort);return pris}
function rediriger(b){const c=meilleureCible(b.pos,b.n);if(c<0)return false;const ch=chemin(b.pos,c,b.n);if(!ch||!ch.length)return false;b.ch=ch;b.vers=c;return true}
function armer(b){const i=b.pos,n=b.n;if(!b.arme){if(S.bilan&&n===humain())S.bilan.armes++;arriveeDonjon(i,n,b.type);b.force+=gainArmement(b.type,i);
    if(b.type!=='hobbit')S.stock[i]=Math.max(0,(S.stock[i]||0)-BONUS_PRIS);
    b.arme=true;b.transfert=false}
  const v=S.liens[n][i];if(v!=null&&visable(v,n)){const ch=chemin(i,v,n);if(ch){b.ch=ch;b.vers=v}}}
function finTour(){const j=S.joueurs[S.tour];if(S.fini||!j||j.ia)return;S.mode=null;S.bilan=debutBilan();resoudre(S.tour);tourSuivant()}
function jouerIA(){if(S.fini||!S.joueurs[S.tour]?.ia)return;const n=S.tour;const chantier=developperIA(n);if(chantier!=null)majTuile(chantier);liensAuto(n,false);resoudre(n);tourSuivant()}
/* dessin : les liens du joueur (flèches) et les bêtes (figurines d'étain) */
function fleche(de,vers,w){const A=T[de],Z=T[vers],dx=Z.c[0]-A.c[0],dy=Z.c[1]-A.c[1],L=Math.hypot(dx,dy)||1,ux=dx/L,uy=dy/L,
    x0=A.c[0]+ux*A.r*.3,y0=A.c[1]+uy*A.r*.3,x1=Z.c[0]-ux*Z.r*.38,y1=Z.c[1]-uy*Z.r*.38,hw=w*1.7,hl=w*2.6;
  return[`M${x0.toFixed(0)} ${y0.toFixed(0)}L${(x1-ux*hl*.6).toFixed(0)} ${(y1-uy*hl*.6).toFixed(0)}`,
    `M${x1.toFixed(0)} ${y1.toFixed(0)}L${(x1-ux*hl-uy*hw).toFixed(0)} ${(y1-uy*hl+ux*hw).toFixed(0)}L${(x1-ux*hl+uy*hw).toFixed(0)} ${(y1-uy*hl-ux*hw).toFixed(0)}Z`]}
// le lien suit son chemin à travers vos tuiles, de centre en centre ; la pointe entre dans la dernière tuile
function trace(ids,w){const P=ids.map(i=>T[i].c.slice()),k=P.length-1;const cut=(a,b,f)=>{const dx=b[0]-a[0],dy=b[1]-a[1],L=Math.hypot(dx,dy)||1;return[dx/L,dy/L,L]};
  let [ux,uy]=cut(P[0],P[1]);P[0]=[P[0][0]+ux*T[ids[0]].r*.3,P[0][1]+uy*T[ids[0]].r*.3];
  [ux,uy]=cut(P[k-1],P[k]);const x1=P[k][0]-ux*T[ids[k]].r*.38,y1=P[k][1]-uy*T[ids[k]].r*.38,hw=w*1.7,hl=w*2.6;P[k]=[x1-ux*hl*.6,y1-uy*hl*.6];
  return['M'+P.map(q=>q[0].toFixed(0)+' '+q[1].toFixed(0)).join('L'),
    `M${x1.toFixed(0)} ${y1.toFixed(0)}L${(x1-ux*hl-uy*hw).toFixed(0)} ${(y1-uy*hl+ux*hw).toFixed(0)}L${(x1-ux*hl+uy*hw).toFixed(0)} ${(y1-uy*hl-ux*hw).toFixed(0)}Z`]}
const MILIEUX=new Map();
function milieu(a,b){const k=a<b?a+'_'+b:b+'_'+a;let m=MILIEUX.get(k);if(!m){const e=ARETES.find(e=>(e.a===a&&e.b===b)||(e.a===b&&e.b===a));
    m=e?[(e.p1[0]+e.p2[0])/2,(e.p1[1]+e.p2[1])/2]:[(T[a].c[0]+T[b].c[0])/2,(T[a].c[1]+T[b].c[1])/2];MILIEUX.set(k,m)}return m}
let pxSout=0;const palier=px=>Math.round(Math.log2(Math.max(.01,px))*4);
function majLiensSoutien(){if(!G.sout||!S.liens)return;pxSout=palier((rendu.w||cam.w)/pxW);if(!S.joueurs.length){G.sout.innerHTML='';DEJA.sout=null;return}const n=humain(),L=S.liens[n];if(!L){G.sout.innerHTML='';DEJA.sout=null;return}
  /* 6 déc. (capture de l'utilisateur : une énorme tache orange sur le plateau) : l'épaisseur était calculée une fois, à la vue
     du moment ; visée de loin puis vue de près, la ligne devenait une gélule géante. Elle est redessinée quand le zoom change (fixer). */
  const px=(rendu.w||cam.w)/pxW,actif=S.mode==='soutiens',w=Math.max(3,(actif?2.2:1.1)*px),wf=Math.max(5,2.6*px),gr={res:['',''],ant:['',''],don:['',''],coupe:['',''],fort:['','']};
  /* 6 déc. (lisibilité) : les liens forment un réseau de routes : chaque tronçon entre deux tuiles n'est tracé qu'une fois par
     couleur, même si dix liens y passent, et chaque tuile soutenue ne reçoit qu'une pointe par côté. */
  const vus={res:new Set(),ant:new Set(),don:new Set(),coupe:new Set(),fort:new Set()},f0=q=>q[0].toFixed(0)+' '+q[1].toFixed(0),
    trait=(q,cle,A,Z)=>{if(vus[q].has(cle))return;vus[q].add(cle);gr[q][0]+='M'+f0(A)+'L'+f0(Z)},
    pointe=(q,cle,A,b,wq)=>{if(vus[q].has(cle))return;vus[q].add(cle);const Z=T[b].c,dx=Z[0]-A[0],dy=Z[1]-A[1],d=Math.hypot(dx,dy)||1,ux=dx/d,uy=dy/d,rec=Math.min(Math.max(T[b].r*.55,30),d*.45),
        x1=Z[0]-ux*rec,y1=Z[1]-uy*rec,hw=wq*1.9,hl=wq*3;
      gr[q][0]+='M'+f0(A)+`L${(x1-ux*hl*.6).toFixed(0)} ${(y1-uy*hl*.6).toFixed(0)}`;
      gr[q][1]+=`M${x1.toFixed(0)} ${y1.toFixed(0)}L${(x1-ux*hl-uy*hw).toFixed(0)} ${(y1-uy*hl+ux*hw).toFixed(0)}L${(x1-ux*hl+uy*hw).toFixed(0)} ${(y1-uy*hl-ux*hw).toFixed(0)}Z`};
  /* 6 déc. (« 1 2 et 4 » : liens trop présents) : hors du mode Soutiens, on ne montre que la chaîne de la tuile visée
     (ce qui la soutient, ce qu'elle soutient, et la suite jusqu'à la cible) ; le mode Soutiens montre tout le réseau. */
  const montre=new Set();if(!actif&&S.sel>=0){for(const k in L)if(L[k]===S.sel){montre.add(+k);for(const k2 in L)if(L[k2]===+k)montre.add(+k2)}let x=S.sel;for(let m=0;m<4&&L[x]!=null;m++){montre.add(x);x=L[x]}}
  for(const k in L){const de=+k;if(!actif&&!montre.has(de))continue;const ty=T[de].info[1],ch=chemin(de,L[k],n),q0=!ch?'coupe':ty==='RES'?'res':ty==='ANT'?'ant':'don';
    if(!ch){const [l,p]=fleche(de,L[k],w);gr[q0][0]+=l;gr[q0][1]+=p;continue}
    // la route passe par le milieu des côtés communs, pas par le centre des tuiles traversées : les bâtiments restent dégagés
    const ids=[de,...ch],q=q0,wq=actif?(q0==='res'?w*.6:w):(q0==='res'?wf*.7:wf),K=ids.length-1,M=[];
    for(let m=0;m<K;m++)M.push(milieu(ids[m],ids[m+1]));
    trait(q,'c'+ids[0]+'>'+ids[1],T[de].c,M[0]);
    for(let m=1;m<K;m++)trait(q,ids[m-1]+'>'+ids[m]+'>'+ids[m+1],M[m-1],M[m]);
    pointe(q,ids[K-1]+'>'+ids[K]+'p',M[K-1],ids[K],wq)}
  /* 12 déc. soir (utilisateur : « c'est important de voir les Antres, et si elles ont déployé leurs bêtes vers une autre tuile, un
     ennemi ou vers un Donjon, on devrait le voir ; un peu comme une ligne de MOBA ») : chaque Antre et chaque Donjon du joueur montre
     en permanence sa route, en chevrons qui pointent vers la cible (bleu vers un Donjon, orange vers une tuile à prendre) ; un Antre
     sans ordre, ou dont la ligne est coupée, porte un point d'exclamation. */
  const voie={don:'',att:''},vuSeg=new Set();let alerte='',devel='',monter='',attente='';   // vuSeg : un tronçon partagé par plusieurs routes n'est dessiné qu'une fois
  if(!actif&&px<9){const pas=34*px,a=6*px;
    for(const t of T){if(S.own[t.i]!==n||t.mort)continue;const ty=t.info[1];
      if(ty==='CIT'&&!S.niv[t.i]){const x=t.c[0]+t.r*.5,y=t.c[1]-t.r*.5,r=Math.max(8*px,t.r*.11);for(const dy of [-.35,.25])monter+=`M${(x-r*.7).toFixed(0)} ${(y+r*(dy+.35)).toFixed(0)}L${x.toFixed(0)} ${(y+r*(dy-.35)).toFixed(0)}L${(x+r*.7).toFixed(0)} ${(y+r*(dy+.35)).toFixed(0)}`}
      if(ty!=='ANT'&&ty!=='DON')continue;const v=L[t.i],ch=v!=null?chemin(t.i,v,n):null;
      {const H=Math.max(150,t.r*1.05),x=t.c[0]+H*.36,y=t.c[1]+Math.max(t.r*.4,H*.34)-H*.78,r=Math.max(7*px,H*.11),
          chev=()=>{let d='';for(const dy of [-.35,.25])d+=`M${(x-r*.7).toFixed(0)} ${(y+r*(dy+.35)).toFixed(0)}L${x.toFixed(0)} ${(y+r*(dy-.35)).toFixed(0)}L${(x+r*.7).toFixed(0)} ${(y+r*(dy+.35)).toFixed(0)}`;return d},
          rond=(q)=>`M${(x-r*q).toFixed(0)} ${y.toFixed(0)}a${(r*q).toFixed(1)} ${(r*q).toFixed(1)} 0 1 0 ${(2*r*q).toFixed(1)} 0a${(r*q).toFixed(1)} ${(r*q).toFixed(1)} 0 1 0 ${(-2*r*q).toFixed(1)} 0Z`,
          bang=()=>rond(1)+`M${(x-r*.13).toFixed(1)} ${(y-r*.6).toFixed(1)}h${(r*.26).toFixed(1)}l${(-r*.06).toFixed(1)} ${(r*.75).toFixed(1)}h${(-r*.14).toFixed(1)}ZM${(x-r*.12).toFixed(1)} ${(y+r*.36).toFixed(1)}h${(r*.24).toFixed(1)}v${(r*.24).toFixed(1)}h${(-r*.24).toFixed(1)}Z`;
        if(ty==='ANT'){if(!ch){if(!S.niv[t.i])devel+=chev();else alerte+=bang()}}
        else{const e=etatDonjon(t.i,n).e;if(e==='sans')alerte+=bang();else if(e==='devel')devel+=chev();
          else if(e==='attente'){attente+=rond(1);for(const dx of [-.45,0,.45])attente+=`M${(x+r*(dx-.13)).toFixed(1)} ${y.toFixed(1)}a${(r*.13).toFixed(1)} ${(r*.13).toFixed(1)} 0 1 0 ${(r*.26).toFixed(1)} 0a${(r*.13).toFixed(1)} ${(r*.13).toFixed(1)} 0 1 0 ${(-r*.26).toFixed(1)} 0Z`}}
        if(!ch)continue}
      const ids=[t.i,...ch],P=[t.c];for(let m=0;m<ids.length-1;m++)P.push(milieu(ids[m],ids[m+1]),T[ids[m+1]].c);   // par le centre de chaque tuile : les routes qui se rejoignent partagent leurs tronçons
      const q=S.own[v]===n?'don':'att';let reste=Math.max(pas,t.r*.55),tot=0;for(let m=1;m<P.length;m++)tot+=Math.hypot(P[m][0]-P[m-1][0],P[m][1]-P[m-1][1]);
      const finA=tot-Math.max(T[v].r*.45,pas);let fait=0;
      for(let m=1;m<P.length;m++){const A=P[m-1],Z=P[m],dx=Z[0]-A[0],dy=Z[1]-A[1],d=Math.hypot(dx,dy)||1,ux=dx/d,uy=dy/d,ks=(A[0]|0)+','+(A[1]|0)+'>'+(Z[0]|0)+','+(Z[1]|0),neuf=!vuSeg.has(ks);vuSeg.add(ks);
        while(reste<=d&&fait+reste<=finA){const x=A[0]+ux*reste,y=A[1]+uy*reste;
          // Laisser les créneaux et les personnages lisibles au milieu des routes.
          const centre=T[ids[Math.floor(m/2)]];
          const degage=centre.info[1]!=='CIT'||Math.hypot(x-centre.c[0],y-centre.c[1])>centre.r*.72;
          if(neuf&&degage)voie[q]+=`M${(x-ux*a-uy*a).toFixed(0)} ${(y-uy*a+ux*a).toFixed(0)}L${x.toFixed(0)} ${y.toFixed(0)}L${(x-ux*a+uy*a).toFixed(0)} ${(y-uy*a-ux*a).toFixed(0)}`;reste+=pas}
        reste-=d;fait+=d}}}
  if(pareil('sout',JSON.stringify([gr,w,wf,actif,voie,alerte,devel,monter,attente]))&&G.sout.firstChild)return;G.sout.innerHTML='';
  if(voie.don||voie.att||alerte||devel||monter||attente){const gv=el('g',{class:'voies'},G.sout),sw=Math.max(2.6,3.1*px);
    for(const [q,c2] of [['don','#7fd0ff'],['att','#ffb066']])if(voie[q]){el('path',{d:voie[q],class:'voie fond','stroke-width':(sw*2.1).toFixed(1)},gv);el('path',{d:voie[q],class:'voie',stroke:c2,'stroke-width':sw.toFixed(1)},gv)}
    if(alerte)el('path',{d:alerte,class:'antre-alerte','stroke-width':Math.max(1,1.2*px).toFixed(1)},gv);
    if(attente)el('path',{d:attente,class:'don-attente','stroke-width':Math.max(1,1.2*px).toFixed(1)},gv);
    if(monter){el('path',{d:monter,class:'antre-devel fond','stroke-width':Math.max(4,5*px).toFixed(1)},gv);el('path',{d:monter,class:'antre-devel cit','stroke-width':Math.max(2.2,2.8*px).toFixed(1)},gv)}
    if(devel){el('path',{d:devel,class:'antre-devel fond','stroke-width':Math.max(4,5*px).toFixed(1)},gv);el('path',{d:devel,class:'antre-devel','stroke-width':Math.max(2.2,2.8*px).toFixed(1)},gv)}}
  const c=FAC[S.joueurs[n].k].col,col={res:'#bfe9ff',ant:'#ff8a4a',don:'#ffd76a',coupe:'#7d7368'},g=el('g',{class:'liens-soutien'+(S.mode==='soutiens'?' actif':'')},G.sout);
  for(const q of ['coupe','res','ant','don'])if(gr[q][0]){const wq=actif?(q==='res'?w*.6:w):(q==='res'?wf*.7:wf);el('path',{d:gr[q][0],class:'lien-sout fond',stroke:'#140a04','stroke-width':(wq+Math.max(2,px*.9)).toFixed(1)},g);el('path',{d:gr[q][0],class:'lien-sout '+q,stroke:col[q],'stroke-width':wq.toFixed(1)},g);el('path',{d:gr[q][1],class:'lien-pointe',fill:col[q]},g)}}
/* 6 déc. (« le moteur du lutrin n'est pas encore satisfaisant » : fluidité) : en milieu de partie, des centaines de bêtes
   coûtaient des milliers de nœuds, redessinés à chaque fin de tour (1 image par seconde sur Pixel). Toutes les bêtes sont
   maintenant dessinées en une dizaine de tracés : un par couche (ombre, corps d'étain, lumière, détails) et un socle par royaume. */
/* 6 déc. (utilisateur) : « un niveau de zoom pour bien gérer les tuiles : voir les Antres, puis les petits monstres en route vers
   un Donjon ; je veux que tout soit lisible, avec un feeling d'être un titan jouant avec un royaume ». La vue de gestion pose sur
   chaque tuile un petit bâtiment d'étain, lisible d'un coup d'œil (Antre = grotte, Donjon = tour, Ressource = cristaux,
   Assemblée = temple, Citadelle = château), comme des pièces de jeu posées par un géant. Tout est dessiné en quelques tracés. */
const BAT={
  ANT:{corps:'M-.46 0Q-.52-.34-.3-.5Q-.2-.74.02-.66Q.2-.8.32-.52Q.5-.36.46 0Z',sombre:'M-.17 0V-.2A.17 .2 0 0 1 .17-.2V0Z',
    vif:'M-.1-.2A.035 .035 0 1 0-.03-.2A.035 .035 0 1 0-.1-.2ZM.03-.2A.035 .035 0 1 0 .1-.2A.035 .035 0 1 0 .03-.2Z',fonce:'M.46 0Q.5-.36.32-.52Q.26-.66.16-.7Q.34-.4.28 0Z'},
  DON:{corps:'M-.2 0L-.17-.6H-.27V-.82H-.19V-.73H-.11V-.82H-.04V-.73H.04V-.82H.11V-.73H.19V-.82H.27V-.6H.17L.2 0Z',
    sombre:'M-.06 0V-.14A.06 .06 0 0 1 .06-.14V0ZM-.03-.38V-.48A.03 .03 0 0 1 .03-.48V-.38Z',vif:'',fonce:'M.2 0L.17-.6H.27V-.82H.19V-.73H.11V-.6L.1 0Z'},
  RES:{corps:'M-.34 0L-.4-.3L-.26-.52L-.12-.3L-.14 0ZM-.14 0L-.18-.5L0-.84L.18-.5L.14 0ZM.14 0L.12-.26L.27-.44L.4-.26L.36 0Z',sombre:'',
    vif:'M-.03-.7L-.1-.5L-.08-.2L-.02-.5Z',fonce:'M0-.84L.18-.5L.14 0H0ZM.27-.44L.4-.26L.36 0H.26ZM-.26-.52L-.12-.3L-.14 0H-.25Z'},
  MAR:{corps:'M-.44-.5L0-.8L.44-.5V-.4H-.44ZM-.34-.4H-.22V-.08H-.34ZM-.06-.4H.06V-.08H-.06ZM.22-.4H.34V-.08H.22ZM-.42-.08H.42V0H-.42Z',
    sombre:'M-.22-.4H-.06V-.08H-.22ZM.06-.4H.22V-.08H.06Z',vif:'',fonce:'M0-.8L.44-.5V-.4H0ZM.28-.4H.34V-.08H.28ZM0-.4H.06V-.08H0Z'},
  CIT:{corps:'M-.46 0V-.62H-.4V-.7H-.33V-.62H-.27V-.7H-.2V-.62H-.14V-.36H-.07V-.44H0V-.36H.07V-.44H.14V-.62H.2V-.7H.27V-.62H.33V-.7H.4V-.62H.46V0Z',
    sombre:'M-.09 0V-.17A.09 .09 0 0 1 .09-.17V0ZM-.32-.36V-.46H-.28V-.36ZM.28-.36V-.46H.32V-.36Z',vif:'',fonce:'M.14 0V-.62H.2V-.7H.27V-.62H.33V-.7H.4V-.62H.46V0Z'}};
// Deux tracés supplémentaires pour toutes les tuiles occupées, indépendamment du nombre de bâtiments.
const GARNITURE={
  CIT:['M-.47-.59L-.3-.87L-.13-.59ZM.13-.59L.3-.87L.47-.59ZM-.17-.33L0-.54L.17-.33ZM-.44-.04H-.13V0H-.44ZM.13-.04H.44V0H.13Z',
       'M-.47-.6H-.13V-.56H-.47ZM.13-.6H.47V-.56H.13ZM0-.48L.04-.4L0-.35L-.04-.4ZM-.37-.28H-.32V-.2H-.37ZM.32-.28H.37V-.2H.32Z'],
  DON:['M-.2-.56H.2V-.46H-.2ZM-.24-.09H.24V0H-.24Z','M-.25-.63H.25V-.59H-.25ZM-.2-.49H.2V-.46H-.2Z'],
  ANT:['M-.46 0L-.31-.42L0-.64L.32-.4L.46 0L.27 0L.2-.32L0-.45L-.2-.32L-.27 0Z','M0-.63L.07-.54L0-.47L-.07-.54ZM-.36-.07L-.31-.24L-.31-.07ZM.36-.07L.31-.24L.31-.07Z'],
  RES:['M0-.84L.18-.5L.14 0H0ZM-.26-.52L-.14-.29L-.16 0H-.26ZM.27-.44L.4-.26L.36 0H.27Z','M-.14-.49L0-.55L.14-.49L0-.44Z'],
  MAR:['M-.44-.5L0-.8L.44-.5Z','M-.46-.51H.46V-.45H-.46ZM0-.72L.05-.63L0-.57L-.05-.63Z']
};
const BAT_OK=new URLSearchParams(location.search).get('batiments')!=='0';
let tBat=0;const batSale=()=>{clearTimeout(tBat);tBat=setTimeout(majBatiments,60)};
function majBatiments(){if(!G.bat||!BAT_OK)return;if(!S.joueurs.length){G.bat.innerHTML='';DEJA.bat=null;return}
  if(pareil('bat',T.length+'|'+S.own.join(',')+'|'+T.map(t=>S.stock&&S.stock[t.i]||'').join(','))&&G.bat.firstChild)return;G.bat.innerHTML='';
  const D={corps:'',sombre:'',vif:'',fonce:'',ombre:'',toit:'',or:''},libre={corps:'',sombre:''},roy=S.joueurs.map(()=>''),drap=S.joueurs.map(()=>''),anneau={ANT:'',DON:''},g=G.bat;let perles='',braise='';
  for(const t of T){if(t.mort)continue;const B=BAT[t.info[1]]||BAT.RES,o=S.own[t.i],ty=t.info[1],vedette=ty==='ANT'||ty==='DON',H=vedette?Math.max(150,t.r*1.05):ty==='CIT'?t.r*.95:Math.max(50,t.r*.66),x=t.c[0],y=t.c[1]+Math.max(t.r*.4,H*.34);
    if(o>=0){
      const detail=GARNITURE[ty];
      if(detail){D.toit+=trans(detail[0],H,x,y);D.or+=trans(detail[1],H,x,y)}
      for(const k of ['corps','sombre','vif','fonce'])if(B[k])D[k]+=trans(B[k],H,x,y);D.ombre+=trans('M-.3 .04A.5 .14 0 1 0 .7 .04A.5 .14 0 1 0-.3 .04Z',H,x,y);
      roy[o]+=trans('M-.5 0A.5 .13 0 1 0 .5 0A.5 .13 0 1 0-.5 0Z',H,x,y);
      if(vedette)anneau[ty]+=trans('M-.62 .01A.62 .17 0 1 0 .62 .01A.62 .17 0 1 0-.62 .01Z',H,x,y);
      if(ty==='ANT')braise+=trans('M-.12 0V-.15A.12 .14 0 0 1 .12-.15V0Z',H,x,y);else if(ty==='DON')drap[o]+=trans('M-.012-.8V-1.04L.22-.96L.012-.89V-.8Z',H,x,y);
      // la réserve d'un Antre (points pour sa prochaine bête) ou d'un Donjon (armes) : des perles claires au pied du bâtiment
      if(ty==='ANT'||ty==='DON'){const nb=Math.min(5,S.stock&&S.stock[t.i]||0),r=H*.075;for(let k=0;k<nb;k++){const px_=x+(k-(nb-1)/2)*r*2.6,py=y+H*.2;
        perles+=`M${(px_-r).toFixed(0)} ${py.toFixed(0)}a${r.toFixed(1)} ${r.toFixed(1)} 0 1 0 ${(2*r).toFixed(1)} 0a${r.toFixed(1)} ${r.toFixed(1)} 0 1 0 ${(-2*r).toFixed(1)} 0Z`}}}
    else{libre.corps+=trans(B.corps,H,x,y);if(B.sombre)libre.sombre+=trans(B.sombre,H,x,y)}}
  if(libre.corps){el('path',{d:libre.corps,class:'bat-libre'},g);if(libre.sombre)el('path',{d:libre.sombre,class:'bat-libre-creux'},g)}
  if(D.ombre)el('path',{d:D.ombre,fill:'#000','fill-opacity':'.34'},g);
  if(anneau.ANT)el('path',{d:anneau.ANT,class:'bat-anneau ant'},g);if(anneau.DON)el('path',{d:anneau.DON,class:'bat-anneau don'},g);
  roy.forEach((d,n)=>{if(d)el('path',{d,fill:mix(FAC[S.joueurs[n].k].col,'#000000',.25),stroke:'#101315',class:'bat-socle'},g)});
  if(D.corps){el('path',{d:D.corps,class:'bat-corps'},g);el('path',{d:D.fonce,fill:'#000','fill-opacity':'.28'},g);
    if(D.sombre)el('path',{d:D.sombre,fill:'#1d2226'},g);if(D.vif)el('path',{d:D.vif,fill:'#fff6c8'},g)}
  if(D.toit)el('path',{d:D.toit,fill:'#324555',stroke:'#142531','stroke-width':2,'stroke-linejoin':'round'},g);
  if(D.or)el('path',{d:D.or,fill:'#ffe0a0'},g);
  if(braise)el('path',{d:braise,class:'bat-braise'},g);if(D.vif)el('path',{d:D.vif,fill:'#fff6c8'},g);
  drap.forEach((d,n)=>{if(d)el('path',{d,fill:FAC[S.joueurs[n].k].col,class:'bat-drap'},g)});
  if(perles)el('path',{d:perles,class:'bat-perle'},g);
  const tr=el('text',{class:'bat-reserve'},g);for(const t of T){const o=S.own[t.i],ty=t.info[1];if(t.mort||o<0||(ty!=='ANT'&&ty!=='DON'))continue;const H=Math.max(150,t.r*1.05),y=t.c[1]+Math.max(t.r*.4,H*.34),st=S.stock&&S.stock[t.i]||0;
    const ts=el('tspan',{x:t.c[0].toFixed(0),y:(y+H*.42).toFixed(0),'font-size':(H*.13).toFixed(1),'stroke-width':(H*.03).toFixed(1)},tr);ts.textContent=ty==='ANT'?`réserve ${st} sur ${COUT_BETE}`:`${st} arme${st>1?'s':''}`}}
const COMP=new Map();
function trans(d,k,x,y){let c=COMP.get(d);if(!c){c=[];const tk=d.match(/[A-Za-z]|-?\d*\.?\d+/g);let cur=null;for(const t of tk){if(/[A-Za-z]/.test(t)){cur=[t,[]];c.push(cur)}else cur[1].push(+t)}COMP.set(d,c)}
  let o='';for(const [cmd,a] of c){o+=cmd;
    if(cmd==='A'){for(let i=0;i<a.length;i+=7)o+=(a[i]*k).toFixed(1)+' '+(a[i+1]*k).toFixed(1)+' '+a[i+2]+' '+a[i+3]+' '+a[i+4]+' '+(a[i+5]*k+x).toFixed(0)+' '+(a[i+6]*k+y).toFixed(0)+' '}
    else if(cmd==='H'){for(const v of a)o+=(v*k+x).toFixed(0)+' '}else if(cmd==='V'){for(const v of a)o+=(v*k+y).toFixed(0)+' '}
    else for(let i=0;i<a.length;i+=2)o+=(a[i]*k+x).toFixed(0)+' '+(a[i+1]*k+y).toFixed(0)+' '}
  return o}
const BETE={ombre:'M-.2 .05A.55 .17 0 1 0 .9 .05A.55 .17 0 1 0-.2 .05Z',
  tranche:'M-.42 0V.07A.42 .12 0 0 0 .42 .07V0A.42 .12 0 0 1-.42 0Z',socle:'M-.42 0A.42 .12 0 1 0 .42 0A.42 .12 0 1 0-.42 0Z',
  corps:'M-.38-.02Q-.47-.4-.2-.58Q.08-.72.3-.5Q.45-.32.38-.02ZM-.17-.6Q-.32-.86-.14-.93Q-.18-.76-.07-.65ZM.13-.63Q.22-.9.37-.85Q.25-.77.24-.58Z',
  clair:'M-.36-.04Q-.45-.4-.2-.57Q-.08-.63.02-.63Q-.2-.5-.22-.04Z',fonce:'M.37-.04Q.44-.32.3-.49Q.24-.56.18-.59Q.3-.36.22-.04Z',
  sombre:'M-.14-.3Q0-.2.16-.3Q.02-.25-.14-.3Z',
  vif:'M-.13-.44A.04 .04 0 1 0-.05-.44A.04 .04 0 1 0-.13-.44ZM.06-.45A.04 .04 0 1 0 .14-.45A.04 .04 0 1 0 .06-.45Z'};
/* 12 déc. soir (utilisateur : « améliore le visuel des bêtes, et crée-nous pour l'instant 3 types de créatures »), puis le 13 déc.
   (« Donc créatures : phénix, ours polaire, crabe géant, Ents, ogre, fée, un polype volant », correspondance confirmée par « Oui ») :
   sept figurines peintes, une par faction, plus le Hobbit des zones neutres. Le type d'une bête est la faction de la zone de son Antre à sa naissance, gardé jusqu'à
   sa mort ; une zone sans faction (niveau 0) fait naître un Hobbit, neutre (13 déc., « Un Hobbit »), comme sous Unreal.
   Visuel seulement : aucune règle ne les distingue encore. Que l'Omnimessie bénisse ce bestiaire. */
const CREA={
  phenix:{nom:'Phénix',pl:'Phénix',col:'#f07a34',dos:'#ffb93f',extra:'#ffe27a',vifc:'#fff6c0',
    dos_:'M-.06-.5Q-.4-.98-.62-.62Q-.5-.6-.47-.47Q-.36-.5-.31-.37Q-.18-.42-.06-.34ZM.06-.5Q.4-.98.62-.62Q.5-.6.47-.47Q.36-.5.31-.37Q.18-.42.06-.34Z',
    corps:'M0-.12Q-.2-.2-.16-.46Q-.12-.6 0-.62Q.12-.6.16-.46Q.2-.2 0-.12ZM-.11 -.72A.11 .11 0 1 0 .11 -.72A.11 .11 0 1 0 -.11 -.72Z',
    clair:'M0-.12Q-.2-.2-.16-.46Q-.12-.6-.04-.62Q-.1-.4-.04-.13Z',fonce:'M0-.12Q.2-.2.16-.46Q.13-.56.08-.6Q.12-.4.05-.13Z',
    sombre:'M-.065 -.74A.02 .02 0 1 0 -.025 -.74A.02 .02 0 1 0 -.065 -.74ZM.025 -.74A.02 .02 0 1 0 .065 -.74A.02 .02 0 1 0 .025 -.74Z',
    extra:'M-.08-.17L-.22.02L-.07-.05L0 .06L.07-.05L.22.02L.08-.17ZM-.035-.82L0-1L.035-.82ZM-.03-.69L0-.61L.03-.69Z',vif:''},
  ours:{nom:'Ours polaire',pl:'Ours polaires',col:'#eef4f8',dos:'#cfdbe4',extra:'#cfdde8',vifc:'#fff',
    dos_:'',
    corps:'M-.4-.02Q-.5-.36-.3-.52Q0-.64.3-.52Q.5-.36.4-.02ZM-.24 -.8A.07 .07 0 1 0 -.1 -.8A.07 .07 0 1 0 -.24 -.8ZM.1 -.8A.07 .07 0 1 0 .24 -.8A.07 .07 0 1 0 .1 -.8ZM-.2 -.62A.2 .2 0 1 0 .2 -.62A.2 .2 0 1 0 -.2 -.62Z',
    clair:'M-.4-.02Q-.5-.36-.3-.52Q-.34-.3-.26-.02Z',fonce:'M.4-.02Q.5-.36.3-.52Q.36-.3.24-.02Z',
    sombre:'M-.104 -.66A.024 .024 0 1 0 -.056 -.66A.024 .024 0 1 0 -.104 -.66ZM.056 -.66A.024 .024 0 1 0 .104 -.66A.024 .024 0 1 0 .056 -.66ZM-.032 -.59A.032 .024 0 1 0 .032 -.59A.032 .024 0 1 0 -.032 -.59Z',
    extra:'M-.36 -.03A.1 .06 0 1 0 -.16 -.03A.1 .06 0 1 0 -.36 -.03ZM.16 -.03A.1 .06 0 1 0 .36 -.03A.1 .06 0 1 0 .16 -.03ZM-.09 -.56A.09 .07 0 1 0 .09 -.56A.09 .07 0 1 0 -.09 -.56Z',vif:''},
  crabe:{nom:'Crabe géant',pl:'Crabes géants',col:'#3d8fd0',dos:'#2a6a9e',extra:'#7cc4f0',vifc:'#fff',
    dos_:'M-.3-.2L-.56-.02L-.5 0L-.26-.13ZM.3-.2L.56-.02L.5 0L.26-.13ZM-.34-.28L-.62-.2L-.59-.13L-.32-.21ZM.34-.28L.62-.2L.59-.13L.32-.21Z',
    corps:'M-.36 -.25A.36 .2 0 1 0 .36 -.25A.36 .2 0 1 0 -.36 -.25ZM-.13-.42H-.07V-.58H-.13ZM.07-.42H.13V-.58H.07Z',
    clair:'M-.34-.3Q-.2-.46 0-.45Q-.2-.38-.26-.2Z',fonce:'M.34-.2Q.2-.06 0-.05Q.22-.1.3-.26Z',
    sombre:'M-.1-.18Q0-.12.1-.18Q0-.15-.1-.18Z',
    extra:'M-.3-.36L-.46-.6Q-.62-.66-.6-.86Q-.5-.8-.46-.7Q-.42-.84-.32-.86Q-.3-.68-.4-.58L-.24-.4ZM.3-.36L.46-.6Q.62-.66.6-.86Q.5-.8.46-.7Q.42-.84.32-.86Q.3-.68.4-.58L.24-.4Z',
    vif:'M-.145 -.6A.045 .045 0 1 0 -.055 -.6A.045 .045 0 1 0 -.145 -.6ZM.055 -.6A.045 .045 0 1 0 .145 -.6A.045 .045 0 1 0 .055 -.6Z'},
  ent:{nom:'Ent',pl:'Ents',col:'#8a623c',dos:'#4f9a38',extra:'#8fd45a',vifc:'#e6ff9a',
    dos_:'M-.35 -.72A.2 .2 0 1 0 .05 -.72A.2 .2 0 1 0 -.35 -.72ZM-.05 -.72A.2 .2 0 1 0 .35 -.72A.2 .2 0 1 0 -.05 -.72ZM-.2 -.86A.2 .15 0 1 0 .2 -.86A.2 .15 0 1 0 -.2 -.86Z',
    corps:'M-.24-.02L-.14-.2L-.16-.62H.16L.14-.2L.24-.02H.08L0-.12L-.08-.02ZM-.16-.5L-.44-.62L-.47-.55L-.16-.38ZM.16-.5L.44-.62L.47-.55L.16-.38Z',
    clair:'M-.16-.62H-.07L-.06-.2L-.14-.2Z',fonce:'M.16-.62H.1L.08-.2L.14-.2Z',
    sombre:'M-.06-.3H.06V-.26H-.06ZM-.115 -.46A.045 .045 0 1 0 -.025 -.46A.045 .045 0 1 0 -.115 -.46ZM.025 -.46A.045 .045 0 1 0 .115 -.46A.045 .045 0 1 0 .025 -.46Z',
    extra:'M-.555 -.63A.085 .085 0 1 0 -.385 -.63A.085 .085 0 1 0 -.555 -.63ZM.385 -.63A.085 .085 0 1 0 .555 -.63A.085 .085 0 1 0 .385 -.63Z',vif:'M-.092 -.46A.022 .022 0 1 0 -.048 -.46A.022 .022 0 1 0 -.092 -.46ZM.048 -.46A.022 .022 0 1 0 .092 -.46A.022 .022 0 1 0 .048 -.46Z'},
  ogre:{nom:'Ogre',pl:'Ogres',col:'#c79a68',dos:'#6b4a30',extra:'#f1ead2',vifc:'#fff',
    dos_:'M.38-.9Q.5-1 .56-.86L.48-.04H.42Z',
    corps:'M-.37-.02Q-.47-.34-.3-.5Q-.1-.6.12-.57Q.38-.52.4-.3Q.42-.14.36-.02ZM-.275 -.67A.055 .055 0 1 0 -.165 -.67A.055 .055 0 1 0 -.275 -.67ZM.165 -.67A.055 .055 0 1 0 .275 -.67A.055 .055 0 1 0 .165 -.67ZM-.21 -.66A.21 .18 0 1 0 .21 -.66A.21 .18 0 1 0 -.21 -.66Z',
    clair:'M-.37-.02Q-.47-.34-.3-.5Q-.2-.56-.12-.57Q-.26-.4-.24-.02Z',fonce:'M.36-.02Q.42-.14.4-.3Q.38-.46.26-.53Q.32-.3.24-.02Z',
    sombre:'M-.14-.72H-.03V-.68H-.14ZM.03-.72H.14V-.68H.03ZM-.38-.24H.4V-.17H-.38Z',
    extra:'M-.13-.54L-.1-.68L-.06-.54ZM.06-.54L.1-.68L.13-.54ZM-.05-.245H.05V-.165H-.05Z',vif:''},
  fee:{nom:'Fée',pl:'Fées',f:1,col:'#f1d6ff',dos:'#9fe8ff',extra:'#ffe98a',vifc:'#fffbd0',
    dos_:'M-.04-.52Q-.52-1-.56-.5Q-.44-.28-.04-.44ZM.04-.52Q.52-1 .56-.5Q.44-.28.04-.44ZM-.04-.42Q-.42-.36-.36-.12Q-.16-.16-.04-.36ZM.04-.42Q.42-.36.36-.12Q.16-.16.04-.36Z',
    corps:'M-.21-.06L-.05-.6H.05L.21-.06ZM-.14-.73A.14 .14 0 1 0 .14-.73A.14 .14 0 1 0-.14-.73Z',
    clair:'M-.21-.06L-.05-.6H0L-.1-.06Z',fonce:'M.21-.06L.05-.6H.03L.11-.06Z',
    sombre:'M-.14-.75A.14 .14 0 0 1 .14-.75Q0-.82-.14-.75ZM-.07-.72A.022 .022 0 1 0-.03-.72A.022 .022 0 1 0-.07-.72ZM.03-.72A.022 .022 0 1 0 .07-.72A.022 .022 0 1 0 .03-.72Z',
    extra:'M.24-.5L.4-.82L.43-.8L.27-.48Z',vif:'M.36-.84A.06 .06 0 1 0 .48-.84A.06 .06 0 1 0 .36-.84Z'},
  polype:{nom:'Polype volant',pl:'Polypes volants',col:'#8a56ad',dos:'#4f2d6b',extra:'#c9a3e8',vifc:'#ffe98a',
    dos_:'M-.26-.42Q-.36-.2-.22-.04Q-.24-.2-.16-.4ZM-.09-.38Q-.15-.16-.04 .02Q-.04-.18 0-.38ZM.07-.38Q.03-.18.12 0Q.14-.2.16-.38ZM.2-.4Q.3-.24.3-.06Q.38-.26.28-.42Z',
    corps:'M-.34-.42Q-.4-.9 0-.92Q.4-.9.34-.42Q.2-.34 0-.36Q-.2-.34-.34-.42Z',
    clair:'M-.34-.42Q-.4-.9 0-.92Q-.22-.8-.2-.4Z',fonce:'M.34-.42Q.4-.8.2-.88Q.3-.64.22-.4Z',
    sombre:'M-.12 -.62A.12 .09 0 1 0 .12 -.62A.12 .09 0 1 0 -.12 -.62Z',
    extra:'M-.22 -.78A.04 .04 0 1 0 -.14 -.78A.04 .04 0 1 0 -.22 -.78ZM.175 -.52A.035 .035 0 1 0 .245 -.52A.035 .035 0 1 0 .175 -.52Z',vif:'M-.055 -.62A.055 .055 0 1 0 .055 -.62A.055 .055 0 1 0 -.055 -.62Z'}};
CREA.hobbit={nom:'Hobbit',pl:'Hobbits',col:'#6f9a4a',dos:'#6b4a30',extra:'#f0c9a0',vifc:'#fff',
  dos_:'M.27-.72H.32V-.02H.27Z',
  corps:'M-.2-.04L-.14-.4Q0-.48.14-.4L.2-.04Z',
  clair:'M-.2-.04L-.14-.4Q-.08-.43-.04-.44L-.08-.04Z',fonce:'M.2-.04L.14-.4L.1-.42L.1-.04Z',
  sombre:'M-.14-.53A.14 .14 0 0 1 .14-.53Q.07-.6 0-.57Q-.07-.6-.14-.53ZM-.068 -.5A.018 .018 0 1 0 -.032 -.5A.018 .018 0 1 0 -.068 -.5ZM.032 -.5A.018 .018 0 1 0 .068 -.5A.018 .018 0 1 0 .032 -.5Z',
  extra:'M-.21 -.02A.1 .045 0 1 0 -.01 -.02A.1 .045 0 1 0 -.21 -.02ZM.01 -.02A.1 .045 0 1 0 .21 -.02A.1 .045 0 1 0 .01 -.02ZM-.13 -.52A.13 .13 0 1 0 .13 -.52A.13 .13 0 1 0 -.13 -.52Z',vif:''};
const CREA_FAC={Feu:'phenix',Glace:'ours',Eau:'crabe',Sève:'ent',Pierre:'ogre',Vent:'fee',Ombre:'polype'};
const typeBete=i=>CREA_FAC[facZone(T[i])]||'hobbit';
/* vue de gestion : de petits monstres, posés du côté de la tuile où ils vont (on voit leur route), trois au plus par groupe
   avec leur nombre au-delà ; à la fin d'un tour ils marchent, en sautillant, de leur ancienne place à la nouvelle. */
const placeBete=new Map();let animBetes=0;let animFin=0;const animEnCours=()=>performance.now()<animFin;
/* 12 déc. (utilisateur : « 1 », la vue rapprochée montre le détail de la tuile : ses créatures une à une, sa réserve, ses liens) :
   de près, jusqu'à huit bêtes par groupe sont posées en rangs, la plus forte devant, chacune avec sa force (pastille dorée = armée). */
function placerBetes(){const px=(rendu.w||cam.w)/pxW,gr=new Map(),out=[],nbs=[],fo=[];
  for(const b of S.betes){const nx=b.ch&&b.ch.length?b.ch[0]:-1,k=b.pos+'|'+nx+'|'+b.n;let q=gr.get(k);if(!q){q={b,nx,L:[]};gr.set(k,q)}q.L.push(b)}
  for(const {b,nx,L} of gr.values()){const t=T[b.pos],H=Math.max(13*px,Math.min(56,Math.max(40,t.r*.3)))*(pres?1.3:1);let x=t.c[0],y=t.c[1]-t.r*.08,ux=1,uy=0;
    if(nx>=0){const z=T[nx],dx=z.c[0]-t.c[0],dy=z.c[1]-t.c[1],d=Math.hypot(dx,dy)||1;ux=dx/d;uy=dy/d;x+=ux*t.r*.78;y+=uy*t.r*.78}else{x-=t.r*.45;y+=t.r*.3}
    if(pres){L.sort((a,c)=>c.force-a.force);const n=Math.min(8,L.length),col=Math.min(4,n);
      L.forEach((bb,k)=>{const kk=Math.min(k,n-1),c=kk%4-(col-1)/2,rg=Math.floor(kk/4),bx=x-uy*c*H*.74-ux*rg*H*.8,by=y+ux*c*H*.74-uy*rg*H*.8+H*.45;
        out.push({id:bb.id,n:bb.n,ty:bb.type||(bb.type=typeBete(bb.pos)),x:bx,y:by,H,vu:k<n,k:Math.min(k,3),t:bb.pos});if(k<n)fo.push([bx+H*.3,by-H*.86,H*.25,forceDe(bb),bb.arme])});
      if(L.length>8)nbs.push([x-uy*H*2-ux*H*.4,y+ux*H*2-uy*H*.4,H*.42,L.length,b.n]);continue}
    const n=Math.min(3,L.length);L.forEach((bb,k)=>{const r=Math.min(k,n-1)-(n-1)/2;out.push({id:bb.id,n:bb.n,ty:bb.type||(bb.type=typeBete(bb.pos)),x:x-uy*r*H*.62+ux*(k%2)*H*.2,y:y+ux*r*H*.62+H*.45,H,vu:k<n,k:Math.min(k,2),t:bb.pos})});
    if(L.length>3)nbs.push([x+H*.75,y-H*.45,H*.42,L.length,b.n])}
  return{out,nbs,fo}}
function dessinerBetes(L,nbs,p,fo){const g=G.betes;g.innerHTML='';if(!L.length)return;
  const D={ombre:''},CR={},roy=S.joueurs.map(()=>({tranche:'',socle:''})),px=(rendu.w||cam.w)/pxW,
    f=1+2*MARGE,hw=rendu.w*f/2,hh=hw*pxH/pxW;
  /* 13 déc. (utilisateur : « 1 », les bêtes marchent vraiment le long des chevrons, en file, avec un peu de poussière) : une bête qui
     change de tuile passe par le centre de sa nouvelle tuile, comme sa route ; les suivantes du groupe partent un peu après la
     première ; chacune laisse deux bouffées de poussière derrière elle. */
  let pous='';
  for(const q of L){if(!q.vu)continue;const a=placeBete.get(q.id),bouge=a&&p<1&&(a[0]!==q.x||a[1]!==q.y),pk=bouge?Math.max(0,Math.min(1,p*1.3-q.k*.1)):1;
    let x=q.x,y0=q.y;
    if(bouge){const c=a[2]!==q.t?T[q.t].c:null,
        ou=u=>{if(!c)return[a[0]+(q.x-a[0])*u,a[1]+(q.y-a[1])*u];const cy=c[1]+q.H*.45,d1=Math.hypot(c[0]-a[0],cy-a[1]),d2=Math.hypot(q.x-c[0],q.y-cy),m=d1/((d1+d2)||1);
          if(u<m){const v=u/(m||1);return[a[0]+(c[0]-a[0])*v,a[1]+(cy-a[1])*v]}const v=(u-m)/((1-m)||1);return[c[0]+(q.x-c[0])*v,cy+(q.y-cy)*v]};
      [x,y0]=ou(pk);
      if(pk>.06&&pk<.97)for(const [du,rr] of [[.05,.13],[.11,.09]]){const [ax,ay]=ou(Math.max(0,pk-du)),r=q.H*rr;pous+=`M${(ax-r).toFixed(0)} ${ay.toFixed(0)}a${r.toFixed(1)} ${(r*.6).toFixed(1)} 0 1 0 ${(2*r).toFixed(1)} 0a${r.toFixed(1)} ${(r*.6).toFixed(1)} 0 1 0 ${(-2*r).toFixed(1)} 0Z`}}
    if(rendu.w&&(Math.abs(x-rendu.cx)>hw+q.H||Math.abs(y0-rendu.cy)>hh+q.H))continue;
    const y=y0-(bouge&&pk>0&&pk<1?Math.abs(Math.sin(pk*Math.PI*4))*q.H*.2:0);
    D.ombre+=trans(BETE.ombre,q.H,x,y0);const C=CREA[q.ty]||CREA.polype,A=CR[q.ty]||(CR[q.ty]=p<1?{dos_:'',corps:'',extra:''}:{dos_:'',corps:'',clair:'',fonce:'',sombre:'',extra:'',vif:''});for(const k in A)if(C[k])A[k]+=trans(C[k],q.H*1.12,x,y);   // en marche : silhouettes seules, le détail revient à l'arrêt
    roy[q.n].tranche+=trans(BETE.tranche,q.H,x,y);roy[q.n].socle+=trans(BETE.socle,q.H,x,y)}
  const sw=Math.max(1,1.1*px).toFixed(1);
  if(pous)el('path',{d:pous,fill:'#e9d6b0','fill-opacity':'.42'},g);
  el('path',{d:D.ombre,fill:'#000','fill-opacity':'.38'},g);
  roy.forEach((R,n)=>{if(!R.socle)return;const c=FAC[S.joueurs[n].k].col;el('path',{d:R.tranche,fill:c,stroke:'#101315','stroke-width':sw},g);el('path',{d:R.socle,fill:'#5d656b',stroke:c,'stroke-width':(sw*1.6).toFixed(1)},g)});
  for(const ty in CR){const A=CR[ty],C=CREA[ty];
    if(A.dos_)el('path',{d:A.dos_,fill:C.dos,stroke:'#101315','stroke-width':sw,'stroke-linejoin':'round','fill-opacity':ty==='fee'?'.82':'1'},g);
    el('path',{d:A.corps,fill:C.col,stroke:'#101315','stroke-width':sw,'stroke-linejoin':'round'},g);
    if(A.clair)el('path',{d:A.clair,fill:'#fff','fill-opacity':'.34'},g);if(A.fonce)el('path',{d:A.fonce,fill:'#000','fill-opacity':'.26'},g);
    if(A.extra)el('path',{d:A.extra,fill:C.extra,stroke:'#101315','stroke-width':(sw*.7).toFixed(1),'stroke-linejoin':'round'},g);
    if(A.sombre)el('path',{d:A.sombre,fill:'#1b1f22'},g);if(A.vif)el('path',{d:A.vif,fill:C.vifc},g)}
  if(p>=1&&nbs.length){const cs=S.joueurs.map(()=>'');for(const [x,y,r,nb,n] of nbs)cs[n]+=`M${(x-r).toFixed(0)} ${y.toFixed(0)}a${r.toFixed(1)} ${r.toFixed(1)} 0 1 0 ${(2*r).toFixed(1)} 0a${r.toFixed(1)} ${r.toFixed(1)} 0 1 0 ${(-2*r).toFixed(1)} 0Z`;
    cs.forEach((d,n)=>{if(d)el('path',{d,fill:FAC[S.joueurs[n].k].col,class:'bete-nb'},g)});
    const tx=el('text',{class:'bete-nb-txt'},g);for(const [x,y,r,nb] of nbs){const ts=el('tspan',{x:x.toFixed(0),y:(y+r*.38).toFixed(0),'font-size':(r*1.15).toFixed(1)},tx);ts.textContent=nb}}
  if(p>=1&&fo&&fo.length){let da='',dn='';const vus=[];for(const q of fo){const [x,y,r]=q;if(rendu.w&&(Math.abs(x-rendu.cx)>hw||Math.abs(y-rendu.cy)>hh))continue;vus.push(q);
      const d=`M${(x-r).toFixed(0)} ${y.toFixed(0)}a${r.toFixed(1)} ${r.toFixed(1)} 0 1 0 ${(2*r).toFixed(1)} 0a${r.toFixed(1)} ${r.toFixed(1)} 0 1 0 ${(-2*r).toFixed(1)} 0Z`;if(q[4])da+=d;else dn+=d}
    if(dn)el('path',{d:dn,class:'bete-force'},g);if(da)el('path',{d:da,class:'bete-force arme'},g);
    const tx=el('text',{class:'bete-force-txt'},g);for(const [x,y,r,f] of vus){const ts=el('tspan',{x:x.toFixed(0),y:(y+r*.4).toFixed(0),'font-size':(r*1.25).toFixed(1)},tx);ts.textContent=f}}}
function majBetes(anim){if(!G.betes)return;cancelAnimationFrame(animBetes);if(!S.betes||!S.betes.length||loin){G.betes.innerHTML='';placeBete.clear();return}
  const {out,nbs,fo}=placerBetes(),fin=()=>{placeBete.clear();for(const q of out)placeBete.set(q.id,[q.x,q.y,q.t])};
  if(anim!==true||!placeBete.size){dessinerBetes(out,nbs,1,fo);fin();return}
  const t0=performance.now(),D=780;animFin=t0+D+30;const pas=()=>{const p=Math.min(1,(performance.now()-t0)/D);dessinerBetes(out,nbs,p,fo);if(p<1)animBetes=requestAnimationFrame(pas);else fin()};pas()}
const L_FIG=()=>window.LUTRIN&&window.LUTRIN.poserFig;
/* ---------- menu et fin ---------- */
const voile=document.getElementById('voile');
function alerte(m){voile.innerHTML=`<div class="carton"><h1>Oups</h1><p>${m}</p></div>`;voile.classList.remove('cache')}
function menu(){if(svg.classList.contains('territoires'))basculerCarte(false);S.fini=true;voile.classList.remove('fin');
  const choix=(cle,val,lab,act)=>`<button class="btn${act?' choisi':''}" data-${cle}="${val}">${lab}</button>`;
  voile.innerHTML=`<div class="carton"><h1>Le lutrin</h1><p>Chaque faction part de sa fleur. À tour de rôle, vos Antres font naître des bêtes, vos Donjons les arment et les envoient prendre une tuile qui touche votre royaume. Tracez vos liens de soutien en mode Soutiens. À la fin, la plus grande mosaïque gagne.</p>
  <h2>La rosace</h2><div class="rangee large">${ROSACES.map(r=>choix('r',r[0],r[1],r[0]===S.rosace)).join('')}</div>
  <h2>Votre faction</h2><div class="medaillons">${ROUE.map(k=>`<button class="medaillon${k===S.choixFac?' choisi':''}" data-f="${k}" style="--c:${FAC[k].col}">${habitat(k)}<b>${FAC[k].nom}</b><i class="cit-dep">Citadelle : ${nomCourt(citDepart(k))}</i><small>${FAC[k].dev}</small></button>`).join('')}</div>
  <details id="peuple" style="max-width:46rem;margin:.45em auto;text-align:left;line-height:1.4">
    <summary style="cursor:pointer;color:#f0ce88"></summary><div style="max-height:32vh;overflow:auto;touch-action:pan-y;padding:.4rem"></div>
  </details>
  <div class="deux"><div><h2>Rivales</h2><div class="rangee">${[1,2,3,4].map(n=>choix('n',n,n,n===S.nbRivaux)).join('')}</div></div>
  <div><h2>Durée</h2><div class="rangee">${[[10,'10 tours'],[20,'20'],[0,'Sans fin']].map(d=>choix('d',d[0],d[1],d[0]===S.duree)).join('')}</div></div></div>
  <div class="modes"><button class="btn principal" id="b-go"><span class="tch">A</span>Commencer</button><button id="b-conquete" class="btn">Conquête Girih · 10 tours</button></div>
  <div class="aide">Pincez pour zoomer, glissez pour vous déplacer. Sélectionnez une tuile pour consulter les ordres. Reliez un Antre à un Donjon, puis le Donjon à une cible.</div></div>`;
  voile.classList.remove('cache');
  const groupe=(sel,f)=>voile.querySelectorAll(sel).forEach(b=>b.onclick=()=>{audio();f(b);voile.querySelectorAll(sel).forEach(x=>x.classList.toggle('choisi',x===b));son('tic')});
  const peuple=()=>{
    const p=FAC[S.choixFac],cadre=voile.querySelector('#peuple')
    for(const b of voile.querySelectorAll('[data-f]'))b.setAttribute('aria-pressed',String(b.dataset.f===S.choixFac))
    cadre.querySelector('summary').textContent=p.terre+' · Lire la chronique'
    const corps=cadre.querySelector('div')
    corps.replaceChildren()
    for(const [titre,texte] of [['Chronique',p.recit],['Conflit actuel',p.choix],['Architecture',p.batiment]]){
      const rubrique=document.createElement('strong')
      rubrique.textContent=titre
      corps.append(rubrique)
      const paragraphe=document.createElement('p')
      paragraphe.textContent=texte
      corps.append(paragraphe)
    }
    corps.scrollTop=0
  }
  peuple()
  groupe('[data-f]',b=>{S.choixFac=b.dataset.f;peuple();audio();son('prise',ROUE.indexOf(S.choixFac))});/* touche du 13 déc. : chaque faction sonne sa note quand on la choisit */groupe('[data-n]',b=>S.nbRivaux=+b.dataset.n);groupe('[data-d]',b=>S.duree=+b.dataset.d);groupe('[data-r]',b=>S.rosace=b.dataset.r);
  voile.querySelector('#b-go').onclick=()=>{audio();commencer()};
  voile.querySelector('#b-conquete').onclick=()=>location.href='conquete.html';
  focusMenu(voile.querySelector('#b-go'))}
function commencer(){const id=choisirMondeId();if(!id){alerte('Aucun monde dans la banque.');return}
  voile.innerHTML='<div class="carton"><h1>…</h1><p>Le maître verrier assemble la rosace.</p></div>';
  chargerMonde(id,()=>{S.monde=id;preparer();
    const disponibles=facFleurs();
    if(!disponibles.includes(S.choixFac)){
      menu();
      const info=voile.querySelector('.aide');
      info.style.display='block';info.setAttribute('role','alert');
      info.textContent='Faction absente. Choisissez '+disponibles.map(k=>FAC[k].nom).join(', ')+' ou changez de rosace.';
      info.scrollIntoView({block:'nearest'});
      return;
    }
    oublier();
    // Mécanicus : que l'Omnimessie range chaque faction dans sa fleur.
    const P=tirerFleurs();S.perm=P.perm;placerFleurs(P.perm);
    const libres=ROUE.filter(k=>k!==S.choixFac&&!P.facs.includes(k)).sort(()=>Math.random()-.5),facs=P.facs.slice(1).concat(libres);
    S.joueurs=[{k:S.choixFac,ia:false}].concat(facs.filter(k=>k!==S.choixFac).slice(0,S.nbRivaux).map(k=>({k,ia:true})));
    S.own=T.map(t=>t.mort?-2:(t.roy!==undefined&&t.roy<S.joueurs.length?t.roy:-1));
    // 28 nov. (« pour le test, toutes les zones sont niveau 3, + ou − au hasard »)
    S.niv=T.map(tirerNiv);T.forEach(t=>{if(t.roy!==undefined&&t.info[1]==='CIT')S.niv[t.i]=0});CMD=null;initBetes();S.mode=null;
    S.tour=0;S.tourNum=1;S.fini=false;S.bilan=null;
    // la tuile visée au départ : une tuile libre au bord de votre fleur
    const bord=T.filter(t=>S.own[t.i]===-1&&t.v.some(v=>S.own[v]===0));S.sel=bord.length?bord[0].i:-1;
    dessiner();taille();vueTout(false);voile.classList.add('cache');sauver();
    setTimeout(()=>{if(S.iciVrai)vueIci(true);else vueFleur(0,true)},450);setTimeout(eveilFleur,1300)})}
function fin(){
  const cl=S.joueurs.map((p,n)=>({p,n,c:compte(n),g:plusGrand(n)})).sort((a,b)=>b.g-a.g||b.c-a.c);
  const gagne=cl[0].n===0,nm=FAC[cl[0].p.k].nom;
  const premiers=cl.filter(x=>x.g===cl[0].g&&x.c===cl[0].c);
  const egalite=premiers.length>1;
  voile.innerHTML=`<div class="carton"><h1>${egalite?'Égalité':gagne?'Victoire':'Partie finie'}</h1><p>${egalite?premiers.map(x=>FAC[x.p.k].nom).join(' et ')+' terminent à égalité.':gagne?'Votre mosaïque est la plus grande.':nm+(nm.startsWith('Les ')?' tiennent':' tient')+' la plus grande mosaïque.'}</p>
  <ol class="classement">${cl.map(x=>`<li style="--c:${FAC[x.p.k].col}">${sigleSVG(x.p.k)}<span>${x.n===0?'Vous · ':''}${FAC[x.p.k].nom}</span><small>${x.c} tuiles</small>&nbsp;<em>${x.g}</em></li>`).join('')}</ol>
  <div class="aide">Le plus grand territoire relié gagne. Le nombre total de tuiles départage les groupes de même taille.</div>
  <button class="btn principal" id="b-encore"><span class="tch">A</span>Rejouer</button></div>`;
  voile.classList.add('fin');voile.classList.remove('cache');voile.querySelector('#b-encore').onclick=()=>{audio();menu()};
  vueTout(true);focusMenu(voile.querySelector('#b-encore'));son('fin')}
function plusGrand(n){const vu=new Set();let best=0;
  T.forEach(t=>{if(S.own[t.i]!==n||vu.has(t.i))return;let c=0;const st=[t.i];vu.add(t.i);
    while(st.length){const i=st.pop();c++;for(const v of T[i].v)if(S.own[v]===n&&!vu.has(v)){vu.add(v);st.push(v)}}best=Math.max(best,c)});return best}

/* ---------- boutons de zoom ---------- */
function boutonsZoom(){const z=document.createElement('div');z.id='zoom';
  z.innerHTML=`<button class="rond" id="z-plus" aria-label="Zoomer">+</button><div id="zoom-niveau"><i></i></div><button class="rond" id="z-moins" aria-label="Dézoomer">−</button><button class="rond" id="z-vue" aria-label="Vue">◎</button>`;
  const terres=document.createElement('div');terres.id='terres';
  terres.innerHTML='<button id="z-terres" aria-pressed="false" title="Territoires (T ou RB)">Territoires</button><button id="z-bilan" hidden>Bilan</button><span id="legende-terres" hidden>▬ Bord libre　<strong>┅ Front rival</strong></span>';
  terres.querySelector('button').onclick=basculerCarte;terres.querySelector('#z-bilan').onclick=afficherBilan;
  document.getElementById('scene').append(z,terres);
  z.querySelector('#z-plus').onclick=()=>zoomEn(.55,null,null,true);z.querySelector('#z-moins').onclick=()=>zoomEn(1.8,null,null,true);
  z.querySelector('#z-vue').onclick=()=>{if(cam.w>wMax()*.8)vueFleur(0,true);else vueTout(true)}}

/* ---------- son : petit carillon de verre ---------- */
let AC=null;
function audio(){if(!AC){try{AC=new (window.AudioContext||window.webkitAudioContext)()}catch(e){}}if(AC&&AC.state==='suspended')AC.resume()}
const GAMME=[0,2,4,7,9,12,14];
/* 13 déc. (utilisateur : « 2 », un cri court par créature à l'arrivée au Donjon et à la prise d'une tuile) : chaque créature a sa
   voix, faite de notes qui glissent. Un seul cri à la fois (pas plus d'un tous les 350 ms), et seulement pour les bêtes du joueur. */
function glisse(f0,f1,t0,dur,vol,type){const o=AC.createOscillator(),g=AC.createGain();o.type=type||'sine';o.frequency.setValueAtTime(f0,t0);o.frequency.exponentialRampToValueAtTime(Math.max(20,f1),t0+dur);
  g.gain.setValueAtTime(0,t0);g.gain.linearRampToValueAtTime(vol,t0+Math.min(.03,dur*.3));g.gain.exponentialRampToValueAtTime(.0001,t0+dur);o.connect(g);g.connect(AC.destination);o.start(t0);o.stop(t0+dur+.05)}
let criT=0;
function cri(ty,apres){if(!S.son||!AC)return;const m=performance.now();if(m-criT<350)return;criT=m;const t=AC.currentTime+(apres||0);
  if(ty==='phenix'){glisse(1300,2300,t,.16,.05,'sawtooth');glisse(2300,900,t+.15,.28,.045,'sawtooth')}          // cri d'oiseau qui monte puis retombe
  else if(ty==='ours'){glisse(120,70,t,.5,.11,'sawtooth');glisse(180,95,t+.04,.42,.05,'square')}                 // grondement grave
  else if(ty==='crabe'){for(let k=0;k<3;k++)glisse(950-k*60,700,t+k*.075,.04,.05,'square')}                      // trois claquements de pinces
  else if(ty==='ent'){glisse(170,95,t,.6,.09,'triangle');glisse(340,180,t+.1,.4,.025,'square')}                  // bois qui craque
  else if(ty==='ogre'){glisse(170,85,t,.26,.11,'sawtooth');glisse(130,75,t+.2,.2,.08,'sawtooth')}                // grognement en deux temps
  else if(ty==='fee'){[2100,2800,3500].forEach((f,k)=>glisse(f,f*1.12,t+k*.06,.14,.035,'sine'))}                 // trois grelots
  else if(ty==='polype'){glisse(280,620,t,.25,.06,'sine');glisse(640,230,t+.24,.35,.06,'sine');glisse(287,633,t,.25,.03,'triangle')}  // plainte ondulante
  else{glisse(520,740,t,.1,.06,'triangle');glisse(740,620,t+.1,.08,.04,'triangle')}}                             // Hobbit : un petit « hé ! »
function note(f,t0,dur,vol,type){const o=AC.createOscillator(),g=AC.createGain();o.type=type||'sine';o.frequency.value=f;
  g.gain.setValueAtTime(0,t0);g.gain.linearRampToValueAtTime(vol,t0+.01);g.gain.exponentialRampToValueAtTime(.0001,t0+dur);o.connect(g).connect(AC.destination);o.start(t0);o.stop(t0+dur+.05)}
function son(q,n){if(!S.son||!AC)return;const t=AC.currentTime;
  if(q==='tic')note(1760,t,.08,.025,'triangle');
  /* 12 déc. soir (utilisateur : « ajouter à chaque mise à jour une amélioration graphique, comme un reflet, un bruit de clic ») :
     un clic de bois pour les boutons, deux notes qui montent quand un ordre est donné, une note sourde quand il est refusé. */
  else if(q==='clic'){note(190,t,.05,.07,'square');note(760,t,.03,.02,'triangle')}
  else if(q==='pose'){note(660,t,.16,.06,'triangle');note(990,t+.07,.22,.05,'triangle')}
  else if(q==='refus')note(140,t,.14,.07,'sawtooth');
  else if(q==='arme'){note(1320,t,.25,.05,'triangle');note(1980,t+.03,.3,.035);note(2640,t+.05,.2,.02)}
  else if(q==='prise'){const b=330*Math.pow(2,GAMME[(n||0)%GAMME.length]/12),v=S.joueurs[n]&&S.joueurs[n].ia?.045:.09;
    note(b*2,t,1.2,v);note(b*3,t+.06,1,v*.6);note(b*4.02,t+.12,.8,v*.35)}
  else if(q==='aller'){[0,7,12,19,24].forEach((s,k)=>note(523*Math.pow(2,s/12),t+k*.07,1.1,.06))}
  /* 13 déc. (touche de la mise à jour « une fleur par faction ») : trois cloches graves quand votre royaume s'éveille. */
  else if(q==='eveil'){[0,7,12].forEach((s,k)=>{note(196*Math.pow(2,s/12),t+k*.22,2.2,.07,'sine');note(392*Math.pow(2,s/12)*1.005,t+k*.22+.01,1.6,.025,'triangle')})}
  else if(q==='fin'){[0,4,7,12].forEach((s,k)=>note(392*Math.pow(2,s/12),t+k*.14,1.4,.07))}}

/* ---------- manette et clavier (en bonus) ---------- */
function bouger(dx,dy){if(S.fini){menuBouger(dx,dy);return}
  if(S.sel<0){S.sel=0}const c=T[S.sel].c;let best=-1,bs=1e9;
  for(const t of T){if(t.i===S.sel)continue;const vx=t.c[0]-c[0],vy=t.c[1]-c[1],d=Math.hypot(vx,vy);if(d>2500)continue;const cos=(vx*dx+vy*dy)/d;
    if(cos<.45)continue;const s=d*(2.2-cos*1.2);if(s<bs){bs=s;best=t.i}}
  if(best>=0){viser(best);suivre(best)}}
let focus=null;
function focusMenu(b){if(focus)focus.classList.remove('focus');focus=b;if(b&&document.body.classList.contains('manette')){b.classList.add('focus');b.scrollIntoView({block:'nearest'})}}
function menuBouger(dx,dy){if(voile.classList.contains('cache'))return;const L=[...voile.querySelectorAll('button')];if(!focus||!L.includes(focus)){focusMenu(L[L.length-1]);return}
  const a=focus.getBoundingClientRect(),ax=a.x+a.width/2,ay=a.y+a.height/2;let best=null,bs=1e9;
  L.forEach(b=>{if(b===focus)return;const r=b.getBoundingClientRect(),vx=r.x+r.width/2-ax,vy=r.y+r.height/2-ay,d=Math.hypot(vx,vy),cos=(vx*dx+vy*dy)/d;
    if(cos<.5)return;const s=d*(2-cos);if(s<bs){bs=s;best=b}});if(best){focusMenu(best);son('tic')}}
function valider(){audio();if(!voile.classList.contains('cache')){if(focus)focus.click();return}prendreSel()}
addEventListener('keydown',e=>{const k=e.key;
  if(carnet.open){
    if(k.toLowerCase()==='o'){carnet.close();return}
    if(k.startsWith('Arrow')){e.preventDefault();naviguerCarnet(k==='ArrowLeft'||k==='ArrowUp'?-1:1)}
    return
  }
  if(k.toLowerCase()==='o'&&!e.ctrlKey&&!e.altKey&&!e.metaKey){ouvrirOrdres();return}
  if(k.toLowerCase()==='t'&&!e.ctrlKey&&!e.metaKey&&!e.altKey&&voile.classList.contains('cache')){basculerCarte();return}
  if(e.target.closest?.('#fiche button,#terres button,#zoom button')&&(k==='Enter'||k===' '))return;
  if(k==='ArrowLeft')bouger(-1,0);else if(k==='ArrowRight')bouger(1,0);else if(k==='ArrowUp')bouger(0,-1);else if(k==='ArrowDown')bouger(0,1);
  else if(k==='Enter'||k===' ')valider();else if(k==='Escape')menu();else if(k==='+'||k==='=')zoomEn(.6,null,null,true);else if(k==='-')zoomEn(1.7,null,null,true);else if(k==='PageUp')faireAction('nivp');else if(k==='PageDown')faireAction('nivm');else return;
  document.body.classList.add('manette');if(focus)focus.classList.add('focus');e.preventDefault()});
const prec={};let rep=0;
function manette(){const gp=[...(navigator.getGamepads?navigator.getGamepads():[])].find(g=>g);if(!gp)return;
  const b=i=>gp.buttons[i]&&gp.buttons[i].pressed,ax=gp.axes[0]||0,ay=gp.axes[1]||0,now=performance.now();
  let dx=(b(15)?1:0)-(b(14)?1:0)||(Math.abs(ax)>.55?Math.sign(ax):0),dy=(b(13)?1:0)-(b(12)?1:0)||(Math.abs(ay)>.55?Math.sign(ay):0);
  const appui=i=>{const p=b(i),r=p&&!prec[i];prec[i]=p;return r};
  const lb=appui(4),rb=appui(5);
  if(carnet.open){
    const ok=appui(0),back=appui(1);
    appui(2);appui(3);appui(9);
    if(dx||dy){if(now>rep){naviguerCarnet(Math.sign(dy||dx));rep=now+190}}else rep=0;
    if(back||lb)retourCarnet();else if(ok&&carnet.contains(document.activeElement))document.activeElement.click();
    return
  }
  if(rb&&voile.classList.contains('cache'))basculerCarte();
  if(lb&&peutOrdonner()){ouvrirOrdres();return}
  if(dx||dy){if(now>rep){document.body.classList.add('manette');if(focus)focus.classList.add('focus');bouger(dx,dy);rep=now+(prec.dir?160:300);prec.dir=1}}else{prec.dir=0;rep=0}
  const rx=gp.axes[2]||0,ry=gp.axes[3]||0;if(Math.abs(rx)>.2||Math.abs(ry)>.2){cible.actif=false;cam.cx+=rx*cam.w*.02;cam.cy+=ry*cam.w*.02;appliquer()}
  const lt=gp.buttons[6]?gp.buttons[6].value:0,rt=gp.buttons[7]?gp.buttons[7].value:0;if(lt>.1||rt>.1){cible.actif=false;zoomEn(1+(lt-rt)*.035,null,null,false)}

  if(appui(0)){document.body.classList.add('manette');valider()}
  if(appui(1)&&voile.classList.contains('cache'))actionB();
  if(appui(2)&&BB){if(cam.w>wMax()*.8)vueFleur(0,true);else vueTout(true)}
  if(appui(3)&&voile.classList.contains('cache')&&S.sel>=0)aller(S.sel);
  if(appui(9))menu()}
addEventListener('pointerdown',()=>{document.body.classList.remove('manette');if(focus)focus.classList.remove('focus')},true);

/* Carnet des ordres. Le plateau et le carnet utilisent les mêmes cibles. */
const carnet=document.createElement('dialog');
carnet.id='ordres';
carnet.setAttribute('aria-label','Ordres du royaume');
document.body.append(carnet);
let rubrique='RES',depart=null,retourOrdre=null;
const peutOrdonner=()=>!S.fini&&S.joueurs.length&&S.tour===humain()&&!S.mode&&voile.classList.contains('cache');
// Conserver les faits du tour résolu, indépendamment des ordres du tour suivant.
function debutBilan(){
  return {tour:S.tourNum,apports:0,naissances:0,armes:0,combats:[],coupures:[],pertes:[],initial:plusGrand(humain())}
}
function terminerBilan(){
  const b=S.bilan;
  if(!b)return;
  const n=humain();
  b.groupe=plusGrand(n);
  b.total=compte(n);
  b.routes=S.betes.filter(u=>u.n===n).map(u=>({
    pos:u.pos,vers:u.vers,force:forceDe(u),arme:u.arme,
    reste:u.ch.length?Math.ceil(u.ch.length/Math.ceil(PAS_BETE)):0
  }));
}
function actualiserBilan(){
  const btn=document.getElementById('z-bilan'),b=S.bilan;
  if(!btn)return;
  btn.hidden=!b?.routes||!peutOrdonner()||svg.classList.contains('territoires');
  if(!btn.hidden){
    const prises=b.combats.filter(c=>c.force>=c.defense).length;
    btn.textContent='Bilan · T'+b.tour+'　+'+prises+' / −'+b.pertes.length;
    btn.setAttribute('aria-label','Bilan du tour '+b.tour+', '+prises+' conquêtes, '+b.pertes.length+' territoires perdus')
  }
}
function afficherBilan(){
  if(!S.bilan?.routes||!peutOrdonner())return;
  rubrique='bilan';
  ouvrirOrdres()
}
function ouvrirOrdres(){
  if(!peutOrdonner()||carnet.open)return;
  if(rubrique==='bilan'&&!S.bilan?.routes)rubrique='RES';
  depart=null;
  retourOrdre=null;
  carnet.showModal();
  remplirOrdres();
}
function retourCarnet(){
  if(depart==null)carnet.close();
  else{depart=null;remplirOrdres()}
}
carnet.oncancel=e=>{e.preventDefault();retourCarnet()};
function naviguerCarnet(sens){
  const liste=[...carnet.querySelectorAll('button:enabled')];
  const index=liste.indexOf(document.activeElement);
  liste[(index+sens+liste.length)%liste.length]?.focus();
}
function remplirOrdres(message=''){
  const n=humain(),liens=S.liens[n],nom=i=>T[i].info[0];
  const groupes={RES:[],ANT:[],DON:[],front:[]};
  const titres={RES:'Ressources',ANT:'Antres',DON:'Donjons',front:'Frontières'};
  const etat=i=>{
    const v=liens[i];
    if(v==null)return 'Sans ordre';
    if(!lienOk(i,v,n)||!relie(i,v,n))return 'Ligne coupée';
    return '→ '+nom(v)
  };
  for(const t of T){
    if(t.mort)continue;
    if(S.own[t.i]===n)groupes[t.info[1]]?.push(t.i);
    else if(visable(t.i,n))groupes.front.push(t.i)
  }
  carnet.replaceChildren();
  function element(parent,tag,texte,classe){
    const e=document.createElement(tag);
    if(classe)e.className=classe;
    e.textContent=texte;parent.append(e);return e
  }
  function bouton(parent,texte,action,classe){
    const b=element(parent,'button',texte,classe);b.onclick=action;return b
  }
  if(rubrique==='bilan'&&!S.bilan?.routes)rubrique='RES';
  const haut=element(carnet,'div','','entete');
  element(haut,'h2',depart==null?(rubrique==='bilan'?'Bilan du royaume':'Ordres du royaume'):nom(depart));
  bouton(haut,depart==null?'Fermer':'Retour',retourCarnet);
  const onglets=element(carnet,'div','','rubriques');
  for(const k of Object.keys(groupes)){
    const b=bouton(onglets,titres[k]+' · '+groupes[k].length,()=>{
      rubrique=k;depart=null;remplirOrdres()
    });
    b.setAttribute('aria-pressed',k===rubrique)
  }
  if(S.bilan?.routes){
    onglets.classList.add('avec-bilan');
    const b=bouton(onglets,'Bilan · T'+S.bilan.tour,()=>{rubrique='bilan';depart=null;remplirOrdres()});
    b.setAttribute('aria-pressed',rubrique==='bilan')
  }
  const info=element(carnet,'div',message||(
    depart==null?({RES:'Nourrissez un Antre ou un Donjon.',ANT:'Envoyez les créatures au Donjon ou vers la frontière.',DON:'Choisissez un Donjon pour désigner sa cible.',front:'Choisissez la tuile à conquérir, puis son assaillant.'})[rubrique]:
    rubrique==='front'?'Choisissez la provenance des troupes.':({RES:'Destination de la ressource',ANT:'Destination des créatures',DON:'Cible des troupes armées'})[rubrique]
  ),'consigne');
  info.setAttribute('role','status');
  if(depart!=null&&rubrique!=='front'&&liens[depart]!=null)info.textContent+=' · Remplace la liaison vers '+nom(liens[depart]);
  const liste=element(carnet,'div','','destinations');
  const bas=element(carnet,'div','','pied');
  function montrer(i){
    carnet.close();if(svg.classList.contains('territoires'))basculerCarte(false);viser(i);
    viserCam(...T[i].c,Math.max(wMin(),Math.min(cam.w,pxW*3)))
  }
  function assigner(de,vers){
    if(!peutOrdonner())return;
    const avant=liens[de];
    if(avant===vers)return;
    if(!poserLien(de,vers,n))return;
    retourOrdre={de,avant,vers};
    depart=null;poseOk();majTout();
    remplirOrdres(vers==null?'Ordre retiré · '+nom(de):nom(de)+' → '+nom(vers))
  }
  if(rubrique==='bilan'&&S.bilan?.routes){
    const b=S.bilan;
    info.textContent='Tour '+b.tour+' · '+b.total+' tuiles · plus grand territoire relié '+b.initial+' → '+b.groupe;
    const stats=element(liste,'div','','chiffres');
    for(const [val,lib] of [[b.apports,'Ravitaillement'],[b.naissances,'Naissances'],[b.armes,'Armements'],[b.routes.length,'Créatures']]){
      const item=element(stats,'div','');
      element(item,'b',val);element(item,'small',lib)
    }
    function ligne(i,texte,detail,classe){
      if(!T[i])return;
      const row=element(liste,'div','','ligne-ordre');
      const boutonLieu=bouton(row,texte,()=>montrer(i),classe);
      element(boutonLieu,'small',detail);
      bouton(row,'Voir',()=>montrer(i))
    }
    element(liste,'h3','Frontières');
    if(b.purification!=null)ligne(b.purification,T[b.purification].info[0],'Ombre purifiée · niveau 0 à la libération','possible');
    if(!b.combats.length&&!b.pertes.length)element(liste,'p','Aucun combat sur vos frontières pendant ce tour.');
    for(const c of b.combats){
      const gagne=c.force>=c.defense;
      ligne(c.i,(gagne?'Conquête · ':'Assaut repoussé · ')+nom(c.i),'Force '+c.force+' contre '+c.defense,gagne?'possible':'faible')
    }
    for(const p of b.pertes)ligne(p.i,'Perte · '+nom(p.i),FAC[S.joueurs[p.n].k].nom+' · force '+p.force+' contre '+p.defense,'faible');
    for(const i of b.coupures)ligne(i,'Trajet interrompu · '+nom(i),'La créature n’a pas pu poursuivre son trajet.','faible');
    element(liste,'h3','Troupes après la riposte');
    if(!b.routes.length)element(liste,'p','Aucune créature sur le plateau. Vérifiez les apports aux Antres et leurs destinations.');
    const formations=new Map();
    for(const u of b.routes){
      const cle=[u.pos,u.vers,u.arme,u.force,u.reste].join('/');
      if(!formations.has(cle))formations.set(cle,{...u,nb:0});
      formations.get(cle).nb++
    }
    const troupes=[...formations.values()].sort((x,y)=>x.reste-y.reste||y.nb-x.nb);
    for(const u of troupes){
      const ici=u.pos,vers=u.vers,texte=nom(ici)+(u.reste?' → '+nom(vers):' · En attente');
      const nombre=u.nb>1?u.nb+' créatures':'1 créature';
      const materiel=u.arme?'avec armes':'sans armes';
      const delai=u.reste?u.reste+' tour'+(u.reste>1?'s':'')+' avant cette étape':'ordre à vérifier';
      ligne(ici,texte,nombre+' · '+materiel+' · force individuelle '+u.force+' · '+delai,u.reste?'possible':'faible')
    }
  }else if(depart==null){
    const priorite=i=>rubrique==='front'?besoinDe(i,n):Number(etat(i).startsWith('→'))*2+Number(!S.niv[i]);
    for(const i of groupes[rubrique].sort((x,y)=>priorite(x)-priorite(y))){
      const t=T[i],type=t.info[1],niveau=S.niv[i];
      const detail=rubrique==='front'?'Défense '+besoinDe(i,n)+' · '+(S.own[i]<0?'Libre':FAC[S.joueurs[S.own[i]].k].nom):
        (type==='RES'?(niveau?'+1 par tour':'Inactive au niveau 0'):
         type==='ANT'?'Réserve '+(S.stock[i]||0)+' / '+COUT_BETE:
         etatDonjon(i,n).armees+' armées ici')+' · '+etat(i);
      const ligne=element(liste,'div','','ligne-ordre');
      const choix=bouton(ligne,nom(i),()=>{depart=i;remplirOrdres()});
      choix.dataset.zone=i;
      element(choix,'small',detail);
      bouton(ligne,'Voir',()=>montrer(i))
    }
  }else{
    const inverse=rubrique==='front';
    const options=cibles(inverse?'sources':'soutiens',depart).map(([i,val,ok])=>{
      const de=inverse?i:depart,vers=inverse?depart:i;
      return {i,val,ok,de,vers,longueur:chemin(de,vers,n).length}
    });
    const approvisionnement=new Map();
    for(const [k,v] of Object.entries(liens)){
      const i=+k;
      if(T[i].info[1]==='RES'&&S.niv[i]&&lienOk(i,v,n)&&relie(i,v,n))
        approvisionnement.set(v,(approvisionnement.get(v)||0)+1)
    }
    for(const {i,val,ok,de,vers,longueur} of options.sort((x,y)=>Number(y.ok)-Number(x.ok)||x.longueur-y.longueur)){
      const ligne=element(liste,'div','','ligne-ordre');
      const actif=liens[de]===vers;
      const choix=bouton(ligne,(actif?'Actuel · ':'Affecter · ')+nom(i),()=>assigner(de,vers),ok?'possible':'faible');
      choix.dataset.cible=i;
      choix.disabled=actif;
      const type=T[i].info[1];
      const effet=val.includes('/')?'Force '+val.replace('/',' contre '):rubrique==='RES'?
        'Stock '+(S.stock[i]||0)+' · apport '+(approvisionnement.get(i)||0)+(actif?'':' → '+((approvisionnement.get(i)||0)+Number(val)))+'/tour':'Armement '+val;
      const origine=inverse&&liens[de]!=null&&!actif?' · remplacera la liaison vers '+nom(liens[de]):'';
      element(choix,'small',TYPES[type]+' · '+effet+' · '+longueur+' pas'+(ok?'':rubrique==='RES'?' · inactive':' · insuffisant')+origine);
      bouton(ligne,'Voir',()=>montrer(i))
    }
    if(!inverse&&liens[depart]!=null)bouton(bas,'Retirer cet ordre',()=>assigner(depart,null))
  }
  if(!liste.children.length)element(liste,'p',depart==null?'Aucune tuile dans cette catégorie.':'Aucune liaison possible par les terres du royaume.');
  if(retourOrdre)bouton(bas,'Annuler la modification',()=>{
    const {de,avant}=retourOrdre;
    if(avant==null)delete liens[de];else liens[de]=avant;
    retourOrdre=null;depart=null;sauver();majTout();remplirOrdres('Ordre précédent rétabli.')
  });
  element(bas,'small','O ou LB · Ordres　 B ou Échap · Retour');
  const suite=element(bas,'span','','suite-ordres');
  function indiquerSuite(){
    const reste=liste.scrollHeight-liste.scrollTop-liste.clientHeight;
    suite.textContent=reste>3?'↓ Suite de la liste':liste.scrollTop>3?'↑ Début de la liste':''
  }
  liste.onscroll=indiquerSuite;
  (liste.querySelector('button:enabled')||haut.querySelector('button')).focus();
  indiquerSuite()
}

/* ---------- départ ---------- */
try{S.son=localStorage.getItem('lutrin-son')!=='0'}catch(e){}
let att;addEventListener('resize',()=>{clearTimeout(att);att=setTimeout(()=>{if(!BB)return;const p=innerHeight>innerWidth;
  if(p!==S.portrait){const o=S.own.slice();preparer();placerFleurs(S.perm);S.own=o;dessiner();taille();vueFleur(0,false)}else taille()},120)});
boutonsZoom();if(!reprendre())menu();requestAnimationFrame(boucle);
window.LUTRIN={formesFausses,mondes:()=>BANQUE.map(m=>m.id),essaiMonde:id=>new Promise(r=>chargerMonde(id,()=>{preparer();r({id,facs:facFleurs(),faux:formesFausses(),sans:T.filter(t=>t.sansType).map(t=>t.sansType),annexes:T.filter(t=>t.annexe).length,fleurs:new Set(T.filter(t=>t.roy!==undefined).map(t=>t.roy)).size})})),S,T,G,tp,viser,majBetes,majAcces,majLiensSoutien,majTuile,majLiens,majCurseur,majFiche,majBarre,pxW:()=>pxW,prenable,force,finTour,liensAuto,resoudre,poserLien,basculerSoutiens,faireAction,actionsDe,cibles,finChoix,toucher,besoinDe,couleurRoyaume:n=>FAC[S.joueurs[n].k].col,cam,majTout,prendre,jouerIA,commencer,zoomEn,vueTout,vueFleur,aller,vueIci,JEU};
})();
