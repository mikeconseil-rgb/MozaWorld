/* Zones 1 et 2 : Saint-David-de-Falardeau (Citadelle, décagone) et le Puits des Neuf Édits (Donjon, pentagone). */
function inst(geo,mat,sh){const a=[];return{a,m:null,
  add(x,y,z,sx,sy,sz,ry,rx,rz,e){a.push({x,y,z,sx:sx===undefined?1:sx,sy:sy===undefined?(sx===undefined?1:sx):sy,sz:sz===undefined?(sx===undefined?1:sx):sz,ry:ry||0,rx:rx||0,rz:rz||0,e:e||{},r:rnd()});return a.length-1},
  make(){this.m=IM(geo,mat,Math.max(1,a.length),sh);this.set();return this},
  set(fs,fc){const m=this.m;for(let i=0;i<a.length;i++){const o=a[i];let k=fs?fs(o,i):1,kx,ky,kz;if(typeof k==='number')kx=ky=kz=k;else{kx=k[0];ky=k[1];kz=k[2]}
      put(m,i,o.x,o.y+(o.dy||0),o.z,o.sx*kx,o.sy*ky,o.sz*kz,o.ry,o.rx,o.rz);if(fc){fc(o,i,tc);tint(m,i,tc)}}done(m)}}}
const wneg=lv=>clamp(-lv/7,0,1),wpos=lv=>clamp(lv/7,0,1);
/* Boucle 5 (23 nov. 2026) : couloir de caméra dégagé à l'arrivée. À chaque téléportation (tp, main.js), le héros se pose 9 m
   devant la Pierre d'éveil, face à elle, et la caméra le suit 11,5 m en arrière : plus aucun objet de pôle ni arbre du biome
   ne doit se dresser dans cet axe. On relit la convention de main.js sans la modifier (SPOTS n'existe pas encore au build) :
   point d'arrivée, Pierre 7 m devant lui dans l'axe, héros 9 m en deçà de la Pierre. Coordonnées monde.
   couloir(Z).libre(x,z,h,bas) : faux si l'objet (hauteur h) est à moins de 9 m du segment Pierre → 40 m en arrière
   (14 m s'il dépasse 4 m de haut), ou dans le cône de 25° qui va du héros vers la Pierre sur 30 m ;
   un objet bas (fente, fleur…) n'est écarté qu'à moins de 5 m. Stèles, lutrins, inscriptions et lieux ne passent pas par ici.
   ailleurs(tire) : un objet écarté est retiré au sort ailleurs avec son propre tirage (rrC), pas celui du monde (rnd) :
   la suite de rnd ne bouge pas, donc tout le reste du monde est posé exactement comme avant, et chaque série garde son nombre. */
let _sC=20261123;const rrC=(a,b)=>{_sC=(_sC*1664525+1013904223)>>>0;return a+(b-a)*_sC/4294967296};
function ailleurs(tire){for(let j=0;j<120;j++){const q=tire(rrC);if(q)return q}return null}
const ARRIVEE0={CIT:[-65,89,Math.atan2(.59,-.81)],DON:[-58,0],RES:[-52,-10],ANT:[-84,13],MAR:[-60,0]};
function couloir(Z){if(Z.couloir_)return Z.couloir_;
  let x,z,yaw;const a=ARRIVEE0[Z.id];
  if(a&&a.length===3){x=a[0];z=a[1];yaw=a[2]}else{const s=a||[-27,0],p=Z.w(s[0],s[1]),q=Z.w(s[0]+10,s[1]);x=p[0];z=p[1];yaw=Math.atan2(q[0]-p[0],q[1]-p[1])}
  const fx=Math.sin(yaw),fz=Math.cos(yaw),px=x+fx*7,pz=z+fz*7,hx=px-fx*9,hz=pz-fz*9,tg=Math.tan(25*D2R);
  return Z.couloir_={px,pz,fx,fz,
    d(x,z){const t=clamp(-((x-px)*fx+(z-pz)*fz),0,40);return Math.hypot(x-(px-fx*t),z-(pz-fz*t))},
    cone(x,z){const dx=x-hx,dz=z-hz,l=dx*fx+dz*fz;return l>0&&l<30&&Math.hypot(dx-fx*l,dz-fz*l)<l*tg},
    libre(x,z,h,bas){return bas&&h<=4?this.d(x,z)>=5:this.d(x,z)>=(h>4?14:9)&&!this.cone(x,z)}}}
const onion=(()=>{const p=[[.62,0],[.9,.25],[1,.55],[.88,.9],[.55,1.3],[.25,1.65],[.08,2],[0,2.4]].map(q=>new THREE.Vector2(q[0],q[1]));return new THREE.LatheGeometry(p,10)})();

