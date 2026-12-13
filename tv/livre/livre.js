/* Livre dont vous êtes le héros (13 déc. 2026) : moteur de lecture.
   Ouvert depuis le lutrin (action « Lire le livre » sur votre première Citadelle) : livre.html?z=CIT&i=<tuile>&monde=<id>&niv=<niveau>.
   Chaque chapitre réussi fait monter (+1, Mémoire) ou descendre (−1, Oubli) la Citadelle, et le niveau est écrit tout de suite dans la
   partie du lutrin (« on monte le niveau d'une zone en y allant, le lutrin affiche le résultat »). On peut fermer le livre à tout moment
   (la lecture reprend où on l'a laissée) et recommencer depuis le début (la Citadelle repart de 0).
   Un piège arrête la lecture : on perd tout, la Citadelle retombe à 0 (règle du projet : « Quand on meurt on perd tout et on recommence »).
   Toucher (Pixel), souris, clavier (flèches, Entrée, Échap, 1 à 3) et manette Xbox (croix ou stick, A, B). */
(function(){
'use strict';
const L=window.LIVRE_BERESTOGRAD;
const Q=new URLSearchParams(location.search);
const TUILE=Q.has('i')?+Q.get('i'):-1,MONDE=Q.get('monde')||'',NIV0=+(Q.get('niv')||0);
const CLE='livre-'+L.id,MORT_ZERO=true,MAX=7;
const COUL={Glace:'#8fd0f5',Feu:'#e0643a'};
const lire=k=>{try{return localStorage.getItem(k)}catch(e){return null}};
const ecrire=(k,v)=>{try{localStorage.setItem(k,v)}catch(e){}};
const $=s=>document.querySelector(s);
const page=$('#page'),jauge=$('#jauge');
let st=null;   // {ch, niv, f, etat:'chapitre'|'resultat'|'fin'|'mort', dernier}
let son=lire('lutrin-son')!=='0';

function charger(){try{const s=JSON.parse(lire(CLE)||'null');if(s&&typeof s.ch==='number')return s}catch(e){}return null}
function sauver(){ecrire(CLE,JSON.stringify(st))}
function neuf(){return{ch:0,niv:0,f:{},etat:'chapitre',dernier:null}}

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
  if(eclat){jauge.classList.remove('eclat');void jauge.offsetWidth;jauge.classList.add('eclat',eclat)}}

const txt=x=>typeof x==='function'?x(st):x;
const paras=a=>a.map(x=>`<p>${txt(x)}</p>`).join('');

/* ---------- les pages ---------- */
function montrer(html,img,legende){
  page.classList.remove('tourne');void page.offsetWidth;page.classList.add('tourne');
  page.innerHTML=(img?`<figure class="image"><img src="${img}" alt="">${legende?`<figcaption>${legende}</figcaption>`:''}</figure>`:'')+`<div class="texte">${html}</div>`;
  page.scrollTop=0;bruit('page');
  const b=page.querySelectorAll('button');b.forEach(x=>x.addEventListener('click',()=>audio()));
  focus(b[0]||null)}

function garde(){
  const s=charger(),encours=s&&s.etat!=='fin'&&s.etat!=='mort'&&(s.ch>0||s.etat==='resultat');
  dessinerJauge(s&&encours?s.niv:NIV0);
  montrer(`<div class="portrait-heros" aria-hidden="true"></div><h1>${L.titre}<small>${L.sousTitre}</small></h1><p class="genre">Un livre dont vous êtes le héros</p>${paras(L.garde)}
    ${!encours&&NIV0?`<p class="note">Au début du livre, la Citadelle repart de 0 (elle est à ${NIV0>0?'+':'−'}${Math.abs(NIV0)}).</p>`:''}
    <div class="choix">${encours?`<button class="b principal" data-a="reprendre"><span class="tch">A</span>Reprendre au chapitre ${s.ch+(s.etat==='resultat'?2:1)>7?7:s.ch+(s.etat==='resultat'?2:1)}</button>`:''}
    <button class="b${encours?'':' principal'}" data-a="commencer">${encours?'Recommencer depuis le début':'<span class="tch">A</span>Ouvrir le livre'}</button>
    <button class="b discret" data-a="fermer"><span class="tch">B</span>Retour au lutrin</button></div>`,L.couverture);
  page.querySelectorAll('[data-a]').forEach(b=>b.onclick=()=>{const a=b.dataset.a;
    if(a==='reprendre'){st=s;suite()}else if(a==='commencer'){st=neuf();sauver();versLutrin(0);chapitre()}else fermer()})}

function suite(){if(st.etat==='resultat')resultat(true);else if(st.etat==='fin')fin();else if(st.etat==='mort')mort();else chapitre()}

function chapitre(){
  const C=L.chapitres[st.ch];st.etat='chapitre';sauver();dessinerJauge(st.niv);
  montrer(`<p class="num">Chapitre ${st.ch+1} sur ${L.chapitres.length}</p><h2>${C.titre}</h2>${paras(C.texte)}
    <div class="choix">${C.choix.map((c,k)=>`<button class="b choix-b" data-k="${k}"><span class="n">${k+1}</span><span>${c.t}</span></button>`).join('')}</div>`,C.img,C.legende);
  page.querySelectorAll('[data-k]').forEach(b=>b.onclick=()=>choisir(+b.dataset.k))}

function choisir(k){
  const c=L.chapitres[st.ch].choix[k];if(!c)return;
  st.dernier={ch:st.ch,k};
  if(c.fin){st.etat='mort';if(MORT_ZERO){st.niv=0;versLutrin(0)}sauver();mort();return}
  if(c.f)Object.assign(st.f,c.f);
  st.niv=Math.max(-MAX,Math.min(MAX,st.niv+(c.d||0)));st.etat='resultat';sauver();versLutrin(st.niv);
  resultat(false)}

function resultat(repris){
  const C=L.chapitres[st.dernier.ch],c=C.choix[st.dernier.k],plus=c.d>0,dern=st.dernier.ch>=L.chapitres.length-1;
  const pole=plus?L.poles.plus:L.poles.moins,fac=plus?L.factions.plus:L.factions.moins;
  dessinerJauge(st.niv,repris?null:(plus?'plus':'moins'));
  montrer(`<p class="num">Chapitre ${st.dernier.ch+1} · ${C.titre}</p><p class="rappel">${c.t}</p><p>${c.r}</p>
    <p class="gain" style="--c:${COUL[fac]}">${plus?'▲':'▼'} Vers la ${pole} · ${L.titre} ${st.niv>0?'+':st.niv<0?'−':''}${Math.abs(st.niv)}</p>
    <div class="choix"><button class="b principal" data-a="suite"><span class="tch">A</span>${dern?'Tourner la dernière page':'Chapitre suivant'}</button>
    <button class="b discret" data-a="fermer"><span class="tch">B</span>Fermer le livre</button></div>`,C.img,C.legende);
  if(!repris)bruit(plus?'plus':'moins');
  page.querySelector('[data-a="suite"]').onclick=()=>{if(dern){st.etat='fin';sauver();fin()}else{st.ch++;st.etat='chapitre';sauver();chapitre()}};
  page.querySelector('[data-a="fermer"]').onclick=fermer}

function fin(){
  const F=L.fins.find(f=>st.niv>=f.min)||L.fins[L.fins.length-1];dessinerJauge(st.niv);
  montrer(`<p class="num">Fin</p><h2>${F.titre}</h2>${paras(F.t)}
    <p class="gain" style="--c:${st.niv>0?COUL.Glace:COUL.Feu}">${L.titre} finit au niveau ${st.niv>0?'+':'−'}${Math.abs(st.niv)} : ${st.niv>0?L.poles.plus:L.poles.moins}. Le lutrin l'affiche.</p>
    <div class="choix"><button class="b principal" data-a="fermer"><span class="tch">A</span>Retour au lutrin</button>
    <button class="b" data-a="relire">Relire depuis le début (la Citadelle repart de 0)</button></div>`,F.img);
  bruit('fin');
  page.querySelector('[data-a="fermer"]').onclick=fermer;
  page.querySelector('[data-a="relire"]').onclick=()=>{st=neuf();sauver();versLutrin(0);chapitre()}}

function mort(){
  const C=L.chapitres[st.dernier.ch],c=C.choix[st.dernier.k];dessinerJauge(st.niv,'mort');
  montrer(`<p class="num">Chapitre ${st.dernier.ch+1} · ${C.titre}</p><p class="rappel">${c.t}</p><p>${c.r}</p>
    <h2 class="mort-t">Fin</h2><p class="note">On perd tout : ${L.titre} retombe au niveau 0.</p>
    <div class="choix"><button class="b principal" data-a="relire"><span class="tch">A</span>Recommencer le livre</button>
    <button class="b discret" data-a="fermer"><span class="tch">B</span>Retour au lutrin</button></div>`,L.mort);
  page.classList.add('sombre');bruit('mort');
  page.querySelector('[data-a="relire"]').onclick=()=>{page.classList.remove('sombre');st=neuf();sauver();versLutrin(0);chapitre()};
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
  else if(/^[1-3]$/.test(k)){const b=page.querySelector(`[data-k="${+k-1}"]`);if(b){audio();b.click()}else return}else return;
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
  else if(q==='mort'){note(73,t,2.4,.08,'sawtooth');note(55,t+.2,2.6,.07,'sine')}
  else if(q==='fin'){[0,4,7,12].forEach((s,k)=>note(392*Math.pow(2,s/12),t+k*.18,2.2,.04,'triangle'))}}
$('#b-son').onclick=()=>{audio();son=!son;ecrire('lutrin-son',son?'1':'0');$('#b-son').textContent=son?'♪':'♪̸';$('#b-son').classList.toggle('coupe',!son)};
$('#b-son').textContent=son?'♪':'♪̸';$('#b-son').classList.toggle('coupe',!son);
$('#b-fermer').onclick=()=>{audio();retour()};

document.title=L.titre+' · Les Royaumes Mosaïque';
garde();requestAnimationFrame(manette);
window.LIVRE={etat:()=>st,choisir,garde,chapitre};
})();
