/* Livre dont vous êtes le héros : Saint-David-de-Falardeau, la Sorcière des ruines.
   v1 (13 déc. 2026, PR 248), v2 (PR 258, chapitres en réseau), intro et prologue de l'utilisateur (PR 259), interlude de la Sorcière (PR 260).
   v3 (14 déc. 2026, utilisateur) : « le livre est bon quand vous ne mélangez pas l'ancienne histoire. Fais le livre même ton, mais juste
   avec la Sorcière de Falardeau. » Donc : plus de gué, de Radim, de prince ni d'écorces grattées. Tout le livre suit le fil de
   « La Sorcière de Saint-Honoré » (le cœur plutôt que l'orgueil, le familier banni, les sorts à trois lettres, la source chaude),
   en version déguisée et médiévale (carte « Dans le jeu public, version déguisée ») : aucun lieu réel, aucune date, aucun proche nommé ;
   le téléphone devient une écorce glissée sous la porte, le pneu un fer de cheval, le joint un vin d'épices ; la scène intime se referme
   sur la vapeur. L'introduction et la scène de la tente sont de l'utilisateur.
   Règles gardées de la v2 : chaque chapitre est un petit réseau de scènes ; le niveau ne bouge (±1) qu'à la fin d'un chapitre ;
   on peut mourir (la Citadelle retombe à 0). Pôle + (Mémoire, Glace) : le cœur ; pôle − (Oubli, Feu) : l'orgueil.
   Format d'une scène : texte (chaînes ou fonctions de st), choix [{t, va, f (marques posées), si (condition)}] ;
   une fin de chapitre porte fin:'+', fin:'-' ou fin:'suite' (prologue) ; une mort porte mort:true.
   v4 (14 déc. 2026, utilisateur) : « il faut remplacer Alfred. Ajouter des dangers à vaincre. Style la série Sorcellerie » : le familier
   banni devient Basile, un corbeau qui répète tout (sort BAS) ; feuille d'aventure (Habileté, Endurance, Chance) tirée aux dés, tests,
   combats, sorts qui coûtent de l'Endurance, objets dans le sac. Que l'Omnimessie bénisse ces dés. */
