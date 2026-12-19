// Lire les parcelles du générateur lui-même, sans copie du plan en JavaScript.
// Ce contrôle des centres complète le calcul des sommets dans MzQuartier.inl.
'use strict'
const fs=require('node:fs')
const path=require('node:path')
const assert=require('node:assert/strict')
const {zones}=require('../Donnees/zones.json')
const source=fs.readFileSync(path.resolve(__dirname,'../MozaPilote/Source/MozaPilote/MzHabitats.inl'),'utf8')
const table=source.match(/FVector2D\s+Lots\[12\]\[10\]\s*=\s*\{([\s\S]*?)\};/)
assert(table,'Table de parcelles introuvable')
const lignes=table[1].split(/\r?\n/).filter(l=>l.includes('{'))
assert.equal(lignes.length,zones.length,'Un plan par zone')
const plans=new Set()
let mini=Infinity,maxi=0,n=0
function signature(points,sens){
 return points.map(([x,y])=>[sens*x,y].join(',')).sort().join('|')
}
function verifier(points,nom){
 assert.equal(points.length,10,nom)
 // Détecter aussi deux rangées identiques réordonnées ou retournées.
 const cle=[signature(points,1),signature(points,-1)].sort()[0]
 assert(!plans.has(cle),'Plan répété ou inversé pour '+nom)
 plans.add(cle)
 for(const [i,[x,y]] of points.entries()){
  const rayon=Math.hypot(x,y)
  assert(rayon<=28,nom+' hors emprise, maison '+(i+1))
  assert(y>-18||Math.abs(x)>=10,nom+' entrée obstruée, maison '+(i+1))
  maxi=Math.max(maxi,rayon)
  for(let j=0;j<i;j++){
   const d=Math.hypot(x-points[j][0],y-points[j][1])
   assert(d>=7.5,nom+' maisons trop proches '+(j+1)+' et '+(i+1))
   mini=Math.min(mini,d)
   n++
  }
 }
}
for(const ligne of lignes){
 const nom=ligne.split('//').at(-1).trim()
 const points=[...ligne.matchAll(/\{\s*(-?\d+\.?\d*)\s*,\s*(-?\d+\.?\d*)\s*\}/g)].map(m=>[Number(m[1]),Number(m[2])])
 verifier(points,nom)
 if(nom.startsWith('Maulu')){
  const verger=points.map(([x,y])=>[-x,y])
  const changements=[...source.matchAll(/if\(Numero==(\d+)\)Lot=FVector2D\((-?\d+\.?\d*),(-?\d+\.?\d*)\);/g)]
  assert.equal(changements.length,2,'Parcelles du verger de Maulu')
  for(const [,index,x,y] of changements)verger[Number(index)]=[Number(x),Number(y)]
  verifier(verger,nom+' verger')
 }
}
console.log(plans.size+' plans distincts, '+n+' paires, distance minimale '+mini.toFixed(2)+' m, rayon maximal des centres '+maxi.toFixed(2)+' m')
