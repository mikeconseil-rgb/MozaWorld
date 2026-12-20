// Un atelier par rang. Les formes sont construites au premier passage puis
// déplacées avec le terrain. Les deux polarités partagent le même emplacement.
struct FQuartier
{
 FAtelier& A;
 const FString& K;
 const FVector X{1,0,0}, Y{0,1,0}, Z{0,0,1};
 const FColor Nuit{28,27,41}, Bois{104,57,44}, Cuivre{204,119,56}, Os{237,211,160}, Lampe{255,198,83};
 FColor Mur,Toit,Bord;
 FQuartier(FAtelier& Atelier,const FString& Code) : A(Atelier), K(Code)
 {
  if(K==TEXT("Glace")) { Mur=FColor(48,63,112); Toit=FColor(151,211,223); Bord=FColor(228,92,44); }
  else if(K==TEXT("Feu")) { Mur=FColor(105,44,39); Toit=FColor(55,42,52); Bord=FColor(248,93,33); }
  else if(K==TEXT("Pierre")) { Mur=FColor(77,68,80); Toit=FColor(163,131,99); Bord=FColor(198,47,85); }
  else if(K==TEXT("Vent")) { Mur=FColor(82,50,86); Toit=FColor(187,127,82); Bord=FColor(218,206,248); }
  else if(K==TEXT("Eau")) { Mur=FColor(28,69,87); Toit=FColor(56,157,144); Bord=FColor(238,182,79); }
  else { Mur=FColor(73,50,41); Toit=FColor(49,118,88); Bord=FColor(182,206,84); }
 }
 void B(FVector P,double L,double D,double H,FColor C) { A.Dalle(P,X*L,Y*D,Z*H,C); }
 void T(FVector P,FVector Q,double R,FColor C) { A.Tige(P,Q,R,R,C,6); }
 void Lanterne(FVector P)
 {
  A.Amande(P-Z*.64,P+Z*.61,.36,.36,0,Lampe,8);
  A.Tige(P+Z*.27,P+Z*.63,.48,.08,Nuit,8);
  T(P+Z*.57,P+Z*1.14,.045,Cuivre);
 }
 void Hampe(FVector P,double H)
 {
  T(P,P+Z*H,.13,Nuit);
  const FVector Q=P+Z*H;
  A.Tige(Q-Z*.2,Q+Z*.65,.27,.012,Cuivre,6);
  for(int J=0;J<3;++J)
  {
   FVector V=Q-Z*(.32+.52*J);
   A.Tenture(V,V+X*(4.-J*.72)+Z*.43,-Z*.45,Y*1.12-Z*.37,J==1?Os:Bord,7);
  }
 }
 void Charpente(FVector P,double L,double D)
 {
  // Pignon ouvert. Des chevrons dépassent le feutre à chaque extrémité.
  for(int S:{-1,1})
  {
   FVector Egout=P+X*(S*L),Faitage=P+Z*(L*.54);
   A.Panneau(Egout-Y*D,Egout+Y*D,Faitage+Y*D,Faitage-Y*D,Toit);
   T(Egout-Y*(D+.3),Egout+Y*(D+.3),.16,Nuit);
   for(int J=-2;J<=2;++J) T(Egout+Y*(J*D*.5),Faitage+Y*(J*D*.5)+Z*.1,.115,J%2?Bois:Os);
  }
 }
 void Coque(FVector P,double L,double R)
 {
  for(int S:{-1,1})for(int J=0;J<12;++J)
  {
   auto Bordage=[&](int I,double H){
    double U=I/6.-1.;
    return P+X*(U*L)+Y*(S*(1.-U*U)*R*(.25+.75*H))+Z*(U*U*2.8+H*1.8);};
   const FVector G=Bordage(J,1),D=Bordage(J+1,1);
   A.Panneau(Bordage(J,0),G,D,Bordage(J+1,0),Mur);
   T(G,D,.16,Cuivre); T(Bordage(J,0),Bordage(J+1,0),.14,Nuit);
   T(G,Bordage(J,0),.085,Os);
   if(S==1 && J%2) T(G,Bordage(J,1)-Y*(2.*R*(1.-FMath::Square(J/6.-1.))),.14,Bois);
  }
 }
 void Voile(FVector P,double H,double L)
 {
  T(P,P+Z*H,.17,Bois);
  for(int J=0;J<6;++J)
  {
   auto BordVoile=[&](int I,double V){double U=I/6.;return P+Z*(H*(.23+.74*U))+X*(L*V*(1.-U*.88))+Y*(V*2.7*FMath::Sin(U*PI));};
   A.Panneau(BordVoile(J,0),BordVoile(J,1),BordVoile(J+1,1),BordVoile(J+1,0),J==1?Bord:Os);
   T(BordVoile(J,1),BordVoile(J+1,1),.095,Mur);
  }
 }
 void Ramure(FVector P,double H)
 {
  const FVector C=P+Z*H;
  A.Tige(P,C,1.78,.66,Mur,9);
  for(int J=0;J<9;++J)
  {
   double Angle=J*2.4;
   const FVector R=X*FMath::Cos(Angle)+Y*FMath::Sin(Angle),V=Z.Cross(R);
   FVector Q=C+R*(3.+J*.37)-Z*(J*.44),E=Q+R*1.5+Z*(2.+J%3);
   A.Tige(C-Z*(J*.55+2.1),Q,.58,.29,Bois);
   A.Tige(Q,E,.31,.06,Mur);
   for(int I=-1;I<=1;++I)
    A.Feuille(Q,E+V*(I*2.45)+R*1.3,V*1.48,Z*1.08,I==0?Bord:Toit);
   if(J%2) Lanterne(Q-Z*1.1);
   A.Tige(P+R*4.-Z*.6,P+Z*(1.7+J*.42),.21,.61,Mur);
  }
 }
 void Base(double L,double D)
 {
  B(-Z*.31,L,D,.31,Mur);
  B(-Z*.13,L+.14,D+.14,.11,Cuivre);
  for(int S:{-1,1})for(int J:{-1,1})
  {
   FVector P=X*(S*(L-.42))+Y*(J*(D-.44));
   A.Tige(P-Z*16.,P,.62,.37,Nuit,6);
   T(P-Z*3.7,P-X*(S*3.),.21,Bois);
  }
 }
 void Porte()
 {
  for(int S:{-1,1})
  {
   FVector P=X*(S*3.45);
   A.Tige(P-Z*10,P+Z*6,.54,.29,Mur,6);
   T(P+Z*3.6,P-X*S*2.4+Z*6,.21,Toit);
   T(P+Z*5.1,P-X*S*1.4+Z*5.1,.13,Cuivre);
   Lanterne(P-X*S*1.3+Z*4.);
  }
  B(Z*6,4.4,.4,.24,Nuit);
  if(K==TEXT("Glace")) Charpente(Z*6.25,4.8,1.4);
  else if(K==TEXT("Vent")) Coque(Z*6.1,5.3,1.);
  else if(K==TEXT("Eau")) A.Roue(Z*6.6,X,Z,2.3,Toit,Bord);
  else if(K==TEXT("Sève")) for(int S:{-1,1})for(int I=0;I<5;++I)
   A.Feuille(X*(S*3.4)+Z*6,X*(S*(I*1.8-2.5))+Z*(9.5-FMath::Abs(2-I)),Y*.87,Z*.91,I%2?Bord:Toit);
  else if(K==TEXT("Pierre"))for(int J=0;J<4;++J) B(Z*(6.6+J*.63),3.7-J*.87,.69,.32,J%2?Mur:Toit);
  else for(int J=-1;J<=1;++J)A.Tige(X*(J*2.4)+Z*5.8,X*(J*2.4)+Z*4.55,.26,.83,Cuivre,9);
 }
 void Parvis()
 {
  // Les outils restent à taille humaine devant le logis, avec une allée
  // entre le banc de travail et le séchoir.
  for(int S:{-1,1}){
   const FVector C=X*S*3.95-Y*7.6;
   for(int J:{-1,1}){
    FVector P=C+X*J*1.84;
    T(P-Z*2.,P+Z*3.,.13,Bois);
    T(P+Z*3.,P-Y*2.6+Z*2.4,.105,Cuivre);
    Lanterne(P+Z*2.-Y*2.5);
   }
   for(int I=0;I<7;++I){
    const FVector Q=C+X*((I-3)*.62);
    A.Tenture(Q+Z*3.15,Q-Y*2.75+Z*2.63,X*.33,-Z*.42,I%2?Toit:Bord,6);
   }
   B(C+Z*.36-Y,2.,.75,.13,Bois);
   for(int J:{-1,1})B(C+X*J*1.65-Y-Z*.57,.24,.68,.91,Nuit);
   const FVector O=C+Z*.49-Y;
   if(K==TEXT("Feu")){
    B(O+Z*.28,.68,.52,.24,Nuit);
    B(O+Z*.68,1.02,.38,.17,Cuivre);
    A.Tige(O+Z*.68+X,O+Z*.69+X*1.68,.28,.02,Cuivre,6);
    T(O+Z*.96-X,O+Z*1.66+X*.34,.08,Bois);
    B(O+Z*1.57+X*.34,.19,.34,.25,Nuit);
   }else if(K==TEXT("Glace")){
    for(int I=-2;I<=2;++I){
     const FVector Q=O+X*I*.67;
     T(Q+Z*1.34,Q+Z*2.56,.035,Os);
     A.Amande(Q+Z*.24,Q+Z*1.52,.22,.18,I,Toit);
     A.Amande(Q+Z*1.31,Q+Z*1.91,.23,.1,I,Cuivre);
    }
   }else if(K==TEXT("Vent")){
    for(int I=-2;I<=2;++I){
     FVector Q=O+X*I*.63;
     T(Q,Q+Z*1.88+X*.45,.071,Bois);
     A.Amande(Q+Z*.05,Q+Z*.92+X*.23,.24,.11,0,Os);
    }
   }else if(K==TEXT("Eau")){
    A.Roue(O+Z*1.,X,Z,.89,Cuivre,Os);
    T(O+Z,O+Z-Y*1.1,.13,Nuit);
    T(O+Z-Y*1.1,O-Y*1.1+X*.61+Z*1.4,.09,Cuivre);
   }else if(K==TEXT("Pierre")){
    for(int D:{-1,1})T(O+X*D*1.3,O+Z*2.,.12,Os);
    T(O+Z*2.,O+Z*.61,.04,Cuivre);
    A.Amande(O+Z*.16,O+Z*.74,.21,.21,0,Bord);
   }else{
    for(int I=-2;I<=2;++I){
     auto Q=O+X*I*.68;
     A.Tige(Q,Q+Z*.54,.21,.32,Cuivre,8);
     for(int D:{-1,1})A.Feuille(Q+Z*.41,Q+Z*(1.3+.24*(I%2))+X*D*.44,Y*.33,X*.31,D==1?Toit:Bord);
    }
   }
  }
 }
 void Logis(bool bHaut)
 {
  const double H=bHaut?8.:4.4;
  if(K==TEXT("Pierre")){
   for(int J=0;J<6;++J) B(Z*(J*H/6.),6.8-J*.42,5.7-J*.37,H/10.,J%2?Mur:Toit);
   B(Z*2.-Y*5.76,1.27,.12,2.1,Nuit); Hampe(Z*H,4.); return;
  }
  if(K==TEXT("Sève")){
   Ramure(-Z*.6,H+2.4);
   for(int J=0;J<12;++J){
    double R=J*PI/6.;
    FVector U=X*FMath::Cos(R)+Y*FMath::Sin(R);
    A.Tenture(U*5.-Z*.7,U*.67+Z*H,Z.Cross(U)*1.24,U*1.35,J%3?Toit:Mur);
    if(J%2)Lanterne(U*5.+Z*1.5);
   }
   return;
  }
  if(K==TEXT("Vent")){
   for(int S:{-1,1})for(int J:{-1,1})T(X*S*5.+Y*J*2.1-Z*1.6,X*S*3.1+Y*J*1.9+Z*H,.32,Bois);
   Coque(Z*(H-.54),7.6,3.45);Voile(Z*H,9.,7.);
   T(-X*7.-Z*.7,X*3.+Z*H,.25,Os); return;
  }
  Base(5.9,4.5);
  for(int S:{-1,1})
  {
   B(X*(S*3.12)+Z*(H*.5),2.16,3.86,H*.5,Mur);
   for(int J=0;J<(bHaut?2:1);++J)
   {
    const FVector P=X*(S*3.1)-Y*3.94+Z*(2.44+J*3.58);
    B(P,1.55,.12,.96,Nuit);
    for(int W=-2;W<=2;++W) B(P+X*(W*.55)-Y*.14,.18,.06,.68,(W+J)%2?Lampe:Os);
    B(P+Z*1.1,1.85,.65,.12,Toit);
   }
   for(int D:{-1,1})T(X*(S*5.32)+Y*(D*3.91),X*(S*5.32)+Y*(D*3.91)+Z*H,.22,Bois);
  }
  B(Z*(H-.62),5.4,4,.62,Mur);
  B(Z*H,5.72,4.27,.16,Nuit);
  Lanterne(Z*(H-1.18)-Y*4.65);
  if(K==TEXT("Glace")){
   Charpente(Z*H,6.3,4.96);
   for(int S:{-1,1}){
    const FVector Q=Y*(S*4.42);
    T(Q-X*6.7,Q+X*6.7,.35,Bois); T(Q+X*6.7,Q+X*8.2+Z*1.6,.33,Cuivre);
   }
   Hampe(X*3.2+Z*H,6.8);
  }else if(K==TEXT("Feu")){
   for(int J=-1;J<=1;++J){
    FVector P=X*(J*3.47)+Z*H;
    double R=J==0?6.:3.6;
    A.Tige(P,P+Z*R,1.87,.83,Toit,10);
    for(int I=0;I<3;++I) A.Tige(P+Z*(R+I*.45),P+Z*(R+I*.45+.44),1.08,1.08,I==1?Bord:Nuit,10);
    A.Amande(P+Z*(R+1.),P+Z*(R+3.),.7,.74,0,Lampe);
   }
  }else if(K==TEXT("Vent")){
   Coque(Z*H,7.7,4.9); Voile(Z*(H+1.),10.,7.);
  }else if(K==TEXT("Pierre")){
   for(int J=0;J<5;++J) B(Z*(H+J*.84),5.93-J,4.7-J*.73,.46,J%2?Toit:Mur);
   Hampe(Z*(H+4.),5.1);
  }else if(K==TEXT("Eau")){
   Charpente(Z*H,6.5,4.8);
   A.Roue(X*5.6-Y*4.63+Z*3.,X,Z,3.9,Toit,Cuivre);
   for(int S:{-1,1})T(X*S*5.7-Y*4.45-Z*2.,X*S*5.7-Y*4.45+Z*7.,.22,Bois);
  }
 }
 void Beffroi(double H,bool bCouronne)
 {
  if(K==TEXT("Sève"))Ramure(-Z*1.2,H);
  else if(K==TEXT("Feu")){
   A.Tige(-Z*16,Z*H,6.,2.6,Mur,12);
   for(int J=0;J<=6;++J){
    const double R=2.9+(6-J)*.41;
    A.Tige(Z*(H*J/6.-.28),Z*(H*J/6.+.28),R,R,J%2?Cuivre:Nuit,12);
   }
   for(int J=0;J<8;++J){
    const FVector U=X*FMath::Cos(J*PI/4.)+Y*FMath::Sin(J*PI/4.);
    T(U*5.55-Z*1.4,U*2.85+Z*H,.28,Bord);
    A.Amande(Z*H+U*1.36,Z*(H+3.+J%3)+U*2.3,1.1,1.,J,Lampe);
   }
  }else if(K==TEXT("Pierre")){
   for(int J=0;J<=8;++J){
    double R=6.1-.48*J;
    B(Z*((J+.5)*H/9.),R,R,H/18.,J%2?Mur:Toit);
    B(Z*(J*H/9.),R+.36,R+.36,.17,Nuit);
    B(Z*((J+.5)*H/9.)-Y*(R+.12),.47,.18,H/18.,Bord);
   }
   B(-Z*7.,5.9,5.9,7.,Mur);
   A.Tige(Z*H,Z*(H+6.),1.52,.1,Cuivre,4);
  }else{
   for(int S:{-1,1})for(int D:{-1,1}){
    const FVector P=X*(S*3.)+Y*(D*3.);
    T(P-Z*13,P+Z*H,.35,Bois);
    for(int J=0;J<3;++J) T(P+Z*(H*J/3.),P-X*(S*6.)+Z*(H*(J+1)/3.),.19,Toit);
   }
   B(Z*H,4.8,4.8,.35,Nuit);
   if(K==TEXT("Vent")){
    Coque(Z*H,10.,3.8);Voile(Z*(H+1.),13.,9.);Voile(Z*(H+1.),11.,-7.8);
    for(int S:{-1,1}) T(X*(S*9.)+Z*(H+4.),Z*(H+14.),.065,Os);
   }else if(K==TEXT("Glace")){
    B(Z*(H+1.9),3.6,3.6,1.9,Mur);
    Charpente(Z*(H+3.8),5.1,5.1);
    for(int J=-2;J<=2;++J)B(X*J*1.17+Z*(H+2.)-Y*3.7,.44,.15,.94,Lampe);
    for(int S:{-1,1}){
     T(X*S*4.55+Z*(H-2.),X*S*6.7+Z*(H+10.),.17,Os);
     Lanterne(X*S*5.72+Z*(H+5.));
    }
   }else{
    const double R=H*.47;
    A.Roue(Z*R-Y*3.9,X,Z,R,Toit,Bord);
    for(int J=0;J<12;++J){
     FVector U=X*FMath::Cos(J*PI/6.)+Z*FMath::Sin(J*PI/6.);
     A.Dalle(Z*R-Y*3.9+U*R,U*.24,Y*1.3,FVector(-U.Z,0,U.X)*.94,Bois);
    }
    Charpente(Z*H,5.1,5.);
   }
  }
  if(bCouronne){
   for(int S:{-1,1}){
    const FVector P=X*(S*7.5);
    Hampe(P-Z*8.,H+12.);
    A.Tenture(P+Z*H,Z*(H*.71),-Z*1.8,-Z*2.5,Bord,10);
    T(P-Z*12.,P+Z*H,.32,Nuit);
   }
  }
 }
 // Le chantier revendique un lieu de la chronique, quel que soit son maître.
 void Monument(const FString& Lieu)
 {
  const bool Foire=Lieu==TEXT("MAR"), Canyon=Lieu==TEXT("RES345");
  if(Foire || Canyon){
   // Deux portiques, treuil et charge suspendue. La foire frappe la monnaie
   // sous sa cloche, la mine remonte les pierres rouges en cage.
   for(int S:{-1,1}){
    const FVector P=X*S*8.;
    for(int D:{-1,1}){
     T(P+Y*D*5.-Z*6.,P+Y*D*2.+Z*26.,.71,Mur);
     T(P+Y*D*2.+Z*24.,X*S*3.+Y*D*2.+Z*29.,.49,Toit);
    }
    for(int J=0;J<6;++J)B(P+Z*J*4.,1.3,5.6-J*.54,.31,Cuivre);
    Hampe(P+Z*25.,7.);
   }
   B(Z*26.,10.,2.6,1.,Toit);
   if(Foire){
    A.Tige(Z*11.,Z*14.,6.8,4.4,Cuivre,24);
    A.Tige(Z*14.,Z*21.,4.4,3.1,Cuivre,24);
    A.Tige(Z*21.,Z*24.,3.1,.78,Cuivre,24);
    for(int J:{11,14,20})T(Z*J,Z*(J+.47),J==11?7.:J==14?4.7:3.85,Lampe);
    T(Z*23.,Z*26.,.72,Nuit);
    T(Z*8.,Z*12.,.35,Nuit);
    A.Amande(Z*6.,Z*9.6,1.6,1.6,0,Bord,12);
    T(-Y*6.94+Z*11.,X*1.3-Y*4.42+Z*14.,.22,Nuit);
    T(X*1.3-Y*4.42+Z*14.,-Y*4.+Z*17.,.19,Nuit);
   }else{
    for(int S:{-1,1}){
     A.Roue(X*S*4.+Z*26.-Y*3.,X,Z,3.,Nuit,Cuivre);
     T(X*S*4.+Z*26.-Y*3.,X*S*4.+Z*6.-Y*3.,.18,Os);
     for(int J=0;J<=5;++J)T(X*(J*1.6-4.)+Y*S*3.+Z*6.,X*(J*1.6-4.)+Y*S*3.+Z*13.,.14,Cuivre);
    }
    for(int J:{6,13})B(Z*J,4.6,3.6,.45,Bois);
    for(int J=-2;J<=2;++J)A.Bloc(X*J*1.5+Z*8.,1.6,J+2,Bord);
   }
   return;
  }
  Beffroi(Lieu==TEXT("DON")?16.:24.,true);
  for(int S:{-1,1}){
   const FVector P=X*S*10.-Y*3.;
   if(Lieu==TEXT("CIT")){
    T(P-Z*6.,P+Z*16.,1.25,Mur);
    T(P+Z*16.,Z*24.-Y*3.,.82,Toit);
    A.Roue(P+Z*15.-Y*1.4,X,Z,3.,Cuivre,Bord);
   }else if(Lieu==TEXT("DON")){
    for(int J=1;J<=4;++J){
     const FVector Q=X*S*(4.+J*2.4)-Y*J;
     B(Q+Z*4.,1.,1.,14.-J*2.,Mur);
     B(Q+Z*(18.-J*2.),1.18,1.28,.41,Cuivre);
     B(Q+Z*(16.-J*2.)-Y,.36,.18,1.,Lampe);
    }
   }else if(Lieu==TEXT("RES")){
    for(int J=0;J<3;++J){
     const FVector Q=P+Z*(J*7.+6.)+Y*J*3.;
     B(Q,4.,3.,.6,Bois);
     for(int I=-3;I<=3;++I)A.Feuille(Q+X*I,Q+X*I*1.5+Z*(3.+I%2),Y*1.8,X*.74,FColor(83,159,86));
     T(Q,Z*(J*7.+12.),.16,Os);
    }
   }else if(Lieu==TEXT("ANT")||Lieu==TEXT("RES122")){
    for(int J=0;J<7;++J){
     FVector U=P+X*S*(J-3)*1.1+Y*J;
     const FVector V=U+X*S*(J-3)*.81+Z*(17.-FMath::Abs(J-3)*3.);
     A.Amande(U-Z*4.,V,1.6,1.26,J,Lieu==TEXT("ANT")?FColor(162,73,152):FColor(213,93,61));
     if(Lieu==TEXT("ANT"))Lanterne(V);else T(V-Z*5.,V+X*S*2.,.59,Os);
    }
   }else if(Lieu==TEXT("DON045")||Lieu==TEXT("RES212")){
    for(int J=0;J<4;++J){
     const FVector Q=P+X*S*J*1.9-Y*J*2.;
     const double H=20.-J*3.;
     T(Q-Z*6.,Q+Z*H,.33,Bois);
     if(Lieu==TEXT("DON045"))A.Tenture(Q+Z*(H-1.),Q+Z*(H-8.),X*1.12,Y*.74,J%2?Bois:Os,9);
     else for(int I=0;I<3;++I)B(Q+Z*(H-I*2.),1.87,.38,.58,I%2?Os:Bord);
    }
   }else if(Lieu==TEXT("ANT120")){
    for(int J=-6;J<=6;++J){
     FVector U=X*S*FMath::Cos(J*.24)+Y*FMath::Sin(J*.24);
     T(U*13.-Z*3.,U*13.+Z*(4.+J%2),1.62,J%2?Mur:Toit);
     if(J%3==0)Lanterne(U*13.+Z*5.);
    }
   }else if(Lieu==TEXT("RES079")){
    for(int J=0;J<10;++J)B(P+Y*(J-5)*1.5+Z*(J-2.),3.,.82,3.,J%2?Mur:Toit);
   }else if(Lieu==TEXT("RES227")){
    for(int J=-2;J<=2;++J){
     FVector Q=P+X*J*1.6;
     FVector V=Q+Z*(25.-FMath::Abs(J)*6.)+X*J;
     A.Tige(Q-Z*5.,V,1.13,.49,FColor(84,195,186),6);
     A.Amande(V-Z*2.,V+Z*6.,.84,.91,J,Os);
     T(V-Z*6.,V+X*S*3.,.32,Toit);
    }
   }
  }
 }
#include "MzHabitats.inl"
#include "MzMetiers.inl"
#include "MzNord.inl"
#include "MzPrairies.inl"
#include "MzConfins.inl"
 static bool EstNord(const FString& L){return L==TEXT("CIT")||L==TEXT("DON")||L==TEXT("MAR");}
 static bool EstPrairie(const FString& L){return L==TEXT("RES")||L==TEXT("RES212")||L==TEXT("ANT120");}
 static bool EstConfins(const FString& L){return L==TEXT("DON045")||L==TEXT("RES345")||L==TEXT("RES079")||L==TEXT("RES227");}
 // Les bordures sont discontinues pour laisser les voies latérales libres.
 // En deçà du talus, chaque groupe prolonge le biome jusqu'aux maisons.
 // Ces motifs suivent la pente douce commune aux cinq grilles du relief.
 // Épinettes de Givrecloche. Le vent découvre le dessous des branches,
 // la neige reste sur les replis abrités. Même silhouette à chaque repousse.
 void Epinette(FVector Pied,double Hauteur,double Phase,bool Gel)
 {
  const FColor Tronc(72,45,37,1),Ombre=Gel?FColor(19,47,63,5):FColor(31,52,47,5);
  const FColor Aiguilles=Gel?FColor(35,87,96,5):FColor(55,89,62,5);
  const FColor Poudre=Gel?FColor(202,226,234,2):FColor(168,186,177,2);
  const double Echelle=Hauteur/9.;
  const FVector Vent=(X*.61+Y*.18)*Echelle*(1.+.46*FMath::Cos(Phase));
  const FVector Cime=Pied+Z*Hauteur+Vent;
  A.Tige(Pied-Z*1.47,Cime,.26*Echelle,.037,Tronc,7);
  for(int J=0;J<7;++J){
   const double U=.24+J*.113;
   const FVector Noeud=FMath::Lerp(Pied,Cime,U);
   for(int I=0;I<5;++I){
    const double Azimut=Phase+J*2.4+I*1.256637+.19*FMath::Sin(J*3.9+I);
    const FVector Rayon=X*FMath::Cos(Azimut)+Y*FMath::Sin(Azimut);
    const FVector Travers=Z.Cross(Rayon);
    const double Longueur=(2.59-.328*J)*Echelle*(.9+.17*FMath::Sin(3.*Azimut)+.13*Rayon.X);
    const FVector Bout=Noeud+(Rayon-Z*(.31+.092*FMath::Cos(Azimut)))*Longueur+Vent*.27;
    const FVector Pli=Z*(Longueur*.18);
    const FVector Demi=Travers*(Longueur*.44);
    A.Feuille(Noeud+Z*(Echelle*.73),Bout,Demi,Pli,(I+J)%3?Aiguilles:Ombre);
    if(J<5){
     for(int S:{-1,1}){
      const FVector Fourche=FMath::Lerp(Noeud,Bout,.34)+Demi*(S*.33);
      A.Feuille(Fourche,Bout+Demi*S*.71-Rayon*(Longueur*.18)-Pli*.57,Demi*.52,Pli*.53,Ombre);
     }
    }
    if((Gel&&Rayon.X<.78)||FMath::Sin(Azimut*7.+Phase)>.44){
     const FVector Base=Noeud+Z*(Echelle*.81);
     A.Feuille(Base,FMath::Lerp(Base,Bout,.88)+Z*(Echelle*.06),Demi*.81,Pli*.95,Poudre);
    }
   }
  }
  A.Tige(Cime-Z*(.98*Echelle),Cime+Z*(.36*Echelle),.38*Echelle,.012,Aiguilles,6);
 }
 void Lisiere(const AMzZone& Zone,int Rang)
 {
  const FString& Lieu=Zone.Id;
  auto SolLocal=[&](FVector V){
   const FVector2D Monde=Zone.PlacePeuple+FVector2D(V);
   V.Z=Zone.Hauteur(Monde.X,Monde.Y);
   return V;
  };
  if(Rang==0&&Lieu==TEXT("MAR")){
   // À la fonte, seules les empreintes des tréteaux affleurent encore.
   // Les deux demi-cercles laissent la traversée de la place libre.
   const FColor Schiste(62,66,71,1),Givre(179,198,203,2),Bronze(156,111,59,9);
   for(int S:{-1,1}){
    for(int J=0;J<6;++J){
     const double Angle=(J-2.5)*.442;
     const FVector U=X*(S*FMath::Cos(Angle))+Y*FMath::Sin(Angle);
     const FVector V=Z.Cross(U);
     const FVector P=SolLocal(U*9.4);
     A.Dalle(P-Z*.31,U*.94,V*1.42,Z*.46,Schiste);
     A.Dalle(P+Z*.17,U*.79,V*1.31,Z*.039,Givre);
     A.Tige(P+Z*.19,P+Z*.27,.54,.48,Bronze,10);
     A.Tige(P+Z*.27,P+Z*.284,.34,.34,Nuit,10);
     const FVector Patte=SolLocal(U*7.52);
     A.Dalle(Patte+Z*.035,U*.77,V*.089,Z*.034,Bronze);
    }
    for(int J=0;J<5;++J){
     const FVector Pin=X*S*(18.+2.3*FMath::Sin(J*4.+S))+Y*(J*6.6-12.+S*2.);
     Epinette(SolLocal(Pin),5.4+2.1*FMath::Cos(J*2.+S),J+S*.56,true);
    }
   }
   // Le treizième logement est plein, sans enseigne de propriétaire.
   const FVector Centre=SolLocal(FVector::ZeroVector);
   A.Tige(Centre-Z*.23,Centre+Z*.082,2.36,2.21,Schiste,12);
   A.Tige(Centre+Z*.082,Centre+Z*.099,1.92,1.92,Bronze,12);
   A.Tige(Centre+Z*.099,Centre+Z*.111,1.71,1.71,Nuit,12);
   A.Dalle(Centre+Z*.127,(X+Y)*.78,(X-Y)*.78,Z*.016,Givre);
   return;
  }
  const bool Pins=Lieu==TEXT("DON045")||Lieu==TEXT("CIT")||Lieu==TEXT("MAR");
  const bool Roseaux=Lieu==TEXT("ANT")||Lieu==TEXT("RES")||Lieu==TEXT("ANT120")||Lieu==TEXT("RES122");
  const bool Champs=Lieu==TEXT("RES212")||Lieu==TEXT("RES345");
  const bool Froid=K==TEXT("Glace");
  const double Depart=FMath::Fmod(double(GetTypeHash(Lieu)%67)*.27,.97);
  const FColor Feuillage=Froid?FColor(41,81,103):Roseaux?FColor(36,115,77):FColor(52,86,68);
  for(int I=0;I<9;++I){
   const double Phase=Depart+I*3.8832+Rang*1.71;
   const double U=I*.695+Rang*.097+Depart+.19*FMath::Sin(Phase);
   const FVector D=X*FMath::Cos(U)+Y*FMath::Sin(U),V=Z.Cross(D);
   const double Rayon=32.+(Rang+2.)*(.9+.75*FMath::Sin(Phase*3.));
   const FVector Centre=D*Rayon;
   if(Centre.Y<-15.&&FMath::Abs(Centre.X)<12.)continue;
   const FVector2D Monde=Zone.PlacePeuple+FVector2D(Centre);
   if(!Zone.Contient(Monde.X,Monde.Y))continue;
   const FVector P=SolLocal(Centre)-Z*.17;
   const double H=.7+.32*FMath::Sin(Phase);
   if(Lieu==TEXT("MAR")&&I%3==0){
    Epinette(P,H*(Rang%2?11.1:8.2),Phase,Froid);
   }else if(Pins&&I%3==0){
    double Haut=H*(Rang%2?10.1:7.4);
    A.Tige(P-Z*2.,P+Z*Haut,.36,.07,Bois,7);
    for(int J=0;J<4;++J){
     FVector Racine=P+Z*(Haut*(.17+.19*J))+V*(J*.14);
     double R=(3.21-.52*J)*H;
     A.Tige(Racine,Racine+Z*(Haut*.42),R,.04,Feuillage,7);
     if(Froid)A.Tige(Racine+Z*(Haut*.11),Racine+Z*(Haut*.44),R*.83,.025,Toit,7);
    }
   }else if(!Roseaux&&!Champs){
    A.Tige(P-Z*2.,P+D*.37+Z*(H*2.14),1.62*H,.8*H,I%2?Mur:Toit,6);
    A.Tige(P+V-Z,P+V+Z*H,1.24*H,.69*H,I%2?Toit:Mur,7);
   }
   for(int J=-4;J<=4;++J){
    const FVector Q=SolLocal(P+V*(J*.49)+D*FMath::Sin(Phase*J));
    const double L=H*(Roseaux?3.1:Champs?1.84:1.17)+.32*FMath::Cos(Phase+J);
    const FVector Pointe=Q+V*(.41*FMath::Sin(J*.52))+Z*L;
    A.Feuille(Q-Z*.53,Pointe,V*.26,D*.21,Champs?FColor(182,133,56):Feuillage);
    if(Roseaux||Champs){
     T(Q-Z*.51,Pointe,.036,Feuillage);
     A.Amande(Pointe-Z*.25,Pointe+Z*.34,.112,.086,J,Champs?Os:Cuivre,5);
    }
   }
  }
  // Les abords se prolongent en massifs plutôt qu'en une couronne.
  // Le premier plan reste ouvert pour voir les arrivées depuis la route.
  const bool Mangrove=Lieu==TEXT("ANT"),Verger=Lieu==TEXT("ANT120")||Lieu==TEXT("RES");
  const bool Taiga=Lieu==TEXT("DON045");
  const bool Lagune=Lieu==TEXT("RES122");
  const bool Ble=Lieu==TEXT("RES212");
  const bool Cendre=K==TEXT("Feu");
  const FColor Ecorce(71,47,38,1),Mousse(69,103,62,5),Paille(195,144,65,5);
  // Ne pas échantillonner une falaise ou le bord du monde comme un terrain plat.
  // Les contrôles incluent le bout des traverses et les épis des sillons.
  const double Assise=SolLocal(FVector::ZeroVector).Z;
  auto Franchissable=[&](FVector P,double DemiLargeur){
   const double Niveau=SolLocal(P).Z;
   if(FMath::Abs(Niveau-Assise)>(Champs||Lagune?2.4:5.4))return false;
   for(const FVector& Pas:{X*DemiLargeur,-X*DemiLargeur,Y*DemiLargeur,-Y*DemiLargeur}){
    const FVector Q=P+Pas;
    const FVector2D Monde=Zone.PlacePeuple+FVector2D(Q);
    if(!Zone.Contient(Monde.X,Monde.Y)||FMath::Abs(SolLocal(Q).Z-Niveau)>DemiLargeur*(Lagune?.19:Champs?.28:.68))return false;
   }
   return true;
  };
  auto Planter=[&](FVector Site,double Taille,int Indice){
   if(Site.Y<-13.&&FMath::Abs(Site.X)<17.)return;
   const FVector2D Monde=Zone.PlacePeuple+FVector2D(Site);
   if(!Zone.Contient(Monde.X,Monde.Y))return;
   const FVector Pied=SolLocal(Site);
   if(!Franchissable(Site,Pins?1.9:Champs||Lagune?4.72:3.))return;
   const double Angle=Indice*2.39996;
   const FVector Axe=X*FMath::Cos(Angle)+Y*FMath::Sin(Angle);
   const FVector Cote=Z.Cross(Axe);
   if(Pins){
    // Troncs déportés par les vents, houppiers brisés et chargés de givre.
    if(Lieu==TEXT("MAR")){ Epinette(Pied,8.9*Taille,Angle,Froid); return; }
    const double H=Taille*(Taiga?12.8:10.6);
    const FVector Tete=Pied+Z*H+Axe*(1.4*Taille);
    A.Tige(Pied-Z*1.6,Tete,.39*Taille,.05,Ecorce,7);
    for(int J=0;J<5;++J){
     const FVector Noeud=FMath::Lerp(Pied,Tete,.27+.142*J);
     const double Large=Taille*(2.72-.36*J);
     const FColor Epine=Froid?(J%2?FColor(31,72,86,5):FColor(35,62,78,5)):
      Cendre?FColor(72,50,42,5):Mousse;
     A.Tige(Noeud,Noeud+Z*(H*.30)+Axe*.35,Large,.044,Epine,7);
     if(Froid)A.Tige(Noeud+Z*.41,Noeud+Z*(H*.31)+Axe*.36,Large*.93,.032,FColor(175,209,218,5),7);
     for(int S:{-1,1}){
      const FVector Bout=Noeud+Cote*S*Large+Axe*(S*.54);
      A.Feuille(Noeud+Z*(H*.126),Bout-Z*.45,Axe*(.37*Large),Z*.26,Epine);
     }
    }
   }else if(Mangrove||Verger){
    // Les palétuviers se tiennent sur des racines échasses. Les arbres
    // fruitiers portent leur charge sur des branches largement écartées.
    const double H=Taille*(Mangrove?7.3:5.7);
    const FVector Fourche=Pied+Z*(H*.64)+Axe*Taille;
    A.Tige(Pied-Z*.83,Fourche,.47*Taille,.27*Taille,Ecorce,8);
    for(int J=0;J<5;++J){
     const FVector D=Axe*FMath::Cos(J*1.257)+Cote*FMath::Sin(J*1.257);
     if(Mangrove)A.Tige(SolLocal(Pied+D*2.63)-Z*.55,Fourche-Z*(H*.24),.106,.26,Ecorce,6);
     const FVector Branche=Fourche+D*(Taille*1.88)+Z*Taille*(.81+.49*(J%3));
     A.Tige(Fourche,Branche,.218,.12,Ecorce,6);
     const FColor Vert=Mangrove?(J%2?FColor(32,84,73,5):FColor(48,103,82,5)):
      (J%2?FColor(83,129,46,5):FColor(122,150,54,5));
     A.Amande(Branche-Z*Taille,Branche+Z*(1.83*Taille),Taille*1.9,Taille*1.47,Indice+J,Vert,7);
     if(Verger)A.Amande(Branche-Z*1.57,Branche-Z*.83,.33,.29,J,Cendre?FColor(236,177,54,5):FColor(214,69,30,5),6);
     else A.Amande(Branche-Z*1.89,Branche-Z*1.22,.17,.17,J,K==TEXT("Eau")?Lampe:Cuivre,6);
    }
   }else if(Champs){
    // Gerbes couchées dans le sens du vent, le long des sillons.
    const FVector Epi=Ble?X:Y;
    for(int J=-4;J<=4;++J){
     const FVector Racine=SolLocal(Pied+Epi*(J*1.18));
     if(FMath::Abs(Racine.Z-Pied.Z)>1.34||!Franchissable(Racine,.6))continue;
     const FVector Pointe=Racine+Z*Taille*(1.74+.23*FMath::Sin(J+Angle))+Axe*.44;
     A.Feuille(Racine-Z*.25,Pointe,Cote*.71,Axe*.43,Ble?Paille:Mousse);
     A.Amande(Pointe-Z*.34,Pointe+Z*.29,.18,.12,J,Ble?Os:Paille,5);
    }
   }else if(Lagune){
    // Bouées et pieux de séchage. Les cordages restent à hauteur de main.
    const FVector Autre=SolLocal(Pied+Axe*4.6);
    if(FMath::Abs(Pied.Z-Autre.Z)>.81||!Franchissable(Autre,.68))return;
    for(FVector P:{Pied,Autre}){
     T(P-Z*1.3,P+Z*2.88,.139,Ecorce);
     T(P+Z*2.41,P+Z*2.89,.149,Os);
    }
    A.Tenture(Pied+Z*2.34,Autre+Z*2.34,-Z*.55,-Z*.89,Bord,8);
    for(int J=0;J<5;++J){
     const FVector Flotteur=FMath::Lerp(Pied,Autre,.2*J)+Z*(.56+.14*(J%2));
     A.Amande(Flotteur-Z*.31,Flotteur+Z*.31,.23,.24,J,J%2?Os:Cuivre,6);
    }
   }else{
    // Les bancs de roche suivent un même pendage dans chaque groupe.
    const FColor Roche=Lieu==TEXT("RES227")?(Froid?FColor(87,138,157,2):FColor(153,84,50,2)):
     Lieu==TEXT("RES079")?FColor(66,98,91,2):FColor(87,65,77,2);
    for(int J=0;J<4;++J){
     const double R=1.61-.24*J;
     const FVector Point=SolLocal(Pied+Cote*(J*1.43)+Axe*FMath::Sin(double(Indice+J)));
     if(!Franchissable(Point,R)||FMath::Abs(Point.Z-Pied.Z)>1.48)continue;
     const double H=Taille*(2.31-J*.39)*(.77+.27*FMath::Cos(double(J+Indice)));
     A.Tige(Point-Z*1.11,Point+Z*H+Axe*.58,R,.46*R,Roche,5+J%3);
    }
   }
  };
  const double Signe=Zone.Niveau<0.f?-1.:1.;
  for(int Groupe=0;Groupe<2;++Groupe){
   const int Indice=Rang+Groupe*7;
   const double U=Depart+Indice*2.39996;
   const double Rayon=42.+12.*FMath::Sin(Indice*1.53+Depart);
   const FVector Noyau=X*(Signe*Rayon*FMath::Cos(U))+Y*(Rayon*FMath::Sin(U)+6.);
   for(int J=0;J<(Champs?5:3);++J){
    const double A0=J*2.39996+U;
    FVector Plant=Noyau+X*(J*3.47*FMath::Cos(A0))+Y*(J*3.47*FMath::Sin(A0));
    if(Champs)Plant=Noyau+(Ble?Y:X)*(J*1.77);
    if(Plant.SizeSquared()<34.*34.)continue;
    Planter(Plant,.72+.48*FMath::Cos(Indice*4.1+J*.92)+.21,Indice*7+J);
   }
  }
  // Des clôtures suivent la route à mesure que le village s'étend.
  // Les traverses prennent appui sur les deux hauteurs échantillonnées.
  for(int S:{-1,1}){
   const double Debut=25.+4.5*(Rang-1);
   if((Rang==2||Rang==5)&&S==(K==TEXT("Vent")?1:-1))continue;
   FVector Avant=FVector::ZeroVector;
   bool Disponible=false;
   for(int I=0;I<3;++I){
    const double D=Debut+I*2.25;
    const FVector Base(Zone.RouteVillage(D)+S*(3.84+.37*FMath::Sin(D*.44)),-D,0.);
    const FVector2D Monde=Zone.PlacePeuple+FVector2D(Base);
    if(!Zone.Contient(Monde.X,Monde.Y))break;
    const FVector P=SolLocal(Base);
    if(I<2||Rang==7||((Rang==1||Rang==4)&&S==(K==TEXT("Vent")?1:-1))){
     T(P-Z*.33,P+Z*1.23,.104,Bois);
     A.Tige(P+Z*1.14,P+Z*1.31,.129,.082,Bord,6);
     if(!I&&S==(Rang%2?1:-1)){
      T(P+Z,P+Z*2.36,.063,Bois);
      A.Tenture(P+Z*2.28,P+Z*1.54+X*S*.69,Y*.48,X*S*.32,Bord,7);
     }
    }
    if(Disponible&&(P-Avant).Size()<3.6){
     for(double H:{.41,.95})T(Avant+Z*H,P+Z*H,.059,Champs?Os:Bois);
    }
    Avant=P;
    Disponible=true;
    for(int J=0;J<5;++J){
     const FVector Pied=SolLocal(Base+X*S*(.43+.54*J)+Y*FMath::Sin(D+J));
     const FVector Sommet=Pied+Z*(.71+.21*FMath::Cos(D+J)+(Champs?.62:0.));
     A.Feuille(Pied-Z*.28,Sommet+X*S*.29,Y*.24,X*.16,Feuillage);
     if(Champs)A.Amande(Sommet-Z*.23,Sommet+Z*.33,.105,.082,J,Os,5);
    }
   }
  }
 }
 void Abords(const FString& Lieu,int Rang)
 {
  const bool Pres=EstPrairie(Lieu),Nordique=EstNord(Lieu);
  const bool Rivage=Lieu==TEXT("RES079")&&K==TEXT("Eau");
  const bool Sable=Lieu==TEXT("RES227")||Lieu==TEXT("ANT120");
  const bool Champ=Lieu==TEXT("RES212")||Lieu==TEXT("RES345");
  if(Rang==1&&!Nordique){
   const double Decal=Lieu==TEXT("RES212")?(K==TEXT("Vent")?4.:-4.):0.;
   for(int I=0;I<20;++I){
    const FVector P=X*Decal+Y*(I*1.14-6.);
    const double H=-1.12+.023*I;
    for(int S:{-1,1}){
     FVector Q=P+X*S*(2.48+.14*FMath::Sin(I*1.51));
     if(I%5)B(Q+Z*(H-.41),.24,.51,.44,I%4?Bois:Os);
     if(I==4||I==14){
      T(Q-Z*2.,Q+Z*.94,.13,Bois);
      T(Q+Z*.87,Q+Z*1.03,.24,Cuivre);
      A.Amande(Q+Z,Q+Z*1.76,.24,.23,0,Lampe,7);
     }
    }
    if(Rivage||I%3!=0)B(P+Z*(H-.62),Rivage?2.21:1.53,.48,.56,Rivage?Toit:Champ?Bois:Sable?Cuivre:Mur);
   }
  }
  if(Rang!=2&&Rang!=5&&Rang!=7)return;
  // À la périphérie, transition vers le biome. Les bouquets se répètent en îlots irréguliers.
  const FVector2D Position=EstNord(Lieu)?PlanNord(Lieu,K,Rang):Pres?PlanPrairies(Lieu,K,Rang):PlanConfins(Lieu,K,Rang);
  for(int I=0;I<15;++I){
   double U=I*.73+Rang;
   FVector P=Rang==7?FVector(I*3.-21.,22.+2.*FMath::Sin(U),0.):
    FVector((Position.X>0.?1.:-1.)*(19.+2.1*FMath::Cos(U)),Position.Y+I-7.,0.);
   P-=FVector(Position,0.);
   const double H=.48+.27*(I%5);
   A.Tige(P-Z*2.2,P+Z*(H-.98),H*1.19,H*.76,I%3?Mur:Toit,6);
   if(Champ||Pres||Lieu==TEXT("DON045")){
    for(int J=0;J<5;++J){
     const FVector D=X*FMath::Cos(J*1.26+U)+Y*FMath::Sin(J*1.26+U);
     A.Feuille(P-Z,P+D*1.37+Z*(H*(1.+.18*J)),Z.Cross(D)*.29,Z*.28,Champ?FColor(202,149,62):FColor(43,111,85));
    }
   }else if(I%4==1)A.Tige(P-Z,P+X*.44+Z*(H*2.34),.54,.03,I%3?Toit:Os,5);
  }
 }
 // Les teintes historiques gardent leur famille. Les nouveaux assets peuvent
 // préciser leur matière dans l'alpha. Les UV suivent la pièce en croissance.
 void Surfaces(TArray<FVector2D>& UV) const
 {
  UV.Reserve(A.Points.Num());
  for(int I=0;I<A.Points.Num();++I){
   const FVector P=A.Points[I]*.01,N=A.Normales[I].GetAbs();
   UV.Add(N.Z>FMath::Max(N.X,N.Y)?FVector2D(P.X,P.Y):FVector2D(N.X>N.Y?P.Y:P.X,P.Z));
   FColor& C=A.Couleurs[I];
   if(C.A>=1&&C.A<=10)continue;
   if(C==Lampe||C==FColor(249,76,11))C.A=6;
   else if(C==Cuivre||C==FColor(237,171,63))C.A=3;
   else if(C==Bois)C.A=1;
   else if(C==Mur)C.A=2;
   else if(C==Toit)C.A=7;
   else if(C==Bord)C.A=5;
   else if(C==FColor(89,209,227)||C==FColor(230,119,41)||C==FColor(32,177,206))C.A=4;
   else C.A=0;
  }
 }
 void Construire(int32 Rang,const FString& Lieu)
 {
  if(Rang!=3){
   if(EstNord(Lieu)||EstPrairie(Lieu)||EstConfins(Lieu))Abords(Lieu,Rang);
   if(EstNord(Lieu)){Nord(Lieu,Rang);return;}
   if(EstPrairie(Lieu)){Prairies(Lieu,Rang);return;}
   if(Lieu==TEXT("DON045")){Kobor(Rang);return;}
   if(Lieu==TEXT("RES345")){Zima(Rang);return;}
   if(Lieu==TEXT("RES079")){Teoco(Rang);return;}
   if(Lieu==TEXT("RES227")){Balo(Rang);return;}
  }
  if(K==TEXT("Pierre")&&(Lieu==TEXT("ANT")||Lieu==TEXT("RES122"))&&(Rang==1||Rang==4||Rang==7)){
    Penurie(Lieu,Rang);
    return;
   }
   if(K==TEXT("Eau")&&Rang!=3){
   if(Lieu==TEXT("RES122")){Havre(Rang);return;}
   if(Lieu==TEXT("ANT")){Teinturerie(Rang);return;}
  }
  if(K==TEXT("Eau") && Rang==1){
   // Le bief traverse la porte, passe sous le bac du gardien et
   // bifurque en amont. Chaque extrémité est raccordée à sa roue.
   auto Bief=[&](FVector Debut,FVector Fin,double Largeur){
    const FVector Axe=(Fin-Debut).GetSafeNormal(), Cote=Z.Cross(Axe).GetSafeNormal();
    const FVector Centre=(Debut+Fin)*.5;
    // Petits remous irréguliers entre les deux berges.
    for(int I=0;I<23;++I){
     const FVector Q=FMath::Lerp(Debut,Fin,(I+.46)/23.)+Cote*(Largeur*.59*FMath::Sin(I*4.1))-Z*.439;
     const FColor Teinte=I%5==1?Os:I%3?FColor(39,178,179):FColor(18,95,132);
     A.Panneau(Q-Cote*.21,Q+Axe*(.46+.115*(I%4)),Q+Cote*.21+Z*.043,Q-Axe*.34,Teinte);
    }
    A.Dalle(Centre-Z*.71,(Fin-Debut)*.5,Cote*Largeur,Z*.23,FColor(22,137,171));
    for(int S:{-1,1}){
     const FVector Rebord=Cote*(S*Largeur);
     A.Dalle(Centre+Rebord-Z*.86,(Fin-Debut)*.5,Cote*.48,Z*.76,Mur);
     T(Debut+Rebord-Z*.11,Fin+Rebord-Z*.11,.16,Toit);
     for(int J=0;J<6;++J){
      const FVector Ancre=FMath::Lerp(Debut,Fin,(J+.35)/6.)+Rebord*1.17;
      T(Ancre-Z*1.4,Ancre+Z*.17,.19,Bois);
     }
     for(int J=0;J<9;++J){
      const FVector Point=FMath::Lerp(Debut,Fin,(J+.3)/9.)+Rebord*(.61+.17*FMath::Cos(4.*J))-Z*.46;
      T(Point,Point+Axe*(.37+.16*(J%4)),.036,Os);
     }
    }
   };
   const FVector Fourche=X*.8+Y*16.+Z*.31;
   Bief(-Y*6.+X*1.,X*6.+Y*8.+Z*.13,1.8);
   Bief(X*6.+Y*8.+Z*.13,Fourche,1.85);
   Bief(Fourche,X*15.+Y*20.+Z*.5,1.44);
   Bief(Fourche,Y*29.+Z*.71,1.81);
   Bief(Fourche,-X*7.4+Y*5.4+Z*.1,1.11);
   for(int J=-6;J<=6;++J)B(X*J*.46+X-Z*.27,.21,1.15,.12,Bois);
  }
  if(K==TEXT("Eau")&&(Rang==3||Rang==4||Rang==7)){
   const FVector Lac=Rang==3 ? -Z*.57 : -Y*4.-Z*.57;
   const double R=Rang==7?8.:5.;
   A.Tige(Lac-Z*1.5,Lac+Z*(Rang==7?.78:Rang==4?.48:.28),R,R,FColor(29,127,161),24);
   for(int I=0;I<24;++I){
    double V=I*PI/12.;
    FVector U=X*FMath::Cos(V)+Y*FMath::Sin(V);
    if(I%6!=0 && I%6!=1 && I%6!=5) A.Tige(Lac+U*R-Z*1.4,Lac+U*R+Z*(Rang==7?.97:Rang==4?.74:.39),.94,.72,I%3?Mur:Toit,6);
    if(I%3)T(Lac+U*(R-.9),Lac+U*(R-.9)+Z.Cross(U)*.91,.068,Os);
   }
   if(Rang!=3)for(int I=1;I<=4;++I){
    const FVector Q=Lac+X*(.34*R+I*.36)-Y*1.36;
    A.Tenture(Q+Z*(.76*R),Q,X*.38,-Y*.56,I%2?FColor(97,202,217):FColor(36,153,193),8);
   }
  }
  if(K==TEXT("Eau")&&Rang==2){
   // L'ancienne crue a laissé une ligne de sel sur les madriers.
   for(int S:{-1,1}){
    for(int J=0;J<18;++J)B(X*(S*(1.09+.24*J))-Y*3.89+Z*(1.14+.09*FMath::Cos(double(J))),.125,.081,.075+.039*(J%3),Os);
    for(int J=0;J<6;++J){
     FVector Q=X*S*(2.+.8*J)-Y*(6.+.23*J);
     A.Tige(Q-Z*1.6,Q+Z*(.29+.08*J),.14,.11,Bois);
    }
   }
   A.Tige(-Y*6.-Z*1.31,-Y*6.-Z*.29,7.4,7.,FColor(24,92,113),19);
  }
  switch(Rang){
   case 1: Porte(); break;
   case 2: Logis(false); Parvis(); break;
   case 3:
    if(Lieu==TEXT("MAR")){
     // Le guet donne sur le gardien sans traverser sa trajectoire.
     // Les treize marches ont le même giron que le balcon du rang six.
     const bool Glace=K==TEXT("Glace");
     const FVector Axe=X*(Glace?-6.2:6.2);
     const FColor Lisse=Glace?FColor(184,222,234):Cuivre;
     const FColor Marche=Glace?FColor(42,74,105,1):Bois;
     const double H=13.*.22-.6;
     for(int J=-2;J<=13;++J){
      const FVector Pas=Axe+Y*((J-13)*.41)+Z*(J*.22-.6);
      B(Pas,1.49,.211,.13,Marche);
      B(Pas-Y*.19+Z*.122,1.49,.021,.009,J%3?Nuit:Lisse);
      for(int S:{-1,1})B(Pas+X*S*1.24-Y*.214,.115,.016,.103,Lisse);
     }
     B(Axe+Y*2.21+Z*(H-.09),2.05,2.,.22,Marche);
     for(int S:{-1,1}){
      const FVector Bas=Axe+X*S*1.42-Y*5.33;
      const FVector Haut=Axe+X*S*1.42+Z*H;
      T(Bas-Z*.74,Haut-Z*.17,.168,Bois);
      const FVector Guide=Bas+Z*.72;
      A.Tige(Guide-Z*.29,Guide+Z*.13,.116,.182,Glace?FColor(134,220,254,6):FColor(253,154,53,6),8);
      A.Tige(Guide+Z*.13,Guide+Z*.36,.229,.027,Nuit,8);
      T(Bas+Z*.44,Haut+Z*1.04,.073,Lisse);
      for(int J:{0,4,8,13}){
       const FVector P=Bas+Y*J*.41;
       T(P-Z*1.4,P+Z*(.44+J*.22),.086,Bois);
      }
      const FVector Coin=Axe+X*S*1.94;
      T(Haut+Z*1.04,Coin+Z*(H+1.04),.073,Lisse);
      T(Coin+Z*(H+1.04),Coin+Y*4.+Z*(H+1.04),.081,Lisse);
      for(int J:{0,4}){
       const FVector Mat=Coin+Y*J;
       T(Mat-Z*1.4,Mat+Z*(H+1.16),.159,Bois);
       T(Mat+Z*(H+.88),Mat+Z*(H+1.09),.206,Lisse);
      }
      T(Coin-Z*.55,Coin+Y*4.+Z*(H-.21),.124,Bois);
      // Le signal se dresse du côté opposé au musicien. La lisse reste
      // continue derrière lui et la montée garde ses deux mains courantes.
      if(S==(Glace?-1:1))continue;
      if(Glace){
       // Trois cornes tournées vers la vallée.
       for(int J=0;J<3;++J){
        const FVector Racine=Coin+Y*(3.89-.38*J)+Z*(H+.16);
        const FVector Bec=Racine+Z*(3.61-.64*J)+Y*.59;
        A.Tige(Racine,Bec,.094,.21,Cuivre,9);
        A.Tige(Bec-Z*.14,Bec,.244,.26,Lisse,9);
        T(Bec,Bec+Z*.028,.175,Nuit);
       }
      }else{
       const FVector Hampe=Coin+Y*4.+Z*(H+3.51);
       T(Coin+Y*4.+Z*H,Hampe,.125,Bois);
       A.Tenture(Hampe,Hampe-Z*2.31,-X*S*.57,Y*.19,FColor(137,23,25,5),7);
       A.Tige(Hampe,Hampe+Z*.54,.239,.015,Cuivre,6);
      }
     }
     T(Axe-X*1.94+Y*4.+Z*(H+1.04),Axe+X*1.94+Y*4.+Z*(H+1.04),.083,Lisse);
    }
    // Le gardien se pose directement sur le terrain, hors du passage.
    if(K==TEXT("Glace")){
     for(int J=0;J<6;++J)A.Bloc(X*(J-3)*1.43+Y*2.4-Z*.8,.5+.3*(J%3),J,Toit);
     for(int S:{-1,1})T(X*(S*2.6)+Y*1.8-Z*.48,X*S*4.1+Y*2.9+Z*2.3,.09,Bois);
    }else if(K==TEXT("Sève")){
     for(int J=0;J<9;++J){
      double Angle=J*.72;
      FVector U=X*FMath::Cos(Angle)+Y*FMath::Sin(Angle);
      A.Tige(-Z*.27,U*4.-Z*.72,.48,.19,Bois);
      A.Feuille(U*3.-Z*.7,U*4.7+Z*(.45+.4*(J%3)),Z.Cross(U)*.55,Z*.71,J%2?Toit:Bord);
     }
    }else if(K==TEXT("Pierre")){
     for(int S:{-1,1})for(int J=0;J<3;++J)B(X*S*3.4+Y*J+Z*(J*.32-.5),.52,.53,.92,Toit);
    }else if(K==TEXT("Feu")){
     for(int I=0;I<12;++I){
      const FVector U=X*FMath::Cos(I*PI/6.)+Y*FMath::Sin(I*PI/6.);
      A.Amande(U*2.3-Z*1.15,U*1.9+Z*(I%3*.37+.24),.38,.49,I,I%2?Bord:Lampe);
     }
    }else if(K==TEXT("Vent")){
     for(int I:{-1,1})A.Tenture(Y*2.+X*I*3.-Z*.57,Y*3.+X*I*4.+Z*4.,X*.4,X*I*1.25,Os);
    }
    break;
   case 4: Beffroi(13.,false); break;
   case 5:
    if(K==TEXT("Eau")){
     for(int S:{-1,1}){
      B(X*S*4.2+Z*4.5,1.1,2.,6.,Mur);
      A.Roue(X*S*4.2+Z*10.6-Y*2.3,X,Z,1.36,Toit,Cuivre);
      T(X*S*3.1+Z*10.7-Y*2.4,X*S*3.1+Z*4.-Y*2.4,.1,Nuit);
      A.Tige(X*S*3.1+Z*3.-Y*2.4,X*S*3.1+Z*5.-Y*2.4,.76,.65,Cuivre);
     }
     B(Z*10.4,5.8,1.,.4,Bois);
     for(int J=0;J<8;++J)B(Z*(J*.83-.4),3.1,.4,.39,J%2?Toit:Bois);
    }else Logis(true);
    break;
   case 6:
    // Des marches pour rejoindre la passerelle depuis la place.
    for(int J=0;J<32;++J){
     const double V=J*.302;
     const FVector Q=-X*7.+Y*(10.85-J*.35)+Z*(V-.56);
     B(Q,1.45,.186,.16,J%4?Bois:Bord);
     if(J%4==0)T(Q-X*1.24-Z*(V+.21),Q-X*1.24+Z*1.02,.12,Toit);
    }
    T(-X*8.24+Y*10.85+Z*.46,-X*8.24+Z*9.98,.09,Cuivre);
    for(int S:{-1,1}){
     FVector Q=X*(S*14.);
     T(Q-Z*15,Q+Z*13,.51,Bois);
     Hampe(Q+Z*12,5.);
     T(Q+Z*5.,Q-X*S*5.+Z*9.,.43,Toit);
    }
    for(int J=-14;J<=14;++J){
     B(X*J+Z*9.,.49,1.76,.22,J%3?Bois:Toit);
     if(K==TEXT("Pierre")&&Lieu!=TEXT("ANT"))B(X*J+Z*(7.9-2.4*FMath::Pow(FMath::Abs(J)/14.,3.)),.5,1.74,.98+2.4*FMath::Pow(FMath::Abs(J)/14.,3.),J%2?Mur:Toit);
     if(K==TEXT("Glace")&&J%3==0)Charpente(X*J+Z*12.,1.7,2.);
     if(K==TEXT("Sève")) A.Feuille(X*J+Z*8.,X*J+Z*(4.+J%3)-Y*2.,X*.62,-Y*.83,Bord);
     if(K==TEXT("Feu")&&J%4==0)A.Tige(X*J+Z*8.8,X*J+Z*6.,.48,1.01,Cuivre,10);
    }
    for(int S:{-1,1}){
     A.Tenture(-X*14.+Y*S*1.7+Z*13.,X*14.+Y*S*1.7+Z*13.,Z*.18,-Z*2.8,Os,18);
     for(int J=-6;J<=6;++J)T(X*J*2.+Y*S*1.7+Z*9.,X*J*2.+Y*S*1.7+Z*(10.2+2.8*J*J/49.),.065,Cuivre);
    }
    for(int J=-3;J<=3;++J){
     if(Lieu==TEXT("ANT")){
      const FVector P=X*J*3.8+Z*9.;
      const FVector Q=P-Z*(1.46+.72*FMath::Abs(J));
      T(P,Q,.057,Bois);
      A.Amande(Q,Q-Z*1.57,.65,.73,J,FColor(59,226,178,6));
     }else Lanterne(X*J*3.8+Z*7.8);
    }
    break;
   case 7: Monument(Lieu); break;
  }
 }
};