(function(){
const F=st=>st.f;
const sac=(k,n)=>st=>{const S=F(st).sac||(F(st).sac={});S[k]=(S[k]||0)+(n||1)};
const a=k=>st=>(F(st).sac||{})[k]>0;
const blesse=n=>st=>{F(st).end=(F(st).end||0)-n};
const plus=n=>st=>{F(st).audrey=(F(st).audrey||0)+n};
window.LIVRE_FALARDEAU={
  id:'CIT',
  titre:'Saint-David-de-Falardeau',
  sousTitre:'la Sorcière des ruines',
  poles:{plus:'Mémoire',moins:'Oubli'},
  factions:{plus:'Glace',moins:'Feu'},
  couverture:'img/zones/CIT.webp',
  depart:{audrey:0},
  /* v4 : feuille d'aventure tirée aux dés au début du livre (Habileté 1 dé + 6, Endurance 2 dés + 12, Chance 1 dé + 6) */
<<<<<<< HEAD
  feuille:{sac:{lanterne:1,galette:1},repos:3},
  objets:{lanterne:{nom:'lanterne'},galette:{nom:'galette',soin:3,verbe:'Manger'},vin:{nom:'vin d\'épices',soin:5,verbe:'Boire'},fer:{nom:'fer à cheval porte-bonheur'},caillou:{nom:'caillou tiède du troll'},lettre:{nom:'lettre de l\'empereur'},plume:{nom:'plume de corbeau'},bague:{nom:'bague de l\'impératrice'},corde:{nom:'corde'}},
=======
  feuille:{sac:{lanterne:1,galette:1}},
  objets:{lanterne:{nom:'lanterne'},galette:{nom:'galette',soin:3,verbe:'Manger'},vin:{nom:'vin d\'épices',soin:5,verbe:'Boire'},fer:{nom:'fer à cheval porte-bonheur'},plume:{nom:'plume de corbeau'},bague:{nom:'bague de l\'impératrice'},corde:{nom:'corde'}},
>>>>>>> origin/main
  garde:[
    `Vous, c'est vous : votre veste rouge, vos lunettes, un cœur tendre sous une armure de regrets. Et Mia, votre chienne, qui trotte devant.`,
    `Votre quête : retrouver Audrey, la Sorcière des ruines, dont le rire fait fondre la neige et dont la colère fait trembler les sapins.`,
    `Vous connaissez quatre sorts de trois lettres. ZAP, un éclair de désir (en combat : 4 de dégâts, pour 2 d'Endurance). FEU, une chaleur soudaine, joues rouges garanties. LUM, une lueur au bout des doigts. Et BAS, qui fait venir Basile, votre corbeau familier, qui répète tout ce qu'il entend. Celui-là est interdit : Audrey l'a banni le jour où il a répété au village ce qu'elle vous avait murmuré à l'oreille. « Même si ton maître le demande. »`,
    `Votre feuille d'aventure se tire aux dés : Habileté (votre adresse et votre charme), Endurance (votre cœur et votre corps : à zéro, vous êtes mort), Chance (on la teste avec deux dés ; chaque test l'use un peu). Les sorts coûtent de l'Endurance. Ce que vous trouvez va dans votre sac.`,
    `Sept chapitres. Au bout de chacun, selon que vous avez choisi le cœur ou l'orgueil, Saint-David-de-Falardeau monte d'un cran vers la Mémoire ou descend d'un cran vers l'Oubli. On peut mourir. Alors on perd tout, et on recommence.`,
    `18+ : ce livre est réservé aux adultes. Sensuel, rien d'explicite.`
  ],
  /* 14 déc. 2026 : introduction écrite par l'utilisateur lui-même, gardée telle quelle (orthographe et ponctuation seulement) */
  intro:{img:'img/zones/DON045.webp',auteur:'Introduction de l\'auteur',texte:[
    `Il pénétrait en cette sombre contrée qu'on appelait Saint-David-de-Falardeau. Sombre site, proche d'une ancienne ruine, d'une vieille cathédrale. Cette cloche lugubre, enfoncée dans cette montagne encore plus lugubre.`,
    `Oh mon Dieu. Ma chienne, Mia, sent quelque chose. Il y a quelque chose en ces lieux. Une puissance.`,
    `Je m'en vais la trouver. Je dois retrouver Mia.`]},
  legendes:{couple:'Le portrait du couple impérial',audrey:'Audrey',mia:'Mia',forgeron:'Le vieux forgeron',colporteuse:'La vieille colporteuse',aubergiste:'Daria, l\'aubergiste'},
  img:{mia:'img/zones/portraits/CIT-mia.webp',forgeron:'img/zones/portraits/CIT-passeur.webp',colporteuse:'img/zones/portraits/CIT-conteuse.webp',couple:'img/zones/CIT-couple-imperial.webp',audrey:'img/zones/portraits/CIT-audrey.webp',aubergiste:'img/zones/portraits/CIT-daria.webp'},
  chapitres:[

  /* ======================= PROLOGUE : LA TENTE (scène et choix écrits par l'utilisateur) =======================
     « Ensuite, je tombe sur la belle et souriante Audrey. En lieu improbable au pied des ruines. Dans une tente de prospecteur.
     Elle y faisait des fouilles. Choix : l'attaquer, lui parler, la séduire. » Pas d'effet sur le niveau. */
  {prologue:true,titre:'La tente',img:'img/zones/portraits/CIT-audrey.webp',legende:'Audrey',debut:'tente',scenes:{
    tente:{texte:[
      `Ensuite, je tombe sur la belle et souriante Audrey. En lieu improbable, au pied des ruines : dans une tente de prospecteur. Elle y faisait des fouilles.`,
      `Une lanterne, des pelles, des caisses pleines de pierres sculptées. Elle essuie ses mains sur sa jupe de toile et vous regarde, sans peur, avec un sourire en coin.`],
     choix:[
      {t:`L'attaquer.`,va:'attaque'},
      {t:`Lui parler.`,va:'parler'},
      {t:`La séduire.`,va:'seduire'}]},
    attaque:{texte:[
      `Vous vous jetez sur elle. Audrey ne crie pas. Elle recule d'un pas, et quand vous relevez la tête, une arbalète de prospecteur vous vise entre les deux yeux.`,
      `« Mauvaise idée », dit-elle doucement, sans perdre son sourire. « Les gens qui montent seuls dans ces ruines cherchent toujours quelque chose. Vous, vous cherchez quoi ? »`],
     choix:[
      {t:`Lui arracher l'arbalète.`,va:'carreau'},
      {t:`Lever les mains et dire la vérité : vous cherchez votre chienne.`,va:'f_pardon'},
      {t:`Mentir : vous êtes un chevalier de l'Empereur, en mission.`,va:'mensonge'}]},
    carreau:{mort:true,texte:[`Le carreau part avant que vos doigts touchent le bois. Audrey soupire, range l'arbalète et reprend ses fouilles. Le soir, elle note dans son carnet : « Un homme en rouge. Pressé. Dommage, il avait de beaux yeux. »`]},
    mensonge:{texte:[
      `Audrey éclate de rire. « Un chevalier, en veste rouge, sans cheval et sans épée ? » Elle baisse quand même l'arbalète.`,
      `« Si vous êtes chevalier, je suis impératrice. La porte est là. »`],
     choix:[
      {t:`Partir sans rien dire.`,va:'f_partir'},
      {t:`Avouer le mensonge et vous excuser.`,va:'f_pardon'}]},
    f_partir:{fin:'suite',img:'mia',texte:[`Vous sortez dans le vent froid. Derrière vous, la lanterne s'éteint. Vous cherchez Mia toute la nuit et vous la trouvez à l'aube, roulée en boule au bord d'une source chaude, entre les pierres de la cathédrale. Elle remue la queue. Vous, vous pensez à la femme de la tente, et vous ne savez pas pourquoi.`],f:plus(-1)},
    f_pardon:{fin:'suite',img:'mia',texte:[
      `Audrey vous regarde longtemps. Puis elle baisse l'arbalète. « Une chienne noire et blanche ? Elle est passée ce matin. Elle a volé un os dans ma marmite et filé vers la source chaude. »`,
      `Vous y trouvez Mia, endormie dans la vapeur. En repartant, vous vous retournez. Audrey vous regarde depuis la tente. Elle ne sourit pas. Elle ne vous chasse pas non plus.`]},
    parler:{texte:[
      `Audrey vous fait asseoir sur une caisse. « Ici, il y a mille ans, un empereur et une impératrice ont bâti une cathédrale et fondu une cloche si grande qu'elle s'est enfoncée dans la montagne. On dit qu'ils ont caché leur plus beau sort quelque part dans les pierres. Moi, je le cherche. »`,
      `Elle sourit. « En bas, ils m'appellent la Sorcière. Ça me va. »`],
     choix:[
      {t:`Lui demander si elle a vu Mia, votre chienne.`,va:'f_mia'},
      {t:`Lui proposer de l'aider à creuser une heure.`,va:'creuser'},
      {t:`Glisser dans votre poche une petite pierre dorée, pendant qu'elle a le dos tourné.`,va:'vol'}]},
    f_mia:{fin:'suite',img:'mia',texte:[`« Noire et blanche, avec un foulard ? » Audrey rit. « Elle dort dans ma source chaude depuis ce matin. Elle a meilleur goût que la plupart des hommes. » Elle vous y conduit. Mia vous saute dessus. Audrey vous donne une galette pour la route. « Revenez quand vous voulez. Pas trop vite, quand même. »`],f:st=>{plus(1)(st);sac('galette')(st)}},
    creuser:{img:'couple',texte:[
      `Vous creusez à côté d'elle, dans la poussière de la cathédrale. Sous une dalle, votre pelle dégage un vieux tableau, noirci par les siècles : un empereur et une impératrice, joue contre joue.`,
      `Audrey l'essuie de sa manche et s'arrête net. L'empereur porte vos lunettes. L'impératrice a son visage à elle. Elle rit, un peu trop fort. « Le hasard. »`,
      `Derrière vous, un aboiement : Mia sort de la vapeur d'une source chaude, toute contente d'elle.`],
     choix:[
      {t:`Dire à Audrey que le hasard fait bien les choses.`,va:'f_creuser'},
      {t:`Ne rien dire, prendre Mia et partir : ce tableau vous fait peur.`,va:'f_partir'}]},
    f_creuser:{fin:'suite',img:'couple',texte:[`Audrey vous regarde par-dessus le tableau. « T'es pas mal effronté, toi. » Elle le tutoie, le tableau, ou vous, vous ne savez pas. Elle l'accroche dans sa tente. Vous redescendez avec Mia, et vous remontez le lendemain. Et le surlendemain.`],f:plus(2)},
    vol:{texte:[`Vous glissez la pierre dans votre manche. Audrey se retourne, une tasse dans chaque main. Elle voit la caisse ouverte. Elle voit votre manche.`],
     choix:[
      {t:`Rendre la pierre et avouer.`,va:'f_rendre'},
      {t:`Nier.`,va:'f_nier'},
      {t:`Vous enfuir avec.`,va:'f_fuite',test:'cha',rate:'fuite'}]},
    fuite:{mort:true,texte:[`Les ruines la nuit ne pardonnent pas. Vous courez entre les pierres, une dalle bascule, et vous tombez dans la crypte de la vieille cathédrale. Là-haut, la cloche ne sonne pas pour vous.`]},
    f_fuite:{fin:'suite',img:'mia',texte:[`Une dalle bascule sous votre pied, vous sautez, vous roulez, vous vous relevez. Vous avez réussi. Vous trouvez Mia près d'une source chaude, et vous redescendez en courant, la pierre dorée dans la poche et le cœur pas fier.`],f:st=>{plus(-2)(st);sac('fer')(st)}},
    f_rendre:{fin:'suite',img:'mia',texte:[`Audrey reprend la pierre sans un mot. Puis elle vous tend quand même la tasse. « Au moins, vous savez rendre. Votre chienne dort dans la source chaude, derrière. » Elle ne sourit plus, mais elle vous regarde partir.`]},
    f_nier:{fin:'suite',img:'mia',texte:[`« Comme vous voudrez. » Audrey ne vous dit pas où est Mia. Vous la cherchez une heure dans le froid, avant de l'entendre aboyer près d'une source chaude. La pierre dorée pèse lourd dans votre poche.`],f:plus(-2)},
    seduire:{texte:[
      `Vous lui faites votre plus beau sourire, celui des grands jours. Audrey hausse un sourcil. Puis elle rit, franchement.`,
      `« Ça fait trois semaines que je ne parle qu'à des pierres. Assieds-toi, beau parleur. » Elle sort une gourde de vin d'épices et deux tasses. Le feu crépite. Elle est drôle, vive, et elle a de très beaux yeux. Au bout d'un moment, elle penche la tête. « Tu me charmes pour quelque chose. Quoi ? »`],
     choix:[
      {t:`Avouer : vous cherchez votre chienne, et vous aviez peur qu'elle vous chasse.`,va:'f_vrai'},
      {t:`Continuer le jeu : « Pour tes beaux yeux, rien d'autre. »`,va:'nuit'},
      {t:`Profiter qu'elle a bu pour fouiller ses caisses.`,va:'fouiller'}]},
    f_vrai:{fin:'suite',img:'mia',texte:[`Audrey rit encore, mais autrement. « Enfin un homme honnête. » Elle vous mène à la source chaude, où Mia dort dans la vapeur. Puis elle vous embrasse sur la joue. « Reviens. Et reviens honnête. » Vous revenez. Souvent.`],f:plus(2)},
    nuit:{texte:[`La nuit passe vite, près du feu. Au matin, Audrey est déjà partie fouiller. Sur votre veste, un petit mot : « Ta chienne dort dans la source, derrière. Merci pour la soirée. » Votre bourse est plus légère.`],
     choix:[
      {t:`Lui courir après pour récupérer votre argent.`,va:'f_courir'},
      {t:`Laisser faire : vous aviez menti aussi, à votre façon.`,va:'f_laisser'}]},
    f_courir:{fin:'suite',img:'mia',texte:[`Vous ne la retrouvez pas dans les ruines. Elle connaît chaque pierre, vous aucune. Vous récupérez Mia et vous redescendez, plus pauvre et un peu vexé.`],f:plus(-1)},
    f_laisser:{fin:'suite',img:'mia',texte:[`Vous riez tout seul. Elle a pris deux pièces. Vous lui aviez pris une soirée sous un faux sourire. Vous êtes quittes. Vous récupérez Mia. Le lendemain, vous remontez quand même lui rendre sa gourde.`],f:plus(1)},
    fouiller:{texte:[`Pendant qu'elle chantonne près du feu, vous soulevez le couvercle d'une caisse. Elle ne chantonne plus.`],
     choix:[
      {t:`Vous excuser et partir.`,va:'f_fouiller'},
      {t:`La menacer pour qu'elle se taise.`,va:'carreau'}]},
    f_fouiller:{fin:'suite',img:'mia',texte:[`Audrey vous montre la sortie, sans colère, ce qui est pire. Dehors, vous entendez Mia aboyer du côté de la source chaude. Vous la récupérez et vous redescendez seul.`],f:plus(-1)}
  }},

  /* ======================= 1. LE MESSAGE ======================= */
  {titre:'Le message',img:'img/zones/CIT.webp',debut:'debut',scenes:{
    debut:{texte:[
      st=>F(st).audrey>0?`Une saison a passé. Vous vous êtes installé dans une isba de Saint-David-de-Falardeau, au pied de la montagne. Audrey et vous, ça a été des soirs de rire, des nuits près du feu, puis une dispute, il y a un mois, pour une bêtise. Depuis, rien.`:`Une saison a passé. Vous vous êtes installé dans une isba de Saint-David-de-Falardeau, au pied de la montagne. Audrey et vous, ça a mal commencé, puis bien continué, puis une dispute, il y a un mois, pour une bêtise. Depuis, rien.`,
      `Ce soir, la neige crisse sous vos bottes. Sous votre porte, quelqu'un a glissé une petite écorce. Trois mots, d'une écriture que vous connaissez : « Tu me manques. »`,
      `Après des jours de silence, de fierté mal placée et de phrases ravalées, la Sorcière a écrit. Votre cœur cogne.`],
     choix:[
      {t:`Répondre tout de suite, avec le cœur plutôt qu'avec la tête.`,va:'repondre'},
      {t:`Attendre, fier comme un roi en exil, pour ne pas paraître trop pressé.`,va:'attendre'},
      {t:`Lancer BAS : Basile vous soufflera la réponse parfaite.`,va:'alfred'}]},
    alfred:{texte:[
      `Basile surgit à la fenêtre dans un claquement d'ailes noires. « Banni ! Banni ! Elle l'a dit ! Même à ta demande ! Surtout à ta demande ! » Il le crie si fort que les voisins allument leurs chandelles.`,
      `Il disparaît en ricanant, et vous laisse seul avec votre écorce et votre honte. Mia vous regarde, la tête penchée.`],
     choix:[
      {t:`Répondre vous-même, comme un homme.`,va:'repondre',f:{alfred:1}},
      {t:`Le rappeler : il finira bien par vous aider.`,va:'alfred2'}]},
    alfred2:{texte:[`Basile revient, les plumes ébouriffées, l'air inquiet. « Maître, chaque fois que tu m'appelles, je répète. C'est plus fort que moi. Tout le village va savoir ce que tu lui écris. »`],
     choix:[
      {t:`Le renvoyer pour de bon et répondre vous-même.`,va:'repondre',f:{alfred:1}},
      {t:`Insister : « Dicte, je te dis ! »`,va:'f_alfred'}]},
    f_alfred:{fin:'-',texte:[`Basile dicte. C'est magnifique, rimé, parfait. Puis il vole jusqu'à l'auberge et le répète devant tout le monde. Mia porte l'écorce aux ruines. La réponse revient à l'aube, deux mots : « Basile, sérieux ? » Puis, plus bas, d'une écriture tremblée : « Viens quand même. On parlera. »`],f:{alfred:2}},
    attendre:{texte:[
      `Vous choisissez le silence. Fierté de rôdeur, orgueil de mâle blessé. Les heures passent. La neige tombe. Sur le toit, un corbeau banni secoue la tête.`,
      `Le lendemain soir, vous descendez à l'auberge. Daria, l'aubergiste, pose un vin chaud devant vous. « T'as la face de quelqu'un qui attend une écorce. »`],
     choix:[
      {t:`Lui raconter. Elle a l'air de s'y connaître.`,va:'daria'},
      {t:`Boire pour oublier.`,va:'boire'},
      {t:`Rentrer et répondre enfin.`,va:'repondre',f:{tard:1}}]},
    daria:{img:'aubergiste',texte:[
      `Daria essuie un verre en vous écoutant. « Donc elle t'écrit "tu me manques", et toi tu fais le mort pour avoir l'air fort. » Elle repose le verre. « Les hommes. Le plus beau sort du monde, c'est trois mots, et vous avez peur de le lancer. »`],
     choix:[
      {t:`Rentrer en courant et répondre.`,va:'repondre',f:{tard:1}},
      {t:`Lui demander pourquoi la cloche est tombée, là-haut.`,va:'histoire'},
      {t:`« C'est elle qui a commencé la dispute. »`,va:'boire'}]},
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
      {t:`Vous dégager et sortir dans la tempête.`,va:'lantern',test:'cha',rate:'gel',f:blesse(3)},
      {t:`L'écouter, dormir sur un banc de l'auberge.`,va:'lantern'}]},
    gel:{mort:true,texte:[`La tempête vous avale à la sortie du village. Vous marchez longtemps, sûr d'avoir raison. On vous retrouve au printemps, assis contre un sapin, avec un sourire têtu. Mia, elle, était restée à l'auberge. Elle avait plus de jugement que vous.`]},
    lantern:{texte:[
      `Au matin, la tête lourde, vous levez les yeux vers la montagne. Là-haut, dans les ruines, une lanterne clignote. Quatre-vingt-huit fois, vous les comptez. Puis elle s'éteint.`,
      `C'est le signal d'Audrey. Celui qu'elle faisait quand elle voulait que vous montiez.`],
     choix:[
      {t:`Faire clignoter votre lanterne en retour, tout de suite.`,va:'repondre',f:{tard:1}},
      {t:`Faire semblant de ne pas l'avoir vue.`,va:'f_orgueil'}]},
    f_orgueil:{fin:'-',texte:[`Vous laissez passer encore trois jours. Le quatrième, c'est elle qui écrit, encore. Une écorce sèche : « Vas-tu venir me chercher, ou je dois descendre te chercher par le collet ? » Vous avez gagné le concours de fierté. Vous avez l'impression d'avoir perdu autre chose.`]},
    repondre:{texte:[
      st=>F(st).tard?`Vous répondez enfin. Pas de grand discours, juste la vérité, nue comme elle l'aime : « Toi aussi, tu me manques. »`:`Vous répondez tout de suite. Pas de grand discours, juste la vérité, nue comme elle l'aime : « Toi aussi, tu me manques. »`,
      `Mia prend l'écorce dans sa gueule et file vers les ruines, comme si elle avait toujours fait ça.`],
     choix:[
      {t:`Attendre la réponse en tournant en rond.`,va:'f_coeur'},
      {t:`Ajouter un post-scriptum : « Mais c'est toi qui avais tort. »`,va:'f_ps'},
      {t:`Porter l'écorce vous-même aux ruines, cette nuit, avec Mia.`,va:'bois'}]},
    bois:{texte:[`La forêt est noire. Mia trotte devant, puis s'arrête, le poil hérissé. Sur une branche basse, deux yeux jaunes. Un carcajou, la bête la plus méchante des bois, qui n'a peur de rien et surtout pas de vous. Il saute.`],
     choix:[
      {t:`Le combattre.`,va:'carcajou'},
      {t:`Lancer FEU pour l'effrayer.`,va:'f_porte',cout:1},
      {t:`Lui lancer votre galette et filer.`,va:'f_porte',si:a('galette'),f:sac('galette',-1)}]},
    carcajou:{combat:{nom:'Le carcajou',hab:6,end:6,gagne:'f_porte',fuite:'f_coeur',fuirTxt:'Rentrer en courant et laisser Mia porter l\'écorce'},texte:[`Il est petit, tout en griffes et en dents. Mia aboie autour de vous.`]},
    f_porte:{fin:'+',texte:[`Vous arrivez aux ruines griffé, essoufflé, avec de la neige jusque dans le col. Vous glissez l'écorce sous la toile de la tente et vous redescendez sans un bruit. À l'aube, Mia rapporte la réponse : un cœur gravé, et dessous : « T'es monté en pleine nuit ? T'es fou. Vas-tu venir me chercher ? »`],f:plus(1)},
    f_coeur:{fin:'+',texte:[`Mia revient à l'aube avec une autre écorce. Un cœur gravé, maladroit. Et dessous : « Vas-tu venir me chercher ? »`]},
    f_ps:{fin:'-',texte:[`Mia revient à l'aube avec une écorce. « Toi aussi tu me manques. Pis non, c'était toi. » Puis, plus bas : « Vas-tu venir me chercher quand même ? »`]}
  }},

  /* ======================= 2. LA ROUTE ======================= */
  {titre:'La route',img:'img/zones/CIT006.webp',debut:'debut',scenes:{
    debut:{texte:[
      `« Ce soir », écrit-elle. Vous êtes déjà dans vos bottes. Vous sellez Brindille, votre vieille jument. Mia saute devant. La route monte entre les sapins, la neige tourbillonne autour de votre lanterne, et votre cœur fait ce bruit ridicule et magnifique des cœurs qui espèrent.`,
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
     choix:[{t:`Repartir au galop.`,va:'loups'}]},
<<<<<<< HEAD
    forge2:{img:'forgeron',texte:[`Pendant qu'il frappe, il vous parle de sa femme, morte depuis dix ans. « On s'est chicanés trente ans. Je donnerais ma forge pour une chicane de plus. » Il vous rend Brindille, ferrée de neuf, et vous glisse le vieux fer dans la main. « Porte-bonheur. Va. Pis sois pas trop fier. » (Vous gagnez 1 point de Chance.)`],
     choix:[{t:`Repartir au galop.`,va:'loups',f:st=>{sac('fer')(st);F(st).cha=(F(st).cha||0)+1}}]},
=======
    forge2:{img:'forgeron',texte:[`Pendant qu'il frappe, il vous parle de sa femme, morte depuis dix ans. « On s'est chicanés trente ans. Je donnerais ma forge pour une chicane de plus. » Il vous rend Brindille, ferrée de neuf, et vous glisse le vieux fer dans la main. « Porte-bonheur. Va. Pis sois pas trop fier. »`],
     choix:[{t:`Repartir au galop.`,va:'loups',f:sac('fer')}]},
>>>>>>> origin/main
    loups:{texte:[`Dans la côte, des ombres glissent entre les sapins, de chaque côté du chemin. Des loups. Cinq, six, sept. Brindille hennit et se cabre. Le plus gros sort au milieu du chemin, la babine retroussée.`],
     choix:[
      {t:`Mettre pied à terre et affronter le chef de la meute.`,va:'meute'},
      {t:`Lancer FEU : les loups ont peur du feu.`,va:'colporteuse',cout:1,f:{loups:1}},
      {t:`Éperonner Brindille et passer au galop.`,va:'colporteuse',test:'hab',rate:'mordu'}]},
    mordu:{texte:[`Le chef de la meute vous saute à la jambe au passage. Ses crocs traversent la botte. Brindille l'envoie rouler d'un coup de sabot, et vous passez, la jambe en sang.`],
     choix:[{t:`Serrer les dents et continuer.`,va:'colporteuse',f:blesse(4)}]},
    meute:{combat:{nom:'Le chef de la meute',hab:7,end:8,gagne:'colporteuse'},texte:[`Il tourne autour de vous, les autres derrière lui. Si vous le battez, la meute s'en ira.`]},
    boiter:{texte:[
      `Brindille avance en boitant, de plus en plus mal. Au détour du chemin, elle s'arrête net et refuse d'aller plus loin. Elle vous regarde, l'œil triste.`],
     choix:[
      {t:`La laisser à l'abri sous un sapin et continuer à pied.`,va:'pont'},
      {t:`La forcer à avancer, à coups de talon.`,va:'chute'},
      {t:`Faire demi-tour vers la forge.`,va:'forge'}]},
    chute:{mort:true,texte:[`Brindille fait trois pas, glisse sur la glace et tombe sur le côté, dans le ravin, avec vous dessous. Mia aboie toute la nuit. Là-haut, Audrey attend devant sa tente, puis elle rentre, et elle se dit que vous avez encore choisi l'orgueil.`]},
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
    pied:{texte:[`Vous marchez dans la neige jusqu'aux genoux. Au milieu de la côte, une charrette est renversée en travers du chemin. Une vieille femme essaie de la redresser, seule, dans le froid.`],
     choix:[
      {t:`L'aider, même si ça vous met en retard.`,va:'aider'},
      {t:`Lui promettre d'envoyer quelqu'un, et continuer.`,va:'arrivee',f:{passe:1}}]},
    colporteuse:{img:'colporteuse',texte:[`Au milieu de la côte, une charrette est renversée en travers du chemin. Une vieille colporteuse essaie de la redresser, seule, dans le froid. Ses casseroles sont éparpillées dans la neige.`],
     choix:[
      {t:`L'aider, même si ça vous met encore plus en retard.`,va:'aider'},
      {t:`Faire sauter Brindille par-dessus la charrette et continuer.`,va:'arrivee',f:{passe:1}}]},
    aider:{img:'colporteuse',texte:[
      `Vous redressez la charrette, vous ramassez les casseroles, une par une. La vieille vous regarde faire. « T'es pressé, toi. Une femme ? » Vous dites oui. Elle fouille dans son sac et vous tend un petit flacon. « Du vin d'épices. Le meilleur de la vallée. Ça réchauffe les cœurs gelés. »`],
     choix:[
      {t:`Prendre le vin d'épices et la remercier.`,va:'arrivee',f:st=>{F(st).vin=1;F(st).aide=1;sac('vin')(st)}},
      {t:`« Gardez votre vin. Vous n'auriez pas plutôt une corde ? »`,va:'corde'}]},
    corde:{img:'colporteuse',texte:[`La vieille rit, la bouche pleine de trous. « Un homme qui monte voir une femme avec une corde. J'ai tout vu, dans ma vie. » Elle vous donne une bonne corde de chanvre, et vous tape la joue. « Les explorateurs de mon temps disaient : qui monte sans corde redescend sans gloire. »`],
     choix:[{t:`La remercier et repartir.`,va:'arrivee',f:st=>{F(st).aide=1;sac('corde')(st)}}]},
    lac:{texte:[
      `Le lac est blanc et lisse comme une nappe. Au milieu, la glace chante sous les sabots de Brindille. Un son long, grave, qui ne vous plaît pas. Mia s'arrête et refuse d'avancer.`],
     choix:[
      {t:`Écouter Mia et faire demi-tour.`,va:'forge'},
      {t:`Lancer FEU pour vous réchauffer et foncer.`,va:'noye'},
      {t:`Descendre et marcher à côté de la jument, doucement.`,va:'glace',test:'cha',rate:'noye'}]},
    noye:{mort:true,texte:[`La chaleur de votre sort fait fondre la glace sous vos pieds. C'est même assez logique, quand on y pense. Vous n'avez pas le temps d'y penser.`]},
    glace:{texte:[`Pas à pas, la glace tient. Elle craque, elle gémit, mais elle tient. Vous arrivez sur l'autre rive trempé de sueur, avec une demi-heure d'avance. Mia vous regarde comme on regarde un imbécile chanceux.`],
     choix:[{t:`Monter vers les ruines.`,va:'arrivee'}]},
    arrivee:{texte:[
      st=>F(st).aide?`Vous arrivez enfin, avec une heure de retard. Elle vous attend devant sa tente, bras croisés, mais les yeux doux.`:`Vous arrivez. Elle vous attend devant sa tente, bras croisés, mais les yeux doux.`,
      `« T'es en retard. »`],
     choix:[
      {t:`« Je sais. Je suis plein de regrets. »`,va:'f_regrets'},
      {t:`Raconter la colporteuse et la charrette, tout simplement.`,va:'f_charrette',si:st=>F(st).aide},
      {t:`Lui tendre le caillou tiède du troll : « C'est pour toi. C'est une longue histoire. »`,va:'f_caillou',si:a('caillou')},
      {t:`Accuser le forgeron, la jument, la neige et les dieux.`,va:'f_excuses'},
      {t:`« Moi, en retard ? C'est toi qui m'as fait attendre un mois. »`,va:'f_pique'}]},
    f_regrets:{fin:'+',texte:[`Elle rit malgré elle. « T'es cave. » Elle vous prend par la main. Ses doigts sont gelés, les vôtres aussi. Ça n'a aucune importance.`]},
    f_charrette:{fin:'+',texte:[`Elle vous écoute, puis elle vous prend le visage entre ses mains froides. « T'as aidé une vieille dans la neige, en retard pour me voir. » Elle secoue la tête. « C'est pour ça que je t'ai écrit, imbécile. » Le flacon de vin d'épices vous chauffe la poche.`]},
    f_caillou:{fin:'+',texte:[`Elle prend le caillou, le tourne dans ses doigts. Il brille un peu plus fort. « Une pierre de troll ? Ils en donnent une par siècle. À ceux qui leur disent la vérité. » Elle vous regarde autrement. « Qu'est-ce que tu lui as dit ? » Vous rougissez. Elle sourit. « Tu me le diras plus tard. »`],f:st=>{plus(1)(st);sac('caillou',-1)(st)}},
    f_excuses:{fin:'-',texte:[`Elle vous écoute énumérer vos malheurs, les bras toujours croisés. « Le forgeron, la jument, la neige. » Elle soupire. « Jamais toi, hein ? » Elle vous fait entrer quand même. Mais le froid est entré avec vous.`]},
    f_pique:{fin:'-',texte:[`Ses yeux lancent des éclairs. Elle ouvre la bouche, puis la referme. « On va pas recommencer ça à soir. » Elle vous fait entrer, mais elle ne vous prend pas la main.`],f:plus(-1)}
  }},

  /* ======================= 3. LA SOURCE CHAUDE (18+, déguisé) ======================= */
  {titre:'La source chaude',img:'img/zones/portraits/CIT-audrey.webp',legende:'Audrey',debut:'gargouille',scenes:{
    gargouille:{img:'img/zones/CIT.webp',texte:[`Audrey vous mène vers la source par la nef de la cathédrale. Au passage, une gargouille de pierre tourne la tête vers vous. Puis elle descend de son pilier, lourdement, et la poussière tombe de ses ailes. « Ah non, pas à soir », soupire Audrey. « Elle se réveille quand un homme monte ici avec des intentions. »`],
     choix:[
      {t:`Vous battre contre elle.`,va:'statue'},
      {t:`Demander à Audrey comment la rendormir.`,va:'rendormir'},
      {t:`Lancer LUM pour l'éblouir et passer.`,va:'debut',cout:1,test:'cha',rate:'statue'}]},
    rendormir:{texte:[`« Faut lui dire pourquoi t'es venu. La vraie raison. Elle sent les menteurs. » Audrey croise les bras. Elle attend, elle aussi.`],
     choix:[
      {t:`« Je suis venu pour toi. Parce que tu me manques. »`,va:'debut',f:plus(1)},
      {t:`« Je suis venu pour la source chaude, évidemment. »`,va:'statue'}]},
    statue:{combat:{nom:'La gargouille',hab:8,end:8,gagne:'debut',mort:`Une aile de pierre vous écrase contre un pilier. Audrey crie votre nom. La gargouille remonte sur son socle, satisfaite.`},texte:[`La pierre est dure, et elle frappe fort. ZAP l'entamerait mieux que vos poings.`]},
    debut:{texte:[
      `La source chaude fume dans la nuit froide, au milieu des pierres de la vieille cathédrale. Audrey sort de la vapeur, les cheveux mouillés collés aux épaules, avec ce sourire en coin qui a fait tomber des royaumes plus solides que le vôtre.`,
      `L'eau est chaude, la nuit est claire, et vos regrets fondent comme neige au soleil de juillet. « Tu m'as manqué », dit-elle simplement.`],
     choix:[
      {t:`La prendre dans vos bras, sans un mot.`,va:'bain'},
      {t:`Tenter une phrase poétique, Baudelaire à l'appui.`,va:'poeme'},
      {t:`Lancer FEU pour réchauffer l'ambiance.`,va:'feu'},
      {t:`Lancer ZAP.`,va:'zap'},
      {t:`Lancer BAS, pour que Basile voie enfin ça.`,va:'alf'}]},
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
    f_bouder:{fin:'-',texte:[`Vous boudez une heure, assis sur une pierre glacée. Elle finit par sortir de l'eau, s'enrouler dans sa cape et vous tendre la main. « Viens-t'en, grand bébé. » La soirée est sauvée. Votre fierté, un peu moins.`]},
    feu:{texte:[`L'air autour de la source devient tiède comme un soir de juillet. La vapeur danse. Audrey éclate de rire : « T'es cave. » Mais elle se rapproche, l'eau clapote contre sa peau, et le rire devient autre chose.`],
     choix:[{t:`Vous laisser faire.`,va:'bain'}]},
    zap:{texte:[`L'éclair part un peu trop fort. Il fait sauter la lanterne, roussit un sapin et frappe, très loin, la vieille cloche de la montagne, qui sonne un coup. En bas, toutes les lumières de Saint-David-de-Falardeau s'allument une à une.`],
     choix:[
      {t:`Rire avec elle.`,va:'zap2'},
      {t:`Recommencer, pour l'impressionner.`,va:'zap2b',test:'cha',rate:'zap3',cout:2}]},
    zap2b:{texte:[`La cloche sonne trois coups et toute la montagne tremble. Une plaque de neige glisse des ruines, vous frôle et s'écrase dans la vallée. Audrey vous regarde, blanche de peur, puis de rage, puis elle rit nerveusement. « Plus jamais. Promets. »`],
<<<<<<< HEAD
     choix:[{t:`Promettre, la main sur le cœur.`,va:'bain'}]},
=======
     choix:[{t:`Promettre, la main sur le cœur.`,va:'vapeur'}]},
>>>>>>> origin/main
    zap2:{texte:[`Audrey vous regarde, les sourcils levés. « Un peu d'enthousiasme, hein ? » Puis elle rit à en pleurer, la tête contre votre épaule. « Tout le village va savoir que t'es monté me voir. » Elle n'a pas l'air de s'en plaindre.`],
     choix:[{t:`…`,va:'bain'}]},
    zap3:{mort:true,texte:[`Le deuxième ZAP réveille la cloche pour de bon. Elle sonne, sonne, et la montagne tremble. Une avalanche de neige descend des ruines et vous emporte, vous et votre envie d'impressionner. Audrey, elle, avait plongé. Elle s'en sort. Elle vous en voudra longtemps de cette mort stupide.`]},
    alf:{texte:[`Vous levez la main. Les trois lettres sont déjà sur vos lèvres. Audrey vous regarde, et toute la chaleur de la source quitte son visage. « Fais pas ça. »`],
     choix:[
      {t:`Baisser la main. « Je niaisais. »`,va:'niaiser'},
      {t:`Lancer BAS quand même.`,va:'f_alf'}]},
    niaiser:{texte:[`Elle vous fixe un long moment. « Niaise pas avec ça. Jamais. » Puis elle vous éclabousse en plein visage, et la guerre d'eau qui suit finit comme finissent les guerres d'eau entre adultes.`],
     choix:[{t:`…`,va:'bain'}],f:{alfred:1}},
    f_alf:{mort:true,titreMort:'Le familier bâillonné',texte:[`Vous lancez BAS. Basile se pose sur une pierre de la source, regarde Audrey, et crie tout haut ce qu'il voit, à pleine voix, vers le village. Audrey le voit, et ses yeux lancent des éclairs plus vrais que n'importe quel ZAP. « Je t'avais dit : jamais. Même à sa demande. » Les pierres se referment, la source gèle d'un coup, et vous vous réveillez seul dans la neige, sans rien. Le sort du bannissement était réel, maître.`]},
    bain:{texte:[
      `Elle sort de l'eau jusqu'à la taille, sans se presser, et la lanterne fait briller les gouttes sur ses épaules. Elle vous regarde la regarder. Elle ne détourne pas les yeux. Vous non plus.`,
      `« T'as encore tes bottes », dit-elle. Sa voix a baissé d'un ton. « Pis ta veste. Pis tout le reste. » Elle tend la main vers le premier bouton, puis s'arrête, les doigts à un pouce de vous. « Dis-le, si tu veux que j'arrête. »`],
     choix:[
      {t:`« Arrête pas. »`,va:'vapeur',f:plus(1)},
      {t:`Lui prendre la main et la poser vous-même sur votre cœur, qui cogne.`,va:'vapeur',f:plus(1)},
      {t:`Faire une blague, parce que vous avez le vertige.`,va:'bainblague'}]},
    bainblague:{texte:[`« J'ai peur que mes lunettes s'embuent. » Elle éclate de rire, vous les enlève elle-même et les pose sur une pierre. « Là. Tu vois plus rien. T'as plus d'excuse. » Ses mains sont chaudes de l'eau de la source. Les boutons cèdent un à un.`],
     choix:[{t:`Vous laisser faire.`,va:'vapeur'}]},
    vapeur:{texte:[
      `Vos vêtements font un tas sur la neige. L'eau chaude, la nuit froide, sa peau contre la vôtre, son souffle dans votre cou, ses ongles dans votre dos. Elle vous mord l'épaule, pas très doucement, et elle rit contre votre bouche. Plus de regrets, plus de silences, plus de familier banni : juste deux adultes qui se retrouvent, comme on rentre chez soi.`,
      `Ce qui se passe ensuite ne regarde ni les dieux du chaos, ni Basile, ni personne. Le grimoire se referme pudiquement sur la vapeur de la source.`],
     choix:[
      {t:`Plus tard, rester là, sans rien dire, à regarder les étoiles.`,va:'f_etoiles'},
      {t:`Plus tard, lui demander si c'était aussi bien qu'avant.`,va:'f_question'},
      {t:`Plus tard, sortir le vin d'épices de la colporteuse.`,va:'f_vin',si:st=>F(st).vin}]},
    f_etoiles:{fin:'+',texte:[`Vous ne dites rien. Elle non plus. Une étoile filante passe au-dessus de la cloche, et vous ne faites pas de vœu : vous l'avez déjà, contre votre épaule.`]},
    f_question:{fin:'-',texte:[`Elle vous regarde comme on regarde un enfant qui demande s'il a été sage. « T'es vraiment pas capable de juste être là, hein ? » Elle rit, mais un peu moins. Il faudra apprendre à vous taire au bon moment.`]},
    f_vin:{fin:'+',texte:[`Vous sortez le flacon. Elle le reconnaît tout de suite. « Le vin de la vieille Agathe ? Elle en donne à personne ! » Vous racontez la charrette. Elle boit une gorgée, vous en donne une. Le vin est chaud, la nuit est froide, et elle vous regarde comme si vous étiez quelqu'un de bien.`]}
  }},

  /* ======================= 4. LA NUIT À MARCHER ======================= */
  {titre:'La nuit à marcher',img:'img/zones/CIT024.webp',debut:'debut',scenes:{
    debut:{texte:[
      `Vous ne dormez pas. Vous marchez sans but entre les sapins, sa main dans la vôtre. Les pierres de la vieille cathédrale, la cloche enfoncée dans la montagne, les lumières de la ville en bas. Mia court devant et revient, court devant et revient.`,
      `« Tu me manques quand t'es là aussi, des fois », dit-elle doucement.`],
     choix:[
      {t:`Serrer sa main plus fort, sans rien dire.`,va:'serrer'},
      {t:`Lui demander ce qu'elle veut dire.`,va:'dire'},
      {t:`Faire une blague, pour éviter le sujet.`,va:'blague'}]},
    serrer:{texte:[`Vous serrez sa main plus fort. C'est votre réponse, et elle la comprend. Vous arrivez au pied de la cloche. La lèvre de bronze dépasse du roc, couverte de givre. Au-dessus, une corniche d'où l'on voit toute la vallée.`],
     choix:[
      {t:`Grimper sur la corniche pour lui montrer la vue.`,va:'grimper'},
      {t:`Vous asseoir contre la cloche, avec elle.`,va:'cloche'},
<<<<<<< HEAD
      {t:`Poser l'oreille contre le bronze de la cloche.`,va:'dessous'},
      {t:`Entrer dans la nef, où brille une lueur pâle.`,va:'spectre'}]},
    dessous:{texte:[`Le bronze est glacé contre votre joue. D'abord, rien. Puis, très loin sous la montagne, quelque chose respire. Lentement. Une respiration si vaste que la cloche vibre à chaque souffle. Ce n'est pas la cloche qui est tombée dans la montagne. C'est la montagne qu'on a fermée avec la cloche.`,
      `Audrey est toute pâle. « T'entends, toi aussi ? L'empereur et l'impératrice l'ont enfermée là. Je sais pas ce que c'est. Je sais juste qu'elle se retourne dans son sommeil chaque fois que quelqu'un ment à quelqu'un qu'il aime. »`],
     choix:[
      {t:`Écouter encore, pour comprendre.`,va:'abime',test:'cha',rate:'vertige'},
      {t:`Reculer, et prendre la main d'Audrey.`,va:'cloche',f:plus(1)},
      {t:`Frapper la cloche du poing, pour voir.`,va:'vertige'}]},
    vertige:{texte:[`La chose sous la montagne s'arrête de respirer. Elle vous a entendu. Pendant un instant, vous savez exactement combien vous êtes petit, et combien de temps elle a devant elle. Vous tombez à genoux, le nez en sang. Audrey vous tire en arrière par le col.`],
     choix:[{t:`Reprendre votre souffle contre elle.`,va:'cloche',f:blesse(3)}]},
    abime:{texte:[`Vous écoutez. Sous le souffle, il y a des mots, très vieux, répétés depuis mille ans par deux voix : un homme et une femme. Le sort perdu du couple impérial. Ce n'est pas une formule. Ce sont trois mots, dits chaque nuit, et c'est ça qui tient la chose endormie.`,
      `Depuis que l'impératrice est partie, plus personne ne les dit. La cloche se fend un peu plus chaque hiver.`],
     choix:[{t:`Le dire à Audrey, à voix basse.`,va:'cloche',f:st=>{F(st).secret=1;plus(1)(st)}}]},
=======
      {t:`Entrer dans la nef, où brille une lueur pâle.`,va:'spectre'}]},
>>>>>>> origin/main
    spectre:{img:'couple',texte:[`Au milieu de la nef, une femme de brume flotte au-dessus des dalles, une couronne sur la tête. L'impératrice du tableau. Elle vous regarde, puis Audrey. Sa voix est un vent froid. « Il ne l'a jamais dit. Le dis-tu, toi ? » Le froid vous mord jusqu'aux os.`],
     choix:[
      {t:`Le dire, tout haut, à Audrey : « Je t'aime. »`,va:'bague'},
      {t:`Lancer ZAP sur le fantôme.`,va:'fantome',cout:2},
      {t:`Reculer et emmener Audrey loin d'ici.`,va:'cloche',f:blesse(2)}]},
    fantome:{combat:{nom:'Le spectre de l\'impératrice',hab:9,end:6,gagne:'cloche',zap:false,mort:`Le froid du spectre entre dans votre poitrine et n'en ressort plus. Vous mourez avec, sur les lèvres, les trois mots que vous n'avez pas dits.`},texte:[`Votre éclair la traverse sans rien lui faire. Elle hurle. Il faudra la repousser à mains nues, dans le froid.`]},
    bague:{texte:[`Audrey vous regarde, saisie. Le spectre sourit, pour la première fois depuis mille ans, et se défait comme de la vapeur. Sur la dalle où elle flottait, il reste une bague d'or, fine, glacée. Audrey la ramasse et vous la met dans la main. « Garde-la. Elle est à toi, je pense. »`],
     choix:[{t:`Sortir avec elle vers la cloche.`,va:'cloche',f:st=>{sac('bague')(st);plus(1)(st)}}]},
    dire:{texte:[`Elle cherche ses mots. « Des fois, t'es à côté de moi, pis t'es ailleurs. Dans ta tête, dans tes regrets, dans ton orgueil. Pis moi je te parle, pis tu m'entends pas. »`],
     choix:[
      {t:`« Tu as raison. »`,va:'cloche'},
      {t:`« Toi aussi, tu fais ça. »`,va:'aussi'}]},
    aussi:{texte:[`Elle s'arrête. « Ah, c'est ça qu'on fait ? On compte les points ? » Mia se couche dans la neige entre vous deux, comme pour séparer deux chiens qui grognent.`],
     choix:[
      {t:`« Non. Excuse-moi. Continue. »`,va:'cloche'},
      {t:`« Ben oui, on compte. Et je mène. »`,va:'f_points'}]},
    f_points:{fin:'-',texte:[`Elle lâche votre main. Vous marchez côte à côte jusqu'à l'aube, sans vous toucher, chacun sûr de mener au compte. Personne ne gagne à ce jeu-là. Vous le savez tous les deux.`],f:plus(-1)},
    blague:{texte:[`Vous faites une blague sur Basile. Elle rit, poliment. Puis elle se tait. Vous sentez que vous venez de refermer une porte qu'elle avait mis du courage à ouvrir.`],
     choix:[
      {t:`Rouvrir la porte : « Pardon. Tu disais ? »`,va:'dire'},
      {t:`Continuer à faire le clown.`,va:'grimper'}]},
    grimper:{texte:[`La corniche est couverte de glace. Audrey vous regarde monter. « T'es pas obligé de me prouver quoi que ce soit, tu sais. »`],
     choix:[
      {t:`Redescendre. Elle a raison.`,va:'cloche'},
<<<<<<< HEAD
      {t:`Vous encorder au pilier et monter jusqu'au bord.`,va:'vue',si:a('corde')},
=======
>>>>>>> origin/main
      {t:`Monter jusqu'au bord, pour lui montrer.`,va:'vue',test:'hab',rate:'falaise'}]},
    vue:{texte:[`Vous arrivez au bord. Toute la vallée est là, blanche sous la lune, et les lumières du village comme des braises. Vous redescendez en tremblant. Audrey vous attrape par le col. « Si tu refais ça, je te tue moi-même. » Elle vous embrasse quand même.`],
     choix:[{t:`Vous asseoir contre la cloche, avec elle.`,va:'cloche'}]},
    falaise:{mort:true,texte:[`La vue est magnifique, une demi-seconde. Puis la glace cède sous votre botte. La dernière chose que vous entendez, c'est la cloche, qui résonne de votre chute, un long coup grave dans la nuit.`]},
    cloche:{texte:[
      `Vous vous asseyez contre le bronze froid. Elle pose la tête sur votre épaule. Après un long moment, elle dit : « J'ai reçu une lettre. De la cour de l'Empereur. Ils ont entendu parler de mes fouilles. Ils m'offrent une charge de sorcière impériale. À la capitale. Loin. »`,
      `Elle ne vous regarde pas. « Je sais pas quoi faire. »`],
     choix:[
      {t:`« Si c'est ton rêve, vas-y. Je t'aime assez pour ça. »`,va:'f_va',f:{cour:'va'}},
      {t:`« Tu peux pas me faire ça, pas maintenant. »`,va:'f_pas',f:{cour:'pas'}},
      {t:`« Et si je venais avec toi ? »`,va:'f_avec',f:{cour:'avec'}},
      {t:`Ne rien dire. Attendre qu'elle décide.`,va:'f_rien',f:{cour:'rien'}}]},
    f_va:{fin:'+',texte:[`Elle se tourne vers vous, surprise. « T'es sérieux ? » Vous l'êtes, et ça vous fend le cœur. Elle vous embrasse, longtemps. « T'es pas facile à quitter, tu sais. »`]},
    f_pas:{fin:'-',texte:[`Elle se raidit contre vous. « Je te demande pas la permission. Je te demande ce que t'en penses. » Vous ne répondez rien de mieux. La cloche est froide dans votre dos.`]},
    f_avec:{fin:'+',texte:[`Elle éclate de rire, puis elle se tait. « Toi, à la cour ? Avec ta veste rouge pis ta chienne ? » Mia remue la queue, comme si c'était oui. Audrey vous regarde longtemps. « On verra. »`]},
    f_rien:{fin:'-',texte:[`Vous ne dites rien. Elle attend. Le silence dure trop longtemps. « C'est ça que je veux dire, quand je dis que tu me manques quand t'es là », souffle-t-elle.`]}
  }},

  /* ======================= 5. LE MOMENT DE VÉRITÉ ======================= */
  {titre:'Le moment de vérité',img:'img/zones/portraits/CIT-audrey.webp',legende:'Audrey',debut:'debut',scenes:{
    debut:{texte:[
      `L'aube n'est pas encore là. Près du feu de la tente, elle vous regarde longuement, de ce regard qui lit en vous comme dans un grimoire ouvert.`,
      `« Tu pètes des coches, tu me repousses, pis après tu reviens avec tes cœurs. Je sais plus. »`,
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
      `La dispute éclate comme un orage d'été : rapide, violente, injuste des deux côtés. Des mots que vous regrettez avant même qu'ils aient fini de sonner.`,
      `Elle se lève, prend sa lanterne et s'en va dans le noir des ruines. Mia vous regarde, puis elle la suit.`],
     choix:[
      {t:`La suivre tout de suite, dans le noir.`,va:'noir'},
      {t:`Attendre une heure, puis lui faire porter par Mia une écorce avec juste un cœur.`,va:'coeur'},
      {t:`Rentrer à Saint-David-de-Falardeau. C'est elle qui est partie.`,va:'f_partir'}]},
    noir:{texte:[`Vous courez entre les pierres, sans lanterne. Vous entendez Mia aboyer quelque part devant. Le sol sonne creux sous vos pieds : vous êtes au-dessus de la crypte.`],
     choix:[
      {t:`Continuer à courir, plus vite.`,va:'chute',test:'cha',rate:'crypte'},
      {t:`Vous arrêter et l'appeler par son nom.`,va:'appeler'}]},
    crypte:{mort:true,texte:[`Une dalle bascule, comme la première fois que vous êtes venu ici. Cette fois, personne n'est là pour vous tendre la main. Audrey vous cherche jusqu'au matin. Elle vous trouve, et elle ne pardonnera jamais à la montagne.`]},
    chute:{texte:[`Une dalle bascule, comme la première fois. Vous tombez dans la crypte, sur le dos. Dans le noir, quelque chose bouge entre les tombeaux. Des os qui claquent. Un gardien de la crypte, une épée rouillée à la main.`],
     choix:[
      {t:`Le combattre dans le noir.`,va:'gardien'},
      {t:`Lancer LUM pour voir la sortie et vous enfuir.`,va:'appeler',cout:1},
      {t:`Crier le nom d'Audrey.`,va:'gardien',f:blesse(1)}]},
<<<<<<< HEAD
    gardien:{combat:{nom:'Le gardien de la crypte',hab:7,end:6,gagne:'coffre',mort:`L'épée rouillée trouve votre cœur dans le noir. Audrey vous cherche jusqu'au matin. Elle vous trouve, et elle ne pardonnera jamais à la montagne.`},texte:[`Il frappe au bruit. Vous frappez à l'instinct.`]},
    coffre:{texte:[`Le gardien retombe en tas d'os. Derrière lui, sur un tombeau, un coffret de fer que personne n'a ouvert depuis mille ans. Le sceau impérial brille dans le noir. Les sceaux impériaux sont rarement là pour faire joli.`],
     choix:[
      {t:`L'ouvrir doucement, du bout des doigts.`,va:'lettre',test:'hab',rate:'dard'},
      {t:`Lancer LUM pour regarder la serrure d'abord.`,va:'lettre',cout:1},
      {t:`Le laisser : Audrey vous attend.`,va:'appeler'}]},
    dard:{texte:[`Un dard jaillit de la serrure et se plante dans votre main. Elle enfle, elle brûle. Le coffret s'ouvre quand même.`],
     choix:[{t:`Regarder dedans, en suçant votre main.`,va:'lettre',f:blesse(3)}]},
    lettre:{img:'couple',texte:[`Dedans, une seule feuille de parchemin, pliée en quatre. L'écriture de l'empereur. « Je t'écris cette lettre pour la trois centième fois. Je ne te l'enverrai pas plus que les autres. Reviens. » Il n'y a pas de date. Vous la glissez dans votre veste.`],
     choix:[{t:`Remonter et appeler Audrey.`,va:'appeler',f:sac('lettre')}]},
=======
    gardien:{combat:{nom:'Le gardien de la crypte',hab:7,end:6,gagne:'appeler',mort:`L'épée rouillée trouve votre cœur dans le noir. Audrey vous cherche jusqu'au matin. Elle vous trouve, et elle ne pardonnera jamais à la montagne.`},texte:[`Il frappe au bruit. Vous frappez à l'instinct.`]},
>>>>>>> origin/main
    appeler:{texte:[`Vous criez son nom. Une fois. Deux fois. Une lanterne s'allume entre les pierres, tout près. Elle était assise là, à trois pas, à pleurer en silence.`],
     choix:[{t:`Vous asseoir à côté d'elle.`,va:'coeur2'}]},
    coeur:{texte:[`Mia revient au bout d'un long moment, la queue basse. Puis une lanterne s'allume entre les pierres. Audrey revient, les yeux rouges.`],
     choix:[{t:`La regarder venir.`,va:'coeur2'}]},
    coeur2:{texte:[`Elle s'assoit à côté de vous, sans rien dire. Vous sentez que ce que vous direz maintenant comptera plus que tout le reste.`],
     choix:[
      {t:`« Reste. »`,va:'reste'},
      {t:`Vous excuser longuement, avec de belles phrases.`,va:'f_phrases'}]},
    f_phrases:{fin:'-',texte:[`Vous parlez longtemps. C'est bien dit, c'est sincère, c'est trop. Elle vous écoute jusqu'au bout, puis elle pose un doigt sur vos lèvres. « T'avais juste à dire un mot. » Elle reste quand même. Mais quelque chose s'est fatigué en elle.`]},
    f_partir:{fin:'-',texte:[`Vous redescendez seul. Mia ne vous suit pas : elle est restée avec elle. En bas, votre isba est froide. Vous allumez le poêle en vous répétant que vous aviez raison. Le poêle s'en fiche.`],f:st=>{F(st).audrey=(F(st).audrey||0)-2;F(st).miaHaut=1}},
    reste:{texte:[
      `« Reste. » Un mot. Pas d'excuses fleuries, pas de plaidoyer. Juste la vérité, dite comme un homme qui a compris.`,
      `Ses yeux s'embuent un peu. Elle détesterait que vous le disiez.`],
     choix:[
      {t:`Ne pas le dire.`,va:'nuit'},
      {t:`Le dire quand même, doucement : « T'as les yeux mouillés. »`,va:'f_yeux'}]},
    nuit:{texte:[
      `Elle reste. Elle souffle la lanterne. Dans le noir de la tente, il n'y a plus que les braises, sa respiration, et le froissement d'une couverture qu'on écarte. « Viens ici », dit-elle. Ce n'est pas une question.`,
      `Cette fois, personne n'est pressé. Elle prend son temps, et elle vous apprend à prendre le vôtre. Dehors, la neige tombe sur la toile. Le vieux tableau du couple impérial, accroché au mât, regarde poliment ailleurs.`],
     choix:[
      {t:`Plus tard, lui dire merci. Juste merci.`,va:'f_reste'},
      {t:`Plus tard, vous endormir le premier, la tête sur son ventre.`,va:'f_reste',f:plus(1)}]},
    f_reste:{fin:'+',texte:[`Elle reste. Et la conversation devient ce qu'elle devient toujours avec elle : honnête jusqu'à faire mal, tendre jusqu'à faire fondre. Elle parle de ses peurs, vous des vôtres. Deux adultes cabossés qui se choisissent quand même, un soir à la fois.`],f:plus(1)},
    f_yeux:{fin:'+',texte:[`« Ta gueule », dit-elle en riant à travers ses larmes. Elle vous frappe l'épaule, puis elle se blottit contre vous. Elle reste. Vous parlez jusqu'à ce que le feu ne soit plus que des braises.`]}
  }},

  /* ======================= 6. LA TEMPÊTE ======================= */
  {titre:'La tempête',img:'img/zones/CIT038.webp',debut:'debut',scenes:{
    debut:{texte:[
      st=>F(st).miaHaut?`Le lendemain, une tempête tombe sur la montagne. Vers midi, Audrey frappe à votre porte, couverte de neige, affolée. « Mia s'est sauvée. Je l'ai cherchée partout. Je pense qu'elle est montée vers la cloche. »`:`Au matin, une tempête tombe sur la montagne. Le vent hurle entre les pierres. Vous vous réveillez dans la tente : Mia n'est plus là. Ses traces partent vers la cloche, et la neige les efface déjà.`,
      `Je dois retrouver Mia. Comme le premier jour.`],
     choix:[
      {t:`Partir tout de suite, avec Audrey.`,va:'ensemble'},
      {t:`Dire à Audrey de rester à l'abri, et partir seul.`,va:'seul'},
      {t:`Lancer BAS : Basile trouvera Mia en un instant, d'en haut.`,va:'alf'}]},
    alf:{texte:[`Audrey vous attrape le poignet avant que vous ayez fini la première lettre. « Je sais que t'as peur. Moi aussi. Mais si tu l'appelles, je m'en vais, pis je reviens pas. »`],
     choix:[
      {t:`Baisser la main. Chercher Mia à la façon des hommes : en marchant.`,va:'ensemble'},
      {t:`Vous dégager et lancer BAS. C'est votre chienne.`,va:'f_alf'}]},
    f_alf:{mort:true,titreMort:'Le familier bâillonné',texte:[`Basile trouve Mia en un instant, c'est vrai. Il tourne au-dessus d'elle en criant son nom. Mais quand vous vous retournez, Audrey n'est plus là. Ni la tente, ni la source, ni le tableau. Les ruines sont vides, comme si elle n'avait jamais existé. Le sort du bannissement était réel, maître. Vous redescendez avec votre chienne et votre corbeau, et vous ne riez plus jamais tout à fait.`]},
    seul:{texte:[`Audrey vous regarde comme si vous l'aviez giflée. « Je suis pas en sucre. C'est ma chienne aussi, astheure. »`],
     choix:[
      {t:`« Tu as raison. Viens. »`,va:'ensemble'},
      {t:`« Reste ici, je te dis. »`,va:'solo'}]},
    solo:{texte:[`Vous partez seul dans la tempête. Le vent vous gifle, la neige vous aveugle. Au pied de la cloche, deux chemins : la corniche glacée, qui monte, ou le ruisseau gelé, qui contourne.`],
     choix:[
      {t:`La corniche : c'est plus court.`,va:'corniche'},
      {t:`La corniche, encordé à la lèvre de la cloche.`,va:'cordee',si:a('corde')},
      {t:`Le ruisseau : c'est plus sûr.`,va:'ruisseau',f:{solo:1}}]},
    cordee:{texte:[`Le vent vous arrache deux fois de la paroi, et deux fois la corde vous retient. Vous arrivez au-dessus de la cloche, juste au-dessus d'une petite boule noire et blanche qui tremble sous la lèvre de bronze. Et juste au-dessus d'un ours blanc qui dort entre elle et le ruisseau. Vous descendez derrière lui, sans un bruit.`],
     choix:[{t:`Prendre Mia dans vos bras et remonter par la corde.`,va:'trouvee'}]},
    corniche:{mort:true,texte:[`La corniche est plus courte, en effet. Surtout pour descendre. Le vent vous décroche au troisième pas. Audrey vous retrouve au printemps, Mia à côté de vous : elle ne vous avait jamais quitté.`]},
    ensemble:{texte:[`Vous partez tous les deux dans la tempête, encordés, sa lanterne et la vôtre. Le vent hurle. À mi-chemin, Audrey glisse et tombe. Elle se relève en grimaçant : sa cheville a tourné.`],
     choix:[
      {t:`La porter jusqu'à l'abri des ruines, puis repartir chercher Mia.`,va:'porter'},
      {t:`La laisser là, sous un rocher, et courir chercher Mia.`,va:'laisser'},
      {t:`La porter, et chercher Mia en même temps, en criant son nom.`,va:'crier'}]},
    voix:{texte:[`Dans le vent, une voix vous appelle par votre nom. C'est la voix d'Audrey. Elle vient de la gauche, du côté du ravin. Mais Audrey est contre vous, sur votre dos, et elle ne dit rien. Elle a entendu, elle aussi. « C'est pas moi », souffle-t-elle. « Réponds pas. Les choses qui vivent dans les tempêtes apprennent les voix de ceux qu'on aime. »`],
     choix:[
      {t:`Ne pas répondre, et marcher droit devant.`,va:'trouvee',f:{ensemble:1}},
      {t:`Répondre, pour voir ce que c'est.`,va:'trouvee',test:'cha',rate:'mimique',f:{ensemble:1}},
      {t:`Lancer LUM vers la voix.`,va:'mimique',cout:1}]},
    mimique:{combat:{nom:'La voix du vent',hab:8,end:7,gagne:'trouvee',mort:`La chose vous emmène dans le ravin, en vous parlant tout le long avec la voix d'Audrey. La vraie crie votre nom derrière vous. Vous ne savez plus laquelle écouter.`},texte:[`Dans la lueur, une forme longue et blanche, sans visage, avec une bouche où il faudrait des yeux. Elle dit « Reste » avec la voix d'Audrey. Audrey, la vraie, descend de votre dos et ramasse une pierre.`],f:{ensemble:1}},
    porter:{texte:[`Vous la portez sur votre dos jusqu'à la tente. Elle ne dit rien, le visage dans votre cou. Vous allumez le feu, vous lui bandez la cheville. Elle vous attrape la main. « Ramène-la. Pis reviens. »`],
     choix:[{t:`Repartir dans la tempête.`,va:'ruisseau'}]},
    laisser:{texte:[`Vous la laissez sous un rocher, avec votre cape. « J'en ai pour une minute. » Elle hoche la tête, les dents serrées. Une minute, dans une tempête, c'est long.`],
     choix:[{t:`Courir vers la cloche.`,va:'ruisseau',f:{laissee:1}}]},
    crier:{texte:[`Vous avancez lentement, Audrey sur le dos, en criant le nom de Mia dans le vent. Elle crie avec vous. Vos deux voix ensemble portent plus loin qu'une seule. Et puis, très loin, un aboiement.`],
<<<<<<< HEAD
     choix:[{t:`Suivre l'aboiement.`,va:'voix',f:{ensemble:1}}]},
=======
     choix:[{t:`Suivre l'aboiement.`,va:'trouvee',f:{ensemble:1}}]},
>>>>>>> origin/main
    ruisseau:{texte:[`Vous suivez le ruisseau gelé jusqu'au pied de la cloche. Sous la lèvre de bronze, là où la neige ne tombe pas, une petite boule noire et blanche tremble. Mia. Mais entre elle et vous, quelque chose de très gros se lève de sa sieste d'hiver : un ours blanc des montagnes, réveillé par la tempête, et de très mauvaise humeur.`],
     choix:[
      {t:`L'affronter pour arriver jusqu'à Mia.`,va:'ours'},
      {t:`Lancer FEU pour le faire reculer.`,va:'glaceMia',cout:1,test:'cha',rate:'ours'},
      {t:`Lui jeter votre galette, loin, dans la neige.`,va:'glaceMia',si:a('galette'),f:sac('galette',-1)}]},
    ours:{combat:{nom:'L\'ours des neiges',hab:9,end:10,gagne:'glaceMia',mort:`L'ours vous couche dans la neige d'un seul coup de patte. Mia aboie jusqu'à ce que la tempête couvre sa voix.`},texte:[`Il est énorme. ZAP ne sera pas de trop.`]},
    glaceMia:{texte:[`L'ours s'éloigne dans la tempête. Mia a une patte prise dans une fente de la glace.`],
     choix:[
      {t:`Casser la glace à mains nues, doucement.`,va:'trouvee'},
      {t:`Lancer FEU sur la glace pour aller plus vite.`,va:'feuglace'}]},
    feuglace:{texte:[`La glace fond d'un coup, et Mia avec elle glisse dans l'eau noire du ruisseau. Vous plongez le bras jusqu'à l'épaule et vous la rattrapez par le foulard. Elle tousse, elle tremble, mais elle vit. Vous aussi, de justesse.`],
     choix:[{t:`La serrer contre vous et rentrer.`,va:'trouvee'}]},
    trouvee:{img:'mia',texte:[
      `Mia vous lèche tout le visage, en gémissant comme un chiot. Vous la serrez dans votre veste.`,
      st=>F(st).ensemble?`Audrey pleure et rit sur votre dos. « Je t'avais dit que c'était ma chienne aussi. »`:F(st).laissee?`Vous revenez au rocher en courant. Audrey est là, bleue de froid, furieuse et soulagée. « Une minute, hein ? »`:`Vous rentrez à la tente. Audrey vous attend devant le feu, la cheville bandée ou les bras croisés, peu importe : elle vous attend.`],
     choix:[
      {t:`Dire à Audrey que vous avez eu peur de la perdre, elle aussi.`,va:'f_peur'},
      {t:`Faire le héros : « C'était rien. »`,va:'f_heros'},
      {t:`Lui reprocher d'avoir laissé Mia sortir.`,va:'f_reproche'}]},
    f_peur:{fin:'+',texte:[`Elle vous regarde longtemps. « Moi aussi », dit-elle. C'est tout. C'est assez. Le soir, vous dormez tous les trois devant le feu, Mia au milieu, comme une petite famille de fortune.`],f:plus(1)},
    f_heros:{fin:'-',texte:[`« C'était rien », dites-vous, en claquant des dents. Elle lève les yeux au ciel. « T'es ben con. » Elle vous enroule quand même dans une couverture. Mais vous avez encore gardé pour vous ce qui comptait.`]},
    f_reproche:{fin:'-',texte:[`Le silence tombe comme une pierre. « Tu penses que je l'ai fait exprès ? » Elle détourne la tête. Mia, entre vous deux, regarde l'un puis l'autre. Même elle a l'air déçue de vous.`],f:plus(-2)}
  }},

  /* ======================= 7. L'AUBE ======================= */
  {titre:'L\'aube',img:'img/zones/CIT-couple-imperial.webp',legende:'Le portrait du couple impérial',debut:'debut',scenes:{
    debut:{texte:[
      `La tempête est passée. L'aube se lève sur les ruines, pâle et rose. En bas, sur la route, un traîneau aux couleurs de l'Empereur attend : on est venu chercher la sorcière pour la cour.`,
      st=>F(st).cour==='va'?`Audrey a sa malle prête. Elle vous regarde. « T'as dit que tu m'aimais assez pour me laisser partir. Je m'en souviens. »`:F(st).cour==='avec'?`Audrey a sa malle prête, et une deuxième, vide. « Celle-là, c'est pour tes affaires. Si t'étais sérieux. »`:`Audrey a sa malle prête. Elle ne vous a pas encore dit si elle partait.`,
      `Dans la tente, le vieux tableau du couple impérial vous regarde, joue contre joue.`],
     choix:[
      {t:`« Reste. » Juste ça.`,va:'reste'},
      {t:`Porter sa malle jusqu'au traîneau, en souriant.`,va:'porter'},
      {t:`Monter dans le traîneau avec elle et Mia.`,va:'monter',si:st=>F(st).cour==='avec'},
      {t:`Rester les bras croisés : si elle veut partir, qu'elle parte.`,va:'bras'},
      {t:`Lancer BAS pour effrayer les chevaux.`,va:'f_alf'}]},
    f_alf:{mort:true,titreMort:'Le familier bâillonné',texte:[`Basile fond sur le traîneau en criant comme cent corbeaux. Les chevaux s'emballent, en effet. Audrey s'en va quand même : à pied, dans la neige, sans se retourner. « Même à sa demande », croasse Basile, l'air sincèrement désolé. Le sort du bannissement était réel, maître.`]},
    reste:{texte:[`Elle pose sa malle. Elle vous regarde comme le premier soir, sous la tente, quand elle vous visait avec son arbalète. « Pourquoi ? »`],
     choix:[
      {t:`« Parce que je t'aime. Pis que j'ai fini de faire le fier. »`,va:'chasseur'},
      {t:`« Parce que j'ai besoin de toi ici. »`,va:'besoin'},
      {t:`« Parce que la cour, c'est pas pour toi. »`,va:'f_tete'},
      {t:`Lui tendre la lettre de l'empereur. « Il a attendu mille ans de trop. Pas moi. »`,va:'chasseur',si:a('lettre'),f:plus(2)},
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
    monter:{texte:[`Vous lancez votre sac dans la malle vide. Mia saute dans le traîneau la première, ravie. Audrey vous regarde, incrédule, puis elle éclate de rire. « T'es complètement fou. »`],
     choix:[{t:`« Ben oui. »`,va:'f_route'}]},
    bras:{texte:[`Vous restez là, les bras croisés. Elle attend un mot. Il ne vient pas. Elle soulève sa malle elle-même.`],
     choix:[
      {t:`Craquer et courir derrière elle.`,va:'courir'},
      {t:`La laisser partir.`,va:'f_orgueil'}]},
    courir:{texte:[`Vous courez dans la neige. Elle est déjà assise dans le traîneau. Elle vous regarde arriver, essoufflé, ridicule.`],
     choix:[
      {t:`« Reste. »`,va:'chasseur'},
      {t:`Faire un long discours sur vos sentiments.`,va:'f_tard'}]},
    chasseur:{texte:[`Audrey pose sa malle. Mais le cocher descend du traîneau et jette son manteau dans la neige. Dessous, une cotte de mailles et le sceau de la cour. « La cour n'invite pas, sorcière. Elle ordonne. » C'est un chasseur de sorcières, et il tire son épée.`],
     choix:[
      {t:`Vous mettre entre lui et Audrey.`,va:'duel'},
<<<<<<< HEAD
      {t:`Vous écarter : « C'est une sorcière, bonhomme. Bonne chance. »`,va:'sorciere'},
      {t:`Lancer ZAP sur son épée.`,va:'duel',cout:2,f:{zapChasseur:1}},
      {t:`Montrer la bague de l'impératrice : elle porte le sceau impérial.`,va:'f_coeur',si:a('bague')}]},
    sorciere:{img:'audrey',texte:[
      `Audrey vous jette un regard surpris, puis ravi. Elle retrousse ses manches. « Enfin un homme qui me laisse travailler. »`,
      `Ce qui suit est court. Il y a un éclair, un cri, une épée qui fond comme une chandelle, et un chasseur de sorcières qui court vers la vallée en caleçon, poursuivi par Mia. Audrey souffle sur ses doigts. « La cour ordonne, hein ? » Elle se tourne vers vous, les yeux encore pleins d'éclairs, et vous embrasse à vous couper le souffle.`],
     choix:[{t:`Reprendre votre souffle.`,va:'f_coeur',f:plus(2)}]},
=======
      {t:`Lancer ZAP sur son épée.`,va:'duel',cout:2,f:{zapChasseur:1}},
      {t:`Montrer la bague de l'impératrice : elle porte le sceau impérial.`,va:'f_coeur',si:a('bague')}]},
>>>>>>> origin/main
    duel:{combat:{nom:'Le chasseur de sorcières',hab:9,end:8,gagne:'f_coeur',mort:`Le chasseur essuie son épée dans la neige. Audrey hurle. On l'emmène à la cour, et Mia court derrière le traîneau jusqu'au bout de la route.`},texte:[st=>F(st).zapChasseur?`Votre éclair lui arrache l'épée des mains, mais il sort une dague. Audrey vous crie de faire attention.`:`Il connaît son métier. Audrey ramasse une pelle, au cas où.`]},
    f_coeur:{fin:'+',img:'couple',texte:[
      `Elle reste. Elle renvoie le traîneau avec une lettre polie pour l'Empereur, et un post-scriptum qu'elle refuse de vous montrer.`,
      `L'aube se lève sur les ruines. Il y aura d'autres disputes, d'autres silences, d'autres fers perdus en pleine nuit. Mais ce matin, vous avez choisi le cœur plutôt que l'orgueil, et c'est le seul sort qui compte vraiment.`],f:plus(1)},
    f_attendre:{fin:'+',texte:[`Elle vous embrasse, longtemps, devant le cocher qui regarde ailleurs. Le traîneau part. Le soir même, une écorce arrive sous votre porte, portée par un corbeau de la cour : « Tu me manques déjà. Garde la tente au chaud. »`],f:{loin:1}},
    f_route:{fin:'+',texte:[`Le traîneau descend la montagne au soleil levant, avec une sorcière, un fou en veste rouge et une chienne qui aboie aux sapins. Derrière vous, la cloche sonne un coup, toute seule. Saint-David-de-Falardeau vous attendra.`],f:{loin:1}},
    f_tete:{fin:'-',texte:[`Ses yeux se durcissent. « Tu décides pour moi, astheure ? » Elle reste quand même, parce que c'était déjà sa décision. Mais elle vous le fera payer en silences, cet hiver.`]},
    f_tard:{fin:'-',texte:[`Vous parlez, vous parlez. Elle vous écoute, le menton tremblant. Puis le cocher fait claquer son fouet. « Je t'aime, imbécile », dit-elle. « Mais t'avais juste à dire un mot. » Le traîneau part.`],f:{loin:1}},
    f_orgueil:{fin:'-',texte:[`Le silex et la braise. Vous avez choisi l'orgueil jusqu'au bout. La Sorcière s'éloigne dans la brume des ruines, et il ne vous reste que vos regrets et un corbeau qui croasse, de très loin : « Je te l'avais dit, maître. »`],f:st=>{F(st).audrey=(F(st).audrey||0)-3;F(st).loin=1}}
  }}
  ],

  /* fins du livre selon le niveau atteint après le septième chapitre (sept pas de ±1 : le niveau est impair) */
  fins:[
    {min:7,titre:'La Sorcière et le Rôdeur',img:'img/zones/CIT034.webp',
     t:[`Saint-David-de-Falardeau se souvient de tout ce qui compte. Au-dessus de la ville, la cloche impériale a retrouvé sa voix : elle sonne un coup à chaque mariage, et les vieux disent qu'elle n'avait plus chanté depuis l'empereur et l'impératrice du tableau.`,
        `Le givre brille sur les toits, la source chaude fume toute l'année, et les gens d'en bas montent aux ruines le soir pour regarder les aurores. Ils disent qu'une sorcière et un rôdeur y vivent, avec une chienne noire et blanche. Ils disent qu'on les entend se chicaner, puis rire.`]},
    {min:5,titre:'Un soir à la fois',img:'img/zones/CIT024.webp',
     t:[`La ville est douce et claire. On s'y écrit des écorces pour un oui, pour un non, et on y répond vite.`,
        `Vous et Audrey, vous vous choisissez encore, un soir à la fois. Ce n'est pas un conte de fées. C'est mieux.`]},
    {min:3,titre:'La lanterne des ruines',img:'img/zones/CIT.webp',
     t:[`Il y a eu des orgueils, et il y a eu des pardons. Plus de pardons.`,
        `Le soir, quand une lanterne clignote là-haut, dans les ruines, quelqu'un en bas répond tout de suite. Toute la ville connaît le signal, maintenant. Personne n'en rit.`]},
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
    {min:-7,titre:'Le corbeau avait raison',img:'img/zones/CIT025.webp',
     t:[`Vous avez eu raison sur tout, tout le temps. Il ne vous reste que ça.`,
        `La cloche s'est fendue. La source a gelé. Saint-David-de-Falardeau a oublié jusqu'au nom de la sorcière des ruines. Certains soirs, un vieux corbeau vient se poser sur votre fenêtre et ne répète rien. C'est sa façon d'être gentil.`]}
  ],
  /* ce qu'il advient d'Audrey, selon ce que le héros a choisi avec elle */
  epilogue:st=>{const a=st.f.audrey||0,loin=st.f.loin;
    if(a<=-3)return `Là-haut, dans les ruines, plus aucune lanterne ne brille. Certains soirs, Mia regarde longtemps vers la montagne.`;
    if(loin)return a>=2?`Chaque semaine, un corbeau de la cour apporte une écorce sous votre porte. Trois mots, jamais plus. Ce sont toujours les mêmes, et c'est très bien.`:`Parfois, un corbeau de la cour apporte une écorce. Pas souvent. Mia la renifle longtemps.`;
    return a>=2?`Au pied des ruines, la lanterne d'Audrey brille chaque soir. Elle vous attend, avec son sourire en coin. Mia court devant.`:`Audrey est restée. Ce n'est pas toujours facile. Mais la lanterne brille encore, là-haut.`},
  mort:'img/zones/CIT.webp'
};
})();
