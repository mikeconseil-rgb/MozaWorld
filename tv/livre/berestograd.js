/* Livre dont vous êtes le héros : Berestograd, la Ville-Écorce (13 déc. 2026).
   Demande de l'utilisateur : « pour ma première citadelle me créer un "livre dont vous êtes le héros" basé sur son BG ? Moi je suis
   moi..... juste des choix de réponse pour une histoire. ça permet de monter les niveaux. on peut partir et recommencer. »
   Source : la chronique approuvée de Berestograd (design/histoire/chronique/CIT.md, leçon cachée : on ne guérit pas d'une faute en
   l'effaçant ; ce qu'on enterre finit par remonter ; les deux extrêmes sont deux mauvaises façons de traiter une faute).
   Règles d'écriture (12 déc.) : phrases courtes, mots courants, un seul fil, peu de noms, leçon jamais dite tout haut.
   Sept chapitres, un pas de niveau par chapitre : vers la Mémoire (+1, faction Glace) ou vers l'Oubli (−1, faction Feu).
   Un des trois choix de chaque chapitre est un piège : la lecture s'arrête (« Fin »).
   Texte : une chaîne, ou une fonction de l'état de lecture (st.niv = niveau courant, st.f = drapeaux). */
window.LIVRE_BERESTOGRAD={
  id:'CIT',
  titre:'Berestograd',
  sousTitre:'la Ville-Écorce',
  poles:{plus:'Mémoire',moins:'Oubli'},
  factions:{plus:'Glace',moins:'Feu'},
  couverture:'img/zones/CIT.webp',
  garde:[
    'Vous, c\'est vous : votre veste rouge, vos lunettes, et votre chienne qui trotte devant.',
    'Sept chapitres. À chacun, un choix. Ce que vous choisissez fait monter Berestograd vers la Mémoire, ou descendre vers l\'Oubli. Le lutrin affiche le résultat.',
    'Certains choix tournent mal. Alors on perd tout, et on recommence.'
  ],
  chapitres:[
    { /* 1 */
      titre:'Le gué',
      img:'img/zones/CIT.webp',
      texte:[
        'Vous arrivez à Berestograd par le gué, à pied, votre chienne devant vous. La ville de bois est posée sur une butte de boue noire, au milieu des bouleaux. Votre veste rouge détonne parmi les manteaux gris.',
        'On vous a prévenu : ici, tout s\'écrit sur de l\'écorce de bouleau, et on ne jette rien. Une seule loi : « Ce qui est écrit est dû. » Au bord de l\'eau, un vieux poteau garde sous un petit toit l\'écorce d\'une dette payée il y a trois cents ans.',
        'Sur la place, il y a une grande fosse. Des ouvriers y creusent et sortent des écorces de la boue. Une femme les gratte au couteau, jusqu\'à ce qu\'elles soient toutes blanches.',
        'Votre chienne s\'échappe, saute dans la fosse et revient avec une écorce entre les dents. Un nom y est gravé : Radim. Un garde arrive en courant. « Donne. Ce nom-là, personne n\'a le droit de le lire. »'
      ],
      choix:[
        {t:'Vous gardez l\'écorce et demandez à voix haute qui est Radim.',d:+1,
         r:'Le garde pâlit. Les ouvriers posent leurs pelles. Une vieille femme murmure : « C\'était le frère du prince. » Le garde vous laisse passer, mais il a bien regardé votre visage. Ce soir, vous dormirez dans une chambre froide, près du gué.'},
        {t:'Vous rendez l\'écorce. Vous venez d\'arriver : ce n\'est pas votre affaire.',d:-1,
         r:'Le garde sourit et vous offre une chambre à l\'auberge du prince. Le soir, la ville est douce avec vous. Mais vous avez vu le couteau gratter le nom de Radim, et vous ne savez toujours pas pourquoi.'},
        {t:'Vous cassez l\'écorce en deux et jetez les morceaux à la rivière, pour ne pas avoir d\'histoires.',fin:true,
         r:'Ici, personne n\'a le droit de détruire une écorce. C\'est la seule loi de la ville, et vous venez de la briser devant tout le monde. On vous reconduit au gué. La porte se ferme derrière vous.'}
      ]
    },
    { /* 2 */
      titre:'La fille de la racleuse',
      img:'img/zones/portraits/CIT-ouliana-la-racleuse.webp',legende:'Daria',
      texte:[
        st=>st.niv>0?'Le soir, dans votre chambre près du gué, on frappe doucement à la porte.':'Le soir, à l\'auberge du prince, on frappe doucement à votre porte.',
        'C\'est une jeune femme, Daria. Sa mère, Ouliana, était la racleuse : la femme payée pour gratter les écorces. Elle est morte cet hiver.',
        'Ouliana ne savait pas lire. Le prince l\'avait choisie pour ça. Mais à force de racler, elle avait appris à reconnaître deux dessins : le nom de Radim, et la marque du prince. Un jour, elle a trouvé une écorce qui portait les deux. Elle ne l\'a pas grattée. Elle l\'a pliée en huit et cachée sous son lit.',
        'Daria vous la montre, toujours pliée. « Je n\'ose pas l\'ouvrir. Le prince veut que je devienne la nouvelle racleuse. »',
        'On frappe en bas. C\'est Ilarion, le chef des scribes. Il vous offre une bourse pleine et une maison sur la butte, si vous lui apportez l\'écorce.'
      ],
      choix:[
        {t:'Vous prenez la bourse et donnez l\'écorce à Ilarion. Une maison, c\'est une vie neuve.',d:-1,f:{ecorce:'ilarion'},
         r:'Ilarion glisse l\'écorce dans sa manche sans la déplier. Daria vous regarde partir sans un mot. Vous avez une maison sur la butte, avec un poêle de faïence. La nuit, de votre fenêtre, vous entendez racler.'},
        {t:'Vous dépliez l\'écorce tout de suite, devant Ilarion, pour voir ce qu\'il cache.',fin:true,
         r:'Ilarion n\'attendait que ça. Ses gardes entrent, vous arrachent l\'écorce et vous accusent de l\'avoir volée. Au matin, on vous pousse sur la rivière gelée, loin de la ville, sans manteau.'},
        {t:'Vous cachez l\'écorce avec Daria, sous le plancher de votre chambre.',d:+1,f:{ecorce:'daria'},
         r:'Ilarion repart les mains vides. Daria vous fait confiance, maintenant. Mais sous votre plancher dort la chose que le chef des scribes veut le plus au monde. Votre chienne s\'est couchée juste dessus.'}
      ]
    },
    { /* 3 */
      titre:'La tour qui penche',
      img:'img/zones/DON045.webp',
      texte:[
        st=>st.f.ecorce==='ilarion'?'Votre nouvelle maison est belle. De la fenêtre, on voit la grande fosse.':'L\'écorce dort sous votre plancher. Vous, vous dormez mal.',
        'Au matin, un vieux charpentier vous prend par la manche. Il vous emmène au pied de la tour de la porte. Elle penche. On l\'a calée avec des poutres.',
        '« Le prince dit que c\'est le gel, souffle-t-il. Ce n\'est pas le gel. Ce sont les écorces qui tiennent la butte, comme la paille tient la brique. Chaque fois qu\'on en sort une de la fosse, la boue se tasse. »',
        'Dans la fosse, on creuse encore, pour trouver chaque écorce qui porte le nom de Radim. « Le prince ne m\'écoute pas. Vous, vous êtes un étranger. On vous écoutera peut-être. »'
      ],
      choix:[
        {t:'Vous retirez une poutre, devant tout le monde, pour prouver que la tour tombe sans elle.',fin:true,
         r:'Vous aviez raison. La tour tombe. Elle tombe sur vous.'},
        {t:'Vous dites aux ouvriers de remettre les écorces dans la fosse. Tant pis pour l\'ordre du prince.',d:+1,
         r:'Les ouvriers hésitent, puis obéissent : leurs enfants dorment dans les maisons du bas. La tour cesse de bouger. Le soir, un garde cloue une écorce sur votre porte : une amende, au nom du prince. Ce qui est écrit est dû. Vous payez.'},
        {t:'Vous aidez le charpentier à poser de plus grosses poutres. La tour tiendra, sans défier le prince.',d:-1,
         r:'La tour tient, pour l\'instant. On continue de creuser. Le prince vous fait porter un manteau de martre pour vous remercier. Le charpentier ne vous parle plus.'}
      ]
    },
    { /* 4 */
      titre:'Les feux sur la glace',
      img:'img/zones/CIT009.webp',
      texte:[
        'L\'hiver serre la rivière. Une nuit, des feux s\'allument sur la glace, au nord : des pillards. Les gens des hameaux accourent avec leurs bêtes et se serrent derrière la palissade. Ils croient le mur solide.',
        'Vous savez que non. Du côté de la fosse, un pan du mur a glissé vers la rivière. Les troncs ne se touchent plus.',
        'Il y a longtemps, une charpentière, Vesna, avait mis du mauvais bois dans ce mur. La nuit du siège, elle l\'avait avoué aux gardes. Ils s\'étaient tous serrés derrière le côté faible, et la ville avait tenu. Son mur de chêne noir est encore là.',
        'Cette nuit, personne n\'avoue rien. Le capitaine des gardes vient vous voir. « Vous êtes allé partout. Qu\'avez-vous vu ? »'
      ],
      choix:[
        {t:'Vous ne dites rien du mur. Si les hameaux apprennent qu\'il glisse, ils fuiront dans la neige avec leurs enfants.',d:-1,
         r:'Les gardes se répartissent tout le long du mur. Vers l\'aube, les pillards trouvent le trou, comme s\'ils le savaient. On les repousse, mais trop tard pour trois gardes. Les hameaux ne sauront jamais pourquoi. Ils remercient le prince.'},
        {t:'Vous dites tout, au capitaine et aux hameaux : le mur glisse du côté de la fosse, parce qu\'on a creusé.',d:+1,
         r:'Il y a des cris et des pleurs. Deux familles partent dans la forêt, en pleine nuit. Mais les gardes se serrent derrière le trou, comme au temps de Vesna. Quand les pillards attaquent là, ils sont repoussés. Au matin, tout le monde sait aussi que le prince a menti.'},
        {t:'Vous sortez seul sur la glace pour parler aux pillards et gagner du temps.',fin:true,
         r:'Les pillards ne parlent pas. Au matin, votre chienne revient seule à la porte de la ville.'}
      ]
    },
    { /* 5 */
      titre:'La crue',
      img:'img/zones/CIT012.webp',
      texte:[
        'Le printemps arrive, et avec lui la crue. La rivière ronge le pied de la butte. De vieilles écorces flottent dans les rues, par centaines.',
        'Chacun y lit les fautes de ses grands-parents : un pré volé, une dette jamais payée, un mariage promis puis oublié. On se bat de maison à maison.',
        'Il y a cent cinquante ans, une crue pareille avait eu lieu. Le juge Lubim avait trouvé une écorce sur sa propre famille. Il l\'avait lue tout haut et avait rendu le pré volé. Après lui, plus personne n\'avait osé cacher les siennes.',
        'Aujourd\'hui, il n\'y a plus de juge. Les gens viennent vous chercher, vous, l\'étranger : vous n\'avez pas d\'ancêtres ici.'
      ],
      choix:[
        {t:'Vous faites ramasser toutes les écorces de la crue et les faites racler. Personne ne paiera pour ses grands-parents.',d:-1,
         r:'Les bagarres cessent en une semaine. On vous embrasse dans la rue. On racle pendant un mois entier. Privée de ses écorces, la butte s\'enfonce encore d\'une main. Ceux qui avaient été volés le resteront.'},
        {t:'Vous gardez les écorces des familles riches et leur vendez votre silence.',fin:true,
         r:'Une écorce se cache mal. On en trouve une dans votre sac. Ici, on ne pardonne pas à celui qui vend ce qui est écrit. La foule vous mène au gué, et ne vous laisse pas le traverser.'},
        {t:'Vous vous asseyez sur le vieux banc de Lubim et faites lire chaque écorce tout haut. Chaque dette sera rendue.',d:+1,
         r:'Cela dure tout l\'été. Des amis se fâchent pour toujours. Un vieil homme rend la maison où il est né. Mais les écorces retournent dans la butte, et la butte tient. Sur la place, on commence à dire votre nom.'}
      ]
    },
    { /* 6 */
      titre:'Ce que dit l\'écorce',
      img:'img/zones/portraits/CIT-le-kniaz-vsevolod.webp',legende:'Le prince Zoran',
      texte:[
        st=>st.f.ecorce==='ilarion'
          ?'Une nuit, Ilarion frappe chez vous, et ce n\'est plus le même homme. « Le prince est vieux. Quand il mourra, on cherchera un coupable. » Il sort de sa manche l\'écorce pliée. Il ne l\'a jamais raclée : c\'était sa garantie. Vous la dépliez, pli après pli.'
          :'Daria arrive en courant, très pâle. « Le prince me fait chercher. Ils vont fouiller ma maison, et la vôtre. Il faut l\'ouvrir maintenant. » Vous soulevez la planche. Vous dépliez l\'écorce, pli après pli.',
        'C\'est la marque du prince Zoran. Quelques mots, gravés la veille du jour où son frère Radim a disparu dans le gué : « Demain matin, je passe le gué avec mon frère. Quoi qu\'il arrive, regarde ailleurs. »',
        'L\'ordre était pour le garde du gué. Ce garde, il y a trente ans, c\'était Ilarion. Radim n\'est pas tombé. Son frère avait tout préparé.',
        'Le prince vous fait venir au palais. Il sait. Il vous propose un marché simple : l\'écorce contre sa couronne. Il n\'a pas d\'enfant. Vous seriez prince après lui.'
      ],
      choix:[
        {t:'Vous refusez. Vous portez l\'écorce au vieux poteau du gué et la lisez tout haut, devant la ville.',d:+1,
         r:'La place se tait. Puis quelqu\'un dit le nom de Radim. Puis un autre. Le prince s\'enferme dans son palais. Ilarion se livre lui-même aux gardes : il aime mieux être jugé que pendu. Vous n\'aurez pas de couronne. Vous avez un nom, ici.'},
        {t:'Vous gardez l\'écorce et menacez le prince : vous la lirez sur la place s\'il ne vous donne pas tout, tout de suite.',fin:true,
         r:'Un prince qui a fait noyer son frère n\'a pas peur d\'un étranger. Vous ne ressortez pas du palais.'},
        {t:'Vous acceptez. L\'écorce est raclée devant vous. Vous serez prince, et la ville n\'aura pas à vivre avec ça.',d:-1,
         r:'Le couteau passe et repasse. Le nom de Radim devient blanc. Le prince vous serre la main. Ilarion vous sourit, d\'un sourire de scribe. Dehors, la ville est calme. Daria a quitté Berestograd.'}
      ]
    },
    { /* 7 */
      titre:'Le dernier choix',
      img:'img/zones/CIT024.webp',
      texte:[
        st=>st.niv>0?'Zoran et Ilarion sont jugés sous les bouleaux, sur le banc de Lubim. Puis la ville se tourne vers vous.'
          :st.niv<0?'Zoran meurt au cœur de l\'hiver, dans son lit. Vous êtes prince. La ville se tourne vers vous.'
          :'Zoran meurt au cœur de l\'hiver. La ville se tourne vers vous.',
        'Elle veut savoir quoi faire de ses écorces. De toutes ses écorces : les vieilles et les neuves, celles de la butte et celles des murs.',
        'Le charpentier dit que la butte ne tiendra que si on y laisse les écorces. Daria dit qu\'il faut les lire toutes, une par une. Les marchands disent que si chaque vieille dette est réclamée, plus personne ne voudra rien prêter.',
        'Votre chienne dort contre vos jambes. Elle se moque bien des écorces. C\'est votre dernier choix, et le plus lourd.'
      ],
      choix:[
        {t:'Prendre la plume d\'Ilarion et écrire sur l\'écorce de la porte que la ville vous appartient.',fin:true,
         r:'Ce qui est écrit est dû, et cela vaut aussi pour vous. On vous juge sous les bouleaux. Le prince d\'un jour finit dans le gué, comme Radim.'},
        {t:'Tout racler. Les vieilles écorces, les querelles, les dettes : la ville repart à neuf.',d:-1,
         r:'Les couteaux grattent pendant des semaines. Les familles se pardonnent des choses qu\'elles ont déjà oubliées. Mais les noms partent avec le reste.'},
        {t:'Tout déplier. Chaque écorce, même la plus vieille, sera lue et cousue aux murs, pour que plus rien ne s\'oublie.',d:+1,
         r:'La ville se couvre d\'écorces, comme d\'écailles. Plus rien ne se cache. Mais chaque vieille dette est réclamée en même temps.'}
      ]
    }
  ],
  /* fins selon le niveau atteint après le septième chapitre (sept pas de ±1 : le niveau est impair) */
  fins:[
    {min:7,titre:'La ville d\'écailles',img:'img/zones/CIT034.webp',
     t:['Berestograd n\'oublie plus rien. Radim a retrouvé son nom, gravé en grand sur la porte. La butte tient bon, et la tour s\'est redressée.',
        'Mais toutes les dettes de toutes les familles sont réclamées en même temps. Chacun a découvert un voleur parmi ses ancêtres, et plus personne ne pardonne rien. Les hameaux se disputent la place du prince, et la ville qui voulait être juste entre en guerre avec ses voisins.',
        'Elle est froide et brillante, comme la glace. On la voit de très loin.']},
    {min:5,titre:'La ville qui se souvient',img:'img/zones/CIT024.webp',
     t:['Les écorces restent dans la butte, et la butte tient. On lit beaucoup, on juge beaucoup. Les vieilles fautes se paient, lentement.',
        'La ville est dure, mais elle est debout. Les marchands prêtent moins, et réfléchissent avant de promettre. Daria tient le registre. Elle ne racle rien.']},
    {min:3,titre:'Le banc de Lubim',img:'img/zones/CIT.webp',
     t:['Ce qui était caché a été lu. Ce qui pouvait être rendu l\'a été. Le reste, on l\'a pardonné après l\'avoir regardé en face.',
        'La tour ne penche plus. Les hameaux savent ce que vaut leur mur. Le soir, des vieux s\'assoient sur le banc de pierre, sous les bouleaux, et parlent de Radim sans baisser la voix.']},
    {min:1,titre:'Un nom retrouvé',img:'img/zones/CIT.webp',
     t:['Le nom de Radim a été dit sur la place. C\'est peu, et c\'est beaucoup.',
        'Bien des écorces restent blanches, et bien des fautes dorment encore dans la boue. Mais la ville a recommencé à lire. Au prochain printemps, la rivière lui en rendra d\'autres.']},
    {min:-1,titre:'Un printemps tranquille',img:'img/zones/CIT006.webp',
     t:['La ville est calme. On a raclé un peu, on a lu un peu. Personne ne parle de Radim.',
        'Le soir, la tour grince. Chaque printemps, la rivière fait remonter quelques écorces, et on les gratte vite, avant que quelqu\'un ne les lise.']},
    {min:-3,titre:'La ville douce',img:'img/zones/CIT006.webp',
     t:['On a raclé presque tout. Les vieilles querelles se sont éteintes, et c\'est une vraie douceur.',
        'Mais la butte s\'enfonce, une main par an. Les gardes ne savent plus très bien quels hameaux ils protègent. Personne ne s\'en inquiète : il n\'y a plus rien d\'écrit pour s\'en inquiéter.']},
    {min:-5,titre:'La ville blanche',img:'img/zones/CIT038.webp',
     t:['Les écorces sont toutes blanches. Plus de dettes, plus de promesses, plus de noms. Les gens vivent légers, sans passé.',
        'On ne prête plus rien, puisqu\'on ne peut plus rien écrire qui tienne. La tour penche si fort qu\'on ne passe plus dessous. Et quand on demande qui a bâti la ville, personne ne sait.']},
    {min:-7,titre:'La ville sans nom',img:'img/zones/CIT025.webp',
     t:['On a tout raclé, et les copeaux ont nourri les poêles pendant tout l\'hiver. Radim n\'a jamais existé. Zoran a fini ses jours tranquille.',
        'Mais les noms sont partis avec le reste. La butte vidée s\'est affaissée sous la neige. La tour est tombée, et la palissade ne garde plus rien.',
        'Il reste un grand feu sur la butte, que personne ne se souvient d\'avoir allumé.']}
  ],
  mort:'img/zones/CIT.webp'
};