// Même assise aux quinze niveaux. Sélectionner une clairière à l'écart du
// monument et minimiser le dénivelé maximal sur les cinq reliefs exportés.
FVector2D Clairiere(const AMzZone& Zone)
{
 // La façade de Givrecloche regarde à l'ouest. Placer le quartier au nord
 // du parvis, sur une corniche à 94 mètres du centre de la tuile.
 // L’axe de lave de Zima court vers +X, −Y depuis (190.7,829.1).
 if(Zone.Id==TEXT("MAR"))return Zone.Centre()+FVector2D(0,-94.);
 const FVector2D Repere=Site(Zone);
 double Score=1.e10;
 FVector2D Choix=Repere+FVector2D(0,-94);
 for(int R:{95,125,155,185,215})for(int I=0;I<24;++I)
 {
  const FVector2D P=Repere+FVector2D(FMath::Sin(I*PI/12.),-FMath::Cos(I*PI/12.))*R;
  float Bord=0;
  Zone.PlusProche(P,Bord);
  if(!Zone.Contient(P.X,P.Y)||Bord<66.f)continue;
  if(Zone.Id==TEXT("RES345") && (P.X>115. || P.Y<953.)) continue;
  if(Zone.Id==TEXT("CIT") && (P.Y>-150. || FMath::Abs(P.X)<48.)) continue;
  double Pente=0;
  for(int J=0;J<5;++J){
   double Max=-1.e9,Min=1.e9;
   for(int U=-5;U<=5;++U) for(int V=-10;V<=5;++V){
    double H=Zone.HauteurPalier(J,P.X+U*5.,P.Y+V*5.);
    Max=FMath::Max(Max,H); Min=FMath::Min(Min,H);
   }
   Pente=FMath::Max(Pente,Max-Min);
  }
  const double Cout=Pente+.026*R+.03*(P.Y-Repere.Y+R);
  if(Cout<Score){Choix=P; Score=Cout;}
 }
 UE_LOG(LogTemp,Display,TEXT("ASSISE %s %.1f %.1f cout %.1f"),*Zone.Id,Choix.X,Choix.Y,Score);
 return Choix;
}

