/* node tv/tools/test-aulnes.cjs */
const assert=require('node:assert/strict');
const fs=require('node:fs'),vm=require('node:vm'),path=require('node:path');
const ctx=vm.createContext({window:{},MUS_AIRS:{},MUS_CAR:{},MUS_SYM:{}});
for(const f of ['falardeau','musique-livre','aulnes']){
  vm.runInContext(fs.readFileSync(path.join(__dirname,'../livre',f+'.js'),'utf8'),ctx);
}
const livre=ctx.window.LIVRE_FALARDEAU, musique=vm.runInContext('LIVRE_MUSIQUE',ctx);
let total=0,choix=0;
for(const [i,c] of livre.chapitres.entries()){
  const vus=new Set([c.debut]);
  for(const id of vus){
    const s=c.scenes[id];
    assert(s,i+' / '+id);
    assert(musique.amb[musique.scenes[i][id]],'musique '+id);
    assert(s.mort||s.fin||s.combat||s.choix?.length,id);
    for(const o of s.choix||[]){
      vus.add(o.va);if(o.test)vus.add(o.rate);
      choix++;
    }
    if(s.combat){vus.add(s.combat.gagne);if(s.combat.fuite)vus.add(s.combat.fuite)}
  }
  assert.deepEqual(Object.keys(c.scenes).filter(k=>!vus.has(k)),[]);
  total+=vus.size;
}
console.log(total+' scènes reliées, '+choix+' choix, ambiances vérifiées');
function trajet(ch,ids,f){
  let id=livre.chapitres[ch].debut;
  const st={f},scenes=livre.chapitres[ch].scenes;
  function appliquer(e){if(typeof e==='function')e(st);else Object.assign(f,e)}
  for(const suivant of ids.split(' ')){
    const c=scenes[id].choix.find(x=>x.va===suivant&&(!x.si||x.si(st)));
    assert(c,id+' → '+suivant);
    appliquer(c.f);f.end-=c.cout||0;
    id=suivant;appliquer(scenes[id].f);
    assert(f.end>0,id);
  }
}
for(const [sequence,sort] of [
  ['levier jonas fourche veuves cour moulin vannes six rive tente','six'],
  ['garrot jonas fourche limon roseaux veille grille plongee poche six rive tente','six'],
  ['piste chaine moulin rive tente','perdus']
]){
  const f={sac:{galette:1},end:14};
  trajet(0,sequence,f);
  assert.equal(f.rang,sort);
  const fin=JSON.parse(JSON.stringify(f));
  trajet(8,'barques evacues courRoyale debut',fin);
  assert.equal(fin.crue,'exil');
  trajet(8,'fuiteEau courRoyale debut',f);
  assert.equal(f.crue,'lac');
}
const f={sac:{},end:14,cha:9,metier:'Charpentier'};
trajet(5,'dalle puits poulies boucle deversoir carriere guerite verrou grimper',f);
assert(f.carriere);
trajet(8,'detour sauves courRoyale debut',f);
assert.equal(f.crue,'sauf');
assert.match(livre.epilogue({f}),/refleuri/);
console.log('Trois métiers, galerie et trois issues de la crue vérifiés.');