/* ================= SAINT-DAVID-DE-FALARDEAU, LA VILLE-ÉCORCE ================= */
(()=>{const Z=CIT,KR=60;
Z.info={nom:'Saint-David-de-Falardeau, la Ville-Écorce',sur:'Citadelle · Décagone · Forêt boréale · Inspiration slave',pm:'Oubli',pp:'Mémoire',conteur:'Conteur A, le Chroniqueur amer',
  recit:'Ouliana racla des écorces pendant onze hivers, pour trois mesures de seigle par saison et le droit de dormir dans la tour de la porte. On les lui apportait par paniers, tirées de la boue où les gens de Saint-David-de-Falardeau jetaient tout ce qu\'ils avaient écrit. Elle ne savait pas lire. On l\'avait choisie pour cela. À sa mort, on trouva sous sa paillasse une seule écorce intacte, pliée en huit, que personne ne déplia.',
  pal:['Rondins lessivés jusqu\'au beige d\'écorce morte. La neige efface les contours, les places sont trop vastes pour les rares feux.','Bouleaux pelés, tas de copeaux blancs, ciel bas et lumière de lampe à suif.','Palissade de mélèze brun, bulbes de bois, taïga vert sapin sous une lumière d\'étain.','Écorces lisibles cousues aux murs comme des écailles, lumière de cire derrière les volets.','Chaque rondin gravé et repeint en minium, ocre et malachite. Aube froide et claire, lucioles d\'ambre.']};
Z.atm=atmo({top:['#b3a58d','#6f6a66','#74848f','#5c7fa8','#3566b0'],hor:['#cfc1a8','#a3948a','#b4bdc0','#e8c9a0','#ffc4a0'],sun:['#e8d9c0','#d9b79a','#dfe6ea','#ffd9a0','#ffdcb4'],
  hs:['#d2c6b0','#9a918a','#aab6bd','#a9c0e0','#9fc0ff'],hg:['#8a7b68','#5a4c40','#4a4034','#6a5646','#8a6450'],clc:['#d8ccb6','#8a8078','#c9d0d4','#f0d8c0','#ffd0c0'],wc:['#f0e8dc','#e8e2da','#eef2f6','#fff4e0','#ffe0b0'],
  sunI:[.45,.6,1,1.4,2],hI:[1,.75,.75,.75,.8],fog:[.017,.009,.0042,.003,.0016],el:[28,22,40,18,9],cl:[1,.9,.75,.4,.22],wn:[1,.6,.25,.12,.1],wv:[5,4,2.5,1.5,.4],wd:[3,2,1.5,1,2],ws:[.34,.3,.26,.24,.2],wI:[1,1,1,1.2,2.4],
  exp:[.95,.95,1,1.05,1.05],bl:[.5,.7,.6,.9,1.1],az:38});
const gA=ramp('#d6c9b3','#cbc4b8','#4a3b2c','#bdb6aa','#eef1f6'),gB=ramp('#c4b59c','#e9e6de','#2c4630','#d9d4c8','#dbe6f4'),gC=ramp('#b9ab94','#8a7d6c','#57432f','#8a6a48','#a8683c'),bark=LIN('#e8e2d0');
Z.h=(u,v,lv,n1,n2)=>{const r=Math.hypot(u,v);return lerp(1.6+(n2-.5)*.5,(n1-.42)*18+(n2-.5)*(1.2+1.6*wneg(lv)),sst(66,96,r))+1.2};
Z.col=(u,v,lv,h,n1,n2,n3,x,z,o)=>{const r=Math.hypot(u,v);gA(lv,o);gB(lv,tc2);mix3(o,o,tc2,sst(.36,.6,n1));
  if(r<70){gC(lv,tc2);mix3(o,o,tc2,sst(70,62,r)*.8)}
  const s=sst(.66,.72,n2)*(1-Math.min(1,Math.abs(lv)/3.5));if(s>0)mix3(o,o,bark,s*.8);return 0};

const cLog=ramp('#b5a68c','#a08a72','#5c3f2a','#7a4f30','#8a4a2c'),P7=[LIN('#d9401e'),LIN('#e0a82e'),LIN('#1f8a5a')],
  cRoof=ramp('#6b5a48','#4a3c30','#3a2a20','#5a3a26','#7a2a1c'),cDome=ramp('#5f4f40','#6a5648','#6e5d4c','#9a7a4a','#c8902e'),
  cSpr=ramp('#a39a86','#5a6058','#1f3d2a','#1f4a34','#1c6a4a'),cBir=ramp('#c9b09a','#d8c8b8','#eeeae0','#f2eee6','#fbf8f0'),cCrown=ramp('#8a8068','#8a8a5a','#9aa84a','#c8b040','#e8b030');
const logs=inst(cyl(.38,.72,9,6,0,4.5,0),M(0xffffff)),towers=inst(cyl(2.9,3.3,13,8,0,6.5,0),M(0xffffff)),troofs=inst(new THREE.ConeGeometry(4.3,7.5,8).translate(0,16.7,0),M(0xffffff)),
  walk_=inst(new THREE.BoxGeometry(1,.5,2.6),M(0x4a3524)),bodies=inst(cyl(1,1,1,8,0,.5,0),M(0xffffff)),domes=inst(onion,M(0xffffff,{roughness:.45})),
  letters=inst(new THREE.BoxGeometry(.7,.9,.08),M(0xf2ecdc,{roughness:.6}),false),wins=inst(new THREE.BoxGeometry(.55,1.2,.12),new THREE.MeshBasicMaterial({color:0xffffff}),false),
  spruce=inst(merge([[new THREE.ConeGeometry(2.9,6,7).translate(0,5,0)],[new THREE.ConeGeometry(2.2,5,7).translate(0,8.4,0)],[new THREE.ConeGeometry(1.4,4.4,7).translate(0,11.6,0)],[cyl(.35,.45,2.4,5,0,1.2,0),0x3a2a1e]]),M(0xffffff,{vertexColors:true})),
  birch=inst(cyl(.16,.3,9,5,0,4.5,0),M(0xffffff,{roughness:.6})),crown=inst(new THREE.IcosahedronGeometry(2.6,0).scale(1,1.25,1),M(0xffffff)),
  shav=inst(new THREE.ConeGeometry(2.2,1.6,6).translate(0,.8,0),M(0xf0ebe0));
const stairGeo=[];
Z.build=()=>{const gy=x=>groundZ(Z,x[0],x[1],0);
  /* palissade, chemin de ronde, tours */
  const gates=[0,4,6];
  for(let k=0;k<10;k++){const a0=(-108+36*k)*D2R,a1=a0+36*D2R,ax=[KR*Math.cos(a0),KR*Math.sin(a0)],bx=[KR*Math.cos(a1),KR*Math.sin(a1)],len=Math.hypot(bx[0]-ax[0],bx[1]-ax[1]),
      rot=Math.atan2(bx[1]-ax[1],bx[0]-ax[0]),n=30,gate=gates.includes(k),mx=(ax[0]+bx[0])/2,mz=(ax[1]+bx[1])/2,am=(a0+a1)/2;
    for(let i=0;i<n;i++){if(gate&&i>=12&&i<18)continue;const t=(i+.5)/n,x=lerp(ax[0],bx[0],t),z=lerp(ax[1],bx[1],t);
      logs.add(x,gy([x,z])-.4,z,1,rr(.92,1.16),1,rnd()*6,0,0,{k:(k*30+i)%3,band:Math.floor(i/3)%3,side:k});
      for(let q=0;q<2;q++)letters.add(x+Math.cos(am)*.75,gy([x,z])+rr(1.2,7.5),z+Math.sin(am)*.75,1,1,1,PI/2-am+rr(-.2,.2),0,rr(-.3,.3))}
    if(gate){const g=len*.2;for(const s of[-1,1]){const c=s*(g/2+(len-g)/4);sBox(Z,mx+Math.cos(rot)*c,mz+Math.sin(rot)*c,(len-g)/4,.8,rot,-6,9.4)}
      /* linteau de la porte */
      for(let i=12;i<18;i++){const t=(i+.5)/n,x=lerp(ax[0],bx[0],t),z=lerp(ax[1],bx[1],t);logs.add(x,gy([x,z])+6.6,z,1,.35,1,0,0,0,{k:i%3,band:1})}}
    else sBox(Z,mx,mz,len/2,.8,rot,-6,9.4);
    const wx=mx-Math.cos(am)*2.1,wz=mz-Math.sin(am)*2.1;walk_.add(wx,gy([wx,wz])+6.1,wz,len+1.5,1,1,-rot);sBox(Z,wx,wz,len/2+.6,1.3,rot,7.2,7.75);
    const tx=(KR+2.6)*Math.cos(a0),tz=(KR+2.6)*Math.sin(a0),ty=gy([tx,tz])-1;towers.add(tx,ty,tz);troofs.add(tx,ty,tz,1,1,1,0,0,0,{k:k%2});sCyl(Z,tx,tz,2.7,-6,14);
    if(k===2||k===7){const d=[Math.cos(rot),Math.sin(rot)],ix=mx-Math.cos(am)*4.6,iz=mz-Math.sin(am)*4.6;
      stairs(Z,ix-d[0]*15,iz-d[1]*15,2.8,ix-d[0]*1,iz-d[1]*1,7.75,2.2,stairGeo,0x5a4028);sBox(Z,ix+d[0]*1.2,iz+d[1]*1.2,2.3,2.4,rot,7.2,7.75);stairGeo.push([box(4.6,.5,4.8,ix+d[0]*1.2,7.5,iz+d[1]*1.2,-rot),0x5a4028])}}
  /* églises de bois */
  const church=(x,z,s,big)=>{const y=gy([x,z])-.3;bodies.add(x,y,z,7*s,14*s,7*s);sCyl(Z,x,z,7*s,-6,y+14*s);
    bodies.add(x,y+14*s,z,4.6*s,9*s,4.6*s);sCyl(Z,x,z,4.6*s,y+14*s,y+23*s);bodies.add(x,y+23*s,z,2.2*s,4*s,2.2*s);domes.add(x,y+27*s,z,4.2*s,4.2*s,4.2*s,0,0,0,{k:big?0:1});
    sCyl(Z,x,z,2.2*s,y+23*s,y+30*s);
    for(let i=0;i<4;i++){const a=i*PI/2+PI/4,dx=Math.cos(a)*5.9*s,dz=Math.sin(a)*5.9*s;if(big){bodies.add(x+dx,y+14*s,z+dz,1.2*s,3.4*s,1.2*s);domes.add(x+dx,y+17.4*s,z+dz,2*s,2*s,2*s,0,0,0,{k:1+i%2})}}
    for(let i=0;i<8;i++){const a=i*PI/4+PI/8;wins.add(x+Math.cos(a)*6.7*s,y+rr(5,9)*s,z+Math.sin(a)*6.7*s,s,s,s,PI/2-a);wins.add(x+Math.cos(a)*4.4*s,y+18*s,z+Math.sin(a)*4.4*s,s,s,s,PI/2-a)}
    return y};
  const y0=church(0,0,1,true);
  /* escalier en vis autour de la grande église, jusqu'à la galerie puis au pied du bulbe */
  const spiral=(r,ya,yb,a0,w)=>{const n=Math.ceil((yb-ya)/.5);for(let i=0;i<n;i++){const a=a0+i*(1.25/r),x=Math.cos(a)*r,z=Math.sin(a)*r,y=ya+(i+1)*.5;
      sBox(Z,x,z,.95,w,a+PI/2,y-.6,y);stairGeo.push([box(1.7,.3,w*2,x,y-.15,z,-(a+PI/2)),0x6a4a2c])}};
  spiral(8.3,y0,y0+14,2.2,1.3);spiral(5.6,y0+14,y0+23,.4,1.0);
  Z.top=[1.9,y0+23.6,2.8];
  for(let i=0;i<4;i++){const a=i*PI/2+.5;church(Math.cos(a)*31,Math.sin(a)*31,.55,false)}
  mesh(merge(stairGeo),M(0xffffff,{vertexColors:true}));
  /* forêt */
  const CL=couloir(Z);
  for(let i=0;i<340;i++){const a=rnd()*TAU,r=rr(76,152);let x=Math.cos(a)*r,z=Math.sin(a)*r;if(!inPoly(Z.poly,x,z)||dPoly(Z.poly,x,z)<5)continue;
    /* boucle 5 (23 nov.) : un arbre dans le couloir d'arrivée est retiré au sort ailleurs, de la même sorte (sapin ou bouleau) */
    const sapin=N1(x*1.7,z*1.7+30)>.48;
    if(!CL.libre(x,z,12)){const q=ailleurs(R=>{const a2=R(0,TAU),r2=R(76,152),x2=Math.cos(a2)*r2,z2=Math.sin(a2)*r2;
        return inPoly(Z.poly,x2,z2)&&dPoly(Z.poly,x2,z2)>=5&&(N1(x2*1.7,z2*1.7+30)>.48)===sapin&&CL.libre(x2,z2,12)?[x2,z2]:null});
      if(!q)continue;x=q[0];z=q[1]}
    if(sapin)spruce.add(x,gy([x,z])-.3,z,rr(.8,1.5),rr(.9,1.7),rr(.8,1.5),rnd()*6);
    else{const s=rr(.8,1.3);birch.add(x,gy([x,z])-.3,z,s,s,s,0,rr(-.06,.06),rr(-.06,.06));crown.add(x,gy([x,z])+8.2*s,z,s,s,s,rnd()*6)}}
  for(let i=0;i<26;i++){const a=rnd()*TAU,r=rr(8,52),x=Math.cos(a)*r,z=Math.sin(a)*r;shav.add(x,gy([x,z])-.2,z,rr(.5,1.2),rr(.5,1.3),rr(.5,1.2),rnd()*6)}
  for(let i=0;i<9;i++){const x=-96+rr(-7,7),z=-58+rr(-7,7);shav.add(x,gy([x,z])-.2,z,rr(.6,1.3),rr(.6,1.4),rr(.6,1.3))}
  for(const o of[logs,towers,troofs,walk_,bodies,domes,letters,wins,spruce,birch,crown,shav])o.make();Z.logs=logs;Z.cLog=cLog;Z.P7=P7;
  Z.flies=points(240,.9);Z.fseed=[];for(let i=0;i<240;i++)Z.fseed.push([rnd()*TAU,rr(6,74),rr(1,20),rnd()*9]);
  Z.fires=points(6,5);Z.firePos=[[20,22],[-24,12],[8,-30],[-38,-34],[40,-8],[-6,44]];
  secret(Z,Z.top,'L\'écorce pliée en huit','Tout en haut, au pied du bulbe. Personne ne l\'a jamais dépliée, et vous non plus.');
  const g4=(-108+36*4+18)*D2R;secret(Z,[Math.cos(g4)*(KR*Math.cos(18*D2R)-2.1),gy([0,0])+8.9,Math.sin(g4)*(KR*Math.cos(18*D2R)-2.1)],'Le racloir d\'Ouliana','Sur le chemin de ronde, au-dessus de la porte où elle dormait. Le tesson est encore blanc d\'aubier.');
  secret(Z,[-96,groundZ(Z,-96,-58,-7)+1.5,-58],'Le nom du frère noyé','Sous les copeaux, une écorce que la racleuse a oublié de gratter. Elle n\'apparaît que lorsque la ville oublie.',lv=>lv<=-4);
};
Z.update=lv=>{const n=wneg(lv),p=wpos(lv);
  logs.set(o=>[1,o.r<n*.4?.3:1,1],(o,i,c)=>{cLog(lv,c);const s=.8+.4*o.r;c[0]*=s;c[1]*=s;c[2]*=s;if(p>0)mix3(c,c,P7[o.e.band],sst(.15,.95,p*(.7+.6*o.r)))});
  towers.set(null,(o,i,c)=>cLog(lv,c));troofs.set(null,(o,i,c)=>{cRoof(lv,c);if(p>0)mix3(c,c,P7[o.e.k*2],p*.85)});
  bodies.set(null,(o,i,c)=>{cLog(lv,c);c[0]*=1.15;c[1]*=1.12;c[2]*=1.1;if(p>0)mix3(c,c,P7[i%3],p*.45)});
  domes.set(null,(o,i,c)=>{cDome(lv,c);if(p>0)mix3(c,c,P7[o.e.k%3],sst(.3,1,p))});
  letters.set(o=>sst(.1+o.r*.5,.5+o.r*.5,p));
  wins.m.visible=p>.05;wins.m.material.color.setRGB(3.2*p,1.9*p,.6*p);
  spruce.set(null,(o,i,c)=>{cSpr(lv,c);const s=.8+.4*o.r;c[0]*=s;c[1]*=s;c[2]*=s});
  birch.set(null,(o,i,c)=>cBir(lv,c));crown.set(o=>clamp(1+lv/6,0,1.25),(o,i,c)=>{cCrown(lv,c);c[1]*=.85+.3*o.r});
  shav.set(o=>sst(-1,-3.5,lv)*(.6+.4*sst(-7.5,-4,lv)));
  Z.flyK=sst(2.5,7,lv);Z.fireK=sst(-2,-6,lv)};
Z.tick=(t)=>{const F=Z.flies,k=Z.flyK,fk=fogK(0,8,0);F.visible=k>0;if(k>0)for(let i=0;i<240;i++){const s=Z.fseed[i],a=s[0]+t*.05*(1+s[3]*.1),r=s[1]+Math.sin(t*.3+s[3])*4;
    F.P[i*3]=Math.cos(a)*r;F.P[i*3+1]=3+s[2]+Math.sin(t*.7+s[3]*3)*1.5;F.P[i*3+2]=Math.sin(a)*r;const b=k*(1.2+Math.sin(t*2+s[3]*7))*(i<240*k?1:0)*fk;F.C[i*3]=3*b;F.C[i*3+1]=1.7*b;F.C[i*3+2]=.35*b}
  if(k>0)F.up();const G=Z.fires;G.visible=Z.fireK>0;if(Z.fireK>0){for(let i=0;i<6;i++){const q=Z.firePos[i],b=Z.fireK*(1.6+Math.sin(t*9+i*5)*.5)*fk;G.P[i*3]=q[0];G.P[i*3+1]=3.4;G.P[i*3+2]=q[1];G.C[i*3]=3*b;G.C[i*3+1]=1.3*b;G.C[i*3+2]=.3*b}G.up()}};
/* ---------- Embellie de Noël (25 déc. 2026, « travailler la zone web Falardeau pour la rendre belle ») ----------
   La ville n'avait que ses cinq églises et sa palissade : l'intérieur était une place vide. On y pose un village vivant :
   - 26 cabanes de rondins (isbas) à pignon, toit enneigé, fenêtres encadrées de bois sculpté, cheminée qui fume ;
   - des lanternes le long des trois rues qui vont des portes à la grande église, et des chemins de neige tassée ;
   - de la neige sur la cime des sapins, des croix dorées au sommet des bulbes, une aurore boréale au-dessus de la ville.
   −7 (Oubli) : cabanes affaissées et ensevelies, fenêtres mortes, ni fumée ni lanterne, plus d'aurore.
   0 : quelques fenêtres et lanternes allumées, fumées grises. +7 (Mémoire) : toutes les fenêtres brillent, cadres peints
   minium, ocre et malachite comme la palissade, fumées blanches, aurore verte et rose.
   Tirages : hasard à part (rrE), pour que le reste du monde soit posé exactement comme avant. Coût : 7 séries et 3 nuages
   de points de plus (10 appels de dessin), environ 25 000 triangles. */
let _sE=20261225;const rrE=(a,b)=>{_sE=(_sE*1664525+1013904223)>>>0;return a+(b-a)*_sE/4294967296};
const GATES=[0,4,6].map(k=>(-108+36*k+18)*D2R),CHAP=[0,1,2,3].map(i=>{const a=i*PI/2+.5;return[Math.cos(a)*31,Math.sin(a)*31]}),
  FEUX=[[20,22],[-24,12],[8,-30],[-38,-34],[40,-8],[-6,44]],STAIRA=[2,7].map(k=>(-108+36*k+18)*D2R);
const dRue=(x,z)=>{let d=1e9;for(const g of GATES){const c=Math.cos(g),s=Math.sin(g),l=clamp(x*c+z*s,0,KR+8);d=Math.min(d,Math.hypot(x-c*l,z-s*l))}return d};
const angD=(a,b)=>Math.abs(Math.atan2(Math.sin(a-b),Math.cos(a-b)));
/* cabane : pignon sur rue (+z), 5 m de large, 6,4 m de profondeur, toit à 38° */
const PIT=38*D2R,HS=2.9,SL=HS/Math.cos(PIT),RISE=HS*Math.tan(PIT),WALLH=3.4;
const gable=(()=>{const r=2.5/Math.sin(60*D2R),g=new THREE.CylinderGeometry(r,r,6.4,3);g.rotateX(-PI/2);g.scale(1,RISE*.86/(1.5*r),1);g.translate(0,WALLH+r*.5*RISE*.86/(1.5*r),0);return g})();
const isbaGeo=merge([[box(5,WALLH,6.4,0,WALLH/2,0),0xffffff],[gable,0xf0e6d8],
  ...[.45,1.1,1.75,2.4,3.05].map(y=>[box(5.16,.14,6.56,0,y,0),0x9a8a78]),
  ...[[-2.5,-3.2],[2.5,-3.2],[-2.5,3.2],[2.5,3.2]].map(q=>[cyl(.22,.22,WALLH+.2,6,q[0],WALLH/2,q[1]),0xd8c8b0]),
  [box(SL,.26,7.2,-HS/2,WALLH+RISE/2,0,0,0,PIT),0x8a8a8a],[box(SL,.26,7.2,HS/2,WALLH+RISE/2,0,0,0,-PIT),0x8a8a8a],
  [box(.7,2.4,.7,1.2,WALLH+1.9,-1.4),0x8a8a8a],[box(1.8,.36,1.3,0,.18,3.85),0x7a6a5a],[box(.95,1.95,.1,0,.98,3.24),0x3a2a20]]);
const trimGeo=merge([...[-1.55,1.55].flatMap(x=>[[box(1.05,1.4,.1,x,1.95,3.26)],[box(1.3,.2,.16,x,2.75,3.28)],[box(.5,.22,.14,x,2.95,3.28,0,0,PI/4)],[box(1.25,.14,.18,x,1.18,3.28)]]),
  [box(.72,.72,.1,0,WALLH+.75,3.26)],[box(SL+.1,.14,.2,-HS/2,WALLH+RISE/2+.18,3.62,0,0,PIT)],[box(SL+.1,.14,.2,HS/2,WALLH+RISE/2+.18,3.62,0,0,-PIT)],
  [box(.16,1.1,.16,0,WALLH+RISE+.4,3.62)]]);
const snowGeo=(()=>{const nx=Math.sin(PIT),ny=Math.cos(PIT);return merge([[box(SL-.1,.32,7.0,-HS/2-nx*.2,WALLH+RISE/2+ny*.26,0,0,0,PIT)],[box(SL-.1,.32,7.0,HS/2+nx*.2,WALLH+RISE/2+ny*.26,0,0,0,-PIT)],
  [box(.8,.25,.8,1.2,WALLH+3.2,-1.4)]])})();
const glassGeo=merge([[box(.78,1.05,.06,-1.55,1.95,3.3)],[box(.78,1.05,.06,1.55,1.95,3.3)],[box(.45,.45,.06,0,WALLH+.75,3.3)],
  [box(.06,1.0,.8,-2.56,1.9,1.2)],[box(.06,1.0,.8,2.56,1.9,1.2)],[box(.06,1.0,.8,-2.56,1.9,-1.4)],[box(.06,1.0,.8,2.56,1.9,-1.4)]]);
const isbas=inst(isbaGeo,M(0xffffff,{vertexColors:true})),trims=inst(trimGeo,M(0xffffff,{roughness:.6})),snows=inst(snowGeo,M(0xffffff,{roughness:.75}),false),
  glass=inst(glassGeo,new THREE.MeshBasicMaterial({color:0xffffff}),false),
  posts=inst(merge([[cyl(.09,.13,3,5,0,1.5,0),0x2a2420],[box(.16,.16,.9,0,2.85,.35),0x2a2420],[box(.42,.5,.42,0,2.55,.75),0xe8d8b0],[new THREE.ConeGeometry(.38,.32,4).rotateY(PI/4).translate(0,2.96,.75),0x2a2420]]),M(0xffffff,{vertexColors:true})),
  caps=inst(new THREE.ConeGeometry(.92,2.75,7).translate(0,12.45,0),M(0xffffff,{roughness:.75}),false),
  crosses=inst(merge([[box(.14,1.8,.14,0,.9,0)],[box(.9,.12,.12,0,1.35,0)],[box(.55,.1,.1,0,.62,0,0,0,-.35)]]),M(0xffffff,{roughness:.35,metalness:.6}),false);
const cWall=ramp('#a99c86','#8e7a64','#6a4a32','#7c5236','#8a5230'),cRf=ramp('#7d7468','#4e4238','#3e3026','#4a3020','#5a2a1a'),
  cSnow=ramp('#e6e9ee','#dfe3e8','#eef2f7','#fff6ea','#fff0e0'),cTrim=ramp('#c9c3b6','#d6cfc2','#efe6d2','#f4ead6','#fff4e0'),cGold=ramp('#6a6458','#8a7a50','#c89a3a','#e0b040','#ffd060');
const SM=26*9,smokeSeed=[];let smoke=null,lamp=null,aurora=null;const LP=[];
const vieuxBuild=Z.build;
Z.build=()=>{vieuxBuild();const s0=_s;const gy=(x,z)=>groundZ(Z,x,z,0);
  /* cabanes : deux anneaux, loin des rues, des chapelles, des feux, des escaliers de la palissade et de la grande église */
  const ok=(x,z)=>{const r=Math.hypot(x,z),a=Math.atan2(z,x);if(r<15||dRue(x,z)<7.5)return false;
    for(const c of CHAP)if(Math.hypot(x-c[0],z-c[1])<10.5)return false;for(const f of FEUX)if(Math.hypot(x-f[0],z-f[1])<6.5)return false;
    if(r>43)for(const s of STAIRA)if(angD(a,s)<.36)return false;
    for(const o of isbas.a)if(Math.hypot(x-o.x,z-o.z)<9.2)return false;return r<53};
  for(const [r0,n] of [[47.5,18],[38.5,14],[21,8]]){const a0=rrE(0,TAU);for(let i=0;i<n;i++){const a=a0+i*TAU/n+rrE(-.08,.08),r=r0+rrE(-1.6,1.6),x=Math.cos(a)*r,z=Math.sin(a)*r;
      if(!ok(x,z))continue;const ry=Math.atan2(-x,-z)+rrE(-.12,.12),y=gy(x,z)-.25,s=rrE(.9,1.1);
      const e={k:isbas.a.length,lit:rrE(0,1),tilt:rrE(-1,1),ph:rrE(0,9),y};
      isbas.add(x,y,z,s,s,s,ry,0,0,e);trims.add(x,y,z,s,s,s,ry,0,0,e);snows.add(x,y,z,s,s,s,ry,0,0,e);glass.add(x,y,z,s,s,s,ry,0,0,e);
      sBox(Z,x+Math.sin(ry)*.35*s,z+Math.cos(ry)*.35*s,2.7*s,3.6*s,-ry,-6,y+WALLH*s)}}
  /* lanternes le long des trois rues */
  for(const g of GATES){const c=Math.cos(g),s=Math.sin(g);for(let l=15;l<=55;l+=8)for(const sd of[-1,1]){const x=c*l-s*sd*3.6,z=s*l+c*sd*3.6;
      let libre=true;for(const q of CHAP)if(Math.hypot(x-q[0],z-q[1])<6)libre=false;for(const o of isbas.a)if(Math.hypot(x-o.x,z-o.z)<4.5)libre=false;if(Math.hypot(x-Math.cos(1.745)*12,z-Math.sin(1.745)*12)<7)libre=false;if(!libre)continue;
      posts.add(x,gy(x,z)-.2,z,1,1,1,Math.atan2(s*sd,-c*sd),0,0,{t:rrE(-1,1),ph:rrE(0,9)});
      const o=posts.a[posts.a.length-1],fx=Math.sin(o.ry),fz=Math.cos(o.ry);LP.push([x+fx*.75,gy(x,z)-.2+2.55,z+fz*.75,o.e.ph])}}
  /* neige sur la cime des sapins (mêmes places que les sapins) et croix sur les bulbes */
  for(const o of spruce.a)caps.add(o.x,o.y,o.z,o.sx*1.04,o.sy*1.01,o.sz*1.04,o.ry,0,0,{r:o.r});
  for(const o of domes.a){const big=o.sx>3;crosses.add(o.x,o.y+2.36*o.sy,o.z,big?1.3:.7,big?1.3:.7,big?1.3:.7,rrE(0,PI))}
  for(const o of[isbas,trims,snows,glass,posts,caps,crosses])o.make();
  smoke=points(SM,3.2,{blending:THREE.NormalBlending,opacity:.34});for(let i=0;i<SM;i++)smokeSeed.push([i%isbas.a.length,rrE(0,1),rrE(0,TAU),rrE(.6,1.4)]);
  lamp=points(Math.max(1,LP.length),1.5);
  /* aurore boréale : un rideau courbe au nord de la ville, additif, sans brouillard */
  {const N=72,pos=[],uv=[],idx=[];for(let i=0;i<=N;i++){const t=i/N,a=lerp(-2.4,-0.6,t),R=430+70*Math.sin(t*5.3),x=Math.cos(a)*R,z=Math.sin(a)*R;
      for(const j of[0,1]){pos.push(x,j?330+40*Math.sin(t*7.1):150+25*Math.sin(t*4.3+1),z);uv.push(t,j)}if(i<N){const b=i*2;idx.push(b,b+1,b+2,b+1,b+3,b+2)}}
    const g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.Float32BufferAttribute(pos,3));g.setAttribute('uv',new THREE.Float32BufferAttribute(uv,2));g.setIndex(idx);
    aurora=new THREE.Mesh(g,new THREE.ShaderMaterial({uniforms:{t:{value:0},k:{value:0}},transparent:true,depthWrite:false,fog:false,side:THREE.DoubleSide,blending:THREE.AdditiveBlending,
      vertexShader:'varying vec2 vU;uniform float t;void main(){vU=uv;vec3 p=position;p.x+=sin(uv.x*9.+t*.13)*18.*uv.y;p.z+=cos(uv.x*7.-t*.11)*14.*uv.y;gl_Position=projectionMatrix*modelViewMatrix*vec4(p,1.);}',
      fragmentShader:'varying vec2 vU;uniform float t,k;void main(){float y=vU.y,x=vU.x;'+
        'float b=.5+.5*sin(x*21.+t*.35+sin(x*6.-t*.17)*2.5);b=b*b*(.75+.25*sin(x*57.-t*.6));'+
        'float a=smoothstep(0.,.12,y)*pow(1.-y,1.6)*b*smoothstep(0.,.08,x)*(1.-smoothstep(.92,1.,x));'+
        'vec3 c=mix(vec3(.15,1.,.55),vec3(.95,.3,.85),smoothstep(.35,.95,y));gl_FragColor=vec4(c*a*k,1.);}'}));
    aurora.frustumCulled=false;aurora.renderOrder=-1;scene.add(aurora)}
  _s=s0;   /* inst.add tire o.r avec rnd() : on rend au monde son hasard, le reste est posé exactement comme avant */
};
const vieuxUpdate=Z.update;
Z.update=lv=>{vieuxUpdate(lv);const n=wneg(lv),p=wpos(lv);
  isbas.a.forEach(o=>{o.rz=o.e.tilt*n*.16;o.dy=-n*1.5});
  isbas.set(o=>[1,1-.35*n,1],(o,i,c)=>{cWall(lv,c);const s=.85+.3*o.r;c[0]*=s;c[1]*=s;c[2]*=s});
  trims.a.forEach(o=>{o.rz=o.e.tilt*n*.16;o.dy=-n*1.5});
  trims.set(o=>[1,1-.35*n,1],(o,i,c)=>{cTrim(lv,c);if(p>0)mix3(c,c,P7[o.e.k%3],sst(.2,1,p)*.85)});
  snows.a.forEach(o=>{o.rz=o.e.tilt*n*.16;o.dy=-n*1.5});
  snows.set(o=>[1,(1-.35*n)*(1+.8*n),1],(o,i,c)=>cSnow(lv,c));
  glass.a.forEach(o=>{o.rz=o.e.tilt*n*.16;o.dy=-n*1.5});
  const fen=clamp(.5+.5*sst(-1,6,lv),0,1)*(1-sst(-1.5,-4.5,lv));
  glass.set(o=>[1,1-.35*n,1],(o,i,c)=>{const on=o.e.lit<fen?1:0,b=on*(1.6+1.6*p);c[0]=on?b*1.9:.05;c[1]=on?b*1.15:.05;c[2]=on?b*.42:.06});
  posts.set(null,(o,i,c)=>{c[0]=c[1]=c[2]=1});posts.a.forEach(o=>{o.rz=o.e.t*n*.5});posts.set();
  caps.set(null,(o,i,c)=>{cSpr(lv,tc2);cSnow(lv,c);mix3(c,tc2,c,.95-.45*p)});
  crosses.set(o=>sst(-5,-1,lv),(o,i,c)=>cGold(lv,c));
  Z.smokeK=sst(-4.5,-1,lv)*(.55+.45*p);Z.lampK=sst(-3,1.5,lv)*(.7+.5*p);Z.aurK=sst(1,7,lv)*1.25+sst(-1,1,lv)*.18*(1-p)};
const vieuxTick=Z.tick;
Z.tick=(t,dt)=>{vieuxTick(t,dt);if(!smoke)return;const near=Math.hypot(camera.position.x,camera.position.z)<300,fk=fogK(0,8,0);
  const S=smoke,k=Z.smokeK||0;S.visible=near&&k>0;
  if(S.visible){const lv=Z.lv,wc=lv>0?.92:.62;for(let i=0;i<SM;i++){const s=smokeSeed[i],o=isbas.a[s[0]];if(!o){S.P[i*3+1]=-999;continue}
      const lit=o.e.lit<.35+.65*k;if(!lit){S.P[i*3+1]=-999;continue}
      const ph=(t*.09*s[3]+s[1])%1,cx=o.x+(Math.cos(o.ry)*1.2-Math.sin(o.ry)*1.4)*o.sx,cz=o.z+(-Math.sin(o.ry)*1.2-Math.cos(o.ry)*1.4)*o.sx;
      S.P[i*3]=cx+ph*9+Math.sin(s[2]+t*.4)*ph*2.2;S.P[i*3+1]=o.y+(WALLH+3.3)*o.sy+ph*15;S.P[i*3+2]=cz+ph*4+Math.cos(s[2]+t*.3)*ph*2;
      const f=Math.sin(ph*PI)*k*fk;S.C[i*3]=wc*f;S.C[i*3+1]=wc*f;S.C[i*3+2]=(wc+.04)*f}S.up()}
  const Lm=lamp,lk=Z.lampK||0;Lm.visible=near&&lk>0;
  if(Lm.visible){for(let i=0;i<LP.length;i++){const q=LP[i],b=lk*(1.5+.25*Math.sin(t*6+q[3])+.1*Math.sin(t*17+q[3]*3))*fk;Lm.P[i*3]=q[0];Lm.P[i*3+1]=q[1];Lm.P[i*3+2]=q[2];
      Lm.C[i*3]=2.9*b;Lm.C[i*3+1]=1.6*b;Lm.C[i*3+2]=.55*b}Lm.up()}
  const ak=Z.aurK||0;aurora.visible=near&&ak>.01;if(aurora.visible){aurora.material.uniforms.t.value=t;aurora.material.uniforms.k.value=ak}};
/* chemins de neige tassée des portes à la grande église, et plaques de neige sur la boue de la taïga autour de 0 */
const cPath=ramp('#cbc2b2','#9a8a76','#6a503a','#8a6a4a','#c8b49a'),vieuxCol=Z.col;
Z.col=(u,v,lv,h,n1,n2,n3,x,z,o)=>{const e=vieuxCol(u,v,lv,h,n1,n2,n3,x,z,o),r=Math.hypot(x,z);
  if(r<KR+10){const w=sst(3.4,1.4,dRue(x,z)+(n2-.5)*1.6)*sst(9,12,r);if(w>0){cPath(lv,tc2);mix3(o,o,tc2,w*.8)}}
  const s=sst(.5,.6,n2+(n1-.5)*.4)*(1-sst(1.5,4.5,Math.abs(lv)))*sst(190,140,r);if(s>0){cSnow(lv,tc2);mix3(o,o,tc2,s*.85)}
  return e};
/* ---------- Le porche, la cloche, les traces de Mia, les passants et les traîneaux, la cloche et le vent (25 déc. 2026, « tout ») ----------
   La chronique (chroniques-donnees.js, CIT) : « un porche de mélèze penche sous le givre », « quarante clous bordent le pignon du porche »,
   « dans la neige, les traces de Mia mènent jusqu'au porche ». Le porche est posé contre la grande église, du côté libre de l'escalier en vis
   (100°), face à la porte par où l'on arrive (126°). Les traces partent du point d'arrivée, passent cette porte et suivent la rue.
   −7 : porche penché sous le givre, cloche muette, plus une trace, rues vides. +7 : clous dorés, lanternes du porche, foule et traîneaux. */
const PA=100*D2R,PX=Math.cos(PA)*6.6,PZ=Math.sin(PA)*6.6,PRY=Math.atan2(Math.cos(PA),Math.sin(PA));
const porcheGeo=(()=>{const P=[],w=0x8a6a4a,d=0x5a3e28;P.push([box(4.6,.4,4.2,0,.2,2.1),d],[box(3.2,.25,1.2,0,.1,4.6),d]);
  for(const x of[-2,2])for(const z of[.5,3.9])P.push([cyl(.16,.2,3.3,6,x,1.85,z),w]);
  P.push([box(4.4,.3,.3,0,3.5,3.9),w],[box(4.4,.3,.3,0,3.5,.5),w],[box(.3,.3,3.6,-2,3.5,2.2),w],[box(.3,.3,3.6,2,3.5,2.2),w]);
  const pit=40*D2R,hs=2.7,sl=hs/Math.cos(pit),ri=hs*Math.tan(pit);
  P.push([box(sl,.22,4.8,-hs/2,3.65+ri/2,2.2,0,0,pit),0x4a3a2c],[box(sl,.22,4.8,hs/2,3.65+ri/2,2.2,0,0,-pit),0x4a3a2c]);
  {const r=2.4/Math.sin(60*D2R),g=new THREE.CylinderGeometry(r,r,.16,3);g.rotateX(-PI/2);const k=(ri*.85)/(1.5*r);g.scale(1,k,1);g.translate(0,3.65+r*.5*k,4.45);P.push([g,0xb08a5a])}
  P.push([box(sl+.2,.18,.24,-hs/2,3.8+ri/2,4.62,0,0,pit),0xd8c0a0],[box(sl+.2,.18,.24,hs/2,3.8+ri/2,4.62,0,0,-pit),0xd8c0a0],[box(.14,1.0,.14,0,3.65+ri+.35,4.62),0xd8c0a0]);
  P.push([box(.16,.16,2.0,0,3.2,3.6),d]);return{g:merge(P),sl,pit,hs,ri}})();
const clousGeo=(()=>{const P=[],q=porcheGeo;for(const s of[-1,1])for(let i=0;i<20;i++){const t=(i+.5)/20,x=s*(q.hs-q.hs*t),y=3.8+q.ri*t+.12;P.push([new THREE.SphereGeometry(.075,5,3).translate(x,y,4.76)])}
  return merge(P)})();
const clocheGeo=(()=>{const p=[[.0,.95],[.18,.94],[.28,.85],[.32,.6],[.38,.3],[.5,.05],[.52,0],[.46,0]].map(q=>new THREE.Vector2(q[0],q[1]-.95));
  return merge([[new THREE.LatheGeometry(p,12)],[new THREE.SphereGeometry(.09,6,4).translate(0,-.85,0)],[box(.08,.25,.08,0,.1,0)]])})();
const disque=(r,n,x,z)=>new THREE.CircleGeometry(r,n).rotateX(-PI/2).translate(x,.01,z),pattesGeo=merge([[disque(.08,6,0,0)],[disque(.038,4,-.07,.1)],[disque(.038,4,0,.13)],[disque(.038,4,.07,.1)]]);
const genGeo=merge([[new THREE.ConeGeometry(.42,1.35,6).translate(0,.68,0),0xffffff],[new THREE.SphereGeometry(.19,6,4).translate(0,1.52,0),0xf0d0b8],[new THREE.ConeGeometry(.22,.3,6).translate(0,1.75,0),0x5a4030],
  [box(.5,.12,.12,0,1.18,0),0xffffff]]);
const trainGeo=merge([[box(1.4,.45,2.4,0,.6,0),0xffffff],[box(1.4,.8,.3,0,1.0,-1.1),0xffffff],[box(.12,.12,2.9,-.62,.15,.1),0x2a2420],[box(.12,.12,2.9,.62,.15,.1),0x2a2420],
  [box(.1,.5,.1,-.62,.4,.9),0x2a2420],[box(.1,.5,.1,.62,.4,.9),0x2a2420],[box(.1,.5,.1,-.62,.4,-.8),0x2a2420],[box(.1,.5,.1,.62,.4,-.8),0x2a2420],
  [box(.06,.06,2.2,-.45,.95,2.4),0x3a2a20],[box(.06,.06,2.2,.45,.95,2.4),0x3a2a20],
  [box(.9,1.0,2.1,0,1.65,3.9),0x5a3a26],[box(.45,.95,.5,0,2.4,5.1,0,-.6),0x5a3a26],[box(.36,.4,.75,0,2.75,5.45),0x4a2e1e],
  ...[[-.32,3.1],[.32,3.1],[-.32,4.7],[.32,4.7]].map(q=>[box(.18,1.2,.18,q[0],.6,q[1]),0x4a2e1e]),[box(.7,.5,.12,0,2.6,3.0,0,.3),0xc8321e]]);
const porcheM=mesh(porcheGeo.g,M(0xffffff,{vertexColors:true})),clousM=mesh(clousGeo,M(0xc89a3a,{roughness:.3,metalness:.7}),false),
  clocheM=mesh(clocheGeo,M(0xb08a3a,{roughness:.35,metalness:.75}));
for(const o of[porcheM,clousM,clocheM])o.visible=false;
const pattes=inst(pattesGeo,M(0x6a7280,{roughness:1}),false),gens=inst(genGeo,M(0xffffff,{vertexColors:true})),trains=inst(trainGeo,M(0xffffff,{vertexColors:true}));
const NG=18,NT=3,piste=[];let porcheL=null,cloche={ang:0,v:0},dedans=false,porcheY=0;
const vieuxBuild2=Z.build;
Z.build=()=>{vieuxBuild2();const s0=_s;const gy=(x,z)=>groundZ(Z,x,z,0);porcheY=gy(PX,PZ)-.1;
  for(const o of[porcheM,clousM,clocheM]){o.position.set(PX,porcheY,PZ);o.rotation.y=PRY;o.visible=true}
  clocheM.position.set(PX+Math.sin(PRY)*3.6,porcheY+3.1,PZ+Math.cos(PRY)*3.6);
  sBox(Z,PX+Math.sin(PRY)*2.1,PZ+Math.cos(PRY)*2.1,2.3,2.1,-PRY,-6,porcheY+.4);
  for(const x of[-2,2])for(const z of[.5,3.9])sCyl(Z,PX+Math.cos(PRY)*x+Math.sin(PRY)*z,PZ-Math.sin(PRY)*x+Math.cos(PRY)*z,.25,-6,porcheY+3.4);
  porcheL=points(2,1.6);
  /* traces de Mia : du point d'arrivée à la porte (126°), le long de la rue, puis au porche */
  const g6=GATES[2],c6=Math.cos(g6),s6=Math.sin(g6),fx=PX+Math.sin(PRY)*5.6,fz=PZ+Math.cos(PRY)*5.6,
    W=[[ARRIVEE0.CIT[0]+4,ARRIVEE0.CIT[1]-2],[c6*74,s6*74],[c6*62,s6*62],[c6*48+s6*.8,s6*48-c6*.8],[c6*30-s6*.6,s6*30+c6*.6],[c6*17,s6*17],[fx,fz]];
  let side=1;for(let j=0;j<W.length-1;j++){const a=W[j],b=W[j+1],L=Math.hypot(b[0]-a[0],b[1]-a[1]),ux=(b[0]-a[0])/L,uz=(b[1]-a[1])/L,ry=Math.atan2(ux,uz);
    for(let l=0;l<L;l+=.62){const w=Math.sin(l*.21+j)*.35,x=a[0]+ux*l-uz*(side*.16+w),z=a[1]+uz*l+ux*(side*.16+w);side=-side;
      pattes.add(x,0,z,1,1,1,ry+rrE(-.15,.15),0,0,{x,z,d:piste.length});piste.push(1)}}
  for(let i=0;i<NG;i++)gens.add(0,-50,0,1,1,1,0,0,0,{g:i%3,l:rrE(14,56),v:rrE(.7,1.3)*(rrE(0,1)<.5?-1:1),off:rrE(1.2,2.4)*(rrE(0,1)<.5?-1:1),ph:rrE(0,9),c:i});
  for(let i=0;i<NT;i++)trains.add(0,-50,0,1,1,1,0,0,0,{g:i,l:rrE(16,50),v:(rrE(0,1)<.5?-1:1)*rrE(2.4,3.4)});
  /* deux ancres minuscules par série : la sphère de tri (fluidite.js) couvre toute la ville même quand les passants sont rangés */
  for(const q of[gens,trains]){q.add(-64,0,-64,.001,.001,.001,0,0,0,{ancre:1});q.add(64,6,64,.001,.001,.001,0,0,0,{ancre:1})}
  for(const o of[pattes,gens,trains])o.make();_s=s0;
};
const MANT=['#7a2a20','#2a4a6a','#4a5a2a','#6a4a2a','#8a6a3a','#3a3a4a','#9a3a2a','#2a5a4a'].map(LIN),cBois=ramp('#9a9488','#8a7c6a','#8a6a4a','#9a6a40','#a8683c');
const vieuxUpdate2=Z.update;
Z.update=lv=>{vieuxUpdate2(lv);const n=wneg(lv),p=wpos(lv);
  porcheM.rotation.z=n*.07;clousM.rotation.z=n*.07;cBois(lv,tc2);porcheM.material.color.setRGB(tc2[0]*1.8,tc2[1]*1.8,tc2[2]*1.8);
  const gold=sst(-5,6,lv);clousM.material.color.setRGB(lerp(.25,.9,gold),lerp(.24,.62,gold),lerp(.22,.18,gold));clousM.material.metalness=.2+.6*gold;
  clocheM.material.color.setRGB(lerp(.45,.62,gold),lerp(.47,.42,gold),lerp(.5,.16,gold));
  const vis=sst(-4.5,-2,lv);pattes.a.forEach(o=>{o.y=groundZ(Z,o.e.x,o.e.z,lv)+.02});pattes.set(()=>vis);
  Z.genK=sst(-5,-1,lv)*(.45+.55*p);Z.trK=sst(-2.5,1,lv)*(lv>3?1:.67);Z.porK=sst(-2,2,lv)*(.8+.6*p);Z.belle=lv};
function cloches(n,lv){if(typeof AX==='undefined'||!AX||typeof soundOn!=='undefined'&&!soundOn||typeof master==='undefined')return;const t0=AX.currentTime+.05,f=lv>3?196:174.6,clair=.6+.08*lv;
  for(let k=0;k<n;k++){const t=t0+k*2.3;[[1,.5,6],[2,.25,4],[2.4,.18,3],[3,.12,2.5],[4.2,.08,1.6],[5.4,.05,1.1]].forEach(([m,v,d])=>{const o=AX.createOscillator(),g=AX.createGain();o.type='sine';o.frequency.value=f*m*(1+(m>2?.003:0));
      g.gain.setValueAtTime(0,t);g.gain.linearRampToValueAtTime(v*clair*.35,t+.006);g.gain.exponentialRampToValueAtTime(.0005,t+d);o.connect(g);g.connect(master);if(typeof delayIn!=='undefined'&&delayIn)g.connect(delayIn);o.start(t);o.stop(t+d+.1)})}}
function rafale(force){if(typeof AX==='undefined'||!AX||typeof noiseBuf==='undefined'||!noiseBuf||typeof master==='undefined')return;const t=AX.currentTime+.02,s=AX.createBufferSource(),f=AX.createBiquadFilter(),g=AX.createGain();
  s.buffer=noiseBuf;s.loop=true;f.type='bandpass';f.Q.value=1.4;f.frequency.setValueAtTime(260,t);f.frequency.linearRampToValueAtTime(900+400*force,t+1.6);f.frequency.linearRampToValueAtTime(320,t+4);
  g.gain.setValueAtTime(0,t);g.gain.linearRampToValueAtTime(.18*force,t+1.4);g.gain.linearRampToValueAtTime(0,t+4.2);s.connect(f);f.connect(g);g.connect(master);s.start(t,Math.random());s.stop(t+4.4)}
const vieuxTick2=Z.tick;
Z.tick=(t,dt)=>{vieuxTick2(t,dt);if(!porcheL)return;dt=dt||.016;const near=Math.hypot(camera.position.x,camera.position.z)<300,lv=Z.belle||0,fk=fogK(PX,4,PZ);
  /* la cloche sonne et le vent souffle quand on passe les remparts */
  const H=window.MZ&&MZ.P;if(H){const r=Math.hypot(H.x,H.z),in_=r<KR-2;if(in_&&!dedans){rafale(.6+.5*wneg(lv));if(lv>-4){cloches(lv>4?3:lv>0?2:1,lv);cloche.v+=1.6}}if(r>KR+4)dedans=false;else if(in_)dedans=true}
  cloche.v+=(-cloche.ang*9-cloche.v*1.2)*dt;cloche.ang+=cloche.v*dt;clocheM.rotation.set(cloche.ang,PRY,0,'YXZ');
  const L=porcheL,k=Z.porK||0;L.visible=near&&k>0;if(L.visible){for(let i=0;i<2;i++){const sx=i?1.9:-1.9,x=PX+Math.cos(PRY)*sx+Math.sin(PRY)*4.1,z=PZ-Math.sin(PRY)*sx+Math.cos(PRY)*4.1,b=k*(1+.12*Math.sin(t*7+i*3))*fk;
      L.P[i*3]=x;L.P[i*3+1]=porcheY+3.1;L.P[i*3+2]=z;L.C[i*3]=3*b;L.C[i*3+1]=1.7*b;L.C[i*3+2]=.55*b}L.up()}
  if(!near)return;
  /* passants : vont et viennent dans les trois rues */
  const gk=Z.genK||0,na=Math.round(NG*gk);gens.a.forEach((o,i)=>{const e=o.e;if(e.ancre)return;if(i>=na){put(gens.m,i,0,-50,0,0);return}
    e.l+=e.v*dt;if(e.l>56||e.l<13){e.v=-e.v;e.l=clamp(e.l,13,56)}const g=GATES[e.g],c=Math.cos(g),s=Math.sin(g),x=c*e.l-s*e.off,z=s*e.l+c*e.off,
      y=groundZ(Z,x,z,lv)+Math.abs(Math.sin(t*6*Math.abs(e.v)+e.ph))*.06;put(gens.m,i,x,y,z,1,1,1,Math.atan2(c*Math.sign(e.v),s*Math.sign(e.v)));
    const m=MANT[e.c%MANT.length];tint(gens.m,i,m,1+.25*wpos(lv))});done(gens.m);
  /* traîneaux : un par rue, aller et retour */
  const tk=Z.trK||0,nt=Math.round(NT*tk);trains.a.forEach((o,i)=>{const e=o.e;if(e.ancre)return;if(i>=nt){put(trains.m,i,0,-50,0,0);return}
    e.l+=e.v*dt;if(e.l>54||e.l<16){e.v=-e.v;e.l=clamp(e.l,16,54)}const g=GATES[e.g],c=Math.cos(g),s=Math.sin(g),sg=Math.sign(e.v),x=c*e.l+s*sg*.9,z=s*e.l-c*sg*.9;
    put(trains.m,i,x,groundZ(Z,x,z,lv),z,1,1,1,Math.atan2(c*sg,s*sg));tint(trains.m,i,i===1?LIN('#2a5a4a'):LIN('#8a2a1e'),1)});done(trains.m)};
/* ---------- Les ruines de Maëlle et la lanterne des ruines (25 déc. 2026, « ajoute des éléments du livre dans la zone, avec une
   mini-activité pour rappeler le livre ») ----------
   Hors des remparts, au sud-ouest (165°, 100 m), une clairière reprend les lieux du livre (tv/livre/falardeau.js) : les arches brisées
   de la vieille cathédrale, la source chaude où Mia dort dans la vapeur, la tente de Maëlle avec son feu et sa marmite, le traîneau de
   la vieille colporteuse, la dalle de la crypte soulevée (là où dormait le tableau du couple impérial), et la lanterne des ruines.
   Mini-activité : retrouver la pierre dorée, le fer à cheval et l'écorce glissée sous la porte. Les trois réunis, la lanterne se rallume
   et clignote là-haut, la cloche répond (« Le soir, quand une lanterne clignote là-haut, dans les ruines, quelqu'un en bas répond »).
   Gardé dans localStorage « mz-cit-lanterne ». Pas de secret() : les numéros des secrets des sauvegardes ne bougent pas.
   −7 : la source gèle, la tente est à terre, le feu est mort, les objets ne se montrent plus. +7 : vapeur épaisse, feu vif. */
const RC=[Math.cos(165*D2R)*100,Math.sin(165*D2R)*100],RW=(dx,dz)=>[RC[0]+dx,RC[1]+dz];
/* Cénote ouvert. Le seuil des ruines est à 30 m de la source.
   Laisser la place à la terrasse sur la rive nord et une sortie entre les parois. */
const SP=[RC[0]+Math.cos(165*D2R)*30,RC[1]+Math.sin(165*D2R)*30],VAL_R0=8.7,VAL_R1=16,VAL_P=15,VAL_T=29,VAL_A=Math.atan2(RC[1]-SP[1],RC[0]-SP[0]);
const axeX=Math.cos(VAL_A),axeZ=Math.sin(VAL_A),PLAGE=VAL_A+.49;
const plage=a=>sst(.97,.58,angD(a,PLAGE));
const pied=a=>VAL_R0+1.15*plage(a)+.44*Math.sin(4*a+.4)+.28*Math.sin(9*a)+.18*Math.cos(15*a);
const corniche=a=>14.2+.69*Math.sin(5*a)+.46*Math.cos(11*a+.6);
let VAL_OFF=false;
/* La rive suit le même contour que le maillage de l'eau, après sa rotation de −90°.
   La glace rejoint la berge. Le sol physique et le sol fin plongent ensemble sous l'eau. */
const PGA=VAL_A+PI*.62,PGX=SP[0]+Math.cos(PGA)*6.2,PGZ=SP[1]+Math.sin(PGA)*6.2;
const rive=a=>4.6*(1+.12*Math.sin(1-a*3)-.07*Math.sin(a*7));
/* Référence fixe sur la partie plate, au-delà du contour du bassin. */
const surface=lv=>groundZ(Z,SP[0]-7,SP[1],lv)+.12;
function valSentier(x,z){
  const dx=x-SP[0],dz=z-SP[1],u=dx*axeX+dz*axeZ,v=dz*axeX-dx*axeZ;
  return u>0?sst(4.35,2.58,Math.abs(v+.77*sst(10,18,u)*sst(27,21,u))):0
}
/* réalisme de la berge : la chaleur fait fondre la neige près de l'eau (terre mouillée sombre, mousse), une bande de dépôts
   minéraux ocre et rouille borde l'eau, et le givre revient sur les pentes. À −7 la source gèle : tout reprend la neige. */
{const vieuxCol=Z.col,cTerre=LIN('#3a3024'),cMousse=LIN('#4a5a2a'),cOcre=LIN('#b8742e'),cRouille=LIN('#8a4a22');
 Z.col=(u,v,lv,h,n1,n2,n3,x,z,o)=>{const e=vieuxCol(u,v,lv,h,n1,n2,n3,x,z,o),d=Math.hypot(x-SP[0],z-SP[1]);if(d>12)return e;
   const chaud=sst(-5,-1,lv),w=sst(11,5.5,d+(n2-.5)*2.5)*chaud;if(w>0){mix3(tc2,cTerre,cMousse,sst(.4,.7,n1+(n2-.5)*.6));mix3(o,o,tc2,w*.9)}
   const b=sst(1.1,.3,Math.abs(d-5.2+(n2-.5)*.8))*chaud;if(b>0){mix3(tc2,cOcre,cRouille,sst(.3,.7,n2));mix3(o,o,tc2,b*.85)}return e}}
{const vieuxH=Z.h;
 const base=(x,z,lv)=>{const q=Z.loc(x,z);return vieuxH(q[0],q[1],lv,N1(x,z),N2(x,z),N3(x,z),x,z)};
 let niveau,bas,haut,camp;
 Z.h=(u,v,lv,n1,n2,n3,x,z)=>{
   const h=vieuxH(u,v,lv,n1,n2,n3,x,z);if(x===undefined||VAL_OFF)return h;
   const dx=x-SP[0],dz=z-SP[1],d=Math.hypot(dx,dz);if(d>=VAL_T)return h;
   if(niveau!==lv){
     niveau=lv;bas=base(...SP,lv)-VAL_P;haut=base(SP[0]+axeX*VAL_T,SP[1]+axeZ*VAL_T,lv);
     camp=base(RC[0]-9,RC[1]+7,lv)
   }
   const a=Math.atan2(dz,dx),sable=plage(a),b=d/rive(a);
   const fond=.64*sst(-5,-2,lv)*sst(.99,.52,b);
   const levre=.155*sst(.9,1.02,b)*sst(1.2,1.02,b);
   const sableY=.12+.31*sst(.94,1.72,b)+.038*Math.sin(4*dx+dz)*sst(1.09,1.48,b);
   const riveY=lerp(levre,sableY*sst(.69,1,b),sable);
   const sol=bas-fond+riveY;
   if(d<7.4)return sol;
   const k=sst(pied(a),corniche(a),d);
   const roche=lerp(sol,h,k)+k*(1-k)*(.83*Math.sin(k*29+3*a)+.57*Math.cos(21*a+4*k));
   // Une pente continue, indépendante du bruit du terrain, entre la plage et les ruines.
   const pente=lerp(bas+.28,haut,clamp((dx*axeX+dz*axeZ-8.6)/(VAL_T-8.6),0,1));
   const chemin=lerp(lerp(sol,pente,sst(7.4,8.65,d)),h,sst(VAL_T-.8,VAL_T,d));
   const poids=valSentier(x,z),y=lerp(roche,chemin,poids);
   const tente=sst(4.4,2.85,Math.hypot(x-RC[0]+9,z-RC[1]-7));
   return lerp(y,camp,tente*sst(.95,.4,poids))
 }}
const calcaire=LIN('#b09a78'),schiste=LIN('#48443d'),mousse=LIN('#4d613f'),sableSec=LIN('#e4bd80'),sableMouille=LIN('#bf955e');
function couleurVallon(x,z,lv,h,c){
  const dx=x-SP[0],dz=z-SP[1],d=Math.hypot(dx,dz),a=Math.atan2(dz,dx),r=rive(a),p=pied(a);
  const chemin=valSentier(x,z),strate=h*.95+.48*Math.sin(3*a)+.22*Math.cos(7*a+h*.42);
  const mur=sst(p-.3,p+1,d)*sst(corniche(a)+.75,corniche(a)-.85,d)*(1-chemin);
  if(mur>0){
    const veine=.5+.23*Math.sin(strate*3.1)+.15*Math.sin(strate*8.5)+.11*Math.cos(31*a+h*.5);
    mix3(tc2,schiste,calcaire,veine);
    mix3(tc2,tc2,mousse,sst(.37,.87,Math.sin(13*a+.2*h))*sst(p+3,p,d)*.84);
    mix3(c,c,tc2,mur)
  }
  const sable=plage(a)*sst(r-1.4,r-.15,d)*sst(p+.9,p-1,d);
  if(sable>0){
    mix3(tc2,sableMouille,sableSec,sst(r-.1,r+1.25,d));
    const grain=.95+.055*Math.cos(9*d+Math.sin(a*13))+.045*Math.sin(x*31+z*23);
    for(let j=0;j<3;j++)c[j]=lerp(c[j],tc2[j]*grain,sable)
  }
  if(chemin>0&&d>9)mix3(c,c,sableMouille,.52*chemin*sst(9,11,d)*sst(29,25,d))
}
const blocsRuine=[],piliersRuine=[];let tenteSol;
const ruinesGeo=(()=>{const P=[],st=0x9a9488,st2=0x7e786c;
  const pil=[[-8,9],[-3,6.5],[2,10.5],[7,4]];for(const [x,h] of pil){P.push([box(1.7,h,1.7,x,h/2-.3,-6),st],[box(2.1,.6,2.1,x,.2,-6),st2],[box(2,.45,2,x,h-.2,-6),st2])}
  /* arcs : segments d'un demi-cercle entre les piliers 1 et 2 (rompu) et 3 et 4 (deux voussoirs) */
  const arc=(x0,x1,y0,k0,k1)=>{const cx=(x0+x1)/2,r=(x1-x0)/2;for(let k=k0;k<k1;k++){const a=PI-(k+.5)*PI/8;P.push([box(1.3,.9,1.5,cx+Math.cos(a)*r,y0+Math.sin(a)*r,-6,0,0,a-PI/2),st])}};
  arc(-8,-3,6.3,0,3);arc(-3,2,6.2,5,8);arc(2,7,3.8,0,2);
  /* tambours de colonne tombés, blocs */
  P.push([cyl(.8,.8,2.2,9,0,0,0).rotateZ(PI/2).translate(-5,.55,-2.5),st],[cyl(.8,.8,1.8,9,0,0,0).rotateZ(PI/2).rotateY(.7).translate(-2.6,.55,-3.4),st]);
  for(const q of[[11,-4,1.4],[-11,-2,1.1],[12,2,.9],[-4,-9,1.2],[5,-9.5,1],[13,-7,.8]])P.push([box(q[2]*1.6,q[2],q[2]*1.2,q[0],q[2]/2-.2,q[1],q[0]*.3),st2]);
  /* dalle de la crypte soulevée et son trou */
  P.push([box(2.4,.3,1.6,6,.05,-1,0,0,0),0x1a1612],[box(2.6,.32,1.8,6,.9,-2.1,0,-1.05,0),st]);
  let debut=0;
  P.forEach(([g],i)=>{
    const n=g.index?g.index.count:g.attributes.position.count;
    g.computeBoundingBox();const centre=g.boundingBox.getCenter(new THREE.Vector3());
    // Chaque arc reste solidaire du pilier qui le porte.
    if(i>=12&&i<20)centre.x=i<15?-8:2;
    if(i>=P.length-2)centre.z=-1;
    blocsRuine.push([debut,n,centre.x,centre.z]);debut+=n
  });
  /* tente de Maëlle : deux pans de toile, le fond, les piquets ; feu, trépied et marmite */
  return merge(P)})();
const tenteGeo=(()=>{const P=[],c=0xd8c6a4,a=56*D2R,L=2.9,h=Math.sin(a)*L,w=Math.cos(a)*L;
  P.push([box(L,.07,4.4,-w/2,h/2,0,0,0,a),c],[box(L,.07,4.4,w/2,h/2,0,0,0,-a),c]);
  {const r=w/Math.sin(60*D2R),g=new THREE.CylinderGeometry(r,r,.06,3);g.rotateX(-PI/2);const k=h/(1.5*r);g.scale(1,k,1);g.translate(0,r*.5*k,-2.2);P.push([g,0xc8b494])}
  P.push([cyl(.06,.06,h+.5,5,0,(h+.5)/2,2.25),0x4a3424],[cyl(.06,.06,h+.5,5,0,(h+.5)/2,-2.25),0x4a3424],[cyl(.05,.05,4.7,5,0,0,0).rotateX(PI/2).translate(0,h+.05,0),0x4a3424],
    [box(2.2,.06,1.6,0,.04,1.4),0x6a2a2a]);
  return merge(P)})();
const marmiteGeo=merge([[cyl(.5,.38,.6,9,0,.75,0),0x1e1a18],[cyl(.52,.52,.08,9,0,1.06,0),0x2a2420],
  ...[0,1,2].map(i=>{const a=i*TAU/3;return[cyl(.05,.05,2.2,4,0,0,0).rotateZ(.32).rotateY(-a).translate(Math.cos(a)*.45,1.05,Math.sin(a)*.45),0x3a2a1e]}),
  ...[0,1,2,3,4].map(i=>{const a=i*TAU/5;return[cyl(.07,.07,1.1,4,0,0,0).rotateZ(PI/2).rotateY(a).translate(0,.12,0),0x2a1e16]})]);
const blocsRive=[];
const ruinesM=mesh(ruinesGeo,M(0xffffff,{vertexColors:true})),tenteM=mesh(tenteGeo,M(0xffffff,{vertexColors:true,side:THREE.DoubleSide})),
  marmiteM=mesh(marmiteGeo,M(0xffffff,{vertexColors:true})),colpM=mesh(trainGeo,M(0x9a8a7a,{vertexColors:true})),
  eauM=mesh((()=>{const g=new THREE.CircleGeometry(4.6,40,0,TAU);const pa=g.attributes.position,col=[];
      for(let k=0;k<pa.count;k++){const x=pa.getX(k),y=pa.getY(k),r=Math.hypot(x,y),a=Math.atan2(y,x),f=r>0?1+.12*Math.sin(a*3+1)+.07*Math.sin(a*7):1;pa.setXY(k,x*f,y*f);
        const e=r/4.6;col.push(lerp(.35,1,e*e),lerp(.75,1,e*e),lerp(.85,.95,e*e))}
      g.setAttribute('color',new THREE.Float32BufferAttribute(col,3));g.rotateX(-PI/2);return g})(),new THREE.MeshStandardMaterial({color:0x2a8a8a,roughness:.08,metalness:.25,emissive:0x0a3a3a,vertexColors:true}),false),
  margelleM=mesh((()=>{let sd=7;const R=()=>{sd=(sd*16807)%2147483647;return sd/2147483647};const P=[];
    /* rochers de berge irréguliers : icosaèdres déformés, à demi enfoncés, plus gros côté pente */
    for(let i=0;i<22;i++){const a=i*TAU/22+R()*.2,r=rive(a)+.18+R()*.62,s=.45+R()*.75,g=new THREE.IcosahedronGeometry(1,0);
      if(angD(a,PGA)<.65||plage(a)>.02)continue;const pa=g.attributes.position;
      for(let k=0;k<pa.count;k++){const f=1+.21*Math.sin(i+pa.getX(k)*7+pa.getZ(k)*4+pa.getY(k)*2);pa.setXYZ(k,pa.getX(k)*f,pa.getY(k)*f*.7,pa.getZ(k)*f)}
      g.scale(s*1.3,s,s);g.rotateY(R()*6);blocsRive.push([P.length*pa.count,pa.count,Math.cos(a)*r,Math.sin(a)*r]);g.translate(Math.cos(a)*r,s*.25-.15,Math.sin(a)*r);P.push([g,R()<.5?0x5a564e:0x6e665a])}
    for(let i=0;i<7;i++){const a=R()*TAU,r=pied(a)-.2+R()*1.3,s=.72+R()*.75,g=new THREE.IcosahedronGeometry(1,0);const pa=g.attributes.position;
      for(let k=0;k<pa.count;k++){const f=1+.26*Math.sin(i+pa.getX(k)*3+pa.getZ(k)*5+pa.getY(k)*6);pa.setXYZ(k,pa.getX(k)*f,pa.getY(k)*f*.75,pa.getZ(k)*f)}
      if(plage(a)>.01||angD(a,PGA)<.61||angD(a,VAL_A)<.58)continue;blocsRive.push([P.length*pa.count,pa.count,Math.cos(a)*r,Math.sin(a)*r]);g.scale(s*1.4,s,s*1.1);g.translate(Math.cos(a)*r,0,Math.sin(a)*r);g.userData={r,a};P.push([g,0x6a6458])}
    return merge(P)})(),M(0xffffff,{vertexColors:true,roughness:.95})),
  lanterneM=mesh(merge([[box(.5,.7,.5,0,.35,0),0x2a2420],[new THREE.ConeGeometry(.45,.4,4).rotateY(PI/4).translate(0,.9,0),0x2a2420]]),M(0xffffff,{vertexColors:true}));
for(const o of[ruinesM,tenteM,marmiteM,colpM,eauM,lanterneM,margelleM])o.visible=false;
const OBJ=[{id:'pierre',nom:'La pierre dorée de Maëlle',dx:-8.2,dz:9.6,geo:new THREE.IcosahedronGeometry(.28,0),col:0xffc040,
    txt:'« Glisser dans votre poche une petite pierre dorée, pendant qu\'elle a le dos tourné. » Elle est encore tiède.'},
  {id:'fer',nom:'Le fer à cheval porte-bonheur',dx:10.4,dz:5.4,geo:new THREE.TorusGeometry(.26,.07,6,12,PI*1.35).rotateZ(-PI*.17),col:0xb0b8c0,
    txt:'Tombé du traîneau de la vieille colporteuse. Un fer porte-bonheur, dit le livre, et elle ne donne jamais rien pour rien.'},
  {id:'ecorce',nom:'Trois mots sous la porte',dx:7.6,dz:-.2,geo:new THREE.CylinderGeometry(.11,.11,.7,7).rotateZ(PI/2),col:0xe8dcc0,
    txt:'Une écorce roulée, près de la dalle de la crypte. Trois mots, de la main de Maëlle. Le livre dit lesquels.'}];
const objM=OBJ.map(o=>{const m=mesh(o.geo,new THREE.MeshStandardMaterial({color:o.col,roughness:.3,metalness:o.id==='ecorce'?0:.7,emissive:o.col,emissiveIntensity:.35}),false);m.visible=false;return m});
let lanterneSt={};try{lanterneSt=JSON.parse(localStorage.getItem('mz-cit-lanterne')||'{}')||{}}catch(_){lanterneSt={}}
let colpSol,maelleSol,plancher,braseroSol;const marches=[];const piliersSpa=[];
let vapeur=null,feuR=null,lueurR=null,brume=null,vuRuines=false;const VN=90,vapS=[],BN=70,brS=[];let valS=null,valB=null,valC=null,valK=null;
const vieuxBuild3=Z.build;
Z.build=()=>{vieuxBuild3();const s0=_s;
  /* clairière : les arbres du biome posés là sont rangés (échelle 0), sans retirer au sort : le hasard du monde ne bouge pas */
  const clair=(x,z)=>Math.hypot(x-RC[0],z-RC[1])<19;
  spruce.a.forEach((o,i)=>{if(clair(o.x,o.z)){o.sx=o.sy=o.sz=0;if(caps.a[i])caps.a[i].sx=caps.a[i].sy=caps.a[i].sz=0}});
  birch.a.forEach((o,i)=>{if(clair(o.x,o.z)){o.sx=o.sy=o.sz=0;if(crown.a[i])crown.a[i].sx=crown.a[i].sy=crown.a[i].sz=0}});
  /* vallon : les arbres du biome sur ses pentes descendent avec le sol, ceux du fond sont rangés ; puis un cercle de sapins et de bouleaux */
  const dS=(x,z)=>Math.hypot(x-SP[0],z-SP[1]);
  spruce.a.forEach((o,i)=>{const d=dS(o.x,o.z);if(d>=VAL_T+1)return;if(d<VAL_R1+.4||valSentier(o.x,o.z)>.05){o.sx=o.sy=o.sz=0}else o.y=groundZ(Z,o.x,o.z,0)-.3;if(caps.a[i]){caps.a[i].y=o.y;caps.a[i].sx=caps.a[i].sy=caps.a[i].sz=o.sx?o.sx*1.04:0}});
  birch.a.forEach((o,i)=>{const d=dS(o.x,o.z);if(d>=VAL_T+1)return;const c=crown.a[i];if(d<VAL_R1+.4||valSentier(o.x,o.z)>.05){o.sx=o.sy=o.sz=0;if(c)c.sx=c.sy=c.sz=0}else{o.y=groundZ(Z,o.x,o.z,0)-.3;if(c)c.y=groundZ(Z,o.x,o.z,0)+8.2*o.sx}});
  for(const o of[spruce,birch,crown,caps])o.set();
  valS=inst(spruce.m.geometry,spruce.m.material);valK=inst(caps.m.geometry,caps.m.material,false);valB=inst(birch.m.geometry,birch.m.material);valC=inst(crown.m.geometry,crown.m.material);
  for(let i=0;i<26;i++){const a=i*TAU/26+rrE(-.08,.08),r=rrE(VAL_R1+.6,VAL_R1+4.5),x=SP[0]+Math.cos(a)*r,z=SP[1]+Math.sin(a)*r;if(Math.hypot(x-RC[0],z-RC[1])<20||angD(a,Math.atan2(RC[1]-SP[1],RC[0]-SP[0]))<.45)continue;const y=groundZ(Z,x,z,0)-.3;
    if(i%5<3){const sx=rrE(.8,1.3),sy=rrE(.9,1.5);valS.add(x,y,z,sx,sy,sx,rrE(0,6));valK.add(x,y,z,sx*1.04,sy*1.01,sx*1.04,valS.a[valS.a.length-1].ry)}
    else{const s=rrE(.8,1.25);valB.add(x,y,z,s,s,s,0,rrE(-.07,.07),rrE(-.07,.07));valC.add(x,y+8.5*s,z,s,s,s,rrE(0,6))}}
  for(const o of[valS,valK,valB,valC])o.make();valS.m.name="CIT-sapins";valB.m.name="CIT-bouleaux";
  const gy=(dx,dz)=>{const p=RW(dx,dz);return groundZ(Z,p[0],p[1],0)};
  ruinesM.position.set(RC[0],gy(0,0)-.15,RC[1]);
  tenteM.position.set(RC[0]-9,gy(-9,7)-.05,RC[1]+7);tenteM.rotation.y=Math.atan2(9,-4);
  marmiteM.position.set(RC[0]-6,gy(-6,3.6),RC[1]+3.6);
  colpM.position.set(RC[0]+9.5,gy(9.5,8),RC[1]+8);colpM.rotation.y=2.4;
  eauM.position.set(SP[0],surface(0),SP[1]);margelleM.position.set(SP[0],surface(0)-.17,SP[1]);
  lanterneM.position.set(RC[0]+2,gy(0,0)-.15+10.5,RC[1]-6);
  OBJ.forEach((o,i)=>{const p=RW(o.dx,o.dz);objM[i].position.set(p[0],gy(o.dx,o.dz)+.6,p[1])});
  for(const o of[ruinesM,tenteM,marmiteM,colpM,eauM,lanterneM,margelleM])o.visible=true;
  for(const [x,h] of[[-8,9],[-3,6.5],[2,10.5],[7,4]]){const p=RW(x,-6);const s=sCyl(Z,p[0],p[1],1.15,-22,gy(x,-6)+h);s.h=h;piliersRuine.push(s)}
  {const p=RW(-9,7);tenteSol=sBox(Z,p[0],p[1],1.7,2.3,-tenteM.rotation.y,-6,gy(-9,7)+2.2)}
  {const p=RW(9.5,8);colpSol=sBox(Z,p[0],p[1],.9,3.5,-2.4,-6,gy(9.5,8)+1.4)}
  brume=points(BN,9,{blending:THREE.NormalBlending,opacity:.2});for(let i=0;i<BN;i++)brS.push([rrE(0,TAU),rrE(0,1),rrE(.4,2.6),rrE(0,9),rrE(.5,1.5)]);
  vapeur=points(VN,3.7,{opacity:.15});for(let i=0;i<VN;i++)vapS.push([rrE(0,TAU),rrE(0,3.8),rrE(0,1),rrE(.6,1.3)]);
  feuR=points(14,1.6);lueurR=points(5,2.2);
  _s=s0};
const cEau=ramp('#dfe8ee','#a8c8d0','#2a8a8a','#2aa0a0','#30c0b0'),cToile=ramp('#8a8478','#a89c88','#d8c6a4','#e8d8b8','#f4e6c8');
const vieuxUpdate3=Z.update;
Z.update=lv=>{vieuxUpdate3(lv);const n=wneg(lv),p=wpos(lv);
  const gy=(dx,dz)=>{const q=RW(dx,dz);return solLocal(q[0],q[1])};
  ruinesM.position.y=gy(0,0)-.15;lanterneM.position.y=ruinesM.position.y+10.5;
  cEau(lv,tc2);eauM.material.color.setRGB(tc2[0],tc2[1],tc2[2]);eauM.material.emissive.setRGB(tc2[0]*.25*(1-n),tc2[1]*.3*(1-n),tc2[2]*.3*(1-n));eauM.material.roughness=lerp(.6,.15,sst(-5,-1,lv));eauM.position.y=surface(lv);margelleM.position.y=eauM.position.y-.17;
  if(valS){valS.set(null,(o,i,c)=>{cSpr(lv,c);const s=.8+.4*o.r;c[0]*=s;c[1]*=s;c[2]*=s});valK.set(null,(o,i,c)=>{cSpr(lv,tc2);cSnow(lv,c);mix3(c,tc2,c,.95-.45*p)});
    valB.set(null,(o,i,c)=>cBir(lv,c));valC.set(o=>clamp(1+lv/6,0,1.25),(o,i,c)=>{cCrown(lv,c);c[1]*=.85+.3*o.r})}
  Z.brK=.45+.55*sst(-4,2,lv);
  tenteM.scale.set(1,lv<-5?.25:1,1);tenteM.rotation.z=0;tenteM.position.y=gy(-9,7)-.05;cToile(lv,tc2);tenteM.material.color.setRGB(tc2[0]*1.3,tc2[1]*1.3,tc2[2]*1.3);
  marmiteM.position.y=gy(-6,3.6);colpM.position.y=gy(9.5,8);colpM.visible=lv>-4;colpSol.on=colpM.visible;colpSol.y1=colpM.position.y+1.4;
  OBJ.forEach((o,i)=>{objM[i].position.y=o.y=gy(o.dx,o.dz)+.6});
  Z.vapK=sst(-5,-1,lv)*(.7+.42*p);Z.feuK=sst(-4.5,-1,lv)*(.7+.5*p);Z.objOK=lv>-5};
function carillon(){if(typeof AX==='undefined'||!AX||typeof soundOn!=='undefined'&&!soundOn)return;const t=AX.currentTime;
  [784,988,1175,1568].forEach((f,i)=>{try{note(t+i*.09,f,{wave:'sine'},.9,.06)}catch(_){}})}
const vieuxTick3=Z.tick;
// Les animations précédentes concernent la citadelle, ses rues et la forêt extérieure.
Z.tick=(t,dt)=>{if(!Z.cenoteActif)vieuxTick3(t,dt);if(!vapeur)return;dt=dt||.016;const cam=camera.position,near=Math.hypot(cam.x-RC[0],cam.z-RC[1])<240,fk=fogK(RC[0],4,RC[1]);
  const V=vapeur,vk=Z.vapK||0;V.visible=near&&vk>0;if(V.visible){const y0=eauM.position.y;for(let i=0;i<VN;i++){const s=vapS[i],ph=(t*.07*s[3]+s[2])%1;
      V.P[i*3]=SP[0]+Math.cos(s[0])*s[1]+ph*1.8+Math.sin(t*.3+s[0])*ph*1.5;V.P[i*3+1]=y0+.09+ph*ph*5.2;V.P[i*3+2]=SP[1]+Math.sin(s[0])*s[1]+ph*1.5;
      const f=(1-.85*assisK)*Math.sin(ph*PI)*vk*fk*.9*sst(2.5,8,Math.hypot(V.P[i*3]-cam.x,V.P[i*3+1]-cam.y,V.P[i*3+2]-cam.z));V.C[i*3]=f*(.62+.32*ph);V.C[i*3+1]=f;V.C[i*3+2]=f*(.92+.08*ph)}V.up()}
  /* brume mouvante : des nappes basses qui tournent lentement autour de la source, respirent et glissent sur les pentes */
  if(eauM.visible)eauM.material.emissiveIntensity=sst(-5,-1,Z.lv)*(.82+.06*Math.sin(t*1.7)+.025*Math.sin(t*4.3));
  const B=brume,bk=Z.brK||0;B.visible=Math.hypot(cam.x-SP[0],cam.z-SP[1])<220&&bk>0;if(B.visible){const y0=eauM.position.y,fs=fogK(SP[0],y0,SP[1]),lvb=Z.lv||0,tb=lvb>0?1:.92;
    for(let i=0;i<BN;i++){const s=brS[i],a=s[0]+t*.035*s[4]*(i%2?1:-1),r=1.5+s[1]*(VAL_R0+5)+Math.sin(t*.13+s[3])*2.2;
      B.P[i*3]=SP[0]+Math.cos(a)*r;B.P[i*3+2]=SP[1]+Math.sin(a)*r;B.P[i*3+1]=Math.max(y0,solLocal(B.P[i*3],B.P[i*3+2]))+s[2]*(.6+.4*r/11)+Math.sin(t*.21+s[3])*.5;
      const dc=Math.hypot(B.P[i*3]-cam.x,B.P[i*3+1]-cam.y,B.P[i*3+2]-cam.z),f=(1-.8*assisK)*bk*fs*(.55+.45*Math.sin(t*.27+s[3]*1.7))*(1-.5*s[1])*sst(3,10,dc);   /* une nappe s'efface quand la caméra entre dedans (écran de téléphone voilé sinon) */B.C[i*3]=f*tb;B.C[i*3+1]=f*tb;B.C[i*3+2]=f}B.up()}
  const F=feuR,k=Z.feuK||0;F.visible=near&&k>0;if(F.visible){const fx=RC[0]-6,fz=RC[1]+3.6,fy=marmiteM.position.y;for(let i=0;i<14;i++){const ph=(t*(.6+i*.05)+i*.37)%1,b=k*(1-ph)*(1.4+.4*Math.sin(t*11+i))*fk;
      F.P[i*3]=fx+Math.sin(i*2.3+t)*.25*(1+ph);F.P[i*3+1]=fy+.15+ph*(i<8?.7:2.6);F.P[i*3+2]=fz+Math.cos(i*1.7+t)*.25*(1+ph);F.C[i*3]=3*b;F.C[i*3+1]=1.3*b;F.C[i*3+2]=.25*b}F.up()}
  /* mini-activité : les trois objets du livre, puis la lanterne des ruines */
  const H=window.MZ&&MZ.P,ok=Z.objOK,tous=OBJ.every(o=>lanterneSt[o.id]);
  OBJ.forEach((o,i)=>{const m=objM[i],vis=near&&ok&&!lanterneSt[o.id];m.visible=vis;if(vis){m.rotation.y=t*1.4+i;m.position.y=o.y+Math.sin(t*2+i)*.11}});
  if(H&&ok&&MZ.mode==='monde'){const d0=Math.hypot(H.x-RC[0],H.z-RC[1]);
    if(d0<26&&!vuRuines){vuRuines=true;if(!tous&&typeof toast==='function')toast('Les ruines de Maëlle','Saint-David-de-Falardeau','Retrouve la pierre dorée, le fer à cheval et l\'écorce pour rallumer la lanterne des ruines.')}
    if(d0>60)vuRuines=false;
    if(d0<26)OBJ.forEach((o,i)=>{if(lanterneSt[o.id])return;const m=objM[i];if(Math.hypot(H.x-m.position.x,H.z-m.position.z)<2.3&&Math.abs(H.y-m.position.y)<3){
      lanterneSt[o.id]=1;try{localStorage.setItem('mz-cit-lanterne',JSON.stringify(lanterneSt))}catch(_){}carillon();
      const nb=OBJ.filter(q=>lanterneSt[q.id]).length;
      if(nb<3){if(typeof toast==='function')toast(o.nom,'Objet du livre · '+nb+' sur 3',o.txt)}
      else{if(typeof toast==='function')toast('La lanterne des ruines','Les trois objets sont réunis','Là-haut, dans les ruines, la lanterne clignote. En bas, quelqu\'un répond. La suite est dans le livre de Saint-David-de-Falardeau, au lutrin.');
        cloches(3,Math.max(1,Z.lv));cloche.v+=2}}})}
  const L=lueurR,allume=OBJ.every(o=>lanterneSt[o.id]);L.visible=near;if(near){const lp=lanterneM.position,bl=allume?(Math.sin(t*2.2)>-.2?1:.15):0;
    L.P[0]=lp.x;L.P[1]=lp.y+.35;L.P[2]=lp.z;const b=(.08+bl*1.6)*fk;L.C[0]=3*b;L.C[1]=1.8*b;L.C[2]=.6*b;
    for(let i=0;i<3;i++){const m=objM[i],v=m.visible;L.P[3+i*3]=v?m.position.x:0;L.P[4+i*3]=v?m.position.y:-999;L.P[5+i*3]=v?m.position.z:0;const c=(.9+.3*Math.sin(t*3+i))*fk;L.C[3+i*3]=2.4*c;L.C[4+i*3]=1.9*c;L.C[5+i*3]=1.1*c}
    L.P[13]=-999;L.up()}};
/* ---------- La pergola, le bain sous les étoiles et Maëlle (25 déc. 2026 : « une petite pergola en bois et une vue sur les étoiles.
   J'aimerais pouvoir m'asseoir dans la source. Et voir Maëlle bien dessinée ») ----------
   - Pergola de mélèze à cheval sur la berge, côté opposé au sentier.
   - S'asseoir : s'arrêter une seconde et demie dans l'eau. Le héros s'enfonce jusqu'à la taille, la nuit tombe sur le vallon
     (voûte étoilée, voie lactée, lumière baissée), la caméra lève les yeux. Bouger le relève. Pas de bouton : manette, clavier et
     doigt (Pixel) font pareil.
   - Maëlle aux ruines et à la source partage le même visage, les boucles auburn et les yeux bruns.
     Le portrait de dialogue accompagne les répliques. Absente à −5 et en dessous. */

const pergolaGeo=(()=>{const P=[],b=0x8a5e3a,c=0x6e4a2c,h=2.7,s=1.6;for(const x of[-s,s])for(const z of[-s,s])P.push([box(.2,h,.2,x,h/2,z),c]);
  for(const z of[-s,s])P.push([box(2*s+.9,.2,.16,0,h,z),b]);for(const x of[-s,s])P.push([box(.16,.2,2*s+.9,x,h+.18,0),b]);
  for(let i=0;i<7;i++){const z=-s-.3+i*(2*s+.6)/6;P.push([box(2*s+.7,.09,.1,0,h+.36,z),b])}
  for(const x of[-s,s])for(const z of[-s,s]){const sx=Math.sign(x),sz=Math.sign(z);P.push([box(.12,.12,.8,x,h-.3,z-sz*.28,0,sz*.8,0),c],[box(.8,.12,.12,x-sx*.28,h-.3,z,0,0,-sx*.8),c])}
  P.push([box(2.4,.12,.5,0,.48,-s+.15),b],[box(.12,.45,.4,-1,.24,-s+.15),c],[box(.12,.45,.4,1,.24,-s+.15),c]);return merge(P)})();
const pergolaM=mesh(pergolaGeo,M(0xffffff,{vertexColors:true}));pergolaM.visible=false;
/* neige sur les chevrons de la pergola */
const pergolaNeige=mesh(merge(Array.from({length:7},(_,i)=>{const z=-1.9+i*3.8/6;return[box(3.7,.06,.16,0,3.1,z)]})),M(0xf4f6fa,{roughness:.8}),false);pergolaNeige.visible=false;
/* Même visage au camp et dans la source. */
const {camp:maelleM,bain:maelleB,animer:animerMaelle}=creerMaelle();
const MAX=RC[0]-6.4,MAZ=RC[1]+8.6;
/* voûte étoilée : une sphère autour de la caméra, procédurale (étoiles, voie lactée), qui ne paraît que pendant le bain */
/* 2.69 (« encore plus de constellations ») : trois couches d'étoiles plus denses, poussière d'étoiles dans la voie lactée, et neuf constellations
   du ciel d'hiver de Saint-David-de-Falardeau, tournées pour qu'on les ait devant soi en levant les yeux : Grande et Petite Ourse Cassiopée, Orion,
   le Taureau et les Pléiades, les Gémeaux, le Cygne, la Lyre. Leurs étoiles sont plus vives, colorées (Bételgeuse orange, Rigel bleue),
   sans traits depuis la 2.71 (« laisse-nous le plaisir de les découvrir »). Formes simplifiées, placées pour qu'on en voie toujours quelques-unes. */
const CONST=[
 /* az (0 = devant soi en s'asseyant), haut, rotation (degrés), étoiles [x, y, éclat, couleur 0 blanc 1 orangé 2 bleuté], traits [i, j] */
 [-70,50,0,[[0,0,1.5,0],[1.6,-3.2,.7,0],[2.6,-6.8,.7,0],[3.4,-10,.8,0],[7.4,-11.6,.7,0],[4.6,-14.6,1.1,1],[8.8,-15.6,.8,0]],[[0,1],[1,2],[2,3],[3,4],[4,6],[6,5],[5,3]]],
 [-15,64,-20,[[0,0,1.2,1],[-1,-5.4,1,0],[-8.5,-7,.9,0],[-10,-2.5,.7,0],[-15.5,-3,1.1,0],[-20.5,-2,1,0],[-27,-5,1.1,2]],[[0,1],[1,2],[2,3],[3,0],[3,4],[4,5],[5,6]]],
 [55,66,10,[[0,0,1,0],[4,-3,1,0],[7.5,.5,1.1,0],[11.5,-2.5,.9,0],[14,2,.9,0]],[[0,1],[1,2],[2,3],[3,4]]],
 [20,36,-10,[[-4,6,1.4,1],[4,5.5,1.1,2],[-1.5,-1,1,2],[0,-.3,1,2],[1.5,.5,1,2],[-3.5,-8,1,2],[4.5,-7.5,1.4,2],[0,9,.7,0]],[[0,1],[0,2],[1,4],[2,3],[3,4],[2,5],[4,6],[7,0],[7,1]]],
 [60,44,15,[[0,0,1.3,1],[1.8,-.8,.8,1],[3.6,-1.6,.8,0],[2.4,1,.8,0],[.9,1.8,.8,1],[-9,-6,1,2],[13,7,.8,0]],[[0,1],[1,2],[2,3],[3,4],[0,5],[4,6]]],
 [-32,40,-5,[[0,0,1.2,0],[4.5,-.5,1.3,1],[-1,-6,.8,0],[3.5,-7,.8,0],[-2,-12,.8,0],[2.5,-13,.9,0],[-3.5,-15.5,.7,0]],[[0,1],[0,2],[1,3],[2,4],[4,6],[3,5]]],
 [-110,50,0,[[0,8,1.3,0],[0,0,1,0],[0,-6,.8,0],[0,-12,1,1],[6,2.5,.9,0],[-6,-2,.9,0]],[[0,1],[1,2],[2,3],[4,1],[1,5]]],
 [-55,72,0,[[0,0,1.6,2],[1.5,1.5,.7,0],[1.8,-1.5,.7,0],[3.5,-3,.7,0],[2.2,-6,.8,0],[.5,-4.5,.8,0]],[[0,1],[0,2],[2,3],[3,4],[4,5],[5,2]]],
 [80,54,0,[[0,0,.8,2],[.7,.4,.7,2],[1.1,-.2,.7,2],[.4,-.6,.6,2],[1.5,.5,.6,2],[-.4,.3,.6,2],[.9,.9,.6,2]],[]]];
const cstS=[],cstL=[];
for(const [az,al,ro,st,tr] of CONST){const A=az*D2R,H=al*D2R,c=new THREE.Vector3(Math.cos(H)*Math.sin(A),Math.sin(H),Math.cos(H)*Math.cos(A)),
  e1=new THREE.Vector3().crossVectors(new THREE.Vector3(0,1,0),c).normalize(),e2=new THREE.Vector3().crossVectors(c,e1).normalize(),cr=Math.cos(ro*D2R),sr=Math.sin(ro*D2R);
  const dirs=st.map(([x,y])=>{const u=(x*cr-y*sr)*D2R,v=(x*sr+y*cr)*D2R;return c.clone().addScaledVector(e1,u).addScaledVector(e2,v).normalize()});
  st.forEach((q,i)=>cstS.push(new THREE.Vector4(dirs[i].x,dirs[i].y,dirs[i].z,q[2]+q[3]*10)));
  for(const [i,j] of tr)cstL.push(dirs[i],dirs[j])}
const NCS=cstS.length,NCL=cstL.length/2;
const voute=new THREE.Mesh(new THREE.SphereGeometry(700,32,16),new THREE.ShaderMaterial({uniforms:{k:{value:0},t:{value:0},bain:{value:0},cS:{value:cstS}},side:THREE.BackSide,transparent:true,depthWrite:false,fog:false,extensions:{derivatives:true},
  vertexShader:'varying vec3 vD;void main(){vD=normalize(position);gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}',
  fragmentShader:'#define NCS '+NCS+'\nvarying vec3 vD;uniform float k,t,bain;uniform vec4 cS[NCS];float h(vec3 p){return fract(sin(dot(p,vec3(127.1,311.7,74.7)))*43758.5453);}'+
    /* 2.70 (« des milliers d'étoiles, un ciel pur ») : ciel presque noir, trois couches d'étoiles placées au hasard dans leur case
       (plus de grille visible) : ~800 vives, ~3 000 moyennes, ~13 000 faibles, plus serrées dans la voie lactée ; éclat en loi de puissance
       (beaucoup de faibles, peu de brillantes), couleur selon la température, taille réglée sur la taille du pixel (nettes sur la télé comme sur le téléphone). */
    'void main(){vec3 d=normalize(vD);float y=d.y,hz=smoothstep(-.02,.12,y);vec3 c=mix(vec3(.016,.026,.06),vec3(.0015,.003,.009),smoothstep(0.,.6,y));'+
    'float px=max(length(dFdx(d)),length(dFdy(d))),w=max(.0012,px*1.15),w2=w*w;float band=exp(-pow(abs(dot(d,normalize(vec3(.35,.55,-.76)))),2.)*22.);'+
    /* 2.71 (« encore plus détaillé les étoiles », « des couleurs et des aurores boréales ») :
       aurores en deux rideaux (vert à la base, rose et violet en haut), rayons verticaux qui ondulent, plis qui glissent lentement ;
       nébuleuses colorées très douces dans la voie lactée ; quatre couches d'étoiles (~40 000) aux couleurs plus franches
       (bleu-blanc, jaune, orangé, rouge), et petites croix de lumière autour des plus brillantes. Les constellations restent à leur place,
       sans aucun trait : on les découvre soi-même. */
    'float az=atan(d.x,d.z+.000001),al=asin(clamp(y,-1.,1.)),fr=(1.-smoothstep(.7,1.9,abs(az)));'+
    'for(int R=0;R<2;R++){float fR=float(R),b=.74+fR*.22+.123*sin(az*2.+t*.08+fR*2.)+.056*sin(az*5.3-t*.12+fR)+.019*sin(az*11.+t*.17);'+
    'float dh=al-b;if(dh>-.03&&dh<.7){float ray=.55+.45*sin(az*57.+sin(az*9.+t*.35+fR*3.)*4.5+sin(az*31.-t*.18)*1.4+t*.6);ray*=.6+.27*sin(az*23.-t*.4)+.13*sin(az*109.+t*.27);'+
    'float fold=.35+.65*smoothstep(-.3,.9,sin(az*3.1+t*.07+fR*1.7));float I=smoothstep(-.03,.02,dh)*exp(-max(dh,0.)/.26)*(1.-smoothstep(1.12,1.38,al))*ray*fold*fr*(R==0?1.1:.6);'+
    'vec3 ac=mix(vec3(.055,.82,.43),vec3(.52,.16,.84),smoothstep(.04,.32,dh));ac=mix(ac,vec3(1.,.35,.45),smoothstep(.3,.55,dh)*.5);c+=ac*I*hz*.82+vec3(.02,.12,.13)*exp(-abs(dh)*9.)*fold*fr*hz*smoothstep(-.03,.035,dh)*(1.-smoothstep(.38,.7,dh));}}'+
    'for(int L=0;L<4;L++){float N=L==0?110.:(L==1?200.:(L==2?320.:480.)),th=L==0?.99:(L==1?.988-band*.02:(L==2?.98-band*.05:.975-band*.07)),'+
    'ws=L==0?max(.0013,px*1.5):(L==1?max(.0009,px*1.1):(L==2?max(.0006,px*.85):max(.0004,px*.7))),am=L==0?3.2:(L==1?1.5:(L==2?.8:.45));'+
    'vec3 q=d*N,ic=floor(q);float s=h(ic+float(L)*17.31);if(s>th){vec3 o=vec3(h(ic+3.1),h(ic+5.7),h(ic+9.3))*.3+.35;vec3 sp=normalize(ic+o);float a=max(0.,1.-dot(d,sp));'+
    'float mg=pow((s-th)/(1.-th),2.2)*am,tw=.8+.2*sin(t*(1.3+s*4.)+s*91.);float tp=h(ic+1.3);'+
    'vec3 col=tp<.2?vec3(.62,.74,1.):(tp<.55?vec3(.95,.96,1.):(tp<.8?vec3(1.,.9,.68):(tp<.95?vec3(1.,.72,.45):vec3(1.,.5,.38))));'+
    'float g=exp(-2.*a/(ws*ws))*min(1.,.00145/ws);if(L==0&&mg>1.6){vec3 t1=normalize(cross(sp,vec3(0.,1.,0.))),t2=cross(sp,t1);vec3 v=d-sp;float x=abs(dot(v,t1)),yy=abs(dot(v,t2));'+
    'g+=(exp(-yy/(ws*.18))*exp(-x/(ws*3.5))+exp(-x/(ws*.18))*exp(-yy/(ws*3.5)))*.35+exp(-2.*a/(ws*ws*9.))*.12;}'+
    'vec3 bord=min(fract(q),1.-fract(q));float fen=smoothstep(0.,.21,min(bord.x,min(bord.y,bord.z)));c+=col*g*mg*tw*hz*fen;}}'+
    'float n=.5+.22*sin(d.x*41.+d.z*23.+sin(d.y*17.)*2.)+.18*sin(d.y*57.-d.x*31.)+.1*sin(d.z*97.+d.x*13.);'+
    'float dust=.54+.22*sin(d.x*12.+d.z*8.+n*3.)+.24*sin(d.z*53.-d.y*15.+n*4.);'+
    'c+=mix(vec3(.036,.06,.108),vec3(.18,.102,.15),smoothstep(.35,.85,dust))*band*(.15+.85*n)*(.35+.65*dust)*hz;'+
    'float nb=smoothstep(.55,.95,.5+.5*sin(d.x*7.+d.y*5.-d.z*6.+n*2.))*band;c+=mix(vec3(.16,.04,.1),vec3(.03,.1,.14),.5+.5*sin(d.z*9.+d.x*4.))*nb*.5*smoothstep(0.,.2,y);'+
    'for(int j=0;j<NCS;j++){vec4 S=cS[j];float a=max(0.,1.-dot(d,S.xyz));if(a<w2*60.){float b=fract(S.w/10.)*10.,cc=floor(S.w/10.);vec3 col=cc<.5?vec3(1.,.97,.92):(cc<1.5?vec3(1.,.66,.38):vec3(.66,.8,1.));'+
    'c+=col*(exp(-2.*a/w2)*2.2+exp(-2.*a/(w2*12.))*.17)*b*(.85+.15*sin(t*1.7+float(j)*2.3))*hz;}}'+
    // Une étoile filante traverse le champ après la montée du regard, puis rarement.
    'float age=mod(bain+22.,33.);if(age<1.65&&d.z>.05){'+
    'float cycle=floor((bain+22.)/33.),sens=mod(cycle,2.)*2.-1.;'+
    'vec2 q=vec2(d.x*sens,al);float x=-.34+age*.58,dy=q.y-(1.07-.38*q.x+.06*sin(cycle*3.7));'+
    'float queue=x-q.x,large=max(.0013,px);float f=smoothstep(0.,.18,age)*(1.-smoothstep(1.,1.65,age));'+
    'float trait=exp(-abs(dy)/large-abs(queue)*15.)*smoothstep(-large,large,queue);'+
    'c+=vec3(.69,.86,1.)*f*(trait*1.8+exp(-length(vec2(queue,dy))/(1.6*large))*3.);}' +
    'gl_FragColor=vec4(c,k*(y>-.05?1.:.85));}'}));
voute.renderOrder=-2;voute.frustumCulled=false;voute.visible=false;scene.add(voute);
const colT2=new THREE.Vector3();let heroCache=false,maelleCarte=null,assisK=0,assis=false,immobile=0,dernier=null,bainVu=false,camOK=false;
function carteMaelle(on,txt){if(!maelleCarte){const d=document.createElement('div');d.id='mz-maelle';
    d.style.cssText='position:fixed;left:2.2%;bottom:9%;box-sizing:border-box;width:min(93vw,300px);display:flex;gap:12px;align-items:center;padding:10px 12px;background:linear-gradient(#211a14ee,#16110ded);border:1px solid #c9a45c;border-radius:6px;color:#efe7d6;font-family:"Cormorant Garamond",Georgia,serif;box-shadow:0 6px 24px #000a;opacity:0;transition:opacity .6s;pointer-events:none;z-index:40';
    d.innerHTML='<img src="img/zones/portraits/CIT-maelle-source.webp" alt="Maëlle" style="width:38%;max-width:120px;aspect-ratio:3/4;object-fit:cover;border:1px solid #c9a45c;border-radius:4px"><div><div style="letter-spacing:.2em;text-transform:uppercase;font-size:12px;color:#e8c77f">Maëlle</div><div style="font-size:12px;opacity:.75;margin-bottom:4px">la Sorcière des ruines</div><div class="mz-maelle-t" style="font-style:italic;font-size:16px;line-height:1.3"></div></div>';
    document.body.appendChild(d);maelleCarte=d}
  if(txt)maelleCarte.querySelector('.mz-maelle-t').textContent=txt;maelleCarte.style.opacity=on?1:0}
const vieuxBuild4=Z.build;
Z.build=()=>{vieuxBuild4();const s0=_s;
  const gP=surface(0)-.12;pergolaM.position.set(PGX,gP+.18,PGZ);pergolaM.rotation.y=-PGA;pergolaNeige.position.copy(pergolaM.position);pergolaNeige.rotation.y=-PGA;
  pergolaM.visible=pergolaNeige.visible=true;
  for(const x of[-1.6,1.6])for(const z of[-1.6,1.6]){const c=Math.cos(-PGA),s=Math.sin(-PGA);piliersSpa.push(sCyl(Z,PGX+x*c+z*s,PGZ-x*s+z*c,.18,gP-.5,gP+2.9))}
  plancher=sBox(Z,PGX,PGZ,1.95,2.3,PGA,gP-.3,gP+.29);
  for(const r of[2.12,2.54])marches.push(sBox(Z,PGX-Math.cos(PGA)*r,PGZ-Math.sin(PGA)*r,.22,.95,PGA,gP-.6,gP));
  maelleM.position.set(MAX,groundZ(Z,MAX,MAZ,0)-.02,MAZ);maelleM.rotation.y=Math.atan2((RC[0]-6)-MAX,(RC[1]+3.6)-MAZ);maelleM.visible=true;maelleSol=sCyl(Z,MAX,MAZ,.35,-6,maelleM.position.y+1.7);
  /* la nuit du bain : lumière et brouillard baissés au moment du rendu (après stepAtmo), héros enfoncé dans l'eau */
  {const _obr=scene.onBeforeRender;scene.onBeforeRender=function(r,s,c,rt){if(_obr)_obr.call(this,r,s,c,rt);if(assisK>.001){const k=assisK;
      sun.intensity*=1-.82*k;if(typeof weather!=='undefined'&&weather.geometry){const g=weather.geometry;g.setDrawRange(0,Math.floor(g.drawRange.count*(1-.9*k)))}hemi.intensity*=1-.6*k;hemi.color.multiplyScalar(1-.35*k);scene.fog.color.lerp(colT.setRGB(.02,.03,.07),k*.9);
      if(typeof hero!=='undefined'){hero.position.y-=.78*k;hero.updateMatrixWorld(true);if(k>.4){hero.visible=false;heroCache=true}else if(heroCache){hero.visible=true;heroCache=false}}}
      else if(heroCache&&typeof hero!=='undefined'){hero.visible=true;heroCache=false}}}
  _s=s0};
const cBoisP=ramp('#8a8478','#8a7c6a','#9a7050','#a87448','#b07a48');
const vieuxUpdate4=Z.update;
Z.update=lv=>{vieuxUpdate4(lv);const n=wneg(lv),p=wpos(lv);
  const gP=surface(lv)-.12;pergolaM.position.y=gP+.18;pergolaNeige.position.y=gP+.18;cBoisP(lv,tc2);pergolaM.material.color.setRGB(tc2[0]*1.9,tc2[1]*1.9,tc2[2]*1.9);
  marches.forEach((m,i)=>{m.y0=gP-.6;m.y1=gP+(i?.125:.23)});
  plancher.y0=gP-.3;plancher.y1=gP+.29;
  for(const pilier of piliersSpa){pilier.y0=gP-.5;pilier.y1=gP+2.9}
  pergolaM.rotation.z=0;pergolaNeige.scale.set(1,1+2.5*n,1);pergolaNeige.visible=lv<5;
  maelleM.visible=lv>-5;maelleM.position.y=solLocal(MAX,MAZ)-.02;maelleSol.on=maelleM.visible;maelleSol.y1=maelleM.position.y+1.7;Z.lvM=lv};
const vieuxTick4=Z.tick;
Z.tick=(t,dt)=>{vieuxTick4(t,dt);if(!vapeur)return;dt=dt||.016;const H=window.MZ&&MZ.P;
  /* Maëlle respire et tourne la tête vers le héros ; son portrait quand on s'approche */
  if(maelleM.visible){maelleM.scale.set(1,1+.008*Math.sin(t*1.6),1);
    if(H){const d=Math.hypot(H.x-MAX,H.z-MAZ);if(d<9){const a=Math.atan2(H.x-MAX,H.z-MAZ);maelleM.rotation.y+=(((a-maelleM.rotation.y)%TAU+TAU+PI)%TAU-PI)*Math.min(1,dt*2)}
      const proche=MZ.mode==='monde'&&d<5.5;if(proche){const lv=Z.lvM||0,allume=OBJ.every(o=>lanterneSt[o.id]);
          carteMaelle(true,allume?'« Tu as rallumé ma lanterne. Je l\'ai vue clignoter depuis la source. Je ne l\'oublierai pas. »':
            lv>=3?'« La source est chaude, ce soir. Descends au fond du vallon, assieds-toi dans l\'eau, et regarde le ciel. »':
            lv>=0?'« Tu cherches ta chienne ? Elle a volé un os dans ma marmite et filé vers la source chaude. »':
            '« Va-t\'en, rôdeur. Les ruines la nuit ne pardonnent pas. »')}else if(maelleCarte)carteMaelle(false)}}
  else if(maelleCarte)carteMaelle(false);
  /* le bain : s'arrêter dans l'eau chaude */
  if(H){const dW=Math.hypot(H.x-SP[0],H.z-SP[1]),dansEau=MZ.mode==='monde'&&dW<3.7&&!marches.some(m=>inSolid(m,H.x,H.z))&&(Z.lvM||0)>-5&&Math.abs(H.y-eauM.position.y)<1.6;
    const bouge=dernier?Math.hypot(H.x-dernier[0],H.z-dernier[1])>.02:true;dernier=[H.x,H.z];
    if(dansEau&&!bouge){immobile+=dt;if(immobile>1.5&&!assis){assis=true;if(!bainVu&&typeof toast==='function'){bainVu=true;toast('La source chaude','Saint-David-de-Falardeau','Vous vous asseyez dans l\'eau chaude. En face, Maëlle vous sourit. Au-dessus du vallon, la nuit se lève et les étoiles s\'allument. Bougez pour vous relever.')}}}
    else{immobile=0;assis=false}}
  assisK+=((assis?1:0)-assisK)*Math.min(1,dt*(assis?.7:2.5));
  voute.visible=assisK>.01;if(voute.visible){voute.position.copy(camera.position);voute.material.uniforms.k.value=Math.min(1,assisK*1.15);voute.material.uniforms.bain.value=assisT;voute.material.uniforms.t.value=t}
  /* Caméra du bain. On interpole les angles plutôt qu'une cible qui passerait à la verticale.
     Conserver le dernier cadrage durant le fondu de sortie, même après le départ de Maëlle. */
  if(!camOK&&typeof window.camGo==='function'){
    camOK=true;const g=window.camGo,oeil=new THREE.Vector3(),regard=new THREE.Vector3(),visee=new THREE.Quaternion();
    let cap=0,angle=0;
    window.camGo=function(cx,cy,cz,tx,ty,tz,pas){
      g.apply(this,arguments);
      if(assisK<=.001||!window.MZ||MZ.mode!=='monde')return;
      const H=MZ.P;
      if(assis){
        const haut=sst(5,10.5,assisT);
        const dx=maelleB.visible?maelleB.position.x-H.x:Math.sin(H.yaw)*2;
        const dz=maelleB.visible?maelleB.position.z-H.z:Math.cos(H.yaw)*2;
        if(Math.hypot(dx,dz)>.15){
          const cible=Math.atan2(dx,dz);
          if(assisT<.1)cap=cible;
          else cap+=Math.atan2(Math.sin(cible-cap),Math.cos(cible-cap))*(1-Math.exp(-pas*5))
        }
        angle=lerp(-.085,1.32,haut);  // Au-dessus de la corniche, même depuis la rive.
        oeil.set(H.x,eauM.position.y+.55,H.z);
        if(assisT<2.5)voute.rotation.y=cap;
      }
      const k=sst(0,1,assisK),c=Math.cos(angle);
      camera.position.lerp(oeil,k);
      regard.set(Math.sin(cap)*c,Math.sin(angle),Math.cos(cap)*c).add(camera.position);
      visee.copy(camera.quaternion);camera.lookAt(regard);camera.quaternion.slerp(visee,1-k);
      voute.position.copy(camera.position)
    }
  }};
/* ---------- Spa d'hiver (25 déc. 2026 : « Plus beau encore, une émotion de spa hivernale ») ----------
   Autour de la source : bougies en lanternes sur les rochers, guirlande d'ampoules chaudes sous la pergola, lueur turquoise sous l'eau,
   terrasse de planches, banc aux serviettes pliées, peignoir pendu, seau et louche, brasero qui crépite sur la berge, gros flocons qui
   tombent lentement et fondent dans la vapeur. Sons : l'eau qui bouillonne et le feu qui crépite, plus forts en s'approchant.
   −7 : source gelée, tout est éteint. Les lumières montent avec le niveau. */
const spaGeo=(()=>{const P=[],pl=0x9a7050,pl2=0x86603e,bl=0xf2eee4,cr=0xe6dccb;
  for(let i=0;i<9;i++){const z=-2.05+i*4.1/8;P.push([box(3.9,.12,.495,0,.05,z),i%2?pl:pl2])}
  P.push([box(.16,.42,4.6,-1.86,-.2,0),pl2],[box(.16,.42,4.6,1.86,-.2,0),pl2]);
  for(const s of[-1,1]){
    P.push([box(3.9,.32,.13,0,-.14,s*2.24),pl2]);
    for(let i=0;i<9;i++)P.push([cyl(.027,.027,.012,5,s*1.82,.112,-2.05+i*4.1/8),0x433328]);
  }
  /* Deux marches de cèdre vers l'eau, un dossier et un coussin tissé. */
  P.push([box(.43,.32,1.9,-2.12,-.11,0),pl],[box(.43,.55,1.9,-2.54,-.33,0),pl2],
    [box(2.4,.14,.08,0,.87,-1.67),pl],[box(2.4,.14,.08,0,1.06,-1.67),pl2],
    [box(.07,.7,.08,-1,.8,-1.69),pl2],[box(.07,.7,.08,1,.8,-1.69),pl2],
    [box(.62,.08,.45,.78,.58,-1.45),0x305154],[box(.04,.085,.46,.57,.58,-1.45),cr]);
  /* serviettes pliées sur le banc, peignoir pendu au poteau extérieur */
  for(let k=0;k<3;k++)P.push([box(.5,.09,.34,-.55,.59+k*.095,-1.45),k%2?bl:cr]);P.push([box(.5,.09,.34,.15,.59,-1.45),0xc8b8a0]);
  P.push([box(.5,1.05,.12,1.6,1.55,1.78),bl],[box(.62,.22,.16,1.6,2.08,1.78),bl],[box(.08,.5,.1,1.6,1.25,1.86),0xd8ccb8]);
  /* seau de bois et louche */
  P.push([cyl(.26,.22,.42,10,1.05,.27,1.15),0x7a5434],[cyl(.27,.27,.04,10,1.05,.36,1.15),0x3a3632],[cyl(.27,.27,.04,10,1.05,.17,1.15),0x3a3632],
    [cyl(.025,.025,.75,5,0,0,0).rotateZ(.9).translate(1.3,.62,1.15),0x8a6a48],[new THREE.SphereGeometry(.08,6,4,0,TAU,0,PI/2).rotateX(PI).translate(1.0,.38,1.15),0x8a6a48]);
  return merge(P)})();
const spaM=mesh(spaGeo,M(0xffffff,{vertexColors:true}));spaM.visible=false;
const braseroGeo=merge([[cyl(.55,.3,.42,10,0,.75,0),0x2a2622],[cyl(.58,.58,.05,10,0,.97,0),0x3a3430],...[0,1,2].map(i=>{const a=i*TAU/3;return[cyl(.04,.04,.75,4,Math.cos(a)*.28,.37,Math.sin(a)*.28),0x2a2622]}),
  ...[0,1,2,3].map(i=>[box(.6,.12,.12,0,.98,0,i*PI/4),0x3a2618])]);
const braseroM=mesh(braseroGeo,M(0xffffff,{vertexColors:true}));braseroM.visible=false;
const bougieGeo=merge([[cyl(.18,.27,.28,7,0,.1,0),0x51463c],[cyl(.09,.1,.04,6,0,.26,0),0x3a3430],[box(.16,.22,.16,0,.39,0),0xffd690],[new THREE.ConeGeometry(.13,.1,4).rotateY(PI/4).translate(0,.55,0),0x3a3430]]);
const bougies=inst(bougieGeo,M(0xffffff,{vertexColors:true,emissive:0x3a2a10}),false);
const NB=14,NG2=32,NF=150;let spaGl=null,spaFl=null,spaFeu=null,spaSon=null,flS=[];const BRX=SP[0]+Math.cos(PGA+1.0)*7.2,BRZ=SP[1]+Math.sin(PGA+1.0)*7.2;
const vieuxBuild5=Z.build;
Z.build=()=>{vieuxBuild5();const s0=_s;
  spaM.position.copy(pergolaM.position);spaM.rotation.y=pergolaM.rotation.y;spaM.visible=true;
  braseroM.position.set(BRX,groundZ(Z,BRX,BRZ,0)-.05,BRZ);braseroM.visible=true;braseroSol=sCyl(Z,BRX,BRZ,.6,braseroM.position.y,braseroM.position.y+1);
  for(let i=0;i<NB;i++){const a=PGA+.55+i*(TAU-1.1)/NB+rrE(-.06,.06),r=rive(a)+rrE(.75,1.05),x=SP[0]+Math.cos(a)*r,z=SP[1]+Math.sin(a)*r;const j=bougies.add(x,groundZ(Z,x,z,0)+.03,z,1,1,1,rrE(0,6),0,0,{ph:rrE(0,9)});
    if(plage(a)>.02){
      const o=bougies.a[j],bord=PLAGE+(Math.sin(a-PLAGE)>0?1:-1)*.88,dist=6.1+(i%3)*.85;
      o.x=SP[0]+dist*Math.cos(bord);o.z=SP[1]+dist*Math.sin(bord)
    }}
  bougies.make();bougies.m.name="CIT-bougies";
  spaGl=points(NB+NG2+1,1.1);spaFl=points(NF,.55,{blending:THREE.NormalBlending,opacity:.9});spaFeu=points(18,1.5);
  for(let i=0;i<NF;i++)flS.push([rrE(0,TAU),Math.sqrt(rrE(0,1))*15,rrE(0,1),rrE(.6,1.4),rrE(0,9)]);
  _s=s0};
const vieuxUpdate5=Z.update;
Z.update=lv=>{vieuxUpdate5(lv);
  spaM.position.y=pergolaM.position.y;spaM.rotation.z=pergolaM.rotation.z;braseroM.position.y=solLocal(BRX,BRZ)-.05;
  braseroSol.y0=braseroM.position.y;braseroSol.y1=braseroSol.y0+1;

  eauM.material.emissiveIntensity=Z.spaK>0?1:0};
function sonSpa(){if(spaSon||typeof AX==='undefined'||!AX||typeof noiseBuf==='undefined'||!noiseBuf||typeof master==='undefined')return;
  const s=AX.createBufferSource();s.buffer=noiseBuf;s.loop=true;const f=AX.createBiquadFilter();f.type='lowpass';f.frequency.value=420;f.Q.value=6;
  const g=AX.createGain();g.gain.value=0;const lfo=AX.createOscillator(),lg=AX.createGain();lfo.frequency.value=3.3;lg.gain.value=160;lfo.connect(lg);lg.connect(f.frequency);
  s.connect(f);f.connect(g);g.connect(master);s.start();lfo.start();spaSon={g,feu:0}}
function crepite(v){if(typeof AX==='undefined'||!AX||typeof noiseBuf==='undefined')return;const t=AX.currentTime+Math.random()*.05,s=AX.createBufferSource(),f=AX.createBiquadFilter(),g=AX.createGain();
  s.buffer=noiseBuf;f.type='bandpass';f.frequency.value=1800+Math.random()*2500;f.Q.value=3;g.gain.setValueAtTime(0,t);g.gain.linearRampToValueAtTime(v,t+.002);g.gain.exponentialRampToValueAtTime(.0005,t+.05+Math.random()*.05);
  s.connect(f);f.connect(g);g.connect(master);s.start(t,Math.random()*1.5);s.stop(t+.12)}
const vieuxTick5=Z.tick;
Z.tick=(t,dt)=>{vieuxTick5(t,dt);if(!spaGl)return;dt=dt||.016;const cam=camera.position,dC=Math.hypot(cam.x-SP[0],cam.z-SP[1]),near=dC<200,k=Z.spaK||0,fk=fogK(SP[0],eauM.position.y,SP[1]);
  /* lumières : bougies, guirlande sous la pergola (ampoules qui pendent entre les poteaux), lueur sous l'eau */
  const G=spaGl;G.visible=near&&k>0;if(G.visible){let j=0;
    bougies.a.forEach((o,i)=>{const b=k*(1.1+.25*Math.sin(t*7+o.e.ph)+.12*Math.sin(t*19+o.e.ph*2))*fk;G.P[j*3]=o.x;G.P[j*3+1]=o.y+.39;G.P[j*3+2]=o.z;G.C[j*3]=2.8*b;G.C[j*3+1]=1.55*b;G.C[j*3+2]=.5*b;j++});
    const c=Math.cos(-PGA),s=Math.sin(-PGA),h=pergolaM.position.y+2.65,px=pergolaM.position.x,pz=pergolaM.position.z,C4=[[-1.6,-1.6],[1.6,-1.6],[1.6,1.6],[-1.6,1.6]];
    for(let e=0;e<4;e++){const A=C4[e],Bq=C4[(e+1)%4];for(let q=0;q<8;q++){const u=(q+.5)/8,lx=lerp(A[0],Bq[0],u),lz=lerp(A[1],Bq[1],u),y=h-.32*Math.sin(PI*u);
        G.P[j*3]=px+lx*c+lz*s;G.P[j*3+1]=y;G.P[j*3+2]=pz-lx*s+lz*c;const b=k*(.95+.18*Math.sin(t*1.3+j*1.7))*fk;G.C[j*3]=2.4*b;G.C[j*3+1]=1.8*b;G.C[j*3+2]=1.0*b;j++}}
    G.P[j*3]=SP[0];G.P[j*3+1]=eauM.position.y+.05;G.P[j*3+2]=SP[1];const w=k*(.22+.04*Math.sin(t*1.1))*fk;G.C[j*3]=.15*w;G.C[j*3+1]=1.0*w;G.C[j*3+2]=.9*w;G.up();
    G.material.size=1.1}
  /* brasero */
  const F=spaFeu;F.visible=near&&k>0;if(F.visible){const fy=braseroM.position.y+1.0;for(let i=0;i<18;i++){const ph=(t*(.7+i*.04)+i*.31)%1,b=k*(1-ph)*(1.5+.4*Math.sin(t*13+i))*fk;
      F.P[i*3]=BRX+Math.sin(i*2.1+t*1.3)*.22*(1+ph);F.P[i*3+1]=fy+ph*(i<10?.8:3.2);F.P[i*3+2]=BRZ+Math.cos(i*1.9+t)*.22*(1+ph);F.C[i*3]=3*b;F.C[i*3+1]=1.25*b;F.C[i*3+2]=.25*b}F.up()}
  /* gros flocons lents qui fondent en touchant la vapeur */
  const S=spaFl;S.visible=dC<120;if(S.visible){const y0=eauM.position.y,top=y0+16;for(let i=0;i<NF;i++){const q=flS[i];q[2]-=dt*.045*q[3];if(q[2]<0)q[2]+=1;
      const a=q[0]+Math.sin(t*.3+q[4])*.15,x=SP[0]+Math.cos(a)*q[1]+Math.sin(t*.7+q[4])*.6,z=SP[1]+Math.sin(a)*q[1]+Math.cos(t*.6+q[4])*.6,gy=q[1]<5?y0+1.2:y0+q[1]*.35,y=gy+q[2]*(top-gy);
      S.P[i*3]=x;S.P[i*3+1]=y;S.P[i*3+2]=z;const f=sst(0,.12,q[2])*(q[1]<5?sst(0,.35,q[2]):1)*fk*.95*(1-.9*assisK);S.C[i*3]=f;S.C[i*3+1]=f;S.C[i*3+2]=f*1.02}S.up()}
  /* sons : bouillonnement et crépitement selon la distance */
  if(typeof AX!=='undefined'&&AX&&typeof soundOn!=='undefined'&&soundOn){if(dC<40)sonSpa();if(spaSon){const H=window.MZ&&MZ.P,dh=H?Math.hypot(H.x-SP[0],H.z-SP[1]):99,v=.16*sst(26,3,dh)*(k>0?1:0)*(assis?1.4:1);
      spaSon.g.gain.setTargetAtTime(v,AX.currentTime,.4);const db=H?Math.hypot(H.x-BRX,H.z-BRZ):99;if(k>0&&db<16&&Math.random()<dt*5)crepite(.09*sst(16,2,db))}}
  else if(spaSon&&typeof AX!=='undefined'&&AX)spaSon.g.gain.setTargetAtTime(0,AX.currentTime,.2)};
/* ===== 2.67 : l'eau de la source. Reflet du ciel selon l'angle (Fresnel), rides du vent, cercles des sources qui bouillonnent au fond,
   bulles qui crèvent, cercles autour du héros, reflets dorés du brasero et de la guirlande, lumière qui danse sur le fond peu profond,
   galets visibles par transparence sur les bords, étoiles reflétées quand on est assis. Tout se calcule dans le shader de l'eau : aucun objet de plus,
   sauf un lit de galets (un seul appel de dessin). Que l'Omnimessie bénisse ce reflet, et pardonne les sinus empilés. ===== */
const eauU={uT:{value:0},uR:{value:1},uN:{value:0},uLk:{value:0},uH:{value:new THREE.Vector3(0,0,0)},uC:{value:new THREE.Vector2(SP[0],SP[1])},
  uL1:{value:new THREE.Vector3()},uL2:{value:new THREE.Vector3()},uM:{value:new THREE.Vector2(99,99)},uSkyT:skyU.top,uSkyH:skyU.hor,uSunD:skyU.sunD,uSunC:skyU.sunC};
let galetsM=null,eauPrete=false,bloupT=0;
/* 2.68 : petites vagues en relief. Même fonction dans le sommet (hauteur) et le fragment (pente), pour que la lumière suive la forme.
   Vitesse de chaque train : w = racine(g·k), comme de vraies vagues d'eau profonde. */
const EAU_GL=`vec3 eW(vec2 p,float t){vec3 s=vec3(0.);vec2 d;float ph;
 d=normalize(vec2(.9,.4));ph=dot(d,p)*2.6-t*5.05;s+=vec3(.032*sin(ph),.032*2.6*cos(ph)*d);
 d=normalize(vec2(.6,-.8));ph=dot(d,p)*3.9-t*6.18;s+=vec3(.02*sin(ph),.02*3.9*cos(ph)*d);
 d=normalize(vec2(-.3,1.));ph=dot(d,p)*5.7-t*7.47;s+=vec3(.013*sin(ph),.013*5.7*cos(ph)*d);
 d=normalize(vec2(1.,.1));ph=dot(d,p)*8.3-t*9.;s+=vec3(.007*sin(ph),.007*8.3*cos(ph)*d);
 return s;}
vec3 eRh(vec2 p,vec2 c,float f,float v,float a,float t){vec2 d=p-c;float r=length(d)+.001,ex=exp(-r*.9),ph=r*f-t*v;return vec3(a*sin(ph)*ex,d/r*a*(f*cos(ph)-.9*sin(ph))*ex);}
vec3 eTout(vec2 p,vec2 hp,float hk,vec2 mp,float t){return eW(p,t)*.62+eRh(p,mp,7.,3.5,.014,t)+eRh(p,vec2(.4,-.3),7.,4.,.023,t)+eRh(p,vec2(-1.1,.8),8.,4.6,.015,t)+eRh(p,vec2(.9,1.3),9.,5.,.01,t)+eRh(p,hp,6.,5.,.058*hk,t);}
`;
function eauShader(m){m.transparent=true;m.depthWrite=true;
  m.onBeforeCompile=sh=>{Object.assign(sh.uniforms,eauU);
    sh.vertexShader='varying vec3 vWp;varying vec2 vQ;uniform float uT,uR;uniform vec3 uH;uniform vec2 uC,uM;\n'+EAU_GL+sh.vertexShader.replace('#include <begin_vertex>',
      '#include <begin_vertex>\n{vec2 wp=(modelMatrix*vec4(position,1.)).xz;float e=length((uv-.5)*2.);vec3 w=eTout(wp-uC,uH.xy-uC,uH.z,uM,uT);transformed.y+=w.x*(1.-smoothstep(.72,1.,e))*uR;}').replace('#include <worldpos_vertex>','#include <worldpos_vertex>\nvWp=(modelMatrix*vec4(transformed,1.)).xyz;vQ=(uv-.5)*2.;');
    sh.fragmentShader=`varying vec3 vWp;varying vec2 vQ;uniform float uT,uR,uN,uLk;uniform vec3 uH,uL1,uL2,uSkyT,uSkyH,uSunD,uSunC;uniform vec2 uC,uM;
float eH(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);}
`+EAU_GL+sh.fragmentShader.replace('#include <tonemapping_fragment>',`{
  vec2 p=vWp.xz-uC;float e=length(vQ);
  float dm=(1.-smoothstep(.72,1.,e));vec3 w=eTout(p,uH.xy-uC,uH.z,uM,uT);
  vec2 g=w.yz*dm+vec2(-.5,-.86)*cos(dot(p,vec2(-.5,-.86))*11.+uT*3.1)*.03+vec2(.2,-.98)*cos(dot(p,vec2(.2,-.98))*17.+uT*4.)*.015;
  vec3 N=normalize(vec3(-g.x*uR,1.,-g.y*uR));vec3 V=normalize(cameraPosition-vWp);
  float fr=.03+.97*pow(1.-clamp(dot(N,V),0.,1.),5.);vec3 R=reflect(-V,N);
  vec3 ciel=mix(uSkyH,uSkyT,smoothstep(0.,.55,R.y))*1.05;
  // Rideau boréal vu dans les rides de la source.
  float voile=R.y-.62-.085*sin(R.x*6.+uT*.14)-.055*sin(R.z*9.-uT*.19);
  vec3 aurore=mix(vec3(.08,.74,.56),vec3(.52,.27,.78),smoothstep(-.06,.24,voile));
  vec3 nuit=vec3(.012,.02,.05)+aurore*exp(-abs(voile)*9.)*(.39+.13*sin(R.x*71.+uT*.75));vec2 sq=R.xz/max(R.y,.08)*55.;float et=step(.985,eH(floor(sq)))*(1.-smoothstep(.1,.45,length(fract(sq)-.5)))*(.6+.4*sin(uT*2.+eH(floor(sq))*30.));
  ciel=mix(ciel,nuit+vec3(.8,.85,1.)*et*1.6,uN);
  vec3 col=gl_FragColor.rgb;
  float sab=smoothstep(.54,.98,e);
  // Couche minérale en profondeur, éclaircie au bord. Les galets restent lisibles en eau peu profonde.
  vec3 source=mix(vec3(.004,.072,.096),vec3(.037,.42,.366),smoothstep(.06,.88,e));
  col=mix(col,source*(1.-.42*uN),uR*(.6-.24*sab));
  float ca=sin(p.x*3.3+sin(p.y*2.1+uT*.9)*1.4)*sin(p.y*3.1+sin(p.x*2.6-uT*.7)*1.3);ca=pow(1.-abs(ca),6.);
  col*=mix(mix(1.,.55,uR),1.,smoothstep(.15,.85,e));
  col+=vec3(.36,.84,.68)*ca*(.035+.13*sab)*uR*(1.-uN*.6);
  col+=vec3(.012,.126,.124)*exp(-dot(p,p)*.22)*uLk;
  // Halo ambré autour des deux reflets nets, visible à hauteur des yeux.
  float feu=pow(max(dot(R,normalize(uL1-vWp)),0.),24.);
  float bois=pow(max(dot(R,normalize(uL2-vWp)),0.),24.);
  ciel+=vec3(1.,.46,.12)*uLk*(feu*1.6+bois*.68);
  col=mix(col,ciel,clamp(fr*(.55+.45*uR),0.,1.));
  vec3 Ld=normalize(uL1-vWp),L2=normalize(uL2-vWp);
  float s1=pow(max(dot(N,normalize(Ld+V)),0.),260.),s2=pow(max(dot(N,normalize(L2+V)),0.),180.);
  col+=(vec3(1.,.5,.16)*s1*1.65+vec3(1.,.72,.35)*s2*.87)*uLk;
  col+=uSunC*pow(max(dot(N,normalize(normalize(uSunD)+V)),0.),500.)*2.*(1.-uN);
  vec2 bq=p*3.2;vec2 bi=floor(bq);float bh=eH(bi),bl=fract(uT*(.35+bh*.5)+bh*7.);vec2 bo=vec2(eH(bi+3.),eH(bi+7.))-.5;
  float distB=length(fract(bq)-.5-bo*.6);
  float bu=(1.-smoothstep(.024,.063,abs(distB-.135*bl)))*step(.6,bh)*smoothstep(0.,.25,bl)*(1.-smoothstep(.75,1.,bl))*exp(-length(p)*.5);
  col+=vec3(.85,.95,1.)*bu*.45*uR;
  // Liseré de travertin et fins cristaux quand le bassin se fige.
  float bord=smoothstep(.88,1.,e+.012*sin(p.x*17.+p.y*9.));
  col+=vec3(.42,.53,.43)*bord*.45*uR;
  float givre=.5+.5*sin(p.x*13.+p.y*7.+sin(p.y*6.)+sin(p.x*9.));
  col=mix(mix(col,vec3(.55,.78,.91),.37)+vec3(.15,.18,.2)*(bord+pow(givre,12.)*.3),col,uR);
  col+=mix(ciel,vec3(1.),.5)*smoothstep(.028,.055,w.x*dm)*.14*uR*(1.-uN*.5);
  gl_FragColor.rgb=col;gl_FragColor.a=mix(1.,mix(.94,.53,sab),uR);
}
#include <tonemapping_fragment>`);};
  m.needsUpdate=true}
function bloup(v){if(typeof AX==='undefined'||!AX||typeof master==='undefined')return;const t=AX.currentTime+Math.random()*.03,o=AX.createOscillator(),g=AX.createGain(),f0=380+Math.random()*420;
  o.type='sine';o.frequency.setValueAtTime(f0,t);o.frequency.exponentialRampToValueAtTime(f0*2.2,t+.06);g.gain.setValueAtTime(0,t);g.gain.linearRampToValueAtTime(v,t+.008);
  g.gain.exponentialRampToValueAtTime(.0005,t+.09);o.connect(g);g.connect(master);o.start(t);o.stop(t+.12)}
const vieuxBuild6=Z.build;
Z.build=()=>{vieuxBuild6();const s0=_s;
  if(!eauPrete){eauPrete=true;eauShader(eauM.material);
    /* surface maillée (64 × 18) pour que les vagues aient du relief ; même contour irrégulier et mêmes couleurs que le disque d'avant */
    {const g=new THREE.RingGeometry(0,4.6,64,18);const pa=g.attributes.position,col=[];
      for(let k=0;k<pa.count;k++){const x=pa.getX(k),y=pa.getY(k),r=Math.hypot(x,y),a=Math.atan2(y,x),f=1+.12*Math.sin(a*3+1)+.07*Math.sin(a*7);pa.setXY(k,x*f,y*f);
        const e=r/4.6;col.push(lerp(.35,1,e*e),lerp(.75,1,e*e),lerp(.85,.95,e*e))}
      g.setAttribute('color',new THREE.Float32BufferAttribute(col,3));g.rotateX(-PI/2);g.computeBoundingSphere();eauM.geometry.dispose();eauM.geometry=g}
    /* lit de galets mouillés sous l'eau des bords : on les voit par transparence */
    let sd=11;const R=()=>{sd=(sd*16807)%2147483647;return sd/2147483647};const P=[];
    for(let i=0;i<46;i++){const a=R()*TAU,r=rive(a)*(.78+R()*.21),s=.12+R()*.22,g=new THREE.IcosahedronGeometry(1,0);const pa=g.attributes.position;
      for(let k=0;k<pa.count;k++){const f=1+.18*Math.sin(i+pa.getX(k)*3+pa.getZ(k)*6);pa.setXYZ(k,pa.getX(k)*f,pa.getY(k)*f,pa.getZ(k)*f)}
      g.scale(s*1.4,s*.3,s);g.rotateY(R()*6);g.translate(Math.cos(a)*r,-.64*sst(.99,.52,r/rive(a)),Math.sin(a)*r);P.push([g,[0x8a8a7e,0xa69c8a,0x8e7a64,0xb0a894][i%4]])}
    galetsM=mesh(merge(P),M(0xffffff,{vertexColors:true,roughness:.35,metalness:.05}),false)}
  galetsM.position.set(SP[0],surface(0)-.12,SP[1]);galetsM.visible=true;
  _s=s0};
const vieuxUpdate6=Z.update;
Z.update=lv=>{vieuxUpdate6(lv);const n=wneg(lv);eauU.uR.value=sst(-5,-1,lv);
  if(galetsM){galetsM.position.y=eauM.position.y-.12;galetsM.scale.y=sst(-5,-2,lv);galetsM.visible=lv>-5}};
const vieuxTick6=Z.tick;
Z.tick=(t,dt)=>{vieuxTick6(t,dt);if(!eauPrete)return;dt=dt||.016;eauU.uT.value=t;eauU.uN.value=assisK;eauU.uLk.value=Z.spaK||0;
  eauU.uL1.value.set(BRX,braseroM.position.y+1.3,BRZ);eauU.uL2.value.set(pergolaM.position.x,pergolaM.position.y+2.4,pergolaM.position.z);
  /* le héros fait des cercles en marchant dans l'eau ; assis, il ne reste qu'une respiration */
  const H=window.MZ&&MZ.P;let k=0;if(H){const dW=Math.hypot(H.x-SP[0],H.z-SP[1]);if(dW<4.2&&Math.abs(H.y-eauM.position.y)<1.6)k=assis?.35:1;eauU.uH.value.x=H.x;eauU.uH.value.y=H.z}
  eauU.uH.value.z+=(k-eauU.uH.value.z)*Math.min(1,dt*2);
  /* petits « bloup » des bulles qui crèvent, quand on est tout près */
  if(H&&typeof AX!=='undefined'&&AX&&typeof soundOn!=='undefined'&&soundOn&&(Z.spaK||0)>0){const d=Math.hypot(H.x-SP[0],H.z-SP[1]);bloupT-=dt;
    if(d<12&&bloupT<=0){bloupT=.35+Math.random()*1.4;bloup(.05*sst(12,2,d))}}};
/* ===== 2.69 : sol fin du vallon. La grande grille du terrain a une maille de 4,2 m (6,6 m sur Xbox) : au fond d'un vallon de 18 m de rayon,
   elle lissait tout (le vallon paraissait à peine creusé) et les décors, posés sur le vrai relief, flottaient ou s'enfonçaient.
   Ici, les cases de la grande grille autour de la source sont redessinées en cases de 60 à 82 cm, avec le même matériau (sol vivant compris).
   Les sommets de la grande grille dans ce disque sont abaissés sous les parois (Z.hSol), donc cachés dessous. Sur le pourtour, le sol fin reprend
   exactement la hauteur de la grande grille (même interpolation, mêmes diagonales) : aucune couture. Un seul appel de dessin. ===== */
let solV=null;const SOL_N=Math.max(3,Math.ceil(CELL/(SOL_LEGER?.82:.6))),SOL_R=VAL_T+CELL*1.6;
Z.hSol=(u,v,lv,n1,n2,n3,x,z)=>{
  const h=Z.h(u,v,lv,n1,n2,n3,x,z),r=Math.hypot(x-SP[0],z-SP[1]);
  return r<SOL_R?h-(r<23?19:6):h
};
function solFin(lv){
  const i0=Math.floor((SP[0]-SOL_R-X0)/CELL)-1,i1=Math.ceil((SP[0]+SOL_R-X0)/CELL)+1,j0=Math.floor((SP[1]-SOL_R-Z0)/CELL)-1,j1=Math.ceil((SP[1]+SOL_R-Z0)/CELL)+1;
  const ci=i1-i0,cj=j1-j0,W=ci*SOL_N+1,Hh=cj*SOL_N+1,dd=CELL/SOL_N;
  const pous=(i,j)=>{const k=j*GW+i;return Math.hypot(tP[k*3]-SP[0],tP[k*3+2]-SP[1])<SOL_R};
  /* hauteurs naturelles (sans vallon) aux coins de la grande grille, comme les aurait la grande maille */
  VAL_OFF=true;const HN=new Float32Array((ci+1)*(cj+1));for(let b=0;b<=cj;b++)for(let a=0;a<=ci;a++){const k=(j0+b)*GW+i0+a;HN[b*(ci+1)+a]=groundZ(Z,tP[k*3],tP[k*3+2],lv)}VAL_OFF=false;
  const interp=(x,z)=>{const fx=(x-X0)/CELL,fz=(z-Z0)/CELL;let i=Math.floor(fx),j=Math.floor(fz);i=clamp(i,i0,i1-1);j=clamp(j,j0,j1-1);const u=fx-i,w=fz-j,a=i-i0,b=j-j0,
      ha=HN[b*(ci+1)+a],hb=HN[b*(ci+1)+a+1],hc=HN[(b+1)*(ci+1)+a],hd=HN[(b+1)*(ci+1)+a+1];
    if((i+j)&1)return u+w<1?ha+(hb-ha)*u+(hc-ha)*w:hd+(hc-hd)*(1-u)+(hb-hd)*(1-w);
    return w>u?ha+(hd-hc)*u+(hc-ha)*w:ha+(hb-ha)*u+(hd-hb)*w};
  if(!solV){const idx=[],dehors=[],actif=new Uint8Array(ci*cj);
    for(let b=0;b<cj;b++)for(let a=0;a<ci;a++){const i=i0+a,j=j0+b;if(!(pous(i,j)||pous(i+1,j)||pous(i,j+1)||pous(i+1,j+1)))continue;
      actif[b*ci+a]=1;
      // Regrouper au début les indices visibles depuis le fond et le couloir de sortie.
      const dx=X0+(i+.5)*CELL-SP[0],dz=Z0+(j+.5)*CELL-SP[1];
      const proche=Math.hypot(dx,dz)<17+CELL||dx*axeX+dz*axeZ>0&&Math.abs(dz*axeX-dx*axeZ)<9+CELL;
      const faces=proche?idx:dehors;
      for(let q=0;q<SOL_N;q++)for(let p=0;p<SOL_N;p++){const A=(b*SOL_N+q)*W+a*SOL_N+p,B=A+1,C=A+W,D=C+1;faces.push(A,C,B,B,C,D)}}
    const g=new THREE.BufferGeometry(),n=W*Hh;
    for(const [nm,sz] of[['position',3],['normal',3],['color',3],['glow',1],['solEf',1]])g.setAttribute(nm,new THREE.BufferAttribute(new Float32Array(n*sz),sz));
    g.attributes.solEf.array.fill(1);g.setIndex(idx.concat(dehors));
    Z.solProche=g;Z.indicesProches=idx.length;
    const m=new THREE.Mesh(g,terrain.material);m.receiveShadow=true;m.castShadow=true;m.name="CIT-vallon";scene.add(m);solV={m,W,Hh,dd,ci,actif,x0:X0+i0*CELL,z0:Z0+j0*CELL,hs:new Float32Array(n)}}
  const {m,W:w2,Hh:h2,x0,z0,hs}=solV,A=m.geometry.attributes,P=A.position.array,C=A.color.array,G=A.glow.array,N=A.normal.array;
  for(let b=0;b<h2;b++)for(let a=0;a<w2;a++){const k=b*w2+a,x=x0+a*dd,z=z0+b*dd;
    const d=Math.hypot(x-SP[0],z-SP[1]);
    const h=(d<=VAL_T?groundZ(Z,x,z,lv):d>=SOL_R?interp(x,z):
      lerp(interp(x,z),groundZ(Z,x,z,lv),sst(SOL_R,VAL_T,d)))-(CRAT.size?creux(x,z):0);
    hs[k]=h;P[k*3]=x;P[k*3+1]=h;P[k*3+2]=z;const q=Z.loc(x,z);G[k]=Z.col(q[0],q[1],lv,h,N1(x,z),N2(x,z),N3(x,z),x,z,tc);
    if(d<VAL_T)couleurVallon(x,z,lv,h,tc);
    if(d<10){
      const chaud=Z.spaK,amb=chaud*(.38*sst(3,0,Math.hypot(x-BRX,z-BRZ))+.18*sst(3.7,1.2,Math.hypot(x-PGX,z-PGZ)));
      const vert=chaud*sst(1.6,0,Math.abs(d-rive(Math.atan2(z-SP[1],x-SP[0]))));
      tc[0]+=amb;tc[1]+=.42*amb+.095*vert;tc[2]+=.12*amb+.084*vert;G[k]+=.5*vert+.66*amb
    }
    C[k*3]=tc[0];C[k*3+1]=tc[1];C[k*3+2]=tc[2]}
  for(let b=0;b<h2;b++)for(let a=0;a<w2;a++){const k=b*w2+a,l=hs[b*w2+Math.max(0,a-1)],r=hs[b*w2+Math.min(w2-1,a+1)],d=hs[Math.max(0,b-1)*w2+a],u=hs[Math.min(h2-1,b+1)*w2+a];
    const nx=(l-r)/(2*dd),nz=(d-u)/(2*dd),L=Math.hypot(nx,1,nz);N[k*3]=nx/L;N[k*3+1]=1/L;N[k*3+2]=nz/L}
  for(const nm of['position','color','normal','glow'])A[nm].needsUpdate=true;m.geometry.computeBoundingSphere()}
// Les triangles de la petite grille ont tous la diagonale B-C.
Z.solVallon=(x,z)=>{
  if(!solV)return;
  const {x0,z0,W,Hh,dd,ci,actif,hs}=solV,fx=(x-x0)/dd,fz=(z-z0)/dd;
  if(fx<0||fz<0||fx>=W-1||fz>=Hh-1)return;
  const i=Math.floor(fx),j=Math.floor(fz);
  if(!actif[Math.floor(j/SOL_N)*ci+Math.floor(i/SOL_N)])return;
  const u=fx-i,v=fz-j,k=j*W+i,a=hs[k],b=hs[k+1],c=hs[k+W],d=hs[k+W+1];
  return u+v<=1?a+u*(b-a)+v*(c-a):d+(1-u)*(c-d)+(1-v)*(b-d)
};
Z.recalerVallon=(x,z,r)=>{
  if(solV&&Math.hypot(x-SP[0],z-SP[1])<SOL_R+r+CELL*3)Z.update(Z.lv)
};
/* Un même profil irrégulier pour le mur, ses corniches en surplomb et les racines.
   Pas de toit au-dessus du bassin. Les deux bouts se perdent dans les talus du sentier. */
function paroisCenote(){
  const facettes=[],couleurs=[],plantes=[],N=SOL_LEGER?92:146;
  const profil=[[-.09,-.03],[.095,.025],[.14,.035],[.155,.13],[.22,.14],[.24,.045],
    [.31,.07],[.34,.17],[.43,.18],[.47,.10],[.53,.12],[.55,.25],[.62,.26],
    [.68,.115],[.73,.005],[.77,-.06],[.805,-.04],[.855,.14],[.91,.24],[.96,.53],[.89,1.29]];
  const roche=[0x464d44,0x736857,0x90816c,0x635c52,0x47463a,0x796957,0x9c876f,0x7b705d,
    0x4c5041,0x675a4e,0x998468,0x6d6255,0x4b473d,0x544c3c,0x453d35,0x796853,0xaf926e,0x967957,0x74764b,0x55623f];
  function point(a,j){
    const [h,k]=profil[j],r0=pied(a),r1=corniche(a);
    const bord=sst(.52,.76,Math.abs(Math.atan2(Math.sin(a-VAL_A),Math.cos(a-VAL_A))));
    const r=lerp(r0,r1,k)+.27*Math.sin(19*a+3*h)+.16*Math.cos(a*33-h*4)+(1-bord)*5.1;
    const y=VAL_P*(h+.029*Math.sin(5*a+2*h)+.015*Math.sin(a*14)+.008*Math.cos(27*a+j));
    return [Math.cos(a)*r,y,Math.sin(a)*r]
  }
  for(let i=0;i<N;i++){
    const a=VAL_A+.52+(TAU-1.04)*i/N,b=VAL_A+.52+(TAU-1.04)*(i+1)/N;
    for(let j=0;j<profil.length-1;j++){
      const A=point(a,j),B=point(b,j),C=point(a,j+1),D=point(b,j+1);
      const c=LIN(roche[j]),k=.75+.33*hash(i,7)+.16*hash(i,j);
      for(const q of [A,B,C,B,D,C]){facettes.push(...q);couleurs.push(c[0]*k,c[1]*k,c[2]*k)}
    }
    if(i%4===1){
      const [x,y,z]=point(a,16),longueur=1.8+5.3*hash(i,4);
      for(let l=0;l<3;l++){
        const v=new THREE.CatmullRomCurve3(Array.from({length:7},(_,k)=>{
          const t=k/6,r=-.18-.32*Math.sin(t*PI)+.17*Math.cos(i+k);
          return new THREE.Vector3(x+r*Math.cos(a)+.19*l,y+.19-longueur*t*(1-l*.19),z+r*Math.sin(a)+.16*Math.sin(l+k))
        }));
        plantes.push([new THREE.TubeGeometry(v,8,.028+l*.009,4),l===0?0x423621:0x485a2c]);
        for(let n=0;n<6;n++){
          const p=v.getPoint(.1+.14*n),g=new THREE.OctahedronGeometry(.16).scale(.56,1.35,.36);
          g.rotateZ(n%2?-.73:.73);g.rotateY(-a);g.translate(p.x,p.y,p.z);
          plantes.push([g,n%2?0x728445:0x425c35])
        }
      }
    }
  }
  // Touffes de fougères dans les fissures humides.
  for(let i=0;i<34;i++){
    const a=VAL_A+.82+hash(i,19)*(TAU-1.64),[x,y,z]=point(a,i%3===0?2:i%3===1?6:10);
    for(let j=0;j<9;j++){
      const angle=j*TAU/9+hash(i,j),L=.36+.75*hash(j,i+18);
      const f=new THREE.OctahedronGeometry(1).scale(.082,L*.54,.035);
      f.translate(0,L*.48,0);f.rotateZ(.6+hash(i,j)*1.1);f.rotateY(angle-a);
      f.translate(x,y,z);plantes.push([f,j%2?0x789340:0x406132])
    }
  }
  const g=new THREE.BufferGeometry();
  g.setAttribute('position',new THREE.Float32BufferAttribute(facettes,3));
  g.setAttribute('color',new THREE.Float32BufferAttribute(couleurs,3));g.computeVertexNormals();
  const m=mesh(mergeVC([[g,0xffffff],...plantes]),M(0xffffff,{vertexColors:true,side:THREE.DoubleSide,roughness:.92}));
  // Le reflet turquoise reste près de la ligne d'eau. Un seul matériau pour toute la paroi.
  m.material.onBeforeCompile=sh=>{
    sh.uniforms.tempsSource=eauU.uT;sh.uniforms.chaleurSource=eauU.uLk;
    sh.vertexShader='varying vec3 vRoc;\n'+sh.vertexShader.replace('#include <begin_vertex>',`#include <begin_vertex>
      vRoc=position;`);
    sh.fragmentShader='varying vec3 vRoc;uniform float tempsSource,chaleurSource;\n'+sh.fragmentShader.replace('#include <emissivemap_fragment>',`#include <emissivemap_fragment>
      float bas=1.-smoothstep(0.,5.8,vRoc.y);
      float onde=.5+.5*sin(vRoc.x*3.4+vRoc.y*5.+sin(vRoc.z*4.-tempsSource*.72)+tempsSource*.88);
      totalEmissiveRadiance+=bas*chaleurSource*vec3(.012,.089,.078)*(.4+.6*onde*onde);
      totalEmissiveRadiance+=diffuseColor.rgb*.075;`)
  };
  m.name='CIT-calcaire';m.position.set(SP[0],0,SP[1]);return m
}
// Draps en lin posés sur le sable. Chaque bord suit le relief.
function lingePlage(){
  const pieces=[];
  for(const s of [-1,1]){
    const a=PLAGE+.21+s*.094;
    for(let i=0;i<14;i++){
      const r=6.62+i*.143;
      pieces.push([box(.147,.035,.92,Math.cos(a)*r,.025,Math.sin(a)*r,-a),
        i===1||i===12?0xfce4af:s<0?0x247e78:0xa14535])
    }
    pieces.push([cyl(.13,.13,.68,10,0,0,0).rotateX(PI/2).rotateY(-a).translate(Math.cos(a)*8.32,.156,Math.sin(a)*8.32),0xf6e5cc])
  }
  const o=mesh(merge(pieces),M(0xffffff,{vertexColors:true}),false);
  o.position.set(SP[0],0,SP[1]);o.name='CIT-plage';return o
}
let parois,linge;
const solLocal=(x,z)=>Z.solVallon(x,z)??groundZ(Z,x,z);
function asseoirBlocs(m,blocs){
  const g=m.geometry,a=g.attributes.position;
  if(!g.userData.origine)g.userData.origine=a.array.slice();
  const base=g.userData.origine;
  for(const [i,n,x,z] of blocs){
    const y=solLocal(m.position.x+x,m.position.z+z)-m.position.y;
    for(let j=i;j<i+n;j++)a.setY(j,base[3*j+1]+y)
  }
  a.needsUpdate=true;g.computeBoundingSphere()
}
function recalerDecor(lv){
  if(!parois){
    parois=paroisCenote();linge=lingePlage();
    Z.proches=[solV.m,parois,linge,galetsM,eauM,margelleM,spaM,braseroM,pergolaM,pergolaNeige,
      voute,maelleB,brume,brume2,volutes,vapeur,spaGl,spaFl,spaFeu,bougies.m,
      valS.m,valK.m,valB.m,valC.m,pins.m,ruinesM,lanterneM,lueurR,tenteM,marmiteM,feuR];
  }
  parois.position.y=eauM.position.y-.12;
  linge.visible=lv>-5;
  const g=linge.geometry,a=g.attributes.position;
  if(!g.userData.h)g.userData.h=Array.from({length:a.count},(_,j)=>a.getY(j));
  for(let j=0;j<a.count;j++)a.setY(j,g.userData.h[j]+solLocal(SP[0]+a.getX(j),SP[1]+a.getZ(j)));
  a.needsUpdate=true;g.computeBoundingSphere();
  asseoirBlocs(margelleM,blocsRive);asseoirBlocs(ruinesM,blocsRuine);
  // Les fanaux de rive se posent sur la plus haute surface réellement présente.
  margelleM.updateMatrixWorld(true);
  const rayon=new THREE.Raycaster(new THREE.Vector3(),new THREE.Vector3(0,-1,0));
  for(const o of bougies.a){
    const h=solLocal(o.x,o.z);rayon.ray.origin.set(o.x,h+4,o.z);
    const roc=rayon.intersectObject(margelleM)[0];
    o.y=Math.max(h,roc?roc.point.y:h)+.025
  }
  bougies.set(()=>lv>-5?1:0);
  for(const s of piliersRuine)s.y1=solLocal(s.x,s.z)+s.h;
  lanterneM.position.y=solLocal(RC[0]+2,RC[1]-6)+10.5;
  tenteSol.y1=tenteM.position.y+2.38*tenteM.scale.y;
}
function recalerArbres(){
  for(const [arbres,sommets] of [[spruce,caps],[birch,crown],[valS,valK],[valB,valC],[pins,null]]){
    arbres.a.forEach((o,i)=>{
      if(!o.sx)return;
      const y=Z.solVallon(o.x,o.z);if(y===undefined)return;
      const h=y-.24,haut=sommets&&sommets.a[i];
      if(haut)haut.y+=h-o.y;
      o.y=h
    })
  }
}

const vieuxUpdate7=Z.update;
Z.update=lv=>{
  const actif=Z.reg&&typeof terrain!=='undefined'&&terrain;
  if(actif){Z.spaK=sst(-5,-1,lv)*(.75+.35*wpos(lv));solFin(lv);recalerArbres()}
  vieuxUpdate7(lv);
  if(actif)recalerDecor(lv)
};
/* Maëlle rejoint la source dès qu'elle est dégelée. */
margelleM.name='CIT-berge';ruinesM.name='CIT-ruines';tenteM.name='CIT-tente';braseroM.name='CIT-brasero';
eauM.name='CIT-source';voute.name='CIT-ciel-bain';spaM.name='CIT-terrasse';
const MB0=[SP[0]+Math.cos(PGA+PI)*2.8,SP[1]+Math.sin(PGA+PI)*2.8];let mbX=MB0[0],mbZ=MB0[1],assisT=0,mbF=null;
const vieuxTick8=Z.tick;
Z.tick=(t,dt)=>{vieuxTick8(t,dt);if(!eauPrete)return;dt=dt||.016;const H=window.MZ&&MZ.P;
  // À 22,6 m de la source, le camp doit garder ses 5,5 m de dialogue sur tous les côtés.
  // Deux seuils évitent les allers-retours à chaque pas sur la limite.
  const dH=H?Math.hypot(H.x-SP[0],H.z-SP[1]):99,on=dH<(maelleB.visible?16:15)&&(Z.lvM||0)>-5;
  maelleB.visible=on;maelleM.visible=!on&&(Z.lvM||0)>-5;maelleSol.on=maelleM.visible;
  assisT=assis?assisT+dt:0;animerMaelle(t,assisT,H);
  if(on){let tx=MB0[0],tz=MB0[1];
    if(!assis)mbF=null;if(assis&&H){if(!mbF){mbF=new THREE.Vector3();camera.getWorldDirection(mbF);mbF.y=0;mbF.normalize()}const f=mbF;
      /* Depuis la rive, regarder vers le bassin évite de placer Maëlle derrière le héros. */
      if(dH>1.25&&f.x*(H.x-SP[0])+f.z*(H.z-SP[1])>-.25*dH)f.set((SP[0]-H.x)/dH,0,(SP[1]-H.z)/dH);
      tx=H.x+f.x*1.12;tz=H.z+f.z*1.12;const r=Math.hypot(tx-SP[0],tz-SP[1]);if(r>3)(tx=SP[0]+(tx-SP[0])*3/r,tz=SP[1]+(tz-SP[1])*3/r)}
    const k=1-Math.exp(-dt*(assis?1.65:.9));mbX+=(tx-mbX)*k;mbZ+=(tz-mbZ)*k;
    // Ne pas traverser le visage du joueur en rejoignant sa place.
    if(assis&&H){
      const dx=mbX-H.x,dz=mbZ-H.z,d=Math.hypot(dx,dz);
      if(d<.96){
        mbX=H.x+mbF.x*.96;mbZ=H.z+mbF.z*.96
      }
    }
    maelleB.position.set(mbX,eauM.position.y+.045+.013*Math.sin(t*1.3)+.008*Math.sin(t*2.6),mbZ);
    maelleB.rotation.z=.012*Math.sin(t*.83);
    if(H){const a=Math.atan2(H.x-mbX,H.z-mbZ);maelleB.rotation.y+=(((a-maelleB.rotation.y)%TAU+TAU+PI)%TAU-PI)*Math.min(1,dt*5)}
    if(assis&&H){H.face=Math.atan2(mbX-H.x,mbZ-H.z);if(sst(4,10,assisT)<.6)carteMaelle(true,'« Reste un peu. L\'eau est bonne… et regarde : le ciel s\'ouvre. »');else carteMaelle(false)}
    eauU.uM.value.set(mbX-SP[0],mbZ-SP[1])}
  else eauU.uM.value.set(99,99)};
/* ===== 2.71 : arbres plus fins et brume qui bouge.
   Sapins : cinq étages de branches au bord dentelé et retombant, plus clairs au bout des branches, plus sombres vers le tronc.
   Bouleaux blancs : écorce blanche marquée de lenticelles noires, pied plus sombre, trois branches, couronne en grappes.
   Pins : nouveaux, autour du vallon, tronc nu roux en haut et houppiers aplatis. La calotte de neige des sapins reste alignée sur l'étage du haut.
   Seules les zones de Saint-David-de-Falardeau changent (les maillages sont propres à la zone). ===== */
function mergeVC(parts){const pos=[],col=[];
  for(const [g0,hex] of parts){const g=g0.index?g0.toNonIndexed():g0,c=LIN(hex===undefined?0xffffff:hex),P=g.attributes.position.array,V=g.attributes.color?g.attributes.color.array:null;
    for(let i=0;i<P.length;i++)pos.push(P[i]);for(let i=0;i<P.length/3;i++){const m=V?[V[i*3],V[i*3+1],V[i*3+2]]:[1,1,1];col.push(c[0]*m[0],c[1]*m[1],c[2]*m[2])}}
  const g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.Float32BufferAttribute(pos,3));g.setAttribute('color',new THREE.Float32BufferAttribute(col,3));g.computeVertexNormals();return g}
