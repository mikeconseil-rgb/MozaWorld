/* MozaWorld, 13 déc. 2026 : applique une réparation de reparer.js à un monde publié : tuiles d'origine gardées dans l'ordre, tuiles
   refaites à la fin, chacune avec une fiche de zone libre de son type (la faction de la fleur d'abord pour sa nouvelle tuile ;
   sinon une zone d'ombre). Usage : node appliquer-reparation.js tv/mondes/m-0-10.js /tmp/r-m-0-10.json */
const fs=require('fs'),path=require('path');const [,,fm,fr]=process.argv;
const W={};new Function('window',fs.readFileSync(fm,'utf8'))(W);const Mo=W.MONDE_GEN;const R=JSON.parse(fs.readFileSync(fr,'utf8'));
const src=fs.readFileSync(path.join(__dirname,'..','..','src','carte.js'),'utf8');const CP=new Function(src+';return CARTE_PLUS')();
const parId=new Map(CP.map(d=>[d.id,d]));
const concave=p=>{let neg=0,pos=0;for(let k=0;k<p.length;k++){const a=p[k],b=p[(k+1)%p.length],c=p[(k+2)%p.length];const z=(b[0]-a[0])*(c[1]-b[1])-(b[1]-a[1])*(c[0]-b[0]);if(z>0)pos++;else if(z<0)neg++}return pos&&neg};
const TY={decagone:'CIT',pentagone:'DON',hexagone:'RES',papillon:'ANT',losange:'MAR'};
const ROUE=['Feu','Pierre','Vent','Glace','Eau','Sève'],lien=(a,b)=>{if(!a||!b)return'ombre';if(a===b)return'meme';const d=Math.abs(ROUE.indexOf(a)-ROUE.indexOf(b)),e=Math.min(d,6-d);return e===1?'allie':e===3?'oppose':'neutre'};
const ret=new Set(R.retirees);const tuiles=Mo.tuiles.filter((d,i)=>!ret.has(i)).map(d=>Object.assign({},d));
const neuves=R.neuves.map(n=>{const o={id:null,p:n.p};if(n.r!==undefined)o.r=n.r;o._t=TY[n.shape];return o});
const tout=tuiles.concat(neuves);
const key=q=>Math.round(q[0])+','+Math.round(q[1]),E={};tout.forEach((t,i)=>{for(let k=0;k<t.p.length;k++){const a=key(t.p[k]),b=key(t.p[(k+1)%t.p.length]),e=a<b?a+'|'+b:b+'|'+a;(E[e]=E[e]||[]).push(i)}});
const V=tout.map(()=>[]);for(const e in E){const l=E[e];if(l.length===2){V[l[0]].push(l[1]);V[l[1]].push(l[0])}}
const pris=new Set(tuiles.filter(t=>!t.m).map(t=>t.id));const manaDe=t=>t.m?null:(parId.get(t.id)||{}).mana;
// faction de chaque fleur : la plus fréquente de ses tuiles
const facFleur=[0,1,2,3,4].map(r=>{const c={};tuiles.filter(t=>t.r===r&&!t.m).forEach(t=>{const m=manaDe(t);if(m)c[m]=(c[m]||0)+1});return Object.entries(c).sort((a,b)=>b[1]-a[1])[0]?.[0]});
let nOmb=Math.max(0,...tuiles.filter(t=>t.m).map(t=>+String(t.id).replace(/\D/g,'')||0));const rapport=[];
// les tuiles de fleur d'abord, puis les autres
const ordre=neuves.map((n,k)=>tuiles.length+k).sort((a,b)=>(tout[b].r!==undefined)-(tout[a].r!==undefined));
for(const i of ordre){const t=tout[i];const vm=V[i].map(j=>tout[j]).filter(u=>u.id&&!u.m).map(manaDe).filter(Boolean);
  const L=CP.filter(d=>d.mod===t._t&&!pris.has(d.id)&&!vm.some(x=>lien(x,d.mana)==='oppose'));
  const sc=d=>{let s=0;for(const x of vm){const l=lien(x,d.mana);s+=l==='meme'?4:l==='allie'?1:0}if(t.r!==undefined&&d.mana===facFleur[t.r])s+=50;if(d.pret!==false)s+=2;return s};
  L.sort((a,b)=>sc(b)-sc(a));const d=L[0];
  if(!d){t.id='OMB'+String(++nOmb).padStart(3,'0');t.m=t._t;rapport.push('ombre')}else{t.id=d.id;pris.add(d.id);if(t.r!==undefined)rapport.push('fleur '+t.r+' : '+t._t+' '+d.mana)}
  delete t._t}
Mo.tuiles=tout.map(t=>{const o={id:t.id,p:t.p};if(t.r!==undefined)o.r=t.r;if(t.m)o.m=t.m;return o});
if(Mo.note){Mo.note.tuiles=Mo.tuiles.length;Mo.note.ombres=Mo.tuiles.filter(t=>t.m).length;if(Mo.note.royaumes)Mo.note.royaumes.forEach((ro,r)=>{const L=Mo.tuiles.filter(t=>t.r===r);ro.n=L.length;ro.ombres=L.filter(t=>t.m).length;
  const c={CIT:0,DON:0,RES:0,ANT:0,MAR:0};L.forEach(t=>{const n=t.p.length;const k=n===5?'DON':n===10?'CIT':n===4?'MAR':concave(t.p)?'ANT':'RES';c[k]++});ro.types=c})}
fs.writeFileSync(fm,'window.MONDE_GEN='+JSON.stringify(Mo)+';\n');console.log(Mo.id,rapport.filter(x=>x.startsWith('fleur')).join(', '),'· ombres neuves',rapport.filter(x=>x==='ombre').length,'· tuiles',Mo.tuiles.length);
