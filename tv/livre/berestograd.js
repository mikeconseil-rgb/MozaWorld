/* Livre dont vous êtes le héros : Saint-David-de-Falardeau, la Ville-Écorce.
   v1 (13 déc. 2026, PR 248) : sept chapitres, trois réponses chacun. Jugée « bien », mais trop linéaire.
   v2 (13 déc. 2026, utilisateur) : « Je veux vraiment des arcs narratifs. [...] le but, c'est pas de faire plus un, plus un, plus un [...]
   en ligne droite. Je veux un vrai livre, des chances de mourir, des choix moraux [...]. C'est seulement après avoir passé un chapitre
   que le niveau va monter de 1 ou descendre de 1. »
   Donc : chaque chapitre est un petit réseau de scènes qui se ramifie ; plusieurs chemins mènent à une fin de chapitre vers la Mémoire
   (+1, faction Glace) ou vers l'Oubli (−1, faction Feu), d'autres à la mort. Le niveau ne bouge qu'à la fin d'un chapitre.
   Des marques (st.f) suivent le héros d'un chapitre à l'autre : l'écorce (qui la tient), l'argent, Daria, Ilarion, la chienne…
   Source : la chronique approuvée (design/histoire/chronique/CIT.md). Leçon jamais dite : on ne guérit pas d'une faute en l'effaçant,
   et les deux extrêmes sont deux mauvaises façons de traiter une faute. Écriture simple : phrases courtes, mots courants.
   Format d'une scène : texte (chaînes ou fonctions de st), choix [{t, va, f (marques posées), si (condition)}] ;
   une fin de chapitre porte fin:'+' ou fin:'-' ; une mort porte mort:true. */