const vcol=(g,f)=>{const pa=g.attributes.position,c=[];for(let k=0;k<pa.count;k++){const v=f(pa.getX(k),pa.getY(k),pa.getZ(k),k);c.push(v[0],v[1],v[2])}g.setAttribute('color',new THREE.Float32BufferAttribute(c,3));return g};
const hsh=(a,b)=>{const s=Math.sin(a*127.1+b*311.7)*43758.5453;return s-Math.floor(s)};
const sapinGeo=(()=>{const P=[],T=[[2.9,3.8,3.9],[2.45,3.6,5.9],[2.05,3.4,7.7],[1.75,3.2,9.3],[1.4,4.4,11.6]];
  T.forEach(([r,h,y],ti)=>{const g=new THREE.ConeGeometry(r,h,9,1,true),pa=g.attributes.position;
    for(let k=0;k<pa.count;k++){const x=pa.getX(k),yy=pa.getY(k),z=pa.getZ(k),rr_=Math.hypot(x,z);if(rr_<1e-4)continue;const a=Math.atan2(z,x),seg=Math.round((a+PI)/(TAU/9))%2;
      let f=1,dy=0;if(yy<-h/2+1e-3){f=seg?.8:1.1;dy=seg?.3:-.2}pa.setXYZ(k,x*f,yy+dy,z*f)}
    g.rotateY(ti*.37);vcol(g,(x,yy,z)=>{const e=clamp((yy+h/2)/h,0,1),o=clamp(Math.hypot(x,z)/r,0,1.1),v=.55+.45*o*(1-e*.5);return[v*.95,v,v*.97]});g.translate(0,y,0);P.push([g,0xffffff])});
  P.push([cyl(.3,.42,3,6,0,1.5,0),0x3a2a1e]);return mergeVC(P)})();
