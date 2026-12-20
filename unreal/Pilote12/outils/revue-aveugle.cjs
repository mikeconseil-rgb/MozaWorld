// node revue-aveugle.cjs dossier/DixB dossier/LotB
// Dépendance de développement facultative : Playwright et Microsoft Edge.
'use strict'
const fs=require('node:fs')
const path=require('node:path')
const {pathToFileURL}=require('node:url')
const {randomInt}=require('node:crypto')
const assert=require('node:assert/strict')
const {chromium}=require('playwright')
const plans=require('./etapes-provinces.cjs')
const prefixe=path.resolve(process.argv[2]), sortie=path.resolve(process.argv[3])
const village=process.argv.includes('--village')
const ids=village?require('../Donnees/zones.json').zones.map(z=>z.id):Object.keys(plans)
const lignes=[]
for(const id of ids)for(const signe of ['-','']){
 const fichier=n=>prefixe+'_'+id+'_'+signe+n+'.png'
 for(const n of (village?[1,4,7,'7_sol','7_sol_avant']:[1,4,7,'7_sol'])){
  const b=fs.readFileSync(fichier(n))
  assert(b.readUInt32BE(0)===0x89504e47 && b.readUInt32BE(16)*9===b.readUInt32BE(20)*16 &&
   b.subarray(-8,-4).toString()==='IEND',fichier(n))
 }
 lignes.push({id,signe:signe||'+',vues:(village?[7,'7_sol_avant','7_sol']:[4,7,'7_sol']).map(n=>pathToFileURL(fichier(n)).href)})
}
assert.equal(lignes.length,village?24:20)
for(let i=lignes.length-1;i>0;i--){
 const j=randomInt(i+1)
 ;[lignes[i],lignes[j]]=[lignes[j],lignes[i]]
}
async function produire(){
 const navigateur=await chromium.launch({channel:'msedge',headless:true})
 try{
  const page=await navigateur.newPage({viewport:{width:1500,height:1080}})
  // L'interface Unreal est masquée. Seuls les PNG sont destinés au jury.
  await page.goto(lignes[0].vues[0])
  for(let lot=0;lot<lignes.length/4;lot++){
   await page.evaluate(async ({lot,lignes})=>{
    document.head.innerHTML='<style>body{margin:0;background:#151418;color:white;font:bold 22px system-ui}div{display:flex;align-items:center;height:270px}span{width:48px;text-align:center}img{width:484px;clip-path:polygon(0 17%,40% 17%,40% 0,100% 0,100% 89%,0 89%)}</style>'
    document.body.innerHTML=lignes.map(({vues},i)=>'<div><span>'+(4*lot+i+1)+'</span>'+vues.map(url=>'<img src="'+url+'">').join('')+'</div>').join('')
    await Promise.all([...document.images].map(x=>x.decode()))
   },{lot,lignes:lignes.slice(4*lot,4*lot+4)})
   await page.screenshot({path:sortie+(lot+1)+'.png'})
  }
  fs.writeFileSync(sortie+'-cle.json',JSON.stringify(lignes.map(({id,signe},i)=>[i+1,id,signe]),null,2))
 }finally{await navigateur.close()}
}
produire().catch(e=>{console.error(e);process.exitCode=1})
