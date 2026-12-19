/* Livre dont vous êtes le héros (13 déc. 2026) : moteur de lecture.
   Ouvert depuis le lutrin (action « Lire le livre » sur votre première Citadelle) : livre.html?z=CIT&i=<tuile>&monde=<id>&niv=<niveau>.
   v2 (13 déc.) : chaque chapitre est un réseau de scènes ; seule la fin d'un chapitre fait monter (+1, Mémoire) ou descendre
   (−1, Oubli) la Citadelle, et le niveau est alors écrit tout de suite dans la partie du lutrin (« on monte le niveau d'une zone en y allant, le lutrin affiche le résultat »). On peut fermer le livre à tout moment
   (la lecture reprend où on l'a laissée) et recommencer depuis le début (la Citadelle repart de 0).
   Un piège arrête la lecture : on perd tout, la Citadelle retombe à 0 (règle du projet : « Quand on meurt on perd tout et on recommence »).
   Toucher (Pixel), souris, clavier (flèches, Entrée, Échap, 1 à 3) et manette Xbox (croix ou stick, A, B). */
(function(){
'use strict';
const L=window.LIVRE_FALARDEAU;
// Numéros de lecture uniquement. Les sauvegardes restent indexées par chapitre et identifiant.
let numero=0;
for(const ch of L.chapitres){
  ch.scenes[ch.debut].numero=++numero;
  for(const [id,scene] of Object.entries(ch.scenes))if(id!==ch.debut)scene.numero=++numero;
}
const Q=new URLSearchParams(location.search);
const TUILE=Q.has('i')?+Q.get('i'):-1,MONDE=Q.get('monde')||'',NIV0=+(Q.get('niv')||0);
const CLE='livre-'+L.id,MORT_ZERO=true,MAX=7;
const COUL={Glace:'#8fd0f5',Feu:'#e0643a'};
const lire=k=>{try{return localStorage.getItem(k)}catch(e){return null}};
const ecrire=(k,v)=>{try{localStorage.setItem(k,v)}catch(e){}};
const $=s=>document.querySelector(s);
const page=$('#page'),jauge=$('#jauge');
let st=null;   // {ch, sc (scène), niv, f (marques), etat:'scene'|'finch'|'fin'|'mort'}
let son=lire('lutrin-son')!=='0',ecran='garde';

function charger(){try{const s=JSON.parse(lire(CLE)||'null');if(s&&s.v===4&&typeof s.ch==='number'&&L.chapitres[s.ch]&&L.chapitres[s.ch].scenes[s.sc]&&(!L.feuille||s.f.end))return s}catch(e){}return null}
function sauver(){ecrire(CLE,JSON.stringify(st))}
function neuf(){const f=JSON.parse(JSON.stringify(L.depart||{}));
  /* 14 déc. (v4, « style la série Sorcellerie ») : la feuille d'aventure se tire aux dés, comme dans les vieux livres-jeux */
  if(L.feuille){f.hab=de()+6;f.end=f.endMax=de()+de()+12;f.cha=f.chaMax=de()+6;f.sac=Object.assign({},L.feuille.sac||{})}
  return{v:4,ch:0,sc:L.chapitres[0].debut,niv:0,f,etat:'scene'}}
const de=()=>1+Math.floor(Math.random()*6);
const NOMS={hab:'Habileté',end:'Endurance',cha:'Chance'};
/* la feuille d'aventure, en une ligne sous le titre de chaque page */
let endVu=null;/* v6 : l'Endurance vue à la dernière page, pour faire saigner le chiffre quand elle baisse */
function feuille(){if(!L.feuille||!st||!st.f.end){endVu=null;return''}const f=st.f,chute=endVu!==null&&f.end<endVu,sac=Object.entries(f.sac||{}).filter(([,n])=>n>0).map(([k,n])=>(L.objets[k]?L.objets[k].nom:k)+(n>1?' ×'+n:'')).join(', ');
  endVu=f.end;
  return `<p class="feuille">${f.metier?`<span>${f.metier}</span>`:''}<span>Habileté <b>${f.hab}</b></span><span class="${f.end<=4?'bas':''}${chute?' sang':''}">Endurance <b>${f.end}</b>/${f.endMax}</span><span>Chance <b>${f.cha}</b></span>${sac?`<span class="sac">Sac : ${sac}</span>`:''}</p>${envies()}`}
/* v7 (15 déc. 2026, « je veux sentir nos envies ») : dans les chapitres marqués envies, deux petites jauges de braises, la sienne et la vôtre.
   Une braise qui vient de s'allumer rougeoie un instant. Que l'Omnimessie détourne ses optiques.
   La sauvegarde passe en v:3 : un chapitre de plus au début, les vieilles lectures ne tomberaient plus sur la bonne page. */
let envVu={};
function envies(){const C=L.chapitres[st.ch];if(!C||!C.envies){envVu={};return''}
  const ligne=(k,nom)=>{const n=Math.max(0,Math.min(5,st.f[k]||0)),av=envVu[k];envVu[k]=n;let h='';for(let i=1;i<=5;i++)h+=`<i class="${i<=n?'on':''}${av!=null&&i>av&&i<=n?' neuve':''}"></i>`;return `<span>${nom} <em aria-label="${n} sur 5">${h}</em></span>`};
  return `<p class="envies">${ligne('envA','Son envie')}${ligne('envV','La vôtre')}</p>`}
/* les objets qui soignent, utilisables à tout moment hors combat */
function soins(){if(!L.objets||!st.f.sac||st.f.end>=st.f.endMax)return'';
  return Object.entries(st.f.sac).filter(([k,n])=>n>0&&L.objets[k]&&L.objets[k].soin).map(([k])=>`<button class="b discret" data-o="${k}">${L.objets[k].verbe||'Utiliser'} : ${L.objets[k].nom} (+${L.objets[k].soin} Endurance)</button>`).join('')}
function utiliser(k){const o=L.objets[k];if(!o||!(st.f.sac[k]>0))return;st.f.sac[k]--;st.f.end=Math.min(st.f.endMax,st.f.end+o.soin);st.de=`${o.nom} : +${o.soin} Endurance.`;bruit('plus');sauver();scene()}

/* le niveau va tout de suite au lutrin */
function versLutrin(niv){
  if(TUILE<0)return;
  try{const P=JSON.parse(lire('lutrin-partie')||'null');
    if(P&&Array.isArray(P.niv)&&TUILE<P.niv.length&&(!MONDE||P.monde===MONDE)){P.niv[TUILE]=niv;ecrire('lutrin-partie',JSON.stringify(P))}}catch(e){}
  ecrire('mz-livre-retour',JSON.stringify({i:TUILE,monde:MONDE,avant:NIV0,niv}))}

/* ---------- la jauge : quinze alvéoles de l'Oubli (−7) à la Mémoire (+7) ---------- */
function dessinerJauge(n,eclat){
  let h=`<span class="pole moins" style="--c:${COUL[L.factions.moins]}">${L.poles.moins}</span><span class="alv">`;
  for(let k=-MAX;k<=MAX;k++){const plein=n>0?(k>0&&k<=n):n<0?(k<0&&k>=n):false,c=k>0?COUL[L.factions.plus]:k<0?COUL[L.factions.moins]:'#e8c26a';
    h+=`<i class="${plein?'plein':''}${k===0?' zero':''}${k===n?' ici':''}" style="--c:${c}"></i>`}
  h+=`</span><span class="pole plus" style="--c:${COUL[L.factions.plus]}">${L.poles.plus}</span><b class="nv" style="--c:${n>0?COUL.Glace:n<0?COUL.Feu:'#e8c26a'}">${n>0?'+'+n:n<0?'−'+(-n):'0'}</b>`;
  jauge.innerHTML=h;
  if(eclat){jauge.classList.remove('eclat','plus','moins','mort');void jauge.offsetWidth;jauge.classList.add('eclat',eclat)}}

const txt=x=>typeof x==='function'?x(st):x;
const paras=a=>a.map(txt).filter(Boolean).map(x=>`<p>${x}</p>`).join('');
const imgDe=x=>x&&L.img&&L.img[x]?L.img[x]:x;
const marquer=f=>{if(!f)return;if(typeof f==='function')f(st);else Object.assign(st.f,f)};
const special=C=>C.prologue||C.interlude,NB=L.chapitres.filter(C=>!special(C)).length,numCh=ch=>L.chapitres.slice(0,ch+1).filter(C=>!special(C)).length,
  nomCh=ch=>{const C=L.chapitres[ch];return C.nom?C.nom:C.prologue?'Prologue':C.interlude?'Interlude':'Chapitre '+numCh(ch)};
const choixDe=S=>(S.choix||[]).map((c,k)=>({c,k})).filter(o=>!o.c.si||o.c.si(st));

/* ---------- les pages ---------- */
function montrer(html,img,legende){
  page.classList.remove('tourne','sombre','lampe');void page.offsetWidth;page.classList.add('tourne');
  page.innerHTML=(img?`<figure class="image"><img src="${img}" alt="">${legende?`<figcaption>${legende}</figcaption>`:''}</figure>`:'')+`<div class="texte">${html}</div>`;
  page.scrollTop=0;bruit('page');ambiance();
  const b=page.querySelectorAll('button');b.forEach(x=>x.addEventListener('click',()=>audio()));
  focus(b[0]||null)}

function garde(){
  const s=charger(),encours=s&&s.etat!=='fin'&&s.etat!=='mort';
  dessinerJauge(s&&encours?s.niv:NIV0);
  /* v9 (16 déc. 2026) : un livre pour adultes demande d'abord l'âge du lecteur. Que l'Omnimessie garde la porte. */
  if(L.adulte&&lire('livre-18')!=='1'){
    ecran='garde';montrer(`<div class="portrait-heros" aria-hidden="true"></div><h1>${L.titre}<small>${L.sousTitre}</small></h1><p class="genre">Un livre dont vous êtes le héros</p>
      <p class="majeur">Réservé aux adultes. Ce livre contient des scènes de sexe entre adultes, des morts et un monde dur.</p>
      <div class="choix"><button class="b principal" data-a="majeur"><span class="tch">A</span>J'ai 18 ans ou plus</button>
      <button class="b discret" data-a="fermer"><span class="tch">B</span>Retour au lutrin</button></div>`,L.couverture);
    page.querySelector('[data-a="majeur"]').onclick=()=>{ecrire('livre-18','1');garde()};
    page.querySelector('[data-a="fermer"]').onclick=fermer;return}
  ecran='garde';montrer(`<div class="portrait-heros" aria-hidden="true"></div><h1>${L.titre}<small>${L.sousTitre}</small></h1><p class="genre">Un livre dont vous êtes le héros</p>${paras(L.garde)}
    ${!encours&&NIV0?`<p class="note">Au début du livre, la Citadelle repart de 0 (elle est à ${NIV0>0?'+':'−'}${Math.abs(NIV0)}).</p>`:''}
    <div class="choix">${encours?`<button class="b principal" data-a="reprendre"><span class="tch">A</span>Reprendre : ${nomCh(Math.min(L.chapitres.length-1,s.ch+(s.etat==='finch'?1:0)))}</button>`:''}
    <button class="b${encours?'':' principal'}" data-a="commencer">${encours?'Recommencer depuis le début (la Citadelle repart de 0)':'<span class="tch">A</span>Ouvrir le livre'}</button>
    <button class="b discret" data-a="fermer"><span class="tch">B</span>Retour au lutrin</button></div>`,L.couverture);
  page.querySelectorAll('[data-a]').forEach(b=>b.onclick=()=>{const a=b.dataset.a;
    if(a==='reprendre'){st=s;suite()}else if(a==='commencer'){recommencer()}else fermer()})}

function recommencer(){st=neuf();sauver();versLutrin(0);if(L.intro)intro();else scene()}
/* 14 déc. : l'introduction écrite par l'utilisateur ouvre le livre, avant le chapitre 1, avec la cloche lugubre de la montagne */
function intro(){const I=L.intro;dessinerJauge(st.niv);ecran='intro';
  montrer(`<p class="num">${I.auteur||'Introduction'}</p><div class="intro">${paras(I.texte)}</div>
    <div class="choix"><button class="b principal" data-a="ch1"><span class="tch">A</span>${nomCh(0)} · ${L.chapitres[0].titre}</button></div>`,I.img);
  bruit('cloche');page.querySelector('[data-a="ch1"]').onclick=()=>scene()}
function suite(){if(st.etat==='fin')fin();else if(st.etat==='mort')mort();else scene()}

/* aller à une scène : les marques, la mort et la fin de chapitre s'appliquent une seule fois, au passage */
function aller(id){
  const C=L.chapitres[st.ch],S=C.scenes[id];if(!S){console.error('scène inconnue',id);return}
  st.sc=id;marquer(S.f);st.mortTxt=null;
  if(L.feuille&&st.f.end<=0&&!S.mort){epuise();return}
  if(S.combat){st.cb={e:S.combat.end,log:[]}}
  if(S.mort){st.etat='mort';if(MORT_ZERO){st.niv=0;versLutrin(0)}sauver();mort();return}
  if(S.fin){const d=S.fin==='+'?1:S.fin==='-'?-1:0;st.niv=Math.max(-MAX,Math.min(MAX,st.niv+d));st.etat='finch';sauver();versLutrin(st.niv);scene(true);return}
  st.etat='scene';sauver();scene()}

/* mourir d'épuisement : l'Endurance tombe à 0 (un sort trop cher, une blessure, un combat perdu) */
function epuise(txt){st.etat='mort';st.mortTxt=txt||`Votre Endurance tombe à zéro. Vous vous couchez dans la neige, juste un moment, et vous ne vous relevez pas.`;if(MORT_ZERO){st.niv=0;versLutrin(0)}sauver();mort()}
/* un assaut : 2 dés + Habileté de chaque côté ; le perdant perd 2 points d'Endurance (style des vieux livres-jeux) */
function assaut(zap){const S=L.chapitres[st.ch].scenes[st.sc],E=S.combat,cb=st.cb;if(!cb)return;
  if(zap){st.f.end-=2;cb.e-=4;cb.log.unshift(`ZAP ! L'éclair frappe : ${E.nom} perd 4. Il vous en coûte 2 d'Endurance.`);bruit('zap')}
  else{const a=de()+de()+st.f.hab,b=de()+de()+E.hab;
    if(a>b){cb.e-=2;cb.log.unshift(`Vous ${a}, ${E.nom} ${b} : vous touchez.`);bruit('coup')}
    else if(b>a){st.f.end-=2;cb.log.unshift(`Vous ${a}, ${E.nom} ${b} : vous êtes touché, −2 Endurance.`);bruit('aie')}
    else cb.log.unshift(`Vous ${a}, ${E.nom} ${b} : les coups se croisent.`)}
  if(st.f.end<=0){epuise(E.mort||`${E.nom} a eu raison de vous.`);return}
  if(cb.e<=0){st.de=`${E.nom} est vaincu.`;st.cb=null;aller(E.gagne);return}
  sauver();scene()}
function fuir(){const S=L.chapitres[st.ch].scenes[st.sc],E=S.combat;st.f.end-=2;st.cb=null;st.de=`Vous fuyez. Un dernier coup dans le dos : −2 Endurance.`;aller(E.fuite)}
function scene(neuve){ecran='scene';
  const C=L.chapitres[st.ch],S=C.scenes[st.sc],img=imgDe(S.img)||C.img,leg=S.img?((L.legendes&&L.legendes[S.img])||''):C.legende;
  const tete=`<p class="num">${special(C)?nomCh(st.ch):`Chapitre ${numCh(st.ch)} sur ${NB}`} · § ${S.numero}</p>${feuille()}${st.de?`<p class="de">🎲 ${st.de}</p>`:''}${st.sc===C.debut?`<h2>${C.titre}</h2>`:''}`;st.de=null;
  if(st.etat==='finch'){
    if(S.fin==='suite'){dessinerJauge(st.niv);
      montrer(`<p class="num">${nomCh(st.ch)} · ${C.titre}</p>${paras(S.texte)}
        <div class="choix"><button class="b principal" data-a="suite"><span class="tch">A</span>${nomCh(st.ch+1)} · ${L.chapitres[st.ch+1].titre}</button>
        <button class="b discret" data-a="fermer"><span class="tch">B</span>Fermer le livre</button></div>`,img,leg);
      page.querySelector('[data-a="suite"]').onclick=suivant;
      page.querySelector('[data-a="fermer"]').onclick=fermer;return}
    const plus=S.fin==='+',pole=plus?L.poles.plus:L.poles.moins,fac=plus?L.factions.plus:L.factions.moins,dern=st.ch>=L.chapitres.length-1;
    dessinerJauge(st.niv,neuve?(plus?'plus':'moins'):null);
    montrer(`<p class="num">${nomCh(st.ch)} · ${C.titre}</p>${paras(S.texte)}
      <p class="fin-ch">Fin du chapitre</p>
      <p class="gain" style="--c:${COUL[fac]}">${plus?'▲':'▼'} Vers la ${pole} · ${L.titre} ${st.niv>0?'+':st.niv<0?'−':''}${Math.abs(st.niv)}</p>
      <div class="choix"><button class="b principal" data-a="suite"><span class="tch">A</span>${dern?'Tourner la dernière page':'Chapitre suivant'}</button>
      <button class="b discret" data-a="fermer"><span class="tch">B</span>Fermer le livre</button></div>`,img,leg);
    if(neuve)bruit(plus?'plus':'moins');
    page.querySelector('[data-a="suite"]').onclick=suivant;
    page.querySelector('[data-a="fermer"]').onclick=fermer;return}
  dessinerJauge(st.niv);
  if(S.combat){const E=S.combat,cb=st.cb||(st.cb={e:E.end,log:[]});
    montrer(`${tete}${paras(S.texte)}
      <div class="combat"><p class="ennemi"><b>${E.nom}</b> · Habileté ${E.hab} · Endurance <b>${Math.max(0,cb.e)}</b>/${E.end}</p>${cb.log.slice(0,3).map((x,k)=>`<p class="assaut${k?' vieux':''}">${x}</p>`).join('')}</div>
      <div class="choix"><button class="b choix-b" data-c="frapper"><span class="n">1</span><span>Frapper</span></button>
      ${E.zap!==false?`<button class="b choix-b" data-c="zap"><span class="n">2</span><span>Lancer ZAP (−2 Endurance, 4 de dégâts)</span></button>`:''}
      ${E.fuite?`<button class="b choix-b" data-c="fuir"><span class="n">${E.zap!==false?3:2}</span><span>${E.fuirTxt||'Fuir'} (−2 Endurance)</span></button>`:''}</div>`,img,leg);
    page.querySelectorAll('[data-c]').forEach(b=>b.onclick=()=>{const c=b.dataset.c;if(c==='fuir')fuir();else assaut(c==='zap')});return}
  const O=choixDe(S);
  const lab=c=>c.t+(!c.test&&C.scenes[c.va]?` <small>→ § ${C.scenes[c.va].numero}</small>`:'')+(c.cout?` <small>(−${c.cout} Endurance)</small>`:'')+(c.test?` <small>(testez votre ${NOMS[c.test]})</small>`:'');
  montrer(`${tete}${paras(S.texte)}
    <div class="choix">${O.map((o,n)=>`<button class="b choix-b" data-k="${o.k}"><span class="n">${n+1}</span><span>${lab(o.c)}</span></button>`).join('')}${soins()}</div>`,img,leg);
  if(S.lampe)page.classList.add('lampe'); /* v9 : la lampe baisse sur les scènes de nuit */
  page.querySelectorAll('[data-k]').forEach(b=>b.onclick=()=>choisir(+b.dataset.k));
  page.querySelectorAll('[data-o]').forEach(b=>b.onclick=()=>utiliser(b.dataset.o))}

/* passer au chapitre suivant (ou à la fin du livre) après une fin de chapitre */
function suivant(){if(st.etat!=='finch')return;if(st.ch>=L.chapitres.length-1){st.etat='fin';sauver();fin();return}
  st.ch++;st.sc=L.chapitres[st.ch].debut;st.etat='scene';
  /* une nuit de repos entre deux chapitres rend un peu d'Endurance (passe 4, le maître de jeu) */
  if(L.feuille&&L.feuille.repos&&st.f.end<st.f.endMax&&!special(L.chapitres[st.ch-1])){const g=Math.min(L.feuille.repos,st.f.endMax-st.f.end);st.f.end+=g;st.de=`Une nuit de repos : +${g} Endurance.`}
  sauver();scene()}
function choisir(k){
  if(st.etat!=='scene')return;const S=L.chapitres[st.ch].scenes[st.sc],c=S.choix&&S.choix[k];if(!c||(c.si&&!c.si(st)))return;
  marquer(c.f);st.dernier=c.t;
  if(c.cout&&L.feuille){st.f.end-=c.cout;if(st.f.end<=0){epuise(`Ce sort vous coûte vos dernières forces.`);return}}
  if(c.test&&L.feuille){const t=de()+de(),v=st.f[c.test],ok=t<=v;
    st.de=`${t} contre ${NOMS[c.test]} ${v} : ${ok?'réussi':'raté'}.`+(c.test==='cha'?' Votre Chance baisse de 1.':'');if(c.test==='cha')st.f.cha=Math.max(0,st.f.cha-1);
    bruit(ok?'plus':'aie');aller(ok?c.va:c.rate);return}
  aller(c.va)}

function fin(){
  const F=L.fins.find(f=>st.niv>=f.min)||L.fins[L.fins.length-1];dessinerJauge(st.niv);ecran='fin';
  montrer(`<p class="num">Fin du livre</p><h2>${F.titre}</h2>${paras(F.t)}
    ${L.epilogue&&L.epilogue(st)?`<p class="epilogue">${L.epilogue(st)}</p>`:''}<p class="gain" style="--c:${st.niv>0?COUL.Glace:COUL.Feu}">${L.titre} finit au niveau ${st.niv>0?'+':'−'}${Math.abs(st.niv)} : ${st.niv>0?L.poles.plus:L.poles.moins}. Le lutrin l'affiche.</p>
    <div class="choix"><button class="b principal" data-a="fermer"><span class="tch">A</span>Retour au lutrin</button>
    <button class="b" data-a="relire">Relire depuis le début (la Citadelle repart de 0)</button></div>`,F.img);
  bruit('fin');
  page.querySelector('[data-a="fermer"]').onclick=fermer;
  page.querySelector('[data-a="relire"]').onclick=recommencer}

function mort(){
  const C=L.chapitres[st.ch],S=C.scenes[st.sc];dessinerJauge(st.niv,'mort');ecran='mort';
  montrer(`<p class="num">${nomCh(st.ch)} · ${C.titre} · § ${S.numero}</p>${st.dernier?`<p class="rappel">${st.dernier}</p>`:''}${st.mortTxt?`<p>${st.mortTxt}</p>`:paras(S.texte)}
    <h2 class="mort-t">${st.mortTxt?'Vous êtes mort':(S.titreMort||'Vous êtes mort')}</h2><p class="note">On perd tout : ${L.titre} retombe au niveau 0.</p>
    <div class="choix"><button class="b principal" data-a="relire"><span class="tch">A</span>Recommencer le livre</button>
    <button class="b discret" data-a="fermer"><span class="tch">B</span>Retour au lutrin</button></div>`,L.mort);
  page.classList.add('sombre');bruit('mort');
  page.querySelector('[data-a="relire"]').onclick=recommencer;
  page.querySelector('[data-a="fermer"]').onclick=fermer}

function fermer(){bruit('page');document.body.classList.add('part');setTimeout(()=>{location.href='lutrin.html'},350)}

/* ---------- focus clavier et manette ---------- */
let foc=null;
function focus(b){if(foc)foc.classList.remove('focus');foc=b;if(b&&document.body.classList.contains('manette')){b.classList.add('focus');b.scrollIntoView({block:'nearest',behavior:'smooth'})}}
function bouger(d){const L_=[...page.querySelectorAll('button')];if(!L_.length)return;let k=L_.indexOf(foc);k=k<0?0:(k+d+L_.length)%L_.length;document.body.classList.add('manette');focus(L_[k]);bruit('tic')}
function valider(){audio();if(foc)foc.click()}
function retour(){const b=page.querySelector('[data-a="fermer"]');if(b)b.click();else fermer()}
addEventListener('keydown',e=>{const k=e.key;
  if(k==='ArrowDown'||k==='ArrowRight')bouger(1);else if(k==='ArrowUp'||k==='ArrowLeft')bouger(-1);
  else if(k==='Enter'||k===' '){document.body.classList.add('manette');valider()}else if(k==='Escape'||k==='Backspace')retour();
  else if(/^[1-9]$/.test(k)){const b=page.querySelectorAll('.choix-b')[+k-1];if(b){audio();b.click()}else return}else return;
  e.preventDefault()});
addEventListener('pointerdown',()=>{document.body.classList.remove('manette');if(foc)foc.classList.remove('focus')},true);
const prec={};let rep=0;
function manette(){const gp=[...(navigator.getGamepads?navigator.getGamepads():[])].find(g=>g);if(gp){
  const b=i=>gp.buttons[i]&&gp.buttons[i].pressed,ay=gp.axes[1]||0,now=performance.now();
  const dy=(b(13)?1:0)-(b(12)?1:0)||(b(15)?1:0)-(b(14)?1:0)||(Math.abs(ay)>.55?Math.sign(ay):0);
  if(dy&&now>rep){bouger(dy);rep=now+(prec.dy?160:320)}prec.dy=dy;if(!dy)rep=0;
  const appui=i=>{const p=b(i),r=p&&!prec[i];prec[i]=p;return r};
  if(appui(0)){document.body.classList.add('manette');valider()}if(appui(1))retour()}
  requestAnimationFrame(manette)}

/* ---------- sons (13 déc., la touche sonore de cette mise à jour) : la page qui tourne, une cloche de glace pour la Mémoire,
   un crépitement de braise pour l'Oubli, une note sourde pour la mort ---------- */
let AC=null;
function audio(){if(!AC){try{AC=new (window.AudioContext||window.webkitAudioContext)()}catch(e){}}if(AC&&AC.state==='suspended')AC.resume()}
function note(f,t,d,v,ty){const o=AC.createOscillator(),g=AC.createGain();o.type=ty||'sine';o.frequency.value=f;g.gain.setValueAtTime(0,t);g.gain.linearRampToValueAtTime(v,t+.01);g.gain.exponentialRampToValueAtTime(.0001,t+d);o.connect(g);g.connect(AC.destination);o.start(t);o.stop(t+d+.05)}
function souffle(t,d,v,f0,f1,q){const n=Math.floor(AC.sampleRate*d),buf=AC.createBuffer(1,n,AC.sampleRate),a=buf.getChannelData(0);
  for(let k=0;k<n;k++)a[k]=(Math.random()*2-1)*Math.pow(1-k/n,1.5);
  const s=AC.createBufferSource(),bp=AC.createBiquadFilter(),g=AC.createGain();s.buffer=buf;bp.type='bandpass';bp.Q.value=q||1.2;
  bp.frequency.setValueAtTime(f0,t);bp.frequency.exponentialRampToValueAtTime(f1,t+d);g.gain.value=v;s.connect(bp);bp.connect(g);g.connect(AC.destination);s.start(t)}
function bruit(q){if(!son||!AC)return;const t=AC.currentTime;
  if(q==='page'){souffle(t,.28,.22,900,3200,.9);souffle(t+.12,.18,.12,2400,700,1.4)}
  else if(q==='tic')note(1760,t,.06,.02,'triangle');
  else if(q==='plus'){[0,7,12,19].forEach((s,k)=>note(1047*Math.pow(2,s/12),t+k*.09,1.4,.045));note(2093,t+.36,1.8,.02)}
  else if(q==='moins'){for(let k=0;k<9;k++)souffle(t+k*.05+Math.random()*.04,.06,.25,600+Math.random()*900,300,3);note(98,t,1.1,.06,'triangle');note(147,t+.1,1,.04,'triangle')}
  else if(q==='cloche'){[[0,6],[1.9,4.5]].forEach(([d,v])=>{const t0=t+.5+d;note(98,t0,4.5,.05*v/6,'sine');note(98*2.76,t0,3,.018*v/6,'sine');note(98*5.4,t0,1.8,.01*v/6,'sine');note(97,t0,4.5,.03*v/6,'triangle')})}
  else if(q==='coup'){souffle(t,.12,.4,1800,300,2);note(165,t,.25,.06,'square')}
  else if(q==='aie'){souffle(t,.18,.35,500,120,1.5);note(110,t,.4,.07,'sawtooth')}
  else if(q==='zap'){for(let k=0;k<6;k++)note(2600-k*350,t+k*.025,.12,.03,'sawtooth');souffle(t,.25,.3,4000,800,2)}
  else if(q==='mort'){note(73,t,2.4,.08,'sawtooth');note(55,t+.2,2.6,.07,'sine')}
  else if(q==='fin'){[0,4,7,12].forEach((s,k)=>note(392*Math.pow(2,s/12),t+k*.18,2.2,.04,'triangle'))}}
/* ---------- fond sonore (14 déc., « Analyse chaque scène et crée un fond sonore approprié. Toujours en instrumental symphonique ») :
   chaque scène a son ambiance (livre/musique-livre.js), jouée par l'orchestre du jeu (src/musique.js, src/musique-sym.js).
   Quand l'ambiance change, l'air d'avant s'éteint en une demi-seconde et le suivant entre. En combat, l'orchestre grossit
   quand l'Endurance du héros est basse. Le bouton ♪ coupe tout, musique comprise. ---------- */
const MUSL=typeof LIVRE_MUSIQUE!=='undefined'&&typeof musLecture==='function'?LIVRE_MUSIQUE:null,MUS_VOL=.6;
let mus=null,musSortie=null,musFiches={};
function ambiance(){if(!MUSL)return;let k=MUSL.ecrans[ecran],lv=null;
  if(ecran==='fin'&&st){const f=MUSL.fins.find(f=>st.niv>=f.min)||MUSL.fins[MUSL.fins.length-1];k=f.amb;lv=f.lv}
  else if(ecran==='scene'&&st)k=(MUSL.scenes[st.ch]||{})[st.sc]||'ruines';
  const A=MUSL.amb[k];if(!A)return;if(lv===null)lv=A.lv;
  if(ecran==='scene'&&st.cb&&st.f.end<=6)lv=Math.max(-7,lv-2);/* le combat tourne mal : tout l'orchestre s'y met */
  const neuf=!mus||mus.k!==k;mus={k,lv,F:musFiches[k]||(musFiches[k]={id:'livre-'+k,type:A.type,mana:'Glace',culture:'',air:A.air})};
  if(neuf){const a=MUS_AIRS[A.air],e=$('#air');if(e&&a&&son){e.textContent='♪ '+a.nom;e.classList.remove('passe');void e.offsetWidth;e.classList.add('passe')}}}
function musTic(){if(!MUSL||!son||!mus||!AC||AC.state!=='running'||document.hidden)return;
  try{if(!musSortie){const c=AC.createDynamicsCompressor();musSortie=AC.createGain();musSortie.gain.value=MUS_VOL;musSortie.connect(c);c.connect(AC.destination);musBrancher(AC,musSortie,null)}
    musLecture(mus.F,mus.lv,AC.currentTime)}catch(e){console.warn('musique du livre',e);mus=null}}
function musCouper(){if(musSortie&&AC)musSortie.gain.setTargetAtTime(son?MUS_VOL:0,AC.currentTime,.12)}
setInterval(musTic,60);
$('#b-son').onclick=()=>{audio();son=!son;musCouper();ecrire('lutrin-son',son?'1':'0');$('#b-son').textContent=son?'♪':'♪̸';$('#b-son').classList.toggle('coupe',!son)};
$('#b-son').textContent=son?'♪':'♪̸';$('#b-son').classList.toggle('coupe',!son);
$('#b-fermer').onclick=()=>{audio();retour()};

document.title=L.titre+' · Les Royaumes Mosaïque';
garde();requestAnimationFrame(manette);
window.LIVRE={musique:()=>mus&&{amb:mus.k,lv:mus.lv,air:mus.F.air,joue:!!(MUS.cur&&MUS.cur.id===mus.F.id)},etat:()=>st,choisir,suivant,garde,recommencer,aller,assaut,fuir,utiliser};
})();
