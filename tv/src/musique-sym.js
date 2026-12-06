/* MozaWorld : musique symphonique (6 déc.). Demande de l'utilisateur : la musique vaut 7/10 ; la rendre non répétitive,
   lui donner de la grandeur et de la profondeur, avec plusieurs instruments, en gardant le style. Essai sur TROIS airs
   (MUS_SYM) avant d'aller plus loin ; les autres airs gardent l'arrangement de musique.js.
   Moyen retenu : toujours des notes jouées par le synthé du jeu (aucun fichier son, rien à télécharger, mémoire quasi nulle
   pour la Xbox), mais écrites comme pour un orchestre :
   - un MOUVEMENT au lieu d'une boucle : introduction, exposition par un bois seul, plusieurs reprises de l'air orchestrées
     chacune autrement (cordes, dialogue entre pupitres, registre grave, reprise ornée au célesta, canon), un pont qui monte,
     un tutti (un ton plus haut à partir du palier 4), une coda. À chaque tour, l'ordre des reprises, les solistes et les
     motifs de harpe sont tirés à nouveau : deux tours de suite ne sont jamais identiques ;
   - un orchestre : violons, violoncelles, contrebasses (archet et pizzicato), flûte, hautbois, clarinette, basson, cor,
     trompette, harpe, célesta, timbales, cloche, chœur ;
   - de la profondeur : chaque pupitre a sa place à gauche ou à droite, et tous jouent dans la même salle (réverbération).
   Règle du 24 nov. conservée : l'air garde ses notes et reste la voix du dessus ; le palier de la zone règle la taille de
   l'orchestre (0 : musique de chambre, 7 : grand orchestre). */
const MUS_SYM={nachtmusik:1,clair:1,korobeiniki:1};
Object.assign(MUS_VOIX,{
  violons:{w:'sawtooth',det:[-7,6],lp:3400,g:.34,a:.07,r:.22,vib:5.5,sec:'violons'},
  cordes:{w:'sawtooth',det:[-8,8],lp:1500,g:.3,a:.3,r:.5,sec:'violons'},
  celli:{w:'sawtooth',det:[-5,5],lp:1300,g:.42,a:.06,r:.2,vib:5,sec:'graves'},
  contrebasse:{w:'sawtooth',lp:420,g:.8,a:.05,r:.15,sec:'graves'},
  pizz:{w:'triangle',lp:900,lpe:2400,g:1.2,a:.003,dk:.45,sec:'graves'},
  cor:{w:'sawtooth',lp:900,lpe:1500,g:.6,a:.06,r:.16,sec:'cors'},
  trompette:{w:'sawtooth',lp:2200,lpe:4400,g:.4,a:.03,r:.1,vib:5,sec:'trompettes'},
  hautbois:{pw:[0,.5,1,.8,.6,.45,.25,.15],lp:3000,g:.3,a:.03,r:.09,vib:5,sec:'bois'},
  clarinette:{pw:[0,1,0,.55,0,.3,0,.14,0,.07],lp:2400,g:.5,a:.035,r:.09,sec:'bois'},
  traversiere:{w:'sine',g:.62,vib:5,a:.05,r:.12,souffle:.03,sec:'bois'},
  bassons:{w:'sawtooth',lp:700,g:.55,a:.03,r:.09,sec:'bois'},
  harpeS:{w:'triangle',lp:2600,lpe:5200,g:1.1,a:.002,dk:1.1,sec:'harpe'},
  celesta:{w:'sine',fm:4,idx:1.4,g:.7,a:.002,dk:1.2,sec:'harpe'},
  tubulaire:{w:'sine',fm:1.41,idx:2.2,g:.7,a:.002,dk:2.6,sec:'perc'},
  timbale:{w:'sine',det:[0,702],g:1.5,a:.003,dk:.8,souffle:.02,sec:'perc'},
  choeurS:{w:'sawtooth',det:[-10,0,10],bp:850,g:.9,a:.5,r:.8,sec:'choeur'}});
