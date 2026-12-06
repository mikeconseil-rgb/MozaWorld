/* MozaWorld : musique symphonique (6 déc.). Demande de l'utilisateur : la musique vaut 7/10 ; la rendre non répétitive,
   lui donner de la grandeur et de la profondeur, avec plusieurs instruments, en gardant le style. Essai sur TROIS airs
   (MUS_SYM) avant d'aller plus loin. Depuis le 6 déc. au soir (« on fait tout comme ça ») : tous les airs.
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
const MUS_SYM={};for(const k in MUS_AIRS)MUS_SYM[k]=1;/* 6 déc. soir : « Musique excellente, on fait tout comme ça. Reste créatif » : tous les airs */
/* le caractère de chaque air choisit ses reprises : enjoué (cordes pincées et clochettes), sombre (cloches et cuivres graves),
   tendre (sans cuivres éclatants). Les trois airs de l'essai, validés tels quels, gardent le tirage d'origine. */
const MUS_CAR={frere:'enjoue',mary:'enjoue',london:'enjoue',row:'enjoue',twinkle:'enjoue',cancan:'enjoue',turca:'enjoue',lanternes:'enjoue',
  toccata:'sombre',diesirae:'sombre',funebre:'sombre',montagne:'sombre',gouffre:'sombre',forge:'sombre',
  berceuse:'tendre',gymno:'tendre',largo:'tendre',greensleeves:'tendre',elise:'tendre',voiles:'tendre',halles:'tendre'};
/* 6 déc. (2) : « il faut que ça donne moins synthétiseur ». Les instruments de l'orchestre sont de VRAIS enregistrements :
   banque VSCO 2 Community Edition (Versilian Studios, domaine public CC0), réduite à 59 notes de 14 instruments dans
   tv/son/orchestre.bin (4 Mo, 16 bits mono 22 050 Hz ; fabriqué par design/musique/paquet.py). Tant que le fichier n'est
   pas chargé (ou s'il manque), chaque voix retombe sur son timbre de synthé ci-dessous.
   ech : instrument enregistré ; ge : volume ; ea, er : attaque et relâchement des notes tenues. */
Object.assign(MUS_VOIX,{
  violons:{w:'sawtooth',det:[-7,6],lp:3400,g:.34,a:.07,r:.22,vib:5.5,sec:'violons',ech:'violons',ge:1.5,ea:.04,er:.22},
  cordes:{w:'sawtooth',det:[-8,8],lp:1500,g:.3,a:.3,r:.5,sec:'violons',ech:'altos',ge:1.5,ea:.22,er:.45},
  celli:{w:'sawtooth',det:[-5,5],lp:1300,g:.42,a:.06,r:.2,vib:5,sec:'graves',ech:'celli',ge:1.6,ea:.04,er:.22},
  contrebasse:{w:'sawtooth',lp:420,g:.8,a:.05,r:.15,sec:'graves',ech:'celli',ge:2.2,ea:.05,er:.2},
  pizz:{w:'triangle',lp:900,lpe:2400,g:1.2,a:.003,dk:.45,sec:'graves',ech:'pizz',ge:1.5},
  cor:{w:'sawtooth',lp:900,lpe:1500,g:.6,a:.06,r:.16,sec:'cors',ech:'cor',ge:1.9,ea:.05,er:.18},
  trompette:{w:'sawtooth',lp:2200,lpe:4400,g:.4,a:.03,r:.1,vib:5,sec:'trompettes',ech:'trompette',ge:1.2,ea:.03,er:.14},
  hautbois:{pw:[0,.5,1,.8,.6,.45,.25,.15],lp:3000,g:.3,a:.03,r:.09,vib:5,sec:'bois',ech:'hautbois',ge:1.3,ea:.03,er:.12},
  clarinette:{pw:[0,1,0,.55,0,.3,0,.14,0,.07],lp:2400,g:.5,a:.035,r:.09,sec:'bois',ech:'clarinette',ge:1.5,ea:.03,er:.12},
  traversiere:{w:'sine',g:.62,vib:5,a:.05,r:.12,souffle:.03,sec:'bois',ech:'flute',ge:1.5,ea:.03,er:.14},
  bassons:{w:'sawtooth',lp:700,g:.55,a:.03,r:.09,sec:'bois',ech:'basson',ge:1.6,ea:.03,er:.12},
  harpeS:{w:'triangle',lp:2600,lpe:5200,g:1.1,a:.002,dk:1.1,sec:'harpe',ech:'harpe',ge:.9},
  celesta:{w:'sine',fm:4,idx:1.4,g:.7,a:.002,dk:1.2,sec:'harpe',ech:'glock',ge:.45},
  tubulaire:{w:'sine',fm:1.41,idx:2.2,g:.7,a:.002,dk:2.6,sec:'perc',ech:'cloche',ge:.6},
  timbale:{w:'sine',det:[0,702],g:1.5,a:.003,dk:.8,souffle:.02,sec:'perc',ech:'timbale',ge:1.2}});