FVector2D Implantation(const FString& Cle,int Rang,const FString& Lieu)
{
 if(FQuartier::EstNord(Lieu))return FQuartier::PlanNord(Lieu,Cle,Rang);
 if(FQuartier::EstPrairie(Lieu))return FQuartier::PlanPrairies(Lieu,Cle,Rang);
 if(FQuartier::EstConfins(Lieu))return FQuartier::PlanConfins(Lieu,Cle,Rang);
 if(Cle==TEXT("Eau")&&Lieu==TEXT("RES122")){
  const FVector2D Port[]={{0,-15},{-13,-6},{-7,-14},{14,-10},{1,6},{0,13},{11,14}};
  return Port[Rang-1];
 }
 if(Cle==TEXT("Eau")&&Lieu==TEXT("ANT")){
  const FVector2D Cuves[]={{0,-17},{-14,-2},{7,-8},{15,1},{-14,13},{-1,5},{1,18}};
  return Cuves[Rang-1];
 }
 if(Cle==TEXT("Pierre")&&Lieu==TEXT("ANT")){
  const FVector2D Rucher[]={{0,-15},{-14,-7},{8,-10},{-14,8},{15,9},{2,12},{1,3}};
  return Rucher[Rang-1];
 }
 if(Cle==TEXT("Pierre")&&Lieu==TEXT("RES122")){
  const FVector2D Peage[]={{0,-15},{-13,-6},{8,-10},{-14,9},{14,8},{0,12},{2,1}};
  return Peage[Rang-1];
 }
 const FVector2D Positions[]={{0,-15},{-13,-5},{7,-8},{15,9},{-15,11},{0,2},{0,18}};
 // Décaler les volumes dominants sans toucher aux appuis de la passerelle.
  FVector2D P=Positions[Rang-1];
  if(Cle==TEXT("Glace")){
   if(Rang==2)P={-14.,-10.};
   if(Rang==4)P={-18.,9.};
   if(Rang==5)P={15.,5.};
   if(Rang==7)P={8.,18.};
  }else if(Cle==TEXT("Feu")){
   if(Rang==2)P={14.,8.};
   if(Rang==4)P={-14.,-7.};
   if(Rang==5)P={-15.,13.};
   if(Rang==7)P={-2.,16.};
  }else if(Cle==TEXT("Sève")){
   if(Rang==2)P={-14.,-8.};
   if(Rang==5)P={1.,12.};
   if(Rang==7)P={-14.,14.};
  }else if(Cle==TEXT("Vent")){
   if(Rang==4)P={3.,17.};
   if(Rang==5)P={-14.,11.};
   if(Rang==7)P={17.,6.};
  }else if(Cle==TEXT("Pierre")){
   if(Rang==2)P={-14.,-9.};
   if(Rang==4)P={-16.,12.};
   if(Rang==5)P={16.,9.};
  }
  return P;
}

