/* MozaWorld, 13 déc. 2026 (utilisateur : « Donjon dans la fleur de départ ») : relit un monde publié (tv/mondes/m-*.js) dans le moteur
   de pavage, puis, pour chaque fleur sans Donjon (pentagone) ou sans Antre (papillon), pose cette tuile collée à la fleur et refait
   seulement les tuiles libres voisines (fleurs, cœur et reste du monde intacts). Écrit un fichier de réparation, appliqué ensuite par
   appliquer-reparation.js. Usage : node reparer.js tv/mondes/m-0-10.js /tmp/r-m-0-10.json   (TFLEUR = ms par fleur, 160000 par défaut)
   Que l'Omnimessie guide la main qui pose ces pentagones. */
// monde publié (coordonnées de carte) -> pavage du moteur (réseau 4D), pour le réparer localement
const fs=require('fs');const M=require('./moteur.js');const CEN=require('./centre.json');
const S=CEN.sim;const kk=S.k[0]*S.k[0]+S.k[1]*S.k[1];
const versXY=q=>{const dx=q[0]-S.b0[0],dy=q[1]-S.b0[1];return[S.a0[0]+(dx*S.k[0]+dy*S.k[1])/kk,S.a0[1]+(dy*S.k[0]-dx*S.k[1])/kk]};
const versCarte=p=>{const [x,y]=M.xy(p),dx=x-S.a0[0],dy=y-S.a0[1];return[+(S.b0[0]+S.k[0]*dx-S.k[1]*dy).toFixed(1),+(S.b0[1]+S.k[1]*dx+S.k[0]*dy).toFixed(1)]};
const concave=p=>{let neg=0,pos=0;for(let k=0;k<p.length;k++){const a=p[k],b=p[(k+1)%p.length],c=p[(k+2)%p.length];const z=(b[0]-a[0])*(c[1]-b[1])-(b[1]-a[1])*(c[0]-b[0]);if(z>0)pos++;else if(z<0)neg++}return pos&&neg};
const forme=p=>p.length===5?'pentagone':p.length===10?'decagone':p.length===4?'losange':concave(p)?'papillon':'hexagone';
const DIR=[[1,0,0,0],[0,1,0,0],[0,0,1,0],[0,0,0,1],[-1,1,-1,1]];const D10=DIR.concat(DIR.map(v=>v.map(c=>-c)));
const dirIdx=(a,b)=>{let best=-1,bd=9;for(let k=0;k<10;k++){const r=M.xy(D10[k]);const d=Math.hypot(b[0]-a[0]-r[0],b[1]-a[1]-r[1]);if(d<bd){bd=d;best=k}}return bd<.02?best:-1};
const add4=(p,q)=>[p[0]+q[0],p[1]+q[1],p[2]+q[2],p[3]+q[3]];
function charger(f){const W={};new Function('window',fs.readFileSync(f,'utf8'))(W);const Mo=W.MONDE_GEN;
  const cle=q=>Math.round(q[0])+','+Math.round(q[1]);const V=new Map();
  const X=Mo.tuiles.map(d=>d.p.map(versXY));
  // sommets du réseau par marche le long des côtés (chaque côté est un pas unité dans une des dix directions)
  const p0=Mo.tuiles[0].p[0];V.set(cle(p0),M.vecConj(...X[0][0]));let change=true,mauvais=0;
  while(change){change=false;Mo.tuiles.forEach((d,ti)=>{const n=d.p.length;for(let i=0;i<n;i++){const ka=cle(d.p[i]),kb=cle(d.p[(i+1)%n]);
    if(V.has(ka)&&!V.has(kb)){const k=dirIdx(X[ti][i],X[ti][(i+1)%n]);if(k<0){mauvais++;continue}V.set(kb,add4(V.get(ka),D10[k]));change=true}
    else if(V.has(kb)&&!V.has(ka)){const k=dirIdx(X[ti][(i+1)%n],X[ti][i]);if(k<0){mauvais++;continue}V.set(ka,add4(V.get(kb),D10[k]));change=true}}})}
  const P=new M.Pavage(1);const ids=[];let pire=0;
  Mo.tuiles.forEach((d,ti)=>{let pts=d.p.map(q=>V.get(cle(q)));pts.forEach((p,i)=>{const r=M.xy(p);pire=Math.max(pire,Math.hypot(r[0]-X[ti][i][0],r[1]-X[ti][i][1]))});
    let XX=pts.map(M.xy),A=0;for(let i=0;i<XX.length;i++){const a=XX[i],b=XX[(i+1)%XX.length];A+=a[0]*b[1]-b[0]*a[1]}if(A<0){pts=pts.reverse();XX=pts.map(M.xy)}
    const n=pts.length,r=XX.map((q,i)=>{const a=XX[(i+n-1)%n],c=XX[(i+1)%n];const u=[a[0]-q[0],a[1]-q[1]],v=[c[0]-q[0],c[1]-q[1]];let ang=Math.atan2(v[0]*u[1]-v[1]*u[0],u[0]*v[0]+u[1]*v[1]);if(ang<0)ang+=2*Math.PI;return Math.round(ang/(Math.PI/5))});
    ids.push(P.poser(forme(d.p),pts,r,true))});
  return{Mo,P,ids,pire,mauvais}}

