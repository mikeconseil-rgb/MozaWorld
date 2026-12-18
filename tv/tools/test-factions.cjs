// Depuis la racine du dépôt, node tv/tools/test-factions.cjs. Aucune dépendance externe.
const assert=require('node:assert/strict')
const fs=require('node:fs'), path=require('node:path'), vm=require('node:vm')
const lire=f=>fs.readFileSync(path.join(__dirname,'..',f),'utf8').replace(/\r\n/g,'\n')
const src=lire('src/factions.js'), zones=lire('lutrin/zones.js'), carte=lire('src/carte.js')
const html=lire('index.html')
for(const script of [zones,src,lire('src/minicarte.js')])
  assert.ok(html.includes(script.trim()),'Reconstruire tv/index.html avec tv/build.sh')
assert.ok(html.indexOf(zones.trim())<html.indexOf(src.trim()),'Le catalogue doit précéder les factions')

// VM indépendante du rendu 3D. Le plateau et la promenade ne partagent pas de sauvegarde.
const S={lv:{},own:{}}, ZWB={}, ZB={}, window={MZ:{}}
const exploration=vm.createContext({S,ZWB,ZB,window})
vm.runInContext(zones,exploration)
vm.runInContext(src,exploration)
const fiches=window.LUTRIN_ZONES
const donnees=vm.runInNewContext(carte+'\n;CARTE_PLUS')
for(const d of donnees) ZWB[d.id]={id:d.id,d}
for(const id of ['ANT','DON','CIT','RES','MAR']) ZB[id]={id}
assert.equal(Object.keys(fiches).length,925)
assert.equal(Object.keys(ZWB).length,920)
const facZone=lire('lutrin/lutrin.js').split('\n').find(l=>l.startsWith('function facZone('))
assert.ok(facZone,'La définition de facZone a changé. Actualiser le harnais.')
const plateau={niv:[],own:[]}
const lireZone=vm.runInNewContext(facZone+'\n;facZone',{S:plateau})
const {factionDe,factionLien}=window
let cas=0, indirectes=0
for(const [id,fiche] of Object.entries(fiches)){
  const Z=ZWB[id]||ZB[id], [plus,moins]=fiche.slice(3,5)
  assert.ok(Z,id)
  assert.ok(window.FACTIONS[plus]&&window.FACTIONS[moins]&&plus!==moins,id)
  if(factionLien(plus,moins)!=='oppose') indirectes++
  for(let n=-7;n<=7;n++){
    S.lv[id]=n
    plateau.niv[0]=n
    const attendu=n>0?plus:n<0?moins:'Neutre'
    const casId=id+' niveau '+n
    assert.equal(lireZone({i:0,choix:[plus,moins]}),attendu,casId)
    assert.equal(factionDe(Z).k,attendu,casId)
    S.own[id]=!S.own[id]
    assert.equal(window.MZ.factionDe(id),attendu,casId)
    assert.equal(exploration.factionMana(Z),window.LUTRIN_MANA_INITIAL[id]||plus,casId+' biome')
    cas++
  }
}
assert.equal(cas,13875)
assert.ok(indirectes>0,'Tester aussi des pôles qui ne sont pas diamétralement opposés')
assert.equal(factionDe('inconnue'),null)
delete S.lv.CIT
assert.equal(factionDe('CIT').k,'Neutre')
assert.equal(factionLien(factionDe('CIT'),'Feu'),'neutre')
assert.equal(factionLien('Feu','Neutre'),'neutre')
assert.equal(factionLien('Pierre','Eau'),'oppose')
for(const n of [-7,0,7]){
  S.lv.OMB001=n
  assert.equal(factionDe({id:'OMB001',d:{ombre:true,mana:'Pierre'}}).k,'Ombre')
  assert.equal(factionDe({id:'OMB001',mod:'OMB'}).k,'Ombre')
}
console.log('OK · 925 zones, '+cas+' niveaux comparés, '+indirectes+' paires non opposées, biome fixe, possession, neutralité et Ombre')
