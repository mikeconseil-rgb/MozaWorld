/* MozaWorld 2.7 : scénarios de zone (choix moraux).
   Décidé le 18 nov. 2026 (« tout oui ») : à chaque éveil, une scène pose un dilemme ; une réponse enfonce la zone
   d'un palier dans son pôle, l'autre la ramène d'un palier vers l'autre pôle. Chaque réponse a un prix réel,
   annoncé ou caché. Paliers 3 et 6 : respirations, sans choix. Une parole donnée reste donnée : si l'épreuve
   échoue, on la retente sans rechoisir. Les traces sont gardées par le monde, même après la mort du héros.
   Soir 1 : la scène, les réponses, le prix. Soir 2 : l'épreuve habillée par la scène (champ ep). Soir 3 : effets des traces.
   Une scène est rangée sous le palier où se trouve la zone quand on éveille la Pierre.
   rep : réponses { vers (palier visé), l (texte du bouton), cache (prix non affiché),
         prixTxt (le prix en mots), trace (drapeau gardé par le monde), ep (épreuve prévue, soir 2) }
   12 déc. 2026 (ménage, « Promenade sans combat ») : le prix n'est plus que raconté ; il ne retire plus de mana, de PV ni de carte. */
/* 22 nov. 2026 : la Taïga de Kobor (DON045) quitte les scènes ; elle a maintenant des PNJ et des quêtes en arbre (quetes.js).
   Son ancien scénario reste lisible dans l'historique git (scenarios.js avant la 2.40). */
const SCENARIOS={};

/* ---------- moteur ---------- */
const scenario=Z=>SCENARIOS[Z.id]||null;
function sceneDe(Z){const sc=scenario(Z);return sc&&sc.scenes[String(S.lv[Z.id]||0)]||null}
function traceA(t){return !!(S.memoire&&S.memoire[t])}
function poserTrace(Z,t){if(!t)return;S.memoire=S.memoire||{};if(!S.memoire[t])S.memoire[t]={zone:Z.id,vie:S.lives||1}}
function choisirReponse(Z,r){S.parole=S.parole||{};S.parole[Z.id]={de:S.lv[Z.id]||0,vers:r.vers,l:r.l,ep:r.ep||''};
  poserTrace(Z,r.trace);save();etatHud();startEpreuve(Z,r.vers)}
/* la parole tient tant que la zone n'a pas bougé ; elle tombe à la réussite */
function paroleEnCours(Z){const p=S.parole&&S.parole[Z.id];if(!p)return null;if(p.de!==(S.lv[Z.id]||0)){delete S.parole[Z.id];return null}return p}
function tenirParole(Z){if(S.parole)delete S.parole[Z.id]}
/* Éveil d'une zone à scénario : la scène remplace les boutons « Palier +1 / Palier −1 » */
function optionsScene(Z,diff,off){const p=paroleEnCours(Z);
  if(p)return[{l:'Tenir parole : '+p.l,ic:'▲',cls:p.vers>(S.lv[Z.id]||0)?'p':'m',off,d:diff(p.vers)+' · palier '+sgn(p.vers)+' · on ne revient pas sur une parole',go:()=>startEpreuve(Z,p.vers)}];
  const s=sceneDe(Z);if(!s)return null;
  return s.rep.map(r=>({l:r.l,ic:r.vers>(S.lv[Z.id]||0)?'▲':'▼',cls:r.vers>(S.lv[Z.id]||0)?'p':'m',off,
    d:`palier ${sgn(r.vers)||'0'} · ${diff(r.vers)} · prix : ${r.cache?'?':r.prixTxt}`,go:()=>choisirReponse(Z,r)}))}
function corpsScene(Z){const p=paroleEnCours(Z),s=sceneDe(Z);if(!s)return'';
  const tr=s.txtTrace?Object.keys(s.txtTrace).filter(traceA).map(t=>`<p><i>${s.txtTrace[t]}</i></p>`).join(''):'';
  return`<p class="petit" style="color:var(--laiton2)">${s.resp?'Scène sans choix':'Choix'} · ${s.t}</p><p>${s.txt}</p>${tr}`+
    (p?`<p class="petit">Vous avez donné votre parole : « ${p.l} ». Il reste à réussir l'épreuve.</p>`:'')}
