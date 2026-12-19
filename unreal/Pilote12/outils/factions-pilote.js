// Générer avec --write, sinon vérifier les fiches versionnées sans les modifier.
'use strict'
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict')
const tv=path.resolve(__dirname,'../../../tv')
const fichier=path.resolve(__dirname,'../Donnees/zones.json')
global.window={}
require(path.join(tv,'lutrin/zones.js'))
const source=fs.readFileSync(path.join(tv,'lutrin/lutrin.js'),'utf8')
const regle=source.match(/^function facZone\(t,o\).*?\}/m)
assert(regle,'Fonction facZone absente, vérifier la version du Lutrin')
const S={niv:[0]}
const faction=new Function('S',regle[0]+';return facZone')(S)
const original=fs.readFileSync(fichier,'utf8')
const textes=require('../Donnees/chroniques.json')
const {zones}=JSON.parse(original)
let sortie=original,nb=0
const vus=new Set()
for(const z of zones){
  const [,,,plus,moins]=window.LUTRIN_ZONES[z.id]||[]
  assert(plus && moins && plus!==moins && !vus.has(z.id),z.id)
  vus.add(z.id)
  const debut=sortie.indexOf('"id": "'+z.id+'"')
  assert(debut>=0)
  const avant=sortie.slice(debut).match(/^"id": "[^"]+",(?:\r?\n   "faction_(?:moins|plus)": "[^"]+",)*/)[0]
  const fin=original.includes('\r\n')?'\r\n':'\n'
  const apres=['"id": "'+z.id+'",','"faction_moins": "'+moins+'",','"faction_plus": "'+plus+'",'].join(fin+'   ')
  let suite=sortie.slice(debut+avant.length)
  const c=textes[z.id]
  if(c){
    assert(c.recit.length>200 && c.paliers.length===5 && new Set(c.paliers).size===5,z.id)
    const bloc=JSON.stringify({recit:c.recit,paliers:c.paliers},null,1).slice(3,-2).replace(/\n/g,fin+'  ')
    suite=suite.replace(/"recit": [^\n]*\n   "paliers": \[[^\]]*\]/,()=>bloc)
  }
  sortie=sortie.slice(0,debut)+apres+suite
}
assert.equal(vus.size,12)
for(const z of JSON.parse(sortie).zones){
  assert(z.recit && z.paliers.length===5 && !z.paliers.some(p=>p.includes('sol noirci, crevasses')),z.id)
  const info=window.LUTRIN_ZONES[z.id]
  for(let n=-7;n<=7;n++){
    S.niv[0]=n
    const attendu=faction({i:0,choix:[info[3],info[4]]})
    assert.equal(n<0?z.faction_moins:n>0?z.faction_plus:'Neutre',attendu,z.id+' '+n)
    nb++
  }
  for(const nom of ['masque',...['m7','m4','p0','p4','p7'].flatMap(k=>['relief_'+k,'couleur_'+k])]){
    const png=fs.readFileSync(path.join(path.dirname(fichier),z.id,nom+'.png'))
    assert(png.readUInt32BE(16)===z.n && png.readUInt32BE(20)===z.n,z.id+'/'+nom)
  }
}
if(process.argv.includes('--write'))fs.writeFileSync(fichier,sortie)
else assert(sortie===original,'Fiches périmées. Relancer avec --write')
console.log(vus.size+' tuiles, '+nb+' niveaux conformes au Lutrin, '+vus.size*11+' grilles vérifiées')
