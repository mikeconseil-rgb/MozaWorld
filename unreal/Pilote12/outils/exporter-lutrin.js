/* Exporte les mondes du lutrin (tv/mondes, rosaces de la banque) vers unreal/Pilote12/Donnees/lutrin/actuel/ pour le lutrin d'Unreal.
   Lancer depuis la racine du dépôt :  node unreal/Pilote12/outils/exporter-lutrin.js
   Reprend exactement la préparation de tv/lutrin/lutrin.js (preparer, garantirDepart) : fiche de zone, factions du pôle + et du
   pôle −, voisines par arêtes partagées. Les coordonnées restent celles du web (y vers le bas) : le C++ les tourne.
   // Le scrapcode est purgé ; que l'Omnimessie guide la conversion des coordonnées. */
'use strict';
const fs=require('fs'),path=require('path');
const RAC=path.resolve(__dirname,'../../..'),DEST=path.join(RAC,'unreal/Pilote12/Donnees/lutrin/actuel');
global.window={};
require(path.join(RAC,'tv/lutrin/zones.js'));const ZI=window.LUTRIN_ZONES;
const BANQUE=new Function(fs.readFileSync(path.join(RAC,'tv/src/mondes-banque.js'),'utf8')+';return MONDES_BANQUE')();
const ROUE=['Feu','Pierre','Vent','Glace','Eau','Sève'];
const FAC=new Set([...ROUE,'Ombre']);
const h=s=>{let x=0;for(const ch of s)x=(x*31+ch.charCodeAt(0))>>>0;return x};
function distSeg(p,a,b){const dx=b[0]-a[0],dy=b[1]-a[1],L=dx*dx+dy*dy||1;let t=((p[0]-a[0])*dx+(p[1]-a[1])*dy)/L;t=Math.max(0,Math.min(1,t));
  return Math.hypot(p[0]-a[0]-t*dx,p[1]-a[1]-t*dy)}
