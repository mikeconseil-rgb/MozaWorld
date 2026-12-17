/* Livre dont vous êtes le héros : Saint-David-de-Falardeau, la Sorcière des ruines.
   v1 (13 déc. 2026, PR 248), v2 (PR 258, chapitres en réseau), intro et prologue de l'utilisateur (PR 259), interlude de la Sorcière (PR 260).
   v3 (14 déc. 2026, utilisateur) : « le livre est bon quand vous ne mélangez pas l'ancienne histoire. Fais le livre même ton, mais juste
   avec la Sorcière de Falardeau. » Donc : plus de gué, de Radim, de prince ni d'écorces grattées. Tout le livre suit le fil d'une
   histoire de sorcière apportée par l'utilisateur (le cœur plutôt que l'orgueil, le familier banni, les sorts à trois lettres, la
   source chaude), en version médiévale : aucun lieu réel, aucune date, aucune personne réelle ;
   le téléphone devient une écorce glissée sous la porte, le pneu un fer de cheval, le joint un vin d'épices ; la scène intime se referme
   sur la vapeur. L'introduction et la scène de la tente sont de l'utilisateur.
   Règles gardées de la v2 : chaque chapitre est un petit réseau de scènes ; le niveau ne bouge (±1) qu'à la fin d'un chapitre ;
   on peut mourir (la Citadelle retombe à 0). Pôle + (Mémoire, Glace) : le cœur ; pôle − (Oubli, Feu) : l'orgueil.
   Format d'une scène : texte (chaînes ou fonctions de st), choix [{t, va, f (marques posées), si (condition)}] ;
   une fin de chapitre porte fin:'+', fin:'-' ou fin:'suite' (prologue) ; une mort porte mort:true.
   v4 (14 déc. 2026, utilisateur) : « il faut remplacer Alfred. Ajouter des dangers à vaincre. Style la série Sorcellerie » : le familier
   banni devient Basile, un corbeau qui répète tout (sort BAS) ; feuille d'aventure (Habileté, Endurance, Chance) tirée aux dés, tests,
   combats, sorts qui coûtent de l'Endurance, objets dans le sac. Que l'Omnimessie bénisse ces dés.
   v5 (14 déc. 2026, utilisateur) : « repasser l'histoire et vérifier sa cohérence interne. Enlever Basile sauf comme un sort.
   Ajouter encore d'autres scènes. Plus d'embranchements. Les scènes doivent être mieux liées entre elles. » Donc : plus de corbeau ;
   BAS est le sort de Basile (une voix qui sait tout et répète tout). Chaque fin de chapitre laisse une marque (c1 à c6) que le
   chapitre suivant rappelle ; les objets et les rencontres reviennent plus loin (pierre dorée, colporteuse, dalle de la crypte, lettre).
   v6 (14 déc. 2026, utilisateur, après lecture) : « certaines scènes sont un peu pauvres ou simplistes. Exemple : Agathe échappe une
   poêle sur la tête du chasseur », « améliorer les scènes simplistes ou qui manquent de cohérence. Monde 18+. Un monde dur. » Donc :
   plus de danger réglé par un gag ; chaque danger coûte quelque chose ou demande un vrai choix ; le monde est rude (froid, faim, la
   cour marque au fer les sorcières qui disent non). Scrapcode purgé, que l'Omnimessie veille sur ces pages.
   v7 (15 déc. 2026, utilisateur) : « Je trouve l'info pour tomber amoureux bien trop courte et simple. Mets un vrai jeu de séduction.
   Et je veux sentir nos envies », « Dans le texte », « Sans édulcorants ». Donc : un chapitre hors niveau entre la tente et le
   chapitre 1, « Le jeu des trois soirs » (une règle : personne ne touche personne avant le troisième soir ; chacun essaie de faire
   tricher l'autre). Le désir des deux se dit franchement dans le texte ; deux petites jauges (son envie, la vôtre) le montrent.
   Le jeu reste public : le livre dit l'envie sans détour, et ferme la toile sur l'acte.
   v9 (16 déc. 2026, carte « Une sorcière inventée ») : la Sorcière est un personnage entièrement inventé, Maëlle (tresse noire, mèche
   blanche, taches de son), avec un portrait et un tableau peints pour elle : aucun prénom, visage ni ressemblance d'une vraie personne.
   À cette condition, les scènes de nuit sont écrites en clair (lampe:true baisse la lampe), et le livre demande d'avoir 18 ans
   avant de s'ouvrir (adulte:true). Sauvegarde en version 4.
   17 déc. 2026 (carte « Choisir le prénom de la sorcière inventée ») : elle s'appelle Maëlle. Les clés internes (flavie, envA)
   gardent leur ancien nom pour ne pas casser les lectures en cours. */
