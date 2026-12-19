// Compare les tuiles effectivement préparées par le Lutrin aux mondes Unreal.
'use strict'
const assert=require('node:assert/strict'),vm=require('node:vm'),fs=require('node:fs')
const lire=f=>fs.readFileSync(f,'utf8').replace(/\r\n/g,'\n')
const base='unreal/Pilote12/Donnees/', dir=base+'lutrin/actuel/'
const monde=id=>JSON.parse(lire(dir+id+'.json'))
const roue=['Feu','Pierre','Vent','Glace','Eau','Sève']
const window={}
const ctx=vm.createContext({window,S:{lv:{},niv:[]},T:[],ARETES:[],MILIEUX:new Map(),innerWidth:1280,innerHeight:720,
 URLSearchParams,location:{search:''},ROUE:roue,FAC:Object.fromEntries(roue.map(k=>[k,true]))})
const run=s=>vm.runInContext(s,ctx)
const html=lire('tv/index.html')
for(const f of ['lutrin/zones.js','lutrin/equilibre.js','src/chroniques-donnees.js','src/factions.js']){
  const texte=lire('tv/'+f)
  assert(html.includes(texte.trim()),'Page obsolète '+f)
  run(texte)
}
const ZI=ctx.ZI=window.LUTRIN_ZONES
const lutrin=lire('tv/lutrin/lutrin.js')
const bloc=(a,b)=>{const i=lutrin.indexOf(a),j=lutrin.indexOf(b,i);assert(i>=0&&j>i,a);return lutrin.slice(i,j)}
run(bloc('function preparer()', 'const pts=')+'\n'+lutrin.split('\n').find(l=>l.startsWith('function facZone(')))
function verifier(nom,paires){
 const comptes=roue.map(f=>[0,1].map(k=>paires.filter(p=>p[k]===f).length))
 for(const p of paires){
   const d=Math.abs(roue.indexOf(p[0])-roue.indexOf(p[1]))
   assert(p.every(f=>roue.includes(f))&&d>=2&&d<=4,nom+' '+p)
 }
 for(const cle of [([a])=>a,([,b])=>b,([a,b])=>a+b]){
   const v=comptes.map(cle)
   assert(Math.max(...v)-Math.min(...v)<=1,nom+' '+v)
 }
}
verifier('Catalogue',Object.values(ZI).map(f=>f.slice(3,5)))
// Les intitulés suivent le peuple du joueur même si la tuile change de pôle.
const peuples=JSON.parse(lire('tv/src/peuples.json'))
const etat={own:[0,0,0,-1,-2],liens:[{}],stock:{},joueurs:[{}],tour:0}
const decor=['RES','ANT','DON','CIT','OMB'].map((ty,i)=>({i,info:['',ty],v:i>=3?[0]:[],mort:i===4}))
const menu=vm.runInNewContext(bloc('const FAC=', 'const ROUE=')+'\n'+
 lutrin.split('\n').find(l=>l.startsWith('const visable='))+'\n'+
 bloc('function purificationPossible(', 'function finChoix(')+'\n;actionsDe',
 {window,S:etat,T:decor,humain:()=>0,developpementPossible:()=>false,besoinDe:()=>1,COUT_BETE:2})
