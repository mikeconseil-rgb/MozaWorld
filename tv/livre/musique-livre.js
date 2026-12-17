/* Le livre de Saint-David-de-Falardeau : le fond sonore (14 déc. 2026).
   Demande de l'utilisateur : « Analyse chaque scène et crée un fond sonore approprié. Toujours en instrumental symphonique ».
   Chaque scène du livre (201 depuis la repasse du 14 déc.) a été lue et rangée dans une ambiance (table LIVRE_MUSIQUE.scenes, une ligne par scène).
   Chaque ambiance est un air joué par l'orchestre du jeu (src/musique.js et src/musique-sym.js : vrais instruments
   enregistrés, mouvement qui change à chaque tour, jamais de voix chantée). Le palier règle la taille de l'orchestre :
   petit ensemble pour la tente, grand orchestre pour la tempête.
   Cinq airs sont écrits pour le livre (ci-dessous) ; les autres sont du domaine public, déjà dans le jeu.
   Règle du projet conservée : aucune mélodie de jeu vidéo ni de film.
   Que l'Omnimessie accorde les violons et pardonne au sort bavard ses fausses notes. */
Object.assign(MUS_AIRS,{
  cloche:{nom:'La Cloche sous la montagne',src:'air original du livre de Saint-David-de-Falardeau',cat:'original',ton:'D',mode:'min',bpm:60,u:2,bar:8,
    mel:'D4:4 A4:4|G4:2 F4:2 E4:4|F4:4 D4:2 E4:2|A3:8|D4:4 A4:4|Bb4:2 A4:2 G4:4|F4:2 E4:2 D4:2 C#4:2|D4:8|F4:4 C5:4|Bb4:2 A4:2 G4:4|A4:4 F4:2 G4:2|E4:8|D4:2 E4:2 F4:2 G4:2|A4:4 D5:4|Bb4:2 A4:2 G4:2 E4:2|D4:8',
    acc:'Dm|Gm A|Dm Bb|A|Dm|Gm|Dm A|Dm|F|Gm C|F Dm|A|Dm|Dm Bb|Gm A|Dm'},
  flavie:{nom:'Maëlle sous la lanterne',src:'air original du livre de Saint-David-de-Falardeau',cat:'original',ton:'F',mode:'maj',bpm:84,u:2,bar:6,
    mel:'C4:2 F4:2 A4:2|G4:4 F4:2|E4:2 G4:2 Bb4:2|A4:6|C4:2 F4:2 A4:2|C5:4 Bb4:2|A4:2 G4:2 E4:2|F4:6|D5:4 C5:2|Bb4:2 A4:2 G4:2|C5:4 A4:2|G4:6|C4:2 F4:2 A4:2|D5:4 C5:2|Bb4:2 G4:2 E4:2|F4:6',
    acc:'F|C|C7|F|F|Bb|C7|F|Bb|Gm|F|C|F|Bb|C7|F'},
  assaut:{nom:'L’Assaut',src:'air original du livre de Saint-David-de-Falardeau',cat:'original',ton:'A',mode:'min',bpm:152,u:2,bar:8,
    mel:'A4 A4 E5:2 A4 A4 E5:2|D5 C5 B4 C5 A4:4|A4 A4 E5:2 A4 A4 F5:2|E5 D5 C5 B4 E4:4|C5 C5 G5:2 C5 C5 G5:2|F5 E5 D5 E5 C5:4|B4 C5 D5 B4 G#4 A4 B4 G#4|A4:4 E4:2 A4:2|E5:2 D5 C5 B4:2 A4 G#4|A4:2 C5:2 E5:4|F5:2 E5 D5 C5:2 B4 A4|G#4:2 B4:2 E5:4|A5:2 G5 F5 E5:2 D5 C5|D5:2 F5:2 A5:4|G#5 A5 B5 A5 G#5 F5 E5 D5|C5:2 B4:2 A4:4',
    acc:'Am|Dm Am|Am F|E|C|F C|E|Am|Am E|Am|Dm|E|Am F|Dm|E|Am'},
  tempete:{nom:'La Tempête sur la cloche',src:'air original du livre de Saint-David-de-Falardeau',cat:'original',ton:'E',mode:'min',bpm:116,u:2,pulse:3,bar:6,
    mel:'E4 G4 B4 E5:2 B4|C5:2 B4 A4:2 G4|F#4 A4 C5 F#5:2 C5|B4:3 B3:3|E4 G4 B4 E5:2 G5|F#5:2 E5 D5:2 C5|B4 C5 B4 A4 G4 F#4|E4:6|G5:2 F#5 E5:2 D5|C5 E5 C5 A4:3|F#5:2 E5 D#5:2 C5|B4:6|E5 D5 C5 B4 A4 G4|A4 C5 E5 A5:2 E5|G5 F#5 E5 D#5 B4 D#5|E5:6',
    acc:'Em|Am Em|D7|B|Em|D Am|Em B|Em|Em|Am|B|B|Am Em|Am|B|Em'},
  route:{nom:'La Route de Brindille',src:'air original du livre de Saint-David-de-Falardeau',cat:'original',ton:'G',mode:'maj',bpm:104,u:2,bar:8,
    mel:'D4:2 G4 A4 B4:2 G4:2|A4:2 B4 C5 D5:4|E5:2 D5 B4 A4:2 G4:2|A4:6 D4:2|D4:2 G4 A4 B4:2 D5:2|E5:2 D5 E5 G5:4|E5:2 D5 B4 A4:2 B4:2|G4:8|B4:2 D5:2 G5:2 D5:2|E5:2 C5:2 A4:4|A4:2 C5:2 E5:2 C5:2|D5:2 B4:2 G4:4|D4:2 G4 A4 B4:2 G4:2|C5:2 B4 A4 G4:2 E4:2|D4:2 G4:2 A4:2 F#4:2|G4:8',
    acc:'G|D|Em G|D|G|C G|Em D|G|G|C Am|Am|G|G|C Em|D|G'}});
