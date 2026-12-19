/* Saint-David — Les noyés du rang des Aulnes.
   Greffer les détours aux identifiants existants conserve les lectures v4. */
(function(L, musique){
'use strict';
const [p,soirs,message,route,source,nuit,verite,tempete,aube]=L.chapitres;
const choix=(t,va,options)=>({t,va,...options});
const metier=m=>s=>s.f.metier===m;
const objet=k=>s=>s.f.sac[k]>0;
const prendre=k=>s=>{s.f.sac[k]=(s.f.sac[k]||0)+1};
const perdre=n=>s=>{s.f.end-=n};
const routeImg='img/zones/CIT006.webp', ruines='img/zones/DON045.webp';
function page(ch,id,air,texte,choix,extra={}){
  if(ch.scenes[id])throw Error('Scène en double '+id);
  ch.scenes[id]={texte,choix,...extra};
  musique.scenes[L.chapitres.indexOf(ch)][id]=air;
}
Object.assign(L.objets,{
  baume:{nom:'onguent de sapin',soin:4,verbe:'Appliquer'},
  cleVan:{nom:'clé de vanne'},ardoise:{nom:'liste des noyés'},
  battant:{nom:'battant de bronze'},sou:{nom:'sou de cuivre'},
  goujon:{nom:'goujon de fer'},painNoir:{nom:'pain noir',soin:2,verbe:'Manger'},
  sifflet:{nom:'sifflet de quart'},filRouge:{nom:'fil de laine rouge'}
});
L.garde[1]="Mia a disparu au pied des ruines. À Saint-David, une cloche sonne sous la terre et les gens du rang des Aulnes entendent leurs morts les appeler. Ramenez votre chienne. Si vous le pouvez, ramenez aussi les vivants.";
L.garde.push("Violence, deuil et danger de mort. Votre métier ouvre des passages réservés. Le sort du rang des Aulnes dépend de vos actes, même si vous quittez la vallée.");
p.titre='La route des pendus';
p.debut='orniere';
const seuil=(id,air,texte,options,extra)=>page(p,id,air,texte,options,{img:routeImg,...extra});
seuil('orniere','danger',[
  "La première chose que vous retrouvez de Mia, c’est une empreinte dans le sang.",
  "Vous vous mettez à genoux. Quatre doigts, la petite griffe de travers. La patte est saine. Le sang coule du chariot renversé en travers du chemin. Il y a un homme dessous.",
  "— Hé. Vous autres, en rouge. J’ai encore mes deux jambes ?",
  "Vous lui dites oui. Dans la boue, de l’autre côté de la roue, vous voyez le bout de sa botte. Il y a encore du pied dedans.",
  "Vous posez votre sac. Avant de prendre la route, vous gagniez votre pain…"
],[
  choix("En forêt. Vous savez lire une piste.",'piste',{f:{metier:'Pisteur'}}),
  choix("À l’infirmerie du fort. Vous avez gardé de l’onguent.",'garrot',{f:s=>{s.f.metier='Soigneur';prendre('baume')(s)}}),
  choix("Au chantier naval. Vous connaissez le poids des choses.",'levier',{f:{metier:'Charpentier'}})
]);
seuil('piste','route',[
  "Une piste de bottes quitte l’ornière. Six hommes à la file, les chevilles reliées par une chaîne qui raye la terre à chaque pas. Mia les a suivis.",
  "À portée de main, une bande de cuir dépasse du harnais. L’homme vous voit sortir le couteau.",
  "— Serrez fort. J’aurai le temps de vous en vouloir après."
],[choix("Lier sa cuisse et chercher un appui.",'roue'),choix("Suivre les prisonniers avant la pluie.",'chaine',{f:{jonas:'laisse'}})]);
seuil('garrot','spleen',[
  "Vous tordez une lanière avec le manche du couteau, juste au-dessus du genou. Vous avez appris à regarder les lèvres du blessé. Tant qu’il vous traite de salopard, il respire.",
  "Il vous traite de salopard trois fois. À la quatrième, la roue s’enfonce encore."
],[choix("Le dégager en le tirant par les épaules.",'jonas',{f:perdre(1)}),choix("Chercher un appui pour soulever le chariot.",'roue')]);
seuil('levier','route',[
  "Un essieu de frêne, une borne de granit et deux tours de courroie. Sur les quais vous avez déjà redressé une quille avec moins que ça.",
  "La caisse se soulève. Le blessé se traîne hors de l’ornière. Dans le moyeu fendu, vous récupérez une solide cheville de fer."
],[choix("Arrêter l’hémorragie.",'jonas',{f:prendre('goujon')})]);
seuil('roue','danger',[
  "Le timon ferait un levier. Pour le dégager, il faudra glisser le bras sous la roue. Déjà le bois craque.",
  "Au bord de la route, les pendus tournent doucement face au vent. L’un d’eux porte encore sa ceinture de corde."
],[choix("Prendre le risque.",'jonas',{test:'hab',rate:'mainPrise'}),choix("Couper la ceinture du pendu.",'ceinture'),choix("Laisser l’homme et remonter la route.",'fourche',{f:{jonas:'laisse'}})]);
seuil('mainPrise','danger',[
  "La roue vous arrache l’ongle du pouce. Vous gueulez si fort que l’homme en oublie son pied et vous aide de ses deux mains. Ensemble, vous y arrivez. Vous perdez 2 points d’Endurance."
],[choix("Bander vos plaies.",'jonas')],{f:perdre(2)});
seuil('ceinture','crypte',[
  "À hauteur de votre visage, un nom est cousu sur la toile du pantalon. Éloi Bérubé. Les lettres sont rouges, sauf le dernier é, brodé en bleu.",
  "Vous tranchez la ceinture. Un sou roule au sol. Vous le ramassez. Avec la corde et le timon vous hissez la caisse assez haut pour tirer l’homme à vous."
],[choix("Garder le sou et aider le blessé.",'jonas',{f:prendre('sou')}),choix("Remettre le sou dans la poche d’Éloi et retenir son nom.",'jonas',{f:{eloi:true}})]);
seuil('jonas','spleen',[
  "L’homme s’appelle Jonas. Il vous demande de cacher la botte avant que sa femme arrive. Au loin, deux femmes remontent le chemin avec une civière. Il lisse sa moustache avec ses doigts sales.",
  "— Six du rang des Aulnes. Ils les ont emmenés au moulin pour les mettre au sec, qu’ils ont dit. Moi, je charroie les cercueils. J’ai livré les six hier.",
  "Il déboucle une grosse clé de sa ceinture. « La vanne du bas. Si tu les entends cogner, ouvre. »"
],[choix("Prendre la clé et promettre d’aller voir.",'fourche',{f:s=>{prendre('cleVan')(s);s.f.jonas='sauf'}}),choix("Attendre la civière et aider les femmes.",'brancard')]);
seuil('brancard','nuit',[
  "Sa femme a vu la botte. Elle la range dans son tablier, avec un soin si ordinaire que vous devez vous éloigner un instant.",
  "Au départ elle vous donne la clé, un morceau de pain et le signal des ouvriers du moulin. Deux coups brefs, un long. « Comme ça, même dans le noir, on sait si c’est du monde. »"
],[choix("Reprendre la piste de Mia.",'fourche',{f:s=>{prendre('cleVan')(s);prendre('painNoir')(s);s.f.jonas='sauf';s.f.signal=true}})]);
seuil('fourche','route',[
  "Un coup de cloche fait frémir l’eau des ornières. À gauche le chemin entre dans une sapinière. À droite, sur la levée du marais, des lanternes s’allument l’une après l’autre.",
  "Droit devant, à travers la vitre jaune des Trois Veuves, une femme vous fait signe de vous baisser."
],[choix("Vous jeter dans le fossé et ramper jusqu’à l’auberge.",'veuves'),choix("Prendre à gauche, sous les sapins.",'blanc'),choix("Courir vers les lanternes.",'limon'),choix("Lire la piste sous les gouttières.",'chaine',{si:metier('Pisteur')})]);
seuil('chaine','danger',[
  "Sous les branches basses vous retrouvez le sillon de la chaîne. Puis plus rien. Quelqu’un a balayé la neige avec une queue de renard.",
  "Mia, elle, a creusé au pied d’un poteau. Vous déterrez un sifflet en os. Deux notes brèves et une longue sont gravées sur le plat. En contrebas, un arbalétrier guette la route."
],[choix("Glisser sous son poste vers le moulin.",'moulin'),choix("Gagner l’auberge par la cave.",'veuves')],{f:s=>{prendre('sifflet')(s);s.f.signal=true}});
seuil('veuves','village',[
  "Un carreau se plante dans le volet. La femme vous empoigne par le col et vous tire à l’intérieur. Elle a des bras de bûcheron et du sucre en poudre jusque dans les sourcils.",
  "— Ninon. La première veuve. Les deux autres, c’est encore en discussion.",
  "Sur le comptoir, six bols de soupe ont fait une peau. Un septième couvert est mis devant une chaise vide. Ninon le retire quand elle voit où vous regardez."
],[choix("Demander pour qui est le septième bol.",'septieme'),choix("Acheter son dernier pain pour un sou.",'vente',{si:objet('sou')}),choix("Passer dans la cour des chiens.",'cour'),choix("Lui parler d’Éloi Bérubé.",'broderie',{si:s=>s.f.eloi})]);
seuil('septieme','spleen',[
  "— Mon frère. Il a refusé de clouer les couvercles. On l’a pendu pour vol de planches.",
  "Elle tend les mains vers le poêle. Au bout de son index, un dé d’argent cabossé. « Je voudrais aller le descendre. Le salaud sur le toit tire sur quiconque touche aux cordes. »"
],[choix("Sortir par les combles pour déloger le tireur.",'toit'),choix("Lui laisser votre galette pour le chemin.",'cour',{si:objet('galette'),f:s=>{s.f.sac.galette--;s.f.ninon=true}}),choix("Partir par les cuisines.",'cour')]);
seuil('broderie','nuit',[
  "« Le fil rouge a manqué sur la dernière lettre », dites-vous. Elle pose son front sur le comptoir. Vous entendez sa respiration contre le bois.",
  "Elle déroule la fin de sa bobine et la noue à votre poignet. « Si tu trouves les six, montre-leur ça. Y en a une qui est ma sœur. »"
],[choix("Aller chercher le tireur.",'toit'),choix("Sortir dans la cour.",'cour')],{f:s=>{prendre('filRouge')(s);s.f.ninon=true}});
seuil('vente','village',["Ninon mord la pièce, la jette dans son tablier et glisse un pain encore chaud sous votre veste. Une minute de bonheur absolu, le ventre contre la croûte."],[choix("Sortir côté cour.",'cour')],{f:s=>{s.f.sac.sou--;prendre('painNoir')(s)}});
seuil('toit','danger',[
  "Vous soulevez un bardeau. Le tireur est couché sur le ventre. Sur son gant de cuir blanc, six petits traits à l’encre. Il vise une femme qui pousse une brouette vers les pendus."
],[choix("Faire glisser la neige du toit sur lui.",'neige',{test:'hab',rate:'tireur'}),choix("Éblouir le tireur avec LUM.",'neige',{cout:1}),choix("Lui passer le couteau entre les côtes.",'tireur')]);
seuil('tireur','combat',["La lame dérape sur une côte. L’homme vous casse le nez d’un coup de tête. Le toit penche et il a des crampons."],[],{combat:{nom:'Arbalétrier du rang',hab:7,end:6,gagne:'neige',fuite:'cour'}});
seuil('neige','aube',[
  "Le corps tombe dans la cour. Ninon ramasse l’arbalète. Vous vous attendez à ce qu’elle l’achève. Elle retire la corde de l’arme et s’en sert pour attacher les poignets du tireur.",
  "— Il va nous aider à les descendre.",
  "Dans son carquois vous trouvez les ordres du jour. Six noms, une heure de décès encore à venir et le plan du moulin. Vous emportez l’ardoise."
],[choix("Suivre le plan.",'moulin')],{f:s=>{prendre('ardoise')(s);s.f.ninon=true;s.f.tireur=true}});
seuil('cour','route',[
  "Deux chiens de traîneau dorment en boule dans le fumier chaud. Une petite piste solitaire traverse la cour jusqu’au bief du moulin. Vous reconnaîtriez cette griffe entre mille."
],[choix("Longer le bief.",'moulin'),choix("Chercher un passage couvert dans les bois.",'blanc')]);
seuil('blanc','danger',[
  "Vous sentez le loup avant de le voir. Une puanteur de viande oubliée dans une cave. Il est blanc, du moins sur le dos. Le reste baigne dans le rouge.",
  "Il traîne un piège dont la chaîne s’enroule autour d’un bouleau. À chaque bond, les dents d’acier lui pénètrent un peu plus dans la cuisse. Votre chemin passe à une longueur de chaîne du tronc."
],[choix("Détendre le ressort avec une perche.",'louve',{test:'hab',rate:'crocs'}),choix("Lire le rayon tracé par la chaîne et approcher à revers.",'louve',{si:metier('Pisteur')}),choix("Attaquer.",'crocs'),choix("Contourner par le marais.",'limon')]);
seuil('crocs','combat',["La chaîne casse. Le loup vous saute à la gorge, le piège bat contre votre genou."],[],{combat:{nom:'Loup blanc blessé',hab:6,end:6,gagne:'fourrure',fuite:'limon'}});
seuil('fourrure','spleen',["Au dernier coup, la bête se vide sur vos bottes. Deux louveteaux gris sortent d’un tronc creux et viennent téter leur mère. Vous nettoyez votre lame dans la neige."],[choix("Suivre le bruit de la roue.",'moulin')]);
seuil('louve','aube',[
  "Les mâchoires s’écartent. La louve s’éloigne sur trois pattes. Deux petits surgissent d’un arbre creux. Elle se couche pour les laisser boire et vous surveille entre ses oreilles.",
  "Du sang a giclé jusque sur vos lunettes. En les essuyant, vous apercevez derrière le bouleau la bouche sombre d’un conduit. Il descend vers le moulin."
],[choix("Ramper dans le conduit.",'grille'),choix("Rester à l’air libre.",'moulin')],{f:{louve:true}});
seuil('limon','ruines',[
  "La première lanterne est plantée dans la poitrine d’un mort. La deuxième aussi. Sous la troisième, une femme respire encore. De la vase entre et sort de sa bouche.",
  "Plus loin, deux hommes en gants blancs poussent une barque sur les roseaux. Ils n’ont pas encore tourné la tête."
],[choix("Tirer la femme hors de l’eau.",'roseaux'),choix("Voler la barque en rasant les joncs.",'barque',{test:'cha',rate:'vase'}),choix("Souffler les mèches et attendre.",'froid')]);
seuil('roseaux','danger',[
  "La hampe passe sous la clavicule. Au moindre mouvement la femme pâlit. « Ils ont pris mon quart de garde. La relève, c’est deux coups courts, un long. » Elle vous confie son sifflet."
],[choix("Immobiliser la hampe et comprimer la plaie.",'veille',{si:metier('Soigneur')}),choix("Casser le manche, la porter à couvert. Perdre 2 Endurance.",'veille',{f:perdre(2)}),choix("Prendre le sifflet et filer.",'moulin')],{f:s=>{prendre('sifflet')(s);s.f.signal=true}});
seuil('veille','nuit',[
  "Vous la hissez dans une cabane de chasse. Elle se nomme Berthe. De sa main valide elle ouvre une trappe sous le poêle. Une odeur de farine vous monte au nez.",
  "« Ils sont six en bas. Si tu trouves mon mari, dis-lui que je garde son côté du lit. »"
],[choix("Descendre sous le poêle.",'grille'),choix("Passer par le chemin de halage.",'moulin')],{f:{berthe:true}});
seuil('barque','route',["Vous dérivez sous le nez des hommes. Au fond de la barque, une ardoise porte six noms. À côté de chacun, le fossoyeur a déjà calculé la longueur des planches."],[choix("Emporter la liste et accoster.",'grille',{f:prendre('ardoise')})]);
seuil('vase','danger',["Un aviron vous fend l’arcade. Le courant vous roule sur les galets et vous recrache à moitié aveugle au pied d’une grille. Vous perdez 3 Endurance."],[choix("Tâter les barreaux.",'grille')],{f:perdre(3)});
seuil('froid','crypte',["La nuit vient d’un seul coup. Les gardes passent. Dans le noir vous comptez les respirations de la femme. À onze elle s’arrête. Vous attendez jusqu’à cent avant de bouger."],[choix("Longer la digue jusqu’au moulin.",'moulin')]);
seuil('moulin','ruines',[
  "La roue tourne à l’envers. Elle remonte l’eau de la rivière pour la déverser dans la cave. Là-dessous, du monde cogne contre le plancher.",
  "Sur la berge opposée, Mia jaillit d’un trou. Elle aboie vers la montagne et s’élance en direction des ruines. Une lumière tremble sous une toile de tente.",
  "Une cloche sonne. Les coups sous vos pieds redoublent."
],[choix("Entrer dans la chambre des vannes.",'vannes'),choix("Descendre au ras de l’eau.",'grille'),choix("Poursuivre Mia en laissant tourner la roue.",'rive',{f:{rang:'perdus'}})],{img:ruines});
seuil('grille','crypte',[
  "Entre les barreaux du moulin une femme tend un bébé de bois sculpté. Vous reculez, saisi. Elle retourne la poupée. Au dos, un dessin de la roue avec une flèche indiquant le frein.",
  "— On est six, crache-t-elle. L’eau nous monte au menton. Le frein est en haut.",
  "Un septième visage flotte derrière elle. Celui-là n’a plus besoin de respirer."
],[choix("Courir à la chambre des vannes.",'vannes'),choix("Faire sauter la serrure avec le goujon.",'plongee',{si:objet('goujon')}),choix("Déverrouiller la grille avec la clé de Jonas.",'plongee',{si:objet('cleVan')}),choix("Appeler le septième visage.",'bouche')],{img:ruines});
seuil('bouche','crypte',[
  "Le mort ouvre la bouche. Votre propre voix en sort. Elle appelle Mia avec ce petit claquement de langue que vous faites depuis qu’elle est chiot.",
  "Une main grise vous empoigne derrière la nuque. Vous avez juste le temps de remplir vos poumons."
],[choix("Vous laisser tirer sous la grille.",'noye'),choix("Lancer FEU contre la paume.",'vannes',{cout:2}),choix("Reprendre votre souffle contre sa bouche ouverte.",'haleine')]);
seuil('haleine','mort',["Vous aspirez dix hivers de rivière. Quand on vide enfin le bief, on vous trouve accroché à la grille. De l’autre côté, quelque chose qui a pris votre voix chante pour les chiens."],[],{mort:true});
seuil('noye','combat',["Au fond de l’eau, votre couteau bute contre du bronze dans la poitrine du mort. Il vous tire vers la roue. Si vous devez fuir, visez le soupirail."],[],{combat:{nom:'Sonneur noyé',hab:8,end:8,gagne:'bronze',fuite:'vannes'}});
seuil('bronze','ruines',["Vous lui arrachez du thorax un battant de cloche gros comme un poing. Les os s’éparpillent comme un fagot délié. Au-dessus de vous les six se pressent contre la grille. Vous êtes du même côté qu’eux."],[choix("Chercher la sortie immergée.",'plongee',{f:prendre('battant')})]);
seuil('plongee','danger',[
  "Dans la cave, sous une arche basse, la rivière sort en bouillonnant. La femme à la poupée vous enroule une chaîne de prisonnier autour de la taille. « Tirez deux fois si ça débouche. On vous suivra. »",
  "Le boyau se divise. À gauche un rai de lumière verte. À droite, les cheveux de votre avant-bras se couchent dans le courant."
],[choix("Suivre le courant à droite.",'six'),choix("Remonter vers la lumière.",'poche'),choix("Éclairer les deux passages avec LUM.",'racines',{cout:1})]);
seuil('racines','ruines',["Des milliers de vers lumineux tapissent une poche de roche à gauche. À droite, entre les racines des aulnes, un poisson remonte de la rivière."],[choix("Passer entre les racines.",'six')]);
seuil('poche','danger',["Vous crevez la surface dans une grotte sans issue. La chaîne se tend. Dans le noir, ils ont pris vos soubresauts pour le signal."],[choix("Plonger au-devant d’eux.",'six',{test:'hab',rate:'cinq'}),choix("Garder la tête dans la dernière poche d’air.",'haleine')]);
seuil('vannes','danger',[
  "Le meunier est cloué au mur par les poignets. Sous ses pieds, deux poignées de chêne. L’une porte un soleil, l’autre une anguille. Le frein pend hors d’atteinte au bout d’une chaîne.",
  "— Le soleil monte, murmure le meunier. L’anguille descend. Pis grouille, je sens plus mes mains.",
  s=>s.f.signal?"Sur le tuyau de cuivre on vous répond. Deux coups brefs, un long.":"Quelqu’un frappe sur le tuyau de cuivre."
],[choix("Abaisser l’anguille pour vider le bief.",'six'),choix("Lever le soleil.",'engrenage'),choix("Bloquer le treuil avec le goujon et déclouer le meunier.",'meunier',{si:objet('goujon')}),choix("Renvoyer le signal des ouvriers.",'treuil',{si:s=>s.f.signal}),choix("Ouvrir la vanne du bas avec la clé.",'treuil',{si:objet('cleVan')})],{img:ruines});
seuil('engrenage','combat',["Le niveau monte. Avec lui, un homme gonflé d’eau dans une soutane. Il descend de la roue sur les coudes. Une cloche bat dans sa poitrine."],[],{combat:{nom:'Sonneur du bief',hab:7,end:6,gagne:'frein',fuite:'rive'}});
seuil('frein','danger',["Vous avez son battant dans la main. Il vibre encore. Le meunier hurle de tirer le frein. La chaîne est à portée si vous sautez."],[choix("Sauter.",'six',{test:'hab',rate:'cinq'}),choix("Enrouler votre veste autour de la roue. Perdre 2 Endurance.",'cinq',{f:perdre(2)})],{f:prendre('battant')});
seuil('treuil','route',["La trappe de décharge s’ouvre. Les prisonniers se hissent jusqu’à vous. Ensemble, vous pouvez arrêter la roue. Le meunier supplie qu’on le détache avant que ses bras lâchent."],[choix("Prendre sur vous le poids du frein. Perdre 2 Endurance.",'meunier',{f:perdre(2)}),choix("Couper les clous à ras avec la pince du moulin.",'meunier',{si:metier('Charpentier')}),choix("Évacuer les six immédiatement.",'six')]);
seuil('meunier','aube',["Le meunier s’effondre dans vos bras. Avant de perdre connaissance, il vous met en garde. « Les morts, on les a mis dans le bronze quand on a coulé la cloche. Ils savent parler avec la voix de ceux qu’on aime. »"],[choix("Gagner la berge avec les rescapés.",'six')],{f:{meunier:true}});
seuil('six','aube',[
  "Vous les comptez en les tirant sur la berge. Au sixième, vos jambes cèdent. La femme à la poupée se penche sur vous. « On va vous compter aussi, si ça vous dérange pas. Sept. »",
  s=>s.f.berthe?"Un grand maigre pleure en apprenant que Berthe est vivante. Il file vers la cabane, pieds nus.":"Un grand maigre demande si quelqu’un a vu sa femme. Elle prenait le quart aux lanternes.",
  "La femme s’appelle Rose. Elle taille des jouets. L’Empereur a vendu leur rang pour en faire un lac. Au registre, ils sont déjà morts."
],[choix("Chercher une preuve avant de partir.",'registre',{si:s=>!objet('ardoise')(s)}),choix("Aider Rose à cacher les siens.",'refuge'),choix("Retrouver Mia.",'rive')],{f:{rang:'six'}});
seuil('cinq','spleen',[
  "Vous ramenez cinq personnes sur la berge. De la sixième il ne reste qu’une poupée de bois qui tourne dans le remous. « Elle s’appelait Rose », dit un homme. Il attend que vous répétiez son nom.",
  "Vous le répétez."
],[choix("Remonter au bureau du moulin.",'registre'),choix("Gagner les ruines.",'rive')],{f:{rang:'cinq'}});
seuil('registre','danger',["La porte du bureau grince. Un homme en chemise est en train de brûler les actes de décès. Une ardoise gravée de six noms attend son tour sur ses genoux."],[choix("Lui faire croire que les soldats arrivent avec BAS.",'preuve',{cout:2}),choix("Bondir sur lui.",'preuve',{test:'hab',rate:'braises'}),choix("Le laisser finir et suivre Mia.",'rive')]);
seuil('preuve','sort',["Il s’enfuit par la fenêtre, les fesses à l’air. Sur la liste, le sceau de la cour est encore mou. Vous enveloppez l’ardoise dans sa chemise."],[choix("Remonter vers les ruines.",'rive',{f:prendre('ardoise')})]);
seuil('braises','danger',["Il vous jette le brasero au visage et s’enfuit avec la liste. La laine de votre col brûle. Vous roulez dans la vase. Perdez 2 Endurance."],[choix("Repartir avant son retour.",'rive')],{f:perdre(2)});
seuil('refuge','nuit',["Dans un four à charbon vide, vous partagez le peu qui reste. Rose taille un museau à une chute de merisier. Deux oreilles, une griffe de travers. Vous reconnaissez Mia. « Elle a jappé jusqu’à ce que vous arriviez. »"],[choix("Laisser les survivants dormir.",'rive')],{f:{refuge:true}});
seuil('rive','nuit',[
  s=>!s.f.rang||s.f.rang==='perdus'?"Derrière vous la roue s’immobilise. Les coups ont cessé.":"Derrière vous quelqu’un entonne une chanson à répondre. Une deuxième voix prend le refrain.",
  "En sortant du bois, vous vous arrêtez. Au fond de chaque empreinte de Mia, dans un doigt d’eau boueuse, le ciel du nord déplie un ruban vert. Vous marchez sur une aurore boréale.",
  "Une chienne aboie de l’autre côté des ruines. Tout près, quelqu’un soulève la toile d’une tente."
],[choix("Écarter les branches.",'tente')],{img:ruines,f:s=>{s.f.rang ||= 'perdus'}});

// Les décisions de la première journée resurgissent une saison plus tard.
message.scenes.debut.texte.unshift(s=>({
  six:"Depuis ce jour, six personnes vivent cachées dans le bois. Le dimanche, sur le pas de votre porte, Rose dépose un animal de bois. Vous en avez une famille entière sur le manteau du poêle.",
  cinq:"Vous avez appris à Mia à rapporter vos gants. Un matin elle vous a rapporté la poupée de Rose. Depuis elle sèche au-dessus du poêle.",
  perdus:"À la première gelée on a sorti six corps du bief. Le dimanche suivant six maisons du rang ont été vendues pour le prix de leur bois."
})[s.f.rang]);
route.scenes.debut.choix.push(choix("Suivre le traîneau qui monte du rang des Aulnes.",'convoi',{si:s=>!!s.f.rang}));
const col=(id,air,texte,options,extra)=>page(route,id,air,texte,options,extra);
col('convoi','danger',[
  "Le traîneau transporte des madriers, des chaînes et un homme enfermé dans une cage à cochons. Mia va droit à lui. Il lui lèche la patte à travers les barreaux. Vous avez bien vu. Vous mettez un instant à comprendre.",
  "— Ils m’ont fermé la bouche, dit-il avec votre voix.",
  "Sur la route, le conducteur s’arrête pour pisser. À sa ceinture pend un trousseau de clés."
],[choix("Examiner le prisonnier.",'langue'),choix("Voler les clés.",'trousseau',{test:'hab',rate:'conducteur'}),choix("Rester en arrière avec Brindille.",'boiter')]);
col('langue','crypte',[
  "La bouche est cousue de fil de cuivre. Entre deux points de suture brille le minuscule pavillon d’une cloche. Le son vient de là.",
  s=>s.f.meunier?"Le meunier vous avait prévenu. Vous voyez le fil qui relie la cloche au siège du conducteur.":"La voix de votre mère vous demande de défaire les coutures. Elle prononce le petit nom qu’elle vous donnait quand vous étiez malade."
],[choix("Sectionner le fil de commande.",'trousseau',{si:s=>s.f.meunier||metier('Soigneur')(s)}),choix("Faire fondre le cuivre avec FEU.",'brulure',{cout:2}),choix("Alerter le conducteur.",'conducteur')]);
col('brulure','spleen',["L’homme a un spasme terrible quand le cuivre lui traverse la lèvre. Son cri est tout ce qu’il lui reste à lui. Le conducteur se retourne."],[choix("Dégainer.",'conducteur')]);
col('conducteur','combat',["Le conducteur remonte son pantalon d’une main et fait tourner de l’autre une chaîne terminée par une boule de fonte."],[],{combat:{nom:'Charretier de la cour',hab:8,end:6,gagne:'trousseau',fuite:'boiter'}});
col('trousseau','ruines',[
  "Vous ouvrez la cage. Le prisonnier trace dans la neige le dessin d’une cloche, puis celui d’un village englouti. Un trait joint le battant au toit de chaque maison.",
  "Sur le siège vous trouvez un ordre de mise en eau du rang. Le jour où la sorcière quittera la montagne, à l’aube. Le prisonnier désigne les madriers. De quoi consolider le barrage, ou le faire sauter."
],[choix("Dérober le plan de la galerie de mine.",'planMine'),choix("Scier les madriers aux points d’appui.",'sabotage',{si:metier('Charpentier')}),choix("Conduire le prisonnier à la forge.",'forge',{f:{temoin:true}})]);
col('planMine','route',["Vous retenez les trois repères. Le puits sous la dalle, la salle des poulies, le déversoir. L’homme s’enfuit dans le bois. Mia lui emboîte le pas jusqu’au premier lacet et revient en courant."],[choix("Ramener Brindille au forgeron.",'forge'),choix("Gagner le lac.",'lac')],{f:{planMine:true}});
col('sabotage','route',["Vous coupez jusqu’au cœur du bois. Une fine couche de poix cache le trait de scie. Sous la poussée de l’eau, ces pièces vont céder les premières."],[choix("Rejoindre la forge.",'forge')],{f:{sabotage:true}});
// Deux haltes intimes. Les sorties ordinaires restent disponibles.
source.scenes.bain.choix.push(choix("« J’ai envie de prendre mon temps avec toi. »",'lente'));
page(source,'lente','source',[
  "— Bon. Commence par enlever tes maudites bottes.",
  "La première reste prise. Vous manquez de tomber à la renverse et elle vous rattrape par la chemise. Vous riez encore quand elle vous embrasse. Au deuxième baiser, vous avez oublié ce qui était drôle.",
  "Elle vous défait un bouton, puis passe votre main dans son dos. Sa peau est chaude au-dessus de l’eau. Elle vous attire contre elle jusqu’à ce que vous sentiez son cœur battre contre le vôtre.",
  "— J’ai eu peur le jour où t’es arrivé, souffle-t-elle. Cette voix-là t’appelait avec ma bouche. J’étais toute seule dans ma tente pis je m’entendais dehors."
],[choix("« Ce soir je veux entendre ta vraie voix. »",'vraieVoix'),choix("Lui proposer de rester là, enlacés.",'silence')],{lampe:true});
page(source,'vraieVoix','flavie',[
  "— Approche encore.",
  "Sa voix déraille sur le dernier mot. Elle en rougit. C’est la première fois que vous la voyez perdre contenance, et ce petit accident vous donne un désir fou de la connaître jusque dans ses maladresses.",
  "Vous l’embrassez au creux du cou. Ses doigts se ferment dans vos cheveux. Elle vous fait relever la tête.",
  "— Là. Regarde-moi quand tu fais ça."
],[choix("Soutenir son regard et la laisser vous guider.",'vapeur'),choix("Ralentir et écouter tomber la neige.",'silence')],{lampe:true});
page(source,'silence','nuit',[
  "Vous lui dites que vous aimeriez bien rester comme ça. Elle pose le menton sur votre épaule. Vous sentez son sourire contre votre joue.",
  "Un long moment passe. Lorsqu’elle commence à chanter tout bas, vous sentez la chanson dans vos côtes avant de l’entendre."
],[choix("Lever les yeux vers la nuit.",'f_etoiles')],{lampe:true});
nuit.scenes.dalle.choix.push(choix("Dégager le puits à côté de la dalle.",'puits'));
nuit.scenes.serrer.choix.push(choix("Explorer le revers de la cloche avec Maëlle.",'puits'));
const mine=(id,air,texte,options,extra)=>page(nuit,id,air,texte,options,{img:ruines,...extra});
mine('puits','ruines',[
  "Un puits de service se cache entre le mur de la cathédrale et la roche. Sur les barreaux de l’échelle, des traces de graisse fraîche. Maëlle ôte ses mitaines avec les dents.",
  s=>s.f.planMine?"Sur le plan du convoi une flèche indique un raccourci derrière le troisième barreau.":"Une bouffée d’air chaud monte des profondeurs. Ça sent la laine brûlée.",
  "Vous laissez Mia monter la garde."
],[choix("Descendre jusqu’au fond.",'poulies'),choix("Faire pivoter le troisième barreau.",'deversoir',{si:s=>s.f.planMine}),choix("Remonter avec Maëlle.",'grimper')]);
mine('poulies','crypte',[
  "Six cordes en cheveux tressés descendent dans six trous. Au milieu de la pièce, une chaise de barbier. Maëlle trouve dans le tiroir un paquet de mèches blanches. Elle en porte une à sa tempe. Même longueur, même cassure.",
  "— J’avais dix-neuf ans. Ils m’ont dit que ça servirait à faire des cordes de violon.",
  "La chaise pivote. Un homme sans paupières vous présente un rasoir ouvert."
],[choix("Offrir une boucle de vos cheveux.",'boucle'),choix("Renverser la chaise.",'barbier'),choix("Faire sonner le bronze du noyé.",'accord',{si:objet('battant')})]);
mine('barbier','combat',["Il a le poignet d’un homme de métier. Vous sentez un filet chaud vous couler dans le col avant même de voir bouger sa main."],[],{combat:{nom:'Barbier du roi mort',hab:8,end:8,gagne:'deversoir',fuite:'grimper'}});
mine('boucle','spleen',["Il rase un rond au-dessus de votre oreille. En bas dans la vallée, tous les chiens se mettent à hurler votre nom. Votre Chance baisse de 1. Maëlle ouvre la porte pendant qu’il range sa récolte."],[choix("La suivre dans la galerie.",'deversoir')],{f:s=>{s.f.cha=Math.max(0,s.f.cha-1);s.f.voixVolee=true}});
mine('accord','ruines',["La note de bronze fait sauter les points de couture de son visage. Il se couvre les yeux. Maëlle ramasse la mèche blanche et la brûle à votre lampe. Sous vos pieds un verrou coulisse."],[choix("Descendre au déversoir.",'deversoir')],{f:{accord:true}});
mine('deversoir','danger',[
  "Une maquette du rang occupe le sol. L’eau entre par une bouche de pierre. Deux rigoles sèches en sortent, l’une vers les petites maisons, l’autre vers une carrière abandonnée.",
  "Trois clavettes retiennent la porte de la carrière. Sur chacune, une gravure. Une graine, une lame, un arbre. Au mur le contremaître a griffonné la consigne du chantier.",
  "« Ce qui dort. Ce qui grandit. Ce qui abat. »"
],[choix("Graine, arbre, lame.",'carriere'),choix("Lame, graine, arbre.",'jet'),choix("Arbre, lame, graine.",'jet'),choix("Remonter sans toucher au mécanisme.",'grimper')]);
mine('jet','danger',["Un jet de vapeur vous décolle la peau de l’avant-bras. Vous perdez 3 Endurance. Maëlle arrache votre manche avant que la laine colle à la chair. La porte s’est soudée."],[choix("Revenir à l’air libre.",'grimper')],{f:perdre(3)});
mine('carriere','aube',[
  "Un filet d’eau contourne les maisons. Vous entendez dans la roche le même mouvement, énorme, à l’échelle de la montagne. Vous venez d’ouvrir un chemin à la rivière.",
  "En remontant, Maëlle vous entraîne dans la guérite du veilleur. Elle referme la porte du talon. « J’ai les jambes qui tremblent. Attends un peu. »"
],[choix("Vous asseoir avec elle sur le vieux banc.",'guerite'),choix("Lui laisser le temps de reprendre son souffle puis sortir.",'grimper')],{f:{carriere:true}});
mine('guerite','flavie',[
  "Elle dépose vos lunettes sur le rebord de la fenêtre. Le givre fait de la lune une grande tache de lait sur son visage. Vous distinguez à peine ses traits. Vous connaissez pourtant le petit pli que fait sa bouche juste avant de vous défier.",
  "— Dis-moi quelque chose que tu voudrais pis que t’oses pas demander.",
  "Vous le lui dites à l’oreille. Elle reste silencieuse assez longtemps pour que vous regrettiez d’avoir parlé. Puis le verrou glisse dans votre dos."
],[choix("« T’en as envie, toi aussi ? »",'verrou'),choix("« Viens. J’ai besoin d’air. »",'grimper')],{lampe:true,img:'flavie'});
mine('verrou','nuit',[
  "— Depuis que tu m’as prise par la main dehors.",
  "Elle vous prend par la ceinture et vous ramène sur le banc. Sa bouche a le goût du sel. Chaque fois que vous essayez de reprendre votre souffle, elle dépose un baiser un peu plus bas dans votre cou, jusqu’à vous arracher un rire étouffé.",
  "Bien plus tard, vous cherchez vos lunettes à tâtons. Elle a dessiné deux petits personnages dans la buée. L’un des deux porte des bottes énormes. Vous lui ajoutez des lunettes.",
  "Elle efface le dessin de la manche avant d’ouvrir. Le froid vous saisit tous les deux."
],[choix("Rejoindre Mia et gagner la corniche.",'grimper')],{lampe:true,img:'flavie',f:{guerite:true}});

tempete.scenes.debut.choix.push(choix("Répondre à la voix avec le signal des ouvriers.",'appel',{si:s=>s.f.signal}),
  choix("Suivre la louve blanche sur trois pattes.",'meneuse',{si:s=>s.f.louve}));
page(tempete,'appel','tempete',[
  "Deux coups courts, un long. Quelque chose répond sous la neige. Vous recommencez. Le sol s’ouvre sous vos bottes et vous tombez dans un traîneau plein de paille gelée.",
  s=>s.f.berthe?"Berthe écarte votre capuchon. « On est quittes. Monte, j’ai vu ta chienne. »":"Un homme vous tend les guides. « C’est toi le nouveau du quart ? » Dans son dos vous apercevez le foulard de Mia."
],[choix("Bondir vers le foulard.",'attelage'),choix("Remonter chercher Maëlle.",'ensemble')]);
page(tempete,'meneuse','nuit',["La louve avance par petits sauts. À côté d’elle deux grands jeunes marchent dans ses traces. Ils vous laissent passer entre eux. Dans le creux d’un talus, Mia essaie de dégager sa patte d’un collet."],[choix("Trancher le lacet et repartir avec Mia.",'trouvee',{f:{secoursLouve:true}})]);
page(tempete,'attelage','danger',["Le foulard est noué à un piège. Un lacet de cuivre file sous le traîneau. Vous entendez Mia gratter de l’autre côté."],[choix("Défaire le lacet à rebours.",'trouvee',{si:metier('Pisteur')}),choix("Soulever le patin. Perdre 2 Endurance.",'trouvee',{f:perdre(2)}),choix("Chauffer le nœud avec FEU.",'trouvee',{cout:1})]);
// Une résolution indépendante du choix amoureux et des sept niveaux de la Citadelle.
aube.debut='barrage';
const fin=(id,air,texte,options,extra)=>page(aube,id,air,texte,options,{img:'img/zones/CIT038.webp',...extra});
fin('barrage','danger',[
  "Juste avant le jour, on cogne à la toile. Vous enfilez vos bottes. Maëlle dort encore. Sur le seuil, un homme tient une lanterne sous son manteau.",
  s=>s.f.jonas==='sauf'?"Jonas. Il tient debout sur une jambe de bois. « Ça y est. Ils ouvrent les vannes. »":"Un cantonnier du rang. « Ils ouvrent les vannes. Aide-nous, pour l’amour du ciel. »",
  s=>s.f.rang==='six'?"En contrebas Rose court d’une maison à l’autre, un drap blanc à la main.":"Dans le rang des Aulnes, les fenêtres s’allument une à une.",
  "Une première lame noire traverse le chemin. Vous avez le temps de gagner la tour de commande ou de descendre chez les habitants."
],[choix("Courir à la tour.",'tour'),choix("Évacuer le rang.",'barques'),choix("Donner l’alerte puis retourner auprès de Maëlle.",'fuiteEau'),choix("Diriger la crue vers la carrière ouverte cette nuit.",'detour',{si:s=>s.f.carriere})]);
fin('tour','crypte',[
  "La tour est vide. Au centre d’une mare de sang, un homme en gants blancs a laissé deux mains tranchées, encore crispées sur le volant. Le câble tendu au-dessus du vide chante comme une corde de violon.",
  s=>s.f.voixVolee?"Votre propre rire sort des poulies. Le barbier a travaillé vite.":"Un souffle d’orgue traverse les tuyaux du barrage.",
  "Quelqu’un a verrouillé le frein avec un cadenas de cuivre."
],[choix("Engager la clé de Jonas.",'volant',{si:objet('cleVan')}),choix("Attirer la foudre avec ZAP.",'volant',{cout:2}),choix("Faire vibrer le battant contre le cuivre.",'retourSon',{si:objet('battant')}),choix("Passer sur le câble pour atteindre le contrepoids.",'poids',{test:'hab',rate:'chuteEau'})]);
fin('retourSon','ruines',[
  "Le cadenas tombe. Dans les tuyaux, les voix se séparent. Pendant un instant, vous les entendez toutes. Il y a même une femme qui demande qu’on rapporte sa robe à sa sœur.",
  "Le bronze se fend dans votre main. Enfin la montagne se tait."
],[choix("Saisir le volant.",'volant')],{f:s=>{s.f.sac.battant--;s.f.silence=true}});
fin('poids','danger',["À califourchon sur le contrepoids, vous voyez le rang tout entier entre vos jambes. Il suffit de faire sauter la goupille. Il faut seulement trouver où vous accrocherez vos mains ensuite."],[choix("Passer la ceinture autour du câble, puis frapper.",'sauves'),choix("Vous laisser tomber avec le poids.",'chuteEau')]);
fin('chuteEau','tempete',["L’eau vous plaque contre une herse. Une côte cède. Vous perdez 3 Endurance. Au ras de vos lèvres une perche vous cherche."],[choix("La saisir.",'evacues',{test:'cha',rate:'fond'}),choix("Appeler les gens que vous avez cachés au four.",'evacues',{si:s=>s.f.refuge})],{f:perdre(3)});
fin('fond','mort',["La perche vous passe entre les doigts. Vous la voyez fouiller longtemps la surface, par en dessous. Du soleil traverse l’eau. C’est déjà le matin."],[],{mort:true});
fin('volant','danger',[
  "Le volant tourne d’un quart, puis se bloque. La pression vous soulève les talons. Dans le chemin en contrebas, une file de gens gravit la pente.",
  s=>s.f.rang==='six'?"Rose vous aperçoit. Elle lâche son baluchon et se met à courir vers la tour.":"Il vous faudrait une seconde paire de bras."
],[choix("Tenir jusqu’à l’arrivée de Rose.",'sauves',{si:s=>s.f.rang==='six'}),choix("Couper les derniers appuis que vous avez sciés.",'sauves',{si:s=>s.f.sabotage}),choix("Jeter tout votre poids sur le frein. Perdre 4 Endurance.",'sauves',{f:perdre(4)}),choix("Lâcher et courir aider les derniers.",'barques')]);
fin('detour','aube',["Vous ouvrez la dérivation. Le bruit est si grand que vous cessez de l’entendre. Dans le fond de la carrière, les vieilles grues se couchent comme de l’herbe. La dernière vague vient mourir dans le potager du bedeau."],[choix("Descendre au rang.",'sauves')]);
fin('barques','tempete',[
  "Deux chaloupes pour vingt-trois personnes. Un vieux tient dans ses bras une horloge plus grande que lui. Sa femme tente de lui faire lâcher prise. « C’est lui qui l’a faite », vous dit-elle comme si ça expliquait tout.",
  "À vingt pas, l’eau lèche déjà les fenêtres du rez-de-chaussée."
],[choix("Assembler un radeau avec les portes.",'evacues',{si:metier('Charpentier')}),choix("Réquisitionner la barque de Berthe.",'evacues',{si:s=>s.f.berthe}),choix("Attacher les barques et nager à côté. Perdre 2 Endurance.",'evacues',{f:perdre(2)}),choix("Faire deux voyages.",'seconde')]);
fin('seconde','danger',["Au retour la maison a disparu. Dans le courant, vous entendez sonner six heures. Le vieux flotte sur le coffre de son horloge, sa femme accrochée à son col."],[choix("Ramer de toutes vos forces.",'evacues',{test:'hab',rate:'fuiteEau'}),choix("Leur jeter la corde du sac.",'evacues',{si:objet('corde')})]);
fin('sauves','aube',["Le courant baisse. Une petite fille, assise sur les épaules de son père, voit la première le toit de l’école se dégager. Elle se met à pleurer. Elle avait compté sur le déluge pour lui épargner une dictée."],[choix("Prendre le sentier des ruines.",'courRoyale')],{f:{crue:'sauf'}});
fin('evacues','spleen',["Sur la butte vous recomptez les habitants. Vingt-trois. Le dernier monte avec une horloge qui perd de l’eau par les aiguilles. Il vous demande où il va la mettre. En bas on voit encore le haut des cheminées."],[choix("Revenir à la tente.",'courRoyale')],{f:{crue:'exil'}});
fin('fuiteEau','spleen',["Le rang disparaît dans une eau couleur de thé. Vous criez jusqu’à ne plus avoir de voix. Sur la rive d’en face des gens vous répondent. Il en manque. Vous n’arrivez pas à vous décider à les compter."],[choix("Remonter au campement.",'courRoyale')],{f:{crue:'lac'}});
fin('courRoyale','route',[
  "À mi-pente, un greffier de la cour sèche ses bottes près d’un brasero. À la vue des survivants il referme son registre. « Aucun habitant dans ce rang. J’ai les certificats. »",
  s=>s.f.ninon?"Ninon des Trois Veuves se glisse à côté de vous. « Si tu le tiens, je lui fais manger son livre. »":"Il glisse le livre sous son manteau."
],[choix("Confronter sa signature aux six noms gravés sur l’ardoise.",'aveu',{si:objet('ardoise')}),choix("Appeler l’homme conduit à la forge.",'aveu',{si:s=>s.f.temoin}),choix("Faire témoigner Ninon devant ses voisins.",'aveu',{si:s=>s.f.ninon}),choix("Prendre le registre de force.",'gardeRang'),choix("Garder le peu de forces qui vous reste pour Maëlle.",'debut')]);
fin('gardeRang','combat',["Sous la pelisse, le greffier porte une cotte de mailles. Il dégaine une longue dague de percepteur et vous l’enfonce dans la manche. « La cour vous remercie de votre contribution. »"],[],{combat:{nom:'Greffier des eaux',hab:9,end:6,gagne:'aveu',fuite:'debut'}});
fin('aveu','village',[
  "Le greffier finit par ouvrir le registre devant tout le monde. Sous chaque acte, il a touché trois sous par mort. Un peu moins que le prix d’une bonne paire de bas.",
  "Vous lui faites écrire les noms des vivants. Une vieille lui reprend la plume, ajoute un accent à son nom et souffle sur l’encre.",
  "Quand vous rentrez sous la toile, Maëlle commence à remuer. Vous vous glissez sous les couvertures pour grappiller les dernières minutes de la nuit."
],[choix("Attendre l’aube.",'debut')],{f:{registreSauve:true}});
const avant=L.epilogue;
L.epilogue=s=>{
  const suite=({sauf:"Au printemps les aulnes ont refleuri. Sur chaque porte du rang, quelqu’un a peint la patte d’une chienne.",exil:"Les vingt-trois ont rebâti sur la butte. On entend l’horloge du vieux jusqu’aux ruines.",lac:"Par temps calme, on aperçoit encore la route des Aulnes au fond du lac."})[s.f.crue];
  if(!suite)return avant(s);
  return [avant(s),suite,s.f.registreSauve?"À la cour, il a fallu rayer les morts qui se présentaient en personne pour réclamer leur terre.":"Dans les livres de la cour, le rang reste inhabité.",s.f.silence?"Depuis ce matin-là, Mia ne répond plus qu’à votre voix.":""].join(' ');
};
})(window.LIVRE_FALARDEAU,LIVRE_MUSIQUE);
