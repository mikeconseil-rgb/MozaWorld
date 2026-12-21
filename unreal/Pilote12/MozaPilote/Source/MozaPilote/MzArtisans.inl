// Métiers des douze quartiers. Un corps et des membres articulés dans le
// repère du métier. Aucun réassemblage du maillage pendant la marche.
namespace Village
{
const FName Marque(TEXT("MzArtisan"));
const FName Navette(TEXT("MzPorteurLoge"));
const FVector X(1,0,0),Y(0,1,0),Z(0,0,1);
const FColor Encre(27,23,39), Cuir(96,49,34), Or(230,164,64), Lin(238,212,155);

static UProceduralMeshComponent* Monter(AMzZone& Zone,USceneComponent* Parent,UMaterialInterface* Matiere,FAtelier& A)
{
 auto* M=NewObject<UProceduralMeshComponent>(&Zone);
 M->SetupAttachment(Parent);
 M->SetCanEverAffectNavigation(false);
 M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 M->SetMaterial(0,Matiere);
 M->SetCullDistance(10500.f);
 TArray<FVector2D> UV;
 UV.Reserve(A.Points.Num());
 for(int I=0;I<A.Points.Num();++I){
  const FVector Q=A.Points[I]*.01;
  // Projection par face : la fibre suit la manche et les surfaces
  // horizontales conservent deux axes de texture indépendants.
  const FVector N=A.Normales[I].GetAbs();
  const FVector2D Plan=N.Z>FMath::Max(N.X,N.Y)?FVector2D(Q.X,Q.Y):
   FVector2D(N.X>N.Y?Q.Y:Q.X,Q.Z);
  UV.Add(Plan);
  FColor& C=A.Couleurs[I];
  if(C.A<=10)continue;
  C.A=C==Or?3:C==Cuir?1:C==FColor(65,222,235)?4:5;
  if(C.A==5)UV.Last()=FVector2D(.76*Plan.X+.58*Plan.Y,.76*Plan.Y-.58*Plan.X);
 }
 M->CreateMeshSection(0,A.Points,A.Indices,A.Normales,UV,A.Couleurs,TArray<FProcMeshTangent>(),false);
 M->RegisterComponent();
 return M;
}

// Le visage regarde vers -Y. Les manches et les outils partagent le pivot
// des épaules. La charge d'un porteur reste à niveau pendant son trajet.
static void Costume(FAtelier& Corps,FAtelier& Tete,FAtelier& Paire,FAtelier* Jambes,FAtelier& Haut,FAtelier* Bottes,FAtelier* Pieds,const FString& K,int Rang,bool Tirage,bool Habitue=false,FAtelier* SecondBras=nullptr,FAtelier* SecondeManche=nullptr)
{
 const bool Vent=K==TEXT("Vent"),Gel=K==TEXT("Glace"),Jardin=K==TEXT("Sève");
 FColor Drap=Vent?FColor(104,62,138):Gel?FColor(46,89,144):Jardin?FColor(37,107,72):
  K==TEXT("Feu")?FColor(161,44,32):K==TEXT("Eau")?FColor(29,105,126):FColor(119,65,83);
 const FColor Tresse=Vent?FColor(237,181,105):Gel?FColor(172,228,229):Jardin?FColor(203,208,73):Or;
 const FColor Peau=Rang%2?FColor(224,148,94,8):FColor(235,178,121,8);
 // Les doublures claires séparent les silhouettes des façades de glace.
 if(Rang==2||Rang==5){
  if(Gel)Drap=Rang==2?FColor(161,198,208,5):FColor(91,86,144,5);
  else if(K==TEXT("Eau"))Drap=Rang==2?FColor(60,153,150,5):FColor(166,77,45,5);
 }
 if(Rang==4||Rang==6)Drap=FColor(Drap.R*.62,Drap.G*.63,Drap.B*.73);
 if(Habitue&&K==TEXT("Feu")&&Rang==5)Drap=FColor(61,105,92,5);
 const FColor Peausserie(100,47,31,9);
 const bool Marin=K==TEXT("Eau"),Fer=K==TEXT("Feu");
 // Au tirage de Givrecloche, le voyageur porte la laine de route.
 // Le marchand garde la couleur du comptoir et le tablier de métier.
 if(Tirage&&Rang==4){
  Drap=Gel?FColor(125,65,104,5):FColor(47,94,85,5);
  const FColor Bande=Gel?FColor(218,145,67,5):FColor(217,89,46,5);
  const FVector Nuque=Z*1.416+Y*.036;
  Corps.Tige(Nuque-Z*.061,Nuque+Z*.076,.367,.313,Bande,16);
  for(int S:{-1,1}){
   const FVector Noeud=Nuque+Y*.241+X*S*.069;
   const FVector Pointe=Z*(S>0?.91:1.06)+Y*.489+X*S*.147;
   Corps.Tenture(Noeud,Pointe,X*.102,Y*.067,Bande,8);
   Corps.Tenture(Pointe+Z*.028,Pointe,X*.102,Y*.009,Lin,3);
  }
  if(Gel){
   Tete.Amande(Z*2.047+Y*.04,Z*2.224+Y*.123,.093,.098,0,Bande,10);
  }else{
   Tete.Tige(Z*1.839,Z*1.884,.366,.362,Bande,16);
  }
 }
 if(Tirage&&Rang==1){
  // Le cuir enveloppe les hanches, ses coutures suivent la coupe en biais.
  const FColor CuirFoire=Gel?FColor(139,72,39,9):FColor(64,43,48,9);
  for(int S:{-1,1}){
   FVector HautPan=-Y*.291+Z*1.091+X*S*.117;
   FVector BasPan=-Y*.344+Z*.517+X*S*.122;
   for(int J=1;J<=5;++J){
    const double A=J*.296;
    const FVector Suivant=Z*1.091+X*S*(.117+.179*FMath::Sin(A))-Y*(.291*FMath::Cos(A));
    const FVector Ourlet=Z*(.517+.137*A)+X*S*(.122+.239*FMath::Sin(A))-Y*.344*FMath::Cos(A);
    // Une seule arête entre deux pans, du ceinturon à l'ourlet.
    FVector A0=HautPan,B0=Suivant;
    for(int Pli=1;Pli<=5;++Pli){
     const double U=Pli*.2;
     const FVector Bombement=X*S*(.096*U*(1.-U));
     const FVector A1=HautPan+(BasPan-HautPan)*U+Bombement;
     const FVector B1=Suivant+(Ourlet-Suivant)*U+Bombement;
     Corps.Face(A0,A1,B0,CuirFoire); Corps.Face(B0,A1,B1,CuirFoire);
     Corps.Face(A0,B0,A1,CuirFoire); Corps.Face(B0,B1,A1,CuirFoire);
     A0=A1; B0=B1;
    }
    Corps.Tige(BasPan,Ourlet,.014,.014,Tresse,5);
    HautPan=Suivant; BasPan=Ourlet;
   }
   const FVector Poche=X*S*.342-Y*.103+Z*.88;
   Corps.Dalle(Poche,X*.04,Y*.093,Z*.104,CuirFoire);
   Corps.Dalle(Poche+Z*.064,X*.049,Y*.101,Z*.037,Peausserie);
   Corps.Tige(Poche+X*S*.046+Z*.049,Poche+X*S*.061+Z*.049,.022,.017,Or,8);
  }
  if(Gel){
   // Trois anches de laiton sur le bord du bonnet de l'accordeur.
   for(int J=-1;J<=1;++J){
    const FVector Pivot=Z*1.788+X*.205+Y*(J*.058);
    Tete.Tige(Pivot,Pivot+Z*(.218-.057*J)+Y*.05,.027,.021,Or,8);
   }
  }
 }
 const double Bas=Rang==4?(Marin?.62:Fer?.54:.46):Gel?.57:.73;
 if(Rang==4){
  // Une silhouette de voyage propre à chaque peuple.
  if(Marin){
   Tete.Tige(Z*1.81,Z*1.92,.326,.296,Lin,14);
   Tete.Tige(Z*1.91,Z*2.06+Y*.108,.315,.205,Drap,14);
   Tete.Tige(Z*2.05+Y*.108,Z*2.06+Y*.108,.218,.212,Drap,14);
   for(int S:{-1,1})Tete.Tenture(Z*1.86+Y*.255,Z*1.33+X*S*.35+Y*.55,X*.09,Y*.13,Lin,8);
  }else if(Fer){
   Tete.Tige(Z*1.79,Z*1.88,.278,.275,Peausserie,14);
   Tete.Tige(Z*1.87,Z*2.015,.274,.163,FColor(103,114,130,10),12);
   Tete.Tige(Z*2.01,Z*2.039,.17,.12,Or,12);
   for(int S:{-1,1})Tete.Tige(Z*1.81+X*S*.229,Z*1.58+X*S*.24,.067,.057,Or,8);
  }else if(Vent){
   Tete.Tige(Z*1.8,Z*1.84,.456,.449,Tresse,16);
   Tete.Tige(Z*1.84,Z*2.23+Y*.14,.446,.032,Drap,16);
   Tete.Tige(Z*1.85,Z*1.91+Y*.025,.439,.38,Lin,16);
   Tete.Amande(Z*2.21+Y*.139,Z*2.35+Y*.22,.045,.051,0,Or,7);
  }else if(Gel){
   Tete.Tige(Z*1.79,Z*1.94,.312,.326,Lin,14);
   Tete.Tige(Z*1.93,Z*2.1,.296,.127,Drap,12);
  }else if(Jardin){
   for(int J=0;J<9;++J){
    const double A=J*.698;
    const FVector U=X*FMath::Cos(A)+Y*FMath::Sin(A);
    Tete.Feuille(Z*1.76+U*.18,Z*(2.07+.08*(J%2))+U*.38,
      FVector(-U.Y,U.X,0.)*.148,U*.065,J%2?Drap:Tresse);
   }
  }else{
   Tete.Tige(Z*1.8,Z*1.85,.35,.341,Peausserie,8);
   Tete.Tige(Z*1.85,Z*2.02,.271,.244,Drap,8);
   Tete.Tige(Z*2.02,Z*2.06,.251,.255,Or,8);
  }
  Corps.Tige(Z*1.25,Z*1.46,.38,.24,Marin?Lin:Tresse,12);
  // La cape du voyageur descend derrière les coudes. Deux pans
  // fendus et une agrafe de métal la distinguent du tablier.
  for(int S:{-1,1}){
   const FVector A=Z*1.38+X*(S*.142)+Y*.17;
   const FVector B=Z*(Fer?.94:Marin?.72:S>0?.48:.61)+X*(S*.217)+Y*(Fer?.32:.395);
   // Lisière retournée sur le flanc, visible aussi de profil.
   for(int J=0;J<5;++J){
    const double u=J*.2;
    auto Plis=[&](double L){
     return X*(S*(L-.5)*.355)+Y*(.068*FMath::Sin(L*PI)-.15*L*L);
    };
    const FVector V=Plis(u),W=Plis(u+.2);
    Corps.Tenture(A+V,B+V,W-V,Y*.072,J==4?Tresse:Drap,7);
    Corps.Tenture(B+V,B+V-Z*.045,W-V,Y*.013,Tresse,3);
   }
  }
  Corps.Tige(Z*1.34-Y*.333,Z*1.34-Y*.374,.07,.047,Or,8);
 }else if(Rang==1){
  Corps.Tenture(-Y*.27+Z*1.27-X*.175,-Y*.32+Z*.51-X*.175,X*.35,-Y*.09,Peausserie,8);
  for(int S:{-1,1})Corps.Tige(X*S*.172-Y*.21+Z*1.42,X*S*.136-Y*.292+Z*1.21,.028,.028,Lin,5);
 }
 Corps.Tige(Z*Bas,Z*1.08,.316,.201,Drap,12);
 Corps.Tige(Z*1.06,Z*1.39,.204,.28,Drap,12);
 Corps.Tige(Z*1.39,Z*1.51,.28,.145,Drap,12);
 Corps.Tige(Z*1.01,Z*1.11,.237,.229,Peausserie,12);
 Corps.Tige(Z*Bas,Z*(Bas+.041),.324,.315,Tresse,12);
 for(int I=0;I<3;++I){
  const FVector Bouton=Z*(1.16+I*.083)-Y*(.24+I*.018);
  Corps.Tige(Bouton,Bouton-Y*.024,.028,.023,Or,6);
 }
 if(Rang==5){
  // L'inspecteur ou le compagnon est identifiable de dos par sa besace.
  // Galon d'épaule asymétrique. Le pan suit l'inclinaison du torse.
  const int MainForte=Fer||Jardin||Marin?1:-1;
  for(int J=0;J<5;++J){
   const double A=J*.43;
   const FVector Point=Z*(1.38-.057*J)+X*MainForte*(.218+.042*FMath::Cos(A));
   const FVector Coin=Point+Y*(.31+.034*J)-Z*(.21+.055*J);
   Corps.Tenture(Point-Y*.115,Coin,X*MainForte*.121,X*MainForte*.078,J%2?Tresse:Peausserie,6);
   Corps.Tige(Coin,Coin-Z*.078,.023,.012,Or,5);
  }
  const FVector Sac=X*.199+Y*.24+Z*.99;
  Corps.Dalle(Sac,X*.16,Y*.091,Z*.162,Peausserie);
  Corps.Dalle(Sac+Z*.093+Y*.093,X*.169,Y*.019,Z*.081,Lin);
  Corps.Tige(Sac+Y*.103,Sac+Y*.136,.042,.041,Or,7);
  Corps.Tige(Sac+Z*.13,-X*.19+Y*.18+Z*1.44,.04,.039,Peausserie,6);
 }
 // Le cou reste dans la doublure lorsque le visage se tourne.
 Corps.Tige(Z*1.38,Z*1.592,.119,.103,Peau,10);
 // Capuchon rabattant et doublure du col.
 Tete.Tige(Z*1.45+Y*.05,Z*1.72+Y*.03,.246,.243,Drap,12);
 Tete.Tige(Z*1.71+Y*.03,Z*1.88+Y*.06,.244,.152,Drap,12);
 Tete.Tige(Z*1.88+Y*.06,Z*1.93+Y*.17,.153,.036,Drap,12);
 if(!Tirage)Tete.Tenture(Y*.15+Z*1.88-X*.06,Y*.35+Z*1.38-X*.06,X*.12,Y*.17,Drap,6);
 Corps.Tige(Z*1.41,Z*1.52,.29,.254,Gel?Lin:Tresse,12);
 if(Tirage){
  // Un profil continu du menton au front. Le voyageur a le bas du visage plus fin.
  struct FProfil { double Hauteur, Largeur, Avance, Profondeur; };
  const FProfil Courbes[]={
   {1.505,.065,.165,.064},{1.544,Rang==1?.116:.092,.184,.089},
   {1.585,.142,.166,.106},{1.642,.177,.153,.152},
   {1.69,.172,.157,.169},{1.739,.162,.151,.153},{1.811,.136,.13,.134}
  };
  auto Pommette=[&](int Niveau,int Facette){
   const auto& Ligne=Courbes[Niveau];
   const double Phase=2.*PI*Facette/20.;
   return X*(Ligne.Largeur*FMath::Sin(Phase))-Y*(Ligne.Avance+Ligne.Profondeur*FMath::Cos(Phase))+Z*Ligne.Hauteur;
  };
  for(int N=0;N<6;++N)for(int I=0;I<20;++I){
   const bool Couperose=N==2 && (I==2||I==17||I==1||I==18);
   const FColor Chair=Couperose?FColor(208,114,79,8):N==0?FColor(162,82,59,8):Peau;
   Tete.Panneau(Pommette(N,I),Pommette(N,I+1),Pommette(N+1,I+1),Pommette(N+1,I),Chair);
  }
  // Retour sous la mâchoire, raccord au cou sous le col.
  const FVector Gorge=Z*1.501-Y*.088;
  for(int I=0;I<20;++I){
   Tete.Face(Gorge,Pommette(0,I),Pommette(0,I+1),FColor(152,73,58,8));
   Tete.Face(Gorge,Pommette(0,I+1),Pommette(0,I),FColor(152,73,58,8));
  }
  Tete.Tige(Z*1.688-Y*.308,Z*1.642-Y*.337,.016,.028,Peau,10);
  Tete.Tige(Z*1.642-Y*.337,Z*1.625-Y*.316,.028,.019,FColor(190,110,78,8),10);
 }else{
  Tete.Tige(Z*1.51-Y*.116,Z*1.69-Y*.157,.084,.174,Peau,12);
  Tete.Tige(Z*1.69-Y*.157,Z*1.81-Y*.13,.174,.138,Peau,12);
  Tete.Tige(Z*1.655-Y*.3,Z*1.628-Y*.353,.039,.023,Peau,6);
 }
 Tete.Tige(Z*1.8-Y*.125,Z*1.865-Y*.095,.208,.146,Drap,12);
 // Les commissures se relèvent chez le voyageur et chez les porteurs.
 const FVector Levres=Z*1.584-Y*.269;
 const FColor Ombre(87,44,37,8),Cheveu=Rang==1?FColor(124,92,65,9):Rang==5?FColor(166,148,119,9):FColor(61,34,34,9);
 for(int S:{-1,1}){
  const FVector Coin=Levres+X*S*.052+Z*(Rang>=4?.014:.003)+Y*.008;
  if(!Tirage)Tete.Tige(Levres,Coin,.011,.007,Ombre,6);
  const FVector Joue=Z*1.625+X*S*.091-Y*.249;
  if(!Tirage)Tete.Amande(Joue-Z*.036,Joue+Z*.052,.051,.044,S,Peau,8);
  if(Tirage){
   // Le bord replié encadre la joue sans masquer les yeux.
   const FVector Oreille=Z*1.654+X*S*.173-Y*.153;
   const FVector Repli=Z*1.779+X*S*.175-Y*.186;
   const FVector ColBas=Z*1.482+X*S*.185-Y*.118;
   Tete.Tige(ColBas,Oreille,.029,.038,Drap,9);
   Tete.Tige(Oreille,Repli,.038,.021,Drap,9);
   Tete.Tige(Oreille-Y*.037,Repli-Y*.022,.008,.006,Tresse,7);
   Tete.Amande(Oreille-Z*.065-Y*.032,Oreille+Z*.061-Y*.029,.027,.035,0.,Peau,10);
   Tete.Tige(Oreille-Z*.039-Y*.041+X*S*.018,Oreille-Z*.082-Y*.043+X*S*.019,.012,.008,Or,8);
  }
  const FVector Tempe=Z*1.76+X*S*.137-Y*.177;
  Tete.Amande(Tempe-Z*.138+Y*.02,Tempe+Z*.067,.042,.067,S,Cheveu,7);
  if(Rang==1||Rang==5){
   for(int J=0;J<3;++J){
    const FVector Racine=Z*((Tirage||Habitue)&&J==2?1.553:1.62)-Y*(.205+.031*J)+X*S*(.136-.042*J);
    Tete.Amande(Racine-Z*((Rang==1?.117:.161)+J*.018)-Y*.036,Racine,.053,.041,J,Cheveu,7);
   }
  }
 }
 for(int I=-2;I<=2;++I){
  const FVector Raie=Z*1.833+X*I*.053-Y*.214;
  Tete.Amande(Raie-Z*(.063+.013*(I%2))-Y*.074+X*.022,Raie,.039,.046,I,Cheveu,7);
 }
 if(Rang==1){
  // Les manches du tablier et les galons appartiennent au métier.
  const FColor Bord=Gel?Lin:Tresse;
  for(int S:{-1,1}){
   const FVector U=X*(S*.183)-Y*.07+Z*1.644;
   Tete.Tige(U,U-Z*.081-Y*.024,.036,.04,Bord,8);
   Tete.Tige(U-Z*.077-Y*.024,U-Z*.164-Y*.038,.032,.008,Or,6);
  }
  if(K==TEXT("Feu")){
   Tete.Tige(Z*1.795,Z*1.855,.312,.297,Peausserie,14);
   for(int S:{-1,1}){
    const FVector U=Z*1.82+X*(S*.099)-Y*.279;
    Tete.Tige(U,U-Y*.049,.094,.088,Or,12);
    Tete.Tige(U-Y*.05,U-Y*.06,.067,.068,FColor(59,132,136,4),12);
   }
  }else if(K==TEXT("Eau")){
   Tete.Tenture(Z*1.82+Y*.18,Z*1.26+Y*.44,X*.193,Y*.18,Lin,8);
   Tete.Tige(Z*1.83+Y*.215,Z*1.86+Y*.215,.087,.075,Tresse,8);
  }
 }
 for(int S:{-1,1}){
  const FVector Oeil=X*S*(Rang==5?.079:.07)-Y*.307+Z*1.69;
  if(Tirage){
   // Le blanc suit la courbe du visage. Un trait supérieur ourle chaque œil.
   const FVector CentreOeil=Oeil-Y*.018;
   const FVector Exterieur=X*S*.049+Y*.026;
   const FVector Interieur=-X*S*.036-Y*.012;
   const FVector HautOeil=CentreOeil+Z*.031;
   const FVector BasOeil=CentreOeil-Z*.03+Y*.006;
   Tete.Panneau(CentreOeil+Interieur,HautOeil,CentreOeil+Exterieur,BasOeil,Lin);
   const FVector Pupille=CentreOeil-Y*.004+X*S*.004;
   Tete.Tige(Pupille,Pupille-Y*.009,.026,.023,Gel?FColor(25,62,84,8):FColor(85,41,23,8),12);
   Tete.Tige(Pupille-Y*.009,Pupille-Y*.013,.016,.015,Encre,10);
   Tete.Tige(Pupille-Y*.014+Z*.008,Pupille-Y*.016+Z*.008,.008,.007,Lin,6);
   Tete.Tige(HautOeil,CentreOeil+Exterieur,.008,.004,Encre,7);
   Tete.Tige(HautOeil,CentreOeil+Interieur,.008,.004,Encre,7);
   if(Rang==1)Tete.Tige(Oeil-X*S*.033+Z*.046-Y*.01,Oeil+X*S*.065+Z*.058+Y*.049,.014,.008,Cheveu,7);
  }else if(!Habitue){
   Tete.Tige(Oeil,Oeil-Y*.02,.031,.029,Lin,10);
   Tete.Tige(Oeil-Y*.02,Oeil-Y*.027,.024,.021,Encre,10);
   Tete.Tige(Oeil-Y*.027+Z*.009,Oeil-Y*.03+Z*.009,.008,.007,Lin,6);
   if(!Tirage||Rang!=4)Tete.Tige(Oeil+Z*.05,Oeil+X*S*.056+Z*.044,.012,.009,Peausserie,5);
  }
  if(Gel)Tete.Amande(X*S*.188+Z*1.44,X*S*.196+Z*1.81,.064,.105,0,Lin,8);
  if(Rang!=4&&(Vent||Jardin))Tete.Feuille(Z*1.75+X*S*.18,Z*2.09+X*S*.32+Y*.16,Y*.067,X*.05,Tresse);
  const FVector Pied=X*S*.14;
  FAtelier& Jambe=Jambes[S>0?1:0];
  FAtelier& Botte=Bottes[S>0?1:0];
  Jambe.Tige(Pied+Z*.435,Pied+Z*.86,.115,Tirage&&Rang==4?.092:.143,Encre,8);
  {
   Botte.Tige(Pied+Z*.12,Pied+Z*.49,.082,.115,Encre,8);
   Botte.Tige(Pied+Z*.412,Pied+Z*.51,.121,.093,Drap,8);
  }
  Botte.Tige(Pied+Z*.08,Pied+Z*.43,.102,.115,Peausserie,8);
  Botte.Tige(Pied+Z*.38,Pied+Z*.42,.122,.128,Tresse,8);
  FAtelier& Chaussure=Pieds[S>0?1:0];
  Chaussure.Tige(Pied+Y*.054+Z*.111,Pied-Y*.202+Z*.098,.101,.089,Encre,8);
  {
   Chaussure.Dalle(Pied-Y*.071+Z*.031,X*.093,Y*.168,Z*.022,Encre);
   Chaussure.Tige(Pied+Z*.065,Pied+Z*.164,.112,.096,Peausserie,9);
   if(Tirage){
    const FColor Fauve(127,65,35,9),Tranche(180,110,63,9);
    Chaussure.Dalle(Pied-Y*.071+Z*.056,X*.096,Y*.17,Z*.013,Tranche);
    Chaussure.Tige(Pied-Y*.136+Z*.097,Pied-Y*.218+Z*.092,.098,.076,Fauve,9);
    Botte.Tige(Pied+Z*.194,Pied+Z*.243,.118,.115,Fauve,9);
    Botte.Dalle(Pied+X*S*.114+Z*.217,X*.012,Y*.042,Z*.032,Gel?FColor(173,216,227,4):Or);
    Botte.Dalle(Pied+X*S*.127+Z*.217,X*.004,Y*.028,Z*.016,Encre);
   }
  }
  const FVector Epaule=X*S*.222+Z*1.364, Coude=X*S*.327-Y*.162+Z*1.077;
  const FVector Main=X*S*.193-Y*.51+Z*1.18;
  FAtelier& Bras=SecondBras&&S>0?*SecondBras:Paire;
  FAtelier& Manche=SecondeManche&&S>0?*SecondeManche:Haut;
  Manche.Tige(Epaule,Coude,.151,.116,Drap,9);
  {
   Manche.Tige(Coude+Z*.065,Coude-Z*.062,.128,.087,Drap,9);
   Manche.Tige(FMath::Lerp(Epaule,Coude,.21),FMath::Lerp(Epaule,Coude,.31),.155,.15,Tresse,9);
  }
  Bras.Tige(Coude,Main,.113,.072,Drap,8);
  Bras.Tige(FMath::Lerp(Coude,Main,.74),FMath::Lerp(Coude,Main,.86),.098,.093,Tresse,8);
  if(Tirage){
   // Les doigts portent par-dessous. Le pouce revient sur le bord du coffret.
   const FColor Revers=Gel?FColor(19,42,78,5):FColor(87,25,29,5);
   const FVector Bord=X*S;
   const FVector Poignet=Main+Y*.054;
   for(int J=0;J<3;++J){
    const FVector Pli=FMath::Lerp(Coude,Main,.17+.136*J)+Bord*(.084-.004*J);
    Bras.Feuille(Pli+Y*.051-Z*.053,Pli-Y*.034+Z*.051,Y*.026,Bord*.026,J==1?Tresse:Revers);
   }
   // Le gant du teneur de banque tranche sur la main nue du voyageur.
   // Le petit doigt se replie avant les trois autres sous le rebord.
   const bool Gante=Rang==1;
   const FColor Gant=Gante?(Gel?FColor(230,196,126,9):FColor(208,228,202,9)):Peau;
   const FColor Couture=Gel?FColor(138,203,214,5):FColor(227,158,73,5);
   const FVector AxeMain=(Main-Coude).GetSafeNormal();
   Bras.Tige(Poignet,Main-Y*.05,.058,.054,Gant,10);
   if(Gante){
    Bras.Tige(Main-AxeMain*.081,Main-AxeMain*.044,.081,.071,Revers,10);
    Bras.Tige(Main-AxeMain*.059,Main-AxeMain*.046,.078,.075,Couture,10);
    Bras.Tige(Main+Bord*.053+Z*.009,Main+Bord*.05-Y*.052+Z*.013,.009,.006,Couture,6);
   }
   for(int I=0;I<4;++I){
    const FVector Base=Main+Bord*(.045-.030*I)-Y*.037-Z*.016;
    const FVector Joint=Base-Y*(.063-.009*FMath::Abs(I-2))-Z*(.014-.003*I);
    const FVector Fin=Joint-Y*(.023+.002*I)+Z*(Gante?.038:.031);
    Bras.Tige(Base,Joint,.016,.014,Gant,8);
    Bras.Tige(Joint,Fin,.014,.011,Gant,8);
    Bras.Tige(Fin,Fin+Z*.009+Bord*.003,.011,.006,Gant,7);
   }
   const FVector Racine=Main+Bord*.037+Z*.009,Jointure=Main+Bord*.063-Y*.038+Z*.061;
   Bras.Tige(Racine,Jointure,.031,.023,Gant,8);
   Bras.Tige(Jointure,Jointure-Bord*.033-Y*.048+Z*.011,.023,.017,Gant,8);
   continue;
  }
  Bras.Tige(Main+Y*.043,Main-Y*.035,.071,.061,Peau,8);
  if(Habitue&&Fer){
   const FVector Bord=X*S;
   for(int I=0;I<4;++I){
    const FVector Base=Main+Z*(.042-I*.027)-Y*.019+Bord*.032;
    const FVector Pli=Base-Y*(I==0?.11:.067)+Bord*.034;
    Bras.Tige(Base,Pli,.022,.019,Peau,8);
    Bras.Tige(Pli,Pli-Y*.025-Bord*.043,.019,.015,Peau,8);
   }
   Bras.Tige(Main-Bord*.025+Z*.051,Main-Y*.095-Bord*.048+Z*.069,.036,.022,Peau,8);
   continue;
  }
  for(int I=0;I<4;++I){
   const FVector Doigt=Main+Z*(.04-I*.025)-Y*.024;
   const FVector Pli=Doigt-Y*(.062-.004*I)-X*S*.006;
   Bras.Tige(Doigt,Pli,.023,.017,Peau,7);
   Bras.Tige(Pli,Pli-X*S*.044+Y*.012,.017,.014,Peau,6);
  }
  Bras.Tige(Main-X*S*.038+Z*.055,Main-Y*.063-X*S*.056+Z*.053,.034,.024,Peau,6);
 }
 if(Rang!=4&&K==TEXT("Pierre"))Tete.Tige(Z*1.79,Z*1.87,.363,.232,Or,12);
 if(Rang!=4&&K==TEXT("Eau"))Tete.Tige(Z*1.76,Z*1.835,.285,.258,Lin,10);
 if(!Tirage&&Rang!=4&&K==TEXT("Feu"))Corps.Tenture(Z*1.46-X*.16+Y*.18,Z*.62-X*.38+Y*.41,X*.25,Y*.26,Drap,8);
}

static void Metier(FAtelier& A,const FString& Id,int Rang,const FString& K)
{
 const FVector M=-Y*.51+Z*1.18;
 // Le cinquième habitant présente la pièce sortie du mécanisme.
 // Les deux paumes restent à vingt centimètres de l'axe du portage.
 if(Rang==5){
  const bool Feu=K==TEXT("Feu"),Glace=K==TEXT("Glace");
  const FColor Metal(103,124,139,10),Cire(175,36,24,5),Jade(82,178,135,4);
  const FColor Bord=Feu?FColor(237,111,37,6):Glace?FColor(142,226,238,4):Or;
  A.Tige(M-X*.262,M+X*.262,.032,.031,Cuir,7);
  if(Id==TEXT("DON")){
   // L'édit est déroulé sur son bâton ou déchiré en deux.
   for(int J=0;J<6;++J){
    const FVector P=M+X*(J*.081-.243);
    const FVector Bout=P-Z*(Feu?.37+.16*(J%3):.68)+Y*.082;
    A.Tenture(P,Bout,X*.082,-Y*.064,Lin,8);
    if(J%2==0)A.Tige(P-Z*.08-Y*.039,P-Z*.32-Y*.047,.013,.011,Encre,5);
   }
   if(!Feu)A.Tige(M-Z*.53,M-Z*.53-Y*.06,.092,.076,Cire,9);
   for(int S:{-1,1})A.Tige(M+X*S*.255,M+X*S*.314,.059,.064,Jade,7);
  }else if(Id==TEXT("CIT")){
   // Le sonneur vérifie la cloche ou emporte son battant brisé.
   if(Glace){
    A.Tige(M,M-Z*.186,.038,.026,Metal,8);
    A.Tige(M-Z*.159,M-Z*.31,.093,.164,Or,10);
    A.Tige(M-Z*.31,M-Z*.39,.165,.221,Or,10);
    A.Tige(M-Z*.391,M-Z*.434,.223,.218,Bord,10);
    A.Amande(M-Z*.526,M-Z*.419,.054,.053,1,Metal,7);
   }else{
    A.Tige(M,M-Z*.49,.053,.061,Metal,7);
    A.Amande(M-Z*.71,M-Z*.42,.139,.122,1,Metal,8);
    A.Tige(M-Z*.55,M-Z*.51,.147,.147,Bord,8);
   }
  }else if(Id==TEXT("RES345")){
   // Le second bouvier répond au tambour avec sa corne.
   const FVector P=M+X*.17;
   A.Tige(M-X*.264,P,.039,.117,Lin,9);
   A.Tige(P,P+X*.208+Z*.139,.116,.169,Lin,9);
   A.Tige(P+X*.208+Z*.139,P+X*.241+Z*.164,.183,.18,Bord,9);
   A.Tige(P+X*.241+Z*.164,P+X*.245+Z*.169,.149,.148,Encre,9);
  }else if(Id==TEXT("RES079")){
   // La colonne interrompue sur le registre des capes.
   A.Tenture(M-X*.235,M-X*.235-Z*.57,X*.47,-Y*.12,Cuir,9);
   for(int I=0;I<7;++I){
    const double U=(I+1)*.125;
    const FVector P=M-X*.17-Z*(U*.57)-Y*(.48*U*(1.-U));
    A.Tige(P,P+X*(I<4?.31:.143),.016,.016,Lin,5);
   }
  }else if(Id==TEXT("RES212")){
   // La première gerbe du tribut, liée à la taille.
   for(int I=-4;I<=4;++I){
    const FVector P=M+X*I*.046,Q=P+X*I*.034+Z*(.36+.078*(I%2));
    A.Tige(P-Z*.29,Q,.022,.017,Or,5);
    A.Amande(Q,Q+Z*.192,.046,.053,I,Lin,6);
   }
   A.Tige(M-Z*.082,M+Z*.05,.226,.218,Cire,9);
  }else if(Id==TEXT("ANT120")){
   // Une outre, marquée de trois anneaux pour la ration du troupeau.
   A.Amande(M-Z*.589,M-Z*.048,.217,.167,1,Cuir,9);
   A.Tige(M-Z*.16,M+Z*.053,.091,.075,Metal,7);
   for(int I=0;I<3;++I)A.Tige(M-Z*(.053*I),M-Z*(.053*I+.023),.106,.106,Bord,8);
  }else{
   // Les baguettes du compte des jardins. Il manque une perle.
   for(int S:{-1,1})A.Tige(M+X*S*.206,M+X*S*.206+Z*.486,.03,.027,Cuir,6);
   for(int J=1;J<=4;++J){
    const FVector P=M+Z*(J*.113);
    A.Tige(P-X*.206,P+X*.206,.018,.018,Or,6);
    for(int I=-2;I<=2;++I)if(J!=4||I<2)
     A.Tige(P+X*(I*.066-.028),P+X*(I*.066+.028),.049,.049,J%2?Jade:Cire,7);
   }
  }
  return;
 }
 const bool Porteur=Rang>=6;
 if(Rang==4){
  // Le support est horizontal dans le monde, même quand le coude se plie.
  // Son origine est la prise entre les deux paumes.
  const FColor Acier(80,92,109,10),Peau(126,62,37,9),Corde(211,164,92,5);
  const bool Gel=K==TEXT("Glace"),Feu=K==TEXT("Feu");
  const FColor Galon=Gel?FColor(112,221,237,4):Feu?FColor(244,96,39,5):K==TEXT("Eau")?FColor(58,170,178,5):Or;
  if(Id==TEXT("ANT")||Id==TEXT("DON045")){
   // Métier portatif. La pièce d'essai retombe côté rue.
   const bool Soie=Id==TEXT("ANT");
   for(int S:{-1,1}){
    const FVector P=X*S*.195;
    A.Tige(P-Y*.31,P+Y*.19,.036,.036,Cuir,7);
    A.Tige(P-Y*.31,P-Y*.31+Z*.14,.044,.044,Galon,8);
   }
   for(double D:{-.24,.13})A.Tige(Y*D-X*.37,Y*D+X*.37,.047,.047,Or,8);
   for(int J=-3;J<=3;++J){
    const FVector P=X*J*.075-Y*.245;
    const FColor C=J%3==0?Lin:Soie?FColor(178,19,93,5):Peau;
    A.Tenture(P+Y*.36,P,X*.076,Z*.028,C,5);
    A.Tenture(P,P-Z*(.45+.07*(J%3))-Y*.09,X*.076,-Y*.09,C,7);
    A.Tige(P-Z*(.43+.07*(J%3))-Y*.09,P-Z*(.56+.07*(J%3))-Y*.105,.016,.006,Galon,5);
   }
  }else if(Id==TEXT("MAR")){
   // Le bord est échancré aux poignées pour laisser dépasser les pouces.
   for(int S:{-1,1}){
    const FVector Axe=X*S*.195;
    A.Tige(Axe-Y*.206,Axe+Y*.179,.028,.028,Peau,8);
    const FVector Bout=Y*S*.18;
    A.Dalle(Bout+Z*.014,X*.246,Y*.019,Z*.026,Galon);
    for(int C:{-1,1}){
     const FVector Coin=Bout+X*C*.234;
     A.Tige(Coin-Z*.021,Coin+Z*.052,.027,.024,Or,8);
    }
   }
   A.Dalle(Z*.014,X*.166,Y*.166,Z*.024,Cuir);
   A.Dalle(Z*.043,X*.155,Y*.154,Z*.006,Gel?FColor(20,52,81,5):FColor(34,67,60,5));
   // La bordure claire dessine le vide après le retrait du treizième lot.
   for(int S:{-1,1}){
    A.Dalle(Y*S*.151+Z*.051,X*.16,Y*.008,Z*.004,Or);
    A.Dalle(X*S*.151+Z*.051,X*.008,Y*.144,Z*.004,Or);
   }
  }else if(Id==TEXT("CIT")||Id==TEXT("RES227")){
   // Berceau ajouré pour les cloches et les tuyaux.
   for(int S:{-1,1}){
    A.Tige(X*S*.20-Y*.214,X*S*.20+Y*.21,.035,.035,Peau,8);
    A.Dalle(X*S*.31-Z*.08,X*.029,Y*.225,Z*.143,Acier);
    for(int J:{-1,1})A.Tige(X*S*.31+Y*J*.173+Z*.053,X*S*.31+Y*J*.173+Z*.108,.042,.042,Galon,8);
   }
   A.Dalle(-Z*.15,X*.34,Y*.201,Z*.036,Cuir);
   for(int J=-1;J<=1;++J)A.Dalle(Y*J*.139+Z*.012,X*.316,Y*.045,Z*.032,Galon);
  }else if(Id==TEXT("DON")||Id==TEXT("RES122")){
   // Le registre se transporte ouvert sur une reliure de cuir.
   A.Dalle(FVector::ZeroVector,X*.362,Y*.228,Z*.032,Peau);
   for(int S:{-1,1}){
    A.Dalle(X*S*.168+Z*.039,X*.153,Y*.197,Z*.013,Lin);
    A.Tige(X*S*.34-Y*.23,X*S*.34+Y*.23,.028,.028,Galon,7);
    for(int J=-2;J<=2;++J)A.Dalle(X*S*.165+Y*J*.061+Z*.055,X*.118,Y*.005,Z*.002,Encre);
   }
   A.Tenture(-Y*.23+X*.13,-Y*.26+X*.13-Z*.29,X*.105,-Y*.049,Galon,6);
   A.Tige(X*.13-Y*.296-Z*.22,X*.13-Y*.33-Z*.22,.071,.061,FColor(185,38,25,5),9);
  }else if(Id==TEXT("RES345")){
   // Une selle de bât entre deux arceaux de bois cintré.
   for(int S:{-1,1}){
    const FVector P=X*S*.194;
    A.Tige(P-Y*.23,P+Y*.21,.041,.042,Cuir,8);
    A.Tenture(P+Y*.14,P-Y*.23-Z*.32,X*.229,-Y*.142,Peau,8);
    A.Tige(P-Y*.22,P-Y*.22-Z*.26,.021,.02,Galon,6);
   }
   A.Tige(-X*.28,X*.28,.047,.046,Corde,8);
  }else if(Id==TEXT("RES212")){
   // Sac de grain souple, rabats en toile et poignées de chanvre.
   A.Tige(-Z*.414,-Z*.12,.173,.287,Lin,10);
   A.Tige(-Z*.12,Z*.041,.287,.175,Lin,10);
   for(int S:{-1,1}){
    A.Tige(X*S*.24-Z*.117,X*S*.192+Z*.037,.029,.026,Corde,6);
    A.Tige(X*S*.20-Y*.175-Z*.17,X*S*.11-Y*.161-Z*.36,.025,.014,Galon,6);
   }
   A.Tige(-Z*.031,Z*.043,.238,.213,Corde,10);
  }else{
   // Caissette de plants, de fruits ou de provisions.
   A.Dalle(-Z*.195,X*.267,Y*.181,Z*.024,Cuir);
   for(int S:{-1,1}){
    for(int J:{-1,1})A.Tige(X*S*.253+Y*J*.172-Z*.215,X*S*.253+Y*J*.172+Z*.097,.022,.022,Or,6);
    for(int J=0;J<3;++J){
     A.Dalle(X*S*.251+Z*(.036-J*.081),X*.023,Y*.185,Z*.028,J?Cuir:Galon);
     A.Dalle(Y*S*.18+Z*(.036-J*.081),X*.266,Y*.021,Z*.026,J?Cuir:Galon);
    }
   }
   A.Dalle(Z*.022,X*.24,Y*.155,Z*.023,Id==TEXT("RES")?Encre:Lin);
  }
 }else if(Porteur){
  // Les porteurs traversent le quartier avec le produit de leur atelier.
  const bool Verre=Id==TEXT("RES227")||Id==TEXT("MAR");
  const bool Culture=Id==TEXT("ANT120")||Id==TEXT("RES212")||Id==TEXT("RES");
  const bool Tissu=Id==TEXT("DON045")||Id==TEXT("ANT");
  const FColor Eclat=K==TEXT("Glace")?FColor(101,229,233,4):K==TEXT("Feu")?FColor(252,99,31,6):Or;
  A.Tige(M-X*.34,M+X*.34,.044,.044,Cuir,7);
  if(Tissu){
   for(int I=-2;I<=2;++I){
    const FVector P=M+X*I*.122;
    A.Tenture(P,P-Y*.119-Z*(.79+.064*(I%2)),X*.124,-Y*.181,I%2?Lin:Id==TEXT("ANT")?FColor(218,38,124,5):Cuir,7);
   }
  }else if(Id==TEXT("MAR")&&K==TEXT("Feu")){
   // Deux dés de démonstration sur leur plateau. Le lot scellé reste à la foire.
   const FVector Table=M+Z*.056;
   A.Dalle(Table,X*.33,Y*.164,Z*.026,Cuir);
   A.Dalle(Table+Z*.029,X*.317,Y*.155,Z*.006,FColor(27,71,54,5));
   for(int D:{-1,1}){
    A.Dalle(Table+Y*D*.16+Z*.043,X*.33,Y*.011,Z*.026,Or);
    const FVector De=Table+X*D*.139+Z*.154;
    A.Dalle(De,X*.115,Y*.115,Z*.115,Lin);
    for(int L:{-1,1}){
     if(L<0){
      A.Tige(De+Y*L*.114,De+Y*L*.122,.028,.028,Encre,8);
      A.Tige(De-X*.114,De-X*.122,.028,.028,Encre,8);
     }
     for(int J:{-1,1}){
      const FVector Point=De+(X+Z)*J*.061;
      A.Tige(Point+Y*L*.114,Point+Y*L*.122,.024,.024,Encre,8);
      if(L>0){
       const FVector CoinDe=De+(X-Z)*J*.061;
       A.Tige(CoinDe+Y*.114,CoinDe+Y*.122,.024,.024,Encre,8);
      }else{
       const FVector CoinDe=De+(Y+Z)*J*.052;
       A.Tige(CoinDe-X*.114,CoinDe-X*.122,.026,.026,Encre,8);
      }
      const FVector Flanc=De+X*L*.114+(Y-Z)*J*.052;
      A.Tige(Flanc,Flanc+X*L*.008,.026,.026,Encre,8);
     }
    }
    A.Tige(De+Z*.114,De+Z*.123,.034,.034,Encre,8);
   }
  }else if(Verre){
   for(int I=-2;I<=2;++I){
    const FVector P=M+X*I*.111;
    const FVector Bout=P+Z*(Id==TEXT("MAR")?.36+.071*I:.69+.126*I)-Y*.19;
    A.Tige(P-Z*.19,Bout,.052,.039,Eclat,8);
    A.Tige(Bout,Bout+Z*.061,.057,.06,Lin,7);
    A.Tige(Bout+Z*.061,Bout+Z*.068,.039,.039,Encre,7);
   }
  }else if(Culture){
   A.Tige(M-Z*.342,M,.20,.314,Cuir,10);
   for(int I=-3;I<=3;++I){
    const FVector P=M+X*I*.067,Q=P+X*I*.062+Z*(.45+.092*(I%3));
    A.Feuille(P,Q,X*.085,Y*.11,FColor(71,146,48,5));
    A.Amande(Q-Z*.089,Q+Z*.117,.09,.093,I,Id==TEXT("ANT120")?FColor(247,76,30,5):Or,6);
   }
  }else if(Id==TEXT("RES345")){
   for(int S:{-1,1}){
    A.Tige(M+X*S*.19,M+X*S*.336+Z*.164,.097,.071,Lin,7);
    A.Tige(M+X*S*.336+Z*.164,M+X*S*.405+Z*.457,.071,.005,Lin,7);
   }
  }else if(Id==TEXT("CIT")){
   A.Tige(M-Z*.61,M-Z*.218,.35,.158,Eclat,10);
   A.Tige(M-Z*.23,M,.15,.074,Or,10);
   A.Tige(M-Z*.67,M-Z*.597,.083,.079,Encre,8);
  }else{
   A.Dalle(M-Z*.19,X*.29,Y*.164,Z*.192,Cuir);
   for(int S:{-1,1})A.Dalle(M-Z*.18+X*S*.176,X*.036,Y*.17,Z*.21,Eclat);
   A.Tige(M-Z*.21-Y*.16,M-Z*.21-Y*.189,.111,.108,Lin,8);
  }
 }else if((Id==TEXT("MAR")&&K==TEXT("Glace"))||(Id==TEXT("CIT")&&K==TEXT("Glace"))){
  for(int S:{-1,1}){
   FVector U=M+X*S*.19;
   A.Tige(U-Z*.23,U+Z*.19,.043,.044,Cuir,7);
   A.Tige(U-Z*.25,U-Z*.12,.125,.048,Or,10);
  }
 }else if(Id==TEXT("RES212")){
  for(int I=-5;I<=5;++I){
   const FVector U=M+X*I*.044;
   A.Tige(U-Z*.41,U+Z*.24+X*I*.038,.029,.017,Or,5);
   A.Amande(U+Z*.19+X*I*.038,U+Z*(.421+.035*(I%3))+X*I*.07,.063,.066,I,Lin);
  }
  A.Tige(M-Z*.052,M+Z*.05,.245,.245,Cuir,10);
 }else if(Id==TEXT("RES227")){
  const FColor Verre(65,222,235);
  A.Tige(M-X*.78,M+X*.87,.042,.042,Verre,12);
  for(int S:{-1,1})A.Tige(M+X*S*.72,M+X*S*.78,.063,.063,Lin,12);
  A.Tige(M+X*.86,M+X*.87,.039,.039,Encre,12);
  A.Tige(M-X*.77,M-X*.96,.063,.125,FColor(255,94,19),10);
 }else if(Id==TEXT("RES345")){
  A.Tige(M-X*.35,M+X*.37,.038,.039,Cuir,7);
  A.Tige(M+X*.3,M+X*.47+Z*.16,.124,.078,Lin,9);
  A.Tige(M+X*.47+Z*.16,M+X*.52+Z*.344,.078,.003,Lin,8);
 }else if(Id==TEXT("ANT120")){
  for(int S:{-1,1}){
   const FVector P=M+X*S*.19;
   A.Tige(P-Z*.12,P+Z*.21,.034,.027,Cuir,7);
   if(S>0)A.Feuille(P+Z*.19,P+Z*.42+X*.123,Y*.095,X*.065,FColor(84,170,58,5));
   else A.Tige(P-Z*.12,P-Z*.25,.058,.004,FColor(183,189,191,10),5);
  }
 }else if(Id==TEXT("CIT")){
  A.Tige(M-X*.43,M+X*.57,.055,.046,Cuir,7);
  A.Tige(M+X*.51-Z*.19,M+X*.51+Z*.26,.149,.116,FColor(85,92,109,10),8);
  A.Tige(M+X*.51-Z*.19,M+X*.51-Z*.14,.153,.153,Or,8);
 }else if(Id==TEXT("ANT")||Id==TEXT("DON045")){
  A.Tige(M-X*.49,M+X*.49,.032,.032,Cuir,7);
  for(int I=0;I<5;++I){
   const FVector U=M+X*(I-2)*.126-Y*.08;
   A.Tenture(U,U-Y*.045-Z*(.62+.09*(I%2)),X*.131,Y*.043,Id==TEXT("ANT")?FColor(181,36,132):I%2?Lin:Cuir,6);
  }
 }else if(Id==TEXT("DON")||Id==TEXT("MAR")){
  A.Dalle(M,X*.212,Y*.112,Z*.19,Lin);
  for(int S:{-1,1})for(int J:{-1,1}){
   const FVector Q=M+X*S*.104+Z*J*.091-Y*.112;
   A.Tige(Q,Q-Y*.016,.031,.031,Encre,8);
  }
 }else{
  A.Tige(M-Z*.16,M+Z*.118,.172,.263,Cuir,10);
  A.Tige(M+Z*.096,M+Z*.14,.274,.274,Lin,10);
  for(int I=-2;I<=2;++I){
   const FVector U=M+X*I*.065;
   A.Amande(U+Z*.09,U+Z*(.38+.047*(I%3))+X*I*.045,.069,.081,I,Id==TEXT("RES122")?FColor(244,86,71):Or);
  }
 }
}

// Ouvrage fixe dans le repère de l’artisan. Les avant-bras et la charge
// sont animés séparément. Leur plan de travail se trouve à 0,84 m du sol.
static void Etabli(FAtelier& A,const FString& Id,const FString& Cle,int Rang)
{
 if(Rang!=1)return;
 const FVector M=-Y*.72+Z*.82;
 const bool Fer=Cle==TEXT("Feu"),Glace=Cle==TEXT("Glace");
 const FColor Acier(85,92,109,10);
 const FColor Braise(247,88,16,6),Verre(65,221,223,4),Ardoise(61,64,85,2),Rouge(146,37,35,5);
 // Les ombrages sont portés par l'arrière de l'étal. L'avant reste
 // ouvert pour le panier et les outils, même pendant la remise.
 if(Id==TEXT("RES227")){
  // Les fulgurites pendent du côté du fond. L'ancien vélum jetait
  // le visage et les paumes du marchand dans l'ombre.
  const FVector B=X*(Fer?-1.:1.);
  const FVector Mat=B*.97+Y*.37;
  const FVector Haut=Mat+Z*2.38+B*.14;
  A.Tige(Mat-Z*.35,Haut+Z*.11,.077,.041,Cuir,8);
  A.Tige(Haut+Y*.16,Haut-Y*1.36,.048,.027,Or,7);
  A.Tige(Haut-Z*.51,Haut-Y*.32,.034,.028,Cuir,7);
  for(int J=0;J<4;++J){
   const FVector Bout=Haut-Y*(.42+.288*J);
   const FVector Coude=Bout-Z*(.39+.126*(J%3));
   A.Tige(Bout,Bout-Z*.13,.012,.013,Or,6);
   A.Tige(Bout-Z*.13,Coude,.048,.034,Glace?Verre:Braise,6);
   A.Tige(Coude,Coude+B*.097-Z*.19,.036,.007,Glace?Verre:Braise,6);
   A.Tige(Coude,Coude-Y*.08-Z*.13,.031,.011,Glace?Verre:Braise,6);
  }
 }else if(Id==TEXT("ANT")){
  // Les écheveaux mis à sécher montrent quelle pourpre est vendue.
  const bool Nuit=Cle==TEXT("Pierre");
  const FVector Arriere=X*(Nuit?1.:-1.);
  const FVector P=Arriere*.98+Y*.26;
  A.Tige(P-Z*.25,P+Z*2.81,.074,.052,Cuir,7);
  const FVector Barre=P+Z*2.52;
  A.Tige(Barre+Y*.27,Barre-Y*1.65,.051,.039,Or,7);
  A.Tige(Barre-Z*.76,Barre-Y*.64,.039,.036,Cuir,7);
  for(int I=0;I<6;++I){
   const FVector Q=Barre-Y*(.16+I*.243);
   const FColor C=I%3?FColor(148,26,107,5):Nuit?FColor(48,29,63,5):Lin;
   const FVector Bout=Q-Z*(.61+.151*(I%3))+Arriere*.245;
   A.Tenture(Q,Bout,Y*.193,Arriere*.101,C,8);
   A.Tige(Bout,Bout+Y*.193,.023,.024,Or,6);
  }
 }else if(Id==TEXT("RES212")&&Cle!=TEXT("Vent")){
  // Le chaume de Gramir est lié en bottes au-dessus du collecteur.
  for(int S:{-1,1}){
   const FVector P=X*S*1.05+Y*.46;
   A.Tige(P-Z*.26,P+Z*2.57,.079,.05,Cuir,7);
   A.Tige(P+Z*1.91,P+Z*2.37-Y*1.19,.052,.041,Cuir,6);
  }
  for(int I=-7;I<=7;++I){
   const FVector P=X*I*.156+Y*.62+Z*2.66;
   const FVector Bout=P-Y*(1.86+.081*FMath::Cos(I*2.01))-Z*.39;
   A.Tige(P,Bout,.104,.133,I%3?FColor(158,105,42,5):FColor(202,148,71,5),7);
   A.Tige(Bout+Y*.18+Z*.039,Bout+Y*.23+Z*.05,.141,.141,Cuir,7);
  }
 }
 if(Id==TEXT("CIT")&&Fer){
  A.Tige(M-Z*1.04,M-Z*.31,.43,.36,Cuir,12);
  A.Tige(M-Z*.35,M-Z*.12,.37,.19,Acier,8);
  A.Dalle(M-Z*.105,X*.56,Y*.19,Z*.09,Acier);
  A.Tige(M+X*.56-Z*.08,M+X*.92-Z*.04,.144,.01,Acier,8);
  A.Tige(M-X*.41,M+X*.55,.059,.056,Braise,8);
  return;
 }
 if(Id==TEXT("ANT120")){
  // Maulu. Le greffoir est posé sur un tronc fendu, avec deux branches
  // de part et d'autre, boutons sur le bois et fruits sur le rameau.
  A.Tige(M-Z*1.11,M-Z*.08,.43,.31,Cuir,9);
  A.Tige(M-Z*.13,M+Z*.034,.52,.53,Lin,12);
  for(int S:{-1,1}){
   FVector P=M+X*S*.72-Y*.04;
   A.Tige(P-Z*1.01,P-Z*.33,.20,.35,Rouge,11);
   A.Tige(P-Z*.37,P-Z*.28,.37,.37,Or,11);
   A.Tige(P-Z*.28,P+Z*.32,.049,.026,Cuir,7);
   for(int J=-2;J<=2;++J){
    FVector Racine=P+Z*(.029+.077*J);
    FVector Bout=Racine+X*S*(.23+.043*J)+Y*J*.122+Z*.18;
    A.Tige(Racine,Bout,.024,.012,Cuir,5);
    A.Feuille(Bout,Bout+Z*.217+X*S*.12,Y*.107,X*.06,FColor(61,155,62,5));
    A.Amande(Bout-Z*(S>0?.187:.076),Bout,.086,.079,J,S>0?FColor(226,54,25,5):Lin,7);
   }
  }
  return;
 }
 if(Id==TEXT("DON")){
  // Les édits passent du rouleau au sceau sous les mors de la presse.
  for(int S:{-1,1}){
   FVector P=M+X*(.64*S);
   A.Dalle(P-Z*.51,X*.13,Y*.26,Z*.61,Ardoise);
   A.Dalle(P+Z*.15,X*.14,Y*.28,Z*.067,Or);
   A.Tige(P+Z*.21,P+Z*.39,.08,.048,Fer?Braise:Verre,7);
   for(int J=-1;J<=1;++J)A.Tige(P+X*S*.25+Y*J*.135-Z*.74,P+X*S*.25+Y*J*.135+Z*(.29+.12*J),.058,.058,Lin,8);
   A.Dalle(P+X*S*.21-Z*.36,X*.175,Y*.23,Z*.064,Cuir);
   A.Dalle(P+X*S*.21-Z*.78,X*.175,Y*.23,Z*.064,Cuir);
  }
  A.Dalle(M-Z*.076,X*.75,Y*.35,Z*.106,Fer?Acier:Cuir);
  A.Tenture(M+X*.4+Z*.061,M+X*.4-Y*.67-Z*.53,X*.266,-Y*.41+Z*.21,Lin,9);
  A.Tige(M+X*.4-Y*.655-Z*.36,M+X*.4-Y*.71-Z*.36,.093,.091,Rouge,9);
  return;
 }
 if(Id==TEXT("RES345")){
  // Zima. Les cornes sont cintrées sur des chevalets entrecroisés.
  for(int S:{-1,1}){
   FVector P=M+X*S*.66;
   for(int J:{-1,1})A.Tige(P-Z*1.04-Y*J*.38,P+Y*J*.28+Z*.127,.081,.066,Cuir,7);
   A.Tige(P+Z*.083,P+X*S*.39+Z*.24,.147,.104,Lin,8);
   A.Tige(P+X*S*.39+Z*.24,P+X*S*.57+Z*.61,.103,.005,Lin,8);
   A.Tige(P+Z*.083,P+X*S*.089+Z*.121,.153,.141,Or,8);
  }
  A.Dalle(M-Z*.048,X*.834,Y*.247,Z*.086,Cuir);
  A.Tenture(M+Z*.071,M-Y*.49-Z*.63,X*.77,-Y*.39+Z*.14,Glace?Lin:Rouge,8);
  return;
 }
 if(Id==TEXT("ANT")){
  A.Tige(M-Z*1.03,M,.51,.69,Cuir,14);
  for(double H:{-.58,-.13})A.Tige(M+Z*H,M+Z*(H+.066),.704+.18*H,.711+.18*H,Or,14);
  const FColor Bain(159,29,110,4);
  A.Tige(M,M+Z*.038,.617,.617,Bain,14);
  for(int J=-2;J<=2;++J)A.Tenture(M+X*J*.19-Y*.45+Z*.08,M+X*J*.19-Y*.74-Z*.61,X*.19,-Y*.23,J%2?Rouge:Bain,7);
  return;
 }
 if(Id==TEXT("MAR")){
  // Tréteaux de mélèze, patins ferrés et chevilles de bout visibles depuis la rue.
  const FColor Meleze=Glace?FColor(155,82,44,1):FColor(106,53,31,1);
  const FColor Fil=Glace?FColor(202,135,68,1):FColor(159,93,48,1),FerNoir(51,48,59,10);
  for(int S:{-1,1}){
   const FVector Bout=M+X*S*.86;
   A.Dalle(Bout-Z*.136,X*.082,Y*.378,Z*.073,Meleze);
   A.Dalle(Bout-Z*.565,X*.046,Y*.31,Z*.042,Cuir);
   for(int J:{-1,1}){
    const FVector Pied=Bout+Y*J*.277;
    A.Dalle(Pied-Z*.58,X*.069,Y*.065,Z*.5,Meleze);
    A.Tige(Pied+X*S*.07-Z*.19,Pied+X*S*.07+Y*.028-Z*.62,.012,.003,Fil,5);
    A.Dalle(Pied-Z*.781,X*.074,Y*.071,Z*.087,FerNoir);
    A.Dalle(Pied-Z*.693,X*.076,Y*.074,Z*.012,Glace?FColor(173,216,227,4):Or);
    A.Tige(Pied+X*S*.067-Z*.127,Pied+X*S*.1-Z*.127,.032,.027,Or,8);
   }
  }
  for(int J=-2;J<=2;++J){
   const FVector P=M+Y*J*.147;
   A.Dalle(P,X*1.065,Y*.071,Z*.052,J%2?Meleze:FColor(129,65,35,1));
   A.Tige(P-X*.93+Z*.053,P+X*.79+Z*.053+Y*.028,.009,.003,Fil,5);
   for(int S:{-1,1})A.Dalle(P+X*S*1.063,X*.005,Y*.065,Z*.016,Fil);
  }
 }else{
  for(int S:{-1,1})for(int J:{-1,1}){
   const FVector P=M+X*S*.86+Y*J*.27;
   A.Tige(P-Z*1.08,P,.078,.063,Cuir,5);
  }
  for(int J=-1;J<=1;++J)A.Dalle(M+Y*J*.24,X*1.06,Y*.115,Z*.053,J?Cuir:Lin);
 }
 if(Id==TEXT("RES227")){
  // Les tubes coupés reposent sur un râtelier. Leur extrémité tournée
  // vers le chemin laisse voir le conduit formé dans le sable.
  for(int J:{-1,1})A.Dalle(M+Y*J*.22+Z*.12,X*.94,Y*.054,Z*.081,Cuir);
  for(int I=-3;I<=3;++I){
   const FVector P=M+X*I*.267+Z*.31;
   const FVector Q=P-Y*(.44+.06*(I%3));
   A.Tige(P+Y*.49,Q,.106,.123,Glace?Verre:Or,10);
   A.Tige(Q,Q-Y*.031,.124,.124,Lin,10);
   A.Tige(Q-Y*.031,Q-Y*.037,.091,.091,Encre,10);
  }
 }else if(Id==TEXT("RES079")){
  A.Tige(M+Z*.06,M+Z*.21,.45,.47,Ardoise,16);
  A.Tige(M+Z*.21,M+Z*.23,.32,.33,Lin,16);
  for(int I=0;I<6;++I)A.Amande(M+X*.61+Z*.15+Y*(I*.10-.25),M+X*.94+Z*.14+Y*(I*.10-.25),.078,.068,I,Or,7);
 }else if(Id==TEXT("MAR")){
  // Le présentoir de la banque fait face à la rue. Garder le lot
  // dégagé du clavier, à l'opposé des tuyaux et du pied du cadran.
  const FVector Socle=M+X*(Glace?.79:-.79);
  A.Tige(Socle+Z*.04,Socle+Z*.19,.32,.26,Cuir,12);
  A.Tige(Socle+Z*.19,Socle+Z*.22,.30,.30,Or,12);
  A.Tige(Socle+Z*.22,Socle+Z*.24,.28,.28,Glace?Rouge:Ardoise,12);
  if(!Glace){
   A.Dalle(M+Z*.073,X*.48,Y*.3,Z*.023,FColor(27,76,55,5));
   for(int I=0;I<3;++I){
    const FVector P=M+X*(.44+.14*I);
    A.Tige(P+Z*.05,P+Z*(.14+.06*I),.067,.067,Or,10);
   }
   return;
  }
  for(int J=-5;J<=2;++J){
   FVector P=M+X*J*.16;
   A.Dalle(P+Z*.125,X*.077,Y*.31,Z*.052,Lin);
   if(J%3)A.Dalle(P+Z*.216+Y*.08,X*.042,Y*.19,Z*.04,Encre);
   // Les tuyaux les plus longs passent au fond du clavier.
   const FVector Bout=P+Y*.31+Z*(.225-.023*J);
   A.Tige(P+Y*.31,Bout,.066,.056,Or,9);
   A.Tige(Bout,Bout+Z*.037,.071,.068,Lin,9);
   A.Tige(Bout+Z*.037,Bout+Z*.04,.047,.047,Encre,9);
  }
 }else if(Id==TEXT("DON045")){
  for(int J=0;J<4;++J){
   FVector P=M+Z*(.08+.071*J);
   A.Tenture(P+Y*.26,P-Y*.45-Z*.56,X*1.47,-Y*.35+Z*.37,J%2?Cuir:Lin,8);
  }
 }else{
  for(int S:{-1,1}){
   // Réserver le devant du comptoir au geste de remise.
   FVector P=M+X*S*.81;
   A.Tige(P+Z*.05,P+Z*.20,.182,.222,Cuir,10);
   A.Tige(P+Z*.175,P+Z*.218,.227,.227,Or,10);
   for(int I=-2;I<=2;++I){
    FVector U=P+X*I*.066+Z*.18;
    if(Id==TEXT("RES212"))A.Amande(U,U+Z*(.67+.08*(I%3)),.065,.092,I,Or);
    else A.Amande(U-Y*.13,U+Y*.16+Z*.156,.063,.067,I,Fer?Rouge:Lin);
   }
  }
 }
}

static bool Meule(const FString& Id)
{
 return Id==TEXT("RES212")||Id==TEXT("RES079")||Id==TEXT("RES345")||Id==TEXT("ANT120")||Id==TEXT("RES");
}

// Le tambour, la charge et le brin libre ont chacun un seul pivot.
// Les cotes des objets sont en mètres, les transformations en centimètres.
static void Greer(AMzZone& Zone,USceneComponent* Figure,UMaterialInterface* Matiere,const FString& Cle)
{
 FAtelier Pied{},Roue{},Lot{},Fil{};
 for(auto* A:{&Pied,&Roue,&Lot,&Fil}){
  A->Origine=FVector::ZeroVector;
  A->bConstruire=true;
 }
 const FColor Bois(96,53,42,1),Fer(76,85,101,10),Corde(225,175,96,5);
 const bool Clocher=Zone.Id==TEXT("CIT");
 const bool VersantPositif=Zone.Niveau>0.f;
 const FColor Liseret=Cle==TEXT("Feu")?FColor(240,81,27,6):Cle==TEXT("Glace")?FColor(81,209,224,4):Or;
 const FVector Axe=Z*1.25-Y*.43,Pic=Z*2.72-Y*1.55;
 const bool Moulin=Meule(Zone.Id);
 const int FondScene=Zone.Niveau>0.f?1:-1;
 for(int S:{-1,1}){
  FVector Base=X*S*.59;
  Pied.Dalle(Base-Y*.96,Z*.10,Y*.92,X*.115,Bois);
  Pied.Tige(Base-Y*.43-Z*.22,Base+Axe+Z*.03,.078,.061,Bois,7);
  if(!Moulin&&S==FondScene){
  Pied.Tige(Base-Y*1.16-Z*.24,Base+Pic+Y*.39,.12,.074,Bois,6);
  Pied.Tige(Base-Y*1.74,Base-Y*1.16+Z*1.24,.08,.071,Fer,6);
  Pied.Tige(Base+Axe,Base+Pic+Y*.39,.074,.065,Bois,6);
  Pied.Tige(Base+Pic+Y*.49,Base+Pic-Y*.19,.10,.083,Liseret,6);
   Pied.Tige(Base+Pic+Y*.39,Pic,.093,.072,Bois,7);
  }
  Pied.Tige(Axe+X*S*.37,Axe+X*S*.68,.057,.061,Fer,8);
  Roue.Tige(X*S*.38,X*S*.38+Z*.17,.048,.039,Fer,7);
  Roue.Tige(X*S*.39,X*S*.46,.238,.238,Bois,12);
  for(int I=0;I<6;++I){
   double A=I*PI/3.;
   FVector B=X*S*.46+(Z*FMath::Cos(A)+Y*FMath::Sin(A))*.187;
   Roue.Tige(B,B+X*S*.028,.035,.034,Liseret,6);
  }

 }
 Roue.Tige(-X*.423+Z*.17,X*.423+Z*.17,.036,.036,Corde,9);
 if(Moulin){
  // Teoco garde la meule du registre. Chaque autre atelier entraîne
  // un outil propre à son métier. Tous tournent autour du même palier.
  const FVector Centre=-Y*1.29+Z*.78;
  const FColor Pierre(132,123,119,2),Jonc(207,153,66,5),Agave(45,131,91,5);
  FAtelier Disque{};
  Disque.Origine=FVector::ZeroVector;
  Disque.bConstruire=true;
  Pied.Tige(Centre-X*.71,Centre+X*.71,.073,.073,Fer,9);
  for(int S:{-1,1}){
   FVector P=Centre+X*S*.55;
   Pied.Tige(P-Z*.88,P,.087,.091,Bois,7);
   Pied.Tige(P,Axe+X*S*.55,.078,.082,Bois,7);
  }
  auto Rayon=[](double A){return Z*FMath::Cos(A)+Y*FMath::Sin(A);};
  if(Zone.Id==TEXT("ANT120")){
   // Maulu. Trois godets au-dessus de l'auge, le quatrième reste percé.
   const FColor Eau=VersantPositif?FColor(221,102,45,6):FColor(84,194,235,4);
   Pied.Dalle(Centre-Z*.67,X*.453,Y*.76,Z*.10,Pierre);
   Pied.Dalle(Centre-Z*.57,X*.412,Y*.721,Z*.018,Eau);
   for(int S:{-1,1}){
    Pied.Dalle(Centre-Z*.62+X*S*.46,X*.054,Y*.79,Z*.19,Pierre);
    Pied.Dalle(Centre-Z*.62+Y*S*.76,X*.46,Y*.056,Z*.19,Pierre);
   }
   for(int I=0;I<4;++I){
    const FVector D=Rayon(I*PI*.5),U=X.Cross(D);
    const FVector P=D*.514;
    for(int S:{-1,1}){
     Disque.Tige(X*S*.31,P+X*S*.31,.064,.043,Bois,7);
     Disque.Tige(P+X*S*.31,Rayon((I+1)*PI*.5)*.514+X*S*.31,.036,.036,Or,6);
    }
    Disque.Tige(P-X*.34,P+X*.34,.043,.043,Fer,6);
    if(I!=3)Disque.Tige(P-U*.112,P+U*.115,.136,.199,VersantPositif?Cuir:Eau,9);
    if(I!=3)Disque.Tige(P+U*.096,P+U*.126,.207,.207,Or,9);
    if(I!=3)Disque.Tige(P+U*.126,P+U*.129,.17,.17,Eau,9);
   }
  }else if(Zone.Id==TEXT("RES")){
   // Tezcamixtli. Les paniers restent d'aplomb sur leurs axes libres.
   for(int S:{-1,1}){
    const FVector P=Centre+X*S*.56-Y*.65;
    Pied.Tige(P-Z*.93,P+Z*1.52,.085,.039,Bois,7);
    for(int J=-2;J<=2;++J){
     Pied.Feuille(P+Z*1.22,P+Z*(2.05-.098*J*J)+Y*J*.29,X*.127,Y*.06,Agave);
    }
   }
   Pied.Tige(Centre-X*.56-Y*.65+Z*1.41,Centre+X*.56-Y*.65+Z*1.41,.049,.049,Bois,7);
   for(int I=0;I<3;++I){
    const FVector P=Rayon(I*2.*PI/3.)*.428;
    for(int S:{-1,1}){
     Disque.Tige(X*S*.34,P+X*S*.34,.045,.032,Agave,6);
     Disque.Tige(P+X*S*.34,Rayon((I+1)*2.*PI/3.)*.428+X*S*.34,.025,.025,Corde,6);
    }
    Disque.Tige(P-X*.36,P+X*.36,.027,.027,Fer,6);
   }
  }else if(Zone.Id==TEXT("RES345")){
   // Zima. Le cuir tendu résonne sous le maillet. Les strates suivent
   // le bord de la peau et deux cornes encadrent le tambour.
   const FColor Peau=VersantPositif?FColor(169,58,29,9):FColor(156,178,191,9);
   Disque.Tige(-X*.292,X*.292,.565,.565,Cuir,20);
   for(int S:{-1,1}){
    Disque.Tige(X*S*.295,X*S*.329,.557,.557,Peau,20);
    Disque.Tige(X*S*.329,X*S*.37,.167,.111,Or,10);
    for(int I=0;I<16;++I){
     const FVector D=Rayon(I*PI/8.);
     Disque.Tige(X*S*.331+D*.22,X*S*.334+D*(I%2?.35:.49),.046,.016,I%2?Fer:Lin,6);
     Disque.Tige(D*.565,D*.565+X*S*.296+(Rayon((I+1)*PI/8.)-D)*.27,.019,.021,Jonc,5);
    }
    const FVector P=Centre+X*S*.54-Y*.29;
    Pied.Tige(P-Z*.68,P+Z*.42,.15,.098,Bois,7);
    Pied.Tige(P+Z*.42,P+Z*.87-Y*.34,.139,.077,Lin,7);
    Pied.Tige(P+Z*.87-Y*.34,P+Z*1.31-Y*.28,.081,.009,Lin,7);
   }
  }else if(Zone.Id==TEXT("RES212")){
   // Gramir. Un batteur à peignes, une gerbe en attente et le poteau du relais.
   const FVector P=Centre+X*FondScene*.59-Y*.66;
   Pied.Tige(P-Z*.91,P+Z*1.61,.118,.084,Bois,7);
   Pied.Dalle(P+Z*1.14,Y*.34,X*.078,Z*.266,Lin);
   for(int I=0;I<4;++I)Pied.Dalle(P+Z*(1.27-.086*I),Y*(.22-.019*I),X*.081,Z*.011,Fer);
   for(int I=0;I<12;++I)Pied.Tige(P+Z*.68+Rayon(I*PI/6.)*.18,P+Z*.68+Rayon((I+1)*PI/6.)*.18,.028,.028,Or,6);
   for(int I=0;I<6;++I){
    const FVector D=Rayon(I*PI/3.);
    for(int S:{-1,1})Disque.Tige(X*S*.411,X*S*.411+D*.413,.042,.043,Bois,6);
    Disque.Tige(-X*.43+D*.414,X*.43+D*.414,.052,.053,Bois,6);
    for(int J=-3;J<=3;++J)Disque.Tige(X*J*.115+D*.421,X*J*.115+D*.534,.019,.011,VersantPositif?Or:Fer,5);
   }
   for(int I=-4;I<=4;++I){
    const FVector B=Centre-Y*.74+X*I*.063-Z*.78;
    const FVector E=B+Z*(1.24+.14*FMath::Cos(I*1.83))+X*I*.038;
    Pied.Tige(B,E,.034,.025,Jonc,5);
    Pied.Amande(E,E+Z*.29,.079,.081,I,VersantPositif?Lin:Or,6);
   }
  }else{
   Pied.Tige(Centre-Z*1.01,Centre-Z*.53,.67,.61,Pierre,14);
   Pied.Tige(Centre-Y*.59+Z*.26,Centre-Y*.59+Z*.88,.105,.43,Bois,9);
   Pied.Tige(Centre-Y*.59+Z*.87,Centre-Y*.59+Z*.93,.446,.46,Liseret,9);
   for(int I=-2;I<=2;++I){
    FVector P=Centre-Y*.59+Z*.91+X*I*.136;
    Pied.Amande(P-Z*.05,P+Z*(.16+.04*(I%2)),.109,.12,I,Or);
   }
   Disque.Tige(-X*.21,X*.21,.508,.508,Pierre,18);
   for(int I=0;I<12;++I){
    const FVector D=Rayon(I*PI/6.);
    for(int S:{-1,1})Disque.Tige(X*S*.214+D*.15,X*S*.214+D*.463,.027,.017,I%3?Fer:Liseret,5);
   }
  }
  auto* Socle=Monter(Zone,Figure,Matiere,Pied);
  Monter(Zone,Socle,Matiere,Roue);
  auto* Rotor=Monter(Zone,Socle,Matiere,Disque);
  if(Zone.Id==TEXT("RES")){
   for(int I=0;I<3;++I){
    FAtelier Panier{};
    Panier.Origine=FVector::ZeroVector;
    Panier.bConstruire=true;
    Panier.Tige(-Z*.271,-Z*.098,.13,.207,Jonc,10);
    Panier.Tige(-Z*.129,-Z*.091,.213,.213,Agave,10);
    for(int S:{-1,1})Panier.Tige(X*S*.196-Z*.117,X*S*.196,.018,.018,Corde,5);
    if(I!=2||VersantPositif)for(int J=-1;J<=1;++J){
     const FVector P=X*J*.094-Z*.104;
     Panier.Amande(P,P+Z*.105,.063,.062,J,VersantPositif?Or:FColor(206,51,44,5),6);
    }
    Monter(Zone,Rotor,Matiere,Panier)->SetRelativeLocation(Rayon(I*2.*PI/3.)*42.8);
   }
  }
  if(Zone.Id==TEXT("RES345")){
   FAtelier Maillet{};
   Maillet.Origine=FVector::ZeroVector;
   Maillet.bConstruire=true;
   Maillet.Tige(FVector::ZeroVector,Z*.61,.033,.035,Bois,7);
   Maillet.Tige(Z*.61-X*.084,Z*.61+X*.084,.091,.09,Lin,9);
   Monter(Zone,Socle,Matiere,Maillet);
  }
  return;
 }
 Pied.Tige(Pic-X*.73,Pic+X*.73,.087,.086,Fer,8);
 Pied.Tige(Pic-X*.11,Pic+X*.11,.165,.165,Or,12);
 Pied.Tige(Pic+Z*.13,Axe-Y*.26,.024,.024,Corde,6);
 Pied.Tige(Axe-Y*.26,Axe-X*.58,.059,.061,Fer,7);
 Fil.Tige(FVector::ZeroVector,Z,.021,.021,Corde,5);
 if(Clocher){
  // La refonte de la cloche de Falardeau. L'Oubli en sauve le joug
  // et des lambeaux de bronze. La Mémoire remet les quarante clous.
  const FColor Bronze=VersantPositif?FColor(179,127,59,10):FColor(77,58,53,10);
  const FVector Joug=-Z*.25;
  Lot.Tige(Joug-X*.52,Joug+X*.52,.074,.072,Bois,8);
  for(int S:{-1,1}){
   Lot.Tige(FVector::ZeroVector,Joug+X*S*.37,.026,.023,Corde,6);
   Lot.Tige(Joug+X*S*.12,Joug+X*S*.12-Z*.14,.046,.043,Fer,6);
  }
  Lot.Tige(-Z*.35,-Z*.46,.19,.30,Bronze,16);
  Lot.Tige(-Z*.46,-Z*.58,.30,.32,Bronze,16);
  Lot.Tige(-Z*.52,-Z*.56,.339,.339,Or,16);
  if(VersantPositif){
   Lot.Tige(-Z*.58,-Z*.84,.32,.40,Bronze,16);
   Lot.Tige(-Z*.84,-Z*.97,.40,.51,Bronze,16);
   Lot.Tige(-Z*.97,-Z*1.02,.51,.51,Or,16);
   for(int I=0;I<40;++I){
    const double A=I*PI/20.;
    const FVector D=X*FMath::Cos(A)+Y*FMath::Sin(A);
    Lot.Tige(D*.36-Z*.76,D*.404-Z*.76,.023,.021,Liseret,5);
   }
   Lot.Tige(-Z*1.01,-Z*1.11,.049,.047,Fer,7);
   Lot.Amande(-Z*1.06,-Z*1.21,.083,.082,0,Or,8);
  }else{
   for(int I=0;I<16;++I){
    if(I%4==1||I==6||I==12)continue;
    const double A=I*PI/8.;
    const FVector D=X*FMath::Cos(A)+Y*FMath::Sin(A);
    Lot.Feuille(D*.27-Z*.53,D*.46-Z*(.78+.088*(I%4)),Z.Cross(D)*.119,D*.047,Bronze);
   }
  }
 }else{
  // Dans le puits, le neuvième sceau descend sur l'argile. Sur le
  // versant libre, ses deux moitiés laissent passer la lave.
  const FColor Jade(76,184,141,4),Cire(197,48,28,5);
  const FVector Enclume=-Y*1.55;
  Pied.Dalle(Enclume+Z*.125,X*.48,Y*.455,Z*.125,Fer);
  Pied.Dalle(Enclume+Z*.275,X*.41,Y*.39,Z*.025,VersantPositif?Liseret:Cire);
  for(int S:{-1,1}){
   FVector P=X*S*(VersantPositif?.244:.177);
   Lot.Tige(FVector::ZeroVector,P-Z*.43,.032,.032,Corde,6);
   Lot.Dalle(P-Z*.53,X*.103,Y*.159,Z*.132,Jade);
   Lot.Dalle(P-Z*.75,X*.174,Y*.352,Z*.141,Jade);
   Lot.Dalle(P-Z*.91,X*.174,Y*.352,Z*.039,VersantPositif?Fer:Cire);
   for(int R=0;R<3;++R){
    Lot.Dalle(P-Z*(.64+.093*R),X*.181,Y*.36,Z*.013,Or);
    Lot.Dalle(P+Y*(R*.17-.17)-Z*.77,X*.184,Y*.024,Z*.126,Or);
   }
  }
 }
 auto* Support=Monter(Zone,Figure,Matiere,Pied);
 Monter(Zone,Support,Matiere,Roue);
 Monter(Zone,Support,Matiere,Lot);
 Monter(Zone,Support,Matiere,Fil);
}

// Deux rôles d'un même métier partagent une seule pièce mobile.
// Avant l'arrivée du second ouvrier, le cadre sert d'appui.
static bool Binome(const FString& Id)
{
 return Id==TEXT("MAR")||Id==TEXT("ANT")||Id==TEXT("DON045")||Id==TEXT("RES227")||Id==TEXT("RES122");
}
static void Ouvrage(AMzZone& Zone,USceneComponent* Figure,UMaterialInterface* Matiere,const FString& Cle)
{
 FAtelier Cadre{},Objet{};
 for(auto* A:{&Cadre,&Objet}){
  A->Origine=FVector::ZeroVector;
  A->bConstruire=true;
 }
 const bool Gel=Cle==TEXT("Glace");
 const FColor Acier(73,77,96,10),Givre(95,217,240,4),Laque(194,27,58,5);
 const FVector Axe=-Y*1.17;
 for(int S:{-1,1}){
  const FVector Pied=Axe+X*S*.49;
  Cadre.Tige(Pied-Z*.35,Pied+Z*.84,.077,.061,Cuir,7);
  Cadre.Tige(Pied+Z*.78,Pied+Z*.88,.082,.081,Or,8);
 }
 Cadre.Tige(Axe-X*.51+Z*.76,Axe+X*.51+Z*.76,.065,.065,Acier,7);
 if(Zone.Id==TEXT("RES122")){
  // Cezo, pesée du corail contre le verre de la lagune.
  const FVector Pivot=Axe+Z*2.09;
  Cadre.Tige(Axe+Z*.72,Pivot+Z*.23,.066,.056,Or,9);
  Cadre.Tige(Pivot-X*.12,Pivot+X*.12,.143,.143,Acier,9);
  Cadre.Amande(Pivot+Z*.181,Pivot+Z*.57,.118,.136,0,Lin,8);
  Objet.Tige(-Y*.69,Y*.69,.052,.052,Or,9);
  Objet.Tige(-Z*.22,Z*.32,.037,.012,Laque,6);
  auto* Chassis=Monter(Zone,Figure,Matiere,Cadre);
  auto* BrasBalance=Monter(Zone,Chassis,Matiere,Objet);
  BrasBalance->SetRelativeLocation(Pivot*100.);
  for(int S:{-1,1}){
   FAtelier Plateau{};
   Plateau.Origine=FVector::ZeroVector;
   Plateau.bConstruire=true;
   FVector Fond=-Z*.98;
   Plateau.Tige(Fond-Z*.071,Fond,.156,.278,Or,12);
   Plateau.Tige(Fond,Fond+Z*.024,.287,.287,Acier,12);
   for(int I=0;I<3;++I){
    const double U=I*PI*2./3.;
    Plateau.Tige(FVector::ZeroVector,Fond+(X*FMath::Cos(U)+Y*FMath::Sin(U))*.27,.013,.013,Lin,5);
   }
   if(S<0){
    for(int J=-1;J<=1;++J){
     const FVector Pied=Fond+X*J*.096;
     const FVector Fourche=Pied+Z*(.22+.055*J);
     Plateau.Tige(Pied,Fourche,.046,.037,Laque,6);
     for(int C:{-1,1})Plateau.Tige(Fourche,Fourche+Y*C*.112+Z*.133,.036,.018,FColor(249,85,37,5),6);
    }
   }else{
    const int N=Cle==TEXT("Eau")?7:3;
    for(int I=0;I<N;++I){
     const FVector P=Fond+X*(I%3-1)*.121+Y*((I/3)%2-.5)*.129+Z*(.101+.13*(I/6));
     Plateau.Amande(P-Z*.078,P+Z*.094,.079,.079,I,Givre,8);
    }
   }
   auto* Pan=Monter(Zone,BrasBalance,Matiere,Plateau);
   Pan->SetRelativeLocation(Y*S*66.);
  }
  return;
 }
 if(Zone.Id==TEXT("MAR")){
  // Le chapiteau a ses dés. L'orgue a ses grelots.
  if(Gel){
   Objet.Tige(-Z*.17,Z*.104,.187,.102,Or,12);
   Objet.Tige(-Z*.18,-Z*.13,.205,.205,Givre,12);
   Objet.Tige(Z*.102,Z*.186,.067,.046,Lin,9);
   Objet.Tige(-Z*.23,-Z*.16,.054,.06,Acier,8);
  }else{
   Objet.Dalle(FVector::ZeroVector,X*.168,Y*.168,Z*.168,Lin);
   for(int S:{-1,1}){
    for(int J=-1;J<=1;++J){
     FVector Point=X*S*.168+(Y+Z)*(.09*J);
     Objet.Tige(Point,Point+X*S*.008,.033,.033,Laque,7);
     Point=Y*S*.168+(X-Z)*(.09*J);
     Objet.Tige(Point,Point+Y*S*.008,.033,.033,Encre,7);
    }
    Objet.Tige(Z*S*.168,Z*S*.177,.063,.063,Laque,9);
   }
  }
 }else if(Zone.Id==TEXT("RES227")){
  // La paraison est tournée entre les deux cannes.
  Objet.Tige(FVector::ZeroVector,X,.034,.034,Acier,8);
  Objet.Tige(X*.29,X*.46,.062,.217,Gel?Givre:Laque,10);
  Objet.Tige(X*.46,X*.68,.217,.075,Gel?Givre:Laque,10);
  for(int J=-2;J<=2;++J){
   const double L=.47+.059*J;
   const double R=.23-.032*FMath::Abs(J);
   Objet.Tige(X*L,X*(L+.024),R,R,Gel?Lin:FColor(255,156,19,6),10);
  }
 }else{
  const bool Toile=Zone.Id==TEXT("ANT");
  const bool Nuit=Cle==TEXT("Pierre");
  const FColor Suie(37,26,34,9),Pourpre(212,26,117,5);
  for(int J=-3;J<=3;++J){
   FVector P=Y*(J*.102);
   const FColor C=Toile?(Nuit?(J%2?Encre:Pourpre):(J%2?Pourpre:Lin)):
    Gel?(J%3?FColor(172,105,67,9):Lin):Suie;
   Objet.Tenture(P,P+X,Y*.106,-Z*(Toile?.37:.21),C,9);
   Objet.Tige(P+X,P+X-Z*(.13+.033*(J%2)),.015,.008,Or,5);
  }
  if(!Toile){
   // Kobor. La suie masque le pelage au Feu. La Glace révèle le dessous.
   for(int S:{-1,1}){
    for(int I=0;I<6;++I){
     const FVector P=X*(.15+.134*I)+Y*S*.321-Z*.168;
     Objet.Feuille(P,P+Y*S*.124-Z*(.12+.044*(I%3)),X*.085,Z*.043,Gel?Lin:Suie);
    }
   }
   Objet.Tige(X*.52-Z*.21,X*.52-Z*.43,.064,.052,Or,7);
   Objet.Dalle(X*.52-Z*.51,X*.119,Y*.058,Z*.131,Gel?Lin:Laque);
  }else if(Nuit){
   // La poche cousue sous le coupon dissimule la marchandise.
   Objet.Tige(X*.5-Z*.69,X*.5-Z*.344,.163,.09,Cuir,9);
   Objet.Tige(X*.5-Z*.434,X*.5-Z*.394,.122,.113,Or,8);
  }
  for(int J=0;J<=1;++J)Objet.Tige(X*J-Y*.406,X*J+Y*.406,.029,.029,Or,7);
 }
 auto* Pied=Monter(Zone,Figure,Matiere,Cadre);
 Monter(Zone,Pied,Matiere,Objet);
}

static void Coordonner(const AMzZone& Zone,USceneComponent* Premier,USceneComponent* Second,double Temps)
{
 if(!Premier)return;
 auto* Cadre=Premier->GetChildComponent(3);
 auto* Objet=Cadre->GetChildComponent(0);
 auto Paume=[&](USceneComponent* Corps){
  return Cadre->GetComponentTransform().InverseTransformPosition(
   Corps->GetChildComponent(0)->GetComponentTransform().TransformPosition(FVector(0.,-51.,118.)));
 };
 const FVector Debut=Paume(Premier);
 const FVector Fin=Second?Paume(Second):FVector(0.,-117.,84.);
 const FVector Direction=Fin-Debut;
 if(Zone.Id==TEXT("RES122")){
  // Les plateaux restent horizontaux lorsque le fléau s'incline.
  const double Angle=16.*FMath::Sin(Temps*1.64)+(Zone.Niveau>0.f?-3.:4.);
  Objet->SetRelativeRotation(FRotator(0.,0.,Angle));
  for(int I=0;I<2;++I)Objet->GetChildComponent(I)->SetRelativeRotation(FRotator(0.,0.,-Angle));
 }else if(Zone.Id==TEXT("MAR")){
  const double Phase=FMath::Fmod(Temps,3.2)/1.6;
  const double Vol=FMath::Clamp((Phase-FMath::FloorToInt(Phase)-.14)/.68,0.,1.);
  const double U=Phase>=1.?1.-Vol:Vol;
  const FVector Point=FMath::Lerp(Debut,Second?Fin:Debut,U)+Z*(19.+4.*Vol*(1.-Vol)*(Second?142.:83.));
  Objet->SetRelativeLocationAndRotation(Point,FRotator(0.,360.*Vol,360.*Vol));
 }else{
  const FQuat Base=FRotationMatrix::MakeFromXZ(Direction,Z).ToQuat();
  const FQuat Rotation=Zone.Id==TEXT("RES227")?Base*FQuat(X,Temps*2.3):Base;
  Objet->SetRelativeTransform(FTransform(Rotation,Debut,FVector(Direction.Size()*.01,1.,1.)));
 }
}

// La forge, le teinturier, les jardins et les verrières travaillent à façon.
static bool Faconnage(const FString& Id)
{
 return Id==TEXT("CIT")||Id==TEXT("ANT")||Id==TEXT("RES227")||
  Id==TEXT("RES")||Id==TEXT("ANT120")||Id==TEXT("DON045");
}

static void Apport(FAtelier& A,const FString& Id,const FString& K)
{
 const FColor Vert(61,139,64,5),Bronze(165,98,47,10),Mauve(175,47,126,5);
 const bool Feu=K==TEXT("Feu");
 if(Id==TEXT("CIT")){
  // Un fragment de la robe de la cloche, fendu le long du cerclage.
  for(int J=0;J<5;++J){
   const FVector P=X*(.078*J-.16);
   const double H=.31-.042*J+.08*(J%2);
   A.Dalle(P+Z*(H*.5),X*.041,Y*.069,Z*(H*.5),Bronze);
   A.Tige(P+Z*.07,P+Z*.115,.078,.079,Feu?Or:Lin,7);
  }
 }else if(Id==TEXT("ANT")){
  // Murex de Zoé. Le liseré du coquillage annonce la teinte du coupon.
  for(int J=-1;J<=1;++J){
   const FVector P=X*(J*.132)+Z*.097+Y*(J==0?.069:-.031);
   A.Amande(P-Z*.096,P+Z*.14,.098,.093,J,Lin,8);
   A.Tige(P+Z*.086,P+Z*.238+X*.052,.071,.004,Or,7);
   A.Tige(P-Y*.073,P-Y*.099,.053,.043,Mauve,8);
   for(int I=0;I<6;++I){
    const FVector D=X*FMath::Cos(I*PI/3.)+Y*FMath::Sin(I*PI/3.);
    A.Tige(P+D*.068,P+D*.157+Z*.067,.029,.003,Lin,5);
   }
  }
 }else if(Id==TEXT("RES227")){
  // Deux branches de verre brut avant la coupe et le polissage.
  for(int S:{-1,1}){
   const FVector P=X*S*.092,Q=P+X*S*.073+Z*.149;
   A.Tige(P,Q,.073,.055,Or,7);
   A.Tige(Q,Q-X*S*.06+Z*.234,.058,.027,Feu?Bronze:Lin,6);
   A.Tige(Q,Q+X*S*.084+Z*.112,.044,.017,Or,7);
  }
 }else if(Id==TEXT("DON045")){
  for(int J=-3;J<=3;++J){
   const FVector P=X*(.057*J);
   A.Amande(P,P+Z*(.158+.053*(J%3))+Y*.09,.078,.109,J,Feu?Encre:Lin,7);
  }
  A.Tige(-X*.24+Z*.041,X*.24+Z*.041,.049,.049,Or,7);
 }else{
  // Le porte-greffe est nu. Le greffon repart feuillu ou chargé de fruits.
  for(int I=-1;I<=1;++I){
   const FVector P=X*I*.102,Q=P+Z*(I==0?.39:.28)+X*I*.062;
   A.Tige(P,Q,.038,.014,Cuir,6);
   A.Tige(Q-Z*.121,Q+X*.063-Z*.044,.019,.013,Cuir,6);
   A.Feuille(Q,Q+Z*.109-X*.074,X*.045,Y*.027,Vert);
  }
  A.Tige(Z*.066,Z*.134,.137,.128,Or,9);
 }
}

// Le cadran du Chapitre porte douze cartons perforés et un carton muet.
// Il avance avec le tirage, puis s'arrête sur la prise de la Maison.
static void Cadran(AMzZone& Zone,USceneComponent* Table,UMaterialInterface* Matiere,bool Clair)
{
 FAtelier Cadre{},Couronne{};
 for(auto* A:{&Cadre,&Couronne}){A->Origine=FVector::ZeroVector;A->bConstruire=true;}
 const FColor Cuivre(161,76,41,10),Velours(86,21,43,5),Givre(105,189,203,4);
 const FVector Centre=X*(Clair?-1.49:1.49)+Y*(Clair?2.16:1.05)+Z*2.61;
 const FVector Pied=Centre-Z*2.61;
 Cadre.Tige(Pied-Z*.16,Pied+Z*.19,.32,.22,Cuivre,9);
 if(Clair){
  // Le cylindre passe entre les joues du buffet. Les flûtes et la
  // fenêtre de lecture restent fixes pendant le défilement des cartons.
  const FColor Indigo(17,47,78,5);
  Cadre.Tige(Pied,Centre-Z*.38,.133,.092,Cuir,9);
  Cadre.Dalle(Centre-Z*.47,X*.81,Y*.34,Z*.085,Indigo);
  Cadre.Dalle(Centre-Z*.392,X*.834,Y*.356,Z*.023,Or);
  for(int S:{-1,1}){
   const FVector Montant=Centre+X*S*.718;
   Cadre.Tige(Montant-Z*.46,Montant+Z*.16,.078,.071,Cuivre,9);
   Cadre.Tige(Montant-X*S*.13-Y*.119,Montant+X*S*.124-Y*.119,.09,.062,Or,9);
   Cadre.Tige(Montant-Z*.43,Pied+Z*1.48,.045,.069,Cuir,7);
   const FVector Guide=Centre+X*S*.576-Y*.57;
   Cadre.Tige(Guide,Guide+Y*.464,.038,.038,Or,8);
   Cadre.Tige(Guide,Guide-X*S*.109,.081,.005,FColor(236,136,43,6),8);
  }
  for(int I=-3;I<=3;++I){
   const FVector Base=Centre+Y*.266+X*I*.207-Z*.39;
   const FVector Bec=Base+Z*(1.57-.187*FMath::Abs(I));
   Cadre.Tige(Base,Bec,.082,.091,Or,10);
   Cadre.Tige(Bec-Z*.216,Bec-Z*.065,.098,.099,Indigo,10);
   Cadre.Tige(Bec-Z*.065,Bec,.107,.113,FColor(64,160,182,6),10);
   Cadre.Tige(Bec,Bec+Z*.009,.083,.083,Encre,10);
   Cadre.Dalle(Base+Z*.77-Y*.084,X*.05,Y*.01,Z*.028,Encre);
  }
  Couronne.Tige(-X*.66,X*.66,.354,.354,Indigo,26);
  for(int S:{-1,1}){
   Couronne.Tige(X*S*.516,X*S*.553,.38,.38,Or,26);
   Couronne.Tige(X*S*.553,X*S*.638,.372,.363,Givre,26);
  }
  // Le repère doré est sur les deux flasques, jamais sur le carton.
  // Il rejoint les deux becs fixes à la dernière avance.
  for(int S:{-1,1}){
   const FVector Repere=X*S*.594-Y*.379;
   Couronne.Dalle(Repere,(X+Z)*.048,Y*.009,(Z-X)*.048,FColor(255,181,31,4));
  }
  for(int J=0;J<13;++J){
   const double Angle=2.*PI*J/13.;
   const FVector Rayon=-Y*FMath::Cos(Angle)-Z*FMath::Sin(Angle);
   const FVector Large=Rayon.Cross(X);
   const FVector Billet=Rayon*.356;
   Couronne.Dalle(Billet,X*.491,Large*.079,Rayon*.011,FColor(113,179,181,6));
   // Un seul trou par note. Le treizième reste entièrement lisse.
   if(J){
    const FVector Trou=Billet+X*((J*5%9-4)*.098);
    Couronne.Tige(Trou+Rayon*.011,Trou+Rayon*.015,.054,.054,Encre,9);
   }
  }
 }else{
  Cadre.Tige(Pied,Centre+Z*.81,.117,.061,Cuir,7);
  Cadre.Tige(Centre+Y*.18,Centre-Y*.21,.12,.076,Or,9);
  Cadre.Tige(Centre+Z*.82,Centre+Z*.82-Y*.29,.061,.061,Or,8);
  Cadre.Tige(Centre+Z*.82-Y*.29,Centre+Z*.582-Y*.29,.094,.004,Velours,7);
  for(int S:{-1,1}){
   const FVector Patte=Centre+Y*.097+X*S*.68;
   Cadre.Tige(Patte-Z*.32,Patte+Z*.23,.085,.077,Cuivre,6);
   Cadre.Tige(Patte+Z*.23,Patte+Z*.41-X*S*.06,.077,.014,Or,6);
   Cadre.Tige(Patte-Z*.32,Centre-Z*.86+Y*.087,.058,.037,Cuivre,6);
  }
  Couronne.Tige(Y*.046,-Y*.05,.728,.732,Velours,26);
  Couronne.Tige(-Y*.051,-Y*.068,.651,.651,Cuivre,26);
  Couronne.Tige(-Y*.07,-Y*.177,.215,.128,Or,13);
  for(int J=0;J<13;++J){
   const double Angle=2.*PI*J/13.;
   const FVector D=Z*FMath::Cos(Angle)+X*FMath::Sin(Angle),U=Y.Cross(D);
   const FVector P=D*.49-Y*.082;
   Couronne.Dalle(P,U*.084,Y*.014,D*.139,J?Lin:Or);
   if(!J){
    Couronne.Dalle(P-Y*.021,U*.076,Y*.01,D*.118,Velours);
    Couronne.Dalle(P-Y*.036,(U+D)*.035,Y*.008,(D-U)*.035,FColor(255,181,31,4));
   }
   if(J)for(int I=-1;I<=1;++I){
    const FVector Trou=P+D*(.072*I)+U*((J+I)%2?.032:-.032);
    Couronne.Tige(Trou-Y*.014,Trou-Y*.021,.022,.022,Encre,7);
   }
   Couronne.Tige(D*.694-Y*.044,D*.694-Y*.109,.028,.026,Or,7);
  }
 }
 auto* Support=Monter(Zone,Table,Matiere,Cadre);
 const FRotator Axe(0.,Clair?72.:-84.,0.);
 const double EchelleCadran=Clair?.79:1.;
 Support->SetRelativeScale3D(FVector(EchelleCadran));
 Support->SetRelativeLocationAndRotation((Pied-Axe.RotateVector(Pied)*EchelleCadran)*100.,Axe);
 Monter(Zone,Support,Matiere,Couronne)->SetRelativeLocation((Centre-Y*.119)*100.);
 if(Clair){
  // Le voyant est fixé au socle. Le carton de la Maison reste vierge.
  FAtelier Voyant{};
  Voyant.Origine=FVector::ZeroVector;
  Voyant.bConstruire=true;
  Voyant.Dalle(FVector::ZeroVector,(X+Z)*.147,Y*.028,(Z-X)*.147,Or);
  Voyant.Dalle(-Y*.031,(X+Z)*.128,Y*.014,(Z-X)*.128,FColor(12,52,74,5));
  Voyant.Dalle(-Y*.049,(X+Z)*.088,Y*.012,(Z-X)*.088,FColor(255,154,31,6));
  auto* Sceau=Monter(Zone,Support,Matiere,Voyant);
  Sceau->SetRelativeLocation((Centre-Y*.503-Z*.483)*100.);
  Sceau->SetRelativeScale3D(FVector(.001));
 }
}

// Deux habitués se répondent devant chaque halle. Leurs accessoires
// restent attachés aux mains, sans nouvel objet de jeu ni collision.
const FName Repons(TEXT("MzRepons"));
const FName Meneur(TEXT("MzMeneur"));
const FName PisteDes(TEXT("MzPisteDes"));
#include "MzPublic.inl"
static void InstallerRepons(AMzZone& Zone,UProceduralMeshComponent* Piece,const FString& Cle,int Rang)
{
 const bool Clair=Cle==TEXT("Glace");
 InstallerPublic(Zone,Piece,Rang,Clair);
 auto* Matiere=Piece->GetMaterial(0);
 if(Rang==1){
  FAtelier Aiguille{};
  Aiguille.Origine=FVector::ZeroVector;
  Aiguille.bConstruire=true;
  Aiguille.Tige(-Z*.36,Z*.93,.076,.042,Encre,8);
  Aiguille.Tige(-Z*.33-Y*.067,Z*.88-Y*.067,.039,.025,Or,8);
  Aiguille.Dalle(Z*.93,(Z+X)*.119,(Z-X)*.119,Y*.075,Or);
  Aiguille.Dalle(Z*.93-Y*.083,(Z+X)*.068,(Z-X)*.068,Y*.016,FColor(255,183,51,6));
  Aiguille.Tige(Y*.087,-Y*.094,.141,.122,Encre,12);
  Aiguille.Tige(-Y*.094,-Y*.119,.074,.063,Or,12);
  auto* IndexLot=Monter(Zone,Piece,Matiere,Aiguille);
  IndexLot->ComponentTags.Add(Repons);
  IndexLot->ComponentTags.Add(FName(TEXT("MzIndexLot")));
  IndexLot->SetVisibility(false,true);
 }
 if(!Clair){
  // Un fût de récupération sert de piste. Les dés sont décoratifs.
  FAtelier Piste{};
  Piste.Origine=FVector::ZeroVector;
  Piste.bConstruire=true;
  Piste.Tige(Z*.014,Z*.45,.33,.41,Cuir,14);
  Piste.Tige(Z*.45,Z*.862,.41,.33,Cuir,14);
  for(double H:{.11,.41,.73}){
   const double R=H==.41?.424:.376;
   Piste.Tige(Z*H,Z*(H+.046),R,R,Encre,14);
  }
  Piste.Tige(Z*.85,Z*.92,.46,.46,Or,16);
  Piste.Tige(Z*.92,Z*.93,.423,.423,FColor(26,76,66,7),16);
  auto* Fut=Monter(Zone,Piece,Matiere,Piste);
  Fut->ComponentTags.Add(Repons);
  Fut->ComponentTags.Add(PisteDes);
  for(int N=0;N<2;++N){
   FAtelier De{};
   De.Origine=FVector::ZeroVector;
   De.bConstruire=true;
   De.Dalle(FVector::ZeroVector,X*.062,Y*.062,Z*.062,Lin);
   auto FaceDe=[&](FVector Normale,FVector U,FVector V,int Valeur){
    auto Point=[&](int I,int J){
     const FVector P=Normale*.061+(U*I+V*J)*.033;
     De.Tige(P,P+Normale*.003,.011,.011,Valeur==1?FColor(165,34,24):Encre,7);
    };
    if(Valeur%2)Point(0,0);
    if(Valeur>=2){Point(-1,-1);Point(1,1);}
    if(Valeur>=4){Point(-1,1);Point(1,-1);}
    if(Valeur==6){Point(-1,0);Point(1,0);}
   };
   FaceDe(Z,X,Y,1);FaceDe(-Z,X,Y,6);
   FaceDe(X,Y,Z,2);FaceDe(-X,Y,Z,5);
   FaceDe(Y,X,Z,3);FaceDe(-Y,X,Z,4);
   Monter(Zone,Fut,Matiere,De);
  }
  Fut->SetVisibility(false,true);
 }
 for(int S:{-1,1}){
  FAtelier Corps{},Tete{},Bras{},Autre{},Haut{},Jambes[2]{},Bottes[2]{},Pieds[2]{};
  for(auto* A:{&Corps,&Tete,&Bras,&Autre,&Haut,&Jambes[0],&Jambes[1],&Bottes[0],&Bottes[1],&Pieds[0],&Pieds[1]}){
   A->Origine=FVector::ZeroVector;
   A->bConstruire=true;
  }
  Costume(Corps,Tete,Bras,Jambes,Haut,Bottes,Pieds,Cle,S<0?2:5,false,true,&Autre);
  const FVector M=Z*1.18-Y*.51;
  for(int D:{-1,1}){
   const FVector P=M+X*D*.193-(Clair?0.:.085)*Y;
   if(Clair){
    FAtelier& Cloche=D>0?Autre:Bras;
    // Clochettes à manche de bois et battant sombre.
    Cloche.Tige(P-Z*.19,P+Z*.159,.033,.04,Cuir,8);
    const FColor Laiton=D==S?FColor(254,194,77,3):FColor(225,147,57,3);
    Cloche.Tige(P-Z*.117,P-Z*.316,.059,.15,Laiton,12);
    Cloche.Tige(P-Z*.16,P-Z*.186,.087,.103,Lin,12);
    Cloche.Tige(P-Z*.279,P-Z*.302,.145,.154,Encre,12);
    Cloche.Tige(P-Z*.316,P-Z*.35,.162,.161,Lin,12);
    Cloche.Tige(P-Z*.351,P-Z*.354,.139,.138,FColor(52,29,32,1),12);
    Cloche.Tige(P-Z*.354,P-Z*.42,.018,.018,Encre,7);
    Cloche.Tige(P-Z*.398,P-Z*.431,.025,.044,Laiton,9);
    Cloche.Tige(P-Z*.431,P-Z*.454,.044,.017,Cuir,9);
    // Deux éclats discontinus donnent la courbure du bronze poli.
    for(double Angle:{-.72,1.04}){
     const FVector N=X*FMath::Sin(Angle)-Y*FMath::Cos(Angle);
     Cloche.Tige(P+N*.087-Z*.17,P+N*.128-Z*.256,.012,.019,FColor(255,223,135,3),6);
     Cloche.Tige(P+N*.159-Z*.317,P+N*.164-Z*.346,.019,.014,FColor(255,246,198,6),6);
    }
   }else{
    // La main libre indique le résultat sur le feutre.
    if(D!=S)continue;
    FAtelier& Coupe=D>0?Autre:Bras;
    Coupe.Tige(P-Z*.121,P+Z*.143,.053,.082,Cuir,10);
    Coupe.Tige(P+Y*.048,P+Y*.116,.033,.031,Cuir,8);
    Coupe.Tige(P-Z*.121,P-Z*.099,.076,.079,Or,10);
    Coupe.Tige(P+Z*.076,P+Z*.098,.108,.112,Or,10);
    Coupe.Tige(P+Z*.116,P+Z*.16,.13,.135,D<0?Or:FColor(194,42,37,5),10);
    Coupe.Tige(P+Z*.16,P+Z*.164,.107,.107,Encre,10);
   }
  }
  auto* Figure=Monter(Zone,Piece,Matiere,Corps);
  Figure->ComponentTags.Add(Repons);
  if(S<0)Figure->ComponentTags.Add(Meneur);
  auto* Manche=Monter(Zone,Figure,Matiere,Haut);
  Monter(Zone,Manche,Matiere,Bras);
  Monter(Zone,Manche,Matiere,Autre);
  auto* Visage=Monter(Zone,Figure,Matiere,Tete);
  // La ligne des yeux est le pivot du clignement. Les sourcils suivent
  // le visage et restent visibles même lorsque les paupières se ferment.
  FAtelier Yeux{},Arcades{};
  for(auto* A:{&Yeux,&Arcades}){
   A->Origine=FVector::ZeroVector;
   A->bConstruire=true;
  }
  for(int D:{-1,1}){
   const FVector O=X*D*(S>0?.079:.07)-Y*.305;
   Yeux.Tige(O,O-Y*.022,.038,.036,Lin,12);
   Yeux.Tige(O-Y*.022,O-Y*.028,.028,.025,Encre,12);
   Yeux.Tige(O-Y*.028+Z*.011,O-Y*.031+Z*.011,.009,.008,Lin,7);
   Arcades.Tige(O-X*D*.034,O+X*D*.01+Z*.01,.011,.016,Encre,7);
   Arcades.Tige(O+X*D*.01+Z*.01,O+X*D*.055,.016,.005,Encre,7);
  }
  Monter(Zone,Visage,Matiere,Yeux)->SetRelativeLocation(Z*169.);
  Monter(Zone,Visage,Matiere,Arcades)->SetRelativeLocation(Z*174.);
  for(int J=0;J<2;++J){
   auto* Jambe=Monter(Zone,Figure,Matiere,Jambes[J]);
   auto* Botte=Monter(Zone,Jambe,Matiere,Bottes[J]);
   Monter(Zone,Botte,Matiere,Pieds[J]);
  }
  Figure->SetVisibility(false,true);
 }
}

static void JouerRepons(AMzZone& Zone,UProceduralMeshComponent* Piece,USceneComponent* Figure,int Rang,double Temps)
{
 const int NiveauFoire=FMath::Abs(FMath::RoundToInt(Zone.Niveau));
 const bool Pret=Piece->GetRelativeScale3D().X>.985&&(Rang!=1||(NiveauFoire>0&&NiveauFoire<4));
 if(Figure->IsVisible()!=Pret)Figure->SetVisibility(Pret,true);
 if(!Pret)return;
 const bool Glace=Zone.Niveau>0.f;
 const double ReculHalle=Rang==1?-(16.84+4.65*NiveauFoire):Rang==5&&!Glace?8.86:7.47;
 // L’index avance sur les douze signes, sans distribuer le lot central.
 auto CentreIndex=[&](){
  const FVector2D Axe=FVector2D(Piece->GetRelativeLocation())*.01+FVector2D(0.,18.46+4.65*NiveauFoire);
  const FVector Origine=FVector(Axe,Zone.Hauteur(Axe.X,Axe.Y)+3.64)*100.-Piece->GetRelativeLocation();
  return Origine-Y*49.;
 };
 if(Figure->ComponentHasTag(TEXT("MzIndexLot"))){
  const double Battement=(Temps+.74+(Glace?1.69:.13))/(Glace?1.:2.);
  const double Fraction=FMath::Frac(Battement);
  const double Cran=FMath::FloorToDouble(Battement)+FMath::SmoothStep(.02,.31,Fraction);
  Figure->SetRelativeLocationAndRotation(CentreIndex(),FRotator((Glace?30.:-30.)*FMath::Fmod(Cran,12.),0.,0.));
  return;
 }
 const bool Clair=Glace;
 auto PoserDuo=[&](USceneComponent* Acteur,double S,double Cycle,FVector* PointLacher){
  auto Accent=[&](double Instant){
   return FMath::SmoothStep(Instant,Instant+.19,Cycle)-FMath::SmoothStep(Instant+.19,Instant+.44,Cycle);
  };
  const double Attaque=Rang==5?Accent(.21)+.66*Accent(.92):Accent(.12)+Accent(.63)+Accent(1.22);
  const double Ecoute=FMath::SmoothStep(1.56,2.12,Cycle)-FMath::SmoothStep(3.51,3.99,Cycle);
  // L’allée de la seconde halle longe une traverse en surplomb.
  // Laisser un pas libre entre la traverse et les bottes.

  const FVector2D Place=FVector2D(Piece->GetRelativeLocation())*.01+FVector2D(S*(Clair?(Rang==5?.94:1.04):(Rang==5?1.19:1.37)),-ReculHalle+(S<0?.14:-.14));
  const double Sol=Zone.Hauteur(Place.X,Place.Y);
  const double Cap=-S*(Clair?(Rang==5?68.:48.):(Rang==5?52.:72.));
  // Le joueur suit son dé puis cherche le regard de son voisin.
  // Les sonneurs inclinent le buste sur le temps fort de la réponse.
  const double Lancer=Rang==5?1.17:1.47;
  auto Fenetre=[&](double T,double Debut,double Sommet,double Fin){
   return FMath::SmoothStep(Debut,Sommet,T)-FMath::SmoothStep(Sommet,Fin,T);
  };
  const double Levee=FMath::SmoothStep(.01,.31,Cycle)-FMath::SmoothStep(1.49,1.94,Cycle);
  const double Jet=Fenetre(Cycle,Lancer-.32,Lancer+.08,Lancer+.66);
  const double Surprise=Fenetre(Cycle,Lancer+1.92,Lancer+2.21,4.);
  const double Reprise=Fenetre(Cycle,.01,.42,.98);
  const double Reponse=Fenetre(Cycle,2.04,2.37,2.93);
  const double Salut=Fenetre(Cycle,3.13,3.58,3.98);
  // L’anticipation commence avant le premier coup. La réponse du partenaire
  // occupe le demi-cycle suivant, sans arrêt des quatre mains au raccord.
  const double Preparation=FMath::Fmod(Cycle+.51,4.);
  const double Rappel=Fenetre(Preparation,.03,.48,.94);
  const double AttenteNote=Fenetre(Cycle,1.67,2.14,2.77);
  const double Relance=Fenetre(Cycle,1.07,1.58,2.21);
  const double Resultat=Rang==1?(Clair?AttenteNote:Fenetre(Cycle,1.91,2.24,2.67)):0.;
  // Le second sonneur accuse le coup après la frappe de son voisin.
  const double Sursaut=Clair?Fenetre(Cycle,2.33,2.54,2.93)+Fenetre(Cycle,3.09,3.31,3.64):0.;
  const double Inclinaison=Clair?6.*Sursaut-14.*Attaque+12.*Reponse-10.*Salut+9.*Rappel-8.*Relance:-15.*Jet+8.*Surprise-5.*Reprise;
  const FVector Bassin=Z*86.;
  const FQuat Dos=FRotator(Clair?S*(7.*Levee-5.*Ecoute-8.*Rappel+7.*Relance):0.,-S*((Clair?9.*Attaque-7.*Reponse:9.*Jet)+(Clair?44.:21.)*Resultat),Inclinaison).Quaternion();
  const FTransform Buste(Dos,Bassin-Dos.RotateVector(Bassin));
  const FTransform Base(FRotator(0.,Cap,0.),FVector(Place,Sol)*100.-Piece->GetRelativeLocation(),FVector(S<0?1.06:.96));
  const FRotator Bras(0.,0.,Clair?12.*Levee+7.*Attaque-6.*Ecoute+12.*Rappel+9.*Relance:11.*Attaque+14.*Jet-16.*Ecoute);

  const FVector Epaule=Z*136.4,Coude=Z*107.7-Y*16.2;
  FTransform AvantBras[2];
  if(!Clair){
   // La coupe bascule seule. La main libre suit la sortie du dé puis se retire.
   for(int I=0;I<2;++I){
    const double Cote=I?1.:-1.;
    const bool Coupe=Cote==S;
    const double Verser=Fenetre(Cycle,Lancer-.27,Lancer+.045,Lancer+.54);
    const double Montrer=Fenetre(Cycle,Lancer+.11,Lancer+.57,Lancer+1.08);
    const FVector Pivot=Coude+X*Cote*32.7;
    const FRotator Geste(Coupe?0.:Cote*8.*Montrer,
     Cote*(Coupe?7.-15.*Verser:17.-22.*Montrer),
     Coupe?26.*Attaque-55.*Verser+14.*Surprise:-17.+32.*Montrer+31.*Surprise);
    AvantBras[I]=FTransform(Geste,Pivot-Geste.RotateVector(Pivot));
   }
   if(PointLacher){
    const FVector Bord(S*19.3,-59.5,134.4);
    const FTransform ManchePose(Bras,Epaule-Bras.RotateVector(Epaule));
    *PointLacher=(AvantBras[S>0?1:0]*ManchePose*Buste*Base).TransformPosition(Bord);
    return;
   }
  }
  if(!Acteur)return;
  Acteur->SetRelativeTransform(Buste*Base);
  for(int J=2;J<=3;++J)Acteur->GetChildComponent(J)->SetRelativeTransform(Buste.Inverse());
  const double Regard=Clair?12.*Attaque-16.*Reponse-9.*Salut:-10.*Jet-19.*Surprise+5.*Reprise;
  auto* Visage=Acteur->GetChildComponent(1);
  if(Visage->GetNumChildrenComponents()==2){
   const double Ferme=Fenetre(Cycle,2.84,2.92,3.02);
   const double Etonnement=Clair?FMath::Max(AttenteNote,Sursaut):Surprise;
   Visage->GetChildComponent(0)->SetRelativeScale3D(FVector(1.,1.,(1.-.89*Ferme)*(1.+.16*Etonnement)));
   Visage->GetChildComponent(1)->SetRelativeLocation(Z*(174.+2.3*Etonnement-.8*Attaque));
  }
  // Pendant sa pause, le partenaire se retourne au premier coup du guet.
  // Un retard par voix évite le salut simultané des deux côtés du marché.
  double Appel=0.,Tour=0.;
  if(FMath::Abs(Zone.Niveau)>2.f&&Zone.Edifices.Num()==14){
   auto* Tribune=Zone.Edifices[Clair?9:2];
   if(Tribune&&Tribune->IsVisible()&&Tribune->GetNumChildrenComponents()>=2){
    const auto* Musicien=Tribune->GetChildComponent(1);
    if(Musicien&&Musicien->ComponentHasTag(FName(TEXT("MzOfficiant")))){
     const double Pulsation=FMath::Fmod(Temps,Clair?1.25:1.6);
     const double Retard=S<0?.09:.22;
     Appel=Ecoute*Fenetre(Pulsation,Retard,Retard+.34,Retard+.93);
     const FVector Visee=Acteur->GetComponentTransform().InverseTransformPosition(Musicien->GetComponentLocation());
     Tour=FMath::Clamp(FMath::UnwindDegrees(Visee.Rotation().Yaw+90.),-64.,64.);
    }
   }
  }
  const double Attente=-S*(12.+10.*Ecoute);
  // Au clic de la roue le joueur qui écoute relève les yeux.

  const double Fanal=Appel*(1.-Resultat);
  double CapTete=Attente-S*9.*Sursaut,Menton=-8.+Regard-12.*Sursaut;
  if(Resultat>0.){
   const FVector VersIndex=(Buste*Base).InverseTransformPosition(CentreIndex())-Z*168.+Y*12.;
   const FRotator Cible=VersIndex.Rotation();
   CapTete=FMath::Lerp(CapTete,FMath::Clamp(FMath::UnwindDegrees(Cible.Yaw+90.),-65.,65.),Resultat);
   Menton=FMath::Lerp(Menton,FMath::Clamp(Cible.Pitch,-25.,39.),Resultat);
  }
  const FRotator Cou(0.,FMath::Lerp(CapTete,Tour,Fanal),FMath::Lerp(Menton,19.,Fanal));
  Visage->SetRelativeLocationAndRotation(Z*148.-Cou.RotateVector(Z*148.),Cou);
  auto* Manche=Acteur->GetChildComponent(0);

  Manche->SetRelativeLocationAndRotation(Epaule-Bras.RotateVector(Epaule),Bras);
  if(Clair){
   // Les deux notes se relaient. Chaque main suit le pivot de son coude.
   for(int I=0;I<2;++I){
    const double Cote=I?1.:-1.;
    const double Entree=Cote==S?0.:.76;
    const double Note=Fenetre(Cycle,Entree,Entree+.33,Entree+1.06);
    const double Echo=Fenetre(Cycle,2.46,2.86,3.46);
    const double Envol=Cote==S?Rappel:Relance;
    const double Geste=FMath::Max(Note,Envol);
    const double Retour=Cote==S?Echo:AttenteNote;
    // Dégager la seconde cloche sous le coude durant la frappe.
    const double Contre=Cote==S?FMath::Max(Fenetre(Cycle,.76,1.09,1.82),FMath::Max(Relance,AttenteNote))
                              :FMath::Max(Fenetre(Cycle,0.,.33,1.06),FMath::Max(Rappel,Echo));
    const double Repos=Contre*(1.-Geste)*(1.-Retour);
    const double Ecart=Cote==S?7.:-7.;
    const FRotator Poignet(Cote*(12.*Geste-7.*Retour-8.*Repos),Cote*(21.+14.*Geste+12.*Retour+12.*Repos),
     -19.+Ecart+50.*Geste+6.*Reponse+39.*Retour-24.*Repos);
    const FVector Pivot=Coude+X*Cote*32.7;
    Manche->GetChildComponent(I)->SetRelativeLocationAndRotation(Pivot-Poignet.RotateVector(Pivot),Poignet);
   }
  }else{
   for(int I=0;I<2;++I)Manche->GetChildComponent(I)->SetRelativeTransform(AvantBras[I]);
  }
 };
 if(Figure->ComponentHasTag(PisteDes)){
  const FVector2D Centre=FVector2D(Piece->GetRelativeLocation())*.01-FVector2D(0.,ReculHalle);
  Figure->SetRelativeLocation(FVector(Centre,Zone.Hauteur(Centre.X,Centre.Y))*100.-Piece->GetRelativeLocation());
  // Le même battement commande le geste et le rebond, sans état de partie.
  for(int I=0;I<2&&I<Figure->GetNumChildrenComponents();++I){
   const double Phase=FMath::Fmod(Temps+(Rang==5?1.31:Rang==1?.74:0.)+(I?2.:0.),4.);
   const double Jour=Phase-(Rang==5?1.17:1.47);
   const double T=FMath::Clamp(Jour/.39,0.,1.);
   const double Rebond=FMath::Clamp((Jour-.39)/.16,0.,1.);
   const double Sens=I?1.:-1.;
   // Échantillonner la pose au lâcher. Le dé poursuit son vol indépendamment
   // de la main, même quand la caméra démarre en plein lancer.
   FVector Sortie=FVector::ZeroVector;
   if(T<1.){
    FVector Bord;
    PoserDuo(nullptr,Sens,Rang==5?1.17:1.47,&Bord);
    Sortie=Bord-Figure->GetRelativeLocation();
   }
   const FVector Arrivee(Sens*14.,Sens*8.,99.4);
   const FVector Position=FMath::Lerp(Sortie,Arrivee,T)+Z*(74.6*T*(1.-T)+12.55*Rebond*(1.-Rebond));
   auto* De=Figure->GetChildComponent(I);
   const double Echelle=FMath::SmoothStep(0.,.024,Jour)-FMath::SmoothStep(1.91,2.19,Jour);
   De->SetRelativeScale3D(FVector(.001+.999*Echelle));
   De->SetRelativeLocationAndRotation(Position,FRotator(360.*T+90.*I,17.*Sens+180.*T,360.*T));
  }
  return;
 }
 if(Figure->GetNumChildrenComponents()!=4||Figure->GetChildComponent(0)->GetNumChildrenComponents()!=2)return;
 const double S=Figure->ComponentHasTag(Meneur)?-1.:1.;

 const double Cycle=FMath::Fmod(Temps+(Rang==5?1.31:Rang==1?.74:0.)+(S>0?2.:0.),4.);
 PoserDuo(Figure,S,Cycle,nullptr);
}

static void Poser(AMzZone& Zone,UProceduralMeshComponent* Piece,USceneComponent* Corps,int Rang,double Temps,USceneComponent* Vendeur)
{
 const bool Rive=Zone.Id==TEXT("RES122")||Zone.Id==TEXT("RES079");
 const bool Forge=Zone.Id==TEXT("CIT")&&Zone.Niveau<0.f;
 const bool Duo=(Rang==2||Rang==5)&&Binome(Zone.Id);
 const bool Temoin=Rang==5&&!Duo;
 const bool Treuil=Rang==2,Client=Rang==4,Marche=Rang>=6||Client||Temoin;
 const int S=Rang==5||Rang==7?-1:1;
 const double T=Temps+Rang*1.54+Zone.PlacePeuple.X*.03;

 // L'acheteur traverse la rue, présente son panier, reçoit une commande
 // puis s'éloigne par la même allée. L'atelier reste du côté du marchand.
 static const bool Essai=FParse::Param(FCommandLine::Get(),TEXT("MzEtal"));
 const double Cycle=FMath::Fmod(Temps+((Essai||Zone.TempsPose>=0.)?0.:FMath::Abs(Zone.PlacePeuple.Y)*.017),16.);
 auto Transition=[&](double A,double B){return FMath::SmoothStep(A,B,Cycle);};
 const bool TravailSurPlace=Faconnage(Zone.Id);
 const double Arrivee=Transition(.48,TravailSurPlace?4.65:6.4),Depart=Transition(9.62,15.36);
 const double Reception=TravailSurPlace?Transition(4.52,5.12)-Transition(5.33,5.84):0.;
 const double Attente=TravailSurPlace?Transition(4.16,4.52)-Transition(5.84,6.09):0.;
 const double Trajet=Arrivee-Depart;
 const double Remise=Reception+Transition(6.49,7.44)-Transition(7.94,8.62);
 const double Repos=Attente+Transition(5.95,6.48)-Transition(8.62,9.14);
 const double EtalX=Zone.EcartEtal(Zone.Niveau<0.f);
 const double EtalY=Rive?-20.15:-19.35;
 const double Sens=Zone.Niveau<0.f?-1.:1.;
 // Sur les quais l'axe de la traverse impose le sens de la vente.
 // Ailleurs le comptoir tourne autour du point de remise. Le pied
 // du vendeur, les paumes et la courbe d'approche suivent ce repère.
 const double Biais=Rive?0.:Zone.Id==TEXT("MAR")?(Sens>0.?-24.:-38.):
  Zone.Id==TEXT("ANT")?-31.:Zone.Id==TEXT("DON045")?-35.:
  Zone.Id==TEXT("DON")?-21.:Zone.Id==TEXT("RES345")?-29.:
  Zone.Id==TEXT("RES212")?-24.:Zone.Id==TEXT("ANT120")?-18.:
  Zone.Id==TEXT("RES227")?-17.:Zone.Id==TEXT("CIT")?-15.:0.;
 const FVector2D PivotEtal(EtalX-.835,EtalY-.26);
 const auto RepereEtal=[&](FVector2D U){return PivotEtal+(U-PivotEtal).GetRotated(Biais);};
 const FVector2D VendeurLocal=RepereEtal(FVector2D(EtalX,EtalY));
 const FVector2D Marchand(Sens*VendeurLocal.X,VendeurLocal.Y);
 double Cap=-S*19.,Pas=0.,Amplitude=1.,Salut=0.;
 FVector2D Rel(S*10.48,S>0?-18.9:-19.6);
 if(Rang==1){
  Cap=Sens*(Biais-73.);
  Rel=Marchand;
 }else if(Duo){
  // Les deux acteurs se font face. Le premier est côté allée.
  const bool Tissu=Zone.Id==TEXT("ANT");
  const bool Balo=Zone.Id==TEXT("RES227");
  const bool Foire=Zone.Id==TEXT("MAR");
  const double Incline=Rive?-14.:Balo?-16.:Tissu?2.:Foire?-22.:-13.;
  const double Angle=Sens*(-90.+Incline);
  const FVector2D Ecart(FMath::Sin(FMath::DegreesToRadians(Angle)),-FMath::Cos(FMath::DegreesToRadians(Angle)));
  Cap=Angle+(Treuil?0.:180.);
  Rel=FVector2D(-Sens*(Rive?3.12:Balo?3.21:Tissu?3.14:3.29),Rive?-19.48:Tissu?-19.28:Balo?-19.21:-18.63)+Ecart*(Treuil?0.:2.34);
 }else if(Treuil){
  // Amener les outils devant les palissades et dégager leur profil.
  const bool Canyon=Zone.Id==TEXT("RES345"),Jardin=Zone.Id==TEXT("RES");
  const bool Source=Zone.Id==TEXT("ANT120"),Champ=Zone.Id==TEXT("RES212");
  Cap=Sens*(Canyon?84.:Jardin?101.:Source?89.:Champ?96.:Rive?112.:104.);
  Rel=FVector2D(-Sens*(Canyon?4.37:Jardin?4.02:Champ?4.83:Rive?4.54:4.64),
   Canyon?-19.64:Jardin?-19.38:Source?-19.26:Champ?-19.05:Rive?-19.78:-18.24);
 }else if(Temoin){
  // Le témoin passe après le client et libère la chaussée avant son retour.
  // Les troupeaux et les gerbes empruntent un trajet plus large.
  const bool Prairie=Zone.Id==TEXT("RES345")||Zone.Id==TEXT("RES212");
  const bool Edit=Zone.Id==TEXT("DON");
  const bool Cloche=Zone.Id==TEXT("CIT");
  const FVector2D Debut(Rive?-1.24:Prairie?-1.92:Edit?-1.62:-1.38,
   Rive?-19.13:Prairie?-18.59:Cloche?-18.33:-18.87);
  const FVector2D Fin(Rive?-.86:Prairie?-1.94:Edit?-1.07:Cloche?-1.84:-1.42,
   Rive?-20.33:Prairie?-21.08:Edit?-20.27:-20.98);
  const double Aller=Transition(4.12,6.74),Retour=Transition(9.18,11.74);
  const double Avance=Aller-Retour;
  const FVector2D D=Fin-Debut;
  Rel=Debut+D*Avance;
  Rel.X*=Sens;
  const double Route=FMath::RadiansToDegrees(FMath::Atan2(D.X,-D.Y));
  const double Appel=Transition(6.64,7.16)-Transition(8.28,8.98);
  Cap=Sens*(Route+Appel*((Edit?57.:Prairie?43.:24.)-Route)
   +180.*Transition(8.77,9.42)-180.*Transition(11.67,12.46));
  Amplitude=FMath::Clamp(Avance*(1.-Avance)*18.,0.,1.);
  Pas=Avance*D.Size()*5.12;
  Salut=Appel;
 }else if(Client){
  // L'acheteur vient de la halle, du sentier ou de l'autre bout du quai.
  // Les deux derniers pas convergent toujours sur le même panier.
  const bool Halle=Zone.Id==TEXT("RES345")||Zone.Id==TEXT("DON045");
  const bool Dune=Zone.Id==TEXT("RES227");
  const bool Source=Zone.Id==TEXT("ANT120");
  const bool Relais=Zone.Id==TEXT("RES212");
  const bool Fete=Zone.Id==TEXT("MAR");
  const bool Puits=Zone.Id==TEXT("DON");
  const bool Jardin=Zone.Id==TEXT("RES");
  const bool Teinture=Zone.Id==TEXT("ANT");
  const FVector2D Fin=RepereEtal(FVector2D(EtalX-1.67,EtalY-.52));
  // La voie centrale des deux halles passe entre les trajets des porteurs.
  // Sur l'eau, garder les deux pieds sur la traverse sèche du pont.
  const FVector2D Origine=Halle?FVector2D(0.,Zone.Id==TEXT("RES345")?-13.34:-14.35):
   Fete?FVector2D(-5.38,-20.85):Rive?FVector2D(-5.55,EtalY-.70):
   Relais?FVector2D(-6.18,-20.92):Jardin?FVector2D(-4.02,-20.46):
   Source?FVector2D(-1.98,-22.62):Puits?FVector2D(-3.78,-21.63):
   Teinture?FVector2D(-4.61,-21.08):Dune?FVector2D(-3.26,-22.15):FVector2D(-4.47,-20.88);
  const FVector2D Voie=Halle?FVector2D(0.,-19.84):Rive?FVector2D(-1.,EtalY-.84):
   Fete?FVector2D(-.37,-23.04):Teinture?FVector2D(-1.83,-22.34):
   Relais?FVector2D(-.05,-21.41):Source?FVector2D(.96,-21.39):
   Dune?FVector2D(-.67,-21.83):Jardin?FVector2D(-.63,-21.13):FVector2D(-.91,-22.06);
  const FVector2D Inter=Voie+FVector2D(Biais*.017,Biais*.012);
  const auto Chemin=[&](double U){
   return FMath::Lerp(FMath::Lerp(Origine,Inter,U),FMath::Lerp(Inter,Fin,U),U);
  };
  const FVector2D Point=Chemin(Trajet);
  const FVector2D D=FMath::Lerp(Inter-Origine,Fin-Inter,Trajet);
  const double Direction=FMath::RadiansToDegrees(FMath::Atan2(D.X,-D.Y));
  const double Face=FMath::SmoothStep(.82,1.,Trajet);
  // À la foire, rester de trois quarts devant le verdict. Le trajet
  // de retour ne commence qu'une fois le demi-tour achevé.
  const double Pivot=Zone.Id==TEXT("MAR")?
   .31*Transition(8.56,9.04)+.69*Transition(9.21,9.62):Transition(8.82,9.62);
  Cap=Sens*(FMath::Lerp(Direction,107.+Biais,Face)-180.*Pivot+180.*Transition(15.36,16.));
  const FVector2D Contact=Point+FVector2D(.14*Remise,0.).GetRotated(Biais);
  Rel=FVector2D(Sens*Contact.X,Contact.Y);
  // Intégrer la longueur parcourue, y compris au coude de la halle.
  double Longueur=0.;
  FVector2D Dernier=Origine;
  for(int I=1;I<=6;++I){
   const FVector2D Q=Chemin(Trajet*I/6.);
   Longueur+=(Q-Dernier).Size();
   Dernier=Q;
  }
  Pas=Longueur*5.1;
  Amplitude=FMath::Clamp(24.*Trajet*(1.-Trajet),0.,1.);
 }else if(Corps->ComponentHasTag(Navette)){
  // Une pause à chaque bout. La distance parcourue commande les jambes.
  const double Fin=15.8+4.65*FMath::Abs(FMath::RoundToInt(Zone.Niveau));
  const double HeureLoge=FMath::Fmod(Temps+(S>0?.34:13.84),20.);
  const bool Retour=HeureLoge>=10.;
  const double Section=HeureLoge-(Retour?10.:0.);
  const double U=FMath::Clamp(Section/8.,0.,1.);
  const double J=8.+21.7*(Retour?1.-U:U);
  const auto Piste=[&](double Index){return MzPisteLoges(S,Fin,Index);};
  const FVector Direction=Piste(J+.28)-Piste(J-.28);
  Rel=FVector2D(Piece->GetRelativeLocation())*.01-Zone.PlacePeuple+FVector2D(Piste(J));
  Cap=Direction.Rotation().Yaw+90.+(Retour?180.:0.)+180.*FMath::SmoothStep(8.86,9.87,Section);
  Amplitude=FMath::SmoothStep(0.,.18,Section)*(1.-FMath::SmoothStep(7.78,8.,Section));
  double Distance=0.;
  for(double Index=8.;Index<J;Index+=1.)Distance+=(Piste(FMath::Min(Index+1.,J))-Piste(Index)).Size();
  Pas=Distance*5.31*(Retour?-1.:1.);
  Salut=FMath::SmoothStep(7.68,8.28,Section)-FMath::SmoothStep(8.4,8.96,Section);
 }else if(Marche){
  // Deux couloirs distincts entre l'entrée et les ateliers intérieurs.
  // Chaque course comprend une halte et un demi-tour sans glisser.
  const bool Pont=Zone.Id==TEXT("RES079"),Phare=Zone.Id==TEXT("RES122");
  const bool ForgeRue=Zone.Id==TEXT("CIT"),Orgue=Zone.Id==TEXT("MAR");
  const bool Halle=Zone.Id==TEXT("DON045")||Zone.Id==TEXT("RES345");
  const double Loin=Phare?-11.9:ForgeRue?-12.4:Pont?-7.9:Orgue?-9.8:Halle?-6.5:-8.1;
  const double Proche=Pont?-17.05:Orgue?-17.8:-17.15;
  const double Largeur=Pont?.71:Phare?.78:ForgeRue?.82:Halle?1.44:1.01;
  const double Courbe=Pont||Phare||ForgeRue||Orgue?0.:Halle?1.81:.54;
  const double Periode=(Loin-Proche)/1.41+1.6;
  const auto Heure=[&](int Cote){
   return FMath::Fmod(Temps+(Orgue?6.6:0.)+FMath::Abs(Zone.PlacePeuple.Y)*.039+(Cote<0?Periode*.83:0.),2.*Periode);
  };
  const double Horloge=Heure(S);
  const bool Retour=Horloge>=Periode;
  const double Section=Horloge-(Retour?Periode:0.);
  const double Avance=FMath::Clamp(Section/(Periode-1.6),0.,1.);
  const double U=Retour?1.-Avance:Avance;
  const double Virage=FMath::SmoothStep(Periode-.99,Periode-.23,Section);
  const double Pente=Courbe*PI*FMath::Cos(U*PI)/(Loin-Proche);
  Rel=FVector2D(S*Sens*(Largeur+Courbe*FMath::Sin(U*PI)),FMath::Lerp(Proche,Loin,U));
  Cap=(Retour?0.:180.)-S*Sens*FMath::RadiansToDegrees(FMath::Atan(Pente))+180.*Virage;
  Amplitude=FMath::SmoothStep(0.,.22,Section)*(1.-FMath::SmoothStep(Periode-1.82,Periode-1.6,Section));
  Pas=(Loin-Proche)*Avance*5.31;
  // Les deux porteurs se reconnaissent seulement quand ils se croisent.
  // L'un salue à l'approche, l'autre répond au passage du premier.
  if(FMath::Abs(Zone.Niveau)>=6.99f){
   const double Autre=Heure(-S);
   const double Parcours=FMath::Clamp((Autre-(Autre>=Periode?Periode:0.))/(Periode-1.6),0.,1.);
   const double U2=Autre>=Periode?1.-Parcours:Parcours;
   const double Distance=(U2-U)*(Retour?-1.:1.)*(Loin-Proche);
   const double Signal=S>0?.94:.08;
   Salut=Amplitude*(1.-FMath::SmoothStep(.18,1.54,FMath::Abs(Distance-Signal)));
   Cap+=S*Sens*(Retour?-1.:1.)*Salut*(Halle?32.:23.);
  }
 }
 // Deux tours en charge, arrêt de contrôle en haut puis descente freinée.
 const double Course=FMath::Fmod(T+32.,9.);
 const double NiveauCharge=FMath::SmoothStep(.21,4.41,Course)-FMath::SmoothStep(5.77,8.74,Course);
 const bool Moulin=Treuil&&Meule(Zone.Id);
 const bool Tambour=Moulin&&Zone.Id==TEXT("RES345");
 const double Cadence=!Moulin?0.:Zone.Id==TEXT("ANT120")?64.:Zone.Id==TEXT("RES")?81.:Zone.Id==TEXT("RES212")?204.:176.;
 const double Battue=FMath::Pow(.5+.5*FMath::Cos(Temps*6.4),4.);
 const FRotator Tour(0.,0.,Moulin?(Tambour?42.*Battue-12.:Cadence*T+12.*FMath::Sin(3.*T)):720.*NiveauCharge);
 const FVector Poignee=Z*125.-Y*43.+Tour.RotateVector(Z*17.);
 const FVector2D Q=Zone.PlacePeuple+Rel;
 double Sol=Corps->ComponentHasTag(Navette)?Zone.HauteurSurface(Q.X,Q.Y):Zone.Hauteur(Q.X,Q.Y);
 // La passerelle noyée de Teoco prolonge les marches sur douze lattes.
 // Les chargés du registre y croisent l'acheteur avant le quai.
 if(Zone.Id==TEXT("RES079")&&Zone.Niveau<0.f&&FMath::Abs(Rel.X)<1.81){
  if(auto* Porte=Zone.Edifices[0]){
   const FVector O=Porte->GetRelativeLocation()*.01;
   const int Latte=FMath::RoundToInt((Q.Y-O.Y+4.59)/.36);
   if(Latte>=0&&Latte<12)Sol=FMath::Max(Sol,O.Z-.56+.062*Latte);
  }
 }
 if(Rang>=6){
  // Les marches de la rue nord sont en coordonnées du premier édifice.
  // La chaussée de Teoco est légèrement au-dessus du terrain.
  auto* Seuil=Zone.Edifices[Zone.Niveau<0.f?0:7];
  if(Seuil){
   const FVector Origine=Seuil->GetRelativeLocation()*.01;
   const double Ord=Q.Y-Origine.Y;
   if(Zone.Id==TEXT("CIT")||Zone.Id==TEXT("DON")||Zone.Id==TEXT("MAR")){
    const int Dalle=FMath::RoundToInt((Ord+4.)/1.12);
    if(Dalle>=0&&Dalle<14)Sol=FMath::Max(Sol,Origine.Z+(Dalle<3?-1.04+.25*Dalle:-.50));
   }else if(Zone.Id==TEXT("RES079")){
    const int MarcheQuai=FMath::Clamp(FMath::RoundToInt((Ord+.66)/.43),0,2);
    if(Ord<.45)Sol=FMath::Max(Sol,Origine.Z-.62+(MarcheQuai+1)*(Zone.Niveau<0.f?.135:.265));
   }
  }
 }
 const FVector Base=FVector(Q,Sol)*100.-Piece->GetRelativeLocation();
 Corps->SetRelativeLocationAndRotation(Base+Z*(Marche?Amplitude*2.8*FMath::Abs(FMath::Sin(Pas)):0.),FRotator(0,Cap,0));
 static const bool VerifierPas=FParse::Param(FCommandLine::Get(),TEXT("MzVerifierPas"));
 if(VerifierPas&&Rang>=6){
  const FVector Pieds=Piece->GetAttachParent()->GetComponentTransform().InverseTransformPosition(Corps->GetComponentLocation())*.01;
  UE_LOG(LogTemp,Display,TEXT("APPUIS %s %d %.2f %.2f %.3f %.3f %.3f"),*Zone.Id,Rang,Rel.X,Rel.Y,Zone.Hauteur(Q.X,Q.Y),Sol,Pieds.Z);
 }
 // Lever lent, retenue, frappe et rebond sur l'enclume.
 // Le dernier coup tombe juste avant la vente. Le geste reste continu
 // au retour du cycle (huit coups de deux secondes).
 const double Phase=FMath::Fmod(Cycle+1.63,2.);
 auto Coup=[&](double A,double B){return FMath::SmoothStep(A,B,Phase);};
 const double Frappe=67.*(Coup(.15,1.02)-Coup(1.21,1.46))
  +12.*(Coup(1.46,1.58)-Coup(1.58,1.79))-12.;
 const double Bain=FMath::SmoothStep(-.68,.71,FMath::Sin(T*1.35));
 const double Travail=Forge?Frappe:
  Zone.Id==TEXT("ANT120")?-15.+32.*FMath::SmoothStep(-.5,.94,FMath::Sin(T*2.67)):
  Zone.Id==TEXT("RES345")?-17.+26.*FMath::Sin(T*2.27):
  Zone.Id==TEXT("DON")?-21.+18.*(1.-Coup(.14,.38)+Coup(.77,1.54)):
  Zone.Id==TEXT("ANT")?-18.+71.*Bain:
  Zone.Id==TEXT("DON045")?-11.+53.*Bain:
  Zone.Id==TEXT("RES212")?-13.+7.*FMath::Sin(1.53*T):
  Zone.Id==TEXT("MAR")?-18.+9.*FMath::Sin(T*4.3):
  Zone.Id==TEXT("RES227")?6.*FMath::Sin(T*1.74):10.*FMath::Sin(T*1.77)-9.;
 const double Masse=Forge?1.:Zone.Id==TEXT("RES")?.18:Zone.Id==TEXT("ANT")?.33:.53;
 const double Poids=Masse*((TravailSurPlace?.64*(Transition(.12,.55)-Transition(5.12,5.43)):0.)+Transition(7.26,7.66)-Transition(7.66,8.29));
 const bool Jongle=Duo&&Zone.Id==TEXT("MAR");
 const double Battement=FMath::Cos(Temps*(PI/1.6))*(Treuil?1.:-1.);
 const double Levee=Rive?2.+(Treuil?-1.:1.)*16.*FMath::Sin(Temps*1.64):Jongle?4.+34.*Battement:Zone.Id==TEXT("RES227")?
  4.+9.*FMath::Sin(Temps*2.3):7.+29.*FMath::Sin(Temps*2.28+(Treuil?0.:.76));
 const double Montrer=Zone.Id==TEXT("RES345")?36.:Zone.Id==TEXT("CIT")?
  27.+16.*FMath::Sin(Temps*6.):Zone.Id==TEXT("RES212")?-7.:Zone.Id==TEXT("RES")?-8.:24.;
 const double Geste=Temoin?-6.+Salut*Montrer+Amplitude*3.*FMath::Sin(Pas):Duo?Levee:Client?-6.+11.*Remise-8.*Poids+Amplitude*2.*FMath::Sin(Pas):
  Marche?-10.+3.*Amplitude*FMath::Sin(Pas)+Salut*(S>0?26.:19.):
  Rang==1&&FMath::Abs(Zone.Niveau)>=4.?FMath::Lerp(Travail,-21.+35.*Remise,Repos):Travail;
 // Le bassin reste au-dessus des pieds. Le plan de travail conserve
 // son repère fixe, même quand le marchand se penche vers le client.
 const double Appui=Rang==1?(FMath::Abs(Zone.Niveau)>=4.?Repos:0.):0.;
 // Les deux pieds restent au sol quand le porteur présente sa charge.
 const double Impulsion=Transition(6.26,6.59)-Transition(6.59,7.14);
 const double Depose=Transition(8.38,8.78)-Transition(8.78,9.32);
 const double Charge=Temoin?Zone.Id==TEXT("RES212")?1.:Zone.Id==TEXT("ANT120")?.85:.44:.38;
 const double Inclinaison=Duo?-4.+.21*Levee:Treuil?-.094*(Poignee.Y+26.):Client?-10.*Remise-5.*Poids:
  Temoin?Charge*(-8.-12.*Impulsion+14.*Salut-11.*Depose):
  Rang>=6?-6.+3.*FMath::Cos(2.*Pas)*Amplitude+9.*Salut:Rang==1?
  FMath::Lerp(Forge?-9.+.31*Frappe:-4.+.065*Travail,-5.-11.*Remise,Appui):0.;
 // À la Foire, le forain se redresse et montre sa prise au joueur.
 const bool TirageMaison=Zone.Id==TEXT("MAR")&&FMath::Abs(Zone.Niveau)>=4.;
 const double Victoire=TirageMaison?Transition(7.81,8.48)-Transition(9.76,10.36):0.;
 const double Defaite=TirageMaison&&Client?Transition(7.84,8.42)-Transition(9.35,10.05):0.;
 // La déception gagne les épaules après le regard, puis se dissipe en chemin.
 const double Deception=TirageMaison&&Client?Transition(8.66,9.31)-Transition(11.43,13.12):0.;
 const FRotator Dos(0.,0.,Inclinaison+(Rang==1?9.*Victoire:0.)-5.*Defaite-6.*Deception);
 const FVector Hanche=Z*86.;
 // Au retour du coup et sous le poids du colis, le bassin s'abaisse.
 // À l’arrêt les deux appuis encadrent la charge. La distance
 // hanche-cheville doit rester inférieure aux deux segments réunis.
 const double DecalagePied=TirageMaison?(Client?10.*(1.-Amplitude):Rang==1?12.:0.):0.;
 const double DescentePied=76.-FMath::Sqrt(76.*76.-DecalagePied*DecalagePied);
 const double Amorti=DescentePied+(Temoin?Charge*(6.*Impulsion+4.2*Depose+1.7*Salut):Client?4.1*Poids+.35*Remise+2.6*Deception:Rang==1?
  3.*Remise*Appui+(Forge?10.5*(1.-Appui)*(Coup(1.24,1.46)-Coup(1.46,1.88)):0.):0.);
 const FTransform Buste(Dos,Hanche-Dos.RotateVector(Hanche)-Z*Amorti);
 {
  const FTransform Debout(FRotator(0.,Cap,0.),Corps->GetRelativeLocation());
  Corps->SetRelativeTransform(Buste*Debout);
  if(Rang<=2)Corps->GetChildComponent(3)->SetRelativeTransform(Buste.Inverse());
  if(Treuil&&!Duo){
   auto* Support=Corps->GetChildComponent(3);
   const double H=125.+106.*NiveauCharge;
   Support->GetChildComponent(0)->SetRelativeLocationAndRotation(Z*125.-Y*43.,Tour);
   if(Moulin){
    auto* Rotor=Support->GetChildComponent(1);
    const double Rotation=-Tour.Roll*.5;
    Rotor->SetRelativeLocationAndRotation(Z*78.-Y*129.,FRotator(0.,0.,Rotation));
    for(int I=0;I<Rotor->GetNumChildrenComponents();++I)
     Rotor->GetChildComponent(I)->SetRelativeRotation(FRotator(0.,0.,-Rotation));
    if(Tambour){
     const int Face=Zone.Niveau>0.f?-1:1;
     Support->GetChildComponent(2)->SetRelativeLocationAndRotation(
      Z*32.-Y*151.+X*Face*61.,FRotator(Face*(-21.+40.*Battue),0.,0.));
    }
   }else{
    Support->GetChildComponent(1)->SetRelativeLocation(Z*H-Y*155.);
   auto* Brin=Support->GetChildComponent(2);
   Brin->SetRelativeLocation(Z*H-Y*155.);
    Brin->SetRelativeScale3D(FVector(1.,1.,(272.-H)*.01));
   }
  }
 }
 // Le regard précède le geste. Le vendeur quitte son outil des yeux,
 // salue, puis suit le lot. Le client acquiesce après le transfert.
 const double Accueil=FMath::Abs(Zone.Niveau)>=4.?
  Transition(4.15,5.45)-Transition(7.12,7.73):0.;
 const double Accord=Transition(7.54,7.86)-Transition(7.86,8.34);
 const double Suivi=Transition(6.7,7.31)-Transition(8.32,9.29);
 double Baisse=4.+2.*FMath::Sin(T*1.43),Tourne=5.*FMath::Sin(T*.73);
 if(Rang==1){
  Baisse=14.-17.*Accueil+6.*Suivi+3.*FMath::Sin(T*1.96);
  Tourne=-Sens*FMath::Lerp(4.,24.,Accueil);
  if(TirageMaison){
   const double AuRevoir=Transition(8.85,9.28)-Transition(9.91,10.42);
   const double Complicite=Transition(8.35,8.91)-Transition(9.62,10.21);
   Tourne+=Sens*(18.*AuRevoir+31.*Complicite+32.*(1.-Complicite));
   Baisse+=(Sens>0.?4.:0.)*Victoire-10.*AuRevoir-13.*Victoire*(1.-AuRevoir);
  }
 }else if(Client){
  Tourne=Sens*(21.*(1.-Trajet)-5.*Suivi);
  Baisse=3.+12.*Suivi+13.*Accord;
  if(TirageMaison){
   // Suivre le sceau qui monte, puis regarder le panier vide.
   const double Verdict=Transition(7.77,8.31)-Transition(9.23,9.69);
   const double Regret=Transition(8.48,9.04)-Transition(9.42,9.99);
   Tourne+=Sens*(54.*Regret-31.*Trajet*(1.-Regret));
   Baisse+=15.*(Transition(9.01,9.46)-Transition(10.51,11.36))-18.*Verdict;
  }
 }else if(Duo){
  Baisse=Jongle?-22.*FMath::Square(FMath::Sin(Temps*PI/1.6)):11.-Levee*.19;
  Tourne=7.*FMath::Sin(Temps*1.3+Rang);
 }else if(Treuil){
  Baisse=Moulin?13.+4.*FMath::Sin(T*2.):-16.*NiveauCharge+6.;
 }else if(Temoin){
  Tourne=Sens*(19.*Salut-14.*(1.-Salut));
  Baisse=13.-18.*Salut;
 }else if(Marche){
  Tourne+=S*Sens*21.*Salut;
  Baisse+=9.*Salut;
 }
 const FVector Cou=Z*148.;
 const FRotator Regard(0.,Tourne,-Baisse);
 auto* Visage=Corps->GetChildComponent(Rang<=2?4:3);
 Visage->SetRelativeLocationAndRotation(Cou-Regard.RotateVector(Cou),Regard);
 if(Rang==1&&Zone.Id==TEXT("MAR")&&Visage->GetNumChildrenComponents()==2){
  // Le sourire de la Maison ne vient qu’après la saisie du lot.
  // Le coin visible depuis le parvis se relève le premier.
  for(int J=0;J<2;++J){
   const double Cote=J?1.:-1.;
   const double Sourire=(Cote*Sens>0.?29.:12.)*Victoire;
   Visage->GetChildComponent(J)->SetRelativeRotation(FRotator(Cote*(3.+Sourire),0.,0.));
  }
 }
 if(Client&&Zone.Id==TEXT("MAR")&&Visage->GetNumChildrenComponents()==4){
  // Deux demi-lèvres pivotent au centre de la bouche. Le sourcil
  // se soulève côté nez au verdict avant que le voyageur se détourne.
  const double Doute=TirageMaison?Transition(7.67,8.28)-Transition(11.86,13.24):0.;
  for(int J=0;J<2;++J){
   const double Cote=J?1.:-1.;
   Visage->GetChildComponent(2*J)->SetRelativeRotation(FRotator(Cote*(12.-39.*Doute),0.,0.));
   Visage->GetChildComponent(2*J+1)->SetRelativeLocationAndRotation(
    FVector(Cote*3.,-32.,173.6+2.4*Doute),FRotator(Cote*(6.-24.*Doute),0.,0.));
  }
 }
 for(int J=0;J<3;++J){
  const FVector Pivot=Z*(J?86.:136.);
  const double Angle=J?(J==1?-1.:1.)*21.*FMath::Sin(Pas)*Amplitude:Geste;
  if(J){
   // Deux segments de 38 cm, cheville à 10 cm du sol.
   // Le genou avance pendant l'abaissement du bassin.
   const double HauteurPied=76.-Amorti;
   const double PorteePied=FMath::Sqrt(HauteurPied*HauteurPied+DecalagePied*DecalagePied);
   const double Flexion=FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(PorteePied/76.,0.,1.)));
   const double AppuiPied=(J==1?-1.:1.)*FMath::RadiansToDegrees(FMath::Atan2(DecalagePied,HauteurPied));
   const double Balancier=Marche?Angle:0.;
   const FRotator Jambe(0.,0.,Balancier+AppuiPied+Flexion);
   const FVector Genou=Z*48.;
   const FTransform PasLocal(Jambe,Pivot-Jambe.RotateVector(Pivot)-Z*Amorti);
   auto* Cuisse=Corps->GetChildComponent(J);
   Cuisse->SetRelativeTransform(PasLocal.GetRelativeTransform(Buste));
   const FRotator Tibia(0.,0.,-2.*Flexion);
   auto* Botte=Cuisse->GetChildComponent(0);
   Botte->SetRelativeLocationAndRotation(Genou-Tibia.RotateVector(Genou),Tibia);
   const FVector Cheville=Z*10.;
   const FRotator Semelle(0.,0.,Flexion-AppuiPied-Balancier*.82);
   Botte->GetChildComponent(0)->SetRelativeLocationAndRotation(Cheville-Semelle.RotateVector(Cheville),Semelle);
   continue;
  }
  {
   // Résolution dans le plan des deux bras. Même prise à deux mains
   // sur la barre, les coudes ne tournent plus autour de l'épaule en bloc.
   const FVector Epaule=Z*136.4,Coude=Z*107.7-Y*16.2,Paume=Z*118.-Y*51.;
   const double L1=(Coude-Epaule).Size(),L2=(Paume-Coude).Size();
   const FRotator Elan(0.,0.,Geste);
   FVector Cible=Epaule+Elan.RotateVector(Paume-Epaule);
   if(Treuil&&!Duo)Cible=Buste.InverseTransformPosition(Poignee);
   else if(Temoin)Cible+=Y*(9.*Charge-6.*Salut)+Z*(3.*Salut-4.*Charge);
   else if(Rang>=6)Cible+=Y*6.+Z*(1.8*Amplitude*FMath::Sin(Pas*2.));
   else if(Client)Cible+=Y*(8.*Poids-6.*Remise)+Z*(2.*Remise-3.*Poids);
   else if(Rang==1&&Appui>0.)Cible-=Y*(9.*Remise);
   else if(Forge){
    // Centre du fer à 72 cm du corps. Sous le marteau, 82 cm
    // d'enclume et 6 cm de métal chauffé.
    const double Contact=(Coup(1.19,1.46)-Coup(1.46,1.69))*(1.-Appui);
    Cible=FMath::Lerp(Cible,Buste.InverseTransformPosition(FVector(0.,-72.,107.)),Contact);
   }
   if(Rang==1&&TirageMaison){
    // Le forain brandit le lot. Le facteur d'orgue lui imprime trois
    // petites pressions du soufflet avant le silence du carton plein.
    const double Pression=Transition(8.34,8.46)-Transition(8.46,8.63)
     +Transition(8.68,8.8)-Transition(8.8,8.98)
     +Transition(9.03,9.19)-Transition(9.19,9.43);
    const FVector Presentation=Sens>0.?FVector(0.,-66.,141.-5.*Pression):FVector(0.,-62.,155.);
    Cible=FMath::Lerp(Cible,Presentation,Victoire);
   }
   // Dès que le carton s'arrête, le client retire le plateau vers sa taille.
   // Les deux silhouettes restent distinctes pendant la montée du lot.
   if(TirageMaison&&Client){
    // Dès la prise, le plateau quitte les doigts du marchand par le bas.
    const double Retrait=Transition(7.57,8.12)-Transition(9.28,9.95);
    Cible+=Y*(13.*Retrait)-Z*(12.*Retrait);
   }
   if(TirageMaison&&Rang==1){
    const double Accroche=Transition(7.32,7.73)-Transition(7.91,8.25);
    Cible+=Z*((Sens>0.?11.:14.)*Accroche);
   }
   const FVector But=Cible-Epaule;
   const double Distance=FMath::Clamp(But.Size(),FMath::Abs(L1-L2)+.01,L1+L2-.01);
   auto Axe=[](FVector U){return FMath::Atan2(U.Z,-U.Y);};
   const double Alpha=Axe(But)-FMath::Acos(FMath::Clamp((L1*L1+Distance*Distance-L2*L2)/(2.*L1*Distance),-1.,1.));
   const FRotator Haut(0.,0.,FMath::RadiansToDegrees(Alpha-Axe(Coude-Epaule)));
   const FTransform Manche(Haut,Epaule-Haut.RotateVector(Epaule));
   const FVector Pli=Manche.TransformPosition(Coude);
   const double Beta=Axe(Epaule+But.GetSafeNormal()*Distance-Pli)-Axe(Paume-Coude);
   const FRotator Bas(0.,0.,FMath::RadiansToDegrees(Beta));
   const FTransform Prise(Bas,Pli-Bas.RotateVector(Coude));
   auto* AvantBras=Corps->GetChildComponent(0);
   AvantBras->SetRelativeTransform(Prise);
   AvantBras->GetChildComponent(Rang==1||Client?1:0)->SetRelativeTransform(Manche.GetRelativeTransform(Prise));
  }
 }
 if(Rang==1){
  // Poser l'outil pendant la vente. Il reste au poste quand les mains
  // remontent, puis revient dans les paumes avant la reprise du travail.
  auto* Bras=Corps->GetChildComponent(0);
  if(Bras->GetNumChildrenComponents()){
   auto* Outil=Bras->GetChildComponent(0);
   FTransform Pose=FTransform::Identity;
   if(FMath::Abs(Zone.Niveau)>=4. && ((Cycle>=6.48 && Cycle<=(TirageMaison?10.72:8.62))||(TravailSurPlace&&Cycle>=4.52&&Cycle<=5.84))){
    const FVector Axe=Z*136.;
    const FRotator R(0.,0.,-21.);
    const FTransform Bas(R,Axe-R.RotateVector(Axe));
    Pose=Bas.GetRelativeTransform(Bras->GetRelativeTransform()*Buste);
   }
   if(Forge){
    // Le marteau finit à plat. Le manche pivote dans les paumes.
    const double Contact=(Coup(1.23,1.46)-Coup(1.46,1.74))*(1.-Appui);
    if(Contact>0.){
     const FQuat R=FQuat::Slerp(FQuat::Identity,(Bras->GetRelativeTransform()*Buste).GetRotation().Inverse(),Contact);
     const FVector Main(0.,-51.,118.);
     Pose=FTransform(R,Main-R.RotateVector(Main));
    }
   }
   Outil->SetRelativeTransform(Pose);
   auto* Table=Corps->GetChildComponent(3);
   if(Zone.Id==TEXT("MAR")){
    auto* Lecteur=Table->GetChildComponent(0);
    auto* Roue=Lecteur->GetChildComponent(0);
    const double Tirage=Transition(2.1,7.28);
    const double Cliquet=Transition(7.28,7.42)-Transition(7.42,7.65);
    if(Lecteur->GetNumChildrenComponents()==2){
     // Douze avances entre 2,10 et 7,28 s, puis le carton muet.
     const double PasLecture=12.*FMath::Clamp((Cycle-2.1)/5.18,0.,1.);
     const double IndexLecture=FMath::FloorToDouble(PasLecture);
     const double AvanceLecture=FMath::SmoothStep(.31,1.,PasLecture-IndexLecture);
     Roue->SetRelativeRotation(FRotator(0.,0.,360.*(1.+IndexLecture+AvanceLecture)/13.));
     const double SignalMaison=FMath::Abs(Zone.Niveau)>=4.?
      Transition(7.28,7.57)-Transition(9.83,10.53):0.;
     Lecteur->GetChildComponent(1)->SetRelativeScale3D(FVector(.001+.999*SignalMaison));
    }else Roue->SetRelativeRotation(FRotator(720.*Tirage+3.*Cliquet,0.,0.));
   }
   if(Forge&&Table->GetNumChildrenComponents()){
    // Les étincelles partent du fer chaud et disparaissent à la retombée.
    const double Age=Phase-1.455;
    const double Echelle=Age>=0.&&Age<.32&&Appui<.25?
     (.14+3.8*Age)*(1.-FMath::SmoothStep(.22,.32,Age)):.001;
    auto* Gerbe=Table->GetChildComponent(0);
    Gerbe->SetRelativeLocation(FVector(51.,-72.,88.-490.*FMath::Square(FMath::Clamp(Age,0.,.32))));
    Gerbe->SetRelativeScale3D(FVector(FMath::Max(.001,Echelle)));
   }
  }
 }
 if(Client){
  // Un objet unique passe du comptoir au panier. Calcul après les
  // articulations pour éviter un retard d’une image lorsque le client pivote.
  auto* Bras=Corps->GetChildComponent(0);
  if(Bras->GetNumChildrenComponents()!=(TravailSurPlace?4:3))return;
  auto* Lot=Bras->GetChildComponent(0);
  // Le treizième lot quitte le plateau vers la banque. Les deux
  // versants diffèrent par ce que voit le joueur avant le tirage.
  const bool Banque=Zone.Id==TEXT("MAR");
  const double Passage=Banque?1.-Transition(7.32,7.65):Transition(7.13,7.42);
  const double Visible=Banque?Transition(.1,.56)-Transition(14.5,15.25):(TravailSurPlace?Transition(6.32,6.78):Transition(5.99,6.49))-Transition(14.65,15.29);
  const FVector2D Pieds=Zone.PlacePeuple+Marchand;
  const FVector Comptoir=FVector(Pieds,Zone.Hauteur(Pieds.X,Pieds.Y))*100.
   -Piece->GetRelativeLocation()+FVector(-Sens*61.,-21.,87.).RotateAngleAxis(Sens*Biais,Z);
  const FTransform VersPiece=Bras->GetRelativeTransform()*Corps->GetRelativeTransform();
  const FVector Main(0.,-51.,118.);
  const FVector Panier=VersPiece.TransformPosition(Main)+Z*5.;
  // Suivre la prise réelle jusqu'à la jonction des mains. Le lot
  // quitte le vendeur uniquement quand la corbeille est en dessous.
  FVector Prise=Comptoir,Depot=Comptoir;
  if(Vendeur&&Passage<1.){
   const FVector Paumes=Vendeur->GetChildComponent(0)->GetComponentTransform()
      .TransformPosition(FVector(0.,-55.,121.));
   const FVector Local=Piece->GetComponentTransform().InverseTransformPosition(Paumes);
   if(Banque){
    // Un seul lot suit les mains puis reste exposé jusqu'au prochain tour.
    const FVector Support=Vendeur->GetChildComponent(3)->GetComponentTransform()
      .TransformPosition(FVector(Sens*79.,-72.,106.));
    const FVector ArriveeLot=Piece->GetComponentTransform().InverseTransformPosition(Support);
    const double PoseLot=Transition(9.83,10.53);
    Prise=FMath::Lerp(Local+Z*3.,ArriveeLot,PoseLot)+Z*(12.*PoseLot*(1.-PoseLot));
   }else Prise=FMath::Lerp(Comptoir,Local,Transition(6.33,6.64));
   Depot=FMath::Lerp(Local,Comptoir,Transition(5.35,5.84));
  }
  // Le socle glisse entre les deux paires de paumes sans saut vertical.
  const FVector Centre=FMath::Lerp(Prise,Panier,Passage);
  const FQuat Vertical=FRotator(0.,Cap,0.).Quaternion();
  // Après la prise, le lot ne doit plus pivoter avec le porteur.
  const FQuat FaceLot=Banque?FQuat::Slerp(Vertical,FQuat::Identity,Transition(2.86,5.03)):Vertical;
  Bras->GetChildComponent(2)->SetRelativeLocationAndRotation(Main,VersPiece.GetRotation().Inverse()*Vertical);
  Lot->SetRelativeLocationAndRotation(VersPiece.InverseTransformPosition(Centre),
    VersPiece.GetRotation().Inverse()*FaceLot);
  Lot->SetRelativeScale3D(FVector(.001+.999*Visible));
  if(TravailSurPlace){
   // Le lot brut passe des paumes du visiteur à celles de l'artisan.
   // Le comptoir masque la coupe avant que la pièce finie n'apparaisse.
   auto* Brut=Bras->GetChildComponent(3);
   const FVector Lieu=FMath::Lerp(Panier,Depot,Transition(5.03,5.31));
   const double Reste=Transition(.08,.47)-Transition(5.91,6.44);
   Brut->SetRelativeLocationAndRotation(VersPiece.InverseTransformPosition(Lieu),
    VersPiece.GetRotation().Inverse()*Vertical);
   Brut->SetRelativeScale3D(FVector(.001+.999*Reste));
  }
 }
}
}