for(const k of roue){
 const p=peuples[k]
 assert.equal(window.FACTIONS[k].nom,p.nom)
 etat.joueurs[0].k=k
 for(const [i,ordre] of ['RES','ANT','DON','attaque','purifier'].entries()){
  const premier=menu(i)[0]
  assert.equal(premier.id,i<3?'envoi':ordre,k+' '+ordre)
  assert.equal(premier.t.replace(/…$/,''),p.ordres[ordre],k+' '+ordre)
 }
}
console.log('30 ordres du Lutrin et six noms de peuples conformes')
const pilotes=JSON.parse(lire(base+'zones.json')).zones
for(const z of pilotes){
 const c=window.MZ_CHRONIQUES[z.id]
 assert.equal(c.recit,z.recit,z.id)
 assert.equal(JSON.stringify(c.paliers),JSON.stringify(z.paliers),z.id)
 assert.equal(ZI[z.id][3],z.faction_plus)
 assert.equal(ZI[z.id][4],z.faction_moins)
}
let total=0,cas=0
const ids=monde('mondes').mondes
const banque=run(lire('tv/src/mondes-banque.js')+'\n;MONDES_BANQUE')
assert.equal(ids.length,22,'Nombre de mondes du Lutrin')
assert.equal(banque.map(m=>m.id).join(),ids.join(),'Ordre Web / Unreal')
for(const [d,ext] of [['tv/mondes/','.js'],[dir,'.json']]){
 const fichiers=fs.readdirSync(d).filter(f=>f.endsWith(ext)&&f!=='mondes.json')
 assert.deepEqual(fichiers.sort(),ids.map(id=>id+ext).sort(),'Cartes absentes ou hors catalogue dans '+d)
}
function verifierTerritoire(id,ue,r){
 const terrain=new Set(ue.flatMap((t,i)=>r<0||t.roy===r?[i]:[]))
 const ref=id+(r<0?' plateau':' royaume '+r)
 assert(terrain.size,ref+' vide')
 const vus=new Set([terrain.values().next().value])
 for(const i of vus)for(const j of ue[i].v)if(terrain.has(j))vus.add(j)
 assert.equal(vus.size,terrain.size,ref+' discontinu')
}
for(const id of ids){
 run(lire('tv/mondes/'+id+'.js'))
 const ue=monde(id).tuiles
 run('preparer()')
 assert.equal(ctx.T.length,ue.length)
 const fiche=banque.find(m=>m.id===id)
 assert.equal(fiche.tuiles,ue.length,id+' nombre de tuiles')
 assert.equal(ctx.formesFausses().join(),'',id+' formes incorrectes')
 assert(!ctx.T.some(t=>t.sansType),id+' bâtiment absent')
 assert.equal(Object.values(ctx.facFleurs()).join(),fiche.facs.join(),id+' factions de départ')
 assert.equal(new Set(fiche.facs).size,5,id+' factions distinctes')
 for(let r=-1;r<5;r++)verifierTerritoire(id,ue,r)
 verifier(id+' brut',ue.filter(t=>!t.mort).map(t=>[t.plus,t.moins]))
 verifier(id+' réveil',ctx.T.filter(t=>!t.mort).map(t=>t.choix))
 for(const t of ctx.T){
   total++
   const u=ue[t.i],ref=id+' '+t.id
   assert.equal(t.id,u.id,ref)
   assert.equal(t.roy??-1,u.roy,ref+' royaume')
   assert.equal([...t.v].sort().join(),[...u.v].sort().join(),ref+' voisins')
   assert.equal(t.info[1],u.type,ref)
   assert.equal(t.choix.join('/'),u.plus+'/'+u.moins,ref)
   assert.equal(!!(t.mort||t.reveil),u.mort,ref)
   const z=pilotes.find(z=>z.id===t.id)
   if(z)assert.equal(t.choix.join('/'),z.faction_plus+'/'+z.faction_moins,ref)
   for(let n=-7;n<=7;n++){
     ctx.S.lv[t.id]=ctx.S.niv[t.i]=n
     const f=ctx.facZone(t)
     assert.equal(f,t.mort?'Ombre':n<0?u.moins:n>0?u.plus:'Neutre',ref)
     assert.equal(window.factionDe({id:t.id,d:{ombre:t.mort}})?.k,f,ref)
     cas++
   }
 }
 for(const [r,k] of Object.entries(ctx.facFleurs())){
   ctx.S.choixFac=k
   const c=ctx.T.find(t=>t.roy===+r&&!t.mort&&t.info[1]==='CIT')
   if(c)assert.equal(c.choix.join('/'),ZI[ctx.citDepart(k)].slice(3,5).join('/'),id+' départ '+r)
 }
}
console.log(ids.length+' mondes, '+total+' tuiles, '+cas+' états comparés. Écart ≤ 1 par signe et au cumul.')

const principal=lire('tv/src/main.js')
assert(html.includes(principal.trim()) && html.includes(lire('tv/src/mondes.js').trim()))
const fonctions=principal.slice(principal.indexOf('function nivDep('),principal.indexOf('let NIV_DEP='))+
  principal.slice(principal.indexOf('function reprendrePurifications('),principal.indexOf('\nreprendrePurifications('))
const ZW=[{id:'OMB001',d:{purifiee:true},c:[1,2]},{id:'OMB002',d:{ombre:true},c:[1,1]}]
const dep=vm.runInNewContext(fonctions+'\n;({nivDep,reprendrePurifications})',
  {ZW,estOmbre:z=>z.d.ombre,hash:()=>.8,ESTDEP:new Set(),BORD_DEP:new Set()})
assert.equal(dep.nivDep(31).OMB001,0)
assert.equal(dep.nivDep(31).OMB002,-7)
for(const [n,active,attendu] of [[-7,false,0],[-7,true,-7],[3,false,3]]){
 const etat={lv:{OMB001:n,OMB002:-7},act:{OMB001:active},own:{},emp:{}}
 dep.reprendrePurifications(ZW,etat)
 assert.equal(etat.lv.OMB001,attendu)
 assert.equal(etat.lv.OMB002,-7)
}
console.log('Réveil neutre, sauvegarde ancienne et progression vérifiés')
