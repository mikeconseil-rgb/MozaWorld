// Les clés historiques servent au mana, à l’équilibre et aux sauvegardes.
'use strict'
const fs=require('node:fs'),assert=require('node:assert/strict'),path=require('node:path')
const peuples=require('../src/peuples.json')
const couleurs={Feu:'e0643a',Pierre:'c4407e',Vent:'b9a6f0',Glace:'8fd0f5',Eau:'2f8fd0','Sève':'62b544'}
const texte=s=>{assert(typeof s==='string'&&s.trim()&&!/[<>]/.test(s));return 'TEXT('+JSON.stringify(s)+')'}
const cles=Object.keys(couleurs)
assert.deepEqual(Object.keys(peuples).sort(),cles.slice().sort())
const uniques=new Set()
const lignes=cles.map(k=>{
 const p=peuples[k]
 for(const s of [p.nom,p.dev,p.terre,p.recit,p.choix,p.batiment,...Object.values(p.ordres)]){
  texte(s);assert(!uniques.has(s),k+' contenu répété '+s);uniques.add(s)
 }
 const ordres=['RES','ANT','DON','attaque','purifier'].map(id=>texte(p.ordres[id]))
 return '\t\t{ '+texte(k)+', '+texte(p.nom)+', Hex('+texte(couleurs[k])+'), '+texte(p.terre+' · '+p.dev)+', '+ordres.join(', ')+' },'
})
const fichier=path.resolve(__dirname,'../../unreal/Pilote12/MozaPilote/Source/MozaPilote/Lutrin/LzPeuples.inl')
const contenu='// Généré par tv/tools/peuples.cjs depuis tv/src/peuples.json\n'+lignes.join('\n')+'\n'
if(process.argv.includes('--check'))assert.equal(fs.readFileSync(fichier,'utf8').replace(/\r\n/g,'\n'),contenu,'Relancer node tv/tools/peuples.cjs')
else fs.writeFileSync(fichier,contenu)
console.log('Six peuples et trente ordres vérifiés')