const bouleauGeo=(()=>{const P=[];const g=new THREE.CylinderGeometry(.16,.3,9,6,6,true);g.translate(0,4.5,0);
  vcol(g,(x,y,z)=>{const a=Math.atan2(z,x),row=Math.round(y/1.5),sg=Math.round((a+PI)/(TAU/6));let v=hsh(row,sg)<.22?.13:1;if(y<1.2)v=Math.min(v,.42+.4*y/1.2);return[v,v,v*.98]});P.push([g,0xffffff]);
  for(let i=0;i<2;i++){const b=cyl(.025,.06,2.6,3,0,1.3,0);b.rotateZ(.75+i*.12);b.rotateY(i*2.1+.4);b.translate(0,5.2+i*.8,0);P.push([b,0xd8d4cc])}
  return mergeVC(P)})();
const grappeGeo=(()=>{const P=[],Q=[[0,0,0,2.1,1],[1.3,.7,.5,1.4,.82],[-1.2,1,-.5,1.45,1.1]];
  for(const [x,y,z,r,v] of Q){const g=new THREE.IcosahedronGeometry(r,0);g.scale(1,1.15,1);g.translate(x,y*1.25,z);vcol(g,()=>[v,v,v]);P.push([g,0xffffff])}return mergeVC(P)})();