// L'ancien catalogue reste disponible en lançant Unreal avec -LzHistorique.
const verifier=process.argv.includes('--check');
if(!verifier)fs.mkdirSync(DEST,{recursive:true});
function produire(nom,objet){
  const cible=path.join(DEST,nom+'.json'),contenu=JSON.stringify(objet);
  if(verifier){
    if(!fs.existsSync(cible)||fs.readFileSync(cible,'utf8')!==contenu)
      throw Error('Export obsolète ou manquant : '+cible);
  }else fs.writeFileSync(cible,contenu);
}
const liste=[], ajustements={};
const equilibrer=require(path.join(RAC,'tv/tools/equilibre.cjs'));
for(const b of BANQUE){
  window.MONDE_GEN=null;const f=path.join(RAC,'tv/mondes',b.id+'.js');if(!fs.existsSync(f))throw Error('Monde absent : '+f);
  new Function('window',fs.readFileSync(f,'utf8'))(window);const M=window.MONDE_GEN;
  if(!M||M.id!==b.id||liste.includes(M.id))throw Error('Identifiant incohérent : '+b.id);
  const T=M.tuiles.map((d,i)=>{const p=d.p;let x=0,y=0;p.forEach(q=>{x+=q[0];y+=q[1]});const c=[x/p.length,y/p.length];
    let r=1e9;for(let k=0;k<p.length;k++)r=Math.min(r,distSeg(c,p[k],p[(k+1)%p.length]));
    const inf=(ZI[d.id]||ZI[d.id.replace(/\d+$/,'')]||['Zone',d.m||'RES','','']).slice();
    const mana=FAC.has(inf[3])&&inf[3]!=='Ombre'?inf[3]:ROUE[h(d.id)%6],im=ROUE.indexOf(mana),moins=FAC.has(inf[4])&&inf[4]!==mana?inf[4]:ROUE[(im+3)%6];
    return{i,id:d.id,p,c,r,v:[],roy:d.r===undefined?-1:d.r,mort:!!d.m,info:inf,choix:[mana,moins]}});
  // garantirDepart (30 nov., « 1 ») : chaque fleur de départ a au moins un Antre et un Donjon
  const fleurs={};T.forEach(t=>{if(t.roy>=0&&!t.mort)(fleurs[t.roy]=fleurs[t.roy]||[]).push(t)});
  for(const r in fleurs){const F=fleurs[r];let cx=0,cy=0;F.forEach(t=>{cx+=t.c[0];cy+=t.c[1]});cx/=F.length;cy/=F.length;
    const dd=t=>(t.c[0]-cx)**2+(t.c[1]-cy)**2;
    for(const ty of ['ANT','DON']){if(F.some(t=>t.info[1]===ty))continue;
      const pris=F.filter(t=>t.info[1]==='RES').sort((a,b)=>dd(a)-dd(b))[1]||F.filter(t=>t.info[1]==='MAR').sort((a,b)=>dd(a)-dd(b))[0]||F.filter(t=>t.info[1]==='RES').sort((a,b)=>dd(a)-dd(b))[0];
      if(pris)pris.info[1]=ty}}
  // La faction de la fleur et sa première Citadelle sont fixées avant le tirage du joueur.
  for(const F of Object.values(fleurs)){
    for(const t of F)t.choix[0]=window.LUTRIN_MANA_INITIAL[t.id]||t.choix[0];
    const c=F.find(t=>t.info[1]==='CIT');
    if(!c)continue;
    const k=c.choix[0];
    const modele=k==='Glace'?ZI.CIT:Object.values(ZI).find(z=>z[1]==='CIT'&&z[3]===k);
    if(!modele)throw Error('Citadelle absente '+k);
    c.fixe=true;c.choix=modele.slice(3,5);
  }
  const key=q=>Math.round(q[0])+','+Math.round(q[1]),E={};
  T.forEach(t=>{for(let k=0;k<t.p.length;k++){const a=t.p[k],c=t.p[(k+1)%t.p.length],ka=key(a),kb=key(c),e=ka<kb?ka+'|'+kb:kb+'|'+ka;(E[e]=E[e]||[]).push(t.i)}});
  for(const e in E){const l=E[e];if(l.length===2&&l[0]!==l[1]){T[l[0]].v.push(l[1]);T[l[1]].v.push(l[0])}}
  // Les Ombres à moins de trois arêtes se réveillent à la préparation
  // du Lutrin. Les compter au départ sans changer le statut dans la carte.
  let front=T.filter(t=>t.roy>=0);
  const proches=new Set(front);
  for(let d=1;d<3;d++){
    const suite=[];
    for(const u of front)for(const v of u.v)if(!proches.has(T[v])){
      proches.add(T[v]);suite.push(T[v]);
    }
    front=suite;
  }
  equilibrer(T);
  const depart=T.map(t=>({...t,fixe:t.fixe||!t.mort,mort:t.mort&&!proches.has(t)}));
  try{equilibrer(depart)}catch(err){
    if(!err.message.startsWith('Équilibre introuvable'))throw err;
    depart.forEach((t,i)=>t.fixe=T[i].fixe);
    equilibrer(depart);
  }
  const ecarts=ajustements[M.id]={};
  for(const t of T){
    t.choix=depart[t.i].choix;
    if(t.choix[0]!==t.info[3]||t.choix[1]!==t.info[4])ecarts[t.id]=t.choix;
  }
  const r1=v=>Math.round(v*10)/10;
  const out={id:M.id,rosace:M.rosace,fleurs:M.fleurs,tuiles:T.map(t=>({id:t.id,nom:t.info[0],type:t.info[1],biome:t.info[2]||'',
    plus:t.choix[0],moins:t.choix[1],roy:t.roy,mort:t.mort,c:t.c.map(r1),r:r1(t.r),p:t.p.map(q=>q.map(r1)),v:t.v}))};
  produire(M.id,out);liste.push(M.id);
}
produire('mondes',{mondes:liste});
const js=path.join(RAC,'tv/lutrin/equilibre.js');
const contenu='// Généré par exporter-lutrin.js. Chaque paire est ordonnée [plus, moins].\nwindow.MZ_POLES_MONDES='+JSON.stringify(ajustements)+';\n';
if(verifier){
  if(fs.readFileSync(js,'utf8').replace(/\r\n/g,'\n')!==contenu)throw Error('Répartition obsolète '+js);
}else fs.writeFileSync(js,contenu);
console.log('lutrin : '+liste.length+(verifier?' mondes vérifiés dans ':' mondes exportés dans ')+DEST);
