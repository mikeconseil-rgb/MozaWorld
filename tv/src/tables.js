/* Petites tables partagées par l'exploration (12 déc. 2026, ménage du code : le combat de cartes est sorti du jeu).
   Elles vivaient dans combat.js, economie.js et routes.js ; ce qui sert encore à la promenade est regroupé ici. */
/* Six types de mana, un par famille de biomes : ils donnent leur couleur aux zones et alignent les factions. */
const MTYPES=['Feu','Glace','Eau','Sève','Pierre','Vent'];
const MCOL={Feu:'#d8603a',Glace:'#8fc4e8',Eau:'#3f8fb5',Sève:'#6fae4f',Pierre:'#a89a84',Vent:'#c9c2e6'};
const ZMANA={CIT:'Glace',DON:'Feu',RES:'Vent',ANT:'Eau',MAR:'Glace'};   /* forêt boréale, volcan, îles flottantes, mangrove, glacier */
/* couleur de chaque zone (bêtes du décor, poussières, sertissage de la Pierre) ; les nouvelles tuiles la reçoivent dans plusTables() */
const ZCOL={CIT:'#c0584c',DON:'#e0782f',RES:'#73b45e',ANT:'#e2cb62',MAR:'#93bede'};
/* voisines : deux tuiles qui partagent un côté (deux sommets communs), calculées sur le monde entier (ZW) */
const VOISINES={},VOISINES_MONDE={};
(()=>{const pr=p=>Math.round(p[0])+','+Math.round(p[1]);const parS={};const W=typeof ZW!=='undefined'?ZW:ZN;
  for(const Z of W)for(const p of Z.poly)(parS[pr(p)]=parS[pr(p)]||[]).push(Z.id);
  for(const A of W){const n={};for(const p of A.poly)for(const b of parS[pr(p)])if(b!==A.id)n[b]=(n[b]||0)+1;VOISINES_MONDE[A.id]=Object.keys(n).filter(b=>n[b]>=2)}
  const ici=new Set(ZN.map(Z=>Z.id));for(const Z of ZN)VOISINES[Z.id]=(VOISINES_MONDE[Z.id]||[]).filter(v=>ici.has(v))})();
/* « de la Taïga », « du Puits », « d'Ombre » : l'article qui va devant un nom de zone */
const de_=n=>/^Le /.test(n)?'du '+n.slice(3):/^Les /.test(n)?'des '+n.slice(4):/^La /.test(n)?'de la '+n.slice(3):/^L['’]/.test(n)?'de l\''+n.slice(2):/^[AEIOUÉÈÊHaeiouéèêh]/.test(n)?'d\''+n:'de '+n;
