// Contrôle des sources éditoriales et artistiques, sans moteur ni dépendance.
'use strict'
const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm')
const assert=require('node:assert/strict'),hash=b=>require('node:crypto').createHash('sha256').update(b).digest('hex')
const racine=path.resolve(__dirname,'../..'),base='unreal/Pilote12/Donnees/'
const lire=f=>fs.readFileSync(path.join(racine,f),'utf8').replace(/\r\n/g,'\n')
const json=f=>JSON.parse(lire(base+f+'.json'))
const src=f=>lire('tv/src/'+f+'.js')
const charger=(texte,variable)=>vm.runInNewContext(texte+'\n;'+variable,{window:{}})
const peuples=JSON.parse(lire('tv/src/peuples.json'))
const zones=charger(lire('tv/lutrin/zones.js'),'window.LUTRIN_ZONES')
const fiches=charger(src('zones-fiches'),'FICHES')
const carte=charger(src('carte'),'CARTE_PLUS')
const commun=charger(src('chroniques-donnees'),'window.MZ_CHRONIQUES')
const [livres,inscriptions]=charger(src('inscriptions-donnees'),'[LIVRES,INSCRIPTIONS]')
const scenes=charger('const SCENARIOS={};'+src('scenarios-zones'),'SCENARIOS')
const pilotes=json('zones').zones
const propre=t=>typeof t==='string'?t.normalize('NFC').trim().replace(/\s+/g,' ').toLowerCase():''
const verifier=(ok,ref)=>assert(ok,ref)
const unique=(table,cle,id)=>{verifier(!table.has(cle),id+' doublon de '+table.get(cle));table.set(cle,id)}
const sorties=new Map(),recits=new Map(),terrain=new Map()
const cotes={CIT:10,DON:5,RES:6,ANT:6,MAR:4}
function png(z,nom){
 const b=fs.readFileSync(path.join(racine,base,z.id,nom+'.png'))
 verifier(b.subarray(0,8).toString('hex')==='89504e470d0a1a0a'&&b.readUInt32BE(16)===z.n&&
   b.readUInt32BE(20)===z.n&&b.subarray(-8,-4).toString()==='IEND',z.id+' PNG invalide '+nom)
 return hash(b)
}
for(const z of pilotes){
 const id=z.id,fiche=zones[id]
 verifier(fiche&&commun[id]?.nom===z.nom&&fiche[0]===z.nom&&fiche[1]===z.type&&
  fiche[5]===z.pole_plus&&fiche[6]===z.pole_moins,id+' titre, type ou thème divergent')
 verifier(z.poly.length===cotes[z.type],id+' géométrie pilote')
 png(z,'masque')
 if(id==='CIT')png(z,'foret')
 const couleurs=new Set(),reliefs=new Set(),ambiances=new Set()
 for(const n of [-7,-4,0,4,7]){
  const suffixe=n<0?'m'+(-n):'p'+n
  const a=z.atm[n]
  verifier(a&&['top','hor','sun'].every(k=>a[k]?.length===3&&a[k].every(Number.isFinite)),id+' ciel '+n)
  ambiances.add(JSON.stringify(a))
  couleurs.add(png(z,'couleur_'+suffixe))
  reliefs.add(png(z,'relief_'+suffixe))
 }
 verifier(couleurs.size===5&&ambiances.size===5,id+' ambiance ou couleur répétée')
 // La Citadelle transforme sa glace dans MzZone.cpp sur une grille commune.
 verifier(id==='CIT'||reliefs.size===5,id+' relief répété')
 unique(terrain,[...couleurs].join(),id)
}
const fond=src('poles-decor')
const [familles,reperes,origine]=charger('const F=(k,g,side,n)=>({k,g,side,n});'+
 fond.slice(fond.indexOf('const FAM_PAR_TYPE='),fond.indexOf('const typeDe=')),
 '[FAM_PAR_TYPE,REPERE_POS,TYPE_ORIG]')