(function(){
const F=st=>st.f;
const aEcorce=st=>F(st).ecorce==='vous';
window.LIVRE_BERESTOGRAD={
  id:'CIT',
  titre:'Saint-David-de-Falardeau',
  sousTitre:'la Ville-Écorce',
  poles:{plus:'Mémoire',moins:'Oubli'},
  factions:{plus:'Glace',moins:'Feu'},
  couverture:'img/zones/CIT.webp',
  depart:{or:3},
  garde:[
    `Vous, c'est vous : votre veste rouge, vos lunettes, et Mia, votre chienne, qui trotte devant.`,
    `Sept chapitres. Dans chacun, des chemins qui se séparent, des gens à croire ou pas, des choix qui coûtent. Au bout de chaque chapitre, selon le chemin pris, Saint-David-de-Falardeau monte d'un cran vers la Mémoire, ou descend d'un cran vers l'Oubli. Le lutrin affiche le résultat.`,
    `On peut mourir. Alors on perd tout, et on recommence.`,
    `18+ : un passage du livre est réservé aux adultes. Sensuel, rien d'explicite.`
  ],
  /* 14 déc. 2026 : introduction écrite par l'utilisateur lui-même, gardée telle quelle (orthographe et ponctuation seulement) ;
     sa chienne s'appelle Mia. */
  intro:{img:'img/zones/DON045.webp',auteur:'Introduction de l\'auteur',texte:[
    `Il pénétrait en cette sombre contrée qu'on appelait Saint-David-de-Falardeau. Sombre site, proche d'une ancienne ruine, d'une vieille cathédrale. Cette cloche lugubre, enfoncée dans cette montagne encore plus lugubre.`,
    `Oh mon Dieu. Ma chienne, Mia, sent quelque chose. Il y a quelque chose en ces lieux. Une puissance.`,
    `Je m'en vais la trouver. Je dois retrouver Mia.`]},
  legendes:{couple:'Le portrait du couple impérial',audrey:'Audrey',ilarion:'Ilarion, le chef des scribes',daria:'Daria',prince:'Le prince Zoran',passeur:'Le vieux passeur',conteuse:'La vieille conteuse',mia:'Mia'},
  img:{mia:'img/zones/portraits/CIT-mia.webp',passeur:'img/zones/portraits/CIT-passeur.webp',conteuse:'img/zones/portraits/CIT-conteuse.webp',couple:'img/zones/CIT-couple-imperial.webp',audrey:'img/zones/portraits/CIT-audrey.webp',ilarion:'img/zones/portraits/CIT-le-scribe-ilarion.webp',daria:'img/zones/portraits/CIT-daria.webp',prince:'img/zones/portraits/CIT-le-kniaz-vsevolod.webp'},
  chapitres:[

  /* ======================= PROLOGUE : AUDREY (14 déc. 2026, scène et choix écrits par l'utilisateur) =======================
     « Ensuite, je tombe sur la belle et souriante Audrey. En lieu improbable au pied des ruines. Dans une tente de prospecteur.
     Elle y faisait des fouilles. Choix : l'attaquer, lui parler, la séduire. » Les suites de chaque choix sont développées ici.
     Le prologue ne fait pas bouger le niveau : il mène au chapitre 1 (fin:'suite'). */
  {prologue:true,titre:'Audrey',img:'img/zones/portraits/CIT-audrey.webp',legende:'Audrey',debut:'tente',scenes:{
    tente:{texte:[
      `Ensuite, je tombe sur la belle et souriante Audrey. En lieu improbable, au pied des ruines : dans une tente de prospecteur. Elle y faisait des fouilles.`,
      `Une lanterne, des pelles, des caisses pleines de pierres taillées et de vieilles écorces. Elle essuie ses mains sur son pantalon et vous regarde, sans peur, avec un sourire en coin.`],
     choix:[
      {t:`L'attaquer.`,va:'attaque'},
      {t:`Lui parler.`,va:'parler'},
      {t:`La séduire.`,va:'seduire'}]},
    attaque:{texte:[
      `Vous vous jetez sur elle. Audrey ne crie pas. Elle recule d'un pas, et quand vous relevez la tête, une arbalète de prospecteur vous vise entre les deux yeux.`,
      `« Mauvaise idée », dit-elle doucement, sans perdre son sourire. « Les gens qui viennent seuls dans ces ruines cherchent toujours quelque chose. Vous, vous cherchez quoi ? »`],
     choix:[
      {t:`Lui arracher l'arbalète.`,va:'carreau'},
      {t:`Lever les mains et dire la vérité : vous cherchez votre chienne.`,va:'f_attaque_pardon'},
      {t:`Mentir : vous êtes un garde du prince, en inspection.`,va:'mensonge'}]},
    carreau:{mort:true,texte:[`Le carreau part avant que vos doigts touchent le bois. Audrey soupire, range l'arbalète et reprend ses fouilles. Le lendemain, elle notera dans son carnet : « Un homme en rouge. Pressé. »`]},
    mensonge:{texte:[
      `Audrey éclate de rire. « Un garde du prince, en veste rouge, sans cheval et sans lance ? » Elle baisse quand même l'arbalète.`,
      `« Les gardes du prince, je les connais. Ils viennent me prendre une écorce sur deux. Si vous en êtes un, vous allez repartir les mains vides. Si vous n'en êtes pas un, vous êtes un menteur. Dans les deux cas, la porte est là. »`],
     choix:[
      {t:`Partir sans rien dire.`,va:'f_partir'},
      {t:`Avouer le mensonge et vous excuser.`,va:'f_attaque_pardon'}]},
    f_partir:{fin:'suite',texte:[`Vous sortez dans le vent froid. Derrière vous, la lanterne s'éteint. Plus bas, au loin, vous entendez un aboiement, du côté de la rivière. C'est Mia. Vous descendez vers l'eau, seul, sans rien savoir de ce qui vous attend.`]},
    f_attaque_pardon:{fin:'suite',texte:[
      `Audrey vous regarde longtemps. Puis elle baisse l'arbalète. « Une chienne noire et blanche ? Elle est passée ce matin. Elle a volé un os dans ma marmite et filé vers la rivière, vers la ville de bois. »`,
      `Elle ne vous propose ni thé ni aide. Vous l'avez attaquée : elle ne l'oubliera pas. Vous descendez vers la rivière.`],f:{audrey:-1}},
    parler:{texte:[
      `Audrey vous fait asseoir sur une caisse. Elle fouille les ruines de la vieille cathédrale. « Les gens d'en bas, à Saint-David-de-Falardeau, écrivent tout sur de l'écorce et ne jettent rien. Mais il y a trente ans, ils ont commencé à gratter un nom. Moi, je cherche ce qu'ils ont oublié. »`,
      `Elle vous montre une écorce noircie. « Celle-ci vient de la cloche, là-haut. On dit qu'elle a sonné toute seule le matin où le frère du prince s'est noyé. »`],
     choix:[
      {t:`Lui demander si elle a vu Mia, votre chienne.`,va:'f_parler_mia'},
      {t:`Lui proposer de l'aider à creuser une heure, en échange de son aide.`,va:'creuser'},
      {t:`Lui voler l'écorce noircie pendant qu'elle a le dos tourné.`,va:'vol'}]},
    f_parler_mia:{fin:'suite',texte:[`« Noire et blanche, avec un foulard ? » Audrey sourit. « Elle est passée ce matin, la truffe au vent. Elle descendait vers la rivière, vers la ville de bois. » Elle vous donne une galette pour la route. « Si vous trouvez des écorces que personne ne veut lire, revenez me voir. »`],f:{audrey:1}},
    creuser:{img:'couple',texte:[
      `Vous creusez à côté d'elle, dans la poussière de la cathédrale. Sous une dalle, votre pelle dégage d'abord un vieux tableau, noirci par les siècles : un empereur et une impératrice, joue contre joue. Audrey l'essuie de sa manche et s'arrête net. L'empereur porte vos lunettes. L'impératrice a son visage à elle. Elle rit, un peu trop fort. « Le hasard. »`,
      `Plus bas, un coffret de bois. Dedans, une écorce intacte, et un nom : Radim.`,
      `Audrey la regarde par-dessus votre épaule. « C'est vous qui l'avez trouvée. Elle est à vous. Mais en bas, on vous la prendra, si on la voit. »`],
     choix:[
      {t:`Garder l'écorce.`,va:'f_creuser_garder',f:{ecorce:'vous'}},
      {t:`La laisser à Audrey : elle saura mieux qu'en faire.`,va:'f_creuser_laisser'}]},
    f_creuser_garder:{fin:'suite',texte:[`Vous glissez l'écorce dans votre veste. Audrey vous dit que votre chienne est passée ce matin, vers la rivière et la ville de bois. Elle vous serre la main. « Faites attention à ce nom. Il a déjà tué. »`],f:{audrey:1}},
    f_creuser_laisser:{fin:'suite',texte:[`Audrey range l'écorce dans une caisse, avec soin, comme on couche un enfant. « Merci. Ici, elle ne risque rien. » Elle vous indique le chemin : votre chienne est passée ce matin, vers la rivière et la ville de bois.`],f:{audrey:1}},
    vol:{texte:[`Vous glissez l'écorce dans votre manche. Audrey se retourne, une tasse dans chaque main. Elle voit la caisse ouverte. Elle voit votre manche.`],
     choix:[
      {t:`Rendre l'écorce et avouer.`,va:'f_vol_rendre'},
      {t:`Nier.`,va:'f_vol_nier'},
      {t:`Vous enfuir avec.`,va:'fuite'}]},
    fuite:{mort:true,texte:[`Les ruines la nuit ne pardonnent pas. Vous courez entre les pierres, une dalle bascule, et vous tombez dans la crypte de la vieille cathédrale. Là-haut, la cloche ne sonne pas pour vous.`]},
    f_vol_rendre:{fin:'suite',texte:[`Audrey reprend l'écorce sans un mot. Puis elle vous tend quand même la tasse. « Au moins, vous savez rendre. Votre chienne est descendue vers la rivière, ce matin. » Elle ne sourit plus.`]},
    f_vol_nier:{fin:'suite',texte:[`« Comme vous voudrez. » Audrey vous regarde partir avec l'écorce noircie. Elle ne vous dit pas où est allée votre chienne. Vous la cherchez une heure dans le froid, avant d'entendre ses aboiements du côté de la rivière.`],f:{audrey:-1,ecorceCloche:1}},
    seduire:{texte:[
      `Vous lui faites votre plus beau sourire, celui des grands jours. Audrey hausse un sourcil. Puis elle rit, franchement.`,
      `« Ça fait trois semaines que je ne parle qu'à des pierres. Asseyez-vous, beau parleur. » Elle sort une gourde de vin et deux tasses. Le feu crépite. Elle est drôle, vive, et elle a de très beaux yeux. Au bout d'un moment, elle penche la tête. « Vous me charmez pour quelque chose. Quoi ? »`],
     choix:[
      {t:`Avouer : vous cherchez votre chienne, et vous aviez peur qu'elle vous chasse.`,va:'f_seduire_vrai'},
      {t:`Continuer le jeu : « Pour vos beaux yeux, rien d'autre. »`,va:'nuit'},
      {t:`Profiter qu'elle a bu pour fouiller ses caisses.`,va:'fouiller'}]},
    f_seduire_vrai:{fin:'suite',texte:[`Audrey rit encore, mais autrement. « Enfin un homme honnête. » Votre chienne est passée ce matin, vers la rivière et la ville de bois. Elle vous embrasse sur la joue, à la mode d'ici. « Revenez me raconter. Et revenez honnête. »`],f:{audrey:2}},
    nuit:{texte:[`La nuit passe vite, près du feu. Au matin, Audrey est déjà partie fouiller. Sur votre veste, un petit mot : « Votre chienne a filé vers la rivière hier. Merci pour la soirée. » Votre bourse est plus légère.`],
     choix:[
      {t:`Lui courir après pour récupérer votre argent.`,va:'f_courir'},
      {t:`Laisser faire : vous aviez menti aussi, à votre façon.`,va:'f_laisser'}]},
    f_courir:{fin:'suite',texte:[`Vous ne la retrouvez pas dans les ruines. Elle connaît chaque pierre, vous aucune. Vous descendez vers la rivière, plus pauvre et un peu vexé.`],f:st=>{F(st).or=Math.max(0,F(st).or-2)}},
    f_laisser:{fin:'suite',texte:[`Vous riez tout seul. Elle a pris deux pièces. Vous lui aviez pris une soirée sous un faux sourire. Vous êtes quittes. Vous descendez vers la rivière.`],f:st=>{F(st).or=Math.max(0,F(st).or-2);F(st).audrey=1}},
    fouiller:{texte:[`Pendant qu'elle chantonne près du feu, vous soulevez le couvercle d'une caisse. Elle ne chantonne plus.`],
     choix:[
      {t:`Vous excuser et partir.`,va:'f_fouiller'},
      {t:`La menacer pour qu'elle se taise.`,va:'carreau'}]},
    f_fouiller:{fin:'suite',texte:[`Audrey vous montre la sortie, sans colère, ce qui est pire. Dehors, vous entendez Mia aboyer au loin, du côté de la rivière. Vous descendez seul.`],f:{audrey:-1}}
  }},

  /* ======================= 1. LE GUÉ ======================= */
  {titre:'Le gué',img:'img/zones/CIT.webp',debut:'debut',scenes:{
    debut:{texte:[
      `Vous arrivez au bord d'une rivière large et lente. Mia est là, sur la rive, trempée, la queue battante. Vous la serrez contre vous. De l'autre côté, sur une butte de boue noire, se dresse une ville de bois au milieu des bouleaux : Saint-David-de-Falardeau.`,
      `Il n'y a qu'un endroit pour passer : un gué de galets. Un passeur attend avec sa barque. « Une pièce, et vous gardez les pieds secs. »`,
      `Mia, elle, file déjà vers l'amont, le nez dans le vent.`],
     choix:[
      {t:`Traverser le gué à pied, sur les galets.`,va:'gue'},
      {t:`Payer le passeur.`,va:'passeur',f:st=>{F(st).or--}},
      {t:`Suivre Mia vers l'amont.`,va:'amont'}]},
    gue:{texte:[
      `L'eau glacée monte jusqu'aux genoux. Au milieu, votre pied heurte quelque chose de dur : un vieux poteau couché sous l'eau, couvert d'écorces clouées.`,
      `Les écorces sont grattées, toutes blanches. Toutes sauf une. On y lit un nom : Radim.`],
     choix:[
      {t:`Arracher l'écorce et l'emporter.`,va:'porte',f:{ecorce:'vous'}},
      {t:`La laisser où elle est. Ce n'est pas à vous.`,va:'porte'}]},
    passeur:{img:'passeur',texte:[
      `Le passeur rame lentement. Il parle beaucoup, comme les gens seuls. « Ici, on écrit tout sur l'écorce de bouleau : les dettes, les promesses. Et on ne jette rien. C'est notre loi. »`,
      `Il baisse la voix. « Sauf un nom. Celui du frère du prince. Il s'est noyé dans ce gué, il y a trente ans. Depuis, son nom, on le gratte. » Il vous regarde. « Je ne vous ai rien dit. »`],
     choix:[
      {t:`Lui donner une pièce de plus, pour son silence et pour ses mots.`,va:'porte',f:st=>{F(st).or--;F(st).passeur=1},si:st=>F(st).or>0},
      {t:`Lui demander comment s'appelait ce frère.`,va:'passeur2'},
      {t:`Ne rien répondre.`,va:'porte'}]},
    passeur2:{img:'passeur',texte:[
      `Le passeur cesse de ramer. La barque tourne lentement sur l'eau noire. « Radim », souffle-t-il enfin. « Il était l'aîné. Il devait être prince. »`,
      `Puis il vous dépose sur la rive, sans un mot de plus, et repart très vite.`],
     choix:[{t:`Monter vers la ville.`,va:'porte',f:{radim:1}}]},
    amont:{texte:[
      `Mia vous mène à un passage étroit. Les galets sont gros, l'eau va vite.`,
      `Au milieu, le courant vous prend les jambes. Votre sac, lourd de vos affaires et de votre argent, vous tire vers le fond.`],
     choix:[
      {t:`Lâcher le sac et nager.`,va:'rive',f:{or:0}},
      {t:`Garder le sac, coûte que coûte.`,va:'noye'}]},
    noye:{mort:true,texte:[`Le sac est trop lourd. La rivière vous garde, comme elle en a gardé d'autres avant vous. Sur la rive, Mia aboie longtemps.`]},
    rive:{img:'mia',texte:[
      `Vous sortez de l'eau sans rien, à part vos lunettes et votre veste trempée. Mia vous lèche le visage.`,
      `Dans la boue de la rive, elle a déterré une écorce intacte. Un nom y est gravé : Radim.`],
     choix:[
      {t:`Garder l'écorce.`,va:'porte',f:{ecorce:'vous'}},
      {t:`La reposer dans la boue.`,va:'porte'}]},
    porte:{texte:[
      `À la porte de la ville, un jeune garde nerveux fouille chaque voyageur. « Tout ce qui est écrit entre dans la ville et n'en ressort plus. Montrez vos affaires. »`,
      st=>aEcorce(st)?`L'écorce de Radim est dans votre poche.`:`Vous n'avez rien à cacher.`],
     choix:[
      {t:`Lui montrer l'écorce et demander qui est Radim.`,va:'question',si:aEcorce},
      {t:`Cacher l'écorce dans le collier de Mia.`,va:'cache',si:aEcorce},
      {t:`Lui glisser une pièce pour qu'il ne fouille pas.`,va:'pot',si:st=>aEcorce(st)&&F(st).or>0},
      {t:`Montrer vos affaires sans rien dire.`,va:'place',si:st=>!aEcorce(st)}]},
    question:{img:'conteuse',texte:[
      `Le garde blêmit. « Ce nom-là, on n'a pas le droit de le lire. » Il siffle. Deux autres gardes arrivent. Autour, les gens se taisent.`,
      `Une vieille femme murmure : « C'était le frère du prince. »`],
     choix:[
      {t:`Rendre l'écorce et vous excuser.`,va:'f_rendre'},
      {t:`Refuser : « Ce qui est écrit est dû. C'est votre propre loi. »`,va:'loi'},
      {t:`Reprendre l'écorce et courir vers les ruelles.`,va:'fleche'}]},
    fleche:{mort:true,texte:[`Vous êtes rapide, mais une flèche l'est davantage. Vous tombez au pied de la palissade, l'écorce dans la main. Le garde la ramasse et la donne à gratter.`]},
    f_rendre:{fin:'-',texte:[`Le garde garde l'écorce. On vous laisse entrer. Le soir, à l'auberge, on vous sert bien : ici, on aime l'étranger qui sait se taire. Mais vous avez vu un nom, et la ville vient de le reprendre.`]},
    loi:{img:'ilarion',texte:[
      `Les gardes hésitent. Vous venez de leur citer leur seule loi. Un homme en manteau de scribe s'approche. Il a de belles mains et un sourire poli : Ilarion, le chef des scribes.`,
      `« L'étranger connaît nos coutumes », dit-il. « Gardez votre écorce. Nous en reparlerons. »`],
     choix:[{t:`Entrer dans la ville, l'écorce en poche.`,va:'f_loi'}]},
    f_loi:{fin:'+',texte:[`On vous laisse passer. Vous avez gardé un nom que toute une ville veut oublier. Mais désormais, le chef des scribes connaît votre visage.`],f:{ilarionVu:1}},
    cache:{texte:[
      `Le garde fouille votre sac et ne trouve rien. Mia remue la queue sous son nez.`,
      `Sur la place, il y a une grande fosse. Des ouvriers sortent des écorces de la boue, et une jeune femme les gratte au couteau, jusqu'à ce qu'elles soient blanches. Elle a les mains en sang.`],
     choix:[
      {t:`Aller l'aider à porter ses paniers.`,va:'f_daria'},
      {t:`Passer votre chemin, avec votre secret.`,va:'f_secret'}]},
    f_secret:{fin:'+',texte:[`Vous trouvez une chambre froide près du gué. La nuit, vous sortez l'écorce du collier et vous relisez le nom. Radim. Quelqu'un devait s'en souvenir. Ce sera vous.`]},
    pot:{texte:[
      `Le garde prend la pièce et regarde ailleurs. « Je n'ai rien vu. »`,
      `Ces mots-là, vous les entendrez encore. Ici, regarder ailleurs a un prix, et vous venez de le payer.`],
     choix:[{t:`Entrer.`,va:'f_pot',f:st=>{F(st).or--}}]},
    f_pot:{fin:'-',texte:[`Vous avez l'écorce, mais vous êtes entré comme entrent ceux qui achètent le silence. Dans cette ville, c'est ainsi que les noms disparaissent.`]},
    place:{texte:[
      `Le garde ne trouve rien. Sur la place, il y a une grande fosse. Des ouvriers sortent des écorces de la boue, et une jeune femme les gratte au couteau, jusqu'à ce qu'elles soient blanches.`,
      `Elle a les mains en sang. Personne ne la regarde.`],
     choix:[
      {t:`Aller l'aider à porter ses paniers.`,va:'f_daria'},
      {t:`Demander à un ouvrier ce qu'on gratte là.`,va:'ouvrier'},
      {t:`Passer votre chemin : ce n'est pas votre affaire.`,va:'f_passer'}]},
    ouvrier:{texte:[
      `L'ouvrier crache dans la boue. « Des noms. Un nom, surtout. Le prince paie à l'écorce. » Il vous montre la tour de la porte, qui penche un peu. « Et plus on creuse, plus elle penche. Mais ça, c'est le gel, paraît-il. »`],
     choix:[
      {t:`Aller aider la jeune femme.`,va:'f_daria'},
      {t:`Chercher une auberge et dormir.`,va:'f_passer'}]},
    f_daria:{fin:'+',img:'daria',texte:[`Elle s'appelle Daria. Sa mère faisait ce travail. Elle est morte cet hiver, et le prince oblige Daria à la remplacer. « Je gratte des noms toute la journée », dit-elle. « Je ne sais même pas lesquels. » Elle vous regarde longtemps, comme si elle se demandait si l'on peut vous faire confiance.`],f:{daria:1}},
    f_passer:{fin:'-',texte:[`Vous trouvez une bonne auberge. Le vin est chaud, les gens aimables. Personne ne parle de la fosse. Au bout d'une heure, vous n'y pensez plus vous non plus.`]}
  }},

  /* ======================= 2. LA FILLE DE LA RACLEUSE ======================= */
  {titre:'La fille de la racleuse',img:'img/zones/portraits/CIT-daria.webp',legende:'Daria',debut:'debut',scenes:{
    debut:{texte:[
      `Le soir, on frappe à votre porte. C'est une jeune femme aux mains abîmées : Daria.`,
      st=>F(st).daria?`Elle vous a reconnu, sur la place. Vous êtes le seul à l'avoir aidée.`:`« On dit que vous n'avez pas peur des noms », souffle-t-elle.`,
      `Sa mère, Ouliana, était la racleuse. Elle ne savait pas lire, mais elle reconnaissait deux dessins : le nom de Radim, et la marque du prince. Un jour, elle a trouvé une écorce avec les deux. Elle ne l'a pas grattée. Elle l'a pliée en huit et cachée sous son lit.`,
      `Daria tient cette écorce dans sa main. « Je ne sais pas à qui me fier. »`],
     choix:[
      {t:`La déplier tout de suite, ensemble.`,va:'deplier'},
      {t:`Lui conseiller de la brûler. Elle serait enfin en sécurité.`,va:'bruler'},
      {t:`Lui proposer de la cacher chez vous.`,va:'cacher'},
      {t:`Lui dire de la porter au prince : c'est le plus sûr.`,va:'auprince'}]},
    deplier:{texte:[
      `Vous défaites le premier pli. Des pas montent l'escalier. On frappe fort. « Les scribes du prince. Ouvrez ! »`],
     choix:[
      {t:`Fuir par la fenêtre avec Daria.`,va:'toits'},
      {t:`Glisser l'écorce sous la paillasse et ouvrir.`,va:'ilarion',f:{ecorce:'vous'}},
      {t:`Barricader la porte avec le lit.`,va:'barricade'}]},
    barricade:{mort:true,texte:[`La porte tient un moment. Puis une hache passe à travers. On vous jette dans la grande fosse, avec les écorces raclées, et on vous recouvre de boue. Personne n'écrira votre nom.`]},
    toits:{texte:[
      `Les toits ronds sont couverts de givre. Daria court devant. Mia saute de toit en toit.`,
      `Au bout, une ruelle les sépare du toit voisin. Le saut est long, trop long peut-être, et le bord d'en face est glacé.`],
     choix:[
      {t:`Sauter.`,va:'saut'},
      {t:`Descendre par la gouttière et vous cacher dans la grande fosse, parmi les écorces.`,va:'fosse'}]},
    saut:{mort:true,texte:[`Vos doigts touchent le bord d'en face. Le givre fait le reste. En bas, Daria crie votre nom, une seule fois, puis elle s'enfuit avec l'écorce.`]},
    fosse:{texte:[
      `Dans la fosse, il fait noir et tout sent la boue. Daria tremble contre vous. Au-dessus, les torches passent et repassent.`,
      `Elle vous tend l'écorce. « Gardez-la. Moi, ils me retrouveront toujours. »`],
     choix:[
      {t:`Accepter l'écorce.`,va:'f_fosse',f:{ecorce:'vous',daria:1}},
      {t:`Refuser : c'est à elle de décider ce qu'on en fait.`,va:'f_fosse2',f:{ecorce:'daria',daria:2}}]},
    f_fosse:{fin:'+',texte:[`À l'aube, les gardes sont partis. Vous sortez de la boue, l'écorce contre la poitrine. Elle est lourde, pour un bout de bois.`]},
    f_fosse2:{fin:'+',texte:[`Daria garde l'écorce. Mais elle sait maintenant que quelqu'un, dans cette ville, est de son côté. À l'aube, elle vous serre la main avec ses doigts abîmés.`]},
    bruler:{texte:[
      `Daria vous regarde longtemps. « Brûler une écorce, c'est la seule chose interdite ici. Ma mère a risqué sa vie pour ne pas gratter celle-là. »`,
      `Elle hésite, puis elle approche l'écorce de la bougie.`],
     choix:[
      {t:`La laisser faire.`,va:'f_brule',f:{ecorce:'brulee'}},
      {t:`Lui retenir la main.`,va:'cacher'}]},
    f_brule:{fin:'-',texte:[`L'écorce flambe. Dans la chaleur, un pli s'ouvre, et vous lisez deux mots avant qu'ils noircissent : « regarde ailleurs ». Puis il ne reste rien. Daria pleure, soulagée et honteuse. Personne ne saura jamais ce que disait le reste.`]},
    auprince:{texte:[
      `Daria recule. « Au prince ? » Ses yeux se remplissent de colère. « Ma mère est morte de froid en grattant pour lui. »`],
     choix:[
      {t:`Insister : elle a une vie à vivre, pas une guerre à mener.`,va:'f_auprince'},
      {t:`Vous excuser et lui proposer de la cacher chez vous.`,va:'cacher'}]},
    f_auprince:{fin:'-',texte:[`Le lendemain, Daria porte l'écorce au palais. Le prince la remercie et lui donne une charge de lingère, loin de la fosse. Elle a chaud, cet hiver. Elle ne vous salue plus dans la rue.`],f:{ecorce:'prince',daria:0}},
    cacher:{texte:[
      `Vous soulevez une planche du plancher. L'écorce y disparaît. Mia se couche dessus, comme si elle avait compris.`,
      `Au matin, quelqu'un vous attend en bas, une bourse à la main.`],
     choix:[{t:`Descendre.`,va:'ilarion',f:{ecorce:'vous',daria:1}}]},
    ilarion:{img:'ilarion',texte:[
      `C'est Ilarion, le chef des scribes. Il est poli. « Une écorce a disparu de chez la défunte racleuse. Elle appartient au prince. »`,
      `« Celui qui la rapporte aura une maison sur la butte et une place parmi mes scribes. Celui qui la cache… la loi est la loi. »`],
     choix:[
      {t:`Lui donner l'écorce et prendre la bourse.`,va:'f_vendre'},
      {t:`Jurer que vous n'avez rien vu.`,va:'serment'},
      {t:`Lui demander pourquoi un chef des scribes a si peur d'un bout d'écorce.`,va:'defi'}]},
    f_vendre:{fin:'-',texte:[`Ilarion glisse l'écorce dans sa manche sans la déplier. Vous avez une maison sur la butte, avec un poêle de faïence. Daria ne vous parlera plus jamais. La nuit, de votre fenêtre, vous entendez racler.`],f:st=>{F(st).ecorce='ilarion';F(st).or+=5;F(st).daria=0}},
    serment:{texte:[
      `Ilarion sourit. « Ici, on écrit les serments. » Il sort une écorce vierge et un stylet. « Gravez-le : je n'ai rien vu. Si c'est faux, ce sera dû. »`],
     choix:[
      {t:`Graver le faux serment.`,va:'f_serment',f:{serment:1}},
      {t:`Poser le stylet. Vous ne graverez pas un mensonge.`,va:'defi'}]},
    f_serment:{fin:'-',texte:[`Il range votre serment avec soin, dans une boîte à lui. Vous gardez l'écorce. Mais il garde votre mensonge, écrit de votre main. Et ici, ce qui est écrit est dû.`]},
    defi:{texte:[
      `Ilarion ne sourit plus. « Vous êtes un étranger. Les étrangers repartent par le gué. Certains n'arrivent jamais de l'autre côté. »`,
      `Il s'en va. Vous savez maintenant deux choses : il a peur, et il est dangereux.`],
     choix:[{t:`Remonter vérifier que l'écorce est toujours sous la planche.`,va:'f_defi'}]},
    f_defi:{fin:'+',texte:[`Elle y est. Mia n'a pas bougé. Vous vous êtes fait un ennemi, mais vous n'avez rien vendu, et rien juré de faux.`],f:{ennemi:1}}
  }},

  /* ======================= 3. LA TOUR QUI PENCHE ======================= */
  {titre:'La tour qui penche',img:'img/zones/DON045.webp',debut:'debut',scenes:{
    debut:{texte:[
      st=>F(st).ecorce==='ilarion'?`Votre nouvelle maison est belle. De la fenêtre, on voit la grande fosse.`:F(st).ecorce==='vous'?`L'écorce dort sous votre plancher. Vous, vous dormez mal.`:`Vous dormez mal, dans cette ville qui gratte ses noms.`,
      `Au matin, un vieux charpentier vous prend par la manche. Il vous emmène au pied de la tour de la porte. Elle penche. On l'a calée avec des poutres.`,
      `« Le prince dit que c'est le gel », souffle-t-il. « Ce n'est pas le gel. Ce sont les écorces qui tiennent la butte, comme la paille tient la brique. Chaque fois qu'on en sort une de la fosse, la boue se tasse. Et on creuse tous les jours, pour trouver le nom de Radim. »`],
     choix:[
      {t:`Grimper dans la tour pour voir les dégâts.`,va:'tour'},
      {t:`Aller voir les ouvriers de la fosse.`,va:'fosse'},
      {t:`Aller au palais prévenir le prince.`,va:'palais'}]},
    tour:{texte:[
      `Les marches gémissent. En haut, une fente traverse le mur, assez large pour y passer la main.`,
      `Par la fente, vous voyez la palissade : un pan entier a glissé vers la rivière. Sous vos pieds, une poutre craque.`],
     choix:[
      {t:`Redescendre tout de suite.`,va:'retour',f:{mur:1}},
      {t:`Rester encore un peu pour mesurer la fente.`,va:'chute'}]},
    chute:{mort:true,texte:[`Le charpentier avait raison. La tour ne tombe pas : elle s'assoit, d'un coup, dans la boue. Vous êtes encore en haut quand elle le fait.`]},
    retour:{texte:[`Vous savez maintenant deux choses : la tour peut tomber, et le mur est ouvert du côté de la rivière. Le charpentier attend en bas.`],
     choix:[
      {t:`Aller voir les ouvriers de la fosse.`,va:'fosse'},
      {t:`Aller au palais prévenir le prince.`,va:'palais'}]},
    fosse:{texte:[
      `Les ouvriers creusent, le dos courbé. Leur chef vous regarde de travers. « On creuse ou on ne mange pas. Le prince paie à l'écorce. »`,
      `Leurs enfants jouent dans les maisons du bas, juste sous la tour.`],
     choix:[
      {t:`Leur dire de remettre les écorces dans la fosse.`,va:'greve'},
      {t:`Payer de votre poche leur journée pour qu'ils arrêtent.`,va:'f_payer',si:st=>F(st).or>=3},
      {t:`Creuser avec eux, pour trouver vous-même l'écorce de Radim.`,va:'creuser'}]},
    f_payer:{fin:'+',texte:[`Ils posent les pelles. Pour aujourd'hui, et pour demain peut-être. Votre bourse est vide. Le soir, la tour ne bouge pas, et un enfant vous donne une pomme gelée.`],f:{or:0}},
    greve:{texte:[`« Et qui nous paiera ? » crie leur chef. « Vous ? » Les ouvriers vous entourent, la pelle à la main.`],
     choix:[
      {t:`Leur décrire la fente de la tour et le mur qui glisse.`,va:'f_greve',si:st=>F(st).mur},
      {t:`Insister : c'est pour leurs enfants.`,va:'pelle'},
      {t:`Reculer et partir.`,va:'f_reculer'}]},
    f_greve:{fin:'+',texte:[`Ils se taisent. Ils ont vu la tour pencher, eux aussi, mais personne ne leur avait parlé de la fente. Le soir, ils remettent les écorces dans la fosse. Le lendemain, un garde cloue une amende sur votre porte, au nom du prince. Ce qui est écrit est dû. Vous payez.`],f:{amende:1}},
    pelle:{texte:[`Une pelle se lève au-dessus de votre tête. Mia montre les dents.`],
     choix:[
      {t:`Vous battre.`,va:'coup'},
      {t:`Lever les mains et reculer.`,va:'f_reculer'}]},
    coup:{mort:true,texte:[`Vous êtes seul, ils sont douze, et ils ont faim. Le coup vient de derrière. On vous retrouve le soir au fond de la fosse, et on gratte même la boue sur votre visage.`]},
    f_reculer:{fin:'-',texte:[`Vous repartez sous les rires. Derrière vous, les pelles reprennent. Vous vous dites que ce n'est pas votre ville. C'est vrai. Les enfants des maisons du bas, eux, n'en ont pas d'autre.`]},
    creuser:{texte:[
      `Vous creusez à côté d'eux jusqu'au soir. Mia gratte un coin de boue et sort une écorce : le nom de Radim, encore.`,
      `Le chef des ouvriers tend la main. « Ça vaut une pièce chez le prince. Mes petits n'ont pas mangé depuis hier. »`],
     choix:[
      {t:`La lui donner. Ses enfants ont faim.`,va:'f_donner'},
      {t:`La garder, et la renfoncer dans la boue, plus bas, là où personne ne creusera.`,va:'f_renfoncer'}]},
    f_donner:{fin:'-',texte:[`Il court au palais. Ce soir, ses enfants mangent. Demain, une femme grattera ce nom jusqu'au blanc, et la butte s'enfoncera d'un doigt.`]},
    f_renfoncer:{fin:'+',texte:[`Il vous regarde faire sans comprendre. Ce soir, ses enfants ne mangent pas. Mais l'écorce est retournée tenir la butte, et le nom de Radim aussi.`]},
    palais:{img:'prince',texte:[
      `Le prince Zoran vous reçoit debout. Il est vieux, maigre, avec des yeux qui ne se posent nulle part. Il écoute. Puis il dit : « C'est le gel. »`,
      `Il vous offre un manteau de martre et une charge : surveiller pour lui les travaux de la fosse.`],
     choix:[
      {t:`Accepter. De l'intérieur, vous pourrez ralentir la fosse.`,va:'f_charge'},
      {t:`Refuser, et lui dire que la tour va tomber sur son peuple.`,va:'refus'},
      {t:`Lui dire que vous savez pourquoi il fait creuser.`,va:'savoir',si:st=>F(st).ecorce==='vous'||F(st).radim||F(st).passeur}]},
    f_charge:{fin:'-',texte:[`Vous voilà au service du prince. Chaque soir, vous signez de votre nom le compte des écorces raclées. Vous ralentissez un peu la fosse, c'est vrai. Mais c'est votre nom, maintenant, qui est au bas des comptes.`],f:{charge:1}},
    savoir:{mort:true,texte:[`Pour la première fois, les yeux du prince se posent : sur vous. Il vous remercie, très poliment. Le soir même, vous tombez dans la fosse. Personne n'a rien vu. Ici, tout le monde a appris à regarder ailleurs.`]},
    refus:{texte:[
      `« Mon peuple ? » Le prince rit doucement. « Mon peuple dort tranquille. C'est ce que je lui donne. » Il vous congédie.`,
      `En sortant, vous croisez le charpentier. Il a tout entendu.`],
     choix:[
      {t:`Étayer la tour avec lui cette nuit, sans rien dire à personne.`,va:'f_etayer'},
      {t:`Faire le tour des maisons du bas pour que les familles s'en aillent.`,va:'f_maisons'}]},
    f_etayer:{fin:'-',texte:[`Vous posez des poutres jusqu'à l'aube. La tour tiendra, pour un temps. Personne ne saura jamais qu'elle a failli tomber. C'est exactement ce que voulait le prince.`]},
    f_maisons:{fin:'+',texte:[`On vous claque des portes au nez. On vous traite de fou. Mais trois familles vous croient et déménagent. Le prince fait clouer sur la place une écorce qui vous accuse de semer la peur.`],f:{amende:1}}
  }},

  /* ======================= INTERLUDE : LA SORCIÈRE DES RUINES (14 déc. 2026, 18+) =======================
     D'après « La Sorcière de Saint-Honoré », un livre-jeu écrit pour l'utilisateur, qu'il a demandé de reprendre « tous les détails, 18+ »,
     puis, sur la carte de choix, « Dans le jeu public, version déguisée » : même ton, même fil (le cœur plutôt que l'orgueil), Alfred le
     familier banni, les sorts à trois lettres, la source chaude ; transposé à Saint-David-de-Falardeau, sans lieu réel, sans date, sans proche nommé,
     et la scène intime se referme sur la vapeur. Pas d'effet sur le niveau ; lancer ALF met fin à l'aventure. */
  {interlude:true,titre:'La Sorcière des ruines',img:'img/zones/portraits/CIT-audrey.webp',legende:'Audrey',debut:'message',scenes:{
    message:{texte:[
      `La nuit tombe sur Saint-David-de-Falardeau. La neige crisse sous vos bottes. Sous votre porte, quelqu'un a glissé une petite écorce. Trois mots, d'une écriture que vous connaissez : « Tu me manques. »`,
      st=>F(st).audrey<0?`Audrey. Vous ne pensiez pas qu'elle vous écrirait, après la tente.`:`Audrey. La prospectrice des ruines, celle qu'on appelle en bas la Sorcière, parce que son rire fait fondre la neige et que sa colère fait trembler les sapins.`,
      `Après des jours de silence, de fierté mal placée et de phrases ravalées, la Sorcière a écrit. Votre cœur cogne.`,
      `Vous connaissez trois sorts, de ceux qui tiennent en trois lettres : ZAP, un éclair de désir ; FEU, une chaleur soudaine, joues rouges garanties ; et ALF, qui fait venir Alfred, votre vieux familier, un prêtre des machines un peu corrompu. Celui-là, Audrey l'a banni. « Même si tu me le demandes. »`],
     choix:[
      {t:`Répondre tout de suite, avec le cœur plutôt qu'avec la tête.`,va:'repondre'},
      {t:`Attendre, fier comme un roi en exil, pour ne pas paraître trop pressé.`,va:'silence'},
      {t:`Lancer ALF : Alfred vous dictera la réponse parfaite.`,va:'alfred'}]},
    alfred:{img:'mia',texte:[
      `Alfred surgit dans un nuage de vapeur et d'ironie. « Maître, je suis banni. Elle l'a dit. Même à ta demande. Surtout à ta demande. »`,
      `Il disparaît en ricanant, et vous laisse seul avec votre écorce et votre honte. Mia vous regarde, la tête penchée.`],
     choix:[
      {t:`Répondre vous-même, avec le cœur.`,va:'repondre'},
      {t:`Attendre, par fierté.`,va:'silence'}]},
    silence:{texte:[
      `Les jours de silence s'étirent comme des ombres de novembre. Vous relisez ses trois mots. Vous gravez des réponses que vous jetez au feu. Le spleen est un pays, et vous y avez une maison.`,
      `Un soir, une deuxième écorce sous la porte. Pas de mots, cette fois. Juste un cœur, gravé maladroitement.`],
     choix:[
      {t:`Courir jusqu'aux ruines, tout de suite.`,va:'arrivee'},
      {t:`Graver : « J'étais là. Je suis toujours là. »`,va:'repondre'},
      {t:`Laisser passer, encore.`,va:'f_orgueil'}]},
    repondre:{texte:[
      `Vous répondez. Pas de grand discours, juste la vérité, nue comme elle l'aime : « Toi aussi, tu me manques. »`,
      `Mia prend l'écorce dans sa gueule et file vers les ruines, comme si elle avait toujours fait ça. Elle revient à l'aube avec une autre écorce : « Vas-tu venir me chercher ? »`],
     choix:[
      {t:`« Quand ? »`,va:'route'},
      {t:`« J'arrive. » Sans demander où, comme un héros.`,va:'arrivee'},
      {t:`« Un vin d'épices et la source chaude ? »`,va:'source'}]},
    route:{texte:[
      `« Ce soir. » Vous êtes déjà dans vos bottes. Le chemin défile, la neige tourbillonne autour de votre lanterne, et votre cœur fait ce bruit ridicule et magnifique des cœurs qui espèrent.`,
      `À mi-chemin, sur le ruisseau gelé, votre botte crève la glace. L'eau glacée vous monte au mollet. Évidemment.`],
     choix:[
      {t:`Vous arrêter, faire un feu et sécher votre botte, en héros responsable.`,va:'retard'},
      {t:`Continuer, la botte pleine d'eau gelée, en priant tous les dieux du chaos.`,va:'arrivee',f:{engelure:1}}]},
    retard:{texte:[
      `Vous soufflez sur les braises, les doigts gelés, en pensant à elle. C'est ça, l'amour pour de vrai : pas de dragon, juste une botte trempée en pleine nuit et quelqu'un qui attend.`,
      `Vous arrivez enfin. Elle vous attend devant sa tente, bras croisés, mais les yeux doux. « T'es en retard. » « Je sais. Je suis plein de regrets. » Elle rit malgré elle.`],
     choix:[{t:`La suivre jusqu'à la source chaude.`,va:'source'}]},
    arrivee:{texte:[
      st=>F(st).engelure?`Vous arrivez en boitant, la botte raide de glace. Elle lève les yeux au ciel, puis elle vous fait asseoir près du feu et vous frotte le pied sans un mot.`:`Vous arrivez à temps, le cœur en tambour.`,
      `Elle sent le froid et la résine de pin. Elle pose la main sur votre bras comme si c'était la chose la plus naturelle du monde. « On va où ? »`],
     choix:[
      {t:`« À la source chaude. »`,va:'source'},
      {t:`« Nulle part. Marcher. »`,va:'marcher'}]},
    marcher:{texte:[
      `Vous marchez sans but entre les sapins, sa main dans la vôtre. Les pierres de la vieille cathédrale, la cloche enfoncée dans la montagne, les lumières de la ville en bas.`,
      `« Tu me manques quand t'es là aussi, des fois », dit-elle doucement. Vous serrez sa main plus fort. C'est votre réponse, et elle la comprend.`],
     choix:[{t:`Vous asseoir avec elle près du feu.`,va:'verite'}]},
    source:{texte:[
      `La source chaude fume dans la nuit froide, au milieu des pierres de la vieille cathédrale. Audrey sort de la vapeur, les cheveux mouillés collés aux épaules, avec ce sourire en coin qui a fait tomber des royaumes plus solides que le vôtre.`,
      `L'eau est chaude, la nuit est claire, et vos regrets fondent comme neige au soleil de juillet. « Tu m'as manqué », dit-elle simplement.`],
     choix:[
      {t:`La prendre dans vos bras, sans un mot.`,va:'vapeur'},
      {t:`Tenter une phrase poétique, Baudelaire à l'appui.`,va:'poeme'},
      {t:`Lancer FEU pour réchauffer l'ambiance.`,va:'feu'},
      {t:`Lancer ZAP.`,va:'zap'},
      {t:`Lancer ALF, pour qu'Alfred voie enfin ça.`,va:'f_alf'}]},
    poeme:{texte:[`Votre phrase poétique tombe à plat, magnifiquement. Elle vous regarde, incrédule, puis elle éclate de rire, et ce rire-là vaut tous les poèmes. « T'es tellement cave quand t'essaies d'être profond. » Elle vous attire contre elle.`],
     choix:[{t:`…`,va:'vapeur'}]},
    feu:{texte:[`L'air autour de la source devient tiède comme un soir de juillet. La vapeur danse. Audrey éclate de rire : « T'es cave. » Mais elle se rapproche, l'eau clapote contre sa peau, et le rire devient autre chose.`],
     choix:[{t:`…`,va:'vapeur'}]},
    zap:{texte:[`L'éclair part un peu trop fort. Il fait sauter la lanterne, roussit un sapin et allume, très loin, la vieille cloche de la montagne, qui sonne un coup. Audrey vous regarde, les sourcils levés. « Un peu d'enthousiasme, hein ? » Puis elle rit à en pleurer.`],
     choix:[{t:`Rire avec elle.`,va:'vapeur'}]},
    vapeur:{texte:[
      `L'eau chaude, la nuit froide, sa peau contre la vôtre, son souffle dans votre cou. Plus de regrets, plus de silences, plus de familier banni : juste deux adultes qui se retrouvent, comme on rentre chez soi.`,
      `Ce qui se passe ensuite ne regarde ni les dieux du chaos, ni Alfred, ni personne. Le grimoire se referme pudiquement sur la vapeur de la source.`],
     choix:[{t:`Plus tard, près du feu…`,va:'verite'}]},
    verite:{texte:[
      `Elle vous regarde longuement, de ce regard qui lit en vous comme dans un grimoire ouvert. « Tu pètes des coches, tu me repousses, pis après tu reviens avec tes cœurs. Je sais plus. »`,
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
      `Elle se lève et s'en va dans le noir des ruines. Mia vous regarde, puis elle la suit.`],
     choix:[
      {t:`Attendre une heure, puis lui faire porter par Mia une écorce avec juste un cœur.`,va:'coeur'},
      {t:`Rentrer à Saint-David-de-Falardeau. C'est elle qui est partie.`,va:'f_orgueil'}]},
    coeur:{texte:[`Mia revient au bout d'un long moment, la queue basse. Puis une lanterne s'allume entre les pierres. Audrey revient, les yeux rouges. Elle s'assoit à côté de vous, sans rien dire.`],
     choix:[
      {t:`« Reste. »`,va:'reste'},
      {t:`Vous excuser longuement, avec de belles phrases.`,va:'f_orgueil'}]},
    reste:{texte:[
      `« Reste. » Un mot. Pas d'excuses fleuries, pas de plaidoyer. Juste la vérité, dite comme un homme qui a compris.`,
      `Ses yeux s'embuent un peu. Elle détesterait que vous le disiez. Elle reste. Et la conversation devient ce qu'elle devient toujours avec elle : honnête jusqu'à faire mal, tendre jusqu'à faire fondre. Deux adultes cabossés qui se choisissent quand même, un soir à la fois.`],
     choix:[{t:`Dormir enfin.`,va:'f_aube'}]},
    f_aube:{fin:'suite',img:'couple',texte:[
      `L'aube se lève sur les ruines, pâle et rose. Elle dort contre vous, un bras en travers de votre poitrine, comme pour vous empêcher de fuir. Ou de vous enfuir de vous-même. Mia ronfle à vos pieds.`,
      `Il y aura d'autres disputes, d'autres silences, d'autres bottes trempées en pleine nuit. Mais ce matin, vous avez choisi le cœur plutôt que l'orgueil, et c'est le seul sort qui compte vraiment. Vous redescendez vers Saint-David-de-Falardeau : l'hiver arrive, et la ville a besoin de vous. Dans la tente, le vieux tableau du couple impérial vous regarde partir.`],f:{audrey:3}},
    f_orgueil:{fin:'suite',texte:[`Le silex et la braise. Vous avez choisi l'orgueil jusqu'au bout. La Sorcière s'éloigne dans la brume des ruines, et il ne vous reste que vos regrets et un familier qui murmure, de très loin : « Je te l'avais dit, maître. » Vous redescendez seul vers Saint-David-de-Falardeau. Mia se retourne trois fois sur le chemin.`],f:{audrey:-2}},
    f_alf:{mort:true,titreMort:'Le familier bâillonné',texte:[`Vous lancez ALF. Alfred apparaît dans sa vapeur, Audrey le voit, et ses yeux lancent des éclairs plus vrais que n'importe quel ZAP. « Je t'avais dit : jamais. Même à sa demande. » Les pierres se referment, la source gèle d'un coup, et vous vous réveillez seul dans la neige, sans rien. Le sort du bannissement était réel, maître.`]}
  }},

  /* ======================= 4. LES FEUX SUR LA GLACE ======================= */
  {titre:'Les feux sur la glace',img:'img/zones/CIT009.webp',debut:'debut',scenes:{
    debut:{texte:[
      `L'hiver serre la rivière. Une nuit, des feux s'allument sur la glace, au nord : des pillards. Les gens des hameaux accourent avec leurs bêtes et se serrent derrière la palissade. Ils croient le mur solide.`,
      st=>F(st).mur?`Vous savez que non : un pan a glissé, côté rivière. Vous l'avez vu du haut de la tour.`:`Le charpentier vous retrouve, affolé : un pan du mur a glissé, côté rivière. Les troncs ne se touchent plus.`,
      `Il y a longtemps, la charpentière Vesna avait avoué la nuit d'un siège que son mur était faible. Les gardes s'étaient serrés derrière, et la ville avait tenu.`,
      `Le capitaine des gardes vient vous voir. « Vous êtes allé partout. Qu'avez-vous vu ? »`],
     choix:[
      {t:`Tout dire, au capitaine et aux hameaux.`,va:'aveu'},
      {t:`Le dire au capitaine seulement, en secret.`,va:'secret'},
      {t:`Ne rien dire : la panique tuerait plus que les pillards.`,va:'silence'},
      {t:`Sortir sur la glace pour parler aux pillards et gagner du temps.`,va:'glace'}]},
    glace:{texte:[`La glace craque sous vos bottes. Les feux sont loin. Mia s'arrête, les oreilles en arrière, et refuse d'avancer.`],
     choix:[
      {t:`Continuer seul.`,va:'pillards'},
      {t:`Écouter Mia et rentrer.`,va:'retour'}]},
    pillards:{mort:true,texte:[`Les pillards ne parlent pas. Au matin, Mia revient seule à la porte de la ville.`]},
    retour:{texte:[`Vous rentrez, transi. Le capitaine attend toujours votre réponse.`],
     choix:[
      {t:`Tout dire, au capitaine et aux hameaux.`,va:'aveu'},
      {t:`Le dire au capitaine seulement, en secret.`,va:'secret'},
      {t:`Ne rien dire.`,va:'silence'}]},
    aveu:{texte:[
      `Il y a des cris. Une mère prend ses enfants et veut partir dans la forêt, en pleine nuit, par un froid à fendre les arbres.`,
      `« Plutôt la forêt qu'un mur qui ment ! »`],
     choix:[
      {t:`La laisser partir. C'est son choix.`,va:'f_partir'},
      {t:`La retenir de force.`,va:'f_retenir'}]},
    f_partir:{fin:'+',texte:[`Les gardes se serrent derrière le trou, comme au temps de Vesna. Quand les pillards attaquent là, ils sont repoussés. Au matin, toute la ville sait que le prince a menti. On ne revoit jamais la mère et ses enfants.`]},
    f_retenir:{fin:'+',texte:[`Elle vous crache au visage et se débat jusqu'à l'aube. Les gardes se serrent derrière le trou, et la ville tient. Au matin, elle est vivante, ses enfants aussi. Elle ne vous le pardonnera pas. La ville, elle, sait maintenant que le prince a menti.`]},
    secret:{texte:[`Le capitaine pâlit. « Si je déplace mes hommes, tout le monde comprendra. Et le prince me fera pendre pour avoir semé la peur. »`],
     choix:[
      {t:`Lui proposer de garder le trou vous-même, avec quelques volontaires.`,va:'trou'},
      {t:`Le laisser décider.`,va:'f_laisser'}]},
    f_laisser:{fin:'-',texte:[`Il ne déplace personne. Vers l'aube, les pillards trouvent le trou, comme s'ils le savaient. On les repousse, mais trop tard pour trois gardes. Les hameaux ne sauront jamais pourquoi. Ils remercient le prince.`]},
    silence:{texte:[`Vous vous taisez. Le capitaine répartit ses gardes tout le long du mur, également. Les hameaux chantent pour se donner du courage.`],
     choix:[
      {t:`Aller vous poster près du trou, avec ceux qui voudront vous suivre.`,va:'trou'},
      {t:`Rester à l'auberge.`,va:'f_auberge'}]},
    f_auberge:{fin:'-',texte:[`Vous entendez les cris vers l'aube, de loin. Trois gardes meurent au trou. Au matin, le prince parle d'un miracle. Les hameaux l'acclament. Vous buvez votre vin sans le goûter.`]},
    trou:{texte:[
      `Vous êtes cinq dans le froid, derrière les troncs disjoints. Mia gronde vers le noir.`,
      `Les pillards arrivent. Ils sont beaucoup plus nombreux que vous.`],
     choix:[
      {t:`Tenir à cinq, sans appeler personne.`,va:'tenir'},
      {t:`Crier l'alarme, tant pis si toute la ville apprend le trou.`,va:'f_alarme'},
      {t:`Mettre le feu aux poutres de la tour pour dresser un mur de flammes.`,va:'f_feu'}]},
    tenir:{mort:true,texte:[`Vous tenez longtemps. Pas assez. Les pillards passent par le trou, et la ville se réveille trop tard. On vous retrouve au matin, la main encore serrée sur un tronc.`]},
    f_alarme:{fin:'+',texte:[`La cloche sonne. Toute la ville court vers le trou, et toute la ville le voit. Les pillards sont repoussés. Au matin, plus personne ne croit que c'est le gel qui fait pencher la tour.`]},
    f_feu:{fin:'-',texte:[`Les flammes montent haut. Les pillards reculent devant le feu. La tour brûle jusqu'au matin. Le prince dit que ce sont les pillards qui l'ont incendiée. Tout le monde le croit, et personne ne parle plus du trou.`],f:{tourBrulee:1}}
  }},

  /* ======================= 5. LA CRUE ======================= */
  {titre:'La crue',img:'img/zones/CIT012.webp',debut:'debut',scenes:{
    debut:{texte:[
      `Le printemps arrive, et la crue avec lui. La rivière ronge le pied de la butte. De vieilles écorces flottent dans les rues, par centaines.`,
      `Chacun y lit les fautes de ses grands-parents : un pré volé, une dette jamais payée. On se bat de maison à maison.`,
      `Il y a cent cinquante ans, le juge Lubim avait lu tout haut la faute de sa propre famille, et rendu le pré volé. Aujourd'hui, il n'y a plus de juge. On vient vous chercher, vous : vous n'avez pas d'ancêtres ici.`],
     choix:[
      {t:`Vous asseoir sur le vieux banc de Lubim, et juger.`,va:'juge'},
      {t:`Faire ramasser toutes les écorces de la crue pour qu'on les racle.`,va:'racler'},
      {t:`Chercher dans l'eau les écorces qui parlent du prince.`,va:'eau'}]},
    juge:{texte:[
      `La première affaire arrive. Un forgeron tient une écorce : le grand-père du boulanger a volé le champ de son grand-père.`,
      `Ce champ nourrit aujourd'hui les six enfants du boulanger.`],
     choix:[
      {t:`Rendre le champ au forgeron. Ce qui est écrit est dû.`,va:'juge2',f:{juge:'dur'}},
      {t:`Partager le champ en deux.`,va:'juge2',f:{juge:'partage'}},
      {t:`Dire que les petits-enfants ne paient pas pour les grands-parents.`,va:'f_effacer'}]},
    f_effacer:{fin:'-',texte:[`On vous applaudit. Le soir même, les gens se mettent à racler eux-mêmes leurs vieilles écorces, pour ne plus rien devoir. La paix revient vite. La butte, elle, s'enfonce d'une main.`]},
    juge2:{texte:[
      st=>F(st).juge==='dur'?`Le boulanger part en pleurant, ses enfants derrière lui. Le forgeron, lui, n'ose pas vous remercier.`:`Personne n'est content. C'est peut-être bon signe.`,
      `La deuxième affaire est pour vous. On vous apporte une écorce sortie de l'eau. C'est l'écriture d'Ilarion, le chef des scribes. Elle dit qu'il a reçu de l'argent du prince, il y a trente ans, « pour un matin au gué ».`],
     choix:[
      {t:`La lire tout haut, sur la place.`,va:'f_lire'},
      {t:`La garder pour plus tard, quand elle pourra servir.`,va:'f_garder',f:{preuve:1}},
      {t:`La porter à Ilarion et lui demander de s'expliquer.`,va:'ilarion'}]},
    f_lire:{fin:'+',texte:[`La place se tait. Tout le monde sait ce qui s'est passé au gué, il y a trente ans. Personne ne l'avait jamais entendu dire. Ilarion ne sort plus de chez lui.`],f:{ilarionAccuse:1}},
    f_garder:{fin:'-',texte:[`Vous rangez l'écorce dans votre manteau. Une vérité qu'on garde pour plus tard, c'est une arme. Vous venez de faire, en petit, ce que fait le prince en grand.`]},
    ilarion:{img:'ilarion',texte:[
      `Ilarion lit l'écorce. Ses belles mains tremblent. « Je n'ai pas poussé Radim. J'ai regardé ailleurs, c'est tout. Trente ans que je regarde ailleurs. »`,
      `Il vous propose un marché : il dira tout, le jour venu, si vous le protégez du prince. Et il vous sert une coupe de vin.`],
     choix:[
      {t:`Accepter le marché, et boire avec lui.`,va:'poison'},
      {t:`Accepter le marché, mais ne pas boire.`,va:'f_marche',f:{marche:1}},
      {t:`Refuser : il répondra de ce qu'il a fait, devant tous.`,va:'f_refus_ilarion',f:{ilarionAccuse:1}}]},
    poison:{mort:true,texte:[`Le vin est bon. Un peu amer, à la fin. Ilarion vous regarde vous endormir, et il gratte l'écorce lui-même, avec beaucoup de soin.`]},
    f_marche:{fin:'-',texte:[`Il repose sa coupe sans y avoir touché, lui non plus. Vous voilà alliés, comme deux loups qui se méfient. Le secret reste entre vous deux, pour l'instant.`]},
    f_refus_ilarion:{fin:'+',texte:[`Vous reprenez l'écorce et vous la lisez sur la place, devant le banc de Lubim. Ilarion n'essaie même pas de fuir. Il s'assoit dans la boue, et pour la première fois depuis trente ans, il ne regarde pas ailleurs.`]},
    racler:{texte:[
      `On vous embrasse dans la rue : enfin la paix. On racle pendant un mois.`,
      `Un matin, une petite fille vous apporte une écorce qu'on allait gratter. C'est la seule trace de son père, mort l'hiver dernier : la promesse qu'il avait faite de revenir.`],
     choix:[
      {t:`La racler comme les autres. Une seule exception, et tout recommence.`,va:'f_tout_racler'},
      {t:`La lui rendre en cachette.`,va:'f_cachette'},
      {t:`Arrêter les raclages sur la place : vous vous êtes trompé.`,va:'f_trompe'}]},
    f_tout_racler:{fin:'-',texte:[`Le couteau passe. La petite fille ne pleure pas. Elle vous regarde, simplement. Les querelles se sont éteintes dans toute la ville. Ceux qui avaient été volés le resteront.`]},
    f_cachette:{fin:'-',texte:[`Elle serre l'écorce contre elle et s'en va en courant. Vous continuez à faire racler les autres. Pour celle-là, vous avez fait une exception. Pour les autres pères, non.`]},
    f_trompe:{fin:'+',texte:[`Il faut du courage pour dire qu'on s'est trompé, devant une foule qui vous acclamait la veille. On vous siffle. Les querelles reprennent. Mais les écorces qui restent retournent dans la butte, et la petite fille garde la promesse de son père.`]},
    eau:{texte:[
      `L'eau vous monte à la taille. Le courant est fort. Mia nage à côté de vous.`,
      `Là-bas, une écorce marquée du dessin du prince tourne dans un remous, au pied de la butte qui s'effondre par morceaux.`],
     choix:[
      {t:`Aller la chercher dans le remous.`,va:'butte'},
      {t:`Envoyer Mia la chercher.`,va:'chienne'},
      {t:`Renoncer, et aider les gens coincés dans les maisons du bas.`,va:'f_aider'}]},
    butte:{mort:true,texte:[`Un pan de la butte se détache au moment où vous saisissez l'écorce. La boue vous prend, avec des centaines d'écorces. Vous voilà mêlé à la mémoire de la ville, pour toujours.`]},
    f_aider:{fin:'-',texte:[`Vous sortez de l'eau un vieillard, puis deux enfants, puis une chèvre. L'écorce du prince part avec le courant. Vous avez choisi les vivants plutôt que les noms. Personne ne peut vous le reprocher. Personne ne saura non plus ce que disait l'écorce.`]},
    chienne:{img:'mia',texte:[`Elle nage, attrape l'écorce, revient vers vous. Le remous la tire en arrière. Elle lâche à moitié l'écorce pour garder la tête hors de l'eau.`],
     choix:[
      {t:`Plonger pour la sauver, elle.`,va:'f_sauver'},
      {t:`Lui crier de rapporter l'écorce.`,va:'f_rapporter'}]},
    f_sauver:{fin:'-',texte:[`Vous la sortez de l'eau, toute tremblante, et elle vous lèche le menton. L'écorce est partie avec la crue. Vous ne le regretterez pas, ce soir. Plus tard, peut-être.`]},
    f_rapporter:{fin:'+',texte:[`Elle obéit. Elle revient à bout de forces, l'écorce dans la gueule. C'est l'ordre du prince à son garde, gravé la veille de la noyade de Radim. Mia boitera toujours un peu, maintenant. Elle ne vous en veut pas. Vous, si.`],f:{ecorce:'vous',chienneBlessee:1,preuve:1}}
  }},

  /* ======================= 6. CE QUE DIT L'ÉCORCE ======================= */
  {titre:`Ce que dit l'écorce`,img:'img/zones/portraits/CIT-le-kniaz-vsevolod.webp',legende:'Le prince Zoran',debut:'debut',scenes:{
    debut:{texte:[
      st=>{const e=F(st).ecorce;
        if(e==='vous')return `Un soir, vous sortez l'écorce de sa cachette, et vous la dépliez enfin, pli après pli.`;
        if(e==='daria')return `Daria arrive en courant, très pâle. « Le prince me fait chercher. Ils vont fouiller chez moi. Il faut l'ouvrir maintenant. » Vous la dépliez ensemble, pli après pli.`;
        if(e==='ilarion')return `Une nuit, Ilarion frappe chez vous, et ce n'est plus le même homme. « Le prince est vieux. Quand il mourra, on cherchera un coupable. » Il sort de sa manche l'écorce pliée. Il ne l'a jamais grattée : c'était sa garantie. Vous la dépliez, pli après pli.`;
        if(e==='prince')return `Daria vient vous trouver, la nuit. « Au palais, j'ai vu le prince déplier l'écorce et la regarder pendant une heure. Puis il l'a jetée au feu. Mais avant, il l'a lue tout haut, comme pour lui-même. » Elle vous répète les mots.`;
        return `Il ne reste rien de l'écorce brûlée. Mais une nuit, Ilarion vient vous trouver, à bout de nerfs, et il vous dit lui-même ce qu'elle contenait.`},
      `C'est la marque du prince Zoran. Quelques mots, gravés la veille du jour où son frère Radim a disparu dans le gué : « Demain matin, je passe le gué avec mon frère. Quoi qu'il arrive, regarde ailleurs. »`,
      `L'ordre était pour le garde du gué. Ce garde, il y a trente ans, c'était Ilarion. Radim n'est pas tombé. Son frère avait tout préparé.`,
      `Le lendemain, le prince vous fait appeler au palais.`],
     choix:[
      {t:`Aller au palais.`,va:'palais'},
      {t:`Aller d'abord trouver Daria.`,va:'daria',si:st=>F(st).daria},
      {t:`Aller d'abord trouver Ilarion.`,va:'ilarion',si:st=>!F(st).ilarionAccuse}]},
    daria:{img:'daria',texte:[
      `Daria vous écoute, les poings serrés. « Mon père travaillait au gué, lui aussi. Il a disparu le même été. Personne n'a jamais su pourquoi. »`,
      `Elle veut tout dire sur la place, tout de suite. « Si le prince me fait tuer, au moins on saura pourquoi. »`],
     choix:[
      {t:`Aller avec elle au vieux poteau du gué, et tout dire.`,va:'place',f:{avecDaria:1}},
      {t:`La convaincre d'attendre : il faut des alliés.`,va:'palais'}]},
    ilarion:{img:'ilarion',texte:[
      `Ilarion est seul, au milieu de ses écorces grattées. « Je n'ai pas poussé Radim. J'ai seulement regardé ailleurs. »`,
      `Il vous propose un marché : il témoignera contre le prince, si vous lui promettez la vie sauve.`],
     choix:[
      {t:`Promettre.`,va:'place',f:{temoin:1,promesse:1}},
      {t:`Refuser : il répondra de ce qu'il a fait, comme le prince.`,va:'place'},
      {t:`Le traîner vous-même devant les gardes du prince.`,va:'gardes'}]},
    gardes:{mort:true,texte:[`Les gardes du prince sont les gardes du prince. Ils vous écoutent poliment, puis ils vous enferment avec Ilarion. Au matin, il ne reste qu'un seul prisonnier. Ce n'est pas vous.`]},
    palais:{img:'prince',texte:[
      `Le prince est seul, devant un feu. « Je n'ai pas d'enfant », dit-il. « Rendez-moi ce que vous savez, gardez le silence, et vous serez prince après moi. »`,
      `« Pensez à tout le bien que vous pourriez faire, avec une ville entière. »`],
     choix:[
      {t:`Accepter.`,va:'f_accepter'},
      {t:`Lui demander pourquoi il a fait ça.`,va:'pourquoi'},
      {t:`Le menacer : vous direz tout s'il ne vous donne pas tout, tout de suite.`,va:'menace'},
      {t:`Refuser, et sortir.`,va:'place'}]},
    menace:{mort:true,texte:[`Un homme qui a fait noyer son frère n'a pas peur d'un étranger. Il sourit, il sonne. Vous ne ressortez pas du palais.`]},
    f_accepter:{fin:'-',texte:[`On gratte l'écorce devant vous, ou ce qu'il en reste. Le nom de Radim devient blanc. Le prince vous serre la main. Dehors, la ville est calme. Daria a quitté Saint-David-de-Falardeau, sans vous dire adieu.`],f:{heritier:1,daria:0}},
    pourquoi:{texte:[
      `Le prince parle longtemps, pour la première fois depuis trente ans. Radim était cruel, dit-il. Il voulait vendre les hameaux aux pillards contre de l'or.`,
      `« J'ai tué un frère pour sauver une ville. Et vous, qu'auriez-vous fait ? » Vous ne savez pas s'il ment. Peut-être ne le sait-il plus lui-même.`],
     choix:[
      {t:`Le croire, et garder son secret.`,va:'f_croire'},
      {t:`Lui dire que, vrai ou faux, c'est à la ville de juger.`,va:'place'}]},
    f_croire:{fin:'-',texte:[`Vous sortez du palais avec un secret de plus. Si le prince a dit vrai, vous avez sauvé la paix. S'il a menti, vous l'aidez à mentir. Vous ne saurez jamais lequel des deux.`]},
    place:{texte:[
      st=>F(st).avecDaria?`Daria est à côté de vous, devant le vieux poteau du gué. Elle tient votre manche.`:`Vous allez seul au vieux poteau du gué, là où la ville cloue ses dettes depuis trois cents ans.`,
      st=>(F(st).ecorce==='brulee'||F(st).ecorce==='prince')?(F(st).temoin?`Vous n'avez plus l'écorce. Mais Ilarion est là, et il parle.`:`Vous n'avez plus l'écorce. Seulement votre parole d'étranger.`):`Vous lisez à voix haute.`,
      `La place se tait. Puis quelqu'un dit le nom de Radim. Puis un autre.`],
     choix:[
      {t:`Demander que le prince soit jugé sous les bouleaux.`,va:'f_juger'},
      {t:`Demander qu'on lui pardonne : il est vieux, il a tenu la ville trente ans.`,va:'f_pardon'},
      {t:`Annoncer que, puisque le prince a menti, vous prenez sa place.`,va:'foule'}]},
    foule:{mort:true,texte:[`La foule se tourne vers vous. Elle vient d'apprendre ce que valent ceux qui prennent le pouvoir. On vous mène au gué, et on vous regarde y entrer. Personne ne regarde ailleurs, cette fois.`]},
    f_juger:{fin:'+',texte:[`Le prince s'enferme dans son palais, puis il sort de lui-même, très vieux, très petit. On l'assoit sur le banc de Lubim. Vous n'aurez pas de couronne. Vous avez un nom, ici.`],f:{proces:1}},
    f_pardon:{fin:'-',texte:[`La vérité est dite. Puis la ville choisit de la laisser passer, comme on laisse passer une crue. Le prince finira ses jours dans son palais. Certains trouvent que c'est sage. D'autres crachent par terre en passant devant ses fenêtres.`]}
  }},

  /* ======================= 7. LE DERNIER CHOIX ======================= */
  {titre:'Le dernier choix',img:'img/zones/CIT024.webp',debut:'debut',scenes:{
    debut:{texte:[
      st=>F(st).proces?`Zoran est jugé sous les bouleaux. Puis la ville se tourne vers vous.`:F(st).heritier?`Zoran meurt au cœur de l'hiver, dans son lit. Vous êtes prince. La ville se tourne vers vous.`:`Zoran meurt au cœur de l'hiver. La ville, sans prince, se tourne vers vous.`,
      `Elle veut savoir quoi faire de ses écorces. De toutes ses écorces : les vieilles et les neuves, celles de la butte et celles des murs.`,
      `Trois voix vous attendent sur la place.`],
     choix:[
      {t:`Écouter le charpentier.`,va:'charpentier'},
      {t:`Écouter Daria.`,va:'daria',si:st=>F(st).daria},
      {t:`Écouter les marchands.`,va:'marchands'},
      {t:`Décider sans écouter personne.`,va:'choix'}]},
    charpentier:{texte:[`« La butte ne tient que si on y laisse les écorces », dit le vieux charpentier. « Les gratter, c'est creuser notre propre tombe. Mais les clouer partout, c'est autre chose. Je ne sais pas ce que ça fera. »`],
     choix:[{t:`Écouter aussi les marchands.`,va:'marchands'},{t:`Décider.`,va:'choix'}]},
    daria:{img:'daria',texte:[`« Il faut tout lire », dit Daria. « Ma mère a gratté des noms toute sa vie sans savoir lesquels. Je veux qu'on les rende, tous. Même ceux qui font mal. »`],
     choix:[{t:`Écouter aussi les marchands.`,va:'marchands'},{t:`Décider.`,va:'choix'}]},
    marchands:{texte:[`« Si chaque vieille dette est réclamée, plus personne ne prêtera rien », disent les marchands. « La ville mourra de faim avant de mourir de honte. Grattez les vieilles, gardez les neuves. »`],
     choix:[{t:`Décider.`,va:'choix'}]},
    choix:{texte:[
      `Mia dort contre vos jambes. Elle se moque bien des écorces.`,
      st=>F(st).serment?`Au premier rang, Ilarion tient une petite écorce. Votre faux serment, gravé de votre main au début de l'hiver. Il sourit.`:F(st).charge?`Au premier rang, quelqu'un brandit les comptes de la fosse. Votre nom est au bas de chacun.`:`C'est votre dernier choix, et le plus lourd.`],
     choix:[
      {t:`Avouer d'abord votre propre mensonge, devant tous.`,va:'aveu',si:st=>F(st).serment||F(st).charge},
      {t:`Tout déplier. Chaque écorce, même la plus vieille, sera lue et cousue aux murs.`,va:'f_deplier'},
      {t:`Tout racler. Les querelles, les dettes, les vieilles hontes : la ville repart à neuf.`,va:'f_racler'},
      {t:`Lire chaque écorce une fois, rendre ce qui peut l'être, puis la remettre dans la butte.`,va:'f_lire'},
      {t:`Écrire sur l'écorce de la porte que la ville vous appartient.`,va:'tyran'}]},
    aveu:{texte:[`Vous racontez tout : ce que vous avez juré de faux, ou signé pour le prince. La place murmure. Ilarion ne sourit plus : on ne fait pas chanter quelqu'un qui a déjà tout dit. Puis on attend votre décision, et on l'écoutera.`],
     choix:[
      {t:`Tout déplier et coudre aux murs.`,va:'f_deplier'},
      {t:`Tout racler.`,va:'f_racler'},
      {t:`Lire chaque écorce une fois, rendre ce qui peut l'être, puis la remettre dans la butte.`,va:'f_lire'}]},
    tyran:{mort:true,texte:[`Ce qui est écrit est dû, et cela vaut aussi pour vous. On vous juge sous les bouleaux. Le prince d'un jour finit dans le gué, comme Radim.`]},
    f_deplier:{fin:'+',texte:[`La ville se couvre d'écorces, comme d'écailles. Plus rien ne se cache. Mais chaque vieille dette est réclamée en même temps.`]},
    f_racler:{fin:'-',texte:[`Les couteaux grattent pendant des semaines. Les familles se pardonnent des choses qu'elles ont déjà oubliées. Mais les noms partent avec le reste.`]},
    f_lire:{fin:'+',texte:[`C'est long. C'est un été entier sur le banc de Lubim. On lit, on pleure, on rend ce qu'on peut. Puis chaque écorce retourne dans la boue, et la butte tient.`]}
  }}
  ],

  /* fins du livre selon le niveau atteint après le septième chapitre (sept pas de ±1 : le niveau est impair) */
  fins:[
    {min:7,titre:`La ville d'écailles`,img:'img/zones/CIT034.webp',
     t:[`Saint-David-de-Falardeau n'oublie plus rien. Radim a retrouvé son nom, gravé en grand sur la porte. La butte tient bon, et la tour s'est redressée.`,
        `Mais toutes les dettes de toutes les familles sont réclamées en même temps. Chacun a découvert un voleur parmi ses ancêtres, et plus personne ne pardonne rien. Les hameaux se disputent la place du prince, et la ville qui voulait être juste entre en guerre avec ses voisins.`,
        `Elle est froide et brillante, comme la glace. On la voit de très loin.`]},
    {min:5,titre:'La ville qui se souvient',img:'img/zones/CIT024.webp',
     t:[`Les écorces restent dans la butte, et la butte tient. On lit beaucoup, on juge beaucoup. Les vieilles fautes se paient, lentement.`,
        `La ville est dure, mais elle est debout. Les marchands prêtent moins, et réfléchissent avant de promettre.`]},
    {min:3,titre:'Le banc de Lubim',img:'img/zones/CIT.webp',
     t:[`Ce qui était caché a été lu. Ce qui pouvait être rendu l'a été. Le reste, on l'a pardonné après l'avoir regardé en face.`,
        `La tour ne penche plus. Les hameaux savent ce que vaut leur mur. Le soir, des vieux s'assoient sur le banc de pierre, sous les bouleaux, et parlent de Radim sans baisser la voix.`]},
    {min:1,titre:'Un nom retrouvé',img:'img/zones/CIT.webp',
     t:[`Le nom de Radim a été dit sur la place. C'est peu, et c'est beaucoup.`,
        `Bien des écorces restent blanches, et bien des fautes dorment encore dans la boue. Mais la ville a recommencé à lire. Au prochain printemps, la rivière lui en rendra d'autres.`]},
    {min:-1,titre:'Un printemps tranquille',img:'img/zones/CIT006.webp',
     t:[`La ville est calme. On a gratté un peu, on a lu un peu. Personne ne parle de Radim.`,
        `Le soir, la tour grince. Chaque printemps, la rivière fait remonter quelques écorces, et on les gratte vite, avant que quelqu'un ne les lise.`]},
    {min:-3,titre:'La ville douce',img:'img/zones/CIT006.webp',
     t:[`On a gratté presque tout. Les vieilles querelles se sont éteintes, et c'est une vraie douceur.`,
        `Mais la butte s'enfonce, une main par an. Les gardes ne savent plus très bien quels hameaux ils protègent. Personne ne s'en inquiète : il n'y a plus rien d'écrit pour s'en inquiéter.`]},
    {min:-5,titre:'La ville blanche',img:'img/zones/CIT038.webp',
     t:[`Les écorces sont toutes blanches. Plus de dettes, plus de promesses, plus de noms. Les gens vivent légers, sans passé.`,
        `On ne prête plus rien, puisqu'on ne peut plus rien écrire qui tienne. La tour penche si fort qu'on ne passe plus dessous. Et quand on demande qui a bâti la ville, personne ne sait.`]},
    {min:-7,titre:'La ville sans nom',img:'img/zones/CIT025.webp',
     t:[`On a tout gratté, et les copeaux ont nourri les poêles pendant tout l'hiver. Radim n'a jamais existé. Zoran a fini ses jours tranquille.`,
        `Mais les noms sont partis avec le reste. La butte vidée s'est affaissée sous la neige. La tour est tombée, et la palissade ne garde plus rien.`,
        `Il reste un grand feu sur la butte, que personne ne se souvient d'avoir allumé.`]}
  ],
  /* ce qu'il advient d'Audrey, selon ce que le héros a choisi avec elle */
  epilogue:st=>{const a=st.f.audrey||0;return a>=3?`Au pied des ruines, la lanterne d'Audrey brille encore. Elle vous attend, avec son sourire en coin. Mia court devant.`:a<=-2?`Là-haut, dans les ruines de la vieille cathédrale, plus aucune lanterne ne brille. Certains soirs, Mia regarde longtemps vers la montagne.`:a>0?`Parfois, une petite écorce arrive des ruines, glissée sous votre porte. Trois mots, jamais plus.`:''},
  mort:'img/zones/CIT.webp'
};
})();
