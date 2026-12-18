'use strict'
// Les observateurs répondent librement. L'organisateur code ensuite les
// réponses à partir des critères fixés avant la séance, sans déplacer le seuil.
const assert=require('node:assert/strict')
const fs=require('node:fs')
const data=JSON.parse(fs.readFileSync(process.argv[2],'utf8'))
const resultats=new Map()
for(const t of data.epreuves){
 assert(!resultats.has(t.id)&&t.id&&t.critere,'Critère absent ou répété')
 assert.equal(t.reponses.length,3,t.id)
 const total=t.reponses.reduce((n,[texte,ok])=>{
  assert(texte.trim()&&typeof ok==='boolean',t.id)
  return n+Number(ok)
 },0)
 resultats.set(t.id,total)
 console.log(t.id+' · '+total+'/3 · '+(total===3?'reconnu':'à revoir'))
}
let alertes=0
for(const [a,b] of data.progressions){
 assert(resultats.has(a)&&resultats.has(b),'Étape manquante')
 if(resultats.get(b)<resultats.get(a)){
  console.log('Régression de lecture · '+a+' → '+b)
  alertes++
 }
}
if(process.argv.includes('--strict')&&(alertes||[...resultats.values()].some(n=>n<3)))process.exitCode=1
