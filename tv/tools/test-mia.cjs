// Test du modèle Three.js et de l'algorithme de recherche sans navigateur.
const fs=require('node:fs'),path=require('node:path'),vm=require('node:vm'),assert=require('node:assert/strict')
const THREE=require('../android/assets/three.min.js')
const src=fs.readFileSync(path.resolve(__dirname,'../src/heros.js'),'utf8')
const alerts=[],secrets=[]
const env={THREE,secrets,PI:Math.PI,TAU:2*Math.PI,performance,
  clamp:(n,a,b)=>Math.max(a,Math.min(n,b)),lerp:(a,b,m)=>a+(b-a)*m,
  M:(color,opts)=>new THREE.MeshStandardMaterial({color,...opts}),
  toastT:0,toast:(...args)=>alerts.push(args)}
vm.runInNewContext(src.slice(src.indexOf('function creerChien'),src.indexOf('/* Arnaud (16 déc.')),env)
const Z={info:{nom:'Foire'},lv:1}
function secret(x,z,cond=()=>true){const q={Z,found:false,cond,pos:()=>[x,1,z]};secrets.push(q);return q}
function jouer(fps,ok=()=>true){
  const d=env.creerChien(),p={x:0,y:0,z:0,face:0},u=d.userData
  function avancer(t,apres=()=>{}){for(let i=0;i<Math.round(fps*t);i++){
    env.suivreChien(d,p,1/fps,()=>0,ok);apres(u)
    assert.ok(d.position.toArray().every(Number.isFinite))
  }}
  return {d,p,u,avancer}
}
for(const fps of [12,24,60]){
 secrets.length=alerts.length=0
 const {u,d,p,avancer}=jouer(fps)
 assert.equal(d.name,'Mia');assert.equal(u.R.oreilles.length,2)
 assert.equal(u.R.queue,undefined)
 const bounds=new THREE.Box3().setFromObject(d)
 assert.ok(bounds.min.z>-.5,'moignon court')
 secret(0,6).found=true;secret(0,8,lv=>lv===7);secret(0,54)
 const cible=secret(2,23)
 avancer(2.5);assert.equal(u.piste,cible)
 const avant=u.R.croupe.rotation.y,oreille=u.R.oreilles[1].rotation.z
 avancer(3);assert.ok(u.flair>0);assert.equal(cible.found,false)
 assert.notEqual(u.R.croupe.rotation.y,avant);assert.notEqual(u.R.oreilles[1].rotation.z,oreille)
 assert.equal(alerts.length,1)
 avancer(4);assert.equal(u.etat,'pres');assert.ok(Math.hypot(u.x,u.z)<3)
 avancer(3);assert.equal(u.etat,'balade');assert.equal(u.piste,null);assert.ok(u.bz>16)
 p.x=200;avancer(.1);assert.ok(Math.abs(u.x-200)<3);assert.equal(u.etat,'pres')
 secrets.length=0
 const cache=secret(0,19);const b=jouer(fps);b.avancer(3);cache.found=true
 b.avancer(.2);assert.notEqual(b.u.etat,'balade')
 const c=jouer(fps,(_,z)=>z<4)
 let revenu=false;c.avancer(14,u=>{assert.ok(u.z<4,'aucun passage du mur');if(u.temps>3&&u.etat==='pres')revenu=true});assert.ok(revenu,'retour après obstacle')
 const course=jouer(fps);course.p.v=18;let max=0
 course.avancer(8,u=>{max=Math.max(max,u.z-course.p.z);course.p.z+=18/fps})
 assert.ok(max>2,'devancer une course')
 console.log(fps+' i/s : morphologie, flair, retour, relance, téléportation, cible déjà trouvée, obstacle et course validés')
}