const MUS_ECH_INDEX={"violons":{"b":1,"n":[{"m":55,"o":0,"n":33075,"ls":11025,"le":33075},{"m":62,"o":33075,"n":33075,"ls":11025,"le":33075},{"m":69,"o":66150,"n":33075,"ls":11025,"le":33075},{"m":76,"o":99225,"n":33075,"ls":11025,"le":33075},{"m":83,"o":132300,"n":33075,"ls":11025,"le":33075}]},"altos":{"b":1,"n":[{"m":50,"o":165375,"n":33075,"ls":11025,"le":33075},{"m":59,"o":198450,"n":33075,"ls":11025,"le":33075},{"m":65,"o":231525,"n":33075,"ls":11025,"le":33075}]},"celli":{"b":1,"n":[{"m":40,"o":264600,"n":33075,"ls":11025,"le":33075},{"m":47,"o":297675,"n":33075,"ls":11025,"le":33075},{"m":53,"o":330750,"n":33075,"ls":11025,"le":33075},{"m":60,"o":363825,"n":33075,"ls":11025,"le":33075},{"m":67,"o":396900,"n":33075,"ls":11025,"le":33075}]},"pizz":{"b":0,"n":[{"m":40,"o":429975,"n":24255},{"m":47,"o":454230,"n":24255},{"m":53,"o":478485,"n":24255},{"m":60,"o":502740,"n":24255}]},"flute":{"b":1,"n":[{"m":64,"o":526995,"n":28665,"ls":9922,"le":28665},{"m":72,"o":555660,"n":28665,"ls":9922,"le":28665},{"m":81,"o":584325,"n":28665,"ls":9922,"le":28665},{"m":88,"o":612990,"n":28665,"ls":9922,"le":28665}]},"hautbois":{"b":1,"n":[{"m":62,"o":641655,"n":28665,"ls":9922,"le":28665},{"m":70,"o":670320,"n":28665,"ls":9922,"le":28665},{"m":77,"o":698985,"n":28665,"ls":9922,"le":28665},{"m":86,"o":727650,"n":28665,"ls":9922,"le":28665}]},"clarinette":{"b":1,"n":[{"m":53,"o":756315,"n":28665,"ls":9922,"le":28665},{"m":62,"o":784980,"n":28665,"ls":9922,"le":28665},{"m":70,"o":813645,"n":28665,"ls":9922,"le":28665},{"m":77,"o":842310,"n":28665,"ls":9922,"le":28665},{"m":86,"o":870975,"n":28665,"ls":9922,"le":28665}]},"basson":{"b":1,"n":[{"m":41,"o":899640,"n":28665,"ls":9922,"le":28665},{"m":48,"o":928305,"n":28665,"ls":9922,"le":28665},{"m":55,"o":956970,"n":28665,"ls":9922,"le":28665},{"m":63,"o":985635,"n":28665,"ls":9922,"le":28665}]},"cor":{"b":1,"n":[{"m":46,"o":1014300,"n":30869,"ls":9922,"le":30869},{"m":53,"o":1045169,"n":30869,"ls":9922,"le":30869},{"m":60,"o":1076038,"n":30869,"ls":9922,"le":30869},{"m":74,"o":1106907,"n":30869,"ls":9922,"le":30869}]},"trompette":{"b":1,"n":[{"m":60,"o":1137776,"n":28665,"ls":9922,"le":28665},{"m":67,"o":1166441,"n":28665,"ls":9922,"le":28665},{"m":74,"o":1195106,"n":28665,"ls":9922,"le":28665},{"m":81,"o":1223771,"n":28665,"ls":9922,"le":28665}]},"harpe":{"b":0,"n":[{"m":45,"o":1252436,"n":41895},{"m":52,"o":1294331,"n":41895},{"m":59,"o":1336226,"n":41895},{"m":65,"o":1378121,"n":41895},{"m":72,"o":1420016,"n":41895},{"m":79,"o":1461911,"n":41895},{"m":86,"o":1503806,"n":41895}]},"timbale":{"b":0,"n":[{"m":42,"o":1545701,"n":44100},{"m":46,"o":1589801,"n":44100},{"m":49,"o":1633901,"n":44100},{"m":52,"o":1678001,"n":44100}]},"glock":{"b":0,"n":[{"m":72,"o":1722101,"n":33075},{"m":79,"o":1755176,"n":33075},{"m":84,"o":1788251,"n":33075},{"m":91,"o":1821326,"n":33075}]},"cloche":{"b":0,"n":[{"m":60,"o":1854401,"n":66150},{"m":72,"o":1920551,"n":66150}]}},MUS_ECH_HZ=22050;
/* charge les enregistrements une seule fois, à la première musique symphonique (8 Mo en mémoire) */
function musOrchestre(tampon){const X=MUS.ctx,pcm=new Int16Array(tampon),E={};
  for(const k in MUS_ECH_INDEX){const I=MUS_ECH_INDEX[k];E[k]={b:I.b,n:I.n.map(q=>{const buf=X.createBuffer(1,q.n,MUS_ECH_HZ),d=buf.getChannelData(0);for(let i=0;i<q.n;i++)d[i]=pcm[q.o+i]/32768;return{m:q.m,buf,ls:q.ls,le:q.le,g:q.g}})}}
  MUS.ech=E;MUS.echCtx=X}
