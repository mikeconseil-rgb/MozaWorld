/* Test de fumée : la page démarre, une partie se lance, une zone s'active et une épreuve se gagne, le menu s'ouvre,
   le lutrin se charge, sans erreur JavaScript.
   12 déc. 2026 : le combat de cartes est sorti du jeu ; le test passe maintenant par l'activation d'une zone et une épreuve.
   Usage : node tv/tools/test-fumee.js   (depuis la racine du dépôt ; Playwright et Chromium doivent être installés)
   Three.js est servi depuis tv/android/assets/three.min.js, pour ne pas dépendre du réseau. */
const path=require('path'),fs=require('fs');
const {chromium}=require('playwright');
const racine=path.resolve(__dirname,'..'),url=f=>'file://'+path.join(racine,f);
const three=fs.readFileSync(path.join(racine,'android','assets','three.min.js'));
const etapes=[];let echec=null;
const ok=(nom,cond,detail)=>{etapes.push((cond?'OK    ':'ÉCHEC ')+nom+(detail?' : '+detail:''));if(!cond&&!echec)echec=nom};
/* le fichier de l'orchestre ne se lit pas en file:// (il se lit sur GitHub Pages) : cette erreur-là n'est pas un défaut de la page */
const bruit=t=>/orchestre\.bin|URL scheme "file"|net::ERR|Failed to load resource/.test(t);
(async()=>{
  /* 1. la page publiée doit être l'assemblage exact des sources (sinon : oubli de « sh tv/build.sh ») */
  const build=fs.readFileSync(path.join(racine,'build.sh'),'utf8'),m=build.match(/cat (src\/carte\.js[^\n]*)/);
  if(m){const html=fs.readFileSync(path.join(racine,'index.html'),'utf8');
    const manque=m[1].trim().split(/\s+/).filter(f=>html.indexOf(fs.readFileSync(path.join(racine,f),'utf8').trim().slice(0,400))<0);
    ok('index.html à jour avec src/',manque.length===0,manque.length?'à reconstruire, différent de '+manque.join(', '):'')}
  const nav=await chromium.launch({args:['--no-sandbox','--use-gl=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist']});
  const ouvrir=async f=>{const p=await nav.newPage({viewport:{width:1280,height:720}});const err=[];
    p.on('pageerror',e=>err.push(String(e.message||e)));p.on('console',c=>{if(c.type()==='error'&&!bruit(c.text()))err.push('console : '+c.text())});
    await p.route('**/three.min.js',r=>r.fulfill({body:three,contentType:'application/javascript'}));
    await p.route(/^https?:\/\/(?!.*three\.min\.js)/,r=>r.abort());await p.goto(url(f));return{p,err}};
  const {p,err}=await ouvrir('index.html');
  /* 2. la page démarre */
  const pret=await p.waitForFunction(()=>window.MZ&&typeof window.MZ.start==='function',null,{timeout:30000}).then(()=>true,()=>false);
  ok('la page démarre (window.MZ existe)',pret);
  if(pret){
    /* 3. une partie se lance */
    await p.evaluate(()=>window.MZ.start());await p.waitForTimeout(1500);
    const zones=await p.evaluate(()=>window.MZ.ZN.length);
    ok('une partie se lance',zones>=5,zones+' zones');
    /* 4. devant la Pierre d'une zone de départ, OK ouvre son menu ; une épreuve se lance et se gagne, la zone monte d'un palier */
    const z=await p.evaluate(()=>{const Z=MZ.ZN.find(z=>MZ.S.act[z.id]&&MZ.S.own[z.id]&&(z.mod||z.id)!=='RES'&&!z.logique);if(!Z)return null;MZ.tp(Z.id);return{id:Z.id,lv:MZ.S.lv[Z.id]}});
    ok('une zone de départ est à vous',!!z,z?z.id+' au palier '+z.lv:'aucune');
    if(z){await p.waitForTimeout(600);await p.keyboard.press('Enter');await p.waitForTimeout(600);
      const opts=await p.evaluate(()=>[...document.querySelectorAll('#menu-choix .opt')].map(o=>o.innerText.replace(/\n/g,' ')));
      ok('la Pierre d\'éveil répond',opts.length>0,opts.slice(0,2).join(' | '));
      /* premier choix actif qui fait bouger la zone (palier, scène ou quête) */
      const i=await p.evaluate(()=>[...document.querySelectorAll('#menu-choix .opt')].findIndex(o=>!o.classList.contains('off')&&/^[▲▼]/.test(o.innerText.trim())));
      if(i>=0){await p.evaluate(i=>{UI.f=i;uiDraw()},i);await p.keyboard.press('Enter');await p.waitForTimeout(800);
        const md=await p.evaluate(()=>MZ.mode);
        if(md==='epreuve'){await p.evaluate(()=>MZ.win());await p.waitForTimeout(600)}
        const lv=await p.evaluate(id=>MZ.S.lv[id],z.id);
        ok('la zone change de palier',lv!==z.lv,'mode '+md+', palier '+z.lv+' → '+lv)}
      else etapes.push('INFO  aucun palier ouvert ici (quête en cours ?)')}
    /* 5. une zone voisine s'active sans combat */
    const a=await p.evaluate(()=>{const Z=MZ.ZN.find(z=>!MZ.S.act[z.id]&&!z.logique&&!(z.d&&(z.d.ombre||z.d.pret===false)));if(!Z)return null;
      return Z.id});
    if(a){/* fin de la mue : son menu s'ouvre, « Continuer » ramène au monde */
      for(let k=0;k<40&&await p.evaluate(()=>MZ.mode!=='monde');k++){await p.keyboard.press('Enter');await p.waitForTimeout(500)}
      const avant=await p.evaluate(()=>MZ.mode);await p.evaluate(id=>MZ.tp(id),a);await p.waitForTimeout(800);
      etapes.push('INFO  zone sauvage visée : '+a+' (mode avant : '+avant+', après : '+await p.evaluate(()=>MZ.mode)+')');
      await p.keyboard.press('Enter');await p.waitForTimeout(600);
      const t=await p.evaluate(()=>[...document.querySelectorAll('#menu-choix .opt')].map(o=>o.innerText.replace(/\n/g,' ')).join(' | '));
      ok('la Pierre d\'une zone sauvage propose de l\'activer ou dit qu\'elle est scellée',/Activer la zone|scellée/.test(t),t.slice(0,120))}
    /* 6. le menu s'ouvre */
    await p.keyboard.press('Escape');await p.waitForTimeout(300);await p.keyboard.press('Escape');await p.waitForTimeout(400);
    ok('la page répond encore',await p.evaluate(()=>typeof window.MZ.mode==='string'))}
  ok('aucune erreur JavaScript dans le jeu',err.length===0,err.slice(0,3).join(' | '));
  /* 7. le lutrin se charge */
  const L=await ouvrir('lutrin.html');await L.p.waitForTimeout(3000);
  const tl=await L.p.evaluate(()=>document.title);
  ok('le lutrin se charge',/lutrin/i.test(tl),tl);
  ok('aucune erreur JavaScript dans le lutrin',L.err.length===0,L.err.slice(0,3).join(' | '));
  /* 8. 13 déc. (« j'avais un Donjon qui n'avait pas la bonne tuile, faudrait valider ») : dans chaque monde de la banque,
        la forme de chaque tuile dit son type (pentagone = Donjon, nœud papillon = Antre...), fleurs de départ comprises */
  const F=await L.p.evaluate(async()=>{const R=[];for(const id of LUTRIN.mondes())R.push(await LUTRIN.essaiMonde(id));return R});
  const faux=F.filter(m=>m.faux.length),sans=F.reduce((n,m)=>n+m.sans.length,0);
  ok('chaque tuile a la forme de son type dans les '+F.length+' mondes du lutrin',F.length>0&&!faux.length,faux.slice(0,3).map(m=>m.id+' : '+m.faux.slice(0,3).join(', ')).join(' | '));
  ok('chaque fleur de départ a un Antre et un Donjon ('+sans+' sans)',sans===0,F.filter(m=>m.sans.length).map(m=>m.id+' '+m.sans.join()).join(' | '));
  /* 8. le livre dont vous êtes le héros (13 déc.) : il s'ouvre, un chapitre se lit et un choix fait bouger le niveau */
  const B=await ouvrir('livre.html?z=CIT');await B.p.waitForTimeout(800);
  /* 16 déc. : le livre est pour adultes, il demande d'abord l'âge du lecteur */
  const maj=await B.p.evaluate(()=>!!document.querySelector('[data-a="majeur"]')&&!document.querySelector('[data-a="commencer"]')).catch(()=>false);
  await B.p.click('[data-a="majeur"]').catch(()=>{});await B.p.waitForTimeout(300);
  ok('le livre demande d\'avoir 18 ans avant de s\'ouvrir',maj&&await B.p.evaluate(()=>!!document.querySelector('[data-a="commencer"]')).catch(()=>false));
  await B.p.click('[data-a="commencer"]').catch(()=>{});await B.p.waitForTimeout(300);
  /* le prologue (parler à Maëlle, demander Mia), puis le chapitre 1 : répondre tout de suite, attendre la réponse : fin de chapitre vers la Mémoire */
  /* 15 déc. : entre les deux, « Le jeu des trois soirs » (hors niveau) se joue jusqu'au bout par le premier choix de chaque page */
  const seuil=await B.p.evaluate(()=>{for(const k of [2,0,0,0,2,0,0,0,2,0])LIVRE.choisir(k);
    const s=LIVRE.etat();return [s.sc,s.f.metier,s.f.rang,s.niv].join(' ')});
  ok('le charpentier délivre les six captifs avant la tente',seuil==='tente Charpentier six 0',seuil);
  const sai=await B.p.evaluate(()=>{for(const k of [1,0])LIVRE.choisir(k);LIVRE.suivant();const d=LIVRE.etat().sc,j=!!document.querySelector('.envies i.on');for(let n=0;n<16;n++)LIVRE.choisir(0);const e=LIVRE.etat(),r=d+' '+j+' '+e.etat+' '+e.sc+' '+e.niv;LIVRE.suivant();for(const k of [0,0])LIVRE.choisir(k);return r}).catch(e=>String(e));
  ok('le jeu des trois soirs se joue jusqu\'au bout, avec ses deux jauges, sans toucher au niveau',sai==='retour true finch f_jeu 0',sai);
  const lv=await B.p.evaluate(()=>LIVRE.etat()&&LIVRE.etat().niv).catch(()=>null);
  ok('le livre de Saint-David-de-Falardeau s\'ouvre et la fin d\'un chapitre fait monter la Citadelle',lv===1,'niveau '+lv);
  /* v4 (14 déc.) : feuille d'aventure tirée aux dés, et un combat qui se joue jusqu'au bout sans erreur */
  const fe=await B.p.evaluate(()=>{const f=LIVRE.etat().f;return f.hab>=7&&f.hab<=12&&f.endMax>=14&&f.endMax<=24&&f.cha>=7&&f.cha<=12}).catch(()=>false);
  ok('le livre tire une feuille d\'aventure (Habileté, Endurance, Chance)',fe);
  const cb=await B.p.evaluate(()=>{LIVRE.recommencer();LIVRE.aller('tente');LIVRE.choisir(1);LIVRE.choisir(0);LIVRE.suivant();LIVRE.aller('f_jeu');LIVRE.suivant();LIVRE.choisir(0);LIVRE.aller('carcajou');let n=0;while(LIVRE.etat().cb&&LIVRE.etat().etat==='scene'&&n++<60)LIVRE.assaut(false);const e=LIVRE.etat();return e.etat+' '+e.sc}).catch(e=>String(e));
  ok('un combat du livre se joue jusqu\'au bout',/^(scene ruinesNuit|mort )/.test(cb),cb);
  /* 14 déc. : le fond sonore. Chaque scène a son ambiance, chaque ambiance un air de l'orchestre, et la musique joue vraiment */
  const mu=await B.p.evaluate(()=>{const T=LIVRE_MUSIQUE,L=window.LIVRE_FALARDEAU,sans=[];L.chapitres.forEach((c,i)=>{for(const k in c.scenes){const a=(T.scenes[i]||{})[k];if(!a||!T.amb[a]||!MUS_AIRS[T.amb[a].air])sans.push(i+':'+k)}});
    for(const i in T.scenes)for(const k in T.scenes[i])if(!L.chapitres[i].scenes[k])sans.push('en trop '+i+':'+k);for(const f of T.fins)if(!T.amb[f.amb])sans.push('fin '+f.amb);return sans}).catch(e=>[String(e)]);
  ok('chaque scène du livre a son fond sonore ('+mu.length+' sans)',mu.length===0,mu.slice(0,6).join(' '));
  await B.p.click('#page button').catch(()=>{});await B.p.waitForTimeout(900);
  const mj=await B.p.evaluate(()=>{LIVRE.recommencer();LIVRE.aller('tente');LIVRE.choisir(1);LIVRE.choisir(0);LIVRE.suivant();LIVRE.aller('f_jeu');LIVRE.suivant();LIVRE.choisir(0);const a=LIVRE.musique();LIVRE.aller('carcajou');const b=LIVRE.musique();return a.amb+' '+b.amb}).catch(e=>String(e));
  await B.p.waitForTimeout(500);const mk=await B.p.evaluate(()=>LIVRE.musique().joue).catch(()=>false);
  ok('la musique du livre suit la scène (route, puis combat) et joue',mj==='route combat'&&mk,mj+' joue '+mk);
  ok('aucune erreur JavaScript dans le livre',B.err.length===0,B.err.slice(0,3).join(' | '));
  await nav.close();
  console.log(etapes.join('\n'));
  if(echec){console.error('\nTest de fumée : ÉCHEC ('+echec+')');process.exit(1)}
  console.log('\nTest de fumée : tout passe.');
})().catch(e=>{console.error(etapes.join('\n'));console.error('Test de fumée : erreur',e);process.exit(1)});
