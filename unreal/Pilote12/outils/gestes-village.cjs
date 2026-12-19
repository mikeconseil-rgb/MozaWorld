// Lecteur de séries Unreal -MzRafale. Les nombres dans les noms sont les millisecondes du jeu.
'use strict'
const path=require('node:path'),fs=require('node:fs'),assert=require('node:assert/strict')
const prefixe=path.resolve(process.argv[2])
const dossier=path.dirname(prefixe),nom=path.basename(prefixe)
assert(/^[a-zA-Z0-9_-]+$/.test(nom))
const serie=fs.readdirSync(dossier).filter(f=>new RegExp('^'+nom+'_[0-9]+[.]png$').test(f))
 .map(f=>({f,t:Number(f.split('_').pop().split('.')[0])})).sort((a,b)=>a.t-b.t)
assert(serie.length>10,'Série incomplète')
for(const {f} of serie)assert.equal(fs.readFileSync(path.join(dossier,f)).subarray(-8,-4).toString(),'IEND')
const duree=serie.at(-1).t-serie[0].t
assert(duree>2000,'Durée insuffisante')
fs.writeFileSync(prefixe+'.html',`<!doctype html><html lang="fr"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>MozaWorld · Gestes du village</title>
<style>body{background:#101519;color:#efe1c7;font:16px system-ui;max-width:1080px;margin:4vh auto;padding:0 16px}h1{font:34px Georgia}img{width:100%}button{background:#e9c188;border:0;padding:.7rem 1rem;font:inherit;cursor:pointer}div{display:flex;align-items:center;gap:12px}input{flex:1;min-width:50px;accent-color:#e9c188}p{color:#aac8bd}</style>
<h1>MozaWorld · Gestes du village</h1><p>Captures du pilote Unreal · lecture en boucle · ${serie.length} images</p>
<img alt="Vue de la rue à hauteur de marcheur" src="${serie[0].f}">
<div><button disabled>Chargement…</button><input type="range" min="0" max="${serie.length-1}" value="0" aria-label="Image"><output></output></div>
<script>
const serie=${JSON.stringify(serie)},button=document.querySelector('button'),view=document.querySelector('img'),bar=document.querySelector('input'),temps=document.querySelector('output')
const frames=serie.map(x=>{const i=new Image();i.src=x.f;return i})
let start=0,play=false
function afficher(i){view.src=frames[i].src;bar.value=i;temps.textContent=((serie[i].t-serie[0].t)/1000).toFixed(2)+' s'}
function lire(oui){play=oui;start=performance.now()-serie[+bar.value].t+serie[0].t;button.textContent=oui?'Pause':'Lire'}
bar.oninput=()=>{lire(false);afficher(+bar.value)}
button.onclick=()=>lire(!play)
function tick(t){if(play){const dt=Math.max(0,t-start)%(${duree}+42);afficher(serie.findLastIndex(x=>x.t-serie[0].t<=dt))}requestAnimationFrame(tick)}
Promise.all(frames.map(x=>x.decode())).then(()=>{afficher(0);button.disabled=false;lire(!matchMedia('(prefers-reduced-motion: reduce)').matches);requestAnimationFrame(tick)})
</script></html>`)
console.log(serie.length,duree,serie[0].f,serie.at(-1).f)