const actifs=charger(fond.match(/^const MANA_ORIG=.*$/m)[0],'MANA_ORIG')
const modeles=charger('const matV=0,matB=1,RP="type";'+fond.match(/const LANDMARK=.*$/m)[0],'LANDMARK')
const negatif=modeles.find(o=>o[3]===-1)?.[1]
verifier(negatif&&modeles.some(o=>o[3]===1&&o[1]==='type'),'Repères de pôle absents')
verifier(src('mutations').includes('belt(RES,{'),'Chinampas sans transformation propre')
const web=src('zonesplus')
function table(nom){
 const i=web.indexOf('const '+nom+'=')
 verifier(i>=0,'Table absente '+nom)
 return charger(web.slice(i,web.indexOf('};',i)+2),nom)
}
const biomes=table('BIO'),cultures=table('CULT_REP')
const index=new Map(carte.map(c=>[c.id,c]))
assert.equal(index.size,carte.length)
for(const c of carte){
 const z=zones[c.id]
 const bio=biomes[c.biome]
 verifier(bio&&typeof bio.f==='function'&&bio.props?.length&&/^#[0-9a-f]{6}$/i.test(bio.g),c.id+' biome sans recette '+c.biome)
 verifier(cultures[c.culture]?.length,c.id+' repère culturel absent '+c.culture)
 verifier(z&&z[0]===c.nom&&z[1]===c.mod&&z[2]===c.biome&&c.poly.length===cotes[c.mod],c.id+' carte incohérente')
}
for(const [id,b] of Object.entries(livres)){
 verifier(zones[id]&&propre(b.titre)&&propre(b.auteur)&&b.pages.length>=2&&
 b.pages.every(p=>propre(p.t)&&propre(p.txt))&&new Set(b.pages.map(p=>propre(p.txt))).size===b.pages.length,id+' livre incomplet')
}
for(const id of new Set([...Object.keys(inscriptions),...Object.keys(scenes)]))verifier(zones[id],id+' référence orpheline')
for(const [id,[nom,type,biome,plus,moins,pp,pm]] of Object.entries(zones)){
 const c=index.get(id),f=commun[id]||fiches[id],pal=f?.paliers||f?.pal||[]
 const genre=c?.type||origine[id],fam=familles[genre]
 verifier(c||commun[id],id+' sans géographie')
 verifier(propre(nom)&&propre(biome)&&(!f||nom===f.nom),id+' identité')
 verifier(c||actifs[id]||id==='RES',id+' décor inactif')
 if(id!=='RES')verifier(fam&&reperes[genre]&&[-1,1].every(s=>fam.some(o=>o.side===s&&o.n>0)),id+' décor de pôle absent')
 if(f){
  verifier(propre(f.recit)&&[2,5].includes(pal.length)&&pal.every(propre)&&
   new Set(pal.map(propre)).size===pal.length,id+' texte ou paliers incomplets ou répétés')
  unique(recits,propre(f.recit),id)
 }
 verifier(!pp||!pm||propre(pp)!==propre(pm),id+' thèmes opposés identiques')
 sorties.set(id,{id,nom,genre,biome,culture:c?.culture,architecture:cultures[c?.culture]?.[0],plus,moins,pp,pm,recit:f?.recit||'',pal,
  ouvrage:livres[id],livre:livres[id]?.titre,pages:livres[id]?.pages.length||0,scene:scenes[id]?.perso,
  pilote:!!commun[id],negatif,repere:reperes[genre],mondes:{}})
}
const chemin='lutrin/actuel/'
const mondes=json(chemin+'mondes').mondes
const ombres=new Set(),sauvages={}
for(const m of mondes){
 sauvages[m]=0
 const plateau=json(chemin+m)
 for(const t of plateau.tuiles){
  const z=sorties.get(t.id)
  if(!z){
   verifier(/^OMB\d+$/.test(t.id)&&t.mort,m+' zone inconnue '+t.id)
   sauvages[m]++
   ombres.add(t.id)
   continue
  }
  verifier(t.nom===z.nom&&t.type===zones[t.id][1]&&t.biome===z.biome,m+' identité Unreal '+t.id)
  verifier(!z.mondes[m],m+' présence multiple '+t.id)
  z.mondes[m]=[t.plus,t.moins,t.mort]
 }
}
const lignes=[...sorties.values()]
const manques={
 sansFiche:lignes.filter(z=>!z.recit).map(z=>z.id),
 deuxPaliers:lignes.filter(z=>z.pal.length===2).map(z=>z.id),
 horsCarte:lignes.filter(z=>!Object.keys(z.mondes).length).map(z=>z.id),
 horsCatalogue:Object.keys(fiches).filter(id=>!zones[id]),
 livres:Object.keys(livres),scenarios:Object.keys(scenes),inscriptions:Object.keys(inscriptions)
}
const bilan=Object.entries(manques).map(([k,v])=>k+' '+v.length).join(', ')
console.log(lignes.length+' zones, '+ombres.size+' identifiants Ombre distincts, '+bilan)
const seuil=JSON.parse(lire('tv/tools/reference-zones.json'))
for(const [k,ids] of Object.entries(manques)){
 const acquis=['livres','scenarios','inscriptions'].includes(k)
 const [avant,apres]=acquis?[seuil[k],ids]:[ids,seuil[k]]
 const ecarts=avant.filter(id=>!apres.includes(id))
 verifier(!ecarts.length,k+' régression '+ecarts.join(', '))
}
const page=lire('tv/index.html')
for(const nom of ['zonesplus','zones-fiches','poles-decor','inscriptions-donnees','scenarios-zones','mutations']){
 verifier(page.includes(src(nom).trim()),'Web à reconstruire '+nom)
}
const palTxt=charger(src('main').split('\n').find(l=>l.startsWith('const palTxt=')),'palTxt')
for(const n of [-7,-4,-1,0,1,4,7]){
 const indice=n<=-6?0:n<0?1:n===0?2:n<6?3:4
 assert.equal(palTxt({info:{pal:[0,1,2,3,4]}},n),indice,'Exploration niveau '+n)
}
const extrait=src('zonesplus').match(/if\(Array\.isArray\(F\.pal\).*$/m)[0]
const Z={info:{pal:['','','neutre','','']}}
vm.runInNewContext('{'+extrait,{Z,F:{pal:['moins','plus']}})
assert.equal(Z.info.pal.join(),'moins,moins,neutre,plus,plus','Fiche à deux paliers')
const option=process.argv.indexOf('--html')
if(option>=0){
 const rapport=lire('tv/tools/revue-zones.html').replace('/*DONNEES*/',()=>JSON.stringify({lignes,mondes,manques,sauvages,peuples}).replaceAll('<','\\u003c'))
 fs.writeFileSync(process.argv[option+1],rapport)
}
if(process.argv.includes('--strict')){
 const incomplets=lignes.filter(z=>z.pal.length!==5||!z.pages||!z.pilote)
 if(incomplets.length){
  console.error(incomplets.length+' zones sans les trois éléments attendus ensemble (cinq paliers, livre et données pilote). Voir le rapport.')
  process.exitCode=1
 }
}
