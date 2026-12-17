/* Exporte les mondes du lutrin (tv/mondes, rosaces de la banque) vers unreal/Pilote12/Donnees/lutrin/ pour le lutrin d'Unreal.
   Lancer depuis la racine du dépôt :  node unreal/Pilote12/outils/exporter-lutrin.js
   Avec --check, compare les fichiers sans écrire. La banque Web fait autorité.
   Les coordonnées restent celles du Web. L'écartement de l'Ombre dépend de la partie. */
'use strict';
const fs=require('fs'),path=require('path');
const RAC=path.resolve(__dirname,'../../..'),DEST=path.join(RAC,'unreal/Pilote12/Donnees/lutrin');
const assert=require('node:assert/strict');
const check=process.argv.includes('--check');
function donnees(fichier, variable){
  const texte=fs.readFileSync(path.join(RAC,fichier),'utf8').trim();
  const prefixe=variable+'=';
  const debut=texte.indexOf(prefixe);
  assert(debut>=0, fichier+' : affectation absente');
  return JSON.parse(texte.slice(debut+prefixe.length).replace(/;$/, ''));
}
const ZI=donnees('tv/lutrin/zones.js','window.LUTRIN_ZONES');
const BANQUE=donnees('tv/src/mondes-banque.js','const MONDES_BANQUE');
assert(Array.isArray(BANQUE)&&BANQUE.length,'Banque vide');
const ROUE=['Feu','Pierre','Vent','Glace','Eau','Sève'];
const FAC=new Set([...ROUE,'Ombre']);
const h=s=>{let x=0;for(const ch of s)x=(x*31+ch.charCodeAt(0))>>>0;return x};
function distSeg(p,a,b){const dx=b[0]-a[0],dy=b[1]-a[1],L=dx*dx+dy*dy||1;let t=((p[0]-a[0])*dx+(p[1]-a[1])*dy)/L;t=Math.max(0,Math.min(1,t));
  return Math.hypot(p[0]-a[0]-t*dx,p[1]-a[1]-t*dy)}
const fichiers=new Map();
// Même première fiche que citDepart() et placerFleurs() dans tv/lutrin/lutrin.js.
const citadelles=ROUE.map(plus=>{
  const z=plus==='Glace'?ZI.CIT:Object.values(ZI).find(t=>t[1]==='CIT'&&t[3]===plus);
  assert(z&&z[3]===plus,'Citadelle absente pour '+plus);
  const moins=FAC.has(z[4])&&z[4]!==plus?z[4]:ROUE[(ROUE.indexOf(plus)+3)%6];
  return {nom:z[0],biome:z[2],plus,moins,poles:plus==='Glace'?['Mémoire','Oubli']:[z[5]||'',z[6]||'']};
});
fichiers.set('citadelles.json',JSON.stringify({citadelles},null,2));
let total=0;
for(const b of BANQUE){
  assert(/^m-(?:mix|\d+)-\d+$/.test(b.id)&&!fichiers.has(b.id+'.json'),'Identifiant invalide ou répété : '+b.id);
  const M=donnees('tv/mondes/'+b.id+'.js','window.MONDE_GEN');
  assert.equal(M.id,b.id);
  assert.equal(M.tuiles.length,b.tuiles,b.id+' : nombre de tuiles');
  assert.equal(new Set(M.tuiles.map(t=>t.id)).size,b.tuiles,b.id+' : doublon');
  assert.deepEqual(M.fleurs,b.fleurs);
  assert.equal(M.rosace,b.rosace);
  const T=M.tuiles.map((d,i)=>{const p=d.p;let x=0,y=0;p.forEach(q=>{x+=q[0];y+=q[1]});const c=[x/p.length,y/p.length];
    let r=1e9;for(let k=0;k<p.length;k++)r=Math.min(r,distSeg(c,p[k],p[(k+1)%p.length]));
    const inf=(ZI[d.id]||ZI[d.id.replace(/\d+$/,'')]||['Zone',d.m||'RES','','']).slice();
    const mana=FAC.has(inf[3])&&inf[3]!=='Ombre'?inf[3]:ROUE[h(d.id)%6],im=ROUE.indexOf(mana),moins=FAC.has(inf[4])&&inf[4]!==mana?inf[4]:ROUE[(im+3)%6];
    return{i,id:d.id,p,c,r,v:[],roy:d.r===undefined?-1:d.r,mort:!!d.m,info:inf,choix:[mana,moins]}});
  // Comme preparer() sur le Web, garder le type d'origine de chaque tuile.
  for(const t of T){
    assert.equal(t.p.length,({RES:6,ANT:6,MAR:4,DON:5,CIT:10})[t.info[1]],M.id+' : forme de '+t.id);
    assert(Number.isFinite(t.r)&&t.r>0,M.id+' : rayon de '+t.id);
  }
  assert.equal(new Set(b.facs).size,5,b.id+' : cinq factions distinctes attendues');
  assert.equal(b.facs.length,5);
  b.facs.forEach((fac,r)=>{
    const fleur=T.filter(t=>t.roy===r&&!t.mort);
    assert(fleur.some(t=>t.info[1]==='CIT'),b.id+' : fleur sans citadelle');
    const voix=new Map();
    for(const t of fleur)voix.set(t.choix[0],(voix.get(t.choix[0])||0)+1);
    assert.equal([...voix].sort((a,b)=>b[1]-a[1])[0][0],fac,b.id+' : faction de la fleur '+r);
  });
  const key=q=>Math.round(q[0])+','+Math.round(q[1]),E={};
  T.forEach(t=>{for(let k=0;k<t.p.length;k++){const a=t.p[k],c=t.p[(k+1)%t.p.length],ka=key(a),kb=key(c),e=ka<kb?ka+'|'+kb:kb+'|'+ka;(E[e]=E[e]||[]).push(t.i)}});
  for(const e in E){const l=E[e];if(l.length===2&&l[0]!==l[1]){T[l[0]].v.push(l[1]);T[l[1]].v.push(l[0])}}
  const r1=v=>Math.round(v*10)/10;
  const out={id:M.id,rosace:M.rosace,fleurs:M.fleurs,facs:b.facs,tuiles:T.map(t=>({id:t.id,nom:t.info[0],type:t.info[1],biome:t.info[2]||'',
    plus:t.choix[0],moins:t.choix[1],poles:[t.info[5]||'',t.info[6]||''],roy:t.roy,mort:t.mort,c:t.c.map(r1),r:r1(t.r),p:t.p.map(q=>q.map(r1)),v:t.v}))};
  fichiers.set(M.id+'.json',JSON.stringify(out));
  total+=T.length;
}
fichiers.set('mondes.json',JSON.stringify({mondes:BANQUE.map(b=>b.id)}));
if(!check)fs.mkdirSync(DEST,{recursive:true});
const perimes=fs.readdirSync(DEST).filter(n=>/^m-(?:mix|\d+)-\d+\.json$/.test(n)&&!fichiers.has(n));
if(check){
  const ecarts=[...perimes];
  for(const [nom,texte] of fichiers){
    const f=path.join(DEST,nom);
    if(!fs.existsSync(f)||fs.readFileSync(f,'utf8')!==texte)ecarts.push(nom);
  }
  if(ecarts.length)throw Error('Relancer exporter-lutrin.js : '+ecarts.join(', '));
}else{
  for(const [nom,texte] of fichiers)fs.writeFileSync(path.join(DEST,nom),texte);
  for(const nom of perimes)fs.unlinkSync(path.join(DEST,nom));
}
console.log(BANQUE.length+' mondes, '+total+' tuiles '+(check?'vérifiés':'exportés'));
