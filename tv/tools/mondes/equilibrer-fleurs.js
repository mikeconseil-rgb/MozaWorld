/* MozaWorld, 13 déc. 2026 (utilisateur : « il y a parité dans les factions ? », puis choix « Une fleur par faction, la vôtre ») :
   chaque fleur de départ garde une seule faction (le pôle + de toutes ses zones) ; ici on égalise l'autre face (le pôle −) dans
   chaque fleur, en échangeant les fiches de zones de même type et de même faction (avec les tuiles hors des fleurs ou les fiches
   libres). La forme, la faction + et la carte ne changent pas, seules les fiches changent de place.
   Usage : node equilibrer-fleurs.js tv/mondes/m-0-10.js [...] */
const fs=require('fs'),path=require('path');
const src=fs.readFileSync(path.join(__dirname,'..','..','src','carte.js'),'utf8');const CP=new Function(src+';return CARTE_PLUS')();
const w={};new Function('window',fs.readFileSync(path.join(__dirname,'..','..','lutrin','zones.js'),'utf8'))(w);const ZI=w.LUTRIN_ZONES;
const ROUE=['Feu','Pierre','Vent','Glace','Eau','Sève'],parId=new Map(CP.map(d=>[d.id,d]));
const moins=id=>{const inf=ZI[id]||[];const m=inf[3];return inf[4]&&inf[4]!==m?inf[4]:ROUE[(ROUE.indexOf(m)+3)%6]};
for(const f of process.argv.slice(2)){const W={};new Function('window',fs.readFileSync(f,'utf8'))(W);const Mo=W.MONDE_GEN;
  const nCen=21,utilise=new Set(Mo.tuiles.map(t=>t.id));const rap=[];
  for(let r=0;r<5;r++){const F=Mo.tuiles.map((t,i)=>i).filter(i=>Mo.tuiles[i].r===r&&!Mo.tuiles[i].m&&i>=nCen&&parId.get(Mo.tuiles[i].id));if(!F.length)continue;
    const cpt={};F.forEach(i=>{const m=moins(Mo.tuiles[i].id);cpt[m]=(cpt[m]||0)+1});
    // faces − possibles pour cette fleur : celles des fiches de même type et même faction
    const ok=(i,id)=>{const a=parId.get(Mo.tuiles[i].id),b=parId.get(id);return b&&a.mod===b.mod&&a.mana===b.mana&&ZI[id]};
    for(let tour=0;tour<200;tour++){const ks=Object.keys(cpt);
      // la face la plus présente cède une tuile à la moins présente possible
      let fait=false;const tri=ks.sort((a,b)=>cpt[b]-cpt[a]);
      for(const haut of tri){if(fait)break;for(const i of F){if(fait)break;if(moins(Mo.tuiles[i].id)!==haut)continue;const d=parId.get(Mo.tuiles[i].id);
        // candidats : fiches libres ou fiches d'une tuile hors des fleurs, même type et même faction, dont la face − est rare ici
        const lib=CP.filter(x=>x.mod===d.mod&&x.mana===d.mana&&ZI[x.id]&&!utilise.has(x.id)).map(x=>({id:x.id,j:-1}));
        const hors=Mo.tuiles.map((t,j)=>({t,j})).filter(o=>o.j>=nCen&&o.t.r===undefined&&!o.t.m&&ok(i,o.t.id)).map(o=>({id:o.t.id,j:o.j}));
        let best=null;for(const c of lib.concat(hors)){const m=moins(c.id);const v=(cpt[m]||0);if(v+1<cpt[haut]&&(!best||v<best.v))best={...c,v,m}}
        if(best){const ancien=Mo.tuiles[i].id;Mo.tuiles[i].id=best.id;if(best.j>=0)Mo.tuiles[best.j].id=ancien;else{utilise.delete(ancien);utilise.add(best.id)}
          cpt[haut]--;cpt[best.m]=(cpt[best.m]||0)+1;fait=true}}}
      if(!fait)break}
    rap.push('fleur '+r+' '+parId.get(Mo.tuiles[F[0]].id).mana+' : '+Object.entries(cpt).filter(e=>e[1]).map(e=>e[0]+' '+e[1]).join(', '))}
  fs.writeFileSync(f,'window.MONDE_GEN='+JSON.stringify(Mo)+';\n');console.log(Mo.id+'\n  '+rap.join('\n  '))}
