/* Test de la musique symphonique (musique-sym.js) : pour chaque air de MUS_SYM, à tous les niveaux et sur plusieurs tours,
   aucune note de la mélodie ne manque, la mélodie reste la voix du dessus, et la charge (oscillateurs simultanés) est affichée.
   Usage : node tv/tools/test-musique.js */
const fs=require('fs');eval(fs.readFileSync(__dirname+'/../src/musique.js','utf8')+fs.readFileSync(__dirname+'/../src/musique-sym.js','utf8')+fs.readFileSync(__dirname+'/../livre/musique-livre.js','utf8')+/* 14 déc. : les cinq airs du livre passent le même contrôle */';global.M={MUS_AIRS,musLire,musArranger,musArrangerSym,MUS_ZONE,MUS_VOIX,MUS_SYM}');
const pc=x=>((x%12)+12)%12,osc=v=>{const V=M.MUS_VOIX[v]||{};return (V.det||[0]).length*(1+(V.fm?1:0)+(V.vib?1:0))};
let bad=0;
for(const [id,type,mana,air0] of [['CIT','CIT','Glace'],['ANT','ANT','Eau'],['DON045','DON','Glace'],['CIT031','CIT','Feu']].concat(Object.keys(M.MUS_AIRS).map((k,i)=>['T'+k,['CIT','ANT','DON','RES','MAR'][i%5],'Feu',k]))){const air=air0||M.MUS_ZONE[id]||'nachtmusik',A=M.MUS_AIRS[air],P=M.musLire(A),F={id,type,mana,culture:'',air};
 for(const cyc of air0?[0,1,2]:[0,1,2,3])for(const lv of air0?[-7,-4,-1,0,2,5,7]:[-7,-6,-5,-4,-3,-2,-1,0,1,2,3,4,5,6,7]){const R=M.musArrangerSym(F,lv,cyc);
  if(R.ev.some(e=>!isFinite(e.t)||!isFinite(e.v)||(e.d&&!isFinite(e.m))||e.t<0||e.t>=R.L)){bad++;console.log('NaN/hors',id,lv,cyc)}
  let haut=0,N=0,part=0;
  for(const ps of R.passes)for(const n of P.notes){N++;const t=ps.t+n.t,mel=n.m+ps.dm;const on=R.ev.filter(e=>e.d&&Math.abs(e.t-t)<1e-6),ici=R.ev.filter(e=>e.d&&e.t<=t+1e-6&&e.t+e.d>t+1e-6&&!(e.v<.09*1.55*1.1&&['contrebasse','pizz','cordes','cor','clarinette','timbale','harpeS','tubulaire','celli','bassons'].includes(e.voix)));
   if(!on.some(e=>e.m===mel)){bad++;if(bad<5)console.log('note absente',id,lv,cyc,ps.ty,n)}
   const top=ici.sort((x,y)=>y.m-x.m)[0];if(top&&pc(top.m)===pc(mel))haut++;else{if(bad<12)console.log('dessus≠air',id,lv,cyc,ps.ty,top&&top.voix,top&&top.m,mel,n.t);bad++}
   const g=e=>e.v*(M.MUS_VOIX[e.voix]||{g:1}).g;part+=on.filter(e=>pc(e.m)===pc(mel)).reduce((s,e)=>s+g(e),0)/ici.reduce((s,e)=>s+g(e),0)}
  // charge : oscillateurs simultanés
  const pts=[];for(const e of R.ev)if(e.d){const k=osc(e.voix),V=M.MUS_VOIX[e.voix]||{},fin=e.t+(V.dk?Math.min(V.dk/R.spu,e.d+V.dk*.6/R.spu):e.d+(V.r||.1)/R.spu);pts.push([e.t,k],[fin,-k])}
  pts.sort((x,y)=>x[0]-y[0]||x[1]-y[1]);let c=0,mx=0;for(const p of pts){c+=p[1];mx=Math.max(mx,c)}
  if(cyc<1&&[-7,7].includes(lv))console.log(id.padEnd(7),air.padEnd(11),'niv',String(lv).padStart(2),'tour',cyc,R.types.join('>').padEnd(44),(R.L*R.spu|0)+'s',R.ev.length+'ev','dessus',(haut/N*100|0)+'%','part',(part/N*100|0)+'%','osc max',mx)}}
// ancienne charge pour comparer
{const F={id:'CIT',type:'CIT',mana:'Glace',culture:'',air:'ode'},R=M.musArranger(F,7);const pts=[];for(const e of R.ev)if(e.d){const k=osc(e.voix),V=M.MUS_VOIX[e.voix]||{},fin=e.t+(V.dk?Math.min(V.dk/R.spu,e.d+V.dk*.6/R.spu):e.d+(V.r||.1)/R.spu);pts.push([e.t,k],[fin,-k])}pts.sort((x,y)=>x[0]-y[0]||x[1]-y[1]);let c=0,mx=0;for(const p of pts){c+=p[1];mx=Math.max(mx,c)}console.log('ancien arrangement niveau 7 : osc max',mx)}
console.log(bad?'ÉCHEC : '+bad+' erreurs':'Test de la musique : tout passe.');process.exit(bad?1:0);