function musChargerOrchestre(){if(MUS.echEtat||typeof fetch!=='function')return;MUS.echEtat='charge';
  fetch('son/orchestre.bin').then(r=>{if(!r.ok)throw 0;return r.arrayBuffer()}).then(b=>{musOrchestre(b);MUS.echEtat='pret'}).catch(()=>{MUS.echEtat='absent'})}
function musEchant(t,m,d,v,V){const X=MUS.ctx,E=MUS.ech[V.ech];let s=E.n[0];for(const q of E.n)if(Math.abs(q.m-m)<Math.abs(s.m-m))s=q;
  const src=X.createBufferSource(),g=X.createGain(),vol=v*(V.ge||1)*(s.g||1);src.buffer=s.buf;src.playbackRate.value=Math.pow(2,(m-s.m)/12);
  if(E.b){const a=V.ea||.03,r=V.er||.18,fin=Math.max(t+a+.03,t+d);src.loop=true;src.loopStart=s.ls/MUS_ECH_HZ;src.loopEnd=s.le/MUS_ECH_HZ;
    g.gain.setValueAtTime(0,t);g.gain.linearRampToValueAtTime(vol,t+a);g.gain.setValueAtTime(vol,fin);g.gain.linearRampToValueAtTime(0,fin+r);src.start(t);src.stop(fin+r+.02)}
  else{g.gain.value=vol;src.start(t)}
  src.connect(g);g.connect(V.sec&&MUS.sec&&MUS.sec[V.sec]||MUS.bus)}