static void Peupler(AMzZone& Zone,UProceduralMeshComponent* Sol,bool bPremier)
{
 if(bPremier){

  Zone.Edifices.SetNumZeroed(14);
  Zone.DerniereLisiere=0;
 }
 for(int I=0;I<14;++I){
  const int Rang=I%7+1;
  const float Force=FMath::SmoothStep(float(Rang-1),float(Rang),I<7?-Zone.Niveau:Zone.Niveau);
  UProceduralMeshComponent*& Piece=Zone.Edifices[I];
  if(Rang==7&&Piece&&Zone.Id==TEXT("MAR")&&Force<=0.f){
   for(int J=0;J<Piece->GetNumChildrenComponents();++J){
    auto* Mobile=Cast<UProceduralMeshComponent>(Piece->GetChildComponent(J));
    if(Mobile&&Mobile->ComponentHasTag(TEXT("MzSommetMobile")))Mobile->SetCollisionEnabled(ECollisionEnabled::NoCollision);
   }
  }
  if(Force<=0.f){
   if(Piece&&Piece->IsVisible()){Piece->SetVisibility(false,true);Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);}
   continue;
  }
  const FString& Cle=I<7?Zone.FactionMoins:Zone.FactionPlus;
  const FVector2D Position=Implantation(Cle,Rang,Zone.Id);
  const FVector2D P=Zone.PlacePeuple+Position;
  float Alt=Zone.Hauteur(P.X,P.Y);
  for(int U:{-1,1})for(int V:{-1,1})
   Alt=FMath::Max(Alt,Zone.Hauteur(P.X+U*4.,P.Y+V*3.));
  if(!Piece){
   FAtelier A; A.Origine=FVector::ZeroVector; A.bConstruire=true;
   FQuartier Atelier(A,Cle);
   Atelier.Construire(Rang,Zone.Id);
   if(Rang!=3){
    const int Premier=A.Points.Num();
    Atelier.Habitats(Zone.Id,Rang,Position);
    double Rayon=0.;
    for(int IPoint=Premier;IPoint<A.Points.Num();++IPoint){
     Rayon=FMath::Max(Rayon,(FVector2D(A.Points[IPoint])*.01+Position).Size());
    }
    if(Rayon>34.||Rayon<12.)UE_LOG(LogTemp,Error,TEXT("Habitat hors emprise %s %d %.1f"),*Zone.Id,Rang,Rayon);

    UE_LOG(LogTemp,Display,TEXT("HABITAT %s %s %d %.1f"),*Zone.Id,*Cle,Rang,Rayon);
   }
   TArray<FVector2D> UV;
   Atelier.Surfaces(UV);
   Piece=NewObject<UProceduralMeshComponent>(&Zone);
   Piece->SetupAttachment(Sol);
   Piece->SetCanEverAffectNavigation(false);
   Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
   Piece->SetCollisionResponseToAllChannels(ECR_Ignore);
   Piece->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
   Piece->SetCastShadow(true); Piece->SetCullDistance(52000.f);
   auto* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/M_Quartiers.M_Quartiers"));
   if(!Mat)Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/M_Gravure.M_Gravure"));
   Piece->SetMaterial(0,Mat?Mat:Sol->GetMaterial(0));
   Piece->CreateMeshSection(0,A.Points,A.Indices,A.Normales,UV,A.Couleurs,TArray<FProcMeshTangent>(),true);
   Piece->RegisterComponent();
   // Chaque rang possède son propre maillage triangulé, même sans forme simple.
   MzCollisionFraiche(Piece);
   if(Rang!=3)InstallerArtisans(Zone,Piece,Cle,Rang);
   if(Rang==7&&Zone.Id==TEXT("MAR")){
    const bool Cloche=Cle==TEXT("Glace");
    auto* RefletSommet=NewObject<UPointLightComponent>(&Zone);
    RefletSommet->SetupAttachment(Piece);
    RefletSommet->SetMobility(EComponentMobility::Movable);
    RefletSommet->SetRelativeLocation(Cloche?FVector(185.,-433.,2310.):FVector(-128.,-518.,2390.));
    RefletSommet->SetLightColor(Cloche?FLinearColor(1.f,.66f,.31f):FLinearColor(1.f,.55f,.24f));
    RefletSommet->SetIntensityUnits(ELightUnits::Candelas);
    RefletSommet->SetAttenuationRadius(Cloche?912.f:1610.f);
    RefletSommet->ComponentTags.Add(FName(TEXT("MzRefletSommet")));
    RefletSommet->SetIntensity(0.f);
    RefletSommet->SetCastShadows(false);
    RefletSommet->SetMaxDrawDistance(18000.f);
    RefletSommet->RegisterComponent();
    for(int J=0;J<(Cloche?2:1);++J){
     FAtelier Volant{};
     Volant.Origine=FVector::ZeroVector;
     Volant.bConstruire=true;
     FQuartier Forge(Volant,Cle);
     Forge.MecanismeFoire(J==1);
     TArray<FVector2D> Texture;
     Forge.Surfaces(Texture);
     auto* Mobile=NewObject<UProceduralMeshComponent>(&Zone);
     Mobile->SetupAttachment(Piece);
     Mobile->SetMobility(EComponentMobility::Movable);
     Mobile->SetCanEverAffectNavigation(false);
     Mobile->SetCollisionEnabled(ECollisionEnabled::NoCollision);
     Mobile->SetCollisionResponseToAllChannels(ECR_Ignore);
     Mobile->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
     Mobile->SetMaterial(0,Piece->GetMaterial(0));
     Mobile->SetCullDistance(52000.f);
     Mobile->SetRelativeLocation(FVector(0.,0.,Cloche?2800.:2100.));
     Mobile->ComponentTags.Add(FName(TEXT("MzSommetMobile")));
     if(J)Mobile->ComponentTags.Add(FName(TEXT("MzBattant")));
     Mobile->CreateMeshSection(0,Volant.Points,Volant.Indices,Volant.Normales,Texture,Volant.Couleurs,TArray<FProcMeshTangent>(),true);
     Mobile->RegisterComponent();
     MzCollisionFraiche(Mobile);
    }
   }
   // Reflet du fanal côté public sur le marchand et son client. Le point
   // suit le premier étal, même pendant son apparition et sa disparition.
   if(Rang==1 && Zone.Id==TEXT("MAR")){
    const bool Forge=I<7;
    const FVector2D Devant((Forge?-1.:1.)*(Zone.EcartEtal(Forge)-1.48),-21.55);
    auto* Rampe=NewObject<UPointLightComponent>(&Zone);
    Rampe->SetupAttachment(Piece);
    Rampe->SetMobility(EComponentMobility::Movable);
    Rampe->SetRelativeLocation(FVector(Devant-Position,2.69)*100.);
    Rampe->SetIntensityUnits(ELightUnits::Candelas);
    Rampe->SetIntensity(Forge?47.f:37.f);
    Rampe->SetAttenuationRadius(562.f);
    Rampe->SetLightColor(Forge?FLinearColor(1.f,.52f,.19f):FLinearColor(.68f,.88f,1.f));
    Rampe->SetCastShadows(false);
    Rampe->SetSourceRadius(68.f);
    Rampe->SetMaxDrawDistance(9200.f);
    Rampe->RegisterComponent();
    // Sous la bannière, les lanternes guident les visiteurs entre les
    // guichets. La lumière du seuil reste derrière la table du tirage.
    auto* SeuilFoire=NewObject<UPointLightComponent>(&Zone);
    SeuilFoire->SetupAttachment(Piece);
    SeuilFoire->SetMobility(EComponentMobility::Movable);
    SeuilFoire->SetRelativeLocation(FVector(0.,-210.,323.));
    SeuilFoire->SetIntensityUnits(ELightUnits::Candelas);
    SeuilFoire->SetIntensity(Forge?116.f:99.f);
    SeuilFoire->SetAttenuationRadius(632.f);
    SeuilFoire->SetLightColor(Forge?FLinearColor(1.f,.64f,.32f):FLinearColor(.63f,.84f,1.f));
    SeuilFoire->SetCastShadows(false);
    SeuilFoire->SetSourceRadius(130.f);
    SeuilFoire->SetMaxDrawDistance(9200.f);
    SeuilFoire->RegisterComponent();
   }
   // Une seule source diffuse par halle, entre les fanaux de façade.
   // Son rayon reste dans la travée sud, sans atteindre le guichet central.
   if((Rang==2||Rang==5)&&Zone.Id==TEXT("MAR")){
    auto* LueurHalle=NewObject<UPointLightComponent>(&Zone);
    LueurHalle->SetupAttachment(Piece);
    LueurHalle->SetMobility(EComponentMobility::Movable);
    // Le parvis des Forges au rang cinq dépasse la traverse en pierre.
    // Rapprocher la lumière des visages et la décaler du plan des tuyaux.
    const bool Forges=Cle==TEXT("Feu");
    const double OrdonneeHalle=Forges&&Rang==5?-886.:-747.;
    LueurHalle->SetRelativeLocation(FVector(-17.,OrdonneeHalle-67.,232.));
    LueurHalle->SetIntensityUnits(ELightUnits::Candelas);
    LueurHalle->SetIntensity(Forges?37.f:27.f);
    LueurHalle->SetAttenuationRadius(418.f);
    LueurHalle->SetLightColor(I<7?FLinearColor(1.f,.53f,.23f):FLinearColor(.59f,.82f,1.f));
    LueurHalle->SetCastShadows(false);
    LueurHalle->SetSourceRadius(65.f);
    LueurHalle->SetMaxDrawDistance(9000.f);
    LueurHalle->RegisterComponent();
   }
   // La lumière des lanternes du balcon effleure les billets sous le
   // clavier et les mises sous le vélum, même à l’ombre du grand mât.
   if(Rang==6 && Zone.Id==TEXT("MAR")){
    const bool Brase=Cle==TEXT("Feu");
    auto* RefletBalcon=NewObject<UPointLightComponent>(&Zone);
    RefletBalcon->SetupAttachment(Piece);
    RefletBalcon->SetMobility(EComponentMobility::Movable);
    RefletBalcon->SetRelativeLocation(FVector(-64.,260.,612.));
    RefletBalcon->SetIntensityUnits(ELightUnits::Candelas);
    RefletBalcon->SetIntensity(Brase?28.f:19.f);
    RefletBalcon->SetAttenuationRadius(435.f);
    RefletBalcon->SetLightColor(Brase?FLinearColor(1.f,.64f,.32f):FLinearColor(.68f,.86f,1.f));
    RefletBalcon->SetCastShadows(false);
    RefletBalcon->SetSourceRadius(69.f);
    RefletBalcon->SetMaxDrawDistance(6500.f);
    RefletBalcon->RegisterComponent();
   }
   // Les deux fanaux des rangs élevés suivent la visibilité du quartier.
   if((Rang==4||Rang==7) && (FQuartier::EstNord(Zone.Id)||FQuartier::EstPrairie(Zone.Id)||FQuartier::EstConfins(Zone.Id))){
    auto* Fanal=NewObject<UPointLightComponent>(&Zone);
    Fanal->SetupAttachment(Piece);
    Fanal->SetMobility(EComponentMobility::Movable);
    Fanal->SetRelativeLocation(Rang==4?FVector(185.,-640.,395.):FVector(-210.,-825.,845.));
    Fanal->SetIntensityUnits(ELightUnits::Candelas);
    Fanal->SetIntensity((Rang==4?125.f:185.f)*(Zone.Id==TEXT("RES")||Zone.Id==TEXT("RES079")||Zone.Id==TEXT("DON")?.39f:1.f));
    Fanal->SetAttenuationRadius(Rang==4?1320.f:1610.f);
    Fanal->SetLightColor(Cle==TEXT("Feu")?FLinearColor(1.f,.4f,.09f):Cle==TEXT("Glace")||Cle==TEXT("Eau")?
     FLinearColor(.39f,.81f,1.f):FLinearColor(1.f,.76f,.41f));
    Fanal->SetCastShadows(false);
    Fanal->SetSourceRadius(41.f);
    Fanal->RegisterComponent();
   }
   if(Rang==3){
    FAtelier G; G.Origine=FVector::ZeroVector; G.bConstruire=true;
    FAtelier Membres[2];
    for(auto& Bras:Membres){Bras.Origine=FVector::ZeroVector;Bras.bConstruire=true;}
    Faune(G,Membres,Cle,FVector::ZeroVector);
    auto* Gardien=NewObject<UProceduralMeshComponent>(&Zone);
    Gardien->SetupAttachment(Piece);
    Gardien->SetCanEverAffectNavigation(false);
    Gardien->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Gardien->SetMaterial(0,Piece->GetMaterial(0));
    Gardien->SetCullDistance(52000.f);
    Gardien->CreateMeshSection(0,G.Points,G.Indices,G.Normales,TArray<FVector2D>(),G.Couleurs,TArray<FProcMeshTangent>(),false);
    Gardien->RegisterComponent();
    for(auto& Bras:Membres){
     auto* Membre=NewObject<UProceduralMeshComponent>(&Zone);
     Membre->SetupAttachment(Gardien);
     Membre->SetCanEverAffectNavigation(false);
     Membre->SetCollisionEnabled(ECollisionEnabled::NoCollision);
     Membre->SetMaterial(0,Piece->GetMaterial(0));
     Membre->SetCullDistance(52000.f);
     Membre->CreateMeshSection(0,Bras.Points,Bras.Indices,Bras.Normales,TArray<FVector2D>(),Bras.Couleurs,TArray<FProcMeshTangent>(),false);
     Membre->RegisterComponent();
    }
    if(Zone.Id==TEXT("MAR")){
     // Le gardien doit rester le premier enfant de ce rang.
     InstallerArtisans(Zone,Piece,Cle,3);
     auto* FanalGuet=NewObject<UPointLightComponent>(&Zone);
     FanalGuet->SetupAttachment(Piece);
     FanalGuet->SetMobility(EComponentMobility::Movable);
     const bool FroidGuet=Cle==TEXT("Glace");
     FanalGuet->SetRelativeLocation(FVector(FroidGuet?-620.:620.,126.,516.));
     FanalGuet->SetIntensityUnits(ELightUnits::Candelas);
     FanalGuet->SetIntensity(FroidGuet?23.f:34.f);
     FanalGuet->SetAttenuationRadius(550.f);
     FanalGuet->SetLightColor(FroidGuet?FLinearColor(.58f,.79f,1.f):FLinearColor(1.f,.58f,.26f));
     FanalGuet->SetCastShadows(false);
     FanalGuet->SetSourceRadius(58.f);
     FanalGuet->SetMaxDrawDistance(8100.f);
     FanalGuet->RegisterComponent();
    }
    UE_LOG(LogTemp,Display,TEXT("GARDIEN %s %s %d %d %d"),*Zone.Id,*Cle,G.Points.Num(),Membres[0].Points.Num(),Membres[1].Points.Num());
   }
   UE_LOG(LogTemp,Display,TEXT("QUARTIER %s %s %d faces=%d"),*Zone.Id,*Cle,Rang,A.Indices.Num()/3);
  }
  Piece->SetRelativeLocation(FVector(P,Alt+.64f-(1.f-Force)*3.f)*100.);
  Piece->SetRelativeScale3D(FVector(FMath::Max(.01f,Force)));
  Piece->SetVisibility(true,true);
  Piece->SetCollisionEnabled(Force>.97f?ECollisionEnabled::QueryOnly:ECollisionEnabled::NoCollision);
  if(Rang==7&&Zone.Id==TEXT("MAR")){
   for(int J=0;J<Piece->GetNumChildrenComponents();++J){
    auto* Mobile=Cast<UProceduralMeshComponent>(Piece->GetChildComponent(J));
    if(Mobile&&Mobile->ComponentHasTag(TEXT("MzSommetMobile")))Mobile->SetCollisionEnabled(Piece->GetCollisionEnabled());
    auto* Reflet=Cast<UPointLightComponent>(Piece->GetChildComponent(J));
    if(Reflet&&Reflet->ComponentHasTag(TEXT("MzRefletSommet")))Reflet->SetIntensity(Force*(Cle==TEXT("Glace")?47.f:186.f));
   }
  }
 }
 // Un seul maillage sans collision, indépendant de l'altitude des maisons.
 // Rééchantillonner au changement de rang et une fois le terrain stabilisé.
 const int Palier=FMath::RoundToInt(Zone.Niveau);
 auto*& Bordure=Zone.LisiereVillage;
 auto RetirerAppuis=[&](){
  if(Bordure&&Zone.Id==TEXT("MAR")){
   for(int J=0;J<Bordure->GetNumChildrenComponents();++J)
    if(auto* LampeFoire=Cast<UPointLightComponent>(Bordure->GetChildComponent(J)))
     if(LampeFoire->ComponentHasTag(TEXT("MzVeilleuseFoire"))||LampeFoire->ComponentHasTag(TEXT("MzFanalLoge")))LampeFoire->SetVisibility(false);
   for(int I=0;I<Bordure->GetNumChildrenComponents();++I)
    if(auto* Mat=Cast<UBoxComponent>(Bordure->GetChildComponent(I)))
     if(Mat->ComponentHasTag(TEXT("MzAppuiFoire")))Mat->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  }
 };
 const bool PlaceNeutre=Zone.Id==TEXT("MAR")&&Zone.Niveau==0.f;
 if(!Palier&&!PlaceNeutre){
  RetirerAppuis();
  if(Bordure)Bordure->SetVisibility(false);
  Zone.DerniereLisiere=0;
  return;
 }
 if(Palier==Zone.DerniereLisiere&&Zone.Niveau!=Zone.NiveauCible)return;
 auto* Modele=Zone.Edifices[Palier>0?7:0];
 if(!Modele&&!PlaceNeutre)return;
 if(!Bordure){
  Bordure=NewObject<UProceduralMeshComponent>(&Zone);
  Bordure->SetupAttachment(Sol);
  Bordure->SetCanEverAffectNavigation(false);
  Bordure->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  Bordure->SetCullDistance(52000.f);
  Bordure->RegisterComponent();
 }
 FAtelier Talus{};
 Talus.Origine=FVector::ZeroVector;
 Talus.bConstruire=true;
 FQuartier Vegetation(Talus,Palier>0?Zone.FactionPlus:Zone.FactionMoins);
 for(int R=1;R<=FMath::Abs(Palier);++R)Vegetation.Lisiere(Zone,R);
 if(PlaceNeutre){
  RetirerAppuis();
  Vegetation.Lisiere(Zone,0);
 }else if(Zone.Id==TEXT("MAR")){
  // Les repères du marché sont posés sur la même assise que le premier étal.
  // La bordure sans collision est reconstruite à chaque changement de rang.
  Talus.Origine=Modele->GetRelativeLocation()*.01-FVector(Zone.PlacePeuple,0.);
  RetirerAppuis();
  Vegetation.EnseignesFoire(Zone,FMath::Abs(Palier),Bordure);
  Talus.Origine=FVector::ZeroVector;
 }
 TArray<FVector2D> UVTalus;
 Vegetation.Surfaces(UVTalus);
 Bordure->SetRelativeLocation(FVector(Zone.PlacePeuple,0.)*100.);
 if(PlaceNeutre){
  auto* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/M_Quartiers.M_Quartiers"));
  Bordure->SetMaterial(0,Mat?Mat:Sol->GetMaterial(0));
 }else Bordure->SetMaterial(0,Modele->GetMaterial(0));
 Bordure->CreateMeshSection(0,Talus.Points,Talus.Indices,Talus.Normales,UVTalus,Talus.Couleurs,TArray<FProcMeshTangent>(),false);
 Bordure->SetVisibility(true);
 Zone.DerniereLisiere=Palier;
}