const pinGeo=(()=>{const P=[[cyl(.24,.34,4,6,0,2,0),0x4a3424],[cyl(.17,.24,7,6,0,7.5,0),0xa0603a]];
  for(const [x,y,z,r,v] of[[0,12.2,0,1.9,1],[1.3,11.1,.5,1.5,.8],[-1.2,10.6,-.4,1.6,.9],[.3,10,-1.3,1.4,.75],[-.4,11.4,1.2,1.3,.95]]){const g=new THREE.IcosahedronGeometry(r,0);g.scale(1.15,.5,1.15);g.translate(x,y,z);vcol(g,()=>[v,v,v]);P.push([g,0xffffff])}
  for(let i=0;i<3;i++){const b=cyl(.04,.08,1.8,4,0,.9,0);b.rotateZ(1.1);b.rotateY(i*2.2);b.translate(0,9.4+i*.4,0);P.push([b,0x7a4a2c])}
  return mergeVC(P)})();
const pins=inst(pinGeo,M(0xffffff,{vertexColors:true}));let pinsFaits=false,brume2=null,volutes=null;const B2=170,BV=48,b2S=[],bvS=[];
const vieuxBuild9=Z.build;
Z.build=()=>{vieuxBuild9();const s0=_s;
  for(const o of[spruce,valS])o.m.geometry=sapinGeo;spruce.m.material.side=THREE.DoubleSide;spruce.m.material.needsUpdate=true;
  for(const o of[birch,valB]){o.m.geometry=bouleauGeo;o.m.material.vertexColors=true;o.m.material.needsUpdate=true}
  for(const o of[crown,valC]){o.m.geometry=grappeGeo;o.m.material.vertexColors=true;o.m.material.needsUpdate=true}
  if(!pinsFaits){pinsFaits=true;let sd=4242;const R=(a,b)=>{sd=(sd*16807)%2147483647;return a+(b-a)*sd/2147483647};
    for(let i=0;i<70&&pins.a.length<34;i++){const a=R(0,TAU),r=R(VAL_R1+1.5,40),x=SP[0]+Math.cos(a)*r,z=SP[1]+Math.sin(a)*r;
      if(valSentier(x,z)>.02||Math.hypot(x-RC[0],z-RC[1])<20||!inPoly(Z.poly,x,z)||dPoly(Z.poly,x,z)<6)continue;const s=R(.85,1.3);pins.add(x,groundZ(Z,x,z,0)-.3,z,s,R(.9,1.25)*s,s,R(0,6))}
    pins.make();pins.m.name="CIT-pins";
    brume2=points(B2,13,{blending:THREE.NormalBlending,opacity:.15});volutes=points(BV,3.3,{opacity:.17});
    for(let i=0;i<B2;i++)b2S.push([R(-1,1),R(0,40),R(.25,1),R(.2,3.2),R(0,9),R(.6,1.4)]);for(let i=0;i<BV;i++)bvS.push([R(0,TAU),Math.sqrt(R(0,1))*3.8,R(0,1),R(.6,1.4)])}
  _s=s0};
