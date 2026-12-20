// node depouiller-provinces.cjs chemin/Comparatif.cle.json 'AB...' 'AB...' 'AB...'
// Seule la préférence guidée est calculée. Les notes de qualité restent indépendantes.
'use strict'
const assert=require('node:assert/strict')
const fs=require('node:fs')
const plans=require('./etapes-provinces.cjs')
const cle=JSON.parse(fs.readFileSync(process.argv[2],'utf8'))
const votes=process.argv.slice(3).map(v=>v.toUpperCase().replace(/\s/g,''))
assert.equal(votes.length,3,'Trois réponses indépendantes sont attendues')
assert.equal(cle.length,21,'Vingt paires et un témoin sont attendus')
for(const vote of votes)assert(/^[AB=]{21}$/.test(vote),'Chaque réponse doit contenir 21 lettres A, B ou signes =')
const vus=new Set()
let temoins=0,gains=0,unanimes=0
for(const [i,e] of cle.entries()){
 assert.equal(e.numero,i+1)
 assert(['A','B','='].includes(e.coteCandidat))
 if(e.empreintes[0]===e.empreintes[1]){
  assert.equal(e.coteCandidat,'=')
  assert(votes.every(v=>v[i]==='='),'Témoin manqué. Refaire le test avec trois nouveaux lecteurs.')
  temoins++
  continue
 }
 assert.notEqual(e.coteCandidat,'=')
 const id=e.candidat.split('_').slice(-2).join('_')
 assert.equal(e.reference.split('_').slice(-2).join('_'),id,'Paire incohérente')
 assert(!vus.has(id),'Paire en double')
 vus.add(id)
 const points=votes.filter(v=>v[i]===e.coteCandidat).length
 if(points===3)unanimes++
 else console.log(id,points+'/3 en faveur de la nouvelle version')
 gains+=points
}
assert.equal(temoins,1)
assert.deepEqual([...vus].sort(),Object.keys(plans).flatMap(id=>[id+'_-7',id+'_7']).sort())
console.log('Témoin reconnu par les trois lecteurs. Préférence guidée pour la nouvelle version',gains+'/60. Unanimité',unanimes+'/20.')
