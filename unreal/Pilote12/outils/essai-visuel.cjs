// node essai-visuel.cjs dossier-des-rendus [protocole.json] [nom-de-sortie]
'use strict'
const fs=require('node:fs'),path=require('node:path'),crypto=require('node:crypto')
const dir=path.resolve(process.argv[2])
const name=process.argv[4]||'Essai'
const cases=process.argv[3]&&process.argv[3]!=='-'?JSON.parse(fs.readFileSync(process.argv[3],'utf8')):[
 ['Quel chantier évoque le mieux la pêche au récif ?','Terroirs_RES122_4','MozaWorld_RES122_4'],
 ['Quel quartier évoque le mieux un port de pêche à maturité ?','Terroirs_RES122_7','MozaWorld_RES122_7'],
 ['Où reconnaît-on le mieux un atelier de teinture pourpre ?','Terroirs_ANT_7','MozaWorld_ANT_7'],
 ['Sur les cases vertes, où lit-on le mieux un arbre ET le sens du trajet ?','Plateau6','Lutrin7'],
 ['Où distingue-t-on le mieux le gardien au pied du pont ?','MozaWorld_CIT_7','MozaWorld_CIT_7'],
 ['Quelle tenue évoque le mieux le métier d’arpenteur ?','Habit_10','Insignes_10']
]
const check=require('node:assert/strict')
check(/^[\w-]+$/.test(name))
check(cases.length>=2)
const safe=s=>String(s).replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;')
// Première lecture sans indice. Seul l'organisateur consulte la clé.
const libres=[],key=[], rows=cases.map(([q,a,b],i)=>{
 const hash=f=>{
  check(/^[\w-]+$/.test(f))
  return crypto.createHash('sha256').update(fs.readFileSync(path.join(dir,f+'.png'))).digest('hex')
 }
 const x=hash(a),y=hash(b)
 const flip=crypto.randomInt(2)
 if(x!==y)libres.push({numero:i+1,fichier:b})
 key.push({numero:i+1,reference:a,candidat:b,empreintes:[x,y],coteCandidat:x===y?'=':flip?'A':'B'})
 return '<section><h2>'+(i+1)+'. '+safe(q)+'</h2><div>'+ (flip?[b,a]:[a,b]).map((f,j)=>'<figure><img alt="Vue '+(j?'B':'A')+'" src="'+f+'.png"><b>'+(j?'B':'A')+'</b></figure>').join('')+'</div></section>'
})
check(key.some(k=>k.coteCandidat==='='),'Inclure un témoin identique')
check(key.some(k=>k.coteCandidat!=='='),'Ajouter une comparaison réelle')
const page='<!doctype html><html lang="fr"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>Essai visuel</title><style>body{background:#151820;color:#ffeacc;font:16px system-ui;margin:12px}section{break-inside:avoid}h2{font-size:17px;margin:.7rem 0}div{display:grid;grid-template-columns:1fr 1fr;gap:10px}figure{margin:0;position:relative;overflow:hidden;aspect-ratio:16/7}img{width:100%;display:block;transform:translateY(-16%)}b{position:absolute;top:3px;left:3px;background:#111e;padding:3px 9px}</style><p>Choisir A, B ou égalité. Citer un indice visible et signaler toute perte de lisibilité.</p>'+rows.join('')+'</html>'
for(let i=libres.length-1;i>0;i--){
 const j=crypto.randomInt(i+1)
 ;[libres[i],libres[j]]=[libres[j],libres[i]]
}
const libre=page.split('<p>')[0]+'<style>figure{max-width:840px;margin:auto}h2{text-align:center}</style><p>Que reconnaissez-vous ? Donner une seule interprétation par image et l’indice décisif. Répondre « indéterminé » si nécessaire.</p>'+libres.map(({numero,fichier},i)=>{
 key[numero-1].lecture=i+1
 return '<section><h2>Vue '+(i+1)+'</h2><figure><img alt="Vue '+(i+1)+'" src="'+fichier+'.png"></figure></section>'
}).join('')+'</html>'
const base=path.join(dir,name)
for(const ext of ['.cle.json','.html','.libre.html'])check(!fs.existsSync(base+ext),'Choisir un nouveau nom de sortie')
fs.writeFileSync(base+'.cle.json',JSON.stringify(key,null,2))
fs.writeFileSync(base+'.html',page)
fs.writeFileSync(base+'.libre.html',libre)
console.log(rows.length+' paires préparées')
