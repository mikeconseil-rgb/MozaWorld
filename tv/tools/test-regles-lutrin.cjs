// À exécuter depuis la racine du dépôt avec Node.js, sans installation.
// Diagnostic en mémoire. Seuls les effets visuels, le son, la mutation de prise
// et le contexte du joueur sont simulés. Les règles proviennent de lutrin.js.
// Les bornes des blocs sont vérifiées à chaque exécution.
const lines = require('node:fs').readFileSync('tv/lutrin/lutrin.js','utf8').split(/\r?\n/)
function bloc(debut,fin) {
  const i=lines.findIndex(s=>s.startsWith(debut))
  const j=lines.findIndex((s,k)=>k>i&&s.startsWith(fin))
  if(i<0||j<0) throw Error('Bornes du moteur modifiées, revoir '+debut+' et '+fin)
  return lines.slice(i,j).join('\n')
}
function ligne(debut) {
  const s=lines.find(s=>s.startsWith(debut))
  if(!s) throw Error('Déclaration introuvable, revoir '+debut)
  return s
}
const source = [ligne('function facZone('),bloc('const forceBete=', 'function actionsDe('),
  ligne('const visable='),bloc('const COUT_BETE=', 'function finTour('),
  ligne('const CREA_FAC='),ligne('const typeBete=')].join('\n')
function cas(types,own,niv,liens={},stock={},v=[[1],[0]]) {
  const T=types.split(' ').map((ty,i)=>({i,info:['',ty],v:v[i],choix:['Feu','Glace'],c:[i,0]}))
  const S={own,niv,joueurs:[{},{}],liens:[liens,{}],stock,betes:[],mode:'soutiens',lienDe:0}
  const api=new Function('S','T',[
    'const location={search:""}, humain=()=>0, capturer=(i,n)=>{S.own[i]=n;CMD=null}, cri=()=>{}, arriveeDonjon=()=>{}',
    source,'return {developperIA,liensAuto,resoudre,cibles,forceDon,besoinDe,relie,meilleureCible,lienOk,forceDe}'].join('\n'))(S,T)
  return {S,...api}
}

let n=0, erreurs=0
function verifier(id,valeur,attendu) {
  n++
  const ok=JSON.stringify(valeur)===JSON.stringify(attendu)
  if(!ok) erreurs++
  console.log(ok?'OK':'ÉCART',id,'observé',JSON.stringify(valeur),'attendu',JSON.stringify(attendu))
}
let a=cas('ANT DON',[0,1],[3,2],{0:1},{0:2})
const avis=a.cibles()[0][1]
a.resoudre(0)
verifier('A attaque directe sur Donjon ennemi',[avis,a.S.betes[0]?.force,a.resoudre(0)],['2/3',2,[]])
let b=cas('ANT DON',[0,0],[0,0],{0:1},{0:2})
b.resoudre(0)
b.S.own[1]=1
verifier('B Hobbit non armé après perte du Donjon',b.resoudre(0),[])
let c=cas('RES ANT',[0,0],[0,3],{0:1})
const prod=c.cibles()[0]?.[1]
c.resoudre(0)
verifier('C aucune promesse de +1 si Ressource zéro',[prod==='+1',c.S.stock[1]||0],[false,0])
let d=cas('ANT DON',[0,0],[0,3],{0:1},{0:2,1:2})
const gain=d.cibles()[0][1]
d.resoudre(0)
d.resoudre(0)
verifier('D Hobbit au Donjon',[gain,d.S.betes[0]?.force,d.S.stock[1]],['+1',2,2])
let e=cas('DON ANT',[0,-1],[3,3])
e.S.betes.push({n:0,pos:0,vers:0,ch:[],arme:true,force:6,type:'phenix'})
verifier('E Donjon déjà armé sans Antre lié',e.cibles()[0][1],'6/4')
let f=cas('DON ANT ANT ANT',[0,-1,0,-1],[3,3,3,0],{},{},[[1],[0,3],[3],[1,2]])
verifier('F cible dans la composante atteignable',[f.meilleureCible(0,0),f.relie(0,3,0),f.relie(0,1,0)],[1,false,true])
let g=cas('ANT RES',[0,-1],[3,3],{0:1},{0:2})
g.resoudre(0)
verifier('G attaque sans Donjon',[g.S.betes[0]?.force,g.resoudre(0)],[2,[]])
let h=cas('ANT DON',[0,0],[3,-2],{0:1},{0:6,1:3})
h.resoudre(0)
verifier('H une seule naissance et coût de 2',[h.S.betes.length,h.S.stock[0]],[1,4])
h.resoudre(0)
verifier('I armement plafonné à 2 et niveau absolu',[h.S.betes[0].force,h.S.stock[1]],[9,1])
let j=cas('RES MAR ANT',[0,1,0],[3,1,3],{0:2},{},[[1],[0,2],[1]])
j.resoudre(0)
verifier('J aucune production, lien coupé conservé',[j.S.stock[2]||0,j.S.liens[0][0]],[0,2])
j.S.own[1]=0
j.resoudre(0)
verifier('K production à la reconnexion',j.S.stock[2],1)
let l=cas('CIT CIT ANT',[0,0,0],[1,3,1],{},{},[[1],[0,2],[1]])
verifier('L commandement de deux Citadelles',[l.forceDe({n:0,type:'phenix',force:1}),l.forceDe({n:0,type:'ours',force:1})],[3,1])
const siege=cas('ANT RES RES',[0,-1,0],[5,0,1],{0:1},{0:2},[[1],[0,2],[1]])
siege.resoudre(0)
verifier('M départ de la troupe',siege.S.betes.length,1)
siege.S.own[0]=1
verifier('N pas de prise depuis une base perdue',siege.resoudre(0),[])
const ia=cas('RES ANT DON MAR',[0,0,0,-1],[3,0,3,0],{},{},[[1],[0,2],[1,3],[2]])
ia.S.tourNum=1
ia.developperIA(0);ia.developperIA(0)
verifier('O un seul chantier IA',ia.S.niv,[3,1,3,0])
for(let k=0;k<6;k++){ia.liensAuto(0,false);ia.resoudre(0)}
verifier('P conquête par la filière réactivée',ia.S.own[3],0)
console.log(n+' contrôles, '+erreurs+' écarts')
process.exitCode=erreurs?1:0