const vieuxUpdate9=Z.update;
Z.update=lv=>{vieuxUpdate9(lv);if(pinsFaits){const p=wpos(lv);pins.a.forEach(o=>{o.dy=0});pins.set(()=>lv>-6?1:.0,(o,i,c)=>{cSpr(lv,c);const s=.75+.35*o.r;c[0]*=s;c[1]*=s*1.05;c[2]*=s})}};
const vieuxTick9=Z.tick;
Z.tick=(t,dt)=>{vieuxTick9(t,dt);if(!brume2)return;const cam=camera.position,dC=Math.hypot(cam.x-SP[0],cam.z-SP[1]),bk=Z.brK||0,y0=eauM.position.y;
  /* nappes : elles glissent avec le vent d'un bord à l'autre du vallon, montent un peu le long des parois, respirent */
  const B=brume2;B.visible=dC<230&&bk>0;if(B.visible){const wx=Math.cos(.6),wz=Math.sin(.6),fs=fogK(SP[0],y0,SP[1]),lvb=Z.lv||0,tb=lvb>0?1:.92;
    for(let i=0;i<B2;i++){const q=b2S[i],u=((q[1]+t*q[2]*.55)%40)-20,off=q[0]*(VAL_R1+2)+Math.sin(t*.07+q[4])*2.5,x=SP[0]+wx*u-wz*off,z=SP[1]+wz*u+wx*off,d=Math.hypot(x-SP[0],z-SP[1]);
      const y=Math.max(y0,solLocal(x,z))+q[3]+Math.sin(t*.23+q[4])*.4;B.P[i*3]=x;B.P[i*3+1]=y;B.P[i*3+2]=z;
      const dc=Math.hypot(x-cam.x,y-cam.y,z-cam.z),f=(1-.85*assisK)*bk*fs*(.5+.5*Math.sin(t*.19+q[4]*1.3))*sst(VAL_R1+5,VAL_R1-3,d)*sst(0,4,u+20)*sst(0,4,20-u)*sst(3,10,dc)*.9;B.C[i*3]=f*tb;B.C[i*3+1]=f*tb;B.C[i*3+2]=f}B.up()}
  /* volutes : de fins filets de vapeur qui montent de l'eau en tournant */
  const V=volutes;V.visible=dC<120&&bk>0&&(Z.vapK||0)>0;if(V.visible){const k=(Z.vapK||0);for(let i=0;i<BV;i++){const q=bvS[i],ph=(t*.09*q[3]+q[2])%1,a=q[0]+ph*2.5;
      const x=SP[0]+Math.cos(a)*(q[1]+ph*1.2),z=SP[1]+Math.sin(a)*(q[1]+ph*1.2),y=y0+.15+ph*4.5;V.P[i*3]=x;V.P[i*3+1]=y;V.P[i*3+2]=z;
      const f=(1-.85*assisK)*Math.sin(ph*PI)*k*sst(2.5,8,Math.hypot(x-cam.x,y-cam.y,z-cam.z))*.95;V.C[i*3]=f*(.62+.32*ph);V.C[i*3+1]=f;V.C[i*3+2]=f*(.92+.08*ph)}V.up()}};
