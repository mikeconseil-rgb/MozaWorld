// node bilan-quartiers.cjs chemin/MozaWorld.log
// Comparer les rangs entre lieux d'un même peuple, sans confondre nombre de
// triangles et identité visuelle. Les gardiens sont des maillages séparés.
'use strict'
const fs=require('node:fs'),assert=require('node:assert/strict')
const {zones}=require('../Donnees/zones.json')
const journal=fs.readFileSync(process.argv[2],'utf8'),vus=new Map()
for(const [,zone,peuple,rang,faces] of journal.matchAll(/QUARTIER (\S+) (\S+) (\d+) faces=(\d+)/gu)){
 const id=[zone,peuple,rang].join('/')
 assert(!vus.has(id),'Doublon '+id)
 assert(Number(faces)>0,'Géométrie vide '+id)
 vus.set(id,Number(faces))
}
const paires=zones.flatMap(z=>[z.faction_moins,z.faction_plus].map(p=>[z.id,p]))
assert.equal(vus.size,paires.length*7,'Série incomplète ou étrangère au pilote')
for(let n=1;n<=7;n++){
 const groupes=new Map()
 for(const [zone,p] of paires){
  const id=[zone,p,n].join('/')
  assert(vus.has(id),'Rang manquant '+id)
  const groupe=p+' / '+vus.get(id)
  if(!groupes.has(groupe))groupes.set(groupe,[])
  groupes.get(groupe).push(zone)
 }
 const memes=[...groupes.values()].filter(g=>g.length>1)
 console.log('Rang '+n+' · '+memes.flat().length+'/'+paires.length+' ajouts de même taille au sein du même peuple')
 if(process.argv.includes('--detail'))for(const [g,ids] of groupes)if(ids.length>1)console.log(g+' triangles · '+ids.join(', '))
}
console.log('Indicateur de réemploi uniquement. Vérifier les formes et le parcours en jeu.')