const f=process.argv[2],sortie=process.argv[3],TMAX=+process.env.TMAX||240000,t0=Date.now();
const K=M.K,ek=(a,b)=>{const x=K(a),y=K(b);return x<y?x+'|'+y:y+'|'+x};
const TYF={pentagone:'DON',papillon:'ANT'},nCen=CEN.tiles.length;
const base=charger(f),Mo=base.Mo;const ty=d=>({decagone:'CIT',pentagone:'DON',hexagone:'RES',papillon:'ANT',losange:'MAR'})[forme(d.p)];
const cenT=t=>{let x=0,y=0;for(const p of t.P){x+=p[0];y+=p[1]}return[x/t.P.length,y/t.P.length]};
const poids={decagone:1,pentagone:5,hexagone:2.5,papillon:3.2,losange:.8};
// état accepté : tuiles d'origine retirées + nouvelles tuiles (en 4D)
const acc={retirees:new Set(),neuves:[]};
function bati(){const P=new M.Pavage(7);const orig=new Map();Mo.tuiles.forEach((d,i)=>{if(acc.retirees.has(i))return;const t=base.P.T.get(base.ids[i]);orig.set(P.poser(t.shape,t.pts,t.r,true),i)});
  for(const n of acc.neuves)P.poser(n.shape,n.pts,n.r,true);return{P,orig}}
const ouvertes0=new Set(base.P.open.keys());
const rapport=[];
for(const want of ['pentagone','papillon'])for(let r=0;r<5;r++){
  const F=Mo.tuiles.map((d,i)=>i).filter(i=>Mo.tuiles[i].r===r);if(!F.length)continue;if(F.some(i=>!Mo.tuiles[i].m&&ty(Mo.tuiles[i])===TYF[want]))continue;
  let fait=false;const tF=Date.now();
  let {P,orig}=bati();const parCote=new Map();for(const [id,t] of P.T){const n=t.pts.length;for(let k=0;k<n;k++){const e=ek(t.pts[k],t.pts[(k+1)%n]);(parCote.get(e)||parCote.set(e,[]).get(e)).push(id)}}
  const fid=new Set([...orig].filter(([id,i])=>Mo.tuiles[i].r===r).map(([id])=>id));
  let cx=0,cy=0;for(const id of fid){const c=cenT(P.T.get(id));cx+=c[0]/fid.size;cy+=c[1]/fid.size}
  const libre=id=>{const i=orig.get(id);return i===undefined?false:(i>=nCen&&Mo.tuiles[i].r===undefined)};
  const cand=[];for(const id of fid){const t=P.T.get(id),n=t.pts.length;for(let k=0;k<n;k++){const a=t.pts[k],b=t.pts[(k+1)%n],L=parCote.get(ek(a,b))||[],o=L.find(x=>x!==id);if(o===undefined||!libre(o))continue;
    const A=M.xy(a),B=M.xy(b),m=[(A[0]+B[0])/2,(A[1]+B[1])/2];cand.push({a,b,m,d:Math.hypot(m[0]-cx,m[1]-cy)})}}
  cand.sort((x,y)=>x.d-y.d);
  essais:for(const c of cand)for(const rho of (process.env.RHOS||"1.8,2.6,3.4").split(",").map(Number)){if(Date.now()-t0>TMAX||Date.now()-tF>(+process.env.TFLEUR||150000))break essais;
    ({P,orig}=bati());const libre2=id=>{const i=orig.get(id);return i!==undefined&&i>=nCen&&Mo.tuiles[i].r===undefined};
    const ka=K(c.a),kb=K(c.b);const avant0=new Set(P.T.keys());
    for(const [id,t] of [...P.T]){if(!libre2(id))continue;const cc=cenT(t),dd=Math.hypot(cc[0]-c.m[0],cc[1]-c.m[1]),som=t.pts.some(q=>{const kq=K(q);return kq===ka||kq===kb});
      if(som||dd<rho)P.retirer(id);else if(dd<rho+1.6)t.fixe=false}
    const cs=P.candidats(c.a,c.b,{}).concat(P.candidats(c.b,c.a,{})).filter(x=>x.shape===want&&P.valide(want,x.pts,x.r));
    for(const x of cs){const pid=P.poser(want,x.pts,x.r,true);
      const ok=M.remplirRepare(P,q=>Math.hypot(q[0]-c.m[0],q[1]-c.m[1])<rho+2.4,poids,Date.now()+(+process.env.TREP||3000),{});
      const ouv=new Set(P.open.keys());
      if(ok&&P.T.has(pid)&&ouv.size===ouvertes0.size&&[...ouv].every(e=>ouvertes0.has(e))){
        for(const [id,i] of orig)if(!P.T.has(id))acc.retirees.add(i);
        acc.neuves=acc.neuves.filter(n=>{return true});
        // nouvelles tuiles = présentes maintenant, absentes avant
        const neuves=[];for(const [id,t] of P.T)if(!avant0.has(id))neuves.push({shape:t.shape,pts:t.pts,r:t.r,r0:id===pid?r:undefined});
        // tuiles « neuves » d'avant retirées par ce remplissage
        const gardees=new Set([...P.T.values()].map(t=>t.pts.map(K).sort().join(';')));acc.neuves=acc.neuves.filter(n=>gardees.has(n.pts.map(K).sort().join(';'))).concat(neuves);
        rapport.push(r+':'+TYF[want]+' ok (rho '+rho+', '+neuves.length+' tuiles refaites)');fait=true;break essais}
      P.retirer(pid);({P,orig}=bati());break}}
  if(!fait)rapport.push(r+':'+TYF[want]+' ÉCHEC')}
console.log(Mo.id,((Date.now()-t0)/1000).toFixed(0)+'s',rapport.join(' | '));
if(sortie)fs.writeFileSync(sortie,JSON.stringify({id:Mo.id,retirees:[...acc.retirees],neuves:acc.neuves.map(n=>({shape:n.shape,p:n.pts.map(versCarte),r:n.r0}))}));