static void InstallerFigure(AMzZone& Zone,UProceduralMeshComponent* Piece,const FString& Cle,int Rang,bool Porteur)
{
 if(Rang==3){
  if(Zone.Id!=TEXT("MAR"))return;
  using namespace Village;
  FAtelier Habit{},Chef{},Mains[2]{},Manches[2]{},Cuisses[2]{};
  for(auto* A:{&Habit,&Chef,&Mains[0],&Mains[1],&Manches[0],&Manches[1],&Cuisses[0],&Cuisses[1]}){
   A->Origine=FVector::ZeroVector;
   A->bConstruire=true;
  }
  const bool Gel=Cle==TEXT("Glace");
  Costume(Habit,Chef,Mains[0],Cuisses,Manches[0],Cuisses,Cuisses,Cle,Gel?2:5,false,false,&Mains[1],&Manches[1]);
  for(int J=0;J<2;++J){
   const FVector Poing=X*(J?.193:-.193)-Y*.51+Z*1.18;
   // Au point bas, la tête du maillet affleure la peau à 1,113 m
   // ou la lame à 1,087 m. Le poignet reste hors du bord.
   const FVector Impact=Poing-Y*.46+Z*(Gel?-.048:.014)+X*(Gel?(J?.067:-.067):0.);
   Mains[J].Tige(Poing+Y*.091,Impact,.026,.019,Gel?Lin:Cuir,8);
   Mains[J].Tige(FMath::Lerp(Poing,Impact,.71),FMath::Lerp(Poing,Impact,.79),.027,.027,Encre,8);
   // Feutre sombre et bagues de laiton, dégagés des touches claires.
   const double R=Gel?.045:.066;
   const FVector CentreFrappe=Impact-Z*(Gel?0.:.015);
   Mains[J].Tige(CentreFrappe-X*R,CentreFrappe+X*R,R,R,Gel?FColor(149,54,25):FColor(105,26,32),12);
   for(double Bord:{-1.,1.}){
    const FVector Bague=CentreFrappe+X*(Bord*R);
    Mains[J].Tige(Bague,Bague+X*(Bord*.009),R*.93,R*.89,Or,12);
    Mains[J].Tige(Bague+X*(Bord*.009),Bague+X*(Bord*.014),R*.61,R*.48,Encre,8);
   }
  }
  // Les bottes et les jambes de cet officiant gardent un appui commun.
  // Le pupitre et le tambour sont décalés sur le côté de la montée.
  const FVector Pupitre=-Y*1.049;
  if(Gel){
   Habit.Tige(Pupitre,Pupitre+Z*.21,.34,.09,Cuir,12);
   Habit.Tige(Pupitre+Z*.16,Pupitre+Z*1.03,.083,.066,Or,10);
   for(int J=-3;J<=3;++J){
    const FVector Touche=Pupitre+X*J*.13+Z*1.05;
    Habit.Dalle(Touche,X*.059,Y*(.31+.021*J),Z*.037,J%2?Lin:Or);
    const FVector Bout=Touche-Y*(.31+.021*J);
    Habit.Dalle(Bout+Y*.022,X*.061,Y*.026,Z*.040,Encre);
    Habit.Dalle(Bout+Y*.022,X*.018,Y*.012,Z*.043,Or);
    Habit.Tige(Touche-Y*.24,Touche-Y*.24+Z*.045,.018,.018,Encre,7);
   }
  }else{
   Habit.Tige(Pupitre,Pupitre+Z*.37,.31,.183,Cuir,12);
   Habit.Tige(Pupitre+Z*.37,Pupitre+Z*1.06,.32,.399,FColor(136,32,30,5),16);
   Habit.Tige(Pupitre+Z*.36,Pupitre+Z*.42,.337,.345,Encre,16);
   Habit.Tige(Pupitre+Z*.41,Pupitre+Z*.43,.346,.346,Or,16);
   Habit.Tige(Pupitre+Z*.97,Pupitre+Z*1.05,.41,.419,Encre,16);
   for(int J=0;J<12;++J){
    const double Angle=J*PI/6.;
    const FVector D=X*FMath::Cos(Angle)+Y*FMath::Sin(Angle);
    Habit.Tige(Pupitre+D*.324+Z*.38,Pupitre+D*.404+Z*1.07,.018,.018,Lin,7);
   }
   Habit.Tige(Pupitre+Z*1.05,Pupitre+Z*1.103,.42,.42,Or,16);
   Habit.Tige(Pupitre+Z*1.103,Pupitre+Z*1.113,.384,.384,Lin,16);
  }
  auto* MatGuet=Piece->GetMaterial(0);
  auto* Officiant=Monter(Zone,Piece,MatGuet,Habit);
  Officiant->ComponentTags.Add(FName(TEXT("MzOfficiant")));
  const double Cote=Gel?-1.:1.;
  Officiant->SetRelativeLocationAndRotation(FVector(Cote*749.,285.,239.),FRotator(0.,-Cote*8.,0.));
  for(int J=0;J<2;++J){
   auto* Manche=Monter(Zone,Officiant,MatGuet,Manches[J]);
   Monter(Zone,Manche,MatGuet,Mains[J]);
  }
  Monter(Zone,Officiant,MatGuet,Chef);
  for(int J=0;J<2;++J){
   auto* Appui=Monter(Zone,Officiant,MatGuet,Cuisses[J]);
   Appui->SetRelativeLocation(Y*(J?6.:-6.));
  }
  return;
 }
 if(Zone.Id==TEXT("MAR")&&(Rang==1||Rang==2||Rang==5))Village::InstallerRepons(Zone,Piece,Cle,Rang);
 UE_LOG(LogTemp,Display,TEXT("ARTISAN %s %s %d"),*Zone.Id,*Cle,Rang);
 FAtelier Corps{},Tete{},Bras{},Jambes[2]{},Haut{},Bottes[2]{},Pieds[2]{};
 for(FAtelier* Partie:{&Tete,&Haut,&Bottes[0],&Bottes[1],&Pieds[0],&Pieds[1]}){
  Partie->Origine=FVector::ZeroVector;
  Partie->bConstruire=true;
 }
 Corps.Origine=Bras.Origine=Jambes[0].Origine=Jambes[1].Origine=FVector::ZeroVector;
 Corps.bConstruire=Bras.bConstruire=Jambes[0].bConstruire=Jambes[1].bConstruire=true;
 Village::Costume(Corps,Tete,Bras,Jambes,Haut,Bottes,Pieds,Cle,Rang,Zone.Id==TEXT("MAR")&&(Rang==1||Rang==4));
 if(Rang>=5&&!(Rang==5&&Village::Binome(Zone.Id)))Village::Metier(Bras,Zone.Id,Rang,Cle);

 auto* Matiere=Piece->GetMaterial(0);
 auto* Figure=Village::Monter(Zone,Piece,Matiere,Corps);
 Figure->ComponentTags.Add(Porteur?Village::Navette:Village::Marque);
 if(Porteur){
  Figure->ComponentTags.Add(FName(Rang==6?TEXT("MzLogeD"):TEXT("MzLogeG")));

 }
 auto* Manches=Village::Monter(Zone,Figure,Matiere,Bras);
 if(Rang==1){
  FAtelier Outil{};
  Outil.Origine=FVector::ZeroVector;
  Outil.bConstruire=true;
  Village::Metier(Outil,Zone.Id,Rang,Cle);
  Village::Monter(Zone,Manches,Matiere,Outil);
 }
 if(Rang==4){
  FAtelier Lot{};
  Lot.Origine=FVector::ZeroVector; Lot.bConstruire=true;
  for(int J=-1;J<=1;++J){
   const FVector P(J*.095,0.,0.);
   if(Zone.Id==TEXT("ANT")||Zone.Id==TEXT("DON045")){
    // Coupons roulés, trame claire en bout et lien de transport.
    const FVector U(0.,J*.089,.054+(J==0?.062:0.));
    const FColor Teinte=Zone.Id==TEXT("ANT")?FColor(211,43,123,5):FColor(155,84,45,5);
    Lot.Tige(U-Village::X*.212,U+Village::X*.212,.05,.05,Teinte,10);
    for(int C:{-1,1}){
     const FVector Bout=U+Village::X*(C*.212);
     Lot.Tige(Bout,Bout+Village::X*(C*.009),.045,.045,Village::Lin,10);
     Lot.Tige(U+Village::X*(C*.11),U+Village::X*(C*.135),.062,.062,Village::Or,10);
    }
   }else if(Zone.Id==TEXT("MAR")&&Cle==TEXT("Feu")){
    if(J)continue;
    // Sous la brume, la mise reste invisible dans un bloc de glace
    // dépolie. Seuls les liens du fondeur et le carton sont à découvert.
    const FVector U=Village::X,V=Village::Y,W=Village::Z;
    const FColor Givre(162,216,220,4),Lait(221,242,232,4),Ombre(79,147,170,4);
    const FColor Sangle(117,28,21,9),Rivet(230,143,55,10);
    Lot.Dalle(W*.162,U*.187,V*.149,W*.159,Givre);
    Lot.Dalle(W*.319,U*.168,V*.137,W*.026,Lait);
    Lot.Dalle(W*.043,U*.191,V*.153,W*.036,Ombre);
    for(int S:{-1,1}){
     const FVector Centre=U*S*.115+W*.172;
     Lot.Dalle(Centre,U*.018,V*.156,W*.177,Sangle);
     Lot.Dalle(Centre+W*.175,U*.021,V*.048,W*.009,Rivet);
     const FVector Flanc=U*S*.188;
     for(int I=0;I<4;++I){
      const FVector Veine=Flanc+V*(I*.059-.108)+W*(.077+.035*(I%2));
      Lot.Tige(Veine,Veine+W*(.205-.021*I)+V*.041,.013,.002,Lait,5);
     }
     for(int I=-2;I<=2;++I){
      const FVector Point=Flanc+V*(I==0?0.:I<0?-.068:.068)+W*(.189+(I==0?0.:I%2?-.061:.061));
      Lot.Tige(Point,Point+U*S*.012,.022,.019,Village::Encre,8);
     }
    }
   }else if(Zone.Id==TEXT("MAR")&&Cle==TEXT("Glace")){
    // Petit positif de la Dérive. La bouche et les bagues restent lisibles de face.
    if(J==0){
     const FVector U=Village::X,V=Village::Y,W=Village::Z;
     const FColor Laiton(252,191,84,10),Ombre(61,28,22,1),Email(16,87,111,4);
     Lot.Dalle(W*.084,U*.209,V*.078,W*.079,Ombre);
     for(double H:{.021,.145})Lot.Dalle(W*H,U*.218,V*.086,W*.015,Laiton);
     for(int I=-2;I<=2;++I){
      const FVector Pied=U*(I*.082)+W*.156;
      const FVector Bout=Pied+W*(.191+.092*(2-FMath::Abs(I)))+U*(I*.058);
      const FVector Axe=(Bout-Pied).GetSafeNormal();
      Lot.Tige(Pied,Bout,.039,.042,Laiton,10);
      Lot.Tige(Bout-Axe*.057,Bout-Axe*.025,.045,.046,Email,10);
      Lot.Tige(Bout-Axe*.025,Bout,.049,.052,Village::Lin,10);
      Lot.Tige(Bout,Bout+Axe*.004,.034,.034,Village::Encre,10);
      Lot.Dalle(Pied+Axe*.115-V*.039,U*.022,V*.005,W*.014,Village::Encre);
     }
    }
   }else if(Zone.Id==TEXT("DON")||Zone.Id==TEXT("RES122")){
    const FVector Base=Village::Y*J*.1+Village::Z*.054;
    Lot.Tige(Base-Village::X*.235,Base+Village::X*.235,.042,.042,Village::Lin,9);
    Lot.Tige(Base-Village::X*.035,Base+Village::X*.035,.053,.053,FColor(163,35,37,5),9);
   }else if(Zone.Id==TEXT("CIT")&&Cle==TEXT("Feu")){
    if(J)continue;
    Lot.Tige(P,P+Village::Z*.119,.197,.142,Village::Or,12);
    Lot.Tige(P+Village::Z*.11,P+Village::Z*.30,.146,.094,Village::Or,12);
    Lot.Tige(P+Village::Z*.28,P+Village::Z*.37,.061,.06,Village::Cuir,9);
    Lot.Tige(P+Village::Z*.047,P+Village::Z*.081,.189,.172,FColor(210,59,23,5),12);
   }else if(Zone.Id==TEXT("CIT")){
    const FVector U=P+Village::Z*(J==0?.11:.052);
    Lot.Dalle(U,Village::X*.046,Village::Y*.146,Village::Z*.05,Village::Or);
    Lot.Dalle(U+Village::Z*.051,Village::X*.027,Village::Y*.055,Village::Z*.004,Village::Cuir);
   }else if(Zone.Id==TEXT("RES")){
    // Pousses des jardins flottants livrées en motte.
    Lot.Tige(P,P+Village::Z*.117,.047,.062,Village::Cuir,8);
    const FVector Base=P+Village::Z*.098;
    for(int K=0;K<4;++K){
     const double Angle=K*1.57+J*.41;
     const FVector D(FMath::Cos(Angle),FMath::Sin(Angle),0.);
     Lot.Feuille(Base,Base+D*.128+Village::Z*(.182+.04*K),
       FVector(-D.Y,D.X,0.)*.061,Village::Z*.03,FColor(112,189,55,5));
    }
    Lot.Amande(Base+Village::Z*.16,Base+Village::Z*.34,.048,.054,J,FColor(244,108,59,5));
   }else if(Zone.Id==TEXT("RES227")){
    const FVector U=P+FVector(.033*J,0.,.29+.045*J);
    Lot.Tige(P,U,.048,.046,FColor(82,215,213,4),10);
    Lot.Tige(U,U+FVector(0.,0.,.02),.05,.05,Village::Or,10);
   }else if(Zone.Id==TEXT("RES345")){
    if(!J)continue;
    FVector Coude=P+FVector(.14*J,0.,.091);
    Lot.Tige(P,Coude,.09,.065,Village::Lin,8);
    Lot.Tige(Coude,Coude+FVector(.07*J,0.,.26),.065,.006,Village::Lin,8);
    Lot.Tige(P,P+FVector(.05*J,0.,.033),.096,.087,Village::Or,8);
   }else if(Zone.Id==TEXT("RES212")||Zone.Id==TEXT("RES079")){
    Lot.Amande(P,P+FVector(.08*J,0.,.39-.06*J),.067,.058,J,Village::Or);
   }else{
    Lot.Amande(P,P+FVector(.04*J,.016,.18+.041*J),.078,.082,J,Cle==TEXT("Feu")?FColor(214,75,33):Village::Lin);
   }
  }
  if(Zone.Id==TEXT("MAR")){
   // Le losange plein du carton muet est aussi le sceau de la Maison.
   const double Profondeur=Cle==TEXT("Glace")?.101:.167;
   const FVector Plaque=Village::Z*(Cle==TEXT("Glace")?.135:.18)-Village::Y*Profondeur;
   Lot.Dalle(Plaque,Village::X*.094,Village::Y*.011,Village::Z*.128,Village::Or);
   Lot.Dalle(Plaque-Village::Y*.014,Village::X*.08,Village::Y*.007,Village::Z*.114,Cle==TEXT("Glace")?FColor(9,64,85,5):FColor(106,12,32,5));
   Lot.Dalle(Plaque-Village::Y*.026,(Village::X+Village::Z)*.038,Village::Y*.008,(Village::Z-Village::X)*.038,FColor(255,181,31,4));
  }
  auto* Commande=Village::Monter(Zone,Manches,Matiere,Lot);
  Commande->SetRelativeLocation(FVector(0.,-51.,124.));
 }
 // Index 0 sous les avant-bras : outil ou lot. Index 1 : manches.
 Village::Monter(Zone,Manches,Matiere,Haut);
 if(Rang==4){
  FAtelier Support{};
  Support.Origine=FVector::ZeroVector;
  Support.bConstruire=true;
  Village::Metier(Support,Zone.Id,Rang,Cle);
  Village::Monter(Zone,Manches,Matiere,Support);
  if(Village::Faconnage(Zone.Id)){
   FAtelier Brut{};
   Brut.Origine=FVector::ZeroVector;
   Brut.bConstruire=true;
   Village::Apport(Brut,Zone.Id,Cle);
   Village::Monter(Zone,Manches,Matiere,Brut);
  }
 }
 for(int Cote=0;Cote<2;++Cote){
  auto* Cuisse=Village::Monter(Zone,Figure,Matiere,Jambes[Cote]);
  {
   auto* Botte=Village::Monter(Zone,Cuisse,Matiere,Bottes[Cote]);
   Village::Monter(Zone,Botte,Matiere,Pieds[Cote]);
  }
 }
 if(Rang==2){
  if(Village::Binome(Zone.Id))Village::Ouvrage(Zone,Figure,Matiere,Cle);
  else Village::Greer(Zone,Figure,Matiere,Cle);
 }
 if(Rang==1){
  FAtelier Table{};
  Table.Origine=FVector::ZeroVector;
  Table.bConstruire=true;
  Village::Etabli(Table,Zone.Id,Cle,Rang);
  auto* Etabli=Village::Monter(Zone,Figure,Matiere,Table);
  if(Zone.Id==TEXT("MAR"))Village::Cadran(Zone,Etabli,Matiere,Cle==TEXT("Glace"));
  if(Zone.Id==TEXT("CIT")&&Cle==TEXT("Feu")){
   FAtelier Etincelles{};
   Etincelles.bConstruire=true;
   Etincelles.Origine=FVector::ZeroVector;
   for(int I=0;I<17;++I){
    const double Azimut=I*2.39996;
    const FVector Direction(FMath::Cos(Azimut),FMath::Sin(Azimut),.37+.14*(I%6));
    const FVector Debut=Direction*(.19+.097*(I%7));
    Etincelles.Tige(Debut,Debut+Direction*(.071+.022*(I%4)),.016,.003,
      I%2?FColor(255,103,17,6):FColor(255,212,73,6),4);
   }
   auto* Gerbe=Village::Monter(Zone,Etabli,Matiere,Etincelles);
   Gerbe->SetCastShadow(false);
   Gerbe->SetRelativeScale3D(FVector(.001));
  }
  // Éclairer la jonction des mains sans éclaircir le fond de la rue.
  // L'établi compense déjà la flexion du bassin. La lumière y reste fixe.
  auto* Reflet=NewObject<UPointLightComponent>(&Zone);
  Reflet->SetupAttachment(Etabli);
  Reflet->SetMobility(EComponentMobility::Movable);
  const bool FoireLocale=Zone.Id==TEXT("MAR");
  const double CoteReflet=Zone.Niveau>0.f?1.:-1.;
  Reflet->SetRelativeLocation(FoireLocale?FVector(CoteReflet*59.,-68.,196.):FVector(CoteReflet*91.,-89.,191.));
  Reflet->SetIntensityUnits(ELightUnits::Candelas);
  const bool Four=Cle==TEXT("Feu");
  const bool Eau=Cle==TEXT("Eau")||Cle==TEXT("Glace");
  Reflet->SetLightColor(Four?FLinearColor(1.f,.53f,.26f):Eau?FLinearColor(.64f,.86f,1.f):FLinearColor(1.f,.80f,.52f));
  Reflet->SetIntensity(FoireLocale?2.35f:(Zone.Id==TEXT("RES")||Zone.Id==TEXT("DON")?.32f:.83f));
  Reflet->SetAttenuationRadius(185.f);
  Reflet->SetSourceRadius(44.f);
  Reflet->SetCastShadows(false);
  Reflet->SetMaxDrawDistance(3100.f);
  Reflet->RegisterComponent();
 }
 // La tête suit le buste après les membres et le plan de travail.
 auto* Visage=Village::Monter(Zone,Figure,Matiere,Tete);
 if(Zone.Id==TEXT("MAR")&&Rang==1){
  for(int Cote:{-1,1}){
   FAtelier Coin{};
   Coin.Origine=FVector::ZeroVector;
   Coin.bConstruire=true;
   Coin.Tige(FVector::ZeroVector,FVector(.078*Cote,.013,0.),.016,.009,FColor(71,26,32,8),8);
   Village::Monter(Zone,Visage,Matiere,Coin)->SetRelativeLocation(FVector(0.,-28.3,158.4));
  }
 }
 if(Zone.Id==TEXT("MAR")&&Rang==4){
  for(int Cote:{-1,1}){
   FAtelier Levre{},Sourcil{};
   Levre.Origine=Sourcil.Origine=FVector::ZeroVector;
   Levre.bConstruire=Sourcil.bConstruire=true;
   Levre.Tige(FVector::ZeroVector,FVector(.059*Cote,.009,0.),.013,.008,FColor(84,33,36,8),7);
   Sourcil.Tige(FVector::ZeroVector,FVector(.092*Cote,.018,0.),.017,.009,FColor(64,34,28,9),7);
   Village::Monter(Zone,Visage,Matiere,Levre)->SetRelativeLocation(FVector(0.,-27.6,158.4));
   Village::Monter(Zone,Visage,Matiere,Sourcil)->SetRelativeLocation(FVector(Cote*3.,-32.,173.6));
  }
 }
 if(Porteur)Figure->SetVisibility(false,true);
}