(function(){
const F=st=>st.f;
const sac=(k,n)=>st=>{const S=F(st).sac||(F(st).sac={});S[k]=(S[k]||0)+(n||1)};
const a=k=>st=>(F(st).sac||{})[k]>0;
const blesse=n=>st=>{F(st).end=(F(st).end||0)-n};
const plus=n=>st=>{F(st).flavie=(F(st).flavie||0)+n};
const soigne=n=>st=>{F(st).end=Math.min(F(st).endMax||99,(F(st).end||0)+n)};
const et=(...fs)=>st=>{for(const f of fs)typeof f==='function'?f(st):Object.assign(F(st),f)};/* plusieurs marques à la fois */
const basPlus=st=>{F(st).bas=(F(st).bas||0)+1};
/* v7 : les deux envies, de 0 à 5. envA : celle de Maëlle ; envV : la vôtre. Le texte les lit, l'écran les montre. */
const env=(k,n)=>st=>{F(st)[k]=Math.max(0,Math.min(5,(F(st)[k]||0)+n))};
const eA=n=>env('envA',n),eV=n=>env('envV',n);
window.LIVRE_FALARDEAU={adulte:true,
  id:'CIT',
  titre:'Saint-David-de-Falardeau',
  sousTitre:'la Sorcière des ruines',
  poles:{plus:'Mémoire',moins:'Oubli'},
  factions:{plus:'Glace',moins:'Feu'},
  couverture:'img/zones/CIT.webp',
  depart:{flavie:0,envA:1,envV:2},
  /* v4 : feuille d'aventure tirée aux dés au début du livre (Habileté 1 dé + 6, Endurance 2 dés + 12, Chance 1 dé + 6) */
  feuille:{sac:{lanterne:1,galette:1},repos:3},
  objets:{lanterne:{nom:'lanterne'},galette:{nom:'galette',soin:3,verbe:'Manger'},vin:{nom:'vin d\'épices',soin:5,verbe:'Boire'},fer:{nom:'fer à cheval porte-bonheur'},caillou:{nom:'caillou tiède du troll'},lettre:{nom:'lettre de l\'empereur'},pierre:{nom:'pierre dorée d\'Maëlle'},bague:{nom:'bague de l\'impératrice'},corde:{nom:'corde'}},
  garde:[
    `Vous, c'est vous : votre veste rouge, vos lunettes, un cœur tendre sous une armure de regrets. Et Mia, votre chienne, qui trotte devant.`,
    `Votre quête : retrouver Maëlle, la Sorcière des ruines, dont le rire fait fondre la neige et dont la colère fait trembler les sapins.`,
    `Vous connaissez quatre sorts de trois lettres. ZAP, un éclair de désir (en combat : 4 de dégâts, pour 2 d'Endurance). FEU, une chaleur soudaine, joues rouges garanties. LUM, une lueur au bout des doigts. Et BAS, le sort de Basile, du nom du vieux mage bavard qui l'inventa : une voix qui sait tout, qui vous souffle la réponse parfaite, puis qui répète tout ce qu'elle a vu et entendu, très fort, à toute la vallée. Celui-là est interdit : Maëlle vous l'a défendu le jour où tout le village a entendu ce qu'elle vous avait murmuré à l'oreille. « Plus jamais. Même si t'en as très envie. »`,
    `Votre feuille d'aventure se tire aux dés : Habileté (votre adresse et votre charme), Endurance (votre cœur et votre corps : à zéro, vous êtes mort), Chance (on la teste avec deux dés ; chaque test l'use un peu). Les sorts coûtent de l'Endurance. Ce que vous trouvez va dans votre sac.`,
    `Sept chapitres. Au bout de chacun, selon que vous avez choisi le cœur ou l'orgueil, Saint-David-de-Falardeau monte d'un cran vers la Mémoire ou descend d'un cran vers l'Oubli. On peut mourir. Alors on perd tout, et on recommence.`,
    `18+ : ce livre est réservé aux adultes. Il contient des scènes de sexe entre adultes, écrites sans détour. La Sorcière est un personnage inventé.`
  ],
  /* 14 déc. 2026 : introduction écrite par l'utilisateur lui-même, gardée telle quelle (orthographe et ponctuation seulement) */
  intro:{img:'img/zones/DON045.webp',auteur:'Introduction de l\'auteur',texte:[
    `Il pénétrait en cette sombre contrée qu'on appelait Saint-David-de-Falardeau. Sombre site, proche d'une ancienne ruine, d'une vieille cathédrale. Cette cloche lugubre, enfoncée dans cette montagne encore plus lugubre.`,
    `Oh mon Dieu. Ma chienne, Mia, sent quelque chose. Il y a quelque chose en ces lieux. Une puissance.`,
    `Je m'en vais la trouver. Je dois retrouver Mia.`]},
  legendes:{couple:'Le portrait du couple impérial',flavie:'Maëlle',mia:'Mia',forgeron:'Le vieux forgeron',colporteuse:'La vieille colporteuse',aubergiste:'Daria, l\'aubergiste'},
  img:{mia:'img/zones/portraits/CIT-mia.webp',forgeron:'img/zones/portraits/CIT-passeur.webp',colporteuse:'img/zones/portraits/CIT-conteuse.webp',couple:'img/zones/CIT-tableau-imperial.webp',flavie:'img/zones/portraits/CIT-flavie.webp',aubergiste:'img/zones/portraits/CIT-daria.webp'},
  chapitres:[

  /* ======================= PROLOGUE : LA TENTE (scène et choix écrits par l'utilisateur) =======================
     « Ensuite, je tombe sur la belle et souriante Maëlle. En lieu improbable au pied des ruines. Dans une tente de prospecteur.
     Elle y faisait des fouilles. Choix : l'attaquer, lui parler, la séduire. » Pas d'effet sur le niveau. */
  {prologue:true,titre:'La tente',img:'img/zones/portraits/CIT-flavie.webp',legende:'Maëlle',debut:'tente',scenes:{
    tente:{texte:[
      `Ensuite, je tombe sur la belle et souriante Maëlle. En lieu improbable, au pied des ruines : dans une tente de prospecteur. Elle y faisait des fouilles.`,
      `Une lanterne, des pelles, des caisses pleines de pierres sculptées. Elle essuie ses mains sur sa jupe de toile et vous regarde, sans peur, avec un sourire en coin. Une tresse noire où court une mèche blanche, une plume de harfang piquée dans les cheveux, des taches de son plein le nez, des yeux verts qui ne cillent pas.`],
     choix:[
      {t:`L'attaquer.`,va:'attaque'},
      {t:`Lui parler.`,va:'parler'},
      {t:`La séduire.`,va:'seduire'}]},
    attaque:{f:{arbalete:1},texte:[
      `Vous vous jetez sur elle. Maëlle ne crie pas. Elle recule d'un pas, et quand vous relevez la tête, une arbalète de prospecteur vous vise entre les deux yeux.`,
      `« Mauvaise idée », dit-elle doucement, sans perdre son sourire. « Les gens qui montent seuls dans ces ruines cherchent toujours quelque chose. Vous, vous cherchez quoi ? »`],
     choix:[
      {t:`Lui arracher l'arbalète.`,va:'carreau'},
      {t:`Lever les mains et dire la vérité : vous cherchez votre chienne.`,va:'f_pardon'},
      {t:`Mentir : vous êtes un chevalier de l'Empereur, en mission.`,va:'mensonge'}]},
    carreau:{mort:true,texte:[`Le carreau part avant que vos doigts touchent le bois. Maëlle soupire, range l'arbalète et reprend ses fouilles. Le soir, elle note dans son carnet : « Un homme en rouge. Pressé. Dommage, il avait de beaux yeux. »`]},
    mensonge:{texte:[
      `Maëlle éclate de rire. « Un chevalier, en veste rouge, sans cheval et sans épée ? » Elle baisse quand même l'arbalète.`,
      `« Si vous êtes chevalier, je suis impératrice. La porte est là. »`],
     choix:[
      {t:`Partir sans rien dire.`,va:'f_partir'},
      {t:`Avouer le mensonge et vous excuser.`,va:'f_pardon'}]},
    f_partir:{fin:'suite',img:'mia',texte:[`Vous sortez dans le vent froid. Derrière vous, la lanterne s'éteint. Vous cherchez Mia toute la nuit et vous la trouvez à l'aube, roulée en boule au bord d'une source chaude, entre les pierres de la cathédrale. Elle remue la queue. Vous, vous pensez à la femme de la tente, et vous ne savez pas pourquoi.`],f:plus(-1)},
    f_pardon:{fin:'suite',img:'mia',texte:[
      `Maëlle vous regarde longtemps. Puis elle baisse l'arbalète. « Une chienne noire et blanche ? Elle est passée ce matin. Elle a volé un os dans ma marmite et filé vers la source chaude. »`,
      `Vous y trouvez Mia, endormie dans la vapeur. En repartant, vous vous retournez. Maëlle vous regarde depuis la tente. Elle ne sourit pas. Elle ne vous chasse pas non plus.`]},
    parler:{texte:[
      `Maëlle vous fait asseoir sur une caisse. « Ici, il y a mille ans, un empereur et une impératrice ont bâti une cathédrale et fondu une cloche si grande qu'elle s'est enfoncée dans la montagne. On dit qu'ils ont caché leur plus beau sort quelque part dans les pierres. Moi, je le cherche. »`,
      `Elle sourit. « En bas, ils m'appellent la Sorcière. Ça me va. »`],
     choix:[
      {t:`Lui demander si elle a vu Mia, votre chienne.`,va:'f_mia'},
      {t:`Lui proposer de l'aider à creuser une heure.`,va:'creuser'},
      {t:`Lui demander pourquoi on l'appelle la Sorcière.`,va:'sorc'},
      {t:`Glisser dans votre poche une petite pierre dorée, pendant qu'elle a le dos tourné.`,va:'vol'}]},
    sorc:{texte:[
      `Maëlle lève un doigt. Une petite flamme bleue s'y allume, danse, et s'éteint. « Pour ça. Et parce que je vis seule, que je lis, et que je dis ce que je pense. En bas, ça suffit. »`,
      `Vous levez un doigt à votre tour. Une lueur y tremble : LUM. Elle hausse un sourcil. « Tiens. Un confrère. T'en connais combien ? »`],
     choix:[
      {t:`« Quatre. Dont un que je ne devrais jamais lancer : il répète tout, à tout le monde. »`,va:'f_sorc'},
      {t:`« Des centaines. Je suis un très grand mage. »`,va:'f_vantard'},
      {t:`Changer de sujet : a-t-elle vu Mia, votre chienne ?`,va:'f_mia'}]},
    f_sorc:{fin:'suite',img:'mia',f:et(plus(1),{basDit:1}),texte:[`« Un sort qui répète tout ? » Maëlle fait la grimace. « Lance jamais ça près de moi. J'ai assez du village qui jase. » Vous promettez. Elle vous regarde un moment, comme on regarde une pierre qu'on vient de déterrer et qui vaut peut-être quelque chose. « Ta chienne dort dans la source chaude, derrière. Reviens me montrer les trois autres. »`]},
    f_vantard:{fin:'suite',img:'mia',f:plus(-1),texte:[`Maëlle vous regarde par-dessus sa tasse. « Des centaines. Montre. » Vous lancez FEU. Vos joues deviennent rouges, et rien d'autre. Elle rit si fort qu'elle renverse son thé. « Quatre, donc. À peu près. » Dehors, Mia aboie du côté de la source chaude. Vous allez la chercher, les oreilles encore chaudes.`]},
    f_mia:{fin:'suite',img:'mia',texte:[`« Noire et blanche, avec un foulard ? » Maëlle rit. « Elle dort dans ma source chaude depuis ce matin. Elle a meilleur goût que la plupart des hommes. » Elle vous y conduit. Mia vous saute dessus. Maëlle vous donne une galette pour la route. « Revenez quand vous voulez. Pas trop vite, quand même. »`],f:st=>{plus(1)(st);sac('galette')(st)}},
    creuser:{img:'couple',f:{tableau:1},texte:[
      `Vous creusez à côté d'elle, dans la poussière de la cathédrale. Sous une dalle, votre pelle dégage un vieux tableau, noirci par les siècles : un empereur et une impératrice, joue contre joue.`,
      `Maëlle l'essuie de sa manche et s'arrête net. L'empereur porte vos lunettes. L'impératrice a son visage à elle. Elle rit, un peu trop fort. « Le hasard. »`,
      `Derrière vous, un aboiement : Mia sort de la vapeur d'une source chaude, toute contente d'elle.`],
     choix:[
      {t:`Dire à Maëlle que le hasard fait bien les choses.`,va:'f_creuser'},
      {t:`Ne rien dire, prendre Mia et partir : ce tableau vous fait peur.`,va:'f_tableau'}]},
    f_tableau:{fin:'suite',img:'mia',f:plus(-1),texte:[`Vous prenez Mia sous le bras et vous partez sans vous retourner. Un empereur avec vos lunettes, une impératrice avec son visage : ce n'est pas le genre de hasard qu'on aime croiser la nuit, dans des ruines. Maëlle vous regarde descendre, le tableau serré contre elle. Vous y pensez tout le long du chemin. Vous y pensez encore le lendemain.`]},
    f_creuser:{fin:'suite',img:'couple',texte:[`Maëlle vous regarde par-dessus le tableau. « T'es pas mal effronté, toi. » Elle le tutoie, le tableau, ou vous, vous ne savez pas. Elle l'accroche dans sa tente. Vous redescendez avec Mia, et vous remontez le lendemain. Et le surlendemain.`],f:plus(2)},
    vol:{texte:[
      `Vous glissez la pierre dans votre manche. Elle est froide, lourde pour sa taille, gravée d'un petit soleil. En bas, une pierre pareille nourrit un homme tout un mois.`,
      `Maëlle se retourne, une tasse dans chaque main. Elle voit la caisse ouverte. Elle voit votre manche. Elle ne crie pas. Elle a l'habitude : les hommes qui montent jusqu'ici redescendent rarement les mains vides.`],
     choix:[
      {t:`Rendre la pierre et avouer.`,va:'f_rendre'},
      {t:`Nier.`,va:'f_nier'},
      {t:`Vous enfuir avec.`,va:'f_fuite',test:'cha',rate:'fuite'}]},
    fuite:{mort:true,texte:[`Les ruines la nuit ne pardonnent pas. Vous courez entre les pierres, une dalle bascule, et vous tombez dans la crypte de la vieille cathédrale. Là-haut, la cloche ne sonne pas pour vous.`]},
    f_fuite:{fin:'suite',img:'mia',texte:[`Une dalle bascule sous votre pied, vous sautez, vous roulez, vous vous relevez. Vous avez réussi. Vous trouvez Mia près d'une source chaude, et vous redescendez en courant, la pierre dorée dans la poche et le cœur pas fier.`],f:et(plus(-2),sac('pierre'))},
    f_rendre:{fin:'suite',img:'mia',texte:[`Maëlle reprend la pierre sans un mot. Puis elle vous tend quand même la tasse. « Au moins, vous savez rendre. Votre chienne dort dans la source chaude, derrière. » Elle ne sourit plus, mais elle vous regarde partir.`]},
    f_nier:{fin:'suite',img:'mia',texte:[`« Comme vous voudrez. » Maëlle ne vous dit pas où est Mia. Vous la cherchez une heure dans le froid, avant de l'entendre aboyer près d'une source chaude. La pierre dorée pèse lourd dans votre poche.`],f:et(plus(-2),sac('pierre'))},
    seduire:{texte:[
      `Vous lui faites votre plus beau sourire, celui des grands jours. Maëlle hausse un sourcil. Puis elle rit, franchement.`,
      `« Ça fait trois semaines que je ne parle qu'à des pierres. Assieds-toi, beau parleur. » Elle sort une gourde de vin d'épices et deux tasses. Le feu crépite. Elle est drôle, vive, et elle a de très beaux yeux. Au bout d'un moment, elle penche la tête. « Tu me charmes pour quelque chose. Quoi ? »`],
     choix:[
      {t:`Avouer : vous cherchez votre chienne, et vous aviez peur qu'elle vous chasse.`,va:'f_vrai'},
      {t:`Continuer le jeu : « Pour tes beaux yeux, rien d'autre. »`,va:'nuit'},
      {t:`Profiter qu'elle a bu pour fouiller ses caisses.`,va:'fouiller'}]},
    f_vrai:{fin:'suite',img:'mia',texte:[`Maëlle rit encore, mais autrement. « Enfin un homme honnête. » Elle vous mène à la source chaude, où Mia dort dans la vapeur. Puis elle vous embrasse sur la joue. « Reviens. Et reviens honnête. » Vous revenez. Souvent.`],f:plus(2)},
    nuit:{texte:[`La nuit passe vite, près du feu. Au matin, Maëlle est déjà partie fouiller. Sur votre veste, un petit mot : « Ta chienne dort dans la source, derrière. Merci pour la soirée. » Votre bourse est plus légère.`],
     choix:[
      {t:`Lui courir après pour récupérer votre argent.`,va:'f_courir'},
      {t:`Laisser faire : vous aviez menti aussi, à votre façon.`,va:'f_laisser'}]},
    f_courir:{fin:'suite',img:'mia',texte:[`Vous ne la retrouvez pas dans les ruines. Elle connaît chaque pierre, vous aucune. Vous récupérez Mia et vous redescendez, plus pauvre et un peu vexé.`],f:plus(-1)},
    f_laisser:{fin:'suite',img:'mia',texte:[`Vous riez tout seul. Elle a pris deux pièces. Vous lui aviez pris une soirée sous un faux sourire. Vous êtes quittes. Vous récupérez Mia. Le lendemain, vous remontez quand même lui rendre sa gourde.`],f:plus(1)},
    fouiller:{texte:[
      `Pendant qu'elle chantonne près du feu, vous soulevez le couvercle d'une caisse. Pas d'or. Des pierres sculptées, emmaillotées dans de la toile comme des enfants, chacune avec une écorce attachée, de son écriture : où, quand, à quelle profondeur. Trois semaines de travail, seule, les mains gercées.`,
      `Derrière vous, elle ne chantonne plus.`],
     choix:[
      {t:`Vous excuser et partir.`,va:'f_fouiller'},
      {t:`Dire la vérité : vous cherchiez de l'or, et il n'y en a pas.`,va:'f_or'},
      {t:`La menacer pour qu'elle se taise.`,va:'menace'}]},
    f_or:{fin:'suite',img:'mia',f:{doigts:1},texte:[
      `« De l'or. » Elle a un petit rire sec. « Ils cherchent tous de l'or. Le dernier m'a cassé deux doigts pour savoir où je le cachais. » Elle vous montre sa main gauche : l'annulaire est resté croche. « Y en a pas. Y a mille ans de pierres, pis moi. »`,
      `Elle vous regarde refermer la caisse, doucement, comme on borde quelqu'un. « Au moins, toi, tu le dis. Ta chienne est à la source chaude, derrière. Va-t'en. » Vous vous en allez. Vous pensez à ses doigts tout le long du chemin.`]},
    menace:{mort:true,texte:[`Vous faites un pas vers elle, la voix dure. Maëlle ne recule pas. Sa main sort de sous la couverture avec une arbalète de prospecteur. « J'ai fouillé des tombeaux d'empereurs, mon beau. Tu me fais pas peur. » Le carreau part. Le soir, elle note dans son carnet : « Un beau parleur. Voleur, en plus. Dommage. »`]},
    f_fouiller:{fin:'suite',img:'mia',texte:[`Maëlle vous montre la sortie, sans colère, ce qui est pire. Dehors, vous entendez Mia aboyer du côté de la source chaude. Vous la récupérez et vous redescendez seul.`],f:plus(-1)}
  }},

  /* ======================= LA SAISON : LE JEU DES TROIS SOIRS (hors niveau) =======================
     15 déc. 2026, utilisateur : « un vrai jeu de séduction », « je veux sentir nos envies », « dans le texte », « sans édulcorants ».
     La règle de Maëlle : trois soirs, une chose vraie chacun, et personne ne touche personne avant qu'elle lève la règle.
     Marque laissée au chapitre 1 : c0 (jeu, gagne, fuir, triche, fier). */
  {interlude:true,nom:'La saison',envies:true,titre:'Le jeu des trois soirs',img:'img/zones/portraits/CIT-flavie.webp',legende:'Maëlle',debut:'retour',scenes:{
    retour:{texte:[
      st=>`Le lendemain matin, Mia n'est plus au pied de votre lit. Ses traces montent vers les ruines : elle a choisi sa source chaude, ou sa sorcière. Vous montez la chercher. Le surlendemain aussi. Au bout d'une semaine, vous ne faites plus semblant : ce n'est pas pour la chienne que vous montez. ${F(st).flavie>0?`Maëlle ne fait plus semblant d'être surprise.`:`Maëlle vous regarde arriver sans sourire. Elle ne vous chasse pas.`}`,
      `Elle vous met une pelle dans les mains. « Si tu montes, tu creuses. » Vous creusez à côté d'elle, dans le chœur de la cathédrale. Elle a relevé ses manches. Elle a des avant-bras de femme qui travaille, bruns, griffés par la pierre. Malgré le froid, une goutte de sueur descend de sa nuque et disparaît dans son col.`,
      `Vous regardez cette goutte plus longtemps qu'il ne faudrait. Vous avez envie de la suivre avec la bouche. C'est aussi simple et aussi bête que ça.`],
     choix:[
      {t:`Ôter votre veste et creuser dur, sans un mot. La laisser vous regarder, si elle veut.`,va:'creuse'},
      {t:`La regarder franchement, jusqu'à ce qu'elle s'en aperçoive.`,va:'regard',f:eV(1)},
      {t:`Planter la pelle et le lui dire : « J'ai envie de toi. »`,va:'direct',f:eV(1)}]},
    creuse:{f:eA(1),texte:[
      `Vous ôtez votre veste rouge. Vous creusez une heure, en chemise, dans le froid, et la chemise vous colle au dos. Quand vous vous redressez, elle a cessé de travailler. Appuyée sur sa pelle, elle vous regarde : vos épaules, vos mains, votre gorge où le sang bat. Elle ne détourne pas les yeux assez vite.`,
      `« Quoi ? » dit-elle. « Je regarde si tu creuses droit. » Vous ne creusez pas droit. Elle a les joues rouges, et ce n'est pas le froid. Elle passe la langue sur sa lèvre, une fois, sans s'en rendre compte.`],
     choix:[
      {t:`« C'est pas le trou que tu regardais. »`,va:'regle'},
      {t:`Ne rien dire. Remettre votre veste lentement, bouton par bouton, sans la quitter des yeux.`,va:'regle',f:eV(1)}]},
    regard:{texte:[
      `Elle sent votre regard comme on sent une main. Elle se retourne, lentement. « T'as fini ? » « Non. »`,
      `Elle soutient vos yeux. Longtemps. Puis elle fait une chose que vous n'attendiez pas : elle vous regarde, elle aussi, de la tête aux bottes, sans se gêner, comme on jauge un cheval ou un homme. Elle s'arrête sur vos mains. Sur votre bouche. Plus bas, une seconde, sans honte. « Correct », dit-elle. Vous avez chaud jusqu'aux oreilles, et pas seulement là.`],
     choix:[
      {t:`« Correct ? C'est tout ? »`,va:'regle',f:eA(1)},
      {t:`Reprendre la pelle, parce que vos mains ont besoin de tenir quelque chose.`,va:'regle'}]},
    direct:{f:eA(1),texte:[
      st=>`Elle plante sa pelle à son tour. « Je le sais. Ça se voit d'en bas de la côte. » Elle s'essuie le front du poignet. « Le dernier qui a eu envie de moi avait aussi envie de mes caisses. Il m'a cassé deux doigts. » Elle vous montre sa main gauche${F(st).doigts?`, que vous connaissez déjà`:` : l'annulaire est resté croche`}.`,
      `Elle fait un pas vers vous. Un seul. Elle sent la fumée, la laine mouillée et la femme. « Moi aussi, j'ai envie. Ça fait trois semaines que je parle à des pierres pis six hivers que je dors seule. J'ai envie à m'en réveiller la nuit. Flatte-toi pas : c'est peut-être juste la faim. » Ses yeux descendent sur votre bouche et y restent. « Ou peut-être pas. On va le savoir. »`],
     choix:[
      {t:`« Comment on le sait ? »`,va:'regle'},
      {t:`Franchir le dernier pas et l'embrasser.`,va:'triche0'}]},
    regle:{texte:[
      `Le soir tombe. Elle allume la lanterne, remplit deux tasses et s'assoit en face de vous sur une caisse, les genoux écartés comme un homme, les coudes dessus.`,
      `« Je vais te dire ce qu'on va faire. Trois soirs. Tu montes, on mange, pis chacun dit à l'autre une chose vraie. Une vraie : une qui coûte. Pis personne touche à personne. Ni toi, ni moi. Pas une main, pas un genou. Le troisième soir, si on en a encore envie tous les deux, c'est moi qui lève la règle. Si tu triches, tu redescends pis tu remontes pas. »`,
      `Elle boit une gorgée. « J'ai envie de toi, je te le cacherai pas. Mais j'ai déjà eu envie d'hommes que j'aurais dû laisser en bas. Astheure, je regarde avant. »`],
     choix:[
      {t:`« Trois soirs. Correct. »`,va:'soir1'},
      {t:`« Pis si c'est toi qui triches ? »`,va:'regle2'},
      {t:`« Trois soirs ? T'es pas sérieuse. » La prendre par la taille.`,va:'triche0'}]},
    regle2:{texte:[`Elle sourit pour la première fois de la journée, lentement, et ce sourire vous descend droit dans le ventre. « Si c'est moi qui triche, t'auras gagné. » Elle se penche par-dessus la caisse, assez près pour que vous sentiez son souffle, pas assez pour que ce soit toucher. « Essaye de me faire tricher. C'est ça, le jeu. Moi, je vais essayer fort. »`],
     choix:[
      {t:`« Tu vas perdre. »`,va:'soir1',f:{defi:1}},
      {t:`« J'ai déjà perdu. Mais je vais jouer pareil. »`,va:'soir1',f:et(eA(1),{defi:1})}]},
    triche0:{texte:[
      `Votre main n'a pas fini de se poser. Quelque chose de froid vous touche la gorge : la pointe de son couteau à dégager les pierres. Elle n'a pas reculé d'un pouce. Elle n'a pas peur. Elle est déçue, et c'est pire.`,
      `« J'ai pas dit non. J'ai dit : à ma manière. » La lame ne tremble pas. Sa voix, un peu. « J'en ai envie, maudit. Enlève ta main pareil. »`],
     choix:[
      {t:`Enlever votre main. Reculer d'un pas. « À ta manière. Dis-moi comment. »`,va:'regle',f:et(eA(-1),plus(-1),{triche:1})},
      {t:`Serrer plus fort : vous êtes plus fort qu'elle, et elle a dit qu'elle en avait envie.`,va:'force'}]},
    force:{mort:true,titreMort:'Elle avait dit : à ma manière',texte:[`Vous serrez. C'est la dernière chose que vous décidez. Elle dit un mot de trois lettres que vous ne connaissez pas, et tout le froid des ruines entre en vous par ses mains. Elle vous regarde tomber sans plaisir. Le soir, elle note dans son carnet : « Encore un qui n'écoutait pas. » Elle garde la chienne.`]},

    soir1:{texte:[
      `Premier soir. Une soupe de lièvre, du pain noir, du vin d'épices. La tente est petite : la table est une caisse, et vos genoux sont à un pouce des siens. Un pouce. Vous n'avez jamais autant pensé à un pouce de votre vie.`,
      `Elle mange avec appétit. Elle se lèche le pouce. Elle vous voit la regarder se lécher le pouce, et elle le refait, plus lentement, en vous regardant dans les yeux. « Une chose vraie », dit-elle. « Toi d'abord. »`],
     choix:[
      {t:`« J'ai peur de finir tout seul, à avoir raison. »`,va:'vraiPeur'},
      {t:`« Depuis ce matin, je pense à ta nuque. À ce que ça goûte, là, sous tes cheveux. »`,va:'vraiNuque',f:eV(1)},
      {t:`Mentir pour l'impressionner : « J'ai déjà tué un ours à mains nues. »`,va:'menti'},
      {t:`Lancer BAS, tout bas, dans votre tasse : la voix saura ce qu'elle veut entendre.`,va:'bas',cout:1}]},
    vraiPeur:{f:et(eA(1),{morsure:1}),texte:[
      `Elle arrête de mâcher. Elle vous regarde comme elle regarde une pierre qu'elle vient de sortir de terre, en cherchant la fêlure. « Ça, c'est vrai. Ça se sent. » Elle pose sa cuillère. « À moi. »`,
      `« Tantôt, quand t'as forcé sur la pelle, j'ai eu envie de te mordre. Là. » Elle montre l'endroit, sur elle : entre le cou et l'épaule. « Pas fort. Juste assez pour que ça marque, pis que tu le sentes encore le lendemain en mettant ta chemise. » Elle reprend sa cuillère. « Ça m'a mise en maudit, d'avoir envie de ça. »`,
      `Vous avez la bouche sèche, et le sang qui cogne plus bas.`],
     choix:[{t:`Finir votre soupe. Essayer.`,va:'genou'}]},
    vraiNuque:{f:eA(1),texte:[
      `Elle ne rit pas. Elle porte la main à sa nuque, sans y penser, exactement là. Puis elle s'en aperçoit et elle la retire, fâchée contre sa main. « T'es pas gêné. » Sa voix a baissé d'un ton. « Ça goûte la poussière pis la sueur. Ça fait trois semaines. » « Je sais. C'est ça que je veux. »`,
      `Elle avale sa salive. Vous le voyez. « À moi. Tes mains. Je les ai regardées tenir la pelle toute la journée. Je me suis demandé ce qu'elles savent faire d'autre. Si elles sont pressées ou patientes. » Elle fait tourner le vin dans sa tasse. « J'aime mieux patientes. Mais des soirs, pressées, c'est en plein ce qu'il me faut. Je me suis demandé ça longtemps. J'ai manqué trois coups de pelle. »`],
     choix:[{t:`Poser vos mains à plat sur la caisse, bien en vue. Les lui laisser regarder.`,va:'genou'}]},
    menti:{texte:[
      `« À mains nues. » Elle hoche la tête, sérieuse. Elle tend la main vers votre poignet et s'arrête à un cheveu de votre peau : la règle. « Montre tes mains. » Vous les montrez. Des mains d'homme qui écrit, qui selle une jument. Pas une cicatrice.`,
      `« J'ai dit : vraie. » Elle n'est pas fâchée. Elle est fatiguée. « Tous ceux qui montent ici me racontent un ours. Je veux pas un tueur d'ours. Je veux savoir qui embarque dans mon lit. » Elle vous montre la toile. « Tu dors dehors, devant la tente, avec ta chienne. C'est ton gage. Demain, tu recommences, pis tu me dis une affaire vraie. »`],
     choix:[
      {t:`Prendre votre gage, et dormir dans la neige.`,va:'gage',f:et(eA(-1),blesse(2))},
      {t:`Vous lever, vexé, et redescendre pour de bon.`,va:'f_fier'}]},
    gage:{texte:[
      `Vous vous couchez dans la neige, contre la toile, Mia roulée sur vos pieds. Vous entendez tout : la peau d'ours qu'elle tire sur elle, la laine qu'elle enlève, son souffle. Elle ne dort pas non plus. Elle se retourne. Elle se retourne encore.`,
      `Vers minuit, sa voix, à un pied de votre oreille, de l'autre côté de la toile : « As-tu froid ? » « Oui. » « Bon. » Un silence. Puis, plus bas : « Moi, j'ai chaud. C'est de ta faute. J'ai chaud partout pis je peux rien faire avec. Endure, toi aussi. » (Vous perdez 2 points d'Endurance.)`],
     choix:[{t:`Endurer. Sourire dans le noir comme un imbécile.`,va:'soir2',f:et(eA(1),eV(1),{dehors:1})}]},
    bas:{f:et(basPlus,{basDit:1,basVillage:1}),texte:[
      `La voix de Basile vous souffle une phrase. Vous la dites. Elle est parfaite : Maëlle pose sa cuillère, se penche jusqu'à votre oreille, et elle vous dit, tout bas, dans un souffle chaud, ce dont elle a envie. Les mots exacts. Vous en avez le poil des bras qui lève.`,
      `Puis la voix, qui ne sait pas se taire, répète. Très fort. Au-dessus des ruines, de la côte et de tous les toits de Saint-David-de-Falardeau : « ELLE A DIT QU'ELLE VEUT QUE TU LA PRENNES CONTRE LA GROSSE PIERRE DU CHŒUR, PIS QUE TU PRENNES TON TEMPS ! » En bas, les chandelles s'allument une à une.`,
      `Maëlle est blanche. Puis rouge. « C'est quoi, ça ? » Vous expliquez. Elle vous écoute jusqu'au bout, les mâchoires serrées. « Plus jamais. Même si t'en as très envie. » Elle se rassoit. « Ce que j'ai dit, je l'ai dit. Astheure tout le village le sait, ça fait que toi aussi. Mais c'était de la triche. Ton gage : tu descends à soir, à pied, pis tu passes devant l'auberge la tête haute. »`],
     choix:[{t:`Descendre. Passer devant l'auberge. Daria vous salue avec une louche.`,va:'soir2',f:et(plus(-1),eV(1),{triche:1})}]},
    genou:{texte:[
      `Sous la caisse, son genou touche le vôtre. Ce n'est pas un accident : il reste. La chaleur de sa jambe traverse deux épaisseurs de laine. Elle continue de manger comme si de rien n'était. Seulement, elle ne mâche plus.`,
      `La règle dit : personne ne touche personne. Pas un genou.`],
     choix:[
      {t:`« Ton genou. Tu triches. »`,va:'genouDit'},
      {t:`Ne pas bouger. Ne rien dire. Endurer.`,va:'genouReste'},
      {t:`Appuyer votre genou contre le sien, plus fort.`,va:'genouPousse'}]},
    genouDit:{f:et(eA(1),{point:1}),texte:[`« Les genoux, ça compte pas. » « T'as dit : pas un genou. » Elle retire sa jambe, lentement, et vous regrettez tout de suite d'avoir eu raison. Votre genou a froid. « Correct. Un point pour toi. » Ses yeux brillent : elle aime ça, perdre un point. « T'es dur à faire tricher. J'aime ça. Ça va être long. » Elle le dit comme on dit : ça va être bon.`],
     choix:[{t:`Redescendre, les jambes molles. Deuxième soir demain.`,va:'soir2'}]},
    genouReste:{f:et(eA(1),eV(1)),texte:[`Vous restez là une heure, le genou en feu, à parler de pierres et d'empereurs sans savoir ce que vous dites. Elle non plus. À un moment, elle perd le fil au milieu d'une phrase, elle regarde votre bouche, et elle recommence la phrase du début. C'est la plus longue conversation de votre vie, et la meilleure. Quand vous vous levez, vous avez les jambes molles. Elle aussi : elle se rattrape au mât de la tente.`],
     choix:[{t:`Redescendre dans le froid, qui fait du bien. Deuxième soir demain.`,va:'soir2'}]},
    genouPousse:{f:et(eA(1),eV(1)),texte:[
      `Elle s'arrête de manger. Elle respire par la bouche. Une seconde, deux : vous sentez qu'elle pousse, elle aussi, sa cuisse contre la vôtre, de tout son poids. Ses doigts blanchissent sur la cuillère.`,
      `Puis elle se lève d'un coup et renverse sa tasse. « Dehors. Tu reviens demain. » Elle n'est pas fâchée. Elle a la voix rauque et les yeux noirs. « Dehors, avant que ce soit moi qui triche. Je suis pas loin. Je te le dis : je suis vraiment pas loin. »`],
     choix:[{t:`Sortir, à reculons, en la regardant. Deuxième soir demain.`,va:'soir2'}]},

    soir2:{texte:[
      st=>`Deuxième soir. ${F(st).basVillage?`En bas, le boulanger vous a regardé avec respect et Daria avec pitié. `:F(st).dehors?`Vous avez encore de la neige dans le col. `:``}Elle vous attend dehors, une couverture sur le bras. « À soir, on se lave. Je pue, pis toi aussi. » La source chaude fume entre les pierres. « Chacun son tour. L'autre tourne le dos. C'est la règle. » Elle défait sa ceinture en parlant. « Vire-toi. »`,
      `Vous vous tournez vers le mur de la nef. Derrière vous : la laine qui tombe sur la pierre. Une botte, puis l'autre. Le petit cri qu'elle retient en entrant dans l'eau trop chaude. Puis un long soupir, du fond du ventre, qui n'était pas pour vous et que vous prenez quand même.`,
      `Vous regardez un mur. Vous n'avez jamais autant vu avec vos oreilles. Elle est nue à dix pas, et vous êtes dur comme le manche de votre pelle.`],
     choix:[
      {t:`Garder les yeux sur le mur.`,va:'dos',si:st=>(F(st).envV||0)<3},
      {t:`Garder les yeux sur le mur. Ça vous demande tout ce que vous avez.`,va:'dos',si:st=>(F(st).envV||0)>=3,test:'hab',rate:'regarde'},
      {t:`Lui parler, le dos tourné : lui dire ce que vous entendez.`,va:'oreilles'},
      {t:`Vous retourner.`,va:'regarde'}]},
    dos:{f:et(eA(1),eV(1)),texte:[
      `Vous ne vous retournez pas. Vous comptez les pierres du mur. Il y en a deux cent douze. « T'as pas regardé. » Elle a l'air presque vexée. « Pas une fois ? » « Pas une fois. » « Maudit. »`,
      `Elle sort de l'eau : vous entendez l'eau couler d'elle, longtemps. Ses pieds nus sur la pierre. Elle passe derrière vous, tout près, sans vous toucher. Habillée ou pas, vous ne le saurez jamais. Vous sentez la chaleur de sa peau mouillée dans votre dos, à travers votre chemise, et sa bouche à un doigt de votre oreille : « À ton tour. Moi, je te promets rien. »`],
     choix:[{t:`Vous déshabiller. Entrer dans l'eau.`,va:'tonTour'}]},
    oreilles:{f:eA(1),texte:[
      `« Je t'entends. » « Ah oui ? Qu'est-ce que t'entends ? » « L'eau qui monte. Aux genoux. Aux cuisses. Là, t'as arrêté de respirer une seconde. » Un silence. Puis : « Continue. »`,
      `Vous continuez. Vous lui décrivez son propre bain, le dos tourné, d'une voix que vous ne reconnaissez pas : l'eau sur son ventre, sur ses seins, ses mains qui la lavent, par où elles passent. Vous dites aussi par où vous passeriez, vous. Elle ne dit plus rien. Vous entendez seulement l'eau bouger, lentement, et sa respiration qui change.`,
      `Quand vous vous taisez, elle met du temps à retrouver sa voix. « C'est pas tricher, ça. » Elle tousse. « Mais c'est pas loin. Sors-moi de là avant que je fasse une niaiserie. Vire-toi pas. »`],
     choix:[{t:`Attendre qu'elle soit sortie. Puis, à votre tour.`,va:'tonTour'}]},
    regarde:{f:eV(1),texte:[
      `Vous vous retournez. Elle est dans l'eau jusqu'à la taille, de dos, les cheveux relevés à deux mains. La lanterne dessine sa colonne, le creux de ses reins, l'eau qui brille dessus, la rondeur d'un sein quand elle lève le bras. Vous avez le temps de voir ça. Vous ne l'oublierez pas.`,
      `Elle tourne la tête. Elle ne se cache pas, elle ne crie pas. Elle vous regarde la regarder, par-dessus son épaule, et elle laisse faire trois secondes de trop. « T'as triché. »`],
     choix:[
      {t:`« Oui. Pis je recommencerais. »`,va:'tonTour',f:et(eA(1),{vu:1,triche:1})},
      {t:`Mentir : « J'ai rien vu. »`,va:'f_renvoi'}]},
    tonTour:{texte:[
      `À votre tour. L'eau est brûlante. Elle vous monte aux cuisses, au ventre, et vous fermez les yeux.`,
      st=>F(st).vu?`« T'as vu. Astheure, c'est moi qui regarde. C'est ton gage. Pis toi, tu te vires pas. » Elle s'est assise sur une pierre, enroulée dans sa couverture, les cheveux mouillés, et elle vous regarde comme on regarde un spectacle qu'on a payé. Elle regarde tout. Elle prend son temps. Personne ne vous a jamais regardé comme ça. C'est gênant deux secondes. Après, ça ne l'est plus du tout : c'est une main qui ne touche pas.`:`Elle a tourné le dos, elle l'a juré. Mais sa lanterne est posée sur une pierre, et dans le cuivre poli vous voyez deux yeux. Elle triche. Elle regarde tout, depuis que vous avez ôté votre chemise. Elle se mord la lèvre.`],
     choix:[
      {t:`La prendre sur le fait : « Tu regardes. »`,va:'prise',si:st=>!F(st).vu},
      {t:`Ne rien dire. Prendre tout votre temps. La laisser regarder.`,va:'plait',si:st=>!F(st).vu,f:eV(1)},
      {t:`Soutenir son regard, et vous laver lentement.`,va:'plait',si:st=>F(st).vu,f:eA(1)},
      {t:`Lui demander si ça lui plaît.`,va:'plait',f:{demande:1}}]},
    prise:{f:et(eA(1),{point:1}),texte:[
      `« Oui. » Elle ne se retourne même pas. « Je regarde depuis ta chemise. Un point pour toi. » Puis, sans changer de ton : « T'es beau, mouillé. Je pensais pas. Avec tes lunettes, on dirait un clerc. Sans, on dirait un gars qui pourrait me virer à l'envers si je le laissais faire. »`,
      `Elle se tait un moment. « Je vais le laisser faire. Demain. Si tu tiens jusque-là. Moi, je sais pas si je tiens. »`],
     choix:[{t:`Sortir de l'eau, sans vous presser, puisqu'elle regarde.`,va:'soir3'}]},
    plait:{texte:[
      st=>F(st).demande?`« Oui. » Elle n'ajoute rien. Elle croise les jambes. Elle les décroise. « Oui, ça me plaît. Ça me plaît trop. J'ai les cuisses qui me tirent juste à te regarder. »`:`Vous prenez votre temps. Vous l'entendez respirer d'ici. À un moment, elle dit, pour elle-même, entre ses dents : « Maudit que j'ai envie. »`,
      `Elle se lève, et sa couverture glisse d'une épaule. Elle la rattrape trop tard, exprès ou pas. « Sors de là, rhabille-toi, pis descends. Vite. Demain, c'est le troisième soir. »`],
     choix:[{t:`Obéir. Descendre la côte sans sentir le froid.`,va:'soir3',f:eA(1)}]},

    soir3:{texte:[
      `Troisième soir. La neige tombe si dru que vous montez en suivant la queue de Mia. Quand vous entrez, Maëlle ferme la toile derrière vous et la lace jusqu'en bas. « Tu redescends pas à soir. Tu mourrais dans la côte. » Elle a dit ça sans vous regarder.`,
      `Une tente. Un feu. Une seule peau d'ours, parce qu'elle n'a jamais eu besoin de deux. « La règle tient jusqu'à ce que je la lève. » Elle s'allonge sous la peau, tout habillée, et elle la soulève de votre côté. « Embarque. Pis touche-moi pas. »`,
      st=>`Vous vous couchez. Entre vous, il y a la largeur d'une main, et dans cette largeur toute la chaleur de son corps. Vous sentez son odeur : la fumée, le savon de ce soir, sa peau dessous. Vous bandez à en avoir mal, et elle le sait sûrement : vous respirez comme un homme qui porte une charge. ${(F(st).envA||0)>=4?`Elle ne vaut pas mieux. Elle serre les cuisses, elle se retourne, elle se retourne encore, et chaque fois la peau d'ours vous envoie une bouffée d'elle.`:`Elle ne dort pas. Son souffle n'est pas celui de quelqu'un qui dort.`}`],
     choix:[
      {t:`Rester immobile. Tenir la règle jusqu'au bout.`,va:'immobile'},
      {t:`Lui parler dans le noir : lui dire ce que vous lui feriez, si la règle tombait.`,va:'dire'},
      {t:`Attendre. Vous sentez qu'elle va craquer la première.`,va:'craque',si:st=>(F(st).envA||0)>=5},
      {t:`Poser la main sur sa hanche.`,va:'main'}]},
    immobile:{texte:[
      `Une heure. Le feu baisse. Le vent secoue la toile. Vous ne bougez pas un doigt, et c'est le travail le plus dur que vous ayez fait de votre vie.`,
      `Sa voix, dans le noir : « Tu dors ? » « Non. » « Moi non plus. » Un silence. « J'haïs ça, ma règle. Je l'haïs depuis le premier soir. » La peau d'ours bouge : elle s'est tournée vers vous. Vous sentez son souffle sur votre bouche. « Dis-moi une chose vraie. La dernière. »`],
     choix:[
      {t:`« J'ai envie de toi à en avoir mal. Pis pas juste à soir. »`,va:'leve',f:et(eA(1),plus(1))},
      {t:`« Je dormais presque. » Par fierté.`,va:'f_fier'}]},
    dire:{f:et(eA(2),eV(2)),texte:[
      `« Parle », dit-elle. Vous parlez. Vous lui dites par où vous commenceriez : sa nuque, enfin. Combien de temps vous y resteriez. Ce que feraient vos mains pendant ce temps-là, où, et à quelle vitesse. Vous ne mettez pas de gants : vous dites les mots qu'on dit.`,
      `Elle ne vous interrompt pas. À un moment, elle remonte un genou sous la peau d'ours et elle serre les dents sur un bruit. « Arrête. » Vous arrêtez. « Non. Arrête pas. » Vous continuez. Quand vous avez fini, elle a le souffle court, vous aussi, et personne n'a touché personne.`,
      `« À moi. » Et elle vous dit, d'une voix basse, précise, sans un mot de trop, ce qu'elle veut vous faire, elle. C'est plus long que votre liste. C'est mieux rangé. Il y a là-dedans deux ou trois choses auxquelles vous n'aviez jamais pensé, et une que vous ne saviez pas permise.`],
     choix:[
      {t:`« Lève la règle. »`,va:'leve'},
      {t:`Ne rien demander. La laisser décider : c'est sa règle.`,va:'leve',f:plus(1)}]},
    craque:{f:et(eA(2),plus(1),{elleCraque:1}),texte:[
      `Vous ne bougez pas. Vous comptez ses respirations. À la centième, elle dit un gros mot. À la cent vingtième, elle se retourne d'un bloc, face à vous, les yeux grands ouverts dans la lueur des braises.`,
      `« Je triche », dit-elle. « J'ai perdu. Je m'en sacre. » Sa main froide se glisse sous votre chemise, à plat sur votre ventre, et elle descend.`],
     choix:[{t:`Perdre aussi, tout de suite.`,va:'leve'}]},
    main:{f:{triche:1},texte:[
      `Votre main se pose sur sa hanche, par-dessus la laine. Elle est brûlante. Maëlle s'arrête de respirer. Pendant trois secondes elle ne fait rien, et dans ces trois secondes sa hanche vient à la rencontre de votre paume, toute seule, d'un demi-pouce.`,
      `Puis elle prend votre poignet et l'enlève. « Non. » Sa voix tremble. « J'en ai envie autant que toi. Plus, peut-être. C'est pas ça. C'est que j'avais dit. Pis je veux savoir si un homme m'écoute quand ça lui coûte. Le dernier écoutait pas. »`],
     choix:[
      {t:`« Pardon. T'avais dit. » Reprendre votre place, et souffrir.`,va:'immobile',f:plus(-1)},
      {t:`Remettre la main. Elle en a envie, elle vient de le dire.`,va:'dehors'}]},
    dehors:{mort:true,titreMort:'Elle avait dit non',texte:[`Elle n'a pas besoin d'un sort. Elle délace la toile, de haut en bas, sans un mot, et elle vous montre la nuit. Vous sortez. La côte, la tempête, le noir : elle l'avait dit, on y meurt. Ce n'est pas elle qui vous a tué. Elle garde la chienne. Au printemps, elle dit à Daria : « Il écoutait pas. »`]},
    leve:{img:'flavie',lampe:true,texte:[
      st=>`${F(st).elleCraque?``:`« Je lève la règle », dit-elle. Elle n'attend pas votre réponse. `}Sa bouche trouve la vôtre dans le noir, et ce n'est pas un baiser poli : c'est trois soirs de faim. Elle vous mord la lèvre. Vos mains trouvent enfin sa nuque, et le goût que vous imaginiez, en mieux. Les lacets, les boucles, la laine : tout résiste, puis tout cède. Sa peau est brûlante sous vos paumes gelées. Elle crie, elle rit, elle dit « encore ».${F(st).morsure?` Elle vous mord là où elle l'avait dit, entre le cou et l'épaule. Assez fort pour que ça marque.`:``}`,
      `Puis elle vous arrête, une main à plat sur votre poitrine. « Pas vite. J'ai attendu trois soirs. Je veux voir ce que j'ai attendu. » Elle remonte la mèche de la lanterne. Elle défait votre chemise bouton par bouton, puis votre ceinture, et elle regarde tout, sans gêne, comme on regarde ce qu'on a choisi. Puis elle passe sa laine par-dessus sa tête et laisse tomber sa jupe. Elle est nue dans la lumière jaune, la tresse sur un sein, des taches de son jusque sur les épaules. Elle ne se cache pas. « À ton tour. » Vous regardez. Elle prend vos mains gelées, les pose sur ses seins, et elle frissonne des deux façons.`,
      `Elle vous renverse sur le dos et s'assoit sur vous, les cheveux défaits, la peau d'ours sur les épaules comme une reine barbare. Elle vous prend dans sa main, vous guide, et descend sur vous lentement, les yeux dans les vôtres, jusqu'au bout. Elle reste là un instant sans bouger, la bouche ouverte. « Trois soirs », dit-elle, essoufflée. « T'as tenu trois soirs. » Ses hanches se mettent en route. « Astheure, tiens toute la nuit. »`,
      `Vous ne tenez pas toute la nuit. La première fois, vous ne tenez presque rien : trois soirs de faim, ça ne sait pas attendre, ni chez elle ni chez vous, et ça finit dans un fou rire. La deuxième prend son temps. Votre bouche va partout où elle le demande, et elle demande beaucoup ; elle dit où, elle dit comment, elle dit votre nom, et à la fin elle ne dit plus rien de clair : elle crie dans la peau d'ours, les cuisses serrées sur vos oreilles. À la troisième, le feu est mort, la tempête aussi, et personne ne se lève pour rallumer.`],
     choix:[
      {t:`Au matin, rester. Faire le feu, le thé, et ne pas parler de redescendre.`,va:'f_jeu'},
      {t:`Au matin, lui rappeler qu'elle a triché la première. Vous avez gagné.`,va:'f_gagne',si:st=>F(st).elleCraque||F(st).point},
      {t:`Au matin, redescendre avant qu'elle se réveille, pour ne pas avoir l'air trop pris.`,va:'f_fuir'}]},
    f_jeu:{fin:'suite',img:'flavie',f:et(plus(2),{c0:'jeu'}),texte:[`Elle se réveille dans l'odeur du thé. Vous avez ses dents marquées dans l'épaule, ses ongles dans le dos, et les jambes d'un homme qui a monté la côte trois fois dans la nuit. Elle, elle a la voix cassée et la tresse défaite. Elle vous regarde faire, un bras sous la tête, la peau d'ours à la taille, sans rien cacher. « T'es encore là. » « Oui. » « Bon. » Elle s'étire, et vous oubliez le thé. Vous ne redescendez pas ce jour-là. Ni le suivant. Le troisième jour, Daria monte elle-même voir si vous êtes mort. Elle redescend en riant toute seule.`]},
    f_gagne:{fin:'suite',img:'flavie',f:et(plus(1),{c0:'gagne'}),texte:[`« T'as triché. J'ai gagné. » Elle ouvre un œil. Elle a la voix cassée de la nuit, et vous, ses dents marquées dans l'épaule. « Répète ça au village pis je te change en crapaud. » Elle vous tire sous la peau d'ours par le collet. « T'as gagné, c'est vrai. Viens chercher ton prix. » Vous allez le chercher. Elle paie bien. Elle paie deux fois.`]},
    f_fuir:{fin:'suite',img:'mia',f:et(plus(-1),{c0:'fuir'}),texte:[`Vous vous rhabillez dans le noir, en retenant votre souffle. Mia vous regarde faire sans se lever : elle reste. Dehors, la neige est neuve et vos traces sont les seules. À mi-côte, vous vous retournez. Elle est debout devant la tente, la peau d'ours sur le dos, pieds nus dans la neige. Elle ne vous appelle pas. Vous avez tenu trois soirs, et vous n'avez pas tenu un matin.`]},
    f_renvoi:{fin:'suite',img:'mia',f:et(plus(-1),{c0:'triche'}),texte:[`« Rien vu. » Elle sort de l'eau sans se presser, sans se cacher, et vous n'avez plus le droit d'en profiter. « Tricher, je peux vivre avec. J'aime ça, même. Me mentir en pleine face, non. » Elle s'enroule dans sa couverture. « Descends. » Vous descendez, avec dans la tête une image que vous n'aviez pas méritée.`]},
    f_fier:{fin:'suite',img:'mia',f:et(plus(-1),{c0:'fier'}),texte:[`Elle attend encore un peu. Puis elle se retourne vers la toile. « Ah. Bon. » Vous restez les yeux ouverts jusqu'au matin, à un pied d'une femme qui avait envie de vous, avec votre fierté pour toute couverture. Elle ne tient pas chaud. Vous redescendez à l'aube sans que personne ait rien levé.`]}
  }},

  /* ======================= 1. LE MESSAGE ======================= */
  {titre:'Le message',img:'img/zones/CIT.webp',debut:'debut',scenes:{
    debut:{texte:[
      st=>`Une saison a passé. Vous vous êtes installé dans une cabane de rondins, à Saint-David-de-Falardeau, au pied de la montagne. ${({jeu:`Après les trois soirs, il y en a eu cent autres : des soirs de rire, des nuits sous la peau d'ours, des matins où personne ne redescendait.`,gagne:`Après les trois soirs, il y en a eu cent autres. Elle dit encore que vous n'avez pas gagné. Elle paie quand même.`,fuir:`Vous étiez redescendu avant son réveil. Elle vous l'a fait payer une semaine. Puis elle a rouvert la toile, et il y a eu des soirs de rire et des nuits sous la peau d'ours.`,triche:`Elle vous avait renvoyé en bas. Vous êtes remonté dix jours plus tard, avec du pain et des excuses. Elle a pris le pain tout de suite. Les excuses, ça a été plus long. Le reste a fini par venir.`,fier:`Vous étiez redescendu par fierté. Vous êtes remonté par envie. Ça a mal commencé, puis bien continué.`})[F(st).c0]||(F(st).flavie>0?`Maëlle et vous, ça a été des soirs de rire, des nuits près du feu.`:`Maëlle et vous, ça a mal commencé, puis bien continué.`)} Puis une dispute, il y a un mois, pour une bêtise. Depuis, rien. Votre lit est grand, froid, et il sent encore elle.`,
      st=>F(st).tableau?`Le vieux tableau du couple impérial est toujours accroché dans sa tente. Vous y pensez plus souvent que vous ne voudriez.`:`Entre-temps, elle a trouvé sous une dalle un vieux tableau : un empereur et une impératrice, joue contre joue. L'empereur porte vos lunettes. L'impératrice a son visage à elle. Elle l'a accroché dans sa tente. Elle dit que c'est le hasard.`,
      st=>a('pierre')(st)?`La pierre dorée que vous lui avez prise le premier soir est encore au fond de votre poche. Elle ne vous l'a jamais redemandée. C'est pire.`:``,
      `Ce soir, la neige crisse sous vos bottes. Sous votre porte, quelqu'un a glissé une petite écorce. Trois mots, d'une écriture que vous connaissez : « Tu me manques. »`,
      `Après des jours de silence, de fierté mal placée et de phrases ravalées, la Sorcière a écrit. Votre cœur cogne.`],
     choix:[
      {t:`Répondre tout de suite, avec le cœur plutôt qu'avec la tête.`,va:'repondre'},
      {t:`Attendre, fier comme un roi en exil, pour ne pas paraître trop pressé.`,va:'attendre'},
      {t:`Lancer BAS : la voix de Basile vous soufflera la réponse parfaite.`,va:'bas'}]},
    bas:{texte:[
      `Vous dites les trois lettres. Une voix sort de nulle part, grasse et contente d'elle, comme un vieux mage après le souper. « Ah ! Une lettre d'amour ! J'adore ça ! » Elle le dit si fort que les voisins allument leurs chandelles.`,
      `« Elle t'a défendu de me lancer, je te signale. Je le sais : je sais tout. » La voix ricane, puis se tait. Vous restez seul avec votre écorce et votre honte. Mia vous regarde, la tête penchée.`],
     choix:[
      {t:`Laisser le sort s'éteindre et répondre vous-même, comme un homme.`,va:'repondre',f:basPlus},
      {t:`Relancer BAS : la voix finira bien par vous aider.`,va:'bas2',cout:1}]},
    bas2:{texte:[`La voix revient, plus douce. « Je peux te dicter la plus belle réponse du monde. Mais je répète tout, après. C'est pas de la méchanceté : c'est comme ça que le vieux Basile m'a faite. Tout le village saura ce que tu lui écris. »`],
     choix:[
      {t:`Renoncer pour de bon et répondre vous-même.`,va:'repondre',f:basPlus},
      {t:`Insister : « Dicte, je te dis ! »`,va:'f_bas'}]},
    f_bas:{fin:'-',texte:[`La voix dicte. C'est magnifique, rimé, parfait. Puis elle le répète au-dessus des toits, mot pour mot, jusqu'à l'auberge. Mia porte l'écorce aux ruines. La réponse revient à l'aube, deux mots : « BAS, sérieux ? » Puis, plus bas, d'une écriture tremblée : « Viens quand même. On parlera. »`],f:{bas:2,c1:'bas'}},
    attendre:{texte:[
      `Vous choisissez le silence. Fierté de rôdeur, orgueil de mâle blessé. Les heures passent. La neige tombe. Devant la porte, Mia soupire très fort.`,
      `Le lendemain soir, vous descendez à l'auberge. L'hiver est dur, cette année : on a enterré deux vieux la semaine passée, et les loups viennent jusqu'aux enclos. Daria, l'aubergiste, pose un vin chaud devant vous. « T'as la face de quelqu'un qui attend une écorce. »`],
     choix:[
      {t:`Lui raconter. Elle a l'air de s'y connaître.`,va:'daria'},
      {t:`Boire pour oublier.`,va:'boire'},
      {t:`Rentrer et répondre enfin.`,va:'repondre',f:{tard:1}}]},
    daria:{img:'aubergiste',texte:[
      `Daria essuie un verre en vous écoutant. « Donc elle t'écrit "tu me manques", et toi tu fais le mort pour avoir l'air fort. » Elle repose le verre. « Les hommes. Le plus beau sort du monde, c'est trois mots, et vous avez peur de le lancer. »`],
     choix:[
      {t:`Rentrer en courant et répondre.`,va:'repondre',f:{tard:1}},
      {t:`Lui demander pourquoi la cloche est tombée, là-haut.`,va:'histoire'},
      {t:`Lui demander si Maëlle descend encore au village.`,va:'dariaMaëlle'},
      {t:`« C'est elle qui a commencé la dispute. »`,va:'boire'}]},
    dariaMaëlle:{img:'aubergiste',texte:[
      `« Chaque semaine, pour son pain. » Daria sourit en coin. « Elle demande jamais de tes nouvelles. Elle demande si le toit de la cabane du rôdeur a tenu sous la neige. Si sa chienne mange bien. Si la cheminée fume. »`,
      `Elle glisse une galette chaude dans votre poche. « Ça fait un mois qu'elle demande pas de tes nouvelles, mon grand. »`],
     choix:[
      {t:`Rentrer en courant et répondre.`,va:'repondre',f:et({tard:1},sac('galette'))},
      {t:`« Si elle voulait savoir, elle avait juste à venir cogner. »`,va:'boire',f:sac('galette')}]},
    histoire:{img:'couple',texte:[
      `Daria s'accoude au comptoir. « Mon grand-père la racontait de même. L'empereur a bâti la cathédrale pour l'impératrice. La plus haute du monde, pour lui montrer qu'il l'aimait. Mais il ne le lui a jamais dit. Trop fier. Un empereur, ça ne quémande pas. »`,
      `« Un matin, elle est partie. Il a fait sonner la cloche pendant quarante jours pour qu'elle revienne. Elle n'est pas revenue. Le quarante et unième jour, la terre a tremblé, et la cloche est tombée dans la montagne. Il a fini sa vie à écrire des lettres qu'il n'envoyait pas. » Elle hausse les épaules. « Mille ans que les hommes d'ici font pareil, en plus petit. »`],
     choix:[
      {t:`Rentrer en courant et répondre.`,va:'repondre',f:{tard:1,histoire:1}},
      {t:`« C'est une belle histoire. Mais moi, c'est pas pareil. »`,va:'boire'}]},
    boire:{texte:[
      `Un vin, puis deux, puis cinq. Le spleen est un pays, et vous y avez une maison. Vers minuit, vous décidez que vous allez monter aux ruines tout de suite, à pied, dans la tempête, pour lui dire en face qu'elle a tort.`,
      `Daria vous retient par la manche. « T'iras pas là-haut à soir. Tu vas geler dans le bois. »`],
     choix:[
      {t:`Vous dégager et sortir dans la tempête.`,va:'sortir',test:'cha',rate:'gel',f:blesse(3)},
      {t:`L'écouter, dormir sur un banc de l'auberge.`,va:'lantern'}]},
    sortir:{texte:[
      `Le froid vous dessoûle en dix pas. Vous ne voyez plus l'auberge, ni la route, ni vos mains. Puis quelque chose vous attrape par la manche et tire : Mia. Elle vous ramène jusqu'à votre porte, pas à pas, comme on ramène un mouton têtu.`,
      `Vous vous endormez tout habillé, la chienne sur les pieds.`],
     choix:[{t:`Ouvrir les yeux au matin.`,va:'lantern'}]},
    gel:{mort:true,texte:[`La tempête vous avale à la sortie du village. Vous marchez longtemps, sûr d'avoir raison. On vous retrouve au printemps, assis contre un sapin, avec un sourire têtu. Mia, elle, était restée à l'auberge. Elle avait plus de jugement que vous.`]},
    lantern:{texte:[
      `Au matin, la tête lourde, vous levez les yeux vers la montagne. Là-haut, dans les ruines, une lanterne clignote. Quatre-vingt-huit fois, vous les comptez. Puis elle s'éteint.`,
      `C'est le signal de Maëlle. Celui qu'elle faisait quand elle voulait que vous montiez.`],
     choix:[
      {t:`Faire clignoter votre lanterne en retour, tout de suite.`,va:'repondre',f:{tard:1,signal:1}},
      {t:`Faire semblant de ne pas l'avoir vue.`,va:'f_orgueil'}]},
    f_orgueil:{fin:'-',texte:[`Vous laissez passer encore trois jours. Le quatrième, c'est elle qui écrit, encore. Une écorce sèche : « Vas-tu venir me chercher, ou je dois descendre te chercher par le collet ? » Vous avez gagné le concours de fierté. Vous avez l'impression d'avoir perdu autre chose.`],f:{c1:'orgueil'}},
    repondre:{texte:[
      st=>F(st).signal?`Vous faites clignoter votre lanterne à la fenêtre. Là-haut, la sienne répond, une fois. Alors vous prenez une écorce et vous gravez enfin, sans grand discours, la vérité nue comme elle l'aime : « Toi aussi, tu me manques. »`:F(st).tard?`Vous prenez enfin une écorce et votre couteau. Pas de grand discours, juste la vérité, nue comme elle l'aime : « Toi aussi, tu me manques. »`:`Vous prenez une écorce et votre couteau, tout de suite. Pas de grand discours, juste la vérité, nue comme elle l'aime : « Toi aussi, tu me manques. »`,
      `Mia attend devant la porte, la queue battante, comme si elle avait toujours porté le courrier.`],
     choix:[
      {t:`Donner l'écorce à Mia, et attendre la réponse en tournant en rond.`,va:'f_coeur'},
      {t:`Ajouter d'abord un post-scriptum : « Mais c'est toi qui avais tort. »`,va:'f_ps'},
      {t:`Porter l'écorce vous-même aux ruines, cette nuit, avec Mia.`,va:'bois'}]},
    bois:{texte:[`La forêt est noire. Mia trotte devant, puis s'arrête, le poil hérissé. Sur une branche basse, deux yeux jaunes. Un carcajou, la bête la plus méchante des bois, qui n'a peur de rien et surtout pas de vous. Il saute.`],
     choix:[
      {t:`Le combattre.`,va:'carcajou',f:{griffe:1}},
      {t:`Lancer FEU pour l'effrayer.`,va:'ruinesNuit',cout:1},
      {t:`Lui lancer votre galette et filer.`,va:'ruinesNuit',si:a('galette'),f:sac('galette',-1)}]},
    carcajou:{combat:{nom:'Le carcajou',hab:6,end:6,gagne:'ruinesNuit',fuite:'f_coeur',fuirTxt:'Rentrer en courant et laisser Mia porter l\'écorce'},texte:[`Il est petit, tout en griffes et en dents, et il vise la gorge. Une bête pareille vide un chevreuil en une nuit et s'attaque à un ours pour lui voler sa carcasse. Mia tourne autour, le poil droit, sans oser mordre.`]},
    ruinesNuit:{texte:[st=>`Vous arrivez aux ruines ${F(st).griffe?`griffé, `:``}essoufflé, avec de la neige jusque dans le col. La tente est là, entre les pierres. La toile est éclairée de l'intérieur : elle ne dort pas. Vous voyez son ombre, assise, la tête dans les mains.`],
     choix:[
      {t:`Glisser l'écorce sous la toile et redescendre sans un bruit.`,va:'f_porte'},
      {t:`Gratter à la toile et lui donner l'écorce en main propre.`,va:'f_frapper'},
      {t:`Rester là, dans le noir, à la regarder un moment par la fente de la toile.`,va:'f_epier'}]},
    f_porte:{fin:'+',texte:[`Vous glissez l'écorce sous la toile de la tente et vous redescendez sans un bruit. À l'aube, Mia rapporte la réponse : un cœur gravé, et dessous : « T'es monté en pleine nuit ? T'es fou. Vas-tu venir me chercher ? »`],f:et(plus(1),{c1:'porte'})},
    f_frapper:{fin:'+',texte:[`La toile s'ouvre. Maëlle vous regarde, les yeux rouges, une couverture sur les épaules. Elle lit l'écorce debout dans le froid. Elle la relit. « T'es monté à pied. La nuit. Pour trois mots. » Elle ne vous fait pas entrer. Elle pose juste son front contre le vôtre, une seconde. « Pas à soir. Je suis laide quand je pleure. Demain. Viens me chercher demain. »`],f:et(plus(2),{c1:'frapper'})},
    f_epier:{fin:'-',texte:[`Vous restez là, l'œil à la fente. Elle relit de vieilles écorces : les vôtres. C'est beau à voir, et ce n'est pas à vous de le voir. Mia aboie. Maëlle sort, la lanterne haute, et vous trouve accroupi dans la neige comme un voleur de poules. « Tu m'espionnes, astheure ? » Elle prend l'écorce, la lit, soupire. « Viens demain. Par la porte. »`],f:et(plus(-1),{c1:'epier'})},
    f_coeur:{fin:'+',texte:[
      `Vous ne dormez pas. Vous comptez les craquements du toit sous la neige. Vous vous dites qu'elle ne répondra pas. Puis qu'elle répondra. Puis que les loups ont pris Mia dans la côte, et que c'est votre faute.`,
      `À l'aube, on gratte à la porte. Mia, du givre plein les moustaches, une autre écorce dans la gueule. Un cœur gravé, maladroit. Et dessous : « Vas-tu venir me chercher ? »`],f:{c1:'coeur'}},
    f_ps:{fin:'-',texte:[
      `Vous regardez Mia partir avec votre post-scriptum, et vous savez déjà que c'était une phrase de trop. La nuit est longue.`,
      `À l'aube, Mia revient avec une écorce. « Toi aussi tu me manques. Pis non, c'était toi. » Le couteau a appuyé fort sur le « non ». Puis, plus bas, d'une main plus douce : « Vas-tu venir me chercher quand même ? »`],f:{c1:'ps'}}
  }},

  /* ======================= 2. LA ROUTE ======================= */
  {titre:'La route',img:'img/zones/CIT006.webp',debut:'debut',scenes:{
    debut:{texte:[
      st=>({bas:`« Viens quand même », a-t-elle écrit. Tout le village connaît votre lettre par cœur : le boulanger vous en a récité un bout ce matin. Vous attendez la brunante pour partir, le col relevé.`,
        orgueil:`« Par le collet », a-t-elle écrit. Vous n'attendez pas qu'elle descende.`,
        frapper:`« Demain », avait-elle dit, le front contre le vôtre. Demain, c'est ce soir.`,
        epier:`« Par la porte », a-t-elle dit. Ce soir, vous y allez par la porte, et par la grande route.`,
        ps:`« Viens me chercher quand même », a-t-elle écrit, sous votre post-scriptum de trop.`})[F(st).c1]||`« Vas-tu venir me chercher ? » Oui. Ce soir.`,
      `Vous êtes déjà dans vos bottes. Vous sellez Brindille, votre vieille jument. Mia saute devant. La route monte entre les sapins, la neige tourbillonne autour de votre lanterne, et votre cœur fait ce bruit ridicule et magnifique des cœurs qui espèrent.`,
      `À mi-chemin, Brindille boite. Vous descendez : elle a perdu un fer. Le fer. Évidemment.`],
     choix:[
      {t:`Redescendre chez le forgeron, en héros responsable.`,va:'forge'},
      {t:`Continuer quand même, en priant tous les dieux du chaos.`,va:'boiter'},
      {t:`Couper par le lac gelé : c'est deux fois plus court.`,va:'lac'}]},
    forge:{img:'forgeron',texte:[
      `Le vieux forgeron ouvre en grognant, une chandelle à la main. « Un fer, à cette heure ? Pour une femme, je parie. » Il ranime sa forge. « Ça va prendre une heure. Et ce sera le double, la nuit. »`],
     choix:[
      {t:`Payer le double sans discuter.`,va:'forge2'},
      {t:`Marchander.`,va:'marchander'}]},
    marchander:{img:'forgeron',texte:[`Vous marchandez. Il marchande mieux. Vous perdez vingt minutes et vous payez le double quand même. « La prochaine fois, dit-il, vérifie tes fers avant de tomber en amour. »`],
     choix:[
      {t:`Repartir au galop.`,va:'loups'},
      {t:`Lui demander pourquoi il travaille encore la nuit, à son âge.`,va:'forge2'}]},
    forge2:{img:'forgeron',f:st=>{sac('fer')(st);F(st).cha=(F(st).cha||0)+1},texte:[`Pendant qu'il frappe, il vous parle de sa femme, morte depuis dix ans. « On s'est chicanés trente ans. Je donnerais ma forge pour une chicane de plus. » Il vous rend Brindille, ferrée de neuf, et vous glisse le vieux fer dans la main. « Porte-bonheur. Va. Pis sois pas trop fier. » (Vous gagnez 1 point de Chance.)`],
     choix:[
      {t:`Repartir au galop, par la côte.`,va:'loups'},
      {t:`Lui demander s'il existe un chemin plus sûr que la côte, la nuit.`,va:'bucherons'}]},
    bucherons:{texte:[
      `« Le chemin des bûcherons », dit le forgeron. « Pas de loups, par là. Mais suis jamais une lumière qui est pas la tienne. »`,
      `Le chemin est noir et étroit. Au premier tournant, une petite flamme bleue danse au-dessus de la neige, à hauteur d'homme. Elle recule quand vous avancez. Elle attend quand vous attendez. Puis elle s'écarte du chemin, vers la gauche, et elle vous fait signe.`],
     choix:[
      {t:`Lancer LUM, pour lui montrer que vous avez votre propre lumière.`,va:'follet',cout:1},
      {t:`La suivre : elle connaît peut-être un raccourci.`,va:'marais'},
      {t:`Baisser les yeux et rester sur le chemin, comme a dit le forgeron.`,va:'colporteuse'}]},
    follet:{texte:[`Votre lueur s'allume au bout de vos doigts. La flamme bleue s'arrête. Elle s'approche, tourne autour de votre main, et vous comprenez qu'elle rit. Depuis combien de temps personne ne lui a répondu ? Elle se pose sur l'oreille de Brindille, qui s'en fiche, et elle éclaire le chemin jusqu'à la grande route. Là, elle vous fait une petite révérence et retourne dans le bois.`],
     choix:[{t:`La saluer aussi, et repartir.`,va:'colporteuse',f:{follet:1}}]},
    marais:{texte:[`La flamme vous mène loin du chemin, de plus en plus vite. Puis elle s'éteint. Sous les sabots de Brindille, la neige cède : un marais, mal gelé. La jument s'enfonce jusqu'au ventre. Mia aboie sur la rive.`],
     choix:[
      {t:`Descendre dans l'eau glacée et tirer Brindille par la bride.`,va:'colporteuse',f:blesse(3)},
      {t:`Parler doucement à Brindille, et la laisser trouver le fond toute seule.`,va:'colporteuse',test:'cha',rate:'marais2'}]},
    marais2:{texte:[`Brindille panique, se cabre, et vous jette dans l'eau noire. Vous en sortez à quatre pattes, la jument derrière vous, les dents qui claquent si fort que Mia recule.`],
     choix:[{t:`Retrouver la grande route, trempé.`,va:'colporteuse',f:blesse(4)}]},
    loups:{texte:[`Dans la côte, des ombres glissent entre les sapins, de chaque côté du chemin. Des loups. Cinq, six, sept. Brindille hennit et se cabre. Le plus gros sort au milieu du chemin, la babine retroussée.`],
     choix:[
      {t:`Mettre pied à terre et affronter le chef de la meute.`,va:'meute'},
      {t:`Lancer FEU : les loups ont peur du feu.`,va:'colporteuse',cout:1,f:{loups:1}},
      {t:`Éperonner Brindille et passer au galop.`,va:'colporteuse',test:'hab',rate:'mordu'}]},
    mordu:{texte:[`Le chef de la meute vous saute à la jambe au passage. Ses crocs traversent la botte. Brindille l'envoie rouler d'un coup de sabot, et vous passez, la jambe en sang.`],
     choix:[{t:`Serrer les dents et continuer.`,va:'colporteuse',f:et(blesse(4),{mordu:1})}]},
    meute:{combat:{nom:'Le chef de la meute',hab:7,end:8,gagne:'colporteuse'},texte:[`Il tourne autour de vous, la tête basse, les autres derrière lui. Ils sont maigres : l'hiver est dur pour eux aussi, et ils ont déjà goûté aux enclos du village. Si vous le battez, la meute s'en ira. Sinon, elle mangera cette nuit.`]},
    boiter:{texte:[
      `Brindille avance en boitant, de plus en plus mal. Au détour du chemin, elle s'arrête net et refuse d'aller plus loin. Elle vous regarde, l'œil triste.`],
     choix:[
      {t:`La laisser à l'abri sous un sapin, votre couverture sur le dos, et continuer à pied.`,va:'pont',f:{sapin:1}},
      {t:`La forcer à avancer, à coups de talon.`,va:'chute'},
      {t:`Faire demi-tour vers la forge.`,va:'forge'}]},
    chute:{mort:true,texte:[`Brindille fait trois pas, glisse sur la glace et tombe sur le côté, dans le ravin, avec vous dessous. Mia aboie toute la nuit. Là-haut, Maëlle attend devant sa tente, puis elle rentre, et elle se dit que vous avez encore choisi l'orgueil.`]},
    pont:{texte:[`À pied, le plus court passe par un vieux pont de pierre au-dessus du torrent gelé. Au milieu du pont, assis sur le parapet comme un gros tas de neige sale, quelque chose ouvre un œil jaune. Un troll. Il tend une main grande comme une pelle. « Péage. »`],
     choix:[
      {t:`« Combien ? »`,va:'peage'},
      {t:`Le combattre.`,va:'troll'},
      {t:`Faire demi-tour et prendre le grand chemin.`,va:'pied',f:blesse(1)}]},
    peage:{texte:[`Le troll se gratte la tête. Compter n'est pas son fort. « Quelque chose de bon. Ou quelque chose de vrai. » Il sourit, et c'est pire.`],
     choix:[
      {t:`Lui donner votre galette.`,va:'pied',si:a('galette'),f:sac('galette',-1)},
      {t:`Quelque chose de vrai : « Je monte voir une femme, et j'ai peur qu'elle me dise non. »`,va:'trollvrai'},
      {t:`Lui dire que le péage est déjà payé par l'Empereur.`,va:'pied',test:'hab',rate:'troll'}]},
    trollvrai:{texte:[`Le troll vous regarde longtemps. Une grosse larme gèle sur sa joue. « Moi aussi, une fois. Elle a dit non. J'ai gardé le pont. » Il se pousse, et il vous glisse dans la main un caillou rond, tiède, qui brille un peu. « Pour elle. »`],
     choix:[{t:`Le remercier et passer.`,va:'pied',f:st=>{sac('caillou')(st);F(st).cha=(F(st).cha||0)+1}}]},
    troll:{combat:{nom:'Le troll du pont',hab:8,end:9,gagne:'pied',fuite:'pied',fuirTxt:'Plonger entre ses jambes et courir',mort:`Le troll vous range sous son pont, avec les autres voyageurs qui n'avaient ni galette ni vérité.`},texte:[`Il se lève. Il n'en finit plus de se lever. Le pont craque.`]},
    pied:{texte:[`Vous marchez dans la neige jusqu'aux genoux. Au milieu de la côte, une charrette est renversée en travers du chemin, une roue en l'air. La mule a cassé ses traits et s'est sauvée. Une vieille femme essaie de redresser la charrette, seule, à mains nues. Par ce froid, elle ne passera pas la nuit dehors. Elle le sait. Elle ne vous demande rien.`],
     choix:[
      {t:`L'aider, même si ça vous met en retard.`,va:'aider'},
      {t:`Lui promettre d'envoyer quelqu'un, et continuer.`,va:'arrivee',f:{passe:1}}]},
    colporteuse:{img:'colporteuse',texte:[st=>`Au milieu de la côte, une charrette est renversée en travers du chemin. Une vieille colporteuse essaie de la redresser, seule, dans le froid. Ses casseroles sont éparpillées dans la neige. Par ce froid, une vieille seule ne passe pas la nuit dehors. Elle le sait. Elle ne vous demande rien.${F(st).loups?` « C'est tes loups, ça ! » crie-t-elle en vous voyant. « Ils ont déboulé la côte le feu au derrière, pis ma mule a pris le bord ! »`:``}`],
     choix:[
      {t:`L'aider, même si ça vous met encore plus en retard.`,va:'aider'},
      {t:`Faire sauter Brindille par-dessus la charrette et continuer.`,va:'arrivee',f:{passe:1}}]},
    aider:{img:'colporteuse',texte:[
      `Vous essayez de soulever le plateau. Il ne bouge pas : la charrette pèse le poids d'un bœuf mort. La vieille vous regarde par en dessous. « T'es pas obligé. Les trois derniers sont passés tout droit. Y en a un qui m'a pris une casserole en passant. »`],
     choix:[
      {t:`Mettre l'épaule sous le plateau et pousser, de toutes vos forces.`,va:'merci',f:et(blesse(2),{aide:1})},
      {t:`Atteler Brindille à la charrette avec ce qui reste des traits.`,va:'merci',si:st=>!F(st).sapin,f:{aide:1}},
      {t:`Finalement, non. Vous n'avez pas le temps.`,va:'arrivee',f:{passe:1}}]},
    merci:{img:'colporteuse',texte:[
      `La charrette retombe sur ses roues dans un fracas de ferraille. Vous ramassez les casseroles une par une, les doigts gourds. La vieille vous regarde faire. « T'es pressé, toi. Une femme ? » Vous dites oui.`,
      `Elle fouille dans son sac et vous tend un petit flacon. « Du vin d'épices. J'en donne à personne. Ça réchauffe les cœurs gelés, pis le reste avec. » Quand elle tend le bras, son châle glisse. Sur son épaule, une vieille brûlure, ronde, bien nette. Elle remonte le châle, vite.`],
     choix:[
      {t:`Prendre le vin d'épices et la remercier.`,va:'arrivee',f:st=>{F(st).vin=1;sac('vin')(st)}},
      {t:`« Gardez votre vin. Vous n'auriez pas plutôt une corde ? »`,va:'corde'},
      {t:`Lui demander ce qu'elle a à l'épaule.`,va:'epaule'}]},
    epaule:{img:'colporteuse',f:{marqueVue:1},texte:[
      `Elle vous regarde un moment, la bouche serrée. « Une niaiserie de jeunesse. J'ai dit non à du monde à qui on dit pas non. » Elle crache dans la neige.`,
      `« Ta blonde, c'est celle qui fouille dans les ruines ? » Vous ne répondez pas. Elle hoche la tête quand même. « Dis-lui de se méfier des traîneaux. Elle comprendra. »`],
     choix:[
      {t:`Prendre le vin d'épices, et repartir avec ça en tête.`,va:'arrivee',f:st=>{F(st).vin=1;sac('vin')(st)}},
      {t:`« Gardez votre vin. Vous n'auriez pas plutôt une corde ? »`,va:'corde'}]},
    corde:{img:'colporteuse',texte:[`La vieille rit, la bouche pleine de trous. « Un homme qui monte voir une femme avec une corde. J'ai tout vu, dans ma vie. » Elle vous donne une bonne corde de chanvre, et vous tape la joue. « Les explorateurs de mon temps disaient : qui monte sans corde redescend sans gloire. »`],
     choix:[{t:`La remercier et repartir.`,va:'arrivee',f:sac('corde')}]},
    lac:{texte:[
      `Le lac est blanc et lisse comme une nappe. Au milieu, la glace chante sous les sabots de Brindille. Un son long, grave, qui ne vous plaît pas. Mia s'arrête et refuse d'avancer.`],
     choix:[
      {t:`Écouter Mia et faire demi-tour.`,va:'forge'},
      {t:`Lancer FEU pour vous réchauffer et foncer.`,va:'noye'},
      {t:`Descendre et marcher à côté de la jument, doucement.`,va:'glace',test:'cha',rate:'noye'}]},
    noye:{mort:true,texte:[`La chaleur de votre sort fait fondre la glace sous vos pieds. C'est même assez logique, quand on y pense. Vous n'avez pas le temps d'y penser.`]},
    glace:{texte:[`Pas à pas, la glace tient. Elle craque, elle gémit, mais elle tient. Vous arrivez sur l'autre rive trempé de sueur, avec une demi-heure d'avance. Mia vous regarde comme on regarde un imbécile chanceux.`],
     choix:[{t:`Monter vers les ruines.`,va:'tot'}]},
    tot:{texte:[
      `Vous arrivez en avance. Ça ne vous est jamais arrivé de votre vie. Devant la tente, Maëlle vous tourne le dos : elle se bat avec ses cheveux, une épingle entre les dents, et elle répète quelque chose à voix basse. Une phrase d'accueil. Elle la recommence trois fois.`,
      `Elle se retourne et sursaute. « T'es pas supposé être là ! Par où t'es passé ? »`],
     choix:[
      {t:`« Par le lac. J'avais trop hâte. » Et lui demander de finir sa phrase.`,va:'f_avance'},
      {t:`Vous vanter : la glace chantait, mais vous n'avez peur de rien.`,va:'f_fanfaron'},
      {t:`Lui rendre la pierre dorée que vous lui avez prise le premier soir.`,va:'f_pierre',si:a('pierre')}]},
    f_avance:{fin:'+',texte:[`Elle rougit jusqu'aux oreilles. « J'avais pas de phrase. » Elle en avait une. Elle finit par la dire, très vite, en regardant ses bottes : « Je suis contente que tu sois venu. » C'est une petite phrase. Elle a mis un mois à la trouver. Vous la gardez.`],f:et(plus(1),{c2:'avance'})},
    f_fanfaron:{fin:'-',texte:[`« Le lac ? À ce temps-ci ? Avec Mia pis la jument ? » Elle n'est pas impressionnée. Elle est blanche. « Si la glace avait cédé, j'aurais attendu toute la nuit devant ma tente comme une dinde, pis toi t'aurais été au fond. » Elle vous fait entrer. Elle vérifie les pattes de Mia avant de vous regarder, vous.`],f:{c2:'fanfaron'}},
    f_pierre:{fin:'+',texte:[`Vous ouvrez la main. La petite pierre dorée brille dans la lumière de la lanterne. Maëlle la regarde longtemps. « Je me demandais quand. » Elle la reprend, la fait sauter dans sa paume. « Ça vaut rien, tu sais. Du cuivre doré. Je l'avais laissée traîner exprès, le premier soir, pour voir quel genre d'homme t'étais. » Elle la range. « Ça t'a pris une saison. Mais t'es ce genre-là, finalement. »`],f:et(plus(2),sac('pierre',-1),{c2:'pierre'})},
    arrivee:{f:st=>{if(F(st).mordu===1){soigne(2)(st);F(st).mordu=2}},texte:[
      st=>`Vous arrivez ${F(st).aide?`enfin, avec une heure de retard`:`en retard`}${F(st).mordu?`, la botte pleine de sang`:``}${F(st).sapin?`, à pied, sans votre jument`:``}. Elle vous attend devant sa tente, bras croisés, mais les yeux doux.`,
      st=>F(st).sapin?`« T'es en retard. Pis ta jument ? » Sous un sapin, à mi-côte, avec votre couverture. Maëlle siffle entre ses doigts. Un grand cerf sort du bois, l'écoute, et descend au trot. « Il va la ramener. Les bêtes d'ici me doivent des services. »`:`« T'es en retard. »`,
      st=>F(st).mordu?`Elle voit votre jambe. « Assis. » Elle la lave à l'eau chaude et la bande serré, sans douceur et sans un mot de trop. Puis elle recroise les bras, et elle attend. (Vous regagnez 2 points d'Endurance.)`:``],
     choix:[
      {t:`« Je sais. Je suis plein de regrets. »`,va:'f_regrets'},
      {t:`Lui rendre la pierre dorée que vous lui avez prise le premier soir.`,va:'f_pierre',si:a('pierre')},
      {t:`Raconter la colporteuse et la charrette, tout simplement.`,va:'f_charrette',si:st=>F(st).aide},
      {t:`Lui tendre le caillou tiède du troll : « C'est pour toi. C'est une longue histoire. »`,va:'f_caillou',si:a('caillou')},
      {t:`Accuser le forgeron, la jument, la neige et les dieux.`,va:'f_excuses'},
      {t:`« Moi, en retard ? C'est toi qui m'as fait attendre un mois. »`,va:'f_pique'}]},
    f_regrets:{fin:'+',texte:[`Elle rit malgré elle. « T'es cave. » Elle vous prend par la main. Ses doigts sont gelés, gercés par la pelle et le froid. Les vôtres aussi. Elle regarde votre main dans la sienne comme une chose qu'elle avait rangée pour l'hiver et qu'elle retrouve. « Un mois, torrieu. » Elle vous tire vers la tente.`],f:{c2:'regrets'}},
    f_charrette:{fin:'+',texte:[st=>`Elle vous écoute, puis elle vous prend le visage entre ses mains froides. « T'as aidé une vieille dans la neige, en retard pour me voir. » Elle secoue la tête. « C'est pour ça que je t'ai écrit, imbécile. »${a('vin')(st)?` Le flacon de vin d'épices vous chauffe la poche.`:a('corde')(st)?` La corde de la vieille pèse sur votre épaule. Maëlle la regarde, puis vous regarde. Elle ne pose pas de question.`:``}`],f:{c2:'charrette'}},
    f_caillou:{fin:'+',texte:[`Elle prend le caillou, le tourne dans ses doigts. Il brille un peu plus fort. « Une pierre de troll ? Ils en donnent une par siècle. À ceux qui leur disent la vérité. » Elle vous regarde autrement. « Qu'est-ce que tu lui as dit ? » Vous rougissez. Elle sourit. « Tu me le diras plus tard. »`],f:et(plus(1),sac('caillou',-1),{c2:'caillou'})},
    f_excuses:{fin:'-',texte:[`Elle vous écoute énumérer vos malheurs, les bras toujours croisés. « Le forgeron, la jument, la neige. » Elle soupire. « Jamais toi, hein ? » Elle vous fait entrer quand même. Mais le froid est entré avec vous.`],f:{c2:'excuses'}},
    f_pique:{fin:'-',texte:[`Ses yeux lancent des éclairs. Elle ouvre la bouche, puis la referme. « On va pas recommencer ça à soir. » Elle vous fait entrer, mais elle ne vous prend pas la main.`],f:et(plus(-1),{c2:'pique'})}
  }},

  /* ======================= 3. LA SOURCE CHAUDE (18+, déguisé) ======================= */
  {titre:'La source chaude',img:'img/zones/portraits/CIT-flavie.webp',legende:'Maëlle',debut:'gargouille',scenes:{
    gargouille:{img:'img/zones/CIT.webp',texte:[st=>(({excuses:`Le froid est entré avec vous dans la tente, et il y reste un moment. Puis Maëlle se lève. « Viens. On est pas montés ici pour se regarder de travers. » `,
        pique:`Vous buvez un thé sans vous toucher. Puis Maëlle se lève. « Viens. On est pas montés ici pour se regarder de travers. » `,
        fanfaron:`Une fois Mia examinée sous toutes ses coutures, Maëlle se radoucit. « Viens. » `})[F(st).c2]||`« Viens », dit Maëlle, et elle garde votre main. `)+`Elle vous mène vers la source par la nef de la cathédrale. Au passage, une gargouille de pierre tourne la tête vers vous. Puis elle descend de son pilier, lourdement, et la poussière tombe de ses ailes. « Ah non, pas à soir », soupire Maëlle. « Elle se réveille quand un homme monte ici avec des intentions. »`],
     choix:[
      {t:`Vous battre contre elle.`,va:'statue'},
      {t:`Demander à Maëlle comment la rendormir.`,va:'rendormir'},
      {t:`Lancer LUM pour l'éblouir et passer.`,va:'debut',cout:1,test:'cha',rate:'statue'}]},
    rendormir:{texte:[`« Faut lui dire pourquoi t'es venu. La vraie raison. Elle sent les menteurs. » Maëlle croise les bras. Elle attend, elle aussi.`],
     choix:[
      {t:`« Je suis venu pour toi. Parce que tu me manques. »`,va:'debut',f:plus(1)},
      {t:`« Je suis venu pour la source chaude, évidemment. »`,va:'statue'}]},
    statue:{combat:{nom:'La gargouille',hab:8,end:8,gagne:'soin',mort:`Une aile de pierre vous écrase contre un pilier. Maëlle crie votre nom. La gargouille remonte sur son socle, satisfaite.`},texte:[`La pierre est dure, et elle frappe fort. ZAP l'entamerait mieux que vos poings.`]},
    soin:{f:soigne(2),texte:[`La gargouille se fend du front au socle et ne bouge plus. Vous avez les jointures en sang. Maëlle prend vos mains, souffle dessus, et la douleur s'en va comme une buée. « Elle repoussera. Elle repousse toujours. » Elle garde vos mains un peu plus longtemps qu'il ne faut. (Vous regagnez 2 points d'Endurance.)`],
     choix:[{t:`La suivre jusqu'à la source.`,va:'debut'}]},
    debut:{texte:[
      `La source chaude fume dans la nuit froide, au milieu des pierres de la vieille cathédrale. Maëlle laisse tomber sa cape sur une pierre et entre dans l'eau sans vous attendre. Quand elle se retourne, la vapeur jusqu'aux épaules, les cheveux déjà mouillés, elle a ce sourire en coin qui a fait tomber des royaumes plus solides que le vôtre.`,
      `L'eau est chaude, la nuit est claire, et vos regrets fondent comme neige au soleil de juillet. « Tu m'as manqué », dit-elle simplement.`],
     choix:[
      {t:`La prendre dans vos bras, sans un mot.`,va:'bain'},
      {t:`Tenter une phrase poétique, Baudelaire à l'appui.`,va:'poeme'},
      {t:`Lancer FEU pour réchauffer l'ambiance.`,va:'feu'},
      {t:`Lui demander d'abord pourquoi elle a écrit, après un mois de silence.`,va:'pourquoi'},
      {t:`Lui tourner le dos, comme le deuxième soir. « Chacun son tour. C'est la règle. »`,va:'regle3',si:st=>F(st).c0&&F(st).c0!=='fier'},
      {t:`Lancer ZAP.`,va:'zap'},
      {t:`Lancer BAS, pour trouver enfin la phrase parfaite.`,va:'alf'}]},
    pourquoi:{texte:[`Elle s'enfonce dans l'eau jusqu'au menton. « Parce que j'avais raison. Pendant un mois, j'ai eu raison tous les soirs, toute seule dans ma tente. » Elle souffle sur la vapeur. « C'est plate en maudit, avoir raison toute seule. »`],
     choix:[
      {t:`« Moi aussi, j'ai eu raison tout seul. C'était long. »`,va:'bain',f:plus(1)},
      {t:`« Donc tu admets que t'avais tort ? »`,va:'vexe'}]},
    regle3:{f:plus(1),texte:[`Elle éclate de rire, et l'eau clapote. « Maudit que t'es niaiseux. » Vous l'entendez sortir de la source. Ses bras mouillés passent autour de votre taille, par-derrière, et sa bouche se pose sur votre nuque, à vous. « Y a pus de règle. Ça fait un mois qu'y a pus rien pantoute. J'ai pus de patience. » Elle vous attrape par la ceinture et vous tire dans l'eau tout habillé.`],
     choix:[{t:`Tomber dedans.`,va:'bain'}]},
    poeme:{texte:[
      `Vous vous éclaircissez la gorge. « Tes yeux sont deux lacs gelés où mon âme patine… »`,
      `Elle vous regarde, incrédule, puis elle éclate de rire, et ce rire-là vaut tous les poèmes. « T'es tellement cave quand t'essaies d'être profond. »`],
     choix:[
      {t:`Rire avec elle et la rejoindre dans l'eau.`,va:'bain'},
      {t:`Vous vexer : c'était un beau vers.`,va:'vexe'}]},
    vexe:{texte:[`« Ben voyons. » Elle replonge jusqu'au menton et vous tourne le dos. La vapeur monte entre vous comme un mur. Mia, sur la rive, soupire très fort.`],
     choix:[
      {t:`Rire de vous-même, enfin, et la rejoindre.`,va:'bain'},
      {t:`Bouder sur une pierre, tout habillé.`,va:'f_bouder'}]},
    f_bouder:{fin:'-',texte:[`Vous boudez une heure, assis sur une pierre glacée. Elle finit par sortir de l'eau, s'enrouler dans sa cape et vous tendre la main. « Viens-t'en, grand bébé. » La soirée est sauvée. Votre fierté, un peu moins.`],f:{c3:'bouder'}},
    feu:{texte:[`L'air autour de la source devient tiède comme un soir de juillet. La vapeur danse. Maëlle éclate de rire : « T'es cave. » Mais elle se rapproche, l'eau clapote contre sa peau, et le rire devient autre chose.`],
     choix:[
      {t:`Vous laisser faire.`,va:'bain'},
      {t:`Pousser le sort un peu plus fort, pour rire.`,va:'feu2',cout:1}]},
    feu2:{texte:[
      `La source se met à bouillonner comme une marmite. Maëlle pousse un cri, sort de l'eau d'un bond et court pieds nus dans la neige, enroulée dans sa cape, en vous traitant de tous les noms que connaît une sorcière. Elle en connaît beaucoup. Vous riez tellement que vous en tombez assis.`,
      `Elle revient tremper un orteil. « C'est correct. C'est redevenu humain. » Elle vous regarde par en dessous. « Toi, tu vas me réchauffer. C'est ta faute. »`],
     choix:[{t:`Obéir.`,va:'bain'}]},
    zap:{texte:[`L'éclair part un peu trop fort. Il fait sauter la lanterne, roussit un sapin et frappe, très loin, la vieille cloche de la montagne, qui sonne un coup. En bas, toutes les lumières de Saint-David-de-Falardeau s'allument une à une.`],
     choix:[
      {t:`Rire avec elle.`,va:'zap2'},
      {t:`Recommencer, pour l'impressionner.`,va:'zap2b',test:'cha',rate:'zap3',cout:2}]},
    zap2b:{texte:[`La cloche sonne trois coups et toute la montagne tremble. Une plaque de neige glisse des ruines, vous frôle et s'écrase dans la vallée. Maëlle vous regarde, blanche de peur, puis de rage, puis elle rit nerveusement. « Plus jamais. Promets. »`],
     choix:[{t:`Promettre, la main sur le cœur.`,va:'bain',f:{promesse:1}}]},
    zap2:{texte:[
      `Maëlle vous regarde, les sourcils levés. « Un peu d'enthousiasme, hein ? » Puis elle rit à en pleurer, la tête contre votre épaule. « Tout le village va savoir que t'es monté me voir. »`,
      `Elle redevient sérieuse, une seconde. « Ils vont jaser. Ils jasent déjà. La sorcière pis son rôdeur. Y en a qui changent de bord de rue quand je descends chercher mon pain. » Elle hausse une épaule mouillée. « Qu'ils jasent. »`],
     choix:[
      {t:`« Qu'ils jasent. » Et la rejoindre dans l'eau.`,va:'bain'},
      {t:`Lui demander qui change de bord de rue. Des noms.`,va:'bain',f:plus(1)}]},
    zap3:{mort:true,texte:[`Le deuxième ZAP réveille la cloche pour de bon. Elle sonne, sonne, et la montagne tremble. Une avalanche de neige descend des ruines et vous emporte, vous et votre envie d'impressionner. Maëlle, elle, avait plongé. Elle s'en sort. Elle vous en voudra longtemps de cette mort stupide.`]},
    alf:{texte:[`Vous levez la main. Les trois lettres sont déjà sur vos lèvres. Maëlle vous regarde, et toute la chaleur de la source quitte son visage. « Fais pas ça. »`],
     choix:[
      {t:`Baisser la main. « Je niaisais. »`,va:'niaiser'},
      {t:`Lancer BAS quand même.`,va:'f_alf'}]},
    niaiser:{texte:[`Elle vous fixe un long moment. « Niaise pas avec ça. Jamais. » Puis elle vous éclabousse en plein visage, et la guerre d'eau qui suit finit comme finissent les guerres d'eau entre adultes.`],
     choix:[{t:`Perdre la guerre.`,va:'bain'}],f:basPlus},
    f_alf:{mort:true,titreMort:'Le sort interdit',texte:[`Vous lancez BAS. La voix s'éveille au-dessus de la source, ravie. Elle décrit tout ce qu'elle voit, à pleins poumons, vers le village : la vapeur, la lanterne, Maëlle. Les yeux de Maëlle lancent des éclairs plus vrais que n'importe quel ZAP. « Je t'avais dit : jamais. » Les pierres se referment, la source gèle d'un coup, et vous vous réveillez seul dans la neige, sans rien. Une sorcière qui défend quelque chose ne le défend pas pour rire.`]},
    bain:{texte:[
      `Elle sort de l'eau jusqu'à la taille, sans se presser, et la lanterne fait briller les gouttes sur ses épaules. Elle vous regarde la regarder. Elle ne détourne pas les yeux. Vous non plus.`,
      `« T'as encore tes bottes », dit-elle. Sa voix a baissé d'un ton. « Pis ta veste. Pis tout le reste. » Elle tend la main vers le premier bouton, puis s'arrête, les doigts à un pouce de vous. « Dis-le, si tu veux que j'arrête. »`],
     choix:[
      {t:`« Arrête pas. »`,va:'vapeur',f:plus(1)},
      {t:`Lui prendre la main et la poser vous-même sur votre cœur, qui cogne.`,va:'vapeur',f:plus(1)},
      {t:`Faire une blague, parce que vous avez le vertige.`,va:'bainblague'}]},
    bainblague:{texte:[`« J'ai peur que mes lunettes s'embuent. » Elle éclate de rire, vous les enlève elle-même et les pose sur une pierre. « Là. Tu vois plus rien. T'as plus d'excuse. » Ses mains sont chaudes de l'eau de la source. Les boutons cèdent un à un.`],
     choix:[{t:`Vous laisser faire.`,va:'vapeur'}]},
    vapeur:{lampe:true,texte:[
      `Vos vêtements font un tas sur la neige. L'eau chaude, la nuit froide, sa peau contre la vôtre, enfin, toute. Elle s'accroche à vous des bras et des jambes. « Un mois », dit-elle contre votre bouche. « Un mois que j'y pense toutes les nuits. Je dormais pus. » Son souffle dans votre cou, ses ongles dans votre dos, ses hanches qui vous cherchent sous l'eau et qui vous trouvent. Elle vous mord l'épaule, pas très doucement, et elle rit contre votre bouche. Plus de regrets, plus de silences, plus de sort interdit : deux adultes qui ont faim l'un de l'autre, et qui ne font plus semblant.`,
      `Elle vous prend en elle sous l'eau, d'un coup de reins, sans vous lâcher des yeux, et elle jure tout bas. Ça dure longtemps, ça fait du bruit, et l'eau déborde sur la neige. Quand elle jouit, elle vous mord l'épaule pour ne pas réveiller la montagne ; vous la suivez de près, le front contre son cou. Après, vous restez emboîtés, les doigts plissés, le souffle court, et il neige dans ses cheveux mouillés sans qu'elle s'en aperçoive.`],
     choix:[
      {t:`Plus tard, rester là, sans rien dire, à regarder les étoiles.`,va:'f_etoiles'},
      {t:`Plus tard, lui demander si c'était aussi bien qu'avant.`,va:'f_question'},
      {t:`Plus tard, sortir le vin d'épices de la colporteuse.`,va:'f_vin',si:a('vin'),f:sac('vin',-1)}]},
    f_etoiles:{fin:'+',texte:[`Vous ne dites rien. Elle non plus. Une étoile filante passe au-dessus de la cloche, et vous ne faites pas de vœu : vous l'avez déjà, contre votre épaule.`],f:{c3:'etoiles'}},
    f_question:{fin:'-',texte:[`Elle vous regarde comme on regarde un enfant qui demande s'il a été sage. « T'es vraiment pas capable de juste être là, hein ? » Elle rit, mais un peu moins. Il faudra apprendre à vous taire au bon moment.`],f:{c3:'question'}},
    f_vin:{fin:'+',texte:[`Vous sortez le flacon. Elle le reconnaît tout de suite. « Le vin de la vieille Agathe ? Elle en donne à personne ! » Vous racontez la charrette. Elle boit une gorgée, vous en donne une. Le vin est chaud, la nuit est froide, et elle vous regarde comme si vous étiez quelqu'un de bien.`],f:{c3:'vin'}}
  }},

  /* ======================= 4. LA NUIT À MARCHER ======================= */
  {titre:'La nuit à marcher',img:'img/zones/CIT024.webp',debut:'debut',scenes:{
    debut:{texte:[
      st=>(({bouder:`Sa cape sur vos deux épaules, votre bouderie est oubliée, ou presque. `,question:`Vous avez promis d'apprendre à vous taire au bon moment. Vous essayez. `,vin:`Le vin d'Agathe vous tient chaud au ventre. `})[F(st).c3]||``)+`Vous ne dormez pas. Vous marchez sans but entre les sapins, sa main dans la vôtre. Les pierres de la vieille cathédrale, la cloche enfoncée dans la montagne, les lumières de la ville en bas. Mia court devant et revient, court devant et revient.`,
      `« Tu me manques quand t'es là aussi, des fois », dit-elle doucement.`],
     choix:[
      {t:`Serrer sa main plus fort, sans rien dire.`,va:'serrer'},
      {t:`Lui demander ce qu'elle veut dire.`,va:'dire'},
      {t:`Faire une blague, pour éviter le sujet.`,va:'blague'},
      {t:`Suivre Mia, qui gratte la neige en grognant, un peu plus loin.`,va:'dalle'}]},
    dalle:{texte:[
      `Mia gratte au pied d'un mur écroulé. Sous la neige, une grande dalle grise. Vous posez le pied dessus : elle sonne creux, et elle bouge.`,
      `Maëlle vous tire en arrière par la manche. « Marche jamais là-dessus. La crypte est dessous, pis la dalle bascule. J'ai mis une pierre blanche à côté pour m'en souvenir. » Elle vous la montre. Mia grogne encore un peu, pour la forme.`],
     choix:[
      {t:`Retenir l'endroit, et reprendre sa main.`,va:'serrer',f:{dalle:1}},
      {t:`« T'es déjà tombée dedans ? »`,va:'dalle2',f:{dalle:1}}]},
    dalle2:{texte:[`« Une fois. » Elle montre une cicatrice blanche, au poignet. « Il y a quelque chose en bas qui garde les tombeaux. Des os, avec une épée. Ça frappe au bruit. Je suis remontée en retenant mon souffle. » Elle sourit, un peu gênée. « J'ai jamais dit ça à personne. En bas, ils pensent que j'ai peur de rien. »`],
     choix:[
      {t:`« Moi, j'ai peur de tout. Ça s'équilibre. »`,va:'dire',f:et(plus(1),{gardienSu:1})},
      {t:`Serrer sa main, et marcher.`,va:'serrer',f:{gardienSu:1}}]},
    serrer:{texte:[`Vous serrez sa main plus fort. C'est votre réponse, et elle la comprend. Vous arrivez au pied de la cloche. La lèvre de bronze dépasse du roc, couverte de givre. Au-dessus, une corniche d'où l'on voit toute la vallée.`],
     choix:[
      {t:`Grimper sur la corniche pour lui montrer la vue.`,va:'grimper'},
      {t:`Vous asseoir contre la cloche, avec elle.`,va:'cloche'},
      {t:`Poser l'oreille contre le bronze de la cloche.`,va:'dessous'},
      {t:`Entrer dans la nef, où brille une lueur pâle.`,va:'spectre'}]},
    dessous:{texte:[`Le bronze est glacé contre votre joue. D'abord, rien. Puis, très loin sous la montagne, quelque chose respire. Lentement. Une respiration si vaste que la cloche vibre à chaque souffle. La cloche n'est pas tombée n'importe où. Elle est tombée là-dessus, comme un couvercle sur une marmite.`,
      `Maëlle est toute pâle. « T'entends, toi aussi ? Je sais pas ce que c'est. C'était là avant la cathédrale, avant l'empereur. Je sais juste qu'elle se retourne dans son sommeil chaque fois que quelqu'un ment à quelqu'un qu'il aime. »`],
     choix:[
      {t:`Écouter encore, pour comprendre.`,va:'abime',test:'cha',rate:'vertige'},
      {t:`Reculer, et prendre la main de Maëlle.`,va:'cloche',f:plus(1)},
      {t:`Frapper la cloche du poing, pour voir.`,va:'vertige'}]},
    vertige:{texte:[`La chose sous la montagne s'arrête de respirer. Elle vous a entendu. Pendant un instant, vous savez exactement combien vous êtes petit, et combien de temps elle a devant elle. Vous tombez à genoux, le nez en sang. Maëlle vous tire en arrière par le col.`],
     choix:[{t:`Reprendre votre souffle contre elle.`,va:'cloche',f:blesse(3)}]},
    abime:{texte:[`Vous écoutez. Sous le souffle, il y a une voix. Une seule, une voix d'homme, très vieille, qui répète trois mots depuis mille ans. Les trois mots que l'empereur n'a jamais dits à l'impératrice tant qu'elle était là. Il les dit maintenant, sous la montagne, à personne. Le voilà, le plus beau sort du couple impérial, celui que Maëlle cherche dans les pierres. Ce n'est pas une formule.`,
      `Vous comprenez. Ces trois mots tiennent la chose endormie. Mais dits tout seul, trop tard, ils tiennent mal : la cloche se fend un peu plus chaque hiver. Il faudrait les dire à quelqu'un qui les entend.`],
     choix:[
      {t:`Le dire à Maëlle, à voix basse.`,va:'cloche',f:et(plus(1),{secret:1})},
      {t:`Le garder pour vous, pour l'instant. Ce n'est pas encore le moment.`,va:'cloche',f:{secret:1}}]},
    spectre:{img:'couple',texte:[`Au milieu de la nef, une femme de brume flotte au-dessus des dalles, une couronne sur la tête. L'impératrice du tableau. Elle vous regarde, puis Maëlle. Sa voix est un vent froid. « Il ne l'a jamais dit. Le dis-tu, toi ? » Le froid vous mord jusqu'aux os.`],
     choix:[
      {t:`Le dire, tout haut, à Maëlle : « Je t'aime. »`,va:'bague'},
      {t:`Demander au spectre de qui elle parle.`,va:'imperatrice'},
      {t:`Lancer ZAP sur le fantôme.`,va:'fantome',cout:2},
      {t:`Reculer et emmener Maëlle loin d'ici.`,va:'cloche',f:blesse(2)}]},
    fantome:{combat:{nom:'Le spectre de l\'impératrice',hab:9,end:6,gagne:'cloche',zap:false,mort:`Le froid du spectre entre dans votre poitrine et n'en ressort plus. Vous mourez avec, sur les lèvres, les trois mots que vous n'avez pas dits.`},texte:[`Elle hurle, et le froid se jette sur vous. Les éclairs la traversent sans rien lui faire : il faudra la repousser à mains nues.`]},
    imperatrice:{img:'couple',f:{imp:1},texte:[
      `« De lui. » Le spectre regarde vers la cloche. « Il m'a bâti la plus haute cathédrale du monde. Je lui demandais trois mots. Je suis partie pour qu'il vienne me chercher. J'ai attendu quarante jours au col. J'entendais sa cloche. » Sa voix tremble comme une flamme. « Une cloche, c'est pas un mot. »`,
      `Elle se tourne vers vous. Le froid redouble. « Et toi ? Tu sonnes des cloches, ou tu parles ? »`],
     choix:[
      {t:`Parler : « Je t'aime », à Maëlle, tout haut.`,va:'bague'},
      {t:`« J'ai écrit une écorce. C'est pareil, non ? »`,va:'fantome',f:blesse(1)},
      {t:`Reculer et emmener Maëlle loin d'ici.`,va:'cloche',f:blesse(2)}]},
    bague:{texte:[`Maëlle vous regarde, saisie. Le spectre sourit, pour la première fois depuis mille ans, et se défait comme de la vapeur. Sur la dalle où elle flottait, il reste une bague d'or, fine, glacée. Maëlle la ramasse et vous la met dans la main. « Garde-la. Elle est à toi, je pense. »`],
     choix:[
      {t:`Sortir avec elle vers la cloche.`,va:'cloche',f:et(sac('bague'),plus(1),{dit:1})},
      {t:`Lui passer la bague au doigt, pour voir.`,va:'bague2',f:et(sac('bague'),{dit:1})}]},
    bague2:{texte:[`Elle retire sa main, très vite, en riant trop fort. « Wô. Une affaire à la fois. » Mais elle ne vous rend pas la bague. Elle défait le lacet de son col, y enfile l'anneau, et le laisse retomber sous sa chemise, contre sa peau. « Je la garde. En attendant. C'est pas un oui. » Ce n'est pas un non.`],
     choix:[{t:`Sortir avec elle vers la cloche.`,va:'cloche',f:et(plus(2),{auCou:1})}]},
    dire:{texte:[
      `Elle cherche ses mots. « L'autre soir, je te contais comment ma mère est morte. Tu regardais le feu. T'as dit "hum". »`,
      `Elle ne vous lâche pas la main, mais elle regarde ailleurs. « Des fois, t'es à côté de moi, pis t'es ailleurs. Dans ta tête, dans tes regrets, dans ton orgueil. Pis moi je te parle, pis tu m'entends pas. »`],
     choix:[
      {t:`« Tu as raison. »`,va:'cloche'},
      {t:`« Toi aussi, tu fais ça. »`,va:'aussi'}]},
    aussi:{texte:[`Elle s'arrête. « Ah, c'est ça qu'on fait ? On compte les points ? » Mia se couche dans la neige entre vous deux, comme pour séparer deux chiens qui grognent.`],
     choix:[
      {t:`« Non. Excuse-moi. Continue. »`,va:'cloche'},
      {t:`« Ben oui, on compte. Et je mène. »`,va:'f_points'}]},
    f_points:{fin:'-',texte:[`Elle lâche votre main. Vous marchez côte à côte jusqu'à la tente, sans vous toucher, chacun sûr de mener au compte. Personne ne gagne à ce jeu-là. Vous le savez tous les deux.`],f:et(plus(-1),{c4:'points'})},
    blague:{texte:[`Vous faites une blague sur vos lunettes, qui gèlent. Elle rit, poliment. Puis elle se tait. Vous sentez que vous venez de refermer une porte qu'elle avait mis du courage à ouvrir.`],
     choix:[
      {t:`Rouvrir la porte : « Pardon. Tu disais ? »`,va:'dire'},
      {t:`Continuer à faire le clown : grimper sur la corniche, au-dessus de la cloche, pour lui montrer la vue.`,va:'grimper'}]},
    grimper:{texte:[`La corniche est couverte de glace. Maëlle vous regarde monter. « T'es pas obligé de me prouver quoi que ce soit, tu sais. »`],
     choix:[
      {t:`Redescendre. Elle a raison.`,va:'cloche'},
      {t:`Vous encorder au pilier et monter jusqu'au bord.`,va:'vue',si:a('corde')},
      {t:`Monter jusqu'au bord, pour lui montrer.`,va:'vue',test:'hab',rate:'falaise'}]},
    vue:{texte:[`Vous arrivez au bord. Toute la vallée est là, blanche sous la lune, et les lumières du village comme des braises. Vous redescendez en tremblant. Maëlle vous attrape par le col. « Si tu refais ça, je te tue moi-même. » Elle vous embrasse quand même.`],
     choix:[{t:`Vous asseoir contre la cloche, avec elle.`,va:'cloche'}]},
    falaise:{mort:true,texte:[`La vue est magnifique, une demi-seconde. Puis la glace cède sous votre botte. La dernière chose que vous entendez, c'est la cloche, qui résonne de votre chute, un long coup grave dans la nuit.`]},
    cloche:{texte:[
      `Au pied de la cloche, vous vous asseyez contre le bronze froid. Elle pose la tête sur votre épaule. Après un long moment, elle dit : « J'ai reçu une lettre. De la cour de l'Empereur. Ils ont entendu parler de mes fouilles. Ils m'offrent une charge de sorcière impériale. À la capitale. Loin. Un toit de pierre, du bois tout l'hiver, des livres. Ils envoient un traîneau me chercher. Après-demain, à l'aube. »`,
      `Elle ne vous regarde pas. « Ça fait six hivers que je dors sous une toile. Je sais pas quoi faire. »`],
     choix:[
      {t:`« Si c'est ton rêve, vas-y. Je t'aime assez pour ça. »`,va:'f_va',f:{cour:'va'}},
      {t:`« Tu peux pas me faire ça, pas maintenant. »`,va:'f_pas',f:{cour:'pas'}},
      {t:`« Et si je venais avec toi ? »`,va:'f_avec',f:{cour:'avec'}},
      {t:`Ne rien dire. Attendre qu'elle décide.`,va:'f_rien',f:{cour:'rien'}},
      {t:`« La vieille à la charrette m'a dit de te méfier des traîneaux. »`,va:'mefie',si:st=>F(st).marqueVue}]},
    mefie:{img:'colporteuse',texte:[
      `« La vieille Agathe t'a dit ça ? » Maëlle se redresse. « Elle le sait mieux que personne. Elle avait vingt ans, pis des sorts plein les mains. La cour lui a offert une charge. Elle a dit non. Ils sont montés la chercher pareil. » Elle se tait un moment. « Il lui reste son vin d'épices. C'est tout ce qu'ils lui ont laissé. »`,
      `Elle replie la lettre, lentement. « Je sais ce que c'est, la cour. Mais j'ai plus vingt ans, je gèle six mois par année, pis personne m'a jamais rien offert d'autre. Dis-moi pas quoi faire. Dis-moi ce que t'en penses. »`],
     choix:[
      {t:`« Si c'est ton rêve, vas-y. Je t'aime assez pour ça. »`,va:'f_va',f:{cour:'va'}},
      {t:`« Tu peux pas me faire ça, pas maintenant. »`,va:'f_pas',f:{cour:'pas'}},
      {t:`« Et si je venais avec toi ? »`,va:'f_avec',f:{cour:'avec'}},
      {t:`Ne rien dire. Attendre qu'elle décide.`,va:'f_rien',f:{cour:'rien'}}]},
    f_va:{fin:'+',texte:[`Elle se tourne vers vous, surprise. « T'es sérieux ? » Vous l'êtes, et ça vous fend le cœur en deux, proprement, comme une bûche. Elle le voit. Elle vous embrasse, longtemps, ses mains froides dans votre col. « T'es pas facile à quitter, tu sais. » Elle ne dit pas qu'elle part. Elle ne dit pas qu'elle reste.`]},
    f_pas:{fin:'-',texte:[`Elle se raidit contre vous. « Je te demande pas la permission. Je te demande ce que t'en penses. » Elle se décolle de votre épaule. « Six hivers sous une toile. T'étais où, les cinq premiers ? » Vous ne répondez rien de mieux. La cloche est froide dans votre dos. Maëlle, à un pied de vous, l'est encore plus.`]},
    f_avec:{fin:'+',texte:[`Elle éclate de rire, puis elle se tait. « Toi, à la cour ? Avec ta veste rouge pis ta chienne ? Ils mangent des gars comme toi au déjeuner, là-bas. » Mia remue la queue, comme si c'était oui. Maëlle vous regarde longtemps, et vous voyez qu'elle fait le compte de ce que vous laisseriez ici : la cabane, la jument, tout. « On verra. »`]},
    f_rien:{fin:'-',texte:[`Vous ne dites rien. Elle attend. Le silence dure trop longtemps. « C'est ça que je veux dire, quand je dis que tu me manques quand t'es là », souffle-t-elle. Elle se lève, secoue la neige de sa jupe et rentre vers la tente. Vous la suivez à dix pas, comme un chien qui a fait un mauvais coup.`]}
  }},

  /* ======================= 5. LE MOMENT DE VÉRITÉ ======================= */
  {titre:'Le moment de vérité',img:'img/zones/portraits/CIT-flavie.webp',legende:'Maëlle',debut:'debut',scenes:{
    debut:{texte:[
      `L'aube n'est pas encore là. Près du feu de la tente, elle vous regarde longuement, de ce regard qui lit en vous comme dans un grimoire ouvert.`,
      st=>F(st).cour?`La lettre de la cour est posée entre vous, sur une caisse, avec son gros sceau rouge. Personne n'y touche.`:`Vous n'avez pas desserré les dents depuis que vous avez compté les points. Elle tourne et retourne quelque chose dans sa poche : un papier, on dirait. Elle ne vous le montre pas.`,
      st=>`« Tu pètes des coches, tu me repousses, pis après tu reviens avec tes cœurs.${F(st).dit?` Tu me dis que tu m'aimes devant un fantôme, pis dix minutes après t'es reparti dans ta tête.`:``}${F(st).bas?` Pis ton maudit sort, que t'as failli me lancer dans la face.`:``} Je sais plus. »`,
      `C'est le moment de vérité.`],
     choix:[
      {t:`« Je sais. Je travaille là-dessus. Reste. »`,va:'reste'},
      {t:`Vous justifier. Expliquer. Plaider.`,va:'dispute'},
      {t:`L'embrasser au lieu de répondre.`,va:'baiser'}]},
    baiser:{texte:[`Elle vous rend le baiser. Puis elle se recule, doucement. « Ça, tu sais faire. C'est le reste que je te demande. »`],
     choix:[
      {t:`« Reste. »`,va:'reste'},
      {t:`Vous vexer.`,va:'dispute'}]},
    dispute:{texte:[
      `La dispute éclate comme un orage d'été : rapide, violente, injuste des deux côtés. Vous lui dites qu'elle aime mieux ses pierres que les vivants. Elle vous dit que vous aimez mieux vos regrets qu'elle. Des mots que vous regrettez avant même qu'ils aient fini de sonner.`,
      st=>`Elle se lève, prend sa lanterne et s'en va dans le noir des ruines.${a('pierre')(st)?` Sur le seuil, elle lance sans se retourner : « Pis ma pierre dorée, tu penses que je le sais pas ? »`:``} Mia vous regarde, regarde le noir, et se couche à mi-chemin, entre les deux.`],
     choix:[
      {t:`La suivre tout de suite, dans le noir.`,va:'noir'},
      {t:`Attendre une heure, puis lui faire porter par Mia une écorce avec juste un cœur.`,va:'coeur'},
      {t:`Rentrer à Saint-David-de-Falardeau. C'est elle qui est partie.`,va:'descente'}]},
    descente:{texte:[`Vous descendez seul, les poings dans les poches. Mia ne vous suit pas : elle est restée là-haut, couchée entre vous deux, à ne pas choisir. À mi-côte, vous vous retournez, malgré vous. Dans les ruines, une lanterne clignote. Une fois. Deux fois. Puis plus rien.`],
     choix:[
      {t:`Remonter. En courant.`,va:'appeler',f:blesse(1)},
      {t:`Continuer. Elle avait juste à ne pas partir.`,va:'f_partir'}]},
    noir:{texte:[`Vous courez entre les pierres, sans prendre le temps d'allumer votre lanterne. Vous entendez Mia aboyer quelque part derrière. Le sol sonne creux sous vos pieds : vous êtes au-dessus de la crypte.`],
     choix:[
      {t:`Continuer à courir, plus vite.`,va:'chute',test:'cha',rate:'crypte'},
      {t:`Vous souvenir de la pierre blanche, et contourner la dalle qui bascule.`,va:'appeler',si:st=>F(st).dalle},
      {t:`Vous arrêter et l'appeler par son nom.`,va:'appeler'}]},
    crypte:{mort:true,texte:[`Une dalle bascule sous votre pied. Vous tombez dans la crypte de la vieille cathédrale, et personne n'est là pour vous tendre la main. Maëlle vous cherche jusqu'au matin. Elle vous trouve, et elle ne pardonnera jamais à la montagne.`]},
    chute:{texte:[`Une dalle bascule sous votre pied. Vous tombez dans la crypte, sur le dos. Dans le noir, quelque chose bouge entre les tombeaux. Des os qui claquent. Un gardien de la crypte, une épée rouillée à la main.`],
     choix:[
      {t:`Le combattre dans le noir.`,va:'gardien'},
      {t:`Lancer LUM pour voir la sortie et vous enfuir.`,va:'appeler',cout:1},
      {t:`Retenir votre souffle, comme Maëlle l'a fait, et chercher l'escalier à tâtons.`,va:'appeler',si:st=>F(st).gardienSu,test:'hab',rate:'gardien'},
      {t:`Crier le nom de Maëlle.`,va:'gardien',f:blesse(1)}]},
    gardien:{combat:{nom:'Le gardien de la crypte',hab:7,end:6,gagne:'coffre',mort:`L'épée rouillée trouve votre cœur dans le noir. Maëlle vous cherche jusqu'au matin. Elle vous trouve, et elle ne pardonnera jamais à la montagne.`},texte:[`Il frappe au bruit. Vous frappez à l'instinct. Autour de vous, dans les niches, d'autres os, avec des bottes encore aux pieds : ceux qui sont tombés ici avant vous, et que personne n'est venu chercher.`]},
    coffre:{texte:[`Le gardien retombe en tas d'os. Derrière lui, sur un tombeau, un coffret de fer que personne n'a ouvert depuis mille ans. Le sceau impérial brille dans le noir. Les sceaux impériaux sont rarement là pour faire joli.`],
     choix:[
      {t:`L'ouvrir doucement, du bout des doigts.`,va:'lettre',test:'hab',rate:'dard'},
      {t:`Lancer LUM pour regarder la serrure d'abord.`,va:'lettre',cout:1},
      {t:`Le laisser : Maëlle vous attend.`,va:'appeler'}]},
    dard:{texte:[`Un dard jaillit de la serrure et se plante dans votre main. Elle enfle, elle brûle. Le coffret s'ouvre quand même.`],
     choix:[{t:`Regarder dedans, en suçant votre main.`,va:'lettre',f:blesse(3)}]},
    lettre:{img:'couple',texte:[`Dedans, une seule feuille de parchemin, pliée en quatre. L'écriture de l'empereur. « Je t'écris cette lettre pour la trois centième fois. Je ne te l'enverrai pas plus que les autres. Reviens. » Il n'y a pas de date. L'encre a bu des larmes, ou de la pluie.`],
     choix:[
      {t:`La glisser dans votre veste, remonter et appeler Maëlle.`,va:'appeler',f:sac('lettre')},
      {t:`La remettre à sa place : elle ne vous était pas adressée. Remonter les mains vides.`,va:'appeler'}]},
    appeler:{texte:[`Vous criez son nom. Une fois. Deux fois. Une lanterne s'allume entre les pierres, tout près. Elle était assise là, à trois pas, à pleurer en silence.`],
     choix:[
      {t:`Vous asseoir à côté d'elle.`,va:'coeur2'},
      {t:`Poser votre lanterne entre vous deux, et attendre qu'elle parle la première.`,va:'ecouter'}]},
    ecouter:{texte:[st=>`Vous attendez. C'est long. Vous n'avez jamais été bon là-dedans. Puis elle parle, sans vous regarder. « Je suis pas partie pour partir. Je suis partie pour voir si tu viendrais. » Elle s'essuie le nez avec sa manche. « C'est niaiseux. Je le sais. »${F(st).imp?` Vous pensez à l'impératrice, qui a attendu quarante jours au col.`:``}`],
     choix:[
      {t:`« Je suis venu. » Puis, tout bas : « Reste. »`,va:'reste',f:plus(1)},
      {t:`Lui faire remarquer que c'est un piège, de partir pour voir si on vous suit.`,va:'f_phrases'}]},
    coeur:{texte:[
      `Vous attendez une heure, seul devant le feu, à écouter le vent. Puis vous gravez un cœur sur une écorce. Rien d'autre : des mots, ce soir, vous en avez assez dit.`,
      `Vous sifflez. Mia vient, prend l'écorce, et part dans le noir. Elle revient au bout d'un long moment, la queue basse, la gueule vide. Vous pensez que c'est fini. Puis une lanterne s'allume entre les pierres. Maëlle revient, les yeux rouges, l'écorce à la main.`],
     choix:[{t:`La regarder venir.`,va:'coeur2'}]},
    coeur2:{texte:[`Elle s'assoit à côté de vous, sans rien dire. Vous sentez que ce que vous direz maintenant comptera plus que tout le reste.`],
     choix:[
      {t:`« Reste. »`,va:'reste'},
      {t:`Lui tendre la lettre trouvée dans la crypte, sans un mot.`,va:'lire',si:a('lettre')},
      {t:`Vous excuser longuement, avec de belles phrases.`,va:'f_phrases'}]},
    lire:{img:'couple',f:{lu:1},texte:[
      `Elle déplie le parchemin à la lueur de la lanterne. Elle lit. Ses lèvres bougent. « Pour la trois centième fois… » Elle s'arrête, la main sur la bouche. « Il les a toutes écrites. Il en a envoyé aucune. Toute sa vie. »`,
      `Elle replie la lettre et vous la rend. « Garde-la. Pis fais-moi plaisir : finis pas comme lui. »`],
     choix:[
      {t:`« Reste. »`,va:'reste',f:plus(1)},
      {t:`Lui expliquer longuement en quoi vous êtes différent de lui.`,va:'f_phrases'}]},
    f_phrases:{fin:'-',texte:[`Vous parlez longtemps. C'est bien dit, c'est sincère, c'est trop. Elle vous écoute jusqu'au bout, puis elle pose un doigt sur vos lèvres. « T'avais juste à dire un mot. » Elle reste quand même. Mais quelque chose s'est fatigué en elle.`],f:{c5:'phrases'}},
    f_partir:{fin:'-',texte:[`Vous finissez de descendre, seul. En bas, votre cabane est froide. Vous allumez le poêle en vous répétant que vous aviez raison. Le poêle s'en fiche.`],f:et(plus(-2),{miaHaut:1,c5:'partir'})},
    reste:{texte:[
      `« Reste. » Un mot. Pas d'excuses fleuries, pas de plaidoyer. Juste la vérité, dite comme un homme qui a compris.`,
      `Ses yeux s'embuent un peu. Elle détesterait que vous le disiez.`],
     choix:[
      {t:`Ne pas le dire.`,va:'nuit'},
      {t:`Le dire quand même, doucement : « T'as les yeux mouillés. »`,va:'f_yeux'}]},
    nuit:{lampe:true,texte:[
      `Elle reste. Elle souffle la lanterne. Dans le noir de la tente, il n'y a plus que les braises, sa respiration, et le froissement de la peau d'ours qu'on écarte. « Viens ici », dit-elle. Ce n'est pas une question.`,
      `Cette fois, personne n'est pressé. Elle vous déshabille elle-même, lentement, en regardant ce qu'elle fait. Elle prend son temps, et elle vous apprend à prendre le vôtre : elle dit où, elle dit comment, elle dit « attends ». Dehors, la neige tombe sur la toile. Le vieux tableau du couple impérial, accroché au mât, regarde poliment ailleurs.`,
      `Ça ne ressemble pas à la source. Il n'y a plus de faim ni de hâte. C'est lent, c'est grave. Elle vous veut sur elle, de tout votre poids, et quand vous entrez en elle, elle noue ses jambes dans votre dos. Elle garde les yeux ouverts tout le long et elle vous demande de garder les vôtres. À la fin, elle a de nouveau les yeux mouillés, et cette fois ce n'est pas de la peine. Elle ne vous laisse pas sortir d'elle. Vous vous endormez comme ça.`],
     choix:[
      {t:`Plus tard, lui dire merci. Juste merci.`,va:'f_reste'},
      {t:`Plus tard, vous endormir le premier, la tête sur son ventre.`,va:'f_reste',f:plus(1)}]},
    f_reste:{fin:'+',texte:[`Elle reste. Et la conversation devient ce qu'elle devient toujours avec elle : honnête jusqu'à faire mal, tendre jusqu'à faire fondre. Elle parle de ses peurs, vous des vôtres. Deux adultes cabossés qui se choisissent quand même, un soir à la fois.`],f:plus(1)},
    f_yeux:{fin:'+',texte:[`« Ta gueule », dit-elle en riant à travers ses larmes. Elle vous frappe l'épaule, puis elle se blottit contre vous. Elle reste. Vous parlez jusqu'à ce que le feu ne soit plus que des braises.`]}
  }},

  /* ======================= 6. LA TEMPÊTE ======================= */
  {titre:'La tempête',img:'img/zones/CIT038.webp',debut:'debut',scenes:{
    debut:{texte:[
      st=>F(st).miaHaut?`Le lendemain, une tempête tombe sur la montagne. Vers midi, Maëlle frappe à votre porte, couverte de neige, affolée. « Mia s'est sauvée. Je l'ai cherchée partout. Je pense qu'elle est montée vers la cloche. »`:`Au matin, une tempête tombe sur la montagne. Le vent hurle entre les pierres. Vous vous réveillez dans la tente : Mia n'est plus là. Ses traces partent vers la cloche, et la neige les efface déjà.`,
      st=>F(st).miaHaut?`« Elle dormait. Elle a levé la tête d'un coup, comme si tu l'appelais. Y avait personne. Elle est partie pareil. »`:`Cette nuit, à travers votre sommeil, vous avez entendu quelqu'un l'appeler. C'était votre voix. Ce n'était pas vous.`,
      `Je dois retrouver Mia. Comme le premier jour.`],
     choix:[
      {t:`Partir tout de suite, avec Maëlle.`,va:'ensemble'},
      {t:`Dire à Maëlle de rester à l'abri, et partir seul.`,va:'seul'},
      {t:`Lancer BAS : la voix qui sait tout saura où est Mia.`,va:'alf'}]},
    alf:{texte:[`Maëlle vous attrape le poignet avant que vous ayez fini la première lettre. « Je sais que t'as peur. Moi aussi. Mais si tu lances ça, je m'en vais, pis je reviens pas. »`],
     choix:[
      {t:`Baisser la main. Chercher Mia à la façon des hommes : en marchant.`,va:'ensemble',f:basPlus},
      {t:`Vous dégager et lancer BAS. C'est votre chienne.`,va:'f_alf'}]},
    f_alf:{mort:true,titreMort:'Le sort interdit',texte:[`La voix trouve Mia en un instant, c'est vrai. « Sous la cloche ! » Elle le crie à toute la montagne. Puis, comme elle ne sait pas s'arrêter, elle crie le reste : vos disputes, vos nuits, ce que Maëlle vous a dit à l'oreille et ce qu'elle n'avait dit à personne. Quand vous vous retournez, Maëlle n'est plus là. Ni la tente, ni la source, ni le tableau. Les ruines sont vides, comme si elle n'avait jamais existé. Vous redescendez avec votre chienne, et vous ne riez plus jamais tout à fait.`]},
    seul:{texte:[`Maëlle vous regarde comme si vous l'aviez giflée. « Je suis pas en sucre. C'est ma chienne aussi, astheure. »`],
     choix:[
      {t:`« Tu as raison. Viens. »`,va:'ensemble'},
      {t:`« Reste ici, je te dis. »`,va:'solo',f:{solo:1}}]},
    solo:{texte:[`Vous partez seul dans la tempête. Le vent vous gifle, la neige vous aveugle. Au pied de la cloche, deux chemins : la corniche glacée, qui monte, ou le ruisseau gelé, qui contourne.`],
     choix:[
      {t:`La corniche : c'est plus court.`,va:'corniche'},
      {t:`La corniche, encordé à la lèvre de la cloche.`,va:'cordee',si:a('corde')},
      {t:`Le ruisseau : c'est plus sûr.`,va:'ruisseau',f:{solo:1}}]},
    cordee:{texte:[`Le vent vous arrache deux fois de la paroi, et deux fois la corde vous retient. Vous arrivez au-dessus de la cloche. En bas, sous la lèvre de bronze, une petite boule noire et blanche tremble : Mia. Entre elle et le ruisseau, une masse blanche, grosse comme une charrette, monte et descend lentement. Un ours des neiges. Il dort. Pour l'instant.`],
     choix:[
      {t:`Descendre derrière lui, sans un bruit.`,va:'glaceMia',test:'hab',rate:'ours',f:{dort:1}},
      {t:`Faire tomber un paquet de neige, plus loin, pour l'attirer ailleurs.`,va:'glaceMia',test:'cha',rate:'ours',f:{ours:1}},
      {t:`Lui tomber dessus pendant qu'il dort.`,va:'ours'}]},
    corniche:{mort:true,texte:[`La corniche est plus courte, en effet. Surtout pour descendre. Le vent vous décroche au troisième pas. Maëlle vous retrouve au printemps, Mia à côté de vous : elle ne vous avait jamais quitté.`]},
    ensemble:{texte:[`Vous partez tous les deux dans la tempête, encordés, sa lanterne et la vôtre. Le vent hurle. À mi-chemin, Maëlle glisse et tombe. Elle se relève en grimaçant : sa cheville a tourné.`],
     choix:[
      {t:`La porter jusqu'à l'abri des ruines, puis repartir chercher Mia.`,va:'porter'},
      {t:`La laisser là, sous un rocher, et courir chercher Mia.`,va:'laisser'},
      {t:`La porter, et chercher Mia en même temps, en criant son nom.`,va:'crier'}]},
    voix:{texte:[`Dans le vent, une voix vous appelle par votre nom. C'est la voix de Maëlle. Elle vient de la gauche, du côté du ravin. Mais Maëlle est contre vous, sur votre dos, et elle ne dit rien. Elle a entendu, elle aussi. « C'est pas moi », souffle-t-elle. « Réponds pas. Les choses qui vivent dans les tempêtes apprennent les voix de ceux qu'on aime. »`],
     choix:[
      {t:`Ne pas répondre, et marcher droit devant.`,va:'glaceMia',f:{ensemble:1}},
      {t:`Répondre, pour voir ce que c'est.`,va:'glaceMia',test:'cha',rate:'mimique',f:{ensemble:1}},
      {t:`Lancer LUM vers la voix.`,va:'mimique',cout:1}]},
    mimique:{combat:{nom:'La voix du vent',hab:8,end:7,gagne:'glaceMia',mort:`La chose vous emmène dans le ravin, en vous parlant tout le long avec la voix de Maëlle. La vraie crie votre nom derrière vous. Vous ne savez plus laquelle écouter.`},texte:[`Dans la lueur, une forme longue et blanche, sans visage, avec une bouche où il faudrait des yeux. Elle dit « Reste » avec la voix de Maëlle. Maëlle, la vraie, descend de votre dos et ramasse une pierre.`],f:{ensemble:1}},
    porter:{texte:[`Vous la portez sur votre dos jusqu'à la tente. Elle ne dit rien, le visage dans votre cou. Vous allumez le feu, vous lui bandez la cheville. Elle vous attrape la main. « Ramène-la. Pis reviens. »`],
     choix:[{t:`Repartir dans la tempête.`,va:'ruisseau',f:{portee:1}}]},
    laisser:{texte:[`Vous la laissez sous un rocher, avec votre cape. « J'en ai pour une minute. » Elle hoche la tête, les dents serrées, la cheville déjà enflée dans sa botte. Une minute, dans une tempête, c'est long. Par des temps pareils, des gens du village sont morts à cent pas de leur porte.`],
     choix:[
      {t:`Courir vers la cloche.`,va:'ruisseau',f:{laissee:1}},
      {t:`Non. Revenir sur vos pas et la porter jusqu'à la tente d'abord.`,va:'porter'}]},
    crier:{texte:[`Vous avancez lentement, Maëlle sur le dos, en criant le nom de Mia dans le vent. Elle crie avec vous. Vos deux voix ensemble portent plus loin qu'une seule. Et puis, très loin, un aboiement.`],
     choix:[{t:`Suivre l'aboiement.`,va:'voix',f:{ensemble:1}}]},
    ruisseau:{texte:[`Vous suivez le ruisseau gelé jusqu'au pied de la cloche. Sous la lèvre de bronze, là où la neige ne tombe pas, une petite boule noire et blanche tremble. Mia. Mais entre elle et vous, quelque chose de très gros se lève de sa sieste d'hiver : un ours blanc des montagnes, réveillé par la tempête, et de très mauvaise humeur.`],
     choix:[
      {t:`L'affronter pour arriver jusqu'à Mia.`,va:'ours'},
      {t:`Lancer FEU pour le faire reculer.`,va:'glaceMia',cout:1,test:'cha',rate:'ours',f:{ours:1}},
      {t:`Lui jeter votre galette, loin, dans la neige.`,va:'glaceMia',si:a('galette'),f:et(sac('galette',-1),{ours:1})}]},
    ours:{combat:{nom:'L\'ours des neiges',hab:9,end:10,gagne:'glaceMia',mort:`L'ours vous couche dans la neige d'un seul coup de patte. Mia aboie jusqu'à ce que la tempête couvre sa voix.`},texte:[`Il se dresse. Debout, il fait deux fois votre taille, et sa gueule fume. Un coup de patte pareil ouvre un homme comme un sac de grain. ZAP ne sera pas de trop.`],f:{ours:1}},
    glaceMia:{texte:[st=>F(st).ours?`L'ours s'éloigne dans la tempête. Mia a une patte prise dans une fente de la glace.`:F(st).dort?`Vous posez le pied dans la neige à dix pas de l'ours. Il ronfle. Mia vous a vu. Elle ne jappe pas : elle a compris. Elle a une patte prise dans une fente de la glace, et du sang gelé autour.`:`L'aboiement vous mène au pied de la cloche. Sous la lèvre de bronze, là où la neige ne tombe pas, une petite boule noire et blanche tremble : Mia. Elle a une patte prise dans une fente de la glace. Maëlle glisse de votre dos et rampe jusqu'à elle.`],
     choix:[
      {t:`Casser la glace à mains nues, doucement.`,va:'abri'},
      {t:`Poser sur la glace le caillou tiède du troll.`,va:'abri',si:a('caillou'),f:{caillouGlace:1}},
      {t:`Lancer FEU sur la glace pour aller plus vite.`,va:'feuglace'}]},
    abri:{texte:[
      st=>`${F(st).caillouGlace?`Le caillou chauffe doucement, la glace s'ouvre comme une main, et Mia est libre. `:``}La tempête redouble. On ne voit plus le ruisseau, ni les ruines, ni rien. Il n'y a qu'un abri : la lèvre de la cloche, au-dessus de vous, large comme un toit.`,
      st=>F(st).dort&&!F(st).ours?`L'ours dort toujours, à dix pas. Vous partagez son toit, le plus loin possible de lui.`:``,
      st=>F(st).secret?`Sous le bronze, il fait presque doux. Vous savez pourquoi : la chose endormie respire, juste en dessous, et son souffle est tiède. La vieille voix de l'empereur répète ses trois mots, pour personne.`:`Sous le bronze, il fait presque doux. Un souffle tiède monte du roc, lent, régulier. Vous préférez ne pas savoir d'où il vient.`],
     choix:[
      {t:`Attendre là que le vent tombe, Mia dans votre veste.`,va:'trouvee'},
      {t:`Repartir tout de suite : Maëlle est seule sous son rocher.`,va:'rocher',si:st=>F(st).laissee},
      {t:`Suivre la petite flamme bleue qui danse dans la tempête : celle-là, vous la connaissez.`,va:'trouvee',si:st=>F(st).follet},
      {t:`Rentrer tout de suite, à travers la tempête.`,va:'trouvee',test:'hab',rate:'egare'}]},
    rocher:{f:{rocher:1},texte:[`Le rocher est là. Votre cape est là. Pas Maëlle. Dans la neige, des traces de bottes s'en vont vers le ravin. À côté d'elles, d'autres traces, longues, sans talons. Dans le vent, sa voix vous appelle. Par la gauche. Et par la droite aussi.`],
     choix:[
      {t:`Aller vers la voix qui vous traite de grand niaiseux.`,va:'trouvee',f:plus(1)},
      {t:`Aller vers la voix qui dit « Viens, mon amour ».`,va:'mimique2'}]},
    mimique2:{combat:{nom:'La voix du vent',hab:8,end:7,gagne:'trouvee',mort:`La chose vous emmène dans le ravin, en vous parlant tout le long avec la voix de Maëlle. La vraie crie votre nom, très loin. Vous ne savez plus laquelle écouter.`},texte:[`Ce n'est pas Maëlle. C'est long, blanc, sans visage, avec une bouche où il faudrait des yeux. Maëlle ne vous a jamais appelé « mon amour » de sa vie. Vous auriez dû y penser.`]},
    egare:{texte:[`Vous perdez le ruisseau au bout de vingt pas. Vous tournez en rond une heure, la chienne contre vous, de la glace dans les cils. C'est Mia qui retrouve le chemin, au flair, en vous tirant par la manche. Elle a plus de jugement que vous. Ce n'est pas nouveau.`],
     choix:[{t:`La suivre.`,va:'trouvee',f:blesse(3)}]},
    feuglace:{texte:[`La glace fond d'un coup, et Mia avec elle glisse dans l'eau noire du ruisseau. Vous plongez le bras jusqu'à l'épaule et vous la rattrapez par le foulard. Elle tousse, elle tremble, mais elle vit. Vous aussi, de justesse.`],
     choix:[{t:`La serrer contre vous, et chercher un abri.`,va:'abri',f:blesse(2)}]},
    trouvee:{img:'mia',texte:[
      `Mia vous lèche tout le visage, en gémissant comme un chiot. Vous la serrez dans votre veste.`,
      st=>F(st).rocher?`Maëlle sort de derrière un sapin, une grosse branche à la main, bleue de froid. « Une minute, hein ? Y avait une affaire qui parlait avec ma voix. Je l'ai pas attendue. » Elle lâche la branche et attrape Mia.`:F(st).ensemble?`Maëlle pleure et rit, le nez dans le poil mouillé de Mia. « Je t'avais dit que c'était ma chienne aussi. »`:F(st).laissee?`Vous revenez au rocher en courant. Maëlle est là, bleue de froid, furieuse et soulagée. « Une minute, hein ? »`:F(st).portee?`Vous rentrez à la tente. Maëlle vous attend devant le feu, la cheville bandée, le cou tendu vers la porte. Elle ne dit rien : elle ouvre les bras, et Mia saute dedans.`:`Vous rentrez. Maëlle est debout dehors, dans le vent, depuis votre départ, on dirait. Elle a les bras croisés et les lèvres bleues. Elle prend Mia, puis elle vous regarde. « La prochaine fois que tu me dis de rester, je te suis pareil. »`],
     choix:[
      {t:`Dire à Maëlle que vous avez eu peur de la perdre, elle aussi.`,va:'f_peur'},
      {t:`Faire le héros : « C'était rien. »`,va:'f_heros'},
      {t:`Lui reprocher d'avoir laissé Mia sortir.`,va:'f_reproche'}]},
    f_peur:{fin:'+',texte:[`Elle vous regarde longtemps. « Moi aussi », dit-elle. C'est tout. C'est assez. Le soir, vous dormez tous les trois devant le feu, Mia au milieu, comme une petite famille de fortune.`],f:et(plus(1),{c6:'peur'})},
    f_heros:{fin:'-',texte:[`« C'était rien », dites-vous, en claquant des dents. Elle lève les yeux au ciel. « T'es ben con. » Elle vous enroule quand même dans une couverture. Mais vous avez encore gardé pour vous ce qui comptait.`],f:{c6:'heros'}},
    f_reproche:{fin:'-',texte:[`Le silence tombe comme une pierre. « Tu penses que je l'ai fait exprès ? » Elle détourne la tête. Mia, entre vous deux, regarde l'un puis l'autre. Même elle a l'air déçue de vous.`],f:et(plus(-2),{c6:'reproche'})}
  }},

  /* ======================= 7. L'AUBE ======================= */
  {titre:'L\'aube',img:'img/zones/CIT-tableau-imperial.webp',legende:'Le portrait du couple impérial',debut:'debut',scenes:{
    debut:{texte:[
      st=>(({peur:`Vous avez dormi tous les trois devant le feu, Mia au milieu. `,reproche:`Vous avez dormi dos à dos, Mia entre vous deux. `,heros:`Vous avez toussé toute la nuit, en héros. `})[F(st).c6]||``)+`La tempête est passée. L'aube se lève sur les ruines, pâle et rose. En bas, sur la route, un traîneau aux couleurs de l'Empereur attend : on est venu chercher la sorcière pour la cour.`,
      st=>!F(st).cour?`Maëlle sort enfin de sa poche le papier qu'elle froissait depuis deux jours : une lettre de la cour. On lui offre une charge de sorcière impériale, à la capitale. « Je voulais te le dire l'autre nuit, à la cloche. Mais on comptait les points. » Sa malle est prête. Elle ne vous dit pas si elle part.`:F(st).cour==='va'?`Maëlle a sa malle prête. Elle vous regarde. « T'as dit que tu m'aimais assez pour me laisser partir. Je m'en souviens. »`:F(st).cour==='avec'?`Maëlle a sa malle prête, et une deuxième, vide. « Celle-là, c'est pour tes affaires. Si t'étais sérieux. »`:`Maëlle a sa malle prête. Elle ne vous a pas encore dit si elle partait.`,
      `Dans la tente, le vieux tableau du couple impérial vous regarde, joue contre joue.`],
     choix:[
      {t:`« Reste. » Juste ça.`,va:'reste'},
      {t:`Porter sa malle jusqu'au traîneau, en souriant.`,va:'porter'},
      {t:`Monter dans le traîneau avec elle et Mia.`,va:'monter',si:st=>F(st).cour==='avec'},
      {t:`Rester les bras croisés : si elle veut partir, qu'elle parte.`,va:'bras'},
      {t:`Descendre d'abord parler au cocher, d'homme à homme.`,va:'cocher'},
      {t:`Lancer BAS : la grosse voix fera fuir les chevaux.`,va:'f_alf'}]},
    cocher:{f:{su:1},texte:[st=>`Vous descendez seul jusqu'au traîneau. Le cocher est un grand gars poli. Trop poli. Quand il se penche pour flatter ses chevaux, son manteau bâille : dessous, une cotte de mailles, et un fer à marquer, comme ceux qu'on pose sur l'épaule des sorcières qui disent non à la cour.${F(st).marqueVue?` Vous avez déjà vu la marque que ça laisse : sur l'épaule d'une vieille, dans la côte.`:``}`],
     choix:[
      {t:`Remonter prévenir Maëlle.`,va:'prevenir'},
      {t:`L'attaquer tout de suite, par surprise.`,va:'duel',f:{surprise:1}},
      {t:`Lui offrir votre bourse pour qu'il reparte sans elle.`,va:'bourse'}]},
    bourse:{texte:[`Il soupèse la bourse, la glisse dans sa botte, et sourit. « Merci bien. Je repars avec elle quand même. » Vous venez de payer un chasseur de sorcières pour rien. Il a déjà la main sur l'épée.`],
     choix:[
      {t:`Vous battre.`,va:'duel',f:{surprise:1}},
      {t:`Crier vers les ruines : « Maëlle ! C'est pour toi ! »`,va:'sorciere',f:{appel:1}}]},
    prevenir:{texte:[`« Un fer à marquer. » Maëlle ne pâlit pas. Elle noue ses cheveux. « Je m'en doutais. La cour offre jamais rien sans tenir la laisse. » Elle vous regarde. « Bon. Astheure qu'on sait ça. Toi, qu'est-ce que tu veux ? »`],
     choix:[
      {t:`« Toi. Ici. Reste. »`,va:'chasseur',f:plus(1)},
      {t:`« Je veux te voir lui régler son compte. »`,va:'sorciere',f:{monteDeja:1}},
      {t:`« Qu'on parte tous les trois par le col, avant qu'il monte. »`,va:'f_col'}]},
    f_col:{fin:'+',texte:[`Vous roulez la tente, le tableau dedans. Vous passez par le col, derrière la cloche, là où l'impératrice a attendu quarante jours que quelqu'un vienne. Vous, vous y passez ensemble, avec une chienne qui court devant. En bas, le chasseur monte vers des ruines vides. Saint-David-de-Falardeau gardera votre cabane. Vous reviendrez quand la cour aura oublié, ou quand Maëlle aura envie de se battre.`],f:et(plus(1),{partis:1})},
    f_alf:{mort:true,titreMort:'Le sort interdit',texte:[`La voix tonne au-dessus du traîneau, et les chevaux s'emballent, en effet. Mais elle ne sait pas se taire : elle raconte aussi, à tue-tête, pourquoi vous l'avez lancée, et tout ce que vous n'avez pas osé dire vous-même. Maëlle vous regarde une dernière fois. « T'avais une bouche, pourtant. » Elle s'en va à pied, dans la neige, sans se retourner. Une sorcière qui défend quelque chose ne le défend pas pour rire.`]},
    reste:{texte:[st=>`Elle pose sa malle. Elle vous regarde comme le premier soir, sous la tente${F(st).arbalete?`, quand elle vous visait avec son arbalète`:``}. « Pourquoi ? »`],
     choix:[
      {t:`« Parce que je t'aime. Pis que j'ai fini de faire le fier. »`,va:'chasseur'},
      {t:`« Parce que j'ai besoin de toi ici. »`,va:'besoin'},
      {t:`« Parce que la cour, c'est pas pour toi. »`,va:'f_tete'},
      {t:`Lui tendre la lettre de l'empereur. « Il a attendu mille ans de trop. Pas moi. »`,va:'chasseur',si:st=>a('lettre')(st)&&!F(st).lu,f:plus(2)},
      {t:`« Finis pas comme lui », tu m'as dit. « Alors je le dis, moi : je t'aime. Reste. »`,va:'chasseur',si:st=>F(st).lu,f:plus(2)},
      {t:`Lui dire les trois mots. Ceux qui tiennent la montagne endormie.`,va:'chasseur',si:st=>F(st).secret,f:plus(2)}]},
    besoin:{texte:[`« T'as besoin de moi. » Elle répète vos mots, lentement. « Pis moi, de quoi j'ai besoin ? »`],
     choix:[
      {t:`« D'un homme qui te demande ça. Alors : de quoi t'as besoin ? »`,va:'chasseur'},
      {t:`« De moi, évidemment. »`,va:'f_tete'}]},
    porter:{texte:[
      `Vous portez sa malle jusqu'au traîneau. Elle marche à côté de vous, sans rien dire. Le cocher attend. Vous posez la malle.`,
      `Elle vous prend les deux mains. « Tu me retiens pas ? »`],
     choix:[
      {t:`« Non. Mais je t'attends. Aussi longtemps qu'il faudra. »`,va:'f_attendre'},
      {t:`« Reste. »`,va:'chasseur'}]},
    monter:{texte:[`Vous lancez votre sac dans la malle vide. Mia saute dans le traîneau la première, ravie. Maëlle vous regarde, incrédule, puis elle éclate de rire. « T'es complètement fou. »`,
      `Le cocher vous toise : la veste rouge, la chienne, le sac. « On m'a dit une sorcière. On m'a pas parlé de bagages. » Maëlle lui sourit avec toutes ses dents. « Astheure, on vous en parle. » Il ne sourit pas. Il regarde votre gorge, une seconde de trop, comme un boucher regarde une bête.`],
     choix:[
      {t:`« Ben oui. »`,va:'f_route'},
      {t:`Redescendre du traîneau, lui tendre la main. « Non. Pas là-bas. Reste, toi. »`,va:'reste'}]},
    bras:{texte:[`Vous restez là, les bras croisés. Elle attend un mot. Il ne vient pas. Elle soulève sa malle elle-même.`],
     choix:[
      {t:`Craquer et courir derrière elle.`,va:'courir'},
      {t:`La laisser partir.`,va:'f_orgueil'}]},
    courir:{texte:[`Vous courez dans la neige. Elle est déjà assise dans le traîneau. Elle vous regarde arriver, essoufflé, ridicule.`],
     choix:[
      {t:`« Reste. »`,va:'chasseur'},
      {t:`Faire un long discours sur vos sentiments.`,va:'f_tard'}]},
    chasseur:{texte:[
      st=>`${F(st).su?`Vous n'avez pas le temps d'en dire plus. Le cocher n'a pas attendu qu'on descende lui dire non : il est monté jusqu'à la tente, et il jette son manteau dans la neige.`:`Maëlle ne partira pas. Le cocher le comprend avant qu'elle ouvre la bouche. Il descend du traîneau et jette son manteau dans la neige.`} Dessous, une cotte de mailles, le sceau de la cour, et deux choses à la ceinture : un fer à marquer, et un éteignoir d'argent gros comme le poing.`,
      st=>`« La cour n'invite pas, sorcière. Elle ordonne. Elle veut ce que t'as trouvé dans ces pierres, et celle qui sait le lire. Tu viens marquée ou pas marquée : ça, c'est toi qui choisis. » C'est un chasseur de sorcières. Il tire son épée sans se presser, comme un homme qui a fait ça souvent.${F(st).passe?` Sur la route, une vieille colporteuse a arrêté sa charrette pour regarder. Elle vous reconnaît : vous êtes celui qui n'avait pas le temps. Elle remonte son châle sur son épaule, et elle ne lève pas le petit doigt.`:``}`],
     choix:[
      {t:`Siffler vers la route : une charrette pleine de casseroles monte justement la côte.`,va:'agathe',si:st=>F(st).aide},
      {t:`Vous mettre entre lui et Maëlle.`,va:'duel'},
      {t:`Vous écarter : « C'est une sorcière, bonhomme. Bonne chance. »`,va:'sorciere'},
      {t:`Lancer ZAP sur son épée, pendant qu'il ne regarde qu'elle.`,va:'duel',cout:2,f:{zapChasseur:1}},
      {t:`Montrer la bague de l'impératrice : elle porte le sceau impérial.`,va:'sceau',si:a('bague')}]},
    sceau:{texte:[st=>`${F(st).auCou?`Maëlle tire sur le lacet de son col. La bague de l'impératrice sort de sous sa chemise et brille dans l'aube.`:`Vous levez la main. La bague de l'impératrice brille dans l'aube.`} Le chasseur s'arrête net. Il connaît ce sceau : c'est celui de la maison impériale, le vieux, celui d'avant les chasseurs. Il met un genou dans la neige, à contrecœur. Sa main n'a pas lâché l'épée. « Qui porte cet anneau parle pour l'impératrice. »`],
     choix:[
      {t:`« Alors l'impératrice dit : cette femme reste où elle veut. »`,va:'f_coeur'},
      {t:`Vous tourner vers Maëlle : « C'est toi qu'il écoute. Dis-lui ce que tu veux, toi. »`,va:'f_coeur',f:plus(1)}]},
    agathe:{img:'colporteuse',f:{poele:1},texte:[
      `La charrette d'Agathe monte la côte dans un vacarme de ferraille et s'arrête en travers de la route, devant les chevaux du traîneau. Il ne repartira pas par là. La vieille colporteuse descend, sans se presser. Elle regarde l'épée, le fer à marquer, Maëlle, vous. « Encore pressé pour une femme, toi ? »`,
      st=>`Le chasseur plisse les yeux. « Je te connais, la vieille. » « Ça me surprendrait pas. » Agathe écarte son châle. Sur son épaule maigre, une brûlure ronde, vieille de cinquante ans, avec le sceau de la cour au milieu.${F(st).marqueVue?` Celle que vous avez vue dans la côte.`:``} « J'avais vingt ans. J'ai dit non, moi aussi. Ils étaient trois. Il m'est resté un sort, un seul : mon vin d'épices. » Elle se tourne vers Maëlle. « Regarde ben, ma belle. C'est ça, leur invitation. »`,
      `Le chasseur lève son épée sur elle. Agathe ne recule pas. Elle décroche sa plus grosse poêle et vous la lance. « Tiens. C'est du bon fer. Ça arrête une lame, pis ça casse une mâchoire. »`],
     choix:[
      {t:`Attraper la poêle et vous battre devant les deux femmes.`,va:'duelPoele'},
      {t:`« C'est quoi, la chose en argent à sa ceinture ? »`,va:'marque'},
      {t:`Reculer : une sorcière en colère, c'est assez pour un homme.`,va:'sorciere'}]},
    marque:{img:'colporteuse',texte:[
      `« Un éteignoir. Ça mouche les sorts comme des chandelles. » Agathe ne quitte pas le chasseur des yeux. « Tant qu'il l'a au poing, ta blonde vaut pas plus qu'une lavandière. Sans, c'est juste un gars avec une épée devant une sorcière en maudit. » Sa voix baisse. « Pour moi, deux me tenaient. Le troisième avait l'éteignoir. »`,
      `Le chasseur avance. Il a décroché l'éteignoir, et il le tient levé vers Maëlle comme une lanterne.`],
     choix:[
      {t:`Vous jeter sur le bras qui tient l'éteignoir.`,va:'tombe',test:'hab',rate:'duelPoele'},
      {t:`Renverser la charrette de casseroles dans la pente, sous ses bottes.`,va:'tombe',test:'cha',rate:'duelPoele'},
      {t:`Vous battre, la poêle au poing.`,va:'duelPoele'}]},
    duelPoele:{combat:{nom:'Le chasseur de sorcières',hab:8,end:8,gagne:'vaincu',mort:`Le chasseur vous passe son épée au travers du corps, puis il se tourne vers la vieille. Agathe a encore le temps de lui cracher au visage. Maëlle, on l'emmène à la cour, marquée.`},texte:[`La poêle pèse au bout de votre bras. Le premier coup d'épée sonne dessus comme sur une enclume, et vous le sentez jusque dans les dents. Agathe a lâché ses casseroles dans la pente : elles roulent sous les bottes du chasseur, et il jure. Ce n'est pas un duel de chevaliers. Personne, ici, n'est chevalier.`]},
    sorciere:{img:'flavie',texte:[
      st=>F(st).appel?`Maëlle dévale la pente, les cheveux défaits, les manches déjà retroussées. Elle a vu le fer à marquer. « Tasse-toi. »`:`${F(st).monteDeja?`Elle n'a pas à descendre : le chasseur monte déjà vers la tente, l'épée tirée, un éteignoir d'argent au poing. `:``}Maëlle vous jette un regard surpris, puis ravi. Elle retrousse ses manches. « Enfin un homme qui me laisse travailler. »`,
      `Son premier éclair part, superbe, et meurt à un pas du chasseur, avec un petit bruit de chandelle qu'on mouche. Il lève le poing : l'éteignoir d'argent fume un peu. « Tu penses que la cour envoie ses gens les mains vides ? » Le deuxième éclair s'éteint pareil.`,
      `Il avance, le fer à marquer dans l'autre main. Maëlle recule d'un pas. C'est la première fois que vous la voyez reculer.`],
     choix:[
      {t:`Vous jeter sur le bras qui tient l'éteignoir.`,va:'tombe',test:'hab',rate:'duel'},
      {t:`Siffler Mia.`,va:'tombe',f:{mia7:1}},
      {t:`Lancer ZAP en même temps qu'elle, par le côté : il ne peut pas tout moucher.`,va:'vaincu',cout:2,f:{foudre:1,deux:1}},
      {t:`Ramasser une pierre et vous battre.`,va:'duel'}]},
    tombe:{texte:[
      st=>`${F(st).mia7?`Mia lui saute au poignet et serre. Il la frappe du pommeau, deux fois. Elle ne lâche pas.`:`Le chasseur perd pied, et sa main s'ouvre.`} L'éteignoir d'argent roule dans la neige, jusqu'à vos bottes.`,
      `Vous le ramassez. Il est tiède. Il bourdonne contre votre paume, comme une guêpe sous un verre. Avec ça dans la poche, un homme n'aurait plus jamais peur de la colère d'une sorcière. D'aucune sorcière.`],
     choix:[
      {t:`Le lancer dans le ravin, le plus loin possible.`,va:'vaincu',f:et(plus(1),{foudre:1})},
      {t:`Le lancer à Maëlle : c'est à elle de savoir quoi en faire.`,va:'vaincu',f:et(plus(1),{foudre:1,aElle:1})},
      {t:`Le glisser dans votre poche.`,va:'garder'}]},
    garder:{texte:[`Vous le glissez dans votre poche. Maëlle lève la main sur le chasseur. Son éclair meurt encore, à un pas de vous, cette fois. Elle regarde sa main. Elle regarde votre poche. Le chasseur aussi a compris, et il sourit. « Donne », dit Maëlle.`],
     choix:[
      {t:`Le lui donner.`,va:'vaincu',f:et(plus(-1),{foudre:1,rendu:1})},
      {t:`« Non. Je m'en occupe, moi. »`,va:'duelEteint'}]},
    duelEteint:{combat:{nom:'Le chasseur de sorcières',hab:9,end:8,gagne:'f_eteignoir',mort:`Le chasseur essuie son épée dans la neige, puis il fouille votre poche et reprend son éteignoir. Maëlle n'a plus un sort pour se défendre. On l'emmène à la cour, marquée, et Mia court derrière le traîneau jusqu'au bout de la route.`},texte:[`Vous vous battez pour elle, avec dans la poche de quoi l'éteindre. Elle ne ramasse pas de pelle. Elle vous regarde faire.`]},
    f_eteignoir:{fin:'-',f:plus(-2),texte:[
      `Le chasseur recule, une main sur le ventre, remonte sur son traîneau et fouette ses chevaux. Vous avez gagné. Maëlle reste. Elle recoud votre arcade sans un mot, avec du fil à voile.`,
      `L'éteignoir est toujours dans votre poche, et elle le sait. « Tu vas le garder ? » Vous dites que c'est plus prudent, si la cour revient. Elle hoche la tête. À partir de ce soir-là, elle n'allume plus jamais une flamme au bout de son doigt quand vous êtes dans la tente. Elle dit que ça marche pas. Elle n'a pas essayé.`]},
    vaincu:{texte:[
      st=>F(st).foudre?`${F(st).deux?`L'éteignoir boit votre éclair. Pas celui de Maëlle, qui arrive en même temps.${F(st).promesse?` « T'avais promis, plus de ZAP ! » crie-t-elle. Pas sur les chasseurs.`:``}`:F(st).rendu?`Elle prend l'éteignoir sans vous regarder, et le laisse tomber dans la neige, derrière elle.`:`Sans son éteignoir, ce n'est plus qu'un homme avec une épée devant une sorcière en colère.`} Ce qui suit est court. Un éclair, un cri, une épée qui fond comme une chandelle, et la main qui la tenait avec. Ça sent la forge. Le chasseur tombe à genoux.`:`Le chasseur tombe à genoux dans la neige rougie. Son épée est à dix pas. Vous saignez aussi, et vous ne savez pas trop d'où.`,
      st=>`Il se tient ${F(st).foudre?`le poignet`:`le ventre`}, et il vous regarde tous les deux sans baisser les yeux. « Si vous me laissez partir, la cour en enverra un autre. Si vous me tuez aussi. » Il a raison. C'est bien ça, le pire.${F(st).poele?` Agathe, assise sur le bord de sa charrette, bourre sa pipe. « Moi, j'ai mon idée. Mais c'est pas mon épaule, cette fois-ci. »`:``}`],
     choix:[
      {t:`Le renvoyer à la cour sur son traîneau, vivant, avec un message.`,va:'f_coeur',f:{epargne:1}},
      {t:`« C'est toi qu'il venait marquer. C'est à toi de décider. »`,va:'jugement',f:plus(1)},
      {t:`L'achever. Un chasseur mort ne revient pas.`,va:'f_sang'}]},
    jugement:{img:'flavie',texte:[`Maëlle ramasse le fer à marquer dans la neige. Elle souffle dessus. Il rougit, sans feu. Le chasseur comprend, et pour la première fois il a peur. « Combien t'en as marqué ? » demande-t-elle. Il ne répond pas. « Combien ? » Il dit un chiffre. C'est un gros chiffre. Elle approche le fer de son épaule.`],
     choix:[
      {t:`La laisser faire.`,va:'f_coeur',f:{signe:1}},
      {t:`Retenir son poignet. « Pas ça. Tu vaux mieux que leur fer. »`,va:'f_coeur',f:et(plus(1),{retenu:1,epargne:1})}]},
    f_sang:{fin:'-',f:plus(-1),texte:[
      `Vous le faites. C'est vite fait, et ça ne ressemble à rien de ce qu'on raconte dans les auberges. Maëlle ne dit rien. Elle vous aide à le coucher dans son traîneau, elle claque la croupe des chevaux, et le traîneau redescend vers la cour avec son mort.`,
      `« Il était à genoux », dit-elle enfin. Elle reste. Mais ce soir-là, elle se lave les mains longtemps dans la source, et elle ne vous demande pas de venir.`]},
    duel:{combat:{nom:'Le chasseur de sorcières',hab:9,end:8,gagne:'vaincu',mort:`Le chasseur essuie son épée dans la neige. Maëlle hurle. On l'emmène à la cour, et Mia court derrière le traîneau jusqu'au bout de la route.`},texte:[st=>F(st).surprise?`Il se retourne plus vite que prévu : c'est son métier. Là-haut, Maëlle vous voit et dévale la pente en criant votre nom.`:F(st).zapChasseur?`Votre éclair lui arrache l'épée des mains, mais il sort une dague.${F(st).promesse?` « T'avais promis, plus de ZAP ! » crie Maëlle. Pas sur les chasseurs.`:` Maëlle vous crie de faire attention.`}`:`Il connaît son métier. Maëlle ramasse une pelle, au cas où.`]},
    f_coeur:{fin:'+',img:'couple',texte:[
      st=>F(st).signe?`Vous la laissez faire. Le chasseur hurle. Ça sent le cuir et la chair. « Dis à la cour que c'est une sorcière qui t'a signé », dit Maëlle. Sa voix ne tremble pas. Ses mains, après, un peu.`:F(st).retenu?`Elle vous regarde, furieuse. Puis sa main tremble. Elle jette le fer dans la source, où il siffle longtemps. « Maudit. Je déteste ça, quand t'as raison. »`:``,
      st=>`Elle reste. ${F(st).signe?`Le chasseur repart couché dans son traîneau, l'épaule brûlée, avec`:F(st).epargne?`Le chasseur repart sur son traîneau, blanc comme la neige, avec`:`Elle renvoie le traîneau avec`} une lettre polie pour l'Empereur, et un post-scriptum qu'elle refuse de vous montrer.${F(st).poele?` La poêle d'Agathe reste accrochée au mât de la tente, sous le tableau. Elle sonne quand le vent se lève.`:``}${F(st).aElle?` L'éteignoir d'argent, elle l'a fondu pour en faire une cuillère. Elle brasse sa soupe avec.`:``}`,
      `L'aube se lève sur les ruines. La cour enverra quelqu'un d'autre, un jour : vous serez deux pour le recevoir. Il y aura d'autres disputes, d'autres silences, d'autres fers perdus en pleine nuit. Mais ce matin, vous avez choisi le cœur plutôt que l'orgueil, et c'est le seul sort qui compte vraiment.`],f:plus(1)},
    f_attendre:{fin:'+',texte:[`Elle vous embrasse, longtemps, devant le cocher qui regarde ailleurs. Le traîneau part. Le soir même, une écorce arrive sous votre porte, portée par un courrier de la cour : « Tu me manques déjà. Garde la tente au chaud. »`],f:{loin:1}},
    f_route:{fin:'+',texte:[`Le traîneau descend la montagne au soleil levant, avec une sorcière, un fou en veste rouge et une chienne qui aboie aux sapins. Derrière vous, la cloche sonne un coup, toute seule. Saint-David-de-Falardeau vous attendra.`],f:{partis:1}},
    f_tete:{fin:'-',texte:[`Ses yeux se durcissent. « Tu décides pour moi, astheure ? » Elle reste quand même, parce que c'était déjà sa décision. Mais elle vous le fera payer en silences, cet hiver.`]},
    f_tard:{fin:'-',texte:[`Vous parlez, vous parlez. Elle vous écoute, le menton tremblant. Puis le cocher fait claquer son fouet. « Je t'aime, imbécile », dit-elle. « Mais t'avais juste à dire un mot. » Le traîneau part.`],f:{loin:1}},
    f_orgueil:{fin:'-',texte:[`Le silex et la braise. Vous avez choisi l'orgueil jusqu'au bout. La Sorcière s'éloigne dans la brume des ruines, et il ne vous reste que vos regrets, et l'envie de lancer BAS, juste pour entendre une voix.`],f:st=>{F(st).flavie=(F(st).flavie||0)-3;F(st).loin=1}}
  }}
  ],

  /* fins du livre selon le niveau atteint après le septième chapitre (sept pas de ±1 : le niveau est impair) */
  fins:[
    {min:7,titre:'La Sorcière et le Rôdeur',img:'img/zones/CIT034.webp',
     t:[`Saint-David-de-Falardeau se souvient de tout ce qui compte. Au-dessus de la ville, la cloche impériale a retrouvé sa voix : elle sonne un coup à chaque mariage, et les vieux disent qu'elle n'avait plus chanté depuis l'empereur et l'impératrice du tableau.`,
        st=>`Le givre brille sur les toits, la source chaude fume toute l'année, et les gens d'en bas montent aux ruines le soir pour regarder les aurores. ${st.f.partis?`Ils disent qu'une sorcière et un rôdeur y ont vécu, avec une chienne noire et blanche, et qu'ils reviendront. La lanterne de la tente reste allumée, on ne sait pas comment.`:st.f.loin?`Ils disent qu'un rôdeur y garde une tente au chaud pour une sorcière partie à la cour, et qu'elle lui écrit chaque semaine.`:`Ils disent qu'une sorcière et un rôdeur y vivent, avec une chienne noire et blanche. Ils disent qu'on les entend se chicaner, puis rire.`}`]},
    {min:5,titre:'Un soir à la fois',img:'img/zones/CIT024.webp',
     t:[`La ville est douce et claire. On s'y écrit des écorces pour un oui, pour un non, et on y répond vite.`,
        st=>st.f.loin?`Vous et Maëlle, vous vous choisissez encore, une écorce à la fois. Ce n'est pas un conte de fées. C'est mieux.`:`Vous et Maëlle, vous vous choisissez encore, un soir à la fois. Ce n'est pas un conte de fées. C'est mieux.`]},
    {min:3,titre:'La lanterne des ruines',img:'img/zones/CIT.webp',
     t:[`Il y a eu des orgueils, et il y a eu des pardons. Plus de pardons.`,
        st=>st.f.loin||st.f.partis?`Le soir, quelqu'un allume quand même la lanterne des ruines. Toute la ville connaît le signal, maintenant. Personne n'en rit.`:`Le soir, quand une lanterne clignote là-haut, dans les ruines, quelqu'un en bas répond tout de suite. Toute la ville connaît le signal, maintenant. Personne n'en rit.`]},
    {min:1,titre:'Trois mots sous la porte',img:'img/zones/CIT.webp',
     t:[`Ce n'est pas tout à fait réglé entre vous. Ce ne le sera peut-être jamais.`,
        `Mais vous avez appris à lancer le plus beau sort du monde, celui qui tient en trois mots, et à ne pas attendre trois jours pour le faire.`]},
    {min:-1,titre:'Les cœurs gravés au feu',img:'img/zones/CIT006.webp',
     t:[`Vous avez souvent gravé des réponses, et vous les avez souvent jetées au feu avant de les envoyer.`,
        `La ville est tranquille, un peu froide. On s'y salue poliment. On ne s'y dit pas grand-chose.`]},
    {min:-3,titre:'Le spleen est un pays',img:'img/zones/CIT006.webp',
     t:[`Vous avez une maison dans ce pays-là, maintenant, et elle est bien rangée.`,
        `Saint-David-de-Falardeau a l'air d'une ville où il ne se passe rien. Les écorces restent sur les tables, sans réponse. La source chaude, là-haut, ne fume presque plus.`]},
    {min:-5,titre:'Le silex et la braise',img:'img/zones/CIT038.webp',
     t:[`Deux orgueils qui se frottent font des étincelles, puis de la cendre.`,
        `Une neige sans traces recouvre la ville. Plus personne ne monte aux ruines. Dans la tente abandonnée, le tableau du couple impérial a pâli : on ne voit plus leurs visages.`]},
    {min:-7,titre:'Avoir raison tout seul',img:'img/zones/CIT025.webp',
     t:[`Vous avez eu raison sur tout, tout le temps. Il ne vous reste que ça.`,
        `La cloche s'est fendue. La source a gelé. Saint-David-de-Falardeau a oublié jusqu'au nom de la sorcière des ruines. Certains soirs, vous levez la main pour lancer BAS, juste pour entendre une voix. Vous la baissez. Il n'y a plus rien à répéter.`]}
  ],
  /* ce qu'il advient de Maëlle, selon ce que le héros a choisi avec elle */
  epilogue:st=>{const a=st.f.flavie||0,loin=st.f.loin;
    if(st.f.partis)return a>=2?`La cabane de Saint-David-de-Falardeau est fermée, la clé chez Daria. On dit que le rôdeur et la sorcière reviendront au printemps. Daria balaie le perron, au cas où.`:`La cabane est fermée. Daria garde la clé. Elle ne sait pas pour combien de temps.`;
    if(a<=-3)return `Là-haut, dans les ruines, plus aucune lanterne ne brille. Certains soirs, Mia regarde longtemps vers la montagne.`;
    if(loin)return a>=2?`Chaque semaine, un courrier de la cour apporte une écorce sous votre porte. Trois mots, jamais plus. Ce sont toujours les mêmes, et c'est très bien.`:`Parfois, un courrier de la cour apporte une écorce. Pas souvent. Mia la renifle longtemps.`;
    return a>=2?`Au pied des ruines, la lanterne de Maëlle brille chaque soir. Elle vous attend, avec son sourire en coin. Mia court devant.`:`Maëlle est restée. Ce n'est pas toujours facile. Mais la lanterne brille encore, là-haut.`},
  mort:'img/zones/CIT.webp'
};
})();
