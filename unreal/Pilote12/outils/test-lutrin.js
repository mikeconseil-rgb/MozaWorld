/* Contrats des données et régressions du moteur Web réel, sans DOM.
   node unreal/Pilote12/outils/test-lutrin.js */
'use strict';
const assert = require('node:assert/strict'), fs = require('node:fs'), path = require('node:path'), vm = require('node:vm');
const root = path.resolve(__dirname, '../../..'), dir = path.join(root,'unreal/Pilote12/Donnees/lutrin');
const {mondes} = require(path.join(dir,'mondes.json'));
let total = 0;
for(const id of mondes){
  const {tuiles,factions} = JSON.parse(fs.readFileSync(path.join(dir,id+'.json'),'utf8'));
  assert.equal(factions.length,5,id); assert.equal(new Set(factions.map(x=>x.faction)).size,5,id);
  for(const f of factions){
    const F=tuiles.filter(t=>!t.mort&&t.roy===f.roy);
    assert(F.length&&F.every(t=>t.plus===f.faction),id+' : faction');
    for(const ty of ['CIT','ANT','DON']) assert(F.some(t=>t.type===ty),id+' : '+ty);
  }
  for(let i=0;i<tuiles.length;i++){
    const v=tuiles[i].v;
    assert.equal(new Set(v).size,v.length,id+' : voisins uniques');
    for(const j of v) assert(j!==i&&tuiles[j]&&tuiles[j].v.includes(i),id+' : arête symétrique');
  }
  total+=tuiles.length;
}
const code=fs.readFileSync(path.join(root,'tv/lutrin/lutrin.js'),'utf8');
const extrait=(a,b)=>{const i=code.indexOf(a),j=code.indexOf(b,i);assert(i>=0&&j>i);return code.slice(i,j)};
function moteur(types,own,niv,voisins){
  const T=types.map((ty,i)=>({i,info:['',ty],mort:false,v:voisins[i],c:[i,0]}));
  const S={own:[...own],niv:[...niv],liens:[{}],betes:[],stock:{},joueurs:[{k:'Feu'}]};
  const ctx=vm.createContext({T,S,COUT_BETE:2,BONUS_PRIS:2,PAS_BETE:1,idBete:0,
    forceTuile:i=>1+Math.abs(S.niv[i]),besoinDe:i=>1+Math.abs(S.niv[i]),forceDe:b=>b.force,
    visable:(i,n)=>!T[i].mort&&S.own[i]!==n&&S.own[i]>=-1&&T[i].v.some(j=>S.own[j]===n),
    typeBete:i=>S.niv[i]?'phenix':'hobbit',capturer:(i,n)=>{S.own[i]=n},arriveeDonjon(){},cri(){},humain:()=>0});
  vm.runInContext(extrait('function lienOk(','function finTour('),ctx);
  return {S,...ctx};
}
{
  const {S,lienOk,resoudre}=moteur(['ANT','DON','RES'],[0,-1,-1],[3,0,0],[[1,2],[0],[0]]);
  assert(lienOk(0,1,0)); S.liens[0][0]=1; S.stock[0]=2; resoudre(0);
  assert.equal(S.betes.length,1); assert.equal(S.betes[0].force,2,'un donjon adverse/libre ne donne pas le bonus d’armement');
  assert.equal(S.betes[0].versDonjon,false);
}
{
  const {S,lienOk,resoudre}=moteur(['ANT','DON','RES'],[0,-1,-1],[0,0,0],[[1,2],[0],[0]]);
  assert.equal(lienOk(0,1,0),false,'Hobbit : ordre illégal');
  S.betes=[{n:0,pos:0,vers:1,ch:[1],force:1,arme:false,versDonjon:true,ne:false,type:'hobbit'}];
  resoudre(0); assert.equal(S.own[1],-1,'Hobbit non armé ne reprend jamais un Donjon perdu');
  assert.equal(S.betes.length,0);
}
{
  const {S,resoudre}=moteur(['ANT','DON','DON','RES'],[0,-1,0,-1],[0,0,3,0],[[1,2,3],[0],[0],[0]]);
  S.betes=[{n:0,pos:0,vers:1,ch:[1],force:1,arme:false,versDonjon:true,ne:false,type:'hobbit'}];
  resoudre(0); assert.equal(S.own[1],-1); assert.equal(S.betes[0].pos,2); assert.equal(S.betes[0].force,2); assert(S.betes[0].arme);
  resoudre(0); assert.equal(S.betes[0].pos,2,'sans ordre, attend au Donjon');
}
{
  const {meilleureCible}=moteur(['ANT','RES','RES','RES'],[0,-1,0,-1],[3,7,3,0],[[1],[0],[3],[2]]);
  assert.equal(meilleureCible(0,0),1,'la cible faible derrière une ligne coupée ne doit pas être choisie');
}
console.log('OK : '+mondes.length+' mondes, '+total+' tuiles ; 4 scénarios du moteur Web.');