/* la salle : une réponse de 2 s calculée une fois (bruit qui s'éteint et s'assombrit, quelques premiers échos) */
function musSalle(X){const sr=X.sampleRate,n=(sr*2.1)|0,b=X.createBuffer(2,n,sr);let s=12345;const rnd=()=>((s=(s*1103515245+12345)&0x7fffffff)/0x3fffffff-1);
  for(let c=0;c<2;c++){const d=b.getChannelData(c);let lp=0;
    for(let i=0;i<n;i++){const t=i/sr,e=Math.exp(-t*3.1)*(t<.012?t/.012:1),k=.25+.6*Math.exp(-t*2.2);lp+=(rnd()-lp)*k;d[i]=lp*e}
    for(const[ms,g]of c?[[13,.5],[29,.35],[47,.25]]:[[11,.5],[23,.38],[41,.25]])d[(sr*ms/1000)|0]+=g}
  return b}
/* les pupitres : [place de gauche (−1) à droite (+1), part envoyée dans la salle] */
const MUS_PUPITRES={violons:[-.4,.26],graves:[.35,.2],bois:[.08,.3],cors:[-.2,.42],trompettes:[.25,.36],harpe:[-.5,.3],perc:[0,.45],choeur:[0,.5]};
function musSections(){const X=MUS.ctx;if(MUS.sec&&MUS.secCtx===X)return;MUS.secCtx=X;
  const hp=X.createBiquadFilter(),rev=X.createConvolver(),ret=X.createGain();hp.type='highpass';hp.frequency.value=220;rev.buffer=musSalle(X);ret.gain.value=.9;
  hp.connect(rev);rev.connect(ret);ret.connect(MUS.bus);MUS.sec={};
  for(const k in MUS_PUPITRES){const[pan,env]=MUS_PUPITRES[k],g=X.createGain(),s=X.createGain();let out=g;
    if(X.createStereoPanner){const p=X.createStereoPanner();p.pan.value=pan;g.connect(p);out=p}
    out.connect(MUS.bus);s.gain.value=env;out.connect(s);s.connect(hp);MUS.sec[k]=g}}
function musRng(seed){let s=(seed>>>0)||1;return()=>{s^=s<<13;s>>>=0;s^=s>>>17;s^=s<<5;s>>>=0;return s/4294967296}}
/* un mouvement entier pour une zone, un niveau et un numéro de tour. La forme (durées) ne dépend que de la zone et du tour :
   si le niveau change en cours de route, on reste au même endroit du mouvement. */