/* 2.73 : crochets pour falardeau-lieux.js (les lieux du livre) : ranger les arbres d'un endroit, faire sonner la cloche, savoir si l'on est au bain */
Z.dansCenote=(p,cam)=>!!Z.proches&&Math.hypot(p.x-SP[0],p.z-SP[1])<10.5&&
  Math.hypot(cam.x-SP[0],cam.z-SP[1])<11.4&&Math.max(cam.y,p.y)<eauM.position.y+7;
Z.effetsCenote=[];
// Raccourcir la perche de caméra avant la roche, sans survoler la paroi.
Z.perche=(x,y,z,dx,dy,dz)=>{
  if(!solV||Math.hypot(x-SP[0],z-SP[1])>29)return 1;
  const n=Math.ceil(Math.hypot(dx,dz)/.31);
  const dedans=Math.hypot(x-SP[0],z-SP[1])<9.4&&y<eauM.position.y+5;
  for(let i=1;i<=n;i++){
    const t=i/n,h=Z.solVallon(x+t*dx,z+t*dz);
    if(h!==undefined&&h+.64>y+t*dy)return (i-1)/n;
    if(dedans){
      const u=x+t*dx-SP[0],v=z+t*dz-SP[1],a=Math.atan2(v,u);
      if(angD(a,VAL_A)>.56&&Math.hypot(u,v)>pied(a)-.32&&u*dx+v*dz>0)return Math.max(.07,(i-1)/n)
    }
  }
  return 1
};
Z.source=SP;Z.auBain=()=>assis;Z.sonner=(n,lv)=>{cloches(n,lv);cloche.v+=1.6};Z.carillon=carillon;
Z.ranger=f=>{for(const [A,B] of[[spruce,caps],[birch,crown]]){A.a.forEach((o,i)=>{if(f(o.x,o.z)){o.sx=o.sy=o.sz=0;const c=B.a[i];if(c)c.sx=c.sy=c.sz=0}});A.set();B.set()}};
})();

