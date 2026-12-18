/* MozaWorld 2.4 : sauvegardes (demande du 17 nov. : « nouvelle partie, sauvegarde et recharge, juste 20 sauvegardes »).
   20 emplacements dans le stockage du navigateur (Edge sur Xbox). Charger recopie l'emplacement dans la partie en cours puis recharge la page. */
const NSAUV=20,cleSauv=i=>'mz-sauv-'+i;
const lireSauv=i=>{try{return JSON.parse(localStorage.getItem(cleSauv(i))||'null')}catch(_){return null}};
const dateSauv=t=>{try{return new Date(t).toLocaleString('fr-CA',{dateStyle:'short',timeStyle:'short'})}catch(_){return''}};
function resumeSauv(){const own=ZN.filter(Z=>S.own[Z.id]).length,niv=ZN.reduce((a,Z)=>a+Math.abs(S.lv[Z.id]||0),0);
  const z=zoneAt(P.x,P.z);return`${own} zone(s) · niveaux ${niv}${z?' · '+z.info.nom.split(',')[0]:''}`}
function listeSauv(mode_,f){const o=[];for(let i=1;i<=NSAUV;i++){const s=lireSauv(i);
    o.push({l:`Emplacement ${i}`+(s?` · ${dateSauv(s.t)}`:''),ic:s?'▣':'□',d:s?s.r:'vide',off:mode_==='charger'&&!s,go:()=>mode_==='charger'?chargerSauv(i):ecrireSauv(i,!!s)})}
  o.push({l:'Retour',ic:'◆',go:openMenu});return o}
function openSauver(f){ui('menu',{sur:'Sauvegarder',t:'Choisir un emplacement',deux:true,f:f||0,corps:`<p class="petit">${NSAUV} emplacements. Partie en cours : ${resumeSauv()}.</p>`,back:openMenu,opts:listeSauv('sauver')})}
function openCharger(){ui('menu',{sur:'Charger',t:'Reprendre une partie',deux:true,corps:'<p class="petit">La partie en cours est remplacée par celle de l\'emplacement choisi (sauvegardez-la d\'abord si vous voulez la garder).</p>',back:openMenu,opts:listeSauv('charger')})}
/* localStorage écrit clé par clé. En cas d'échec, restaurer les clés déjà modifiées. */
function ecrireReprise(valeurs){
  const avant=[],poser=(k,v)=>v===null?localStorage.removeItem(k):localStorage.setItem(k,v);
  try{for(const [k,v] of Object.entries(valeurs)){const ancien=localStorage.getItem(k);poser(k,v);avant.push([k,ancien])}}
  catch(e){for(const [k,v] of avant.reverse())try{poser(k,v)}catch(_){}throw e}}
function ecrireSauv(i,ecraser){const go=()=>{S.pos=[P.x,P.z,P.yaw];try{const d=save();if(!d)throw Error('Écriture interrompue');
      localStorage.setItem(cleSauv(i),JSON.stringify({t:Date.now(),r:resumeSauv(),d,monde:MONDE?MONDE.id:null,region:REGION.c}));
      openMenu();toast('Partie sauvegardée','Emplacement '+i,resumeSauv())}catch(e){openMenu();toast('Sauvegarde impossible','Stockage plein ou bloqué',String(e.message||e))}};
  if(!ecraser)return go();
  ui('menu',{sur:'Sauvegarder',t:`Écraser l'emplacement ${i} ?`,corps:`<p class="petit">${lireSauv(i).r}</p>`,back:()=>openSauver(i-1),opts:[{l:'Oui, écraser',ic:'▣',go},{l:'Non',ic:'◆',go:()=>openSauver(i-1)}]})}
function chargerSauv(i){const s=lireSauv(i);if(!s)return;
  const ancien=!('monde' in s);
  ui('menu',{sur:'Charger',t:`Charger l'emplacement ${i} ?`,corps:`<p class="petit">${s.r} · ${dateSauv(s.t)}${ancien?' · Ancienne sauvegarde, vérifiez que le monde actuel est le bon.':''}</p>`,back:openCharger,
    opts:[{l:'Oui, charger',ic:'▲',go:()=>{try{
      const j=JSON.parse(s.d),vecteur=(v,n)=>Array.isArray(v)&&v.length===n&&v.every(Number.isFinite);
      if(!j||!j.lv||!vecteur(j.pos,3))throw Error('Partie illisible');
      const changements={'mz-apres':'jeu','mz-aller':null,'mz-aller-v':null};
      if(!ancien){
        if(!vecteur(s.region,2))throw Error('Région illisible');
        if(s.monde!==null&&(typeof MONDES_BANQUE==='undefined'||!MONDES_BANQUE.some(m=>m.id===s.monde)))throw Error('Monde indisponible');
        changements['mz-monde']=s.monde;changements['mz-region']=JSON.stringify(s.region)}
      changements['mz-tv-1']=s.d;ecrireReprise(changements);save.enTransit=true;location.reload()
    }catch(e){toast('Chargement impossible','',String(e.message||e))}}},{l:'Non',ic:'◆',go:openCharger}]})}
