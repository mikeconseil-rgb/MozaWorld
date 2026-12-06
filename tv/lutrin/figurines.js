/* ---------- Mini figurines 3D posées sur les zones (essai du 28 nov.) ----------
   Demande : « Essayez des mini figurines 3D à mettre au-dessus d'une zone, comme tour de guet, moi, une caravane, un monstre ».
   C'est un ESSAI de rendu : aucune règle ne dit encore quand une figurine apparaît. On les pose pour voir, près de vous :
   la tour sur une de vos tuiles, la caravane sur une autre, le monstre sur une zone libre, vous sur votre zone.
   Choix de l'utilisateur (28 nov., « 2 ») : l'étain, par défaut. Comparer : ?figurines=1 (peintes), 3 (émail), 4 (bronze et or) ; ?figurines=0 les retire.
   Fluidité : quatre petits dessins fixes, sur le calque des remparts, sans animation ni attribut transform (coordonnées
   recalculées avec tp) ; masquées dans la vue la plus large. */
(function(){
const STYLE=+(new URLSearchParams(location.search).get('figurines')??2);
if(!window.LUTRIN)return;
const L=window.LUTRIN,{S,T}=L;
const NS='http://www.w3.org/2000/svg';
function el(n,a,p){const e=document.createElementNS(NS,n);for(const k in a)e.setAttribute(k,a[k]);if(p)p.appendChild(e);return e}

/* formes en unités : le sol est à y=0, le haut vers -1, la largeur d'environ ±0,45 */
const SOCLE='M-.42 0A.42 .12 0 1 0 .42 0A.42 .12 0 1 0-.42 0Z',
  SOCLE_TRANCHE='M-.42 0V.07A.42 .12 0 0 0 .42 .07V0A.42 .12 0 0 1-.42 0Z',
  OMBRE='M-.2 .05A.55 .17 0 1 0 .9 .05A.55 .17 0 1 0-.2 .05Z';
const F={
  tour:{haut:1.1,parts:[
    ['corps','M-.19-.02L-.16-.62H.16L.19-.02A.19 .06 0 0 1-.19-.02Z','pierre'],
    ['corps','M-.27-.62H.27V-.73H.2V-.82H.12V-.73H.04V-.82H-.04V-.73H-.12V-.82H-.2V-.73H-.27Z','pierre'],
    ['trait','M-.27-.62H.27M-.16-.42H.16M-.18-.22H.18','joint'],
    ['plein','M-.045-.36V-.47A.045 .045 0 0 1 .045-.47V-.36Z','sombre'],
    ['trait','M0-.73V-1.08','mat'],
    ['plein','M0-1.08L.2-1.01L0-.94Z','royaume']]},
  moi:{haut:1,parts:[
    ['corps','M-.11-.02L-.1-.32H.1L.11-.02H.03L0-.22L-.03-.02Z','botte'],
    ['corps','M-.16-.29Q-.19-.52-.12-.58H.12Q.19-.52.16-.29Z','rouge'],
    ['corps','M-.13-.56L-.24-.33L-.18-.3L-.1-.46Z','rouge'],
    ['corps','M.13-.56L.24-.33L.18-.3L.1-.46Z','rouge'],
    ['trait','M-.14-.36H.14','sombre'],
    ['corps','M-.1-.69A.1 .1 0 1 0 .1-.69A.1 .1 0 1 0-.1-.69Z','peau'],
    ['plein','M-.105-.7A.105 .105 0 0 1 .105-.7Q.05-.74 0-.73Q-.06-.75-.105-.7Z','cheveux']]},
  caravane:{haut:.85,parts:[
    ['corps','M-.4-.17H.32V-.37H-.4Z','bois'],
    ['corps','M-.38-.37Q-.42-.72-.04-.75Q.34-.72.3-.37Z','toile'],
    ['trait','M-.23-.37Q-.25-.66-.12-.73M.08-.37Q.1-.68.16-.72','joint'],
    ['trait','M.32-.22L.5-.14','bois'],
    ['corps','M-.38-.12A.12 .12 0 1 0-.14-.12A.12 .12 0 1 0-.38-.12Z','roue'],
    ['corps','M.08-.12A.12 .12 0 1 0 .32-.12A.12 .12 0 1 0 .08-.12Z','roue'],
    ['trait','M-.26-.24V0M-.38-.12H-.14M.2-.24V0M.08-.12H.32','joint'],
    ['plein','M-.04-.75V-.9L.1-.86L-.04-.82','royaume']]},
  monstre:{haut:.95,parts:[
    ['corps','M-.38-.02Q-.47-.4-.2-.58Q.08-.72.3-.5Q.45-.32.38-.02Z','bete'],
    ['corps','M-.17-.6Q-.32-.86-.14-.93Q-.18-.76-.07-.65Z','corne'],
    ['corps','M.13-.63Q.22-.9.37-.85Q.25-.77.24-.58Z','corne'],
    ['plein','M-.14-.3Q0-.2.16-.3Q.02-.25-.14-.3Z','sombre'],
    ['plein','M-.08-.3L-.06-.25L-.04-.3ZM.06-.3L.08-.25L.1-.3Z','corne'],
    ['plein','M-.13-.44A.04 .04 0 1 0-.05-.44A.04 .04 0 1 0-.13-.44ZM.06-.45A.04 .04 0 1 0 .14-.45A.04 .04 0 1 0 .06-.45Z','oeil'],
    ['trait','M-.3 0L-.26-.08L-.22 0M.2 0L.24-.08L.28 0','corne']]}
};
/* quatre rendus : chaque matière donne la couleur de chaque partie */
const PEINT={pierre:'#9a8f80',joint:'#4a3f33',sombre:'#1a0f08',mat:'#5a3a1c',botte:'#2a1a12',rouge:'#c8231c',peau:'#e9b48a',
  cheveux:'#3a2516',bois:'#7a4c22',toile:'#efe2c2',roue:'#5a3416',bete:'#4b5a2a',corne:'#e8dcc0',oeil:'#ffd23a'};
const STYLES={
  1:{nom:'Peintes',mat:m=>PEINT[m],trait:'#1b0f06',socle:'#3a2412',lum:.55},
  2:{nom:'Étain',mat:m=>({sombre:'#22272b',oeil:'#eef4f8',royaume:null,joint:'#3d454c'})[m]||'#a7b0b7',trait:'#101315',socle:'#5d656b',lum:.9,brillant:true}, // plus clair et cerné plus sombre pour ressortir sur le beige et le bleu
  3:{nom:'Émail',mat:m=>({pierre:'#7fb0d8',joint:'#20405a',sombre:'#0c1a26',mat:'#20405a',botte:'#3a1d1a',rouge:'#e0352a',peau:'#f2c9a0',cheveux:'#4a2c1a',
     bois:'#c77a2e',toile:'#fff4d8',roue:'#7a3e14',bete:'#7a3fae',corne:'#fff0cc',oeil:'#ffef6a'})[m],trait:'#120a05',socle:'#2a1608',lum:.95,brillant:true},
  4:{nom:'Bronze et or',mat:m=>({sombre:'#2a1606',oeil:'#fff3b0',joint:'#5a3a10',royaume:null})[m]||(['rouge','toile','corne','pierre'].includes(m)?'#d9a937':'#9a6a2a'),trait:'#2a1606',socle:'#4a2e10',lum:.85,brillant:true}
};
const ST=STYLES[STYLE]||STYLES[2];

function defs(svg){if(document.getElementById('fig-lum'))return;const d=svg.querySelector('defs')||el('defs',{},svg);
  // une seule lumière pour toutes les figurines : claire à gauche, sombre à droite (volume), reflet en haut
  const g=el('linearGradient',{id:'fig-lum',x1:'0',y1:'0',x2:'1',y2:'0'},d);
  el('stop',{offset:'0','stop-color':'#fff','stop-opacity':'.55'},g);el('stop',{offset:'.3','stop-color':'#fff','stop-opacity':'.12'},g);
  el('stop',{offset:'.6','stop-color':'#000','stop-opacity':'0'},g);el('stop',{offset:'1','stop-color':'#000','stop-opacity':'.6'},g);
  const h=el('linearGradient',{id:'fig-haut',x1:'0',y1:'0',x2:'0',y2:'1'},d);
  el('stop',{offset:'0','stop-color':'#fff','stop-opacity':'.6'},h);el('stop',{offset:'.35','stop-color':'#fff','stop-opacity':'0'},h)}

function poser(g,quoi,t,dx,coulRoy,dy,ech){const f=F[quoi],px=L.cam.w/(L.pxW?L.pxW():innerWidth),H=Math.max(t.r*.95,40*px)*(ech||1)/f.haut,x=t.c[0]+dx*t.r,y=t.c[1]+t.r*(dy!=null?dy:quoi==="moi"?.42:.3),tr=d=>L.tp(d,H,x,y),sw=(H*.018).toFixed(1);
  el('path',{d:tr(OMBRE),fill:'#000','fill-opacity':'.38'},g);
  el('path',{d:tr(SOCLE_TRANCHE),fill:coulRoy||ST.socle,stroke:ST.trait,'stroke-width':sw},g);
  el('path',{d:tr(SOCLE),fill:ST.socle,stroke:coulRoy||ST.trait,'stroke-width':(H*.03).toFixed(1)},g);
  for(const [kind,d,m] of f.parts){let c=m==='royaume'?coulRoy:ST.mat(m);if(m==='royaume'&&!c)c=coulRoy;if(!c)c='#888';
    if(kind==='trait'){el('path',{d:tr(d),fill:'none',stroke:c,'stroke-width':(H*.028).toFixed(1),'stroke-linecap':'round'},g);continue}
    el('path',{d:tr(d),fill:c,stroke:ST.trait,'stroke-width':sw,'stroke-linejoin':'round'},g);
    if(kind==='corps'){el('path',{d:tr(d),fill:'url(#fig-lum)','fill-opacity':ST.lum},g);if(ST.brillant)el('path',{d:tr(d),fill:'url(#fig-haut)'},g)}}}

let cle='';
function maj(){if(!STYLE)return;const g=L.G&&L.G.figs;if(g&&!g.isConnected)cle='';if(!g)return;const k=S.ici+'|'+S.own.join(',')+'|'+Math.round(Math.log2(L.cam.w));if(k===cle&&g.childNodes.length)return;cle=k;g.innerHTML='';
  if(S.ici<0||!S.joueurs.length)return;const ici=T[S.ici],d2=t=>(t.c[0]-ici.c[0])**2+(t.c[1]-ici.c[1])**2,
    proches=f=>T.filter(t=>!t.mort&&t.i!==S.ici&&f(t)).sort((a,b)=>d2(a)-d2(b));
  const moi=S.own[S.ici]>=0?S.own[S.ici]:0,roy=L.couleurRoyaume?L.couleurRoyaume(moi):'#e8c26a',
    miens=proches(t=>S.own[t.i]===moi),libres=proches(t=>S.own[t.i]<0);
  // 6 déc. : la tour et la caravane de démonstration sont retirées (vue de gestion lisible ; les bâtiments d'étain sont sur les tuiles)
  // 29 nov. : le monstre de démonstration est retiré, les vraies bêtes (règle 3) prennent sa place
  poser(g,'moi',ici,.5,roy,.5,.55)}
L.figurines={style:ST.nom,maj};
// pour les bêtes de la règle 3 (lutrin.js) : même rendu en étain
L.poserFig=(g,quoi,t,dx,c,dy,ech)=>{if(!document.getElementById('fig-lum'))defs(document.getElementById('plateau'));poser(g,quoi,t,dx,c,dy,ech)};
window.LUTRIN_FIGS=()=>{if(!document.getElementById('fig-lum')){defs(document.getElementById('plateau'));cle=''}document.documentElement.classList.add('figurines-essai');maj()};
window.LUTRIN_FIGS();
})();