/* ================= LE PUITS DES NEUF ÉDITS ================= */
(()=>{const Z=DON;
Z.info={nom:'Le Puits des Neuf Édits',sur:'Donjon · Pentagone · Volcan · Inspiration chinoise impériale',pm:'Tyrannie',pp:'Liberté',conteur:'Conteur C, le Maître du jeu sournois',
  recit:'Il était une fois un empereur qui voulait des lois auxquelles la lave elle-même obéirait. Il fit creuser au fond du cratère un puits de neuf étages et grava un Édit à chacun. Le neuvième, il le fit tailler dans un sceau de jade céladon, à l\'envers, comme tous les sceaux. La lave obéit et durcit en croûte. L\'empereur, lui, ne remonta jamais. Le puits a sa morale, gravée sous la margelle : un ordre s\'applique d\'abord à la main qui le grave.',
  pal:['Croûte brun-violet laquée d\'empreintes vermillon. Dalles céladon et dalles de jade fondu, presque du même vert. Pluie tiède de lapilli.','Fumerolles rabattues en voiles jaune soufre, auvents de laque rouge, une tablette clouée à chaque palier.','Cratère de basalte brun, pagodes de tuf à demi fondues, lueurs orange, fumerolles libres.','La croûte se fend, la lave coule en rigoles. Les tablettes sont retournées face contre terre.','Le puits est ouvert sur le ciel. Fontaines de lave vermillon, panaches jaune soufre, et une passerelle de dominos que nulle règle ne prévoit.']};
Z.atm=atmo({top:['#24161f','#4a3a20','#3d3029','#5f86ac','#1c4a9c'],hor:['#48282f','#8f7f30','#7a4a2a','#d8cfc6','#d88a36'],sun:['#a06a5a','#d9b860','#ffb070','#fff0dd','#fff1c0'],
  hs:['#8a6a74','#8a7a40','#806050','#b0c0d0','#ffd070'],hg:['#2a1a20','#3a3018','#40241a','#6a3a2a','#ff5a2a'],clc:['#2a1c22','#a89a3a','#5a4a40','#f2efe8','#f6e27a'],wc:['#2a2024','#d9c860','#ff8a3a','#ff9a4a','#ff5a1e'],
  sunI:[.6,.7,1,1.25,1.7],hI:[1.15,.9,1,.8,.8],fog:[.012,.011,.006,.0045,.0022],el:[55,45,35,45,50],cl:[1,1,.8,.6,.5],wn:[.8,.4,.2,.4,.9],wv:[14,3,-3,-4,-6],wd:[1,3,2,2,3],ws:[.3,.3,.22,.25,.3],wI:[1,1,3,3.5,4.5],
  exp:[1.55,1.2,1.35,1.05,1],bl:[.9,.8,1.1,1.2,1.3],az:-120});
const lavaY=lv=>lv>=0?-25+wpos(lv)*11:-25-wneg(lv)*7;Z.lavaY=lavaY;
Z.h=(u,v,lv,n1,n2)=>{const r=Math.hypot(u,v),t=wpos(lv),crest=12*(.8+.5*n1);
  if(r>=47)return crest*Math.exp(-((r-47)/10)*((r-47)/10))+(n2-.5)*1.4;
  const q=(41-r)/3.9;let st,cone;
  if(q<=0)st=cone=lerp(crest,5,sst(47,41,r));
  else{const k=Math.floor(q),f=q-k;st=5-3.4*Math.min(9,k+sst(.6,1,f));cone=5-3.4*Math.min(9,q)+(n2-.5)*5}
  return Math.max(lerp(st,cone,t*.85),lavaY(lv))};
const cCrust=ramp('#3a2630','#3f3326','#3b2d26','#2e211d','#241815'),cCel=LIN('#a9c9b0'),cJade=LIN('#86b392'),cSeal=LIN('#c8321e'),cSul=LIN('#d9c23a'),
  cLava=ramp('#7a2a10','#c85a14','#ff7a1e','#ff5a1a','#ff3a14');
Z.col=(u,v,lv,h,n1,n2,n3,x,z,o)=>{const r=Math.hypot(u,v),n=wneg(lv),t=wpos(lv);cCrust(lv,o);let s=.75+.5*n2;if(r<41&&r>5.9){const q=(41-r)/3.9,f=q-Math.floor(q);s*=f>.6?.55:f>.4?1.7:1}o[0]*=s;o[1]*=s;o[2]*=s;
  if(r<47&&h<=lavaY(lv)+.06){cLava(lv,o);return 1.5+.1*t+(n2-.5)*2}
  if(n>0&&r<47.5){const qx=x/6,qz=z/6,ix=Math.floor(qx),iz=Math.floor(qz),fx=qx-ix,fz=qz-iz,ed=Math.min(fx,1-fx,fz,1-fz),hh=hash(ix,iz);
    if(ed>.1){if(hh<.45)mix3(o,o,cCel,n*.92);else if(hh<.8)mix3(o,o,cJade,n*.92);if(ed>.27&&hash(ix+9,iz)<.2)mix3(o,o,cSeal,n)}}
  const sul=sst(.55,.7,n1+ (n2-.5)*.3)*(1-Math.abs(lv+2)/6);if(sul>0)mix3(o,o,cSul,clamp(sul,0,1)*.8);
  /* fissures de lave : minces à -7, larges rivières à +7 */
  const wd=lerp(.035,.012,n)+t*.11,cr=sst(wd,wd*.4,n3);
  if(cr>0&&r<64){cLava(lv,tc2);mix3(o,o,tc2,cr);return cr*(1.2+3*t)*(1-.75*n)}
  if(t>0){const c2=sst(.035,.012,Math.abs(n3-.42));if(c2>0){mix3(o,o,cCel,c2*t);return c2*t*.35}}
  return 0};
const walls=inst(merge([[box(6,4.4,6,0,2.2,0)],[box(4.4,3.6,4.4,0,7.2,0)],[box(3,3,3,0,11.6,0)]]),M(0xffffff,{vertexColors:true})),
  roofs=inst(merge([[new THREE.ConeGeometry(6.4,1.6,4).rotateY(PI/4).translate(0,5.2,0)],[new THREE.ConeGeometry(4.8,1.5,4).rotateY(PI/4).translate(0,9.7,0)],[new THREE.ConeGeometry(3.6,2.6,4).rotateY(PI/4).translate(0,14.4,0)]]),M(0xffffff,{roughness:.5})),
  tabs=inst(merge([[box(2.4,5.4,.6,0,2.7,0),0x9aa89a],[box(2.6,.7,.7,0,4.6,0),0xc8321e]]),M(0xffffff,{vertexColors:true})),
  dom=inst(new THREE.BoxGeometry(1,2.2,.32),M(0xe8dfc8,{roughness:.55})),
  aw=inst(merge([[box(5,.3,3.6,0,3.2,0,0,.12),0xa8281a],[cyl(.12,.12,3.2,5,-2.2,1.6,-1.5),0x3a2a22],[cyl(.12,.12,3.2,5,2.2,1.6,-1.5),0x3a2a22],[cyl(.12,.12,3.4,5,-2.2,1.7,1.5),0x3a2a22],[cyl(.12,.12,3.4,5,2.2,1.7,1.5),0x3a2a22],[cyl(.7,.5,.8,6,0,.4,0),0x2a2222]]),M(0xffffff,{vertexColors:true})),
  cang=inst(merge([[box(.4,3.6,.4,-1.4,1.8,0)],[box(.4,3.6,.4,1.4,1.8,0)],[box(3.2,.4,.4,0,3.6,0)],[box(3.2,.4,.4,0,1.6,0)]]),M(0x8a7460));
const cTuf=ramp('#5a3a38','#6a5a4a','#8a7868','#7a6a5c','#6a5a50'),cRoofD=ramp('#a8281a','#8a2a1c','#5a4a40','#4a3c36','#3a2e2a');
const FN=1000,fv=new Float32Array(FN*4);
Z.build=()=>{const gh=(u,v,lv)=>Z.gh(u,v,lv===undefined?0:lv);
  for(let i=0;i<5;i++){const a=i*TAU/5+.3,u=Math.cos(a)*48,v=Math.sin(a)*48,p=Z.w(u,v),y=gh(u,v)-1;walls.add(p[0],y,p[1],1,1,1,rnd()*6,0,0,{t:rr(-1,1)});roofs.add(p[0],y,p[1],1,1,1,walls.a[i].ry,0,0,{t:walls.a[i].e.t});sCyl(Z,p[0],p[1],3.4,-9,y+4.4)}
  for(let i=0;i<9;i++){const r=39.2-i*3.9,a=i*2.1+.5,u=Math.cos(a)*r,v=Math.sin(a)*r,p=Z.w(u,v);tabs.add(p[0],0,p[1],1,1,1,-a-Z.ax+PI/2,0,0,{u,v})}
  for(let i=0;i<5;i++){const a=i*TAU/5+1,u=Math.cos(a)*56,v=Math.sin(a)*56,p=Z.w(u,v);aw.add(p[0],gh(u,v)-.2,p[1],1,1,1,rnd()*6)}
  for(let i=0;i<7;i++){const u=-64+i*2.6,v=Math.sin(i*1.3)*3,p=Z.w(u,v);cang.add(p[0],gh(u,v)-.3,p[1],1,1,1,-Z.ax+PI/2+rr(-.5,.5),0,rr(-.2,.2))}
  /* Tesselés : trois dispositions des mêmes 240 dominos d'os */
  const yA=gh(-47,0,7)+.3,yB=gh(47,0,7)+.3;Z.bridge=s=>[-47+94*s,10*Math.sin(PI*s),lerp(yA,yB,s)+5.5*Math.sin(PI*s)];
  for(let i=0;i<240;i++){const e={};
    {const k=Math.floor(i/40),j=i%40,ca=k*TAU/6+.35,cr=22+(k%3)*7.8,a=j*TAU/40;e.n=[Math.cos(ca)*cr+Math.cos(a)*4.6,Math.sin(ca)*cr+Math.sin(a)*4.6,0,-a,0]}
    {const k=i%8,ca=k*TAU/8+.9,cr=54;e.z=[Math.cos(ca)*cr+rr(-3,3),Math.sin(ca)*cr+rr(-3,3),PI/2,rnd()*6,rr(0,.8)]}
    if(i<120){const s=(i+.5)/120,b=Z.bridge(s),b2=Z.bridge(s+.01);e.p=[b[0],b[1],PI/2,-Math.atan2(b2[1]-b[1],b2[0]-b[0])+PI/2,0];e.by=b[2]}
    else{const s=(i-120)/120,r=58-46*s,a=2.6+s*TAU*1.4+Math.sin(s*30)*.12;e.p=[Math.cos(a)*r,Math.sin(a)*r,0,-a,0];e.s=s}
    dom.add(0,0,0,1,1,1,0,0,0,e)}
  Z.bs=[];for(let i=0;i<32;i++){const s=(i+.5)/32,b=Z.bridge(s),b2=Z.bridge(s+.01),p=Z.w(b[0],b[1]);Z.bs.push(sBox(Z,p[0],p[1],1.75,1.25,Math.atan2(b2[1]-b[1],b2[0]-b[0])+Z.ax,b[2]-.5,b[2]+.16))}
  for(const o of[walls,roofs,tabs,dom,aw,cang])o.make();
  Z.fount=points(FN,3.4);Z.smoke=points(70,46,{blending:THREE.NormalBlending,opacity:.2});Z.sseed=[];for(let i=0;i<70;i++)Z.sseed.push([rnd(),rnd()*TAU,rnd()]);
  Z.lant=points(14,2.6);
  Z.light=new THREE.PointLight(0xff6a20,1,190,1.6);scene.add(Z.light);
  secret(Z,()=>{const p=Z.w(0,0);return[p[0],Math.max(Z.gh(0,0),-32)+1.3,p[1]]},'Le sceau de jade céladon','Au fond du neuvième étage, sur son coussin de basalte. Il ne se lit qu\'imprimé. Sous la lave, il est hors d\'atteinte.',lv=>lv<=1);
  secret(Z,()=>{const b=Z.bridge(.5),p=Z.w(b[0],b[1]);return[p[0],b[2]+1.6,p[1]]},'L\'Édit que personne n\'a gravé','Au milieu de la passerelle de dominos, au-dessus de la fontaine. Les Tesselés ne la tendent que lorsque le puits est libre.',lv=>lv>=4);
  {const ca=3*TAU/6+.35,cr=22,u=Math.cos(ca)*cr,v=Math.sin(ca)*cr;secret(Z,()=>{const p=Z.w(u,v);return[p[0],Z.gh(u,v)+1.4,p[1]]},'Une main tamponnée','Au centre d\'un enclos de Tesselés. Ils ne font cercle que sous la tyrannie, et ils se referment sur ce qu\'ils gardent.',lv=>lv<=-4)}
};
Z.update=lv=>{const n=wneg(lv),p=wpos(lv);
  walls.set(null,(o,i,c)=>cTuf(lv,c));for(const q of[walls,roofs])q.a.forEach(o=>{o.rz=o.e.t*p*.22;o.dy=-p*1.6});walls.set(null,(o,i,c)=>cTuf(lv,c));roofs.set(null,(o,i,c)=>cRoofD(lv,c));
  tabs.a.forEach(o=>{o.y=Z.gh(o.e.u,o.e.v,lv)-.1+p*.5;o.rx=-sst(.5,3.5,lv)*PI/2*.96});tabs.set(()=>[1.5,1.5+n*.6,1.5]);
  aw.set(()=>sst(-.5,-2.5,lv)*sst(-7.5,-5,lv)*.6+sst(-.5,-2.5,lv)*.4);cang.set(()=>sst(1.5,4,lv));
  dom.a.forEach(o=>{const e=o.e,a=lv<0?e.n:e.p,k=lv<0?n:sst(0,.75,p),u=lerp(e.z[0],a[0],k),v=lerp(e.z[1],a[1],k),w=Z.w(u,v);o.x=w[0];o.z=w[1];
    o.rx=lerp(e.z[2],a[2],k);o.ry=lerp(e.z[3],a[3],k)-Z.ax;o.rz=lerp(e.z[4],0,k);const g=Z.gh(u,v,lv)+lerp(.2,1.1,1-Math.abs(o.rx)/(PI/2));o.y=(lv>0&&e.by!==undefined)?lerp(g,e.by,k):g});
  dom.set();for(const s of Z.bs)s.on=lv>=3.6;
  Z.fk=lv>=0?.12+.88*sst(1.5,7,lv):.12*sst(-5,0,lv);Z.light.intensity=.25+(2.2-1.3*wpos(lv))*Z.fk+(lv>=0?.8-.4*wpos(lv):.8*(1-n));const c=Z.w(0,0);Z.light.position.set(c[0],lavaY(lv)+10+p*22,c[1]);
  cSul_(lv)};
const sm=ramp('#1a1216','#b8a838','#5a4a44','#e8e4dc','#e6d040'),sI=nramp(.5,.9,.5,.7,1);let smC=[0,0,0];function cSul_(lv){sm(lv,smC);Z.smoke.material.opacity=.12+.14*sI(lv);Z.sH=nramp(26,14,30,44,70)(lv)}
Z.tick=(t,dt)=>{const F=Z.fount,lv=Z.lv,c=Z.w(0,0),ly=lavaY(lv),k=Z.fk,P=F.P,C=F.C,fk=fogK(c[0],10,c[1]);
  for(let i=0;i<FN;i++){let life=fv[i*4+3];if(life<=0){if(rnd()<k*dt*3.2){const a=rnd()*TAU,sp=rr(2,9),jet=i%3;P[i*3]=c[0]+Math.cos(jet*2.1)*4*k;P[i*3+1]=ly+.5;P[i*3+2]=c[1]+Math.sin(jet*2.1)*4*k;
        fv[i*4]=Math.cos(a)*sp;fv[i*4+1]=rr(16,26)+34*k*rr(.6,1);fv[i*4+2]=Math.sin(a)*sp;fv[i*4+3]=1}else{P[i*3+1]=-999;continue}}
    fv[i*4+1]-=26*dt;P[i*3]+=fv[i*4]*dt;P[i*3+1]+=fv[i*4+1]*dt;P[i*3+2]+=fv[i*4+2]*dt;if(P[i*3+1]<ly){fv[i*4+3]=0;P[i*3+1]=-999}
    const hot=clamp(fv[i*4+1]/40+.6,.25,1.3)*fk;C[i*3]=5*hot;C[i*3+1]=1.1*hot*hot;C[i*3+2]=.15*hot}
  F.up();
  const S=Z.smoke;for(let i=0;i<70;i++){const s=Z.sseed[i],ph=(t*.035*(1+s[2])+s[0])%1,rad=6+ph*30*(.4+s[2]);S.P[i*3]=c[0]+Math.cos(s[1]+ph*2)*rad;S.P[i*3+1]=ly+6+ph*Z.sH;S.P[i*3+2]=c[1]+Math.sin(s[1]+ph*2)*rad;
    const f=Math.sin(ph*PI);S.C[i*3]=smC[0]*f;S.C[i*3+1]=smC[1]*f;S.C[i*3+2]=smC[2]*f}S.up();
  const n=wneg(lv),Lm=Z.lant;Lm.visible=n>.1;if(n>.1){for(let i=0;i<14;i++){const a=i*2.4+t*.08*(i%2?1:-1),r=40-(i%9)*3.9+1.9,p=Z.w(Math.cos(a)*r,Math.sin(a)*r),b=n*(1.3+.3*Math.sin(t*5+i))*fk;
      Lm.P[i*3]=p[0];Lm.P[i*3+1]=groundZ(Z,p[0],p[1])+2.2;Lm.P[i*3+2]=p[1];Lm.C[i*3]=2.6*b;Lm.C[i*3+1]=1.7*b;Lm.C[i*3+2]=.6*b}Lm.up()}
  if(lv>2.5){const pw=wpos(lv);dom.a.forEach((o,i)=>{if(o.e.s===undefined)return;const w=Math.sin(t*1.6-o.e.s*26);o.rx=Math.max(0,w)*1.1*pw;put(dom.m,i,o.x,o.y,o.z,1,1,1,o.ry,o.rx,0)});dom.m.instanceMatrix.needsUpdate=true}};
})();