/* la salle : une réponse de 2 s calculée une fois (bruit qui s'éteint et s'assombrit, quelques premiers échos) */
function musSalle(X){const sr=X.sampleRate,n=(sr*2.1)|0,b=X.createBuffer(2,n,sr);let s=12345;const rnd=()=>((s=(s*1103515245+12345)&0x7fffffff)/0x3fffffff-1);
  for(let c=0;c<2;c++){const d=b.getChannelData(c);let lp=0;
    for(let i=0;i<n;i++){const t=i/sr,e=Math.exp(-t*3.1)*(t<.012?t/.012:1),k=.25+.6*Math.exp(-t*2.2);lp+=(rnd()-lp)*k;d[i]=lp*e}
    for(const[ms,g]of c?[[13,.5],[29,.35],[47,.25]]:[[11,.5],[23,.38],[41,.25]])d[(sr*ms/1000)|0]+=g}
  return b}
/* les pupitres : [place de gauche (−1) à droite (+1), part envoyée dans la salle] */
const MUS_PUPITRES={violons:[-.4,.26],graves:[.35,.2],bois:[.08,.3],cors:[-.2,.42],trompettes:[.25,.36],harpe:[-.5,.3],perc:[0,.45],choeur:[0,.5]};
function musSections(){const X=MUS.ctx;musChargerOrchestre();if(MUS.sec&&MUS.secCtx===X)return;MUS.secCtx=X;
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
  const G=MUS_GENRE[F.type]||MUS_GENRE.RES,fixe=!!MUS_ZONE[F.id],decal=fixe?0:(h%7)-3;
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
  const duree=P.L*60/A.bpm/u,nP=Math.max(5,Math.min(MUS_CAR[F.air]?16:11,Math.round(230/duree))),pool=['cordes','dialogue','grave','orne','bois','cuivres','harpe'];/* 6 déc. (2) : quatre minutes environ au lieu de deux */if(A.canon)pool.push('canon');
  const car=MUS_CAR[F.air];if(car==='enjoue'){pool.splice(pool.indexOf('grave'),1);pool.push('pizzi')}else if(car==='sombre'){pool.splice(pool.indexOf('harpe'),1);pool.push('cloches')}else if(car==='tendre'){pool.splice(pool.indexOf('cuivres'),1);pool.push('berce')}
  const types=['solo'];for(let i=1,sac=[];i<nP-1;i++){if(!sac.length)sac=pool.slice();types.push(sac.splice((rs()*sac.length)|0,1)[0])}types.push('tutti');/* tirage sans remise : pas deux fois la même reprise dans un tour */
  const B=pole<0?['clarinette','hautbois','cor']:pole>0?['traversiere','hautbois','clarinette']:['hautbois','traversiere','clarinette'],k0=(rs()*3)|0;
    const MOT=[[0,1,2,1],[0,2,1,2],[0,1,2,3],[2,1,0,1],[0,2,3,2]];
  const desc=types.map((ty,i)=>({solo:B[(k0+i)%3],solo2:rs()<.5?'violons':B[(k0+i+1)%3],motif:MOT[(rs()*MOT.length)|0],cc:(rs()*2)|0,
    dia:rs()<.5?['bois','cordes','cuivres']:['cordes','cuivres','bois'],dyn:{solo:.85,orne:.9,harpe:.9,bois:.95,cuivres:.95,pizzi:.95,berce:.8,tutti:1.12}[ty]||1}));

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
  /* une reprise de l'air ; ty dit qui le joue et comment on l'accompagne.
     6 déc. (2) : « plusieurs instruments sur une même note » : l'air est toujours joué par deux à six instruments ensemble
     (à l'unisson, puis à l'octave), de plus en plus nombreux avec le palier. */
  const nbV=2+(a>=1)+(a>=3)+(a>=5)+(a>=7);
  const groupe={bois:[[B[0],.17,0],[B[1],.11,0],[B[2],.07,0],['bassons',.05,-12]],cordes:[['violons',.19,0],['cordes',.09,0],['celli',.07,-12],['traversiere',.04,12]],
    cuivres:[['trompette',.15,0],['cor',.12,0],['bassons',.06,-12],['hautbois',.05,0]]};
  function passe(T,ty,tr,o){const oct=ty==='grave'&&graveOK?-12:0,dm=decal+tr+oct,dy=o.dyn;
    passes.push({t:T,L:P.L,ty,dm});
    const voix=ty==='solo'?[[o.solo,.2,0],[B[(B.indexOf(o.solo)+1)%3],.09,0],['violons',.05,0],['celli',.04,-12]]
      :ty==='cordes'?[['violons',.19,0],['cordes',.09,0],['hautbois',.06,0],[pole<0?'celli':'traversiere',.05,pole<0?-12:12],['clarinette',.04,0]]
      :ty==='grave'?[[oct?'celli':'cor',.21,0],[oct?'bassons':'clarinette',.1,0],[oct?'cor':'celli',.06,oct?0:-12],['contrebasse',.04,-12]]
      :ty==='orne'?[[o.solo2,.18,0],['celesta',.06,12],['traversiere',.07,0],['cordes',.05,0]]
      :ty==='bois'?groupe.bois:ty==='cuivres'?groupe.cuivres
      :ty==='harpe'?[['harpeS',.2,0],['celesta',.07,12],['traversiere',.06,0],['clarinette',.04,0]]
      :ty==='pizzi'?[['pizz',.24,0],['celesta',.07,12],['harpeS',.1,0],['traversiere',.05,0],['clarinette',.04,0]]
      :ty==='cloches'?[['cor',.19,0],['tubulaire',.1,0],['celli',.1,-12],['bassons',.07,-12],['clarinette',.06,0]]
      :ty==='berce'?[['traversiere',.17,0],['harpeS',.12,0],['cordes',.07,0],['clarinette',.05,0],['celli',.04,-12]]
      :ty==='canon'?groupe.cordes
      :ty==='tutti'?[['violons',.19,0],['trompette',.1,0],['hautbois',.07,0],['celli',.08,-12],['traversiere',.06,12],['cor',.06,-12],[pole<0?'bassons':'celesta',.045,pole<0?-12:12]]:null;
    for(const n of P.notes){const m=n.m+dm,t=T+n.t,V=(voix||groupe[o.dia[Math.floor(n.t/(2*bar))%3]]).slice(0,ty==='tutti'?nbV+1:nbV);
      let chef=V[0][1];/* si le premier instrument ne peut pas jouer la note (trop haute ou trop basse), le suivant prend sa place et son volume */
      for(const[k,v,dec]of V){const mm=m+dec;if(mm<40||(k==='cor'&&mm>77)||(k==='trompette'&&mm>86))continue;add(t,n.d,mm,Math.max(v,chef)*dy,k);chef=0}
      if(ty==='orne'&&a>=1)for(let q=pulse;q<n.d-1e-6;q+=pulse)add(t+q,Math.min(pulse,n.d-q),m+12,.035*dy,'celesta')}
    if(ty==='canon')for(let k=1;k<=(a>=4?2:1);k++)for(const n of P.notes){const t=n.t+A.canon*k,m=n.m+dm-12*k;if(t+n.d>P.L+1e-6||m<40)continue;add(T+t,n.d,m,.1*dy,k===1?'celli':'bassons')}
    const leger=ty==='solo'||ty==='orne'||ty==='dialogue'||ty==='harpe'||ty==='pizzi'||ty==='berce',vents=ty==='bois'||ty==='cuivres',tenue=ty==='bois'?'clarinette':ty==='cuivres'?'cor':'cordes';
    for(const c0 of P.acc){const c=acc(c0,tr),t=T+c0.t,mm=melMin(c0.t,c0.t+c0.d,dm),b0=basse(c.r),bas=b0<mm-2?b0:b0-12;
      /* basses : pizzicato dans les reprises légères, basson sous les bois, archet ailleurs, en marche dans le tutti */
      if(leger||ty==='grave'){if(a>=1||ty==='grave')for(let q=0;q<c.d-1e-6;q+=pulse)add(t+q,pulse*.9,(q/pulse)%2&&bas+7<mm-2?bas+7:bas,.13*dy,'pizz');else add(t,c.d,bas,.12*dy,'pizz')}
      else if(ty==='tutti'&&a>=3)for(let q=0;q<c.d-1e-6;q+=pulse){add(t+q,pulse*.9,bas,.12*dy,'contrebasse');add(t+q,pulse*.8,bas+12<mm-2?bas+12:bas,.05*dy,'celli')}
      else add(t,c.d,bas,.13*dy,ty==='bois'?'bassons':'contrebasse');
      /* tenues sous l'air (cordes, ou clarinettes et cors dans les reprises de vents) ; au palier 0 : deux notes seulement */
      if(ty!=='grave'){let v=c.tons.map(m=>sous(range(m,50),mm-1)).filter(m=>m>=45);if(a===0||vents)v=v.length>2?[v[0],v[2]]:v;
        if(a>=5&&!vents){const n9=pas(range(c.tons[0],50),1,gamme(tr))+12;if(n9<mm-1)v.push(n9)}
        for(const m of v)add(t,c.d,m,(leger?.035:.045)*dy,tenue);if(a>=6&&ty==='tutti')for(const m of v.slice(0,2))add(t,c.d,m,.03*dy,'cor')}
      else if(a>=2){const m=sous(range(c.tons[0]+7,48),mm-2);if(m>=43)add(t,c.d,m,.05*dy,'cor')}
      /* contre-chant du cor : une note tenue par accord, sous l'air */
      if(a>=3&&(ty==='cordes'||ty==='tutti'||ty==='canon')){const m=sous(range(c.tons[1+(o.cc+Math.round(c0.t/c0.d))%2]||c.tons[0],52),mm-1);if(m>=45)add(t,c.d,m,.07*dy,'cor')}
      /* harpe en arpèges, sous l'air */
      if((a>=2&&(ty==='cordes'||ty==='solo'||ty==='orne'||ty==='bois'||ty==='berce'))||(a>=3&&ty==='dialogue')||(a>=4&&ty==='tutti')){const st=u/2,lo2=Math.max(40,Math.min(pole>0?62:55,mm-12));let k=0;
        for(let q=0;q<c.d-1e-6;q+=st,k++)add(t+q,st,range(c.tons[o.motif[k%4]%c.tons.length],lo2),.045*dy,'harpeS')}
      /* timbales sur la fondamentale */
      if(a>=3&&(ty==='tutti'||ty==='cuivres'||ty==='cloches'||(a>=5&&ty!=='solo'&&ty!=='harpe'))){const bi=Math.round(c0.t/bar);if(Math.abs(c0.t-bi*bar)<1e-6&&(ty==='tutti'||bi%4===0))add(t,u,range(c.r,41),.16*dy,'timbale')}}
    if(ty==='tutti'){if(a>=4)add(T,0,0,.6,'cymbale');if(a>=5&&pole<0)add(T,2*bar,range(ton0+tr,60),.07,'tubulaire')}}

  let T=0,trF=a>=4?2:0;intro(T);T+=2*bar;
  types.forEach((ty,i)=>{const fin=i===types.length-1,tr=fin?trF:0;if(fin){pont(T,tr);T+=2*bar}else if(i&&i===(types.length>>1)){intro(T);T+=2*bar}/* une respiration au milieu */passe(T,ty,tr,desc[i]);T+=P.L});
  coda(T,trF);T+=2*bar;ev.sort((x,y)=>x.t-y.t);
  const bpm=A.bpm*G.tempo*(fixe?1:.94+(h%13)/100)*(pole>0?1+.018*a:pole<0?1-.018*a:1);
  return{ev,L:Math.round(T),spu:60/Math.max(40,Math.min(190,bpm))/u,echo:.04,passes,types}}