void InstallerArtisans(AMzZone& Zone,UProceduralMeshComponent* Piece,const FString& Cle,int Rang)
{
 InstallerFigure(Zone,Piece,Cle,Rang,false);
 if(Rang==1&&Zone.Id==TEXT("MAR")){
  InstallerFigure(Zone,Piece,Cle,6,true);
  InstallerFigure(Zone,Piece,Cle,7,true);
 }
}

void AnimerArtisans(AMzZone& Zone,double Temps)
{
 if(Zone.Edifices.Num()!=14||Zone.Niveau==0.f)return;
 if(Zone.Id==TEXT("MAR")&&FMath::Abs(Zone.Niveau)>2.f){
  auto* Guet=Zone.Edifices[Zone.Niveau>0.f?9:2];
  if(Guet&&Guet->IsVisible()&&Guet->GetNumChildrenComponents()>=2){
   auto* Chef=Guet->GetChildComponent(1);
   if(Chef&&Chef->ComponentHasTag(FName(TEXT("MzOfficiant")))&&Chef->GetNumChildrenComponents()==5){
    const bool Gel=Zone.Niveau>0.f;
    const double Duree=Gel?1.25:1.6;
    const double Cycle=FMath::Fmod(Temps,Duree);
    // La baguette se relève lentement, puis revient sur sa lame.
    // Au contact les deux pivots du côté actif sont à leur angle de repos.
    double Balancement=0.;
    for(int J=0;J<2;++J){
     auto* Manche=Chef->GetChildComponent(J);
     if(Manche->GetNumChildrenComponents()!=1)continue;
     const double S=J?1.:-1.;
     const double Mesure=FMath::Fmod(Cycle/Duree+(J?(Gel?.5:.61):0.),1.);
     const double Amplitude=FMath::SmoothStep(.025,.66,Mesure)-FMath::SmoothStep(.73,.985,Mesure);
     const double Geste=Amplitude*(J&&!Gel?.72:1.);
     Balancement+=S*Geste;
     const FRotator Epaule(0.,S*(Gel?9.:15.)*Geste,(Gel?8.:11.)*Geste);
     const FRotator Coude(0.,0.,(Gel?24.:18.)*Geste);
     const FVector P(S*22.2,0.,136.4),Q(S*32.7,-16.2,107.7);
     Manche->SetRelativeLocationAndRotation(P-Epaule.RotateVector(P),Epaule);
     Manche->GetChildComponent(0)->SetRelativeLocationAndRotation(Q-Coude.RotateVector(Q),Coude);
    }
    const double Public=FMath::SmoothStep(.41,.49,Cycle/Duree)-FMath::SmoothStep(.68,.86,Cycle/Duree);
    const FRotator Regard(0.,-13.*Balancement+(Gel?-24.:24.)*Public,-24.+22.*Public+4.*Balancement);
    const FVector Nuque(0.,0.,148.);
    Chef->GetChildComponent(2)->SetRelativeLocationAndRotation(Nuque-Regard.RotateVector(Nuque),Regard);
   }
  }
 }
 USceneComponent* Vendeur=nullptr;
 USceneComponent* Premier=nullptr;
 USceneComponent* Second=nullptr;
 for(int Rang=1;Rang<=7;++Rang){
  if(Rang==3||FMath::Abs(Zone.Niveau)<=Rang-1)continue;
  auto* Piece=Zone.Edifices[(Zone.Niveau>0?7:0)+Rang-1];
  if(!Piece||!Piece->IsVisible())continue;
  USceneComponent* Piste=nullptr;
  for(int I=0;I<Piece->GetNumChildrenComponents();++I){
   auto* Figure=Piece->GetChildComponent(I);
   if(Figure&&Figure->ComponentHasTag(TEXT("MzPublic"))){Village::PlacerPublic(Zone,Piece,Figure,Rang,Temps);continue;}
   if(Figure&&Figure->ComponentHasTag(Village::Navette)){
    const int32 PhaseLoge=FMath::Abs(FMath::RoundToInt(Zone.Niveau));
    const bool Actif=PhaseLoge>=1&&PhaseLoge<=3&&Piece->GetRelativeScale3D().X>.985;
    if(Figure->IsVisible()!=Actif)Figure->SetVisibility(Actif,true);
    if(Actif)Village::Poser(Zone,Piece,Figure,Figure->ComponentHasTag(TEXT("MzLogeD"))?6:7,Temps,nullptr);
    continue;
   }
   if(Figure&&Figure->ComponentHasTag(Village::Repons)){
    if(Figure->ComponentHasTag(Village::PisteDes)){Piste=Figure;continue;}
    Village::JouerRepons(Zone,Piece,Figure,Rang,Temps);
    continue;
   }
   if(!Figure||!Figure->ComponentHasTag(Village::Marque)||Figure->GetNumChildrenComponents()!=(Rang<=2?5:4))continue;
   const bool Pret=Piece->GetRelativeScale3D().X>.985;
   if(Figure->IsVisible()!=Pret)Figure->SetVisibility(Pret,true);
   if(Pret){
    Village::Poser(Zone,Piece,Figure,Rang,Temps,Vendeur);
    if(Rang==1)Vendeur=Figure;
    if(Rang==2)Premier=Figure;
    if(Rang==5)Second=Figure;
   }
  }
  if(Piste)Village::JouerRepons(Zone,Piece,Piste,Rang,Temps);
 }
 if(Village::Binome(Zone.Id))Village::Coordonner(Zone,Premier,Second,Temps);
}
