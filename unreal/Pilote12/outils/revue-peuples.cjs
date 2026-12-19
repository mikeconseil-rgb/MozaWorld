// Produit la planche de contrôle à partir des captures brutes du moteur.
// node unreal/Pilote12/outils/revue-peuples.cjs chemin/vers/Serie
'use strict'
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict')
const zones=require('../Donnees/zones.json').zones
const peuples=require('../../../tv/src/peuples.json')
const prefixe=path.resolve(process.argv[2])
const journal=process.argv[3] && fs.readFileSync(process.argv[3],'utf8')
if(journal)assert(!/Fatal error|: Error:|missing usage flag/i.test(journal),'Erreur du moteur dans le journal')
const etapes=require('./etapes-metiers.cjs')
const provinces=require('./etapes-provinces.cjs')
assert.deepEqual(Object.keys(provinces).sort(),zones.filter(z=>!etapes[z.id]).map(z=>z.id).sort())
for(const z of zones)if(provinces[z.id]){
 const plans=provinces[z.id]
 assert.deepEqual(Object.keys(plans).sort(),[z.faction_moins,z.faction_plus].sort(),z.id)
 for(const titres of Object.values(plans)){
  assert.equal(titres.length,7,z.id)
  assert.equal(new Set(titres).size,7,z.id)
  assert(titres.every(t=>t.trim()),z.id)
 }
}
const pierre={
 ANT:['Pilotis des lucioles','Logis du péage','Ogre arpenteur','Nasses de Vespérine','Maison des contrebandiers','Galerie des commis','Ruche de la reine'],
 RES122:['Mâchoires de pierre','Halle du quai','Ogre arpenteur','Pesée des branches','Maison des plongeurs','Arches de la pénurie','Balance du corail']
}
const rangs=['Site libre','Porte','Logis et ateliers','Gardien','Beffroi','Maison haute','Passerelle','Monument']
const noms=new Set(),hashes=new Map(),images={}
const figures={Feu:'Phénix de Sainte-Orme',Glace:'Ours de convoi',Eau:'Crabe aux vannes',Vent:'Fée des caps',Pierre:'Ogre arpenteur',Sève:'Ent fruitier'}
const indice=process.argv.indexOf('--reference')
const reference=indice<0?null:path.resolve(process.argv[indice+1])
function ancien(z,n){
 if(!reference)return
 assert.equal(path.dirname(reference),path.dirname(prefixe),'Placer les versions ensemble')
 const f=reference+'_'+z.id+'_'+n+'.png'
 assert.equal(fs.readFileSync(f).subarray(-8,-4).toString(),'IEND',f)
 return encodeURIComponent(path.basename(f))
}
const village=process.argv.includes('--village')
function entree(z,n,avant=false){
 if(!process.argv[6]||(!village&&!provinces[z.id])||Math.abs(n)!==7)return
 const f=path.resolve(process.argv[6])+'_'+z.id+'_'+n+(avant?'_sol_avant.png':'_sol.png')
 assert.equal(path.dirname(f),path.dirname(prefixe),'Placer les entrées à côté des vues hautes')
 const photo=fs.readFileSync(f)
 assert.equal(photo.subarray(-8,-4).toString(),'IEND',f)
 if(avant)assert(!photo.equals(fs.readFileSync(f.replace(/_avant\.png$/,'.png'))),'Vues de rue identiques '+f)
 return encodeURIComponent(path.basename(f))
}
function portrait(z,n,cle){
 if(!process.argv[5]||process.argv[5]==='-'||Math.abs(n)<3)return
 const f=path.resolve(process.argv[5])+'_'+z.id+'_'+Math.sign(n)*7+'.png'
 assert.equal(path.dirname(f),path.dirname(prefixe),'Placer les séries ensemble')
 assert(fs.readFileSync(f).subarray(-8,-4).toString()==='IEND',f)
 const avant=f.slice(0,-4)+'_avant.png'
 const paire=fs.existsSync(avant)
 if(paire)assert(!fs.readFileSync(f).equals(fs.readFileSync(avant)),'Deux poses identiques '+f)
 return {src:encodeURIComponent(path.basename(f)),nom:figures[cle],avant:paire?encodeURIComponent(path.basename(avant)):null}
}
for(const z of zones){
 images[z.id]=[]
 for(let n=-7;n<=7;n++){
  const nom=prefixe+'_'+z.id+'_'+n+'.png'
  const b=fs.readFileSync(nom)
  assert(b.readUInt32BE(0)===0x89504e47&&b.readUInt32BE(16)>=640&&b.subarray(-8,-4).toString()==='IEND',nom)
  const hash=require('node:crypto').createHash('sha256').update(b).digest('hex')
  assert(!hashes.has(hash),'Captures identiques '+nom+' et '+hashes.get(hash))
  hashes.set(hash,nom)
  const cle=n<0?z.faction_moins:z.faction_plus
  if(journal){
   assert(journal.includes('FACTION '+z.id+' '+n+' '+(n?cle:'Neutre')), 'Faction inattendue '+nom)
   if(Math.abs(n)===3)assert(new RegExp('GARDIEN '+z.id+' '+cle+' [1-9][0-9]* [1-9][0-9]* [1-9][0-9]*').test(journal),'Gardien incomplet '+nom)
   if(n)assert(new RegExp('QUARTIER '+z.id+' '+cle+' '+Math.abs(n)+' faces=[1-9]').test(journal),'Géométrie manquante '+nom)
  }
  if(village&&journal&&n&&Math.abs(n)!==3){
   const rang=Math.abs(n)
   assert(journal.includes('ARTISAN '+z.id+' '+cle+' '+rang+'\n')||journal.includes('ARTISAN '+z.id+' '+cle+' '+rang+'\r'), 'Artisan absent '+nom)
   const emprise=journal.match(new RegExp('HABITAT '+z.id+' '+cle+' '+rang+' ([0-9.]+)'))
   assert(emprise&&Number(emprise[1])>=12&&Number(emprise[1])<=34,'Habitat hors du quartier '+nom)
  }
  if(n)noms.add(cle)
  images[z.id].push({src:encodeURIComponent(path.basename(nom)),niveau:n,ancien:ancien(z,n),sol:entree(z,n),avant:village?entree(z,n,true):null,gardien:portrait(z,n,cle),nom:n?peuples[cle].nom:'Neutre',rang:village&&n<0&&pierre[z.id]?pierre[z.id][-n-1]:n&&provinces[z.id]?provinces[z.id][cle][Math.abs(n)-1]:n&&cle==='Eau'&&etapes[z.id]?etapes[z.id][Math.abs(n)+1]:Math.abs(n)===5&&cle==='Eau'?'Écluse':rangs[Math.abs(n)]})
 }
}
assert.equal(noms.size,6)
const tenues={}
if(process.argv[4]){
 const dossier=path.resolve(process.argv[4])
 assert.equal(path.dirname(dossier),path.dirname(prefixe),'Placer les deux séries ensemble')
 for(const [g,cle] of ['Glace','Feu','Pierre','Eau','Vent','Sève','Neutre'].entries()){
  const nom=peuples[cle]?.nom||'Neutre'
  tenues[nom]=Array.from({length:4},(_,i)=>{
   const f=dossier+'_'+String(g*4+i).padStart(2,'0')+'.png'
   assert(fs.readFileSync(f).subarray(-8,-4).toString()==='IEND',f)
   return encodeURIComponent(path.basename(f))
  })
 }
}
const contenu=`<!doctype html><html lang="fr"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>MozaWorld · Les six peuples</title>
<style>
body{margin:0 auto;padding:3vw;max-width:1300px;background:#101619;color:#f7ebcd;font:16px/1.5 system-ui}h1{font:2rem Georgia}select,button{border:1px solid #776647;padding:.5rem;background:#1e282b;color:inherit;font:inherit;max-width:100%;cursor:pointer}button[aria-pressed=true]{background:#f3c780;color:#171c22}img{width:100%;display:block}#pas{display:flex;flex-wrap:wrap;gap:.25rem;margin:1rem 0}article,aside,#entrees{display:grid;grid-template-columns:1fr 1fr;gap:1vw}section div{display:grid;grid-template-columns:repeat(auto-fit,minmax(205px,1fr));gap:.6rem}h2{font-size:1rem}p{color:#a5c8bd}a{color:inherit}@media(max-width:800px){article,aside,#entrees{display:block}}</style>
<h1>Les quartiers de la Grande Rupture</h1>
<select aria-label="Zone" id="zone"></select> <label><input type="checkbox" id="duel"> Comparer les deux factions au même rang</label><nav id="pas"></nav><article></article><div id="entrees"></div><section></section><aside></aside>
<details id="atlas"><summary>Parcourir les quartiers à −7 et +7</summary><div></div></details>
<style>
details{margin-top:2rem;border-top:1px solid #776647;padding-top:1rem}
summary{cursor:pointer;color:#f3c780;font-weight:bold}
#atlas h3{margin:2rem 0 .4rem;font:1.35rem Georgia}
#atlas figure{margin:0;display:grid;gap:.65rem;grid-template-columns:repeat(auto-fit,minmax(min(100%,345px),1fr))}
#atlas button{text-align:left;padding:0;border:0;background:#182227}
#atlas span{display:block;padding:.6rem}
#atlas button:is(:hover,:focus-visible){outline:2px solid #f3c780}
</style>
<p>Comparer deux étapes consécutives avec les flèches du clavier. Cliquer sur une vue pour ouvrir la capture originale. Les images sont produites par le pilote Unreal. Deux fichiers différents ne garantissent pas une transformation perceptible.</p>
<script>
const tenues=${JSON.stringify(tenues).replaceAll('<','\\u003c')}
const images=${JSON.stringify(images).replaceAll('<','\\u003c')}
const liste=document.querySelector('select'),pas=document.querySelector('nav'),cadre=document.querySelector('article')
for(const [id,nom] of ${JSON.stringify(zones.map(z=>[z.id,z.nom])).replaceAll('<','\\u003c')})liste.add(new Option(nom,id))
const duel=document.querySelector('#duel')
duel.onchange=()=>voir(n)
let n=7
function voir(i){
 const entrees=document.querySelector('#entrees')
 entrees.replaceChildren()
 n=Math.max(-7,Math.min(7,i))
 const habits=document.querySelector('section')
 habits.replaceChildren()
 const nom=images[liste.value][n+7].nom
 if(tenues[nom]){
  const titre=document.createElement('h2'),galerie=document.createElement('div')
  titre.textContent='Tenues · '+nom
  habits.append(titre,galerie)
  tenues[nom].forEach((src,i)=>{
   const a=document.createElement('a'),img=new Image()
   a.href=img.src=src;img.alt=['Michaël de face','Michaël de dos','Arnaud de face','Arnaud de dos'][i]
   a.append(img,img.alt);galerie.append(a)
  })
 }
 const faune=document.querySelector('aside')
 faune.replaceChildren()
 const signes=duel.checked&&n?[-Math.abs(n),Math.abs(n)]:[n]
 for(const signe of signes){
  const animal=images[liste.value][signe+7].gardien
  if(!animal)continue
  const a=document.createElement('a'),img=new Image(),h=document.createElement('h2')
  h.textContent=animal.nom+' · Vue au rang '+(signe>0?'+7':'−7')
  const fiche=document.createElement('div')
  a.href=img.src=animal.src;img.alt=animal.nom;a.append(img);fiche.append(h,a)
  if(animal.avant){
   const bouton=document.createElement('button')
   bouton.textContent='Voir l’autre pose'
   bouton.setAttribute('aria-pressed','false')
   bouton.onclick=()=>{
    const avant=bouton.getAttribute('aria-pressed')==='false'
    bouton.setAttribute('aria-pressed',String(avant))
    a.href=img.src=avant?animal.avant:animal.src
   }
   fiche.append(bouton)
  }
  faune.append(fiche)
 }
 cadre.replaceChildren()
 for(const b of pas.children)b.setAttribute('aria-pressed',Number(b.value)===n)
 for(const k of duel.checked&&n?[-Math.abs(n),Math.abs(n)]:n<0?[n+1,n]:n>0?[n-1,n]:[0]){
  const z=images[liste.value][k+7],a=document.createElement('a'),h=document.createElement('h2'),img=new Image()
  h.textContent=(k>0?'+':'')+k+' · '+z.nom+' · '+z.rang
  a.href=img.src=z.src;img.alt=h.textContent;a.append(h,img)
  if(z.ancien){
   const bloc=document.createElement('div'),version=document.createElement('button')
   version.textContent='Voir la version précédente'
   version.setAttribute('aria-pressed','false')
   version.onclick=()=>{
    const ancien=version.getAttribute('aria-pressed')==='false'
    version.setAttribute('aria-pressed',String(ancien))
    version.textContent=ancien?'Revenir à la refonte':'Voir la version précédente'
    h.textContent=(k>0?'+':'')+k+' · '+z.nom+' · '+(ancien?'Avant la refonte':z.rang)
    a.href=img.src=ancien?z.ancien:z.src
    img.alt=h.textContent
   }
   bloc.append(a,version);cadre.append(bloc)
  }else cadre.append(a)
  if(z.sol){
   const lien=document.createElement('a'),vue=new Image(),titre=document.createElement('h2')
   titre.textContent='Entrée · '+z.nom
   lien.href=vue.src=z.sol;vue.alt=titre.textContent;lien.append(titre,vue);const panneau=document.createElement('div')
   panneau.append(lien);entrees.append(panneau)
   if(z.avant){
    const geste=document.createElement('button')
    geste.textContent='Revoir le geste précédent'
    geste.setAttribute('aria-pressed','false')
    geste.onclick=()=>{
     const precedent=geste.getAttribute('aria-pressed')==='false'
     geste.setAttribute('aria-pressed',String(precedent))
     geste.textContent=precedent?'Montrer le geste suivant':'Revoir le geste précédent'
     lien.href=vue.src=precedent?z.avant:z.sol
    }
    panneau.append(geste)
   }
  }
 }
}
for(let i=-7;i<=7;i++){const b=document.createElement('button');b.value=i;b.textContent=(i>0?'+':'')+i;b.onclick=()=>voir(i);pas.append(b)}
const atlas=document.querySelector('#atlas')
atlas.ontoggle=()=>{
 const cible=atlas.querySelector('div')
 if(!atlas.open||cible.childElementCount)return
 for(const ligne of liste.options){
  const paire=images[ligne.value]
  if(!paire[0].sol)continue
  const titre=document.createElement('h3'),figure=document.createElement('figure')
  titre.textContent=ligne.text
  cible.append(titre,figure)
  for(const vue of [paire[0],paire[14]]){
   const bouton=document.createElement('button'),photo=new Image(),legende=document.createElement('span')
   legende.textContent=(vue.niveau<0?'−7':'+7')+' · '+vue.nom+' · '+vue.rang
   photo.loading='lazy';photo.src=vue.src;photo.alt=ligne.text
   bouton.append(photo,legende)
   bouton.onclick=()=>{
    liste.value=ligne.value;duel.checked=true;voir(7);liste.focus();liste.scrollIntoView({block:'start'})
   }
   figure.append(bouton)
  }
 }
}
atlas.hidden=!Object.values(images).some(paire=>paire[0].sol)
liste.onchange=()=>voir(n)
document.onkeydown=e=>{if(e.target!==liste&&['ArrowLeft','ArrowRight'].includes(e.key))voir(n+(e.key==='ArrowRight'?1:-1))}
voir(7)
</script></html>`
fs.writeFileSync(prefixe+'.html',contenu)
console.log(hashes.size+' captures distinctes, '+noms.size+' peuples, '+zones.length+' zones')
