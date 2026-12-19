// node duel-villages.cjs chemin/ProvincesE chemin/VillagesH chemin/Session
// Ajouter --sol après le préfixe pour comparer deux instants de chaque rue.
// L'ordre des plans et la position gauche/droite sont indépendants.
'use strict'
const fs=require('node:fs'), path=require('node:path'),assert=require('node:assert/strict')
const {randomInt}=require('node:crypto')
const {pathToFileURL}=require('node:url')

if(process.argv[2]==='--votes'){
 const cle=JSON.parse(fs.readFileSync(process.argv[3],'utf8'))
 const votes=process.argv.slice(4).map(v=>v.toUpperCase().replace(/\s/g,''))
 assert.equal(votes.length,3,'Trois bulletins attendus')
 assert.equal(cle.length,25)
 for(const vote of votes)assert(/^[AB=]{25}$/.test(vote),'25 réponses attendues par lecteur')
 let control=0,gains=0,unanimite=0
 const vus=new Set()
 for(const [i,{id,rang,reponse}] of cle.entries()){
  if(reponse==='='){
   assert(votes.every(v=>v[i]==='='),'Témoin non reconnu. Refaire le test avec un nouveau jury.')
   control++
   continue
  }
  assert(['A','B'].includes(reponse))
  const score=votes.filter(v=>v[i]===reponse).length
  vus.add(id+'_'+rang)
  if(score===3)unanimite++
  else console.log(id,rang,score+'/3')
  gains+=score
 }
 assert.equal(control,1)
 for(const z of require('../Donnees/zones.json').zones)for(const n of [-7,7])assert(vus.has(z.id+'_'+n),z.id)
 console.log('Préférence pour la version candidate',gains+'/72. Unanimité',unanimite+'/24. Témoin reconnu par les trois lecteurs.')
 process.exit(0)
}
const [base,version,prefixe]=process.argv.slice(2).map(p=>path.resolve(p))
const rue=process.argv[5]==='--sol'
const items=[]
for(const {id} of require('../Donnees/zones.json').zones)for(const rang of [-7,7]){
 const nom='_'+id+'_'+rang+(rue?'_sol':'')+'.png'
 const a=base+nom,b=version+nom
 assert(!fs.readFileSync(a).equals(fs.readFileSync(b)),nom)
 if(rue)for(const src of [a,b])assert(fs.existsSync(src.replace(/\.png$/,'_avant.png')),src)
 const flip=randomInt(2)
 items.push({id,rang,vues:flip?[b,a]:[a,b],reponse:flip?'A':'B'})
}
assert.equal(items.length,24)
const temoin=items[randomInt(items.length)]
items.push({...temoin,vues:[temoin.vues[0],temoin.vues[0]],reponse:'='})
for(let i=items.length-1;i>0;i--){
 const j=randomInt(i+1)
 ;[items[i],items[j]]=[items[j],items[i]]
}
async function dessiner(){
 const {chromium}=require('playwright')
 assert(!fs.existsSync(prefixe+'.json'),'Choisir une nouvelle session')
 const b=await chromium.launch({channel:'msedge',headless:true})
 try{
  const p=await b.newPage({viewport:{width:rue?1008:1312,height:rue?2240:1470}})
  await p.goto(pathToFileURL(items[0].vues[0]).href)
  for(let n=0;n<5;n++){
   await p.evaluate(async ({n,vues,rue})=>{
    document.head.innerHTML='<style>body{margin:0;background:#101618;color:white;font:bold 19px system-ui}div{display:flex;gap:4px;height:294px;align-items:center}span{width:40px;text-align:center}img{width:630px;clip-path:polygon(0 17%,40% 17%,40% 6%,100% 6%,100% 88%,0 88%)}</style>'
    if(rue)document.head.innerHTML+='<style>div{height:448px;border-bottom:2px solid white;box-sizing:border-box}section{width:480px;height:442px;overflow:hidden}img{width:480px;height:270px;display:block;margin:-44px 0 0;clip-path:inset(17% 0 2% 0)}</style>'
    const paireImages=src=>rue?'<section><img src="'+src.replace(/\.png$/,'_avant.png')+'"><img src="'+src+'"></section>':'<img src="'+src+'">'
    document.body.innerHTML=vues.map((paire,i)=>'<div><span>'+(5*n+i+1)+'</span>'+paire.map(paireImages).join('')+'</div>').join('')
    await Promise.all([...document.images].map(x=>x.decode()))
   },{n,rue,vues:items.slice(n*5,n*5+5).map(row=>row.vues.map(src=>pathToFileURL(src).href))})
   await p.screenshot({path:prefixe+(n+1)+'.png'})
  }
 }finally{await b.close()}
 fs.writeFileSync(prefixe+'.json',JSON.stringify(items.map(({id,rang,reponse})=>({id,rang,reponse})),null,2))
 console.log(items.map(row=>row.reponse).join(''))
}
dessiner().catch(e=>{console.error(e);process.exitCode=1})