Object.assign(MUS_CAR,{cloche:'sombre',flavie:'tendre',assaut:'sombre',tempete:'sombre',route:'enjoue'});
for(const k of['cloche','flavie','assaut','tempete','route'])MUS_SYM[k]=1;

const LIVRE_MUSIQUE={
  /* les ambiances : air, palier (taille de l'orchestre et pôle : + clair, − sombre), famille de rythme */
  amb:{
    ruines:{air:'cloche',lv:-2,type:'DON',dit:'les ruines, la cloche, le mystère'},
    tente:{air:'greensleeves',lv:1,type:'RES',dit:'la tente de Maëlle, la lanterne, la conversation'},
    flavie:{air:'flavie',lv:3,type:'RES',dit:'la tendresse, l’amour, les fins heureuses de chapitre'},
    spleen:{air:'elise',lv:-1,type:'RES',dit:'la bouderie, l’orgueil, le regret'},
    dispute:{air:'toccata',lv:-3,type:'DON',dit:'la dispute qui éclate'},
    village:{air:'lanternes',lv:2,type:'MAR',dit:'l’auberge de Daria, la forge'},
    colporteuse:{air:'korobeiniki',lv:1,type:'MAR',dit:'la vieille Agathe et sa charrette (un air de colporteurs)'},
    route:{air:'route',lv:2,type:'CIT',dit:'la route, la jument, la marche dans la neige'},
    danger:{air:'montagne',lv:-3,type:'DON',dit:'la menace qui approche, à pas de loup'},
    combat:{air:'assaut',lv:-5,type:'DON',dit:'les dix combats'},
    crypte:{air:'diesirae',lv:-4,type:'DON',dit:'la chose sous la cloche, le spectre, la crypte'},
    source:{air:'gymno',lv:2,type:'RES',dit:'la source chaude, la vapeur'},
    nuit:{air:'berceuse',lv:1,type:'RES',dit:'la nuit à marcher, les confidences'},
    tempete:{air:'tempete',lv:-6,type:'ANT',dit:'la tempête'},
    aube:{air:'largo',lv:4,type:'CIT',dit:'l’aube, le soulagement'},
    mort:{air:'funebre',lv:-3,type:'DON',dit:'la mort du héros'},
    sort:{air:'turca',lv:1,type:'MAR',dit:'BAS, le sort bavard qui répète tout'}},
  /* les pages hors des scènes */
  ecrans:{garde:'ruines',intro:'ruines',mort:'mort'},
  /* la fin du livre, selon le niveau atteint */
  fins:[{min:5,amb:'flavie',lv:7},{min:1,amb:'aube',lv:5},{min:-3,amb:'spleen',lv:-3},{min:-7,amb:'mort',lv:-5}],
  /* une ligne par scène, chapitre par chapitre (0 = le prologue) */
  scenes:[
    /* La tente */
    {tente:'tente',attaque:'danger',carreau:'mort',mensonge:'tente',f_partir:'ruines',f_pardon:'tente',parler:'tente',f_mia:'source',
     creuser:'ruines',f_creuser:'flavie',vol:'danger',fuite:'mort',f_fuite:'ruines',f_rendre:'tente',f_nier:'spleen',seduire:'tente',
     f_vrai:'source',nuit:'flavie',f_courir:'ruines',f_laisser:'tente',fouiller:'danger',f_fouiller:'spleen',
     sorc:'tente',f_sorc:'tente',f_vantard:'tente',f_tableau:'ruines',menace:'mort',f_or:'spleen'},
    /* La saison : le jeu des trois soirs */
    {retour:'ruines',creuse:'tente',regard:'tente',direct:'tente',regle:'tente',regle2:'flavie',triche0:'danger',force:'mort',
     soir1:'tente',vraiPeur:'nuit',vraiNuque:'flavie',menti:'spleen',gage:'nuit',bas:'sort',genou:'flavie',genouDit:'tente',genouReste:'flavie',genouPousse:'flavie',
     soir2:'source',dos:'source',oreilles:'flavie',regarde:'source',tonTour:'source',prise:'flavie',plait:'flavie',
     soir3:'tempete',immobile:'nuit',dire:'flavie',craque:'flavie',main:'danger',dehors:'mort',leve:'flavie',
     f_jeu:'aube',f_gagne:'flavie',f_fuir:'spleen',f_renvoi:'spleen',f_fier:'spleen'},
    /* 1. Le message */
    {debut:'spleen',bas:'sort',bas2:'sort',f_bas:'sort',dariaMaëlle:'village',sortir:'tempete',ruinesNuit:'ruines',f_frapper:'flavie',f_epier:'spleen',
     attendre:'spleen',daria:'village',histoire:'village',boire:'village',
     gel:'mort',lantern:'ruines',f_orgueil:'spleen',repondre:'route',bois:'danger',carcajou:'combat',f_porte:'flavie',f_coeur:'flavie',f_ps:'spleen'},
    /* 2. La route */
    {debut:'route',forge:'village',marchander:'village',forge2:'spleen',loups:'danger',mordu:'danger',meute:'combat',boiter:'route',chute:'mort',
     pont:'danger',peage:'danger',trollvrai:'spleen',troll:'combat',pied:'route',colporteuse:'colporteuse',aider:'colporteuse',corde:'colporteuse',
     lac:'danger',noye:'mort',glace:'danger',arrivee:'tente',f_regrets:'flavie',f_charrette:'flavie',f_caillou:'flavie',f_excuses:'spleen',f_pique:'spleen',
     bucherons:'danger',follet:'nuit',marais:'danger',marais2:'danger',tot:'tente',f_avance:'flavie',f_fanfaron:'spleen',f_pierre:'flavie',merci:'colporteuse',epaule:'spleen'},
    /* 3. La source chaude */
    {gargouille:'danger',rendormir:'danger',statue:'combat',debut:'source',poeme:'source',vexe:'spleen',f_bouder:'spleen',feu:'source',zap:'danger',
     zap2b:'danger',zap2:'source',zap3:'mort',alf:'danger',niaiser:'source',f_alf:'mort',bain:'flavie',bainblague:'source',vapeur:'flavie',
     f_etoiles:'flavie',f_question:'spleen',f_vin:'flavie',soin:'nuit',pourquoi:'source',feu2:'source',regle3:'flavie'},
    /* 4. La nuit à marcher */
    {debut:'nuit',serrer:'nuit',dessous:'crypte',vertige:'crypte',abime:'crypte',spectre:'crypte',fantome:'combat',bague:'flavie',dire:'nuit',
     aussi:'spleen',f_points:'spleen',blague:'nuit',grimper:'danger',vue:'nuit',falaise:'mort',cloche:'nuit',f_va:'flavie',f_pas:'spleen',
     f_avec:'flavie',f_rien:'spleen',dalle:'danger',dalle2:'nuit',imperatrice:'crypte',bague2:'flavie',mefie:'spleen'},
    /* 5. Le moment de vérité */
    {debut:'tente',baiser:'flavie',dispute:'dispute',noir:'danger',crypte:'mort',chute:'crypte',gardien:'combat',coffre:'crypte',dard:'crypte',
     lettre:'nuit',appeler:'ruines',coeur:'ruines',coeur2:'nuit',f_phrases:'spleen',f_partir:'spleen',reste:'flavie',nuit:'flavie',
     f_reste:'flavie',f_yeux:'flavie',descente:'spleen',lire:'nuit',ecouter:'nuit'},
    /* 6. La tempête */
    {debut:'tempete',alf:'tempete',f_alf:'mort',seul:'tempete',solo:'tempete',cordee:'tempete',corniche:'mort',ensemble:'tempete',voix:'danger',
     mimique:'combat',porter:'tempete',laisser:'tempete',crier:'tempete',ruisseau:'tempete',ours:'combat',glaceMia:'danger',feuglace:'danger',
     trouvee:'aube',f_peur:'flavie',f_heros:'spleen',f_reproche:'spleen',abri:'ruines',egare:'tempete',rocher:'danger',mimique2:'combat'},
    /* 7. L'aube */
    {debut:'aube',f_alf:'mort',reste:'flavie',besoin:'spleen',porter:'aube',monter:'route',bras:'spleen',courir:'route',chasseur:'danger',
     sorciere:'danger',duel:'combat',f_coeur:'flavie',f_attendre:'flavie',f_route:'route',f_tete:'spleen',f_tard:'spleen',f_orgueil:'spleen',
     cocher:'danger',bourse:'danger',prevenir:'tente',f_col:'route',sceau:'aube',agathe:'danger',
     marque:'danger',duelPoele:'combat',tombe:'danger',garder:'danger',duelEteint:'combat',f_eteignoir:'spleen',vaincu:'danger',jugement:'crypte',f_sang:'crypte'}]};