void AnimerFaune(AMzZone& Zone,double Temps)
{
 if(Zone.Edifices.Num()!=14)return;
 AnimerArtisans(Zone,Temps);
 if(Zone.Id==TEXT("MAR")&&FMath::Abs(Zone.Niveau)>6.f){
  const bool Gel=Zone.Niveau>0.f;
  auto* Monument=Zone.Edifices[Gel?13:6];
  if(Monument&&Monument->IsVisible())for(int J=0;J<Monument->GetNumChildrenComponents();++J){
   auto* Mobile=Monument->GetChildComponent(J);
   if(!Mobile||!Mobile->ComponentHasTag(TEXT("MzSommetMobile")))continue;
   const double Phase=Temps*2.*PI/3.75;
   const double Cran=Temps/1.6;
   const double Avance=FMath::FloorToDouble(Cran)+FMath::SmoothStep(.08,.81,FMath::Frac(Cran));
   const double Balancement=11.*FMath::Sin(Phase);
   const double AngleSommet=Gel?Balancement+(Mobile->ComponentHasTag(TEXT("MzBattant"))?17.53*FMath::Sin(Phase-1.16):0.)
     :360.*(.5-FMath::Fmod(Avance,13.))/13.;
   Mobile->SetRelativeRotation(FRotator(AngleSommet,0.,0.));
  }
 }
 if(FMath::Abs(Zone.Niveau)<=2.f)return;
 const bool Plus=Zone.Niveau>0;
 auto* Socle=Zone.Edifices[Plus?9:2];
 if(!Socle||!Socle->IsVisible()||!Socle->GetNumChildrenComponents())return;
 const FString& K=Plus?Zone.FactionPlus:Zone.FactionMoins;
 const double T=Temps+Zone.PlacePeuple.X*.03;
 FVector P(0.,0.,-63.);
 double Angle=9.*FMath::Sin(T*.83);
 if(K==TEXT("Feu")||K==TEXT("Vent")){
  P=FVector(93.*FMath::Sin(T),50.*FMath::Cos(T),136.+58.*FMath::Sin(T*2.1));
  Angle=19.*FMath::Cos(T);
  // La grande rémige frôlait la volée du guet. Garder le vol au-dessus
  // de la clairière, entre le seuil et la tribune.
  if(Zone.Id==TEXT("MAR")&&K==TEXT("Feu")){
   P.X=-143.+49.*FMath::Sin(T);
   P.Y+=94.;
  }
 }else if(K==TEXT("Eau")){
  P=FVector(155.+97.*FMath::Sin(T*.86),-165.,-39.);
 }else if(K==TEXT("Sève"))Angle*=.12;
 Socle->GetChildComponent(0)->SetRelativeLocationAndRotation(P,FRotator(0.,Angle,0.));
 // Les maillages conservent le repère du corps. La compensation
 // du pivot maintient l'attache des épaules et des fanaux.
 auto* Corps=Socle->GetChildComponent(0);
 for(int Bras=0;Bras<Corps->GetNumChildrenComponents();++Bras){
  const double S=Bras?1.:-1.;
  const double Phase=T+S*.45;
  FVector Pivot;
  FRotator R=FRotator::ZeroRotator;
  if(K==TEXT("Feu")){
   Pivot=FVector(25.*S,0,323);
   R.Pitch=S*(-26.+28.*FMath::Sin(4.2*T));
  }else if(K==TEXT("Vent")){
   Pivot=FVector(17.*S,24,313);
   R.Yaw=S*(17.+32.*FMath::Sin(8.7*T));
  }else if(K==TEXT("Eau")){
   Pivot=FVector(133.*S,-81,168);
   R.Pitch=S*(-12.+14.*FMath::Sin(2.3*Phase));
  }else if(K==TEXT("Glace")){
   Pivot=FVector(96.*S,-188,271);
   R.Roll=11.*FMath::Sin(2.9*Phase);
  }else if(K==TEXT("Pierre")){
   Pivot=FVector(141.*S,0,381);
   R.Roll=6.*FMath::Sin(1.6*Phase);
  }else{
   Pivot=FVector(52.*S,0,348);
   R.Pitch=S*7.*FMath::Sin(1.2*Phase);
  }
  Corps->GetChildComponent(Bras)->SetRelativeLocationAndRotation(Pivot-R.RotateVector(Pivot),R);
 }
}
