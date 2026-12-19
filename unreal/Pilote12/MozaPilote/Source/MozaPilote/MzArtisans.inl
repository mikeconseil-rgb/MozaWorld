// Métiers des douze quartiers. Un corps et des membres articulés dans le
// repère du métier. Aucun réassemblage du maillage pendant la marche.
namespace Village
{
const FName Marque(TEXT("MzArtisan"));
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
static void Costume(FAtelier& Corps,FAtelier& Bras,FAtelier* Jambes,const FString& K,int Rang)
{
 const bool Vent=K==TEXT("Vent"),Gel=K==TEXT("Glace"),Jardin=K==TEXT("Sève");
 FColor Drap=Vent?FColor(104,62,138):Gel?FColor(46,89,144):Jardin?FColor(37,107,72):
  K==TEXT("Feu")?FColor(161,44,32):K==TEXT("Eau")?FColor(29,105,126):FColor(119,65,83);
 const FColor Tresse=Vent?FColor(237,181,105):Gel?FColor(172,228,229):Jardin?FColor(203,208,73):Or;
 const FColor Peau=Rang%2?FColor(224,148,94,8):FColor(235,178,121,8);
 if(Rang==4||Rang==6)Drap=FColor(Drap.R*.62,Drap.G*.63,Drap.B*.73);
 const FColor Peausserie(100,47,31,9);
 const double Bas=Rang==4?.46:Gel?.57:.73;
 if(Rang==4){
  // Le client porte une pèlerine à large col et un chapeau à bords.
  Corps.Tige(Z*1.79,Z*1.83,.394,.388,Peausserie,16);
  Corps.Tige(Z*1.83,Z*2.09,.27,.113,Drap,12);
  Corps.Tige(Z*1.85,Z*1.91,.265,.231,Tresse,12);
  Corps.Tige(Z*1.25,Z*1.46,.38,.24,Tresse,12);
  // La cape du voyageur descend derrière les coudes. Deux pans
  // fendus et une agrafe de métal la distinguent du tablier.
  for(int S:{-1,1}){
   const FVector A=Z*1.38+X*(S*.142)+Y*.17;
   const FVector B=Z*(S>0?.48:.61)+X*(S*.217)+Y*.395;
   Corps.Tenture(A-X*.18,B-X*.18,X*.36,Y*.085,Drap,8);
   Corps.Tenture(B-X*.18,B-X*.18-Z*.048,X*.36,Y*.012,Tresse,4);
   Corps.Tenture(A+X*(S*.14)+Y*.006,B+X*(S*.14)+Y*.006,X*(S*.024),Y*.085,Tresse,8);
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
 // Capuchon rabattant et doublure du col.
 Corps.Tige(Z*1.45+Y*.05,Z*1.72+Y*.03,.246,.243,Drap,12);
 Corps.Tige(Z*1.71+Y*.03,Z*1.88+Y*.06,.244,.152,Drap,12);
 Corps.Tige(Z*1.88+Y*.06,Z*1.93+Y*.17,.153,.036,Drap,12);
 Corps.Tenture(Y*.15+Z*1.88-X*.06,Y*.35+Z*1.38-X*.06,X*.12,Y*.17,Drap,6);
 Corps.Tige(Z*1.41,Z*1.52,.29,.254,Gel?Lin:Tresse,12);
 Corps.Tige(Z*1.51-Y*.116,Z*1.69-Y*.157,.084,.174,Peau,12);
 Corps.Tige(Z*1.69-Y*.157,Z*1.81-Y*.13,.174,.138,Peau,12);
 Corps.Tige(Z*1.8-Y*.125,Z*1.865-Y*.095,.208,.146,Drap,12);
 Corps.Tige(Z*1.655-Y*.3,Z*1.628-Y*.353,.039,.023,Peau,6);
 Corps.Tige(Z*1.565-Y*.259-X*.044,Z*1.569-Y*.263+X*.042,.009,.007,FColor(112,48,38,0),6);
 if(Rang==1){
  // Les manches du tablier et les galons appartiennent au métier.
  const FColor Bord=Gel?Lin:Tresse;
  for(int S:{-1,1}){
   const FVector U=X*(S*.183)-Y*.07+Z*1.644;
   Corps.Tige(U,U-Z*.081-Y*.024,.036,.04,Bord,8);
   Corps.Tige(U-Z*.077-Y*.024,U-Z*.164-Y*.038,.032,.008,Or,6);
  }
  if(K==TEXT("Feu")){
   Corps.Tige(Z*1.795,Z*1.855,.312,.297,Peausserie,14);
   for(int S:{-1,1}){
    const FVector U=Z*1.82+X*(S*.099)-Y*.279;
    Corps.Tige(U,U-Y*.049,.094,.088,Or,12);
    Corps.Tige(U-Y*.05,U-Y*.06,.067,.068,FColor(59,132,136,4),12);
   }
  }else if(K==TEXT("Eau")){
   Corps.Tenture(Z*1.82+Y*.18,Z*1.26+Y*.44,X*.193,Y*.18,Lin,8);
   Corps.Tige(Z*1.83+Y*.215,Z*1.86+Y*.215,.087,.075,Tresse,8);
  }
 }
 for(int S:{-1,1}){
  const FVector Oeil=X*S*.07-Y*.307+Z*1.69;
  Corps.Tige(Oeil,Oeil-Y*.02,.031,.029,Lin,10);
  Corps.Tige(Oeil-Y*.02,Oeil-Y*.027,.024,.021,Encre,10);
  Corps.Tige(Oeil-Y*.027+Z*.009,Oeil-Y*.03+Z*.009,.008,.007,Lin,6);
  Corps.Tige(Oeil+Z*.05,Oeil+X*S*.056+Z*.044,.012,.009,Peausserie,5);
  if(Gel)Corps.Amande(X*S*.188+Z*1.44,X*S*.196+Z*1.81,.064,.105,0,Lin,8);
  if(Vent||Jardin)Corps.Feuille(Z*1.75+X*S*.18,Z*2.09+X*S*.32+Y*.16,Y*.067,X*.05,Tresse);
  const FVector Pied=X*S*.14;
  FAtelier& Jambe=Jambes[S>0?1:0];
  Jambe.Tige(Pied+Z*.12,Pied+Z*.86,.082,.143,Encre,8);
  Jambe.Tige(Pied+Z*.08,Pied+Z*.43,.102,.115,Peausserie,8);
  Jambe.Tige(Pied+Z*.38,Pied+Z*.42,.122,.128,Tresse,8);
  Jambe.Tige(Pied+Y*.054+Z*.106,Pied-Y*.202+Z*.084,.101,.089,Encre,8);
  const FVector Epaule=X*S*.222+Z*1.364, Coude=X*S*.327-Y*.162+Z*1.077;
  const FVector Main=X*S*.193-Y*.51+Z*1.18;
  Bras.Tige(Epaule,Coude,.151,.116,Drap,9);
  Bras.Tige(Coude,Main,.113,.072,Drap,8);
  Bras.Tige(FMath::Lerp(Coude,Main,.74),FMath::Lerp(Coude,Main,.86),.098,.093,Tresse,8);
  Bras.Tige(Main+Y*.043,Main-Y*.035,.071,.061,Peau,8);
  for(int I=0;I<4;++I){
   const FVector Doigt=Main+Z*(.04-I*.025)-Y*.024;
   const FVector Pli=Doigt-Y*(.062-.004*I)-X*S*.006;
   Bras.Tige(Doigt,Pli,.023,.017,Peau,7);
   Bras.Tige(Pli,Pli-X*S*.044+Y*.012,.017,.014,Peau,6);
  }
  Bras.Tige(Main-X*S*.038+Z*.055,Main-Y*.063-X*S*.056+Z*.053,.034,.024,Peau,6);
 }
 if(K==TEXT("Pierre"))Corps.Tige(Z*1.79,Z*1.87,.363,.232,Or,12);
 if(K==TEXT("Eau"))Corps.Tige(Z*1.76,Z*1.835,.285,.258,Lin,10);
 if(K==TEXT("Feu"))Corps.Tenture(Z*1.46-X*.16+Y*.18,Z*.62-X*.38+Y*.41,X*.25,Y*.26,Drap,8);
}

static void Metier(FAtelier& A,const FString& Id,int Rang,const FString& K)
{
 const FVector M=-Y*.51+Z*1.18;
 const bool Porteur=Rang>=6;
 if(Rang==4){
  A.Tige(M-Z*.21,M+Z*.045,.169,.217,Cuir,10);
  for(int I=0;I<3;++I)A.Tige(M-Z*(I*.07),M-Z*(I*.07+.018),.228-.014*I,.227-.014*I,Or,10);
  A.Tige(M+Z*.03,M+Z*.067,.238,.239,Lin,10);
  A.Tige(M+Z*.068,M+Z*.069,.194,.194,Encre,10);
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
  if(!Porteur)A.Tige(M-X*.77,M-X*.96,.063,.125,FColor(255,94,19),10);
 }else if(Id==TEXT("RES345")||Id==TEXT("ANT120")){
  for(int S:{-1,1}){
   const FVector U=M+X*S*.2;
   A.Tige(U-Z*.82,U+Z*.84,.038,.034,Cuir,7);
   A.Tige(U+Z*.84,U+Z*.96+X*S*.145,.044,.039,Lin,7);
   A.Tige(U+Z*.96+X*S*.145,U+Z*.79+X*S*.22,.039,.031,Lin,7);
  }
 }else if(Id==TEXT("CIT")&&!Porteur){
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
 if(Id==TEXT("CIT")&&Fer){
  A.Tige(M-Z*1.04,M-Z*.31,.43,.36,Cuir,12);
  A.Tige(M-Z*.35,M-Z*.12,.37,.19,Acier,8);
  A.Dalle(M-Z*.105,X*.56,Y*.19,Z*.09,Acier);
  A.Tige(M+X*.56-Z*.08,M+X*.92-Z*.04,.144,.01,Acier,8);
  A.Tige(M-X*.41,M+X*.55,.059,.056,Braise,8);
  return;
 }
 if(Id==TEXT("ANT")||Id==TEXT("ANT120")||Id==TEXT("RES345")||Id==TEXT("DON")){
  // Les cuves en douves reçoivent le colorant, les édits ou le grain.
  A.Tige(M-Z*1.03,M,.51,.69,Cuir,14);
  for(double H:{-.58,-.13})A.Tige(M+Z*H,M+Z*(H+.066),.704+.18*H,.711+.18*H,Or,14);
  FColor Bain=Id==TEXT("ANT")?FColor(159,29,110,4):Id==TEXT("DON")&&Fer?Braise:Verre;
  A.Tige(M,M+Z*.038,.617,.617,Bain,14);
  if(Id==TEXT("ANT")){
   for(int J=-2;J<=2;++J)A.Tenture(M+X*J*.19-Y*.45+Z*.08,M+X*J*.19-Y*.74-Z*.61,X*.19,-Y*.23,J%2?Rouge:Bain,7);
  }
  return;
 }
 for(int S:{-1,1})for(int J:{-1,1}){
  const FVector P=M+X*S*.86+Y*J*.27;
  A.Tige(P-Z*1.08,P,.078,.063,Cuir,5);
 }
 for(int J=-1;J<=1;++J)A.Dalle(M+Y*J*.24,X*1.06,Y*.115,Z*.053,J?Cuir:Lin);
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
 }else if(Id==TEXT("MAR")&&Glace){
  for(int J=-5;J<=5;++J){
   FVector P=M+X*J*.16;
   A.Dalle(P+Z*.125,X*.077,Y*.31,Z*.052,Lin);
   if(J%3)A.Dalle(P+Z*.216+Y*.08,X*.042,Y*.19,Z*.04,Encre);
   A.Tige(P+Y*.31,P+Y*.31+Z*(.87+.11*J),.066,.056,Or,9);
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

static void Poser(AMzZone& Zone,UProceduralMeshComponent* Piece,USceneComponent* Corps,int Rang,double Temps,USceneComponent* Vendeur)
{
 const bool Rive=Zone.Id==TEXT("RES122")||Zone.Id==TEXT("RES079");
 const bool Forge=Zone.Id==TEXT("CIT")&&Zone.Niveau<0.f;
 const bool Client=Rang==4,Marche=Rang>=6||Client;
 const int S=Rang==5||Rang==7?-1:1;
 const double T=Temps+Rang*1.54+Zone.PlacePeuple.X*.03;
 const double V=FMath::Cos(T*.35);
 const double D=7.2+4.65*FMath::Sin(T*.35);
 // L'acheteur traverse la rue, présente son panier, reçoit une commande
 // puis s'éloigne par la même allée. L'atelier reste du côté du marchand.
 static const bool Essai=FParse::Param(FCommandLine::Get(),TEXT("MzEtal"));
 const double Cycle=FMath::Fmod(Temps+(Essai?0.:FMath::Abs(Zone.PlacePeuple.Y)*.017),16.);
 auto Transition=[&](double A,double B){return FMath::SmoothStep(A,B,Cycle);};
 const double Arrivee=Transition(.48,6.4),Depart=Transition(9.62,15.36);
 const double Trajet=Arrivee-Depart;
 const double Remise=Transition(6.49,7.44)-Transition(7.94,8.62);
 const double Repos=Transition(5.95,6.48)-Transition(8.62,9.14);
 const double EtalX=Zone.EcartEtal(Zone.Niveau<0.f);
 const double EtalY=Rive?-20.15:-19.35;
 const double Sens=Zone.Niveau<0.f?-1.:1.;
 double Cap=-S*19.,Pas=D*5.,Amplitude=1.;
 FVector2D Rel(S*10.48,S>0?-18.9:-19.6);
 if(Rang==1){
  Cap=-Sens*73.;
  Rel=FVector2D(Sens*EtalX,EtalY);
 }else if(Client){
  const double Cible=EtalX-1.67+.16*Remise;
  const double Distance=(Rive?5.55:4.45)+Cible;
  Rel=FVector2D(Sens*(Cible-Distance*(1.-Trajet)),EtalY-.52-(Rive?.18:.89)*(1.-Trajet));
  Cap=Sens*(90.+17.*Trajet-197.*Transition(8.82,9.62)+17.*Depart+180.*Transition(15.36,16.));
  Pas=Distance*Trajet*5.1;
  Amplitude=FMath::Clamp(24.*Trajet*(1.-Trajet),0.,1.);
 }else if(Marche){
  // Les porteurs tournent au bout des étals et laissent l'axe du
  // marché aux clients. Le trajet passe derrière le point d'observation.
  Rel=FVector2D(D*S,-22.65+.22*V-2.88*(1.-FMath::SmoothStep(4.4,8.2,D)));
  Cap=90.*S*FMath::Clamp(V*6.,-1.,1.);
  Amplitude=FMath::Min(1.,FMath::Abs(V)*5.);
 }
 const FVector2D Q=Zone.PlacePeuple+Rel;
 const double Sol=Zone.Hauteur(Q.X,Q.Y);
 const FVector Base=FVector(Q,Sol)*100.-Piece->GetRelativeLocation();
 Corps->SetRelativeLocationAndRotation(Base+Z*(Marche?Amplitude*2.8*FMath::Abs(FMath::Sin(Pas)):0.),FRotator(0,Cap,0));
 // Lever lent, retenue, frappe et rebond sur l'enclume.
 const double Phase=FMath::Fmod(T+1000.,1.86);
 auto Coup=[&](double A,double B){return FMath::SmoothStep(A,B,Phase);};
 const double Frappe=67.*(Coup(.15,1.02)-Coup(1.21,1.46))
  +12.*(Coup(1.46,1.58)-Coup(1.58,1.79))-12.;
 const double Bain=FMath::SmoothStep(-.68,.71,FMath::Sin(T*1.35));
 const double Travail=Forge?Frappe:
  Zone.Id==TEXT("ANT")?-18.+71.*Bain:
  Zone.Id==TEXT("DON045")?-11.+53.*Bain:
  Zone.Id==TEXT("RES212")?-13.+7.*FMath::Sin(1.53*T):
  Zone.Id==TEXT("MAR")?-18.+9.*FMath::Sin(T*4.3):
  Zone.Id==TEXT("RES227")?6.*FMath::Sin(T*1.74):10.*FMath::Sin(T*1.77)-9.;
 const double Poids=Transition(7.34,7.59)-Transition(7.59,8.13);
 const double Geste=Client?-6.+9.*Remise-12.*Poids+Amplitude*2.*FMath::Sin(Pas):
  Marche?-10.+3.*FMath::Sin(Pas):
  Rang==1&&FMath::Abs(Zone.Niveau)>=4.?FMath::Lerp(Travail,-21.+35.*Remise,Repos):Travail;
 // Le bassin reste au-dessus des pieds. Le plan de travail conserve
 // son repère fixe, même quand le marchand se penche vers le client.
 const double Appui=Rang==1?(FMath::Abs(Zone.Niveau)>=4.?Repos:0.):0.;
 const double Inclinaison=Client?-10.*Remise-5.*Poids:Rang==1?
  FMath::Lerp(Forge?-9.+.31*Frappe:-4.+.065*Travail,-5.-11.*Remise,Appui):0.;
 const FRotator Dos(0.,0.,Inclinaison);
 const FVector Hanche=Z*86.;
 // Au retour du coup et sous le poids du colis, le bassin s'abaisse.
 const double Amorti=Client?5.2*Poids:Forge?4.8*(1.-Appui)*(Coup(1.26,1.46)-Coup(1.46,1.77)):0.;
 const FTransform Buste(Dos,Hanche-Dos.RotateVector(Hanche)-Z*Amorti);
 if(Rang==1||Client){
  const FTransform Debout(FRotator(0.,Cap,0.),Corps->GetRelativeLocation());
  Corps->SetRelativeTransform(Buste*Debout);
  if(Rang==1)Corps->GetChildComponent(3)->SetRelativeTransform(Buste.Inverse());
 }
 for(int J=0;J<3;++J){
  const FVector Pivot=Z*(J?86.:136.);
  const double Angle=J?(J==1?-1.:1.)*21.*FMath::Sin(Pas)*Amplitude:Geste;
  if(J&&(Rang==1||Client)){
   const FRotator Jambe(0.,0.,Client?Angle:0.);
   const FTransform PasLocal(Jambe,Pivot-Jambe.RotateVector(Pivot));
   Corps->GetChildComponent(J)->SetRelativeTransform(PasLocal.GetRelativeTransform(Buste));
   continue;
  }
  if(J&&!Marche)continue;
  const FRotator R(0.,J||Marche||Forge?0.:7.*FMath::Sin(T*1.55)*(1.-Repos),Angle);
  Corps->GetChildComponent(J)->SetRelativeLocationAndRotation(Pivot-R.RotateVector(Pivot),R);
 }
 if(Rang==1){
  // Poser l'outil pendant la vente. Il reste au poste quand les mains
  // remontent, puis revient dans les paumes avant la reprise du travail.
  auto* Bras=Corps->GetChildComponent(0);
  if(Bras->GetNumChildrenComponents()){
   auto* Outil=Bras->GetChildComponent(0);
   FTransform Pose=FTransform::Identity;
   if(FMath::Abs(Zone.Niveau)>=4. && Cycle>=6.48 && Cycle<=8.62){
    const FVector Axe=Z*136.;
    const FRotator R(0.,0.,-21.);
    const FTransform Bas(R,Axe-R.RotateVector(Axe));
    Pose=Bas.GetRelativeTransform(Bras->GetRelativeTransform()*Buste);
   }
   Outil->SetRelativeTransform(Pose);
  }
 }
 if(Client){
  // Un objet unique passe du comptoir au panier. Calcul après les
  // articulations pour éviter un retard d’une image lorsque le client pivote.
  auto* Bras=Corps->GetChildComponent(0);
  if(!Bras->GetNumChildrenComponents())return;
  auto* Lot=Bras->GetChildComponent(0);
  const double Passage=Transition(7.17,7.39);
  const double Visible=Transition(5.99,6.49)-Transition(14.65,15.29);
  const FVector2D Pieds=Zone.PlacePeuple+FVector2D(Sens*EtalX,EtalY);
  const FVector Comptoir=FVector(Pieds,Zone.Hauteur(Pieds.X,Pieds.Y))*100.
   -Piece->GetRelativeLocation()+FVector(-Sens*61.,-21.,87.);
  const FTransform VersPiece=Bras->GetRelativeTransform()*Corps->GetRelativeTransform();
  const FVector Panier=VersPiece.TransformPosition(FVector(0.,-51.,123.));
  // Suivre la prise réelle jusqu'à la jonction des mains. Le lot
  // quitte le vendeur uniquement quand la corbeille est en dessous.
  FVector Prise=Comptoir;
  if(Vendeur&&Passage<1.){
   const FVector Paumes=Vendeur->GetChildComponent(0)->GetComponentTransform()
      .TransformPosition(FVector(0.,-55.,121.));
   const FVector Local=Piece->GetComponentTransform().InverseTransformPosition(Paumes);
   Prise=FMath::Lerp(Comptoir,Local,Transition(6.33,6.64));
  }
  const FVector Centre=FMath::Lerp(Prise,Panier,Passage);
  const FQuat Vertical=FRotator(0.,Cap,0.).Quaternion();
  Lot->SetRelativeLocationAndRotation(VersPiece.InverseTransformPosition(Centre),
    VersPiece.GetRotation().Inverse()*Vertical);
  Lot->SetRelativeScale3D(FVector(.001+.999*Visible));
 }
}
}

void InstallerArtisans(AMzZone& Zone,UProceduralMeshComponent* Piece,const FString& Cle,int Rang)
{
 if(Rang==3)return;
 UE_LOG(LogTemp,Display,TEXT("ARTISAN %s %s %d"),*Zone.Id,*Cle,Rang);
 FAtelier Corps{},Bras{},Jambes[2]{};
 Corps.Origine=Bras.Origine=Jambes[0].Origine=Jambes[1].Origine=FVector::ZeroVector;
 Corps.bConstruire=Bras.bConstruire=Jambes[0].bConstruire=Jambes[1].bConstruire=true;
 Village::Costume(Corps,Bras,Jambes,Cle,Rang);
 if(Rang!=1)Village::Metier(Bras,Zone.Id,Rang,Cle);

 auto* Matiere=Piece->GetMaterial(0);
 auto* Figure=Village::Monter(Zone,Piece,Matiere,Corps);
 Figure->ComponentTags.Add(Village::Marque);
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
   }else if(Zone.Id==TEXT("RES212")||Zone.Id==TEXT("RES079")){
    Lot.Amande(P,P+FVector(.08*J,0.,.39-.06*J),.067,.058,J,Village::Or);
   }else{
    Lot.Amande(P,P+FVector(.04*J,.016,.18+.041*J),.078,.082,J,Cle==TEXT("Feu")?FColor(214,75,33):Village::Lin);
   }
  }
  auto* Commande=Village::Monter(Zone,Manches,Matiere,Lot);
  Commande->SetRelativeLocation(FVector(0.,-51.,124.));
 }
 for(auto& Jambe:Jambes)Village::Monter(Zone,Figure,Matiere,Jambe);
 if(Rang==1){
  FAtelier Table{};
  Table.Origine=FVector::ZeroVector;
  Table.bConstruire=true;
  Village::Etabli(Table,Zone.Id,Cle,Rang);
  Village::Monter(Zone,Figure,Matiere,Table);
 }
}

void AnimerArtisans(AMzZone& Zone,double Temps)
{
 if(Zone.Edifices.Num()!=14||Zone.Niveau==0.f)return;
 USceneComponent* Vendeur=nullptr;
 for(int Rang=1;Rang<=7;++Rang){
  if(Rang==3||FMath::Abs(Zone.Niveau)<=Rang-1)continue;
  auto* Piece=Zone.Edifices[(Zone.Niveau>0?7:0)+Rang-1];
  if(!Piece||!Piece->IsVisible())continue;
  for(int I=0;I<Piece->GetNumChildrenComponents();++I){
   auto* Figure=Piece->GetChildComponent(I);
   if(!Figure||!Figure->ComponentHasTag(Village::Marque)||Figure->GetNumChildrenComponents()!=(Rang==1?4:3))continue;
   const bool Pret=Piece->GetRelativeScale3D().X>.985;
   if(Figure->IsVisible()!=Pret)Figure->SetVisibility(Pret,true);
   if(Pret){
    Village::Poser(Zone,Piece,Figure,Rang,Temps,Vendeur);
    if(Rang==1)Vendeur=Figure;
   }
  }
 }
}