function musArrangerSym(F,lv,cyc){
  const A=MUS_AIRS[F.air],P=musLire(A),pole=Math.sign(lv),a=Math.min(7,Math.round(Math.abs(lv))),h=musHash(F.id);
  const rs=musRng(h+(cyc|0)*7919+17),rh=musRng(h+(cyc|0)*104729+5);
  const G=MUS_GENRE[F.type]||MUS_GENRE.RES,M=MUS_MANA[F.mana]||MUS_MANA.Pierre,fixe=!!MUS_ZONE[F.id],decal=fixe?0:(h%7)-3;
  const ton0=(musNote(A.ton+'4')%12+decal+12)%12,maj=A.mode==='maj',pulse=A.pulse||A.u,bar=A.bar,u=A.u,ev=[],passes=[];
  const add=(t,d,m,v,voix)=>{ev.push({t,d,m,v:d?v*1.55*(.9+.2*rh()):v,voix})};/* 1,55 : même niveau sonore que les autres airs */
  const pc=x=>((x%12)+12)%12,gamme=tr=>(maj?[0,2,4,5,7,9,11]:[0,2,3,5,7,8,10]).map(r=>(r+ton0+tr)%12);
  const pas=(m,s,g)=>{let x=m+s;while(g.indexOf(pc(x))<0)x+=s;return x};
  const range=(m,lo)=>{while(m<lo)m+=12;while(m>=lo+12)m-=12;return m},sous=(m,plaf)=>{while(m>=plaf)m-=12;return m};
  const basse=r=>40+((pc(r)-4+12)%12);/* mi 2 à ré# 3 : le grave que rend une télé */
  const acc=(c,tr)=>{const r=c.r+decal+tr;return{d:c.d,r,tons:c.iv.map(i=>48+pc(r)+i)}};
  const melMin=(t0,t1,dm)=>{let x=127;for(const n of P.notes)if(n.t<t1-1e-6&&n.t+n.d>t0+1e-6)x=Math.min(x,n.m+dm);return x};
  let lo=127;for(const n of P.notes)lo=Math.min(lo,n.m+decal);const graveOK=lo-12>=52;
  /* la forme du tour : tirée avant toute note, pour ne pas dépendre du niveau */
  const duree=P.L*60/A.bpm/u,nP=Math.max(3,Math.min(6,Math.round(100/duree))),pool=['cordes','dialogue','grave','orne'];if(A.canon)pool.push('canon');
  const types=['solo'];for(let i=1,sac=[];i<nP-1;i++){if(!sac.length)sac=pool.slice();types.push(sac.splice((rs()*sac.length)|0,1)[0])}types.push('tutti');/* tirage sans remise : pas deux fois la même reprise dans un tour */
  const B=pole<0?['clarinette','hautbois','cor']:pole>0?['traversiere','hautbois','clarinette']:['hautbois','traversiere','clarinette'],k0=(rs()*3)|0;
  const LL=MUS_LEADS[F.type]||MUS_LEADS.RES,propre=F.id===F.type?LL[0]:LL[1+(h>>>5)%(LL.length-1)];/* l'instrument propre à la zone (musique.js) */
  const MOT=[[0,1,2,1],[0,2,1,2],[0,1,2,3],[2,1,0,1],[0,2,3,2]];
  const desc=types.map((ty,i)=>({solo:B[(k0+i)%3],solo2:rs()<.5?'violons':B[(k0+i+1)%3],motif:MOT[(rs()*MOT.length)|0],cc:(rs()*2)|0,
    dia:rs()<.5?[B[(k0+1)%3],'violons','cuivre']:['violons',B[(k0+2)%3],'cuivre'],dyn:{solo:.85,orne:.9,tutti:1.12}[ty]||1}));

  function intro(T){const c=acc(P.acc[0],0),L=2*bar,v=c.tons.map(m=>range(m,50));
    for(const m of(a?v:[v[0],v[2]||v[1]]))add(T,L,m,.04,'cordes');add(T,L,basse(c.r),.1,'contrebasse');
    let k=0;for(let q=0;q<L-1e-6;q+=u/2,k++)add(T+q,u/2,range(c.tons[k%c.tons.length],55)+12*(Math.floor(k/c.tons.length)%2),.05,'harpeS');
    if(a>=2)add(T+bar,bar,range(c.tons[2]||c.tons[0],52),.06,'cor');if(a>=3)add(T,u,range(c.r,41),.12,'timbale')}
  /* le pont : la dominante du ton qui suit, qui enfle (cordes, harpe qui monte, roulement de timbales) */
  function pont(T,trN){const L=2*bar,r=ton0+trN+7,tons=[0,4,7,10].map(i=>48+pc(r)+i),g=gamme(trN),n=L/pulse;
    for(let i=0;i<n;i++)for(const m of tons.slice(0,a?4:2))add(T+i*pulse,pulse*.95,range(m,50),.02+.035*(i+1)/n,'cordes');
    add(T,L,basse(r),.1,'contrebasse');if(a>=2)add(T,L,range(tons[2],52),.06,'cor');
    let m=range(tons[0],52);const st=u/2,nn=bar/st;for(let i=0;i<nn;i++){add(T+bar+i*st,st,m,.04+.02*i/nn,'harpeS');m=pas(m,1,g)}
    if(a>=3){const s2=u/4,k=bar/s2;for(let i=0;i<k;i++)add(T+bar+i*s2,s2,range(r,41),.03+.11*i/k,'timbale')}}
  function coda(T,tr){const L=2*bar,r=ton0+tr,tons=(maj?[0,4,7]:[0,3,7]).map(i=>48+pc(r)+i);
    for(const m of tons)add(T,L,range(m,50),.04,'cordes');add(T,L,basse(r),.11,'contrebasse');
    let k=0;for(let q=0;q<bar-1e-6;q+=u/2,k++)add(T+q,u/2,range(tons[(tons.length*8-1-k)%tons.length],55)+(k<tons.length?12:0),.05,'harpeS');
    add(T+bar,bar,range(r,60)+(pole>0?12:0),.08,pole<0?'tubulaire':'celesta');if(a>=3)add(T,u,range(r,41),.14,'timbale')}
  /* une reprise de l'air ; ty dit qui le joue et comment on l'accompagne */
  function passe(T,ty,tr,o){const oct=ty==='grave'&&graveOK?-12:0,dm=decal+tr+oct,dy=o.dyn,dia=o.dia.map(x=>x==='cuivre'?(a>=3?(pole<0?'cor':'trompette'):propre):x);
    passes.push({t:T,L:P.L,ty,dm});
    for(const n of P.notes){const m=n.m+dm,t=T+n.t;
      if(ty==='solo')add(t,n.d,m,.21*dy,o.solo);
      else if(ty==='cordes'){add(t,n.d,m,.2*dy,'violons');if(a>=5)add(t,n.d,m+(pole<0?-12:12),.05*dy,pole<0?'celli':'traversiere')}
      else if(ty==='grave'){add(t,n.d,m,.24*dy,oct?'celli':'cor');if(a>=2)add(t,n.d,m,.07*dy,oct?'bassons':'clarinette')}
      else if(ty==='dialogue')add(t,n.d,m,.21*dy,dia[Math.floor(n.t/(2*bar))%dia.length]);
      else if(ty==='orne'){add(t,n.d,m,.19*dy,o.solo2);add(t,Math.min(n.d,u),m+12,.06*dy,'celesta');if(a>=1)for(let q=pulse;q<n.d-1e-6;q+=pulse)add(t+q,Math.min(pulse,n.d-q),m+12,.035*dy,'celesta')}
      else if(ty==='canon')add(t,n.d,m,.2*dy,'violons');
      else{add(t,n.d,m,.2*dy,'violons');add(t,n.d,m,(a>=3?.1:.07)*dy,a>=3?'trompette':'hautbois');if(a>=1)add(t,n.d,m-12,.07*dy,'celli');if(a>=2)add(t,n.d,m+12,.05*dy,'traversiere')}
      if(ty!=='solo'&&a>=1&&pole)add(t,n.d,m+(pole<0?-12:12),(.02+.006*a)*dy,pole<0?M.neg:M.pos)}/* la couleur du pôle et du mana */
    if(ty==='canon')for(let k=1;k<=(a>=4?2:1);k++)for(const n of P.notes){const t=n.t+A.canon*k,m=n.m+dm-12*k;if(t+n.d>P.L+1e-6||m<40)continue;add(T+t,n.d,m,.1*dy,k===1?'celli':'bassons')}
    const leger=ty==='solo'||ty==='orne'||ty==='dialogue';let t0=0;
    for(const c0 of P.acc){const c=acc(c0,tr),t=T+c0.t,mm=melMin(c0.t,c0.t+c0.d,dm),b0=basse(c.r),bas=b0<mm-2?b0:b0-12;
      /* basses : pizzicato dans les reprises légères, archet ailleurs, en marche dans le tutti */
      if(leger||ty==='grave'){if(a>=1||ty==='grave')for(let q=0;q<c.d-1e-6;q+=pulse)add(t+q,pulse*.9,(q/pulse)%2&&bas+7<mm-2?bas+7:bas,.13*dy,'pizz');else add(t,c.d,bas,.12*dy,'pizz')}
      else if(ty==='tutti'&&a>=3)for(let q=0;q<c.d-1e-6;q+=pulse){add(t+q,pulse*.9,bas,.12*dy,'contrebasse');add(t+q,pulse*.8,bas+12<mm-2?bas+12:bas,.05*dy,'celli')}
      else add(t,c.d,bas,.14*dy,'contrebasse');
      /* tenues de cordes sous l'air (au palier 0 : deux notes seulement), enrichies puis doublées par le chœur */
      if(ty!=='grave'){let v=c.tons.map(m=>sous(range(m,50),mm-1)).filter(m=>m>=45);if(a===0)v=v.length>2?[v[0],v[2]]:v;
        if(a>=5){const n9=pas(range(c.tons[0],50),1,gamme(tr))+12;if(n9<mm-1)v.push(n9)}
        for(const m of v)add(t,c.d,m,(leger?.035:.045)*dy,'cordes');if(a>=6&&ty==='tutti')for(const m of v.slice(0,3))add(t,c.d,m,.03*dy,'choeurS')}
      else if(a>=2){const m=sous(range(c.tons[0]+7,48),mm-2);if(m>=43)add(t,c.d,m,.05*dy,'cor')}
      /* contre-chant du cor : une note tenue par accord, sous l'air */
      if(a>=3&&(ty==='cordes'||ty==='tutti'||ty==='canon')){const m=sous(range(c.tons[1+(o.cc+Math.round(c0.t/c0.d))%2]||c.tons[0],52),mm-1);if(m>=45)add(t,c.d,m,.07*dy,'cor')}
      /* harpe en arpèges, sous l'air */
      if((a>=2&&(ty==='cordes'||ty==='solo'||ty==='orne'))||(a>=3&&ty==='dialogue')||(a>=4&&ty==='tutti')){const st=u/2,lo2=Math.max(40,Math.min(pole>0?62:55,mm-12));let k=0;
        for(let q=0;q<c.d-1e-6;q+=st,k++)add(t+q,st,range(c.tons[o.motif[k%4]%c.tons.length],lo2),.045*dy,'harpeS')}
      /* timbales sur la fondamentale */
      if(a>=3&&(ty==='tutti'||(a>=5&&ty!=='solo'))){const bi=Math.round(c0.t/bar);if(Math.abs(c0.t-bi*bar)<1e-6&&(ty==='tutti'||bi%4===0))add(t,u,range(c.r,41),.16*dy,'timbale')}}
    if(ty==='tutti'){if(a>=4)add(T,0,0,.9,'cymbale');
      if(a>=5){const nb=bar/pulse;for(let b=0;b<P.L/bar;b++)for(let i=0;i<nb;i++){const t=T+b*bar+i*pulse;
        if(F.type==='CIT')add(t,0,0,i?.3:.45,'caisse');else if(F.type==='DON'){if(!i)add(t,0,0,.8,'grosse')}
        else if(F.type==='ANT'){if(i%2)add(t,0,0,.4,'tom')}else if(F.type==='MAR'){add(t,0,0,.4,'hochet');add(t+pulse/2,0,0,.3,'hochet')}}}}}

  let T=0,trF=a>=4?2:0;intro(T);T+=2*bar;
  types.forEach((ty,i)=>{const fin=i===types.length-1,tr=fin?trF:0;if(fin){pont(T,tr);T+=2*bar}passe(T,ty,tr,desc[i]);T+=P.L});
  coda(T,trF);T+=2*bar;ev.sort((x,y)=>x.t-y.t);
  const bpm=A.bpm*G.tempo*(fixe?1:.94+(h%13)/100)*(pole>0?1+.018*a:pole<0?1-.018*a:1);
  return{ev,L:Math.round(T),spu:60/Math.max(40,Math.min(190,bpm))/u,echo:.04,passes,types}}
