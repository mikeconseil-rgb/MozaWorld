// Depuis le dossier contenant les captures -MzMetiers, -MzCostumes et LzCapture.
// Les noms d'entrée et le protocole sont documentés dans DIAGNOSTIC-VISUEL.md.
'use strict'
const path=require('node:path'),fs=require('node:fs'),assert=require('node:assert/strict')
const dir=path.resolve(process.argv[2])
const items=[],images=new Set()
function check(name){
 const f=path.join(dir,name+'.png')
 const b=fs.readFileSync(f)
 assert(b.readUInt32BE()===0x89504e47 && b.subarray(-8,-4).toString()==='IEND',f)
 images.add(name)
 return name
}
const etapes=require('./etapes-metiers.cjs')
for(const [id,titres] of Object.entries(etapes)){
 const pages=titres.map((t,i)=>{
  const suffixe=id+'_'+(i-1),actuel=check('Pilotes_'+suffixe)
  return {t:(i>1?'+':'')+(i-1)+' · '+t,photos:[['Vue d’ensemble',actuel],['À l’entrée',check(actuel+'_sol')],['Avant la refonte',check('MozaWorld_'+suffixe)]]}
 })
 items.push({nom:id==='ANT'?'Exarchat':'Cezo',pages})
}
items.push({nom:'Lutrin',pages:[
 {t:'Arbres et trajets',photos:[['Avant',check('Lutrin7')],['Après',check('Bifurcations')],...(fs.existsSync(path.join(dir,'Routes.png'))?[['Étape intermédiaire',check('Routes')]]:[]),['Vue rapprochée',check('ZoomB')]]},
 {t:'Isoler les deux changements',photos:[['Arbres seuls',check('Feuillage')],['Trajets seuls',check('Courbes')],['Ensemble',check('Bifurcations')]]}
]})
items.push({nom:'Arpenteurs',pages:['Michaël de face','Michaël de dos','Arnaud de face','Arnaud de dos'].map((t,i)=>{
 const code=String(8+i).padStart(2,'0')
 return {t,photos:[['Avant',check('Insignes_'+code)],['Après',check('Jalons_'+code)]]}
})})
const visee=fs.readdirSync(dir).filter(f=>/^Visee_\d+\.png$/.test(f)).sort()
if(visee.length)items.push({nom:'Visée',pages:visee.map((f,i)=>({t:'Angle '+(i+1),photos:[['Arnaud',check(f.slice(0,-4))]]}))})
const page=`<!doctype html><html lang="fr"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>MozaWorld · Les métiers</title>
<style>
*{box-sizing:border-box}body{max-width:1560px;margin:auto;background:#10191e;color:#f8efd7;font:16px/1.55 system-ui;padding:3vw}small{letter-spacing:.17em;color:#b5c7c7}h1{font:clamp(28px,4vw,60px) Georgia;margin:.3em 0}h2{font:26px Georgia}nav,header{display:flex;gap:6px;flex-wrap:wrap;margin:16px 0}button{font:inherit;border:1px solid #41606b;background:#152931;color:inherit;padding:8px 15px;cursor:pointer;border-radius:5px}button[aria-pressed=true]{background:#edc57e;color:#15212c}main{display:grid;gap:18px;grid-template-columns:1fr 1fr}a{color:#dee8e7;text-decoration:none}main a:only-child{grid-column:1/-1}img{width:100%;display:block;border-radius:5px;margin:8px 0}p{color:#b5c7c7}@media(max-width:760px){main{grid-template-columns:1fr}}
</style>
<small>MOZAWORLD / UNREAL</small><h1>Les métiers de la Grande Rupture</h1>
<header></header><nav></nav><h2></h2><main></main>
<p>Les flèches du clavier changent de vue. Cliquer sur une capture ouvre l’image originale. Le rang −1 montre la faction opposée. Au rang 0, le quartier est libre.</p>
<script>
const items=${JSON.stringify(items)},el=s=>document.querySelector(s)
let g=0,n=8
function choix(sel,titres,actif,action){
 const bloc=el(sel)
 bloc.replaceChildren()
 titres.forEach((label,i)=>{
  const b=document.createElement('button')
  b.textContent=label
  b.setAttribute('aria-pressed',String(i===actif))
  b.onclick=()=>{action(i);bloc.children[i].focus({preventScroll:true})}
  bloc.append(b)
 })
}
function voir(){
 const groupe=items[g],p=groupe.pages[n]
 choix('header',items.map(x=>x.nom),g,i=>{n=i<2?(g<2?n:8):0;g=i;voir()})
 choix('nav',groupe.pages.map((x,i)=>g<2?x.t.split(' · ')[0]:x.t),n,i=>{n=i;voir()})
 el('h2').textContent=p.t
 el('main').replaceChildren()
 for(const [nom,f] of p.photos){
  const a=document.createElement('a'),img=new Image()
  img.alt=groupe.nom+' · '+p.t+' · '+nom
  a.href=img.src=f+'.png';a.append(nom,img);el('main').append(a)
 }
}
document.onkeydown=e=>{
 if(e.key==='ArrowRight'||e.key==='ArrowLeft'){
  n=Math.max(0,Math.min(items[g].pages.length-1,n+(e.key==='ArrowRight'?1:-1)));voir()
 }
}
voir()
</script></html>`
fs.writeFileSync(path.join(dir,'Metiers.html'),page)
console.log(images.size+' captures contrôlées')
