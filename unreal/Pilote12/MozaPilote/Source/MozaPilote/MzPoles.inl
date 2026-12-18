// Formes du récit, en mètres. Les masses émergent une à une ; aucune
// variation du nombre de sommets entre deux niveaux interpolés.
{
 const FVector Est(1,0,0), Nord(0,1,0);
 const FColor Suie(29,22,39), Sang(171,29,29), Miel(255,179,45);
 const auto Stade=[&](int Signe,int Rang) {
  return FMath::SmoothStep(double(Rang)-1.,double(Rang)+1.,Signe*double(Zone.Niveau));
 };
 if(Code==TEXT("DON"))
 {
  // Les neuf tablettes suspendues barrent le ciel. Leurs chaînes cèdent
  // à la pression des jets volcaniques qui montent du fond du puits.
  for(int I=0;I<9;++I) {
   const double A=(I-8)*2.*PI/9.+.14;
   const FVector D=Rayon(A), T(-D.Y,D.X,0);
   const FVector P=SolLocal(41*D.X,41*D.Y);
   const double K=Stade(-1,1+(I*5)%7), L=Stade(1,1+(I*4)%7);
   const FVector B=P+D*8-Haut*(67*(1-K)), Q=B+Haut*(38+I%3*6)-D*9;
   M.Tige(B-Haut*14,Q,5.,3.,Suie,6);
   M.Dalle(Q,D*4,T*8,Haut*.84,Sang);
   M.Dalle(Q+Haut*1.2,D*3,T*6,Haut*.45,Miel);
   for(int J : {-1,1}) {
    const FVector U=Q+T*(J*4);
    M.Tige(U,U-D*19-Haut*11,.38,.38,Bronze);
    M.Tige(U-D*19-Haut*11,U-D*38-Haut*8,.38,.38,Bronze);
    M.Tige(U,U+D*5-Haut*24,.56,.27,Sang);
   }
   M.Dalle(Q-D*2-Haut*9,D*1.5,T*4,Haut*9,Sang);
   for(int J=0;J<6;++J)
    M.Dalle(Q-D*3.55-Haut*(3+J*2.3),D*.18,T*(1.2+(I+J)%3*.7),Haut*.33,Miel);
   const FVector Source=P-D*14-Haut*36;
   for(int J=0;J<3;++J) {
    FVector Dernier=Source;
    for(int N=1;N<=12;++N) {
     const double U=N/12.;
     const FVector V=Source+Haut*(U*(1-U)*(174+I%3*31-J*11)*L)
      -D*(U*(16+J*4))+T*((J-1)*9*U);
     M.Tige(Dernier,V,1.2-.083*N,1.16-.083*N,J==1?Miel:FColor(255,67,9),4);
     Dernier=V;
    }
   }
  }
 }
 if(Code==TEXT("RES"))
 {
  // Galles fendues et filaments sous tension, puis chapelet d'îlots
  // nourriciers à la dérive, aux floraisons d'amarante.
  for(int I=0;I<14;++I) {
   const FVector D=Rayon((I%2?1.:-1.)*(.38+(I/2)*.295));
   const FVector Base=D*(31+I%4*5);
   const int Rang=1+I%7;
   const double K=Stade(-1,Rang), L=Stade(1,Rang);
   const int Debut=M.Points.Num();
   const FVector P=Base+Haut*(13+(I*7)%19);
   for(int J=0;J<5;++J) {
    const FVector V=Rayon(J*1.257+I);
    M.Tige(P+V*5-Haut*28,P+V*3,.15,.74,Suie);
    M.Amande(P-Haut*9,P+Haut*7+V*3,3.6,3.8,J,J%2?FColor(79,48,69):FColor(128,85,47));
    M.Feuille(P+V*4-Haut*6,P+V*6+Haut*11,FVector(-V.Y,V.X,0)*2,V*3,Suie);
    M.Amande(P+V*5,P+V*5+Haut*3,1.18,1.35,J,FColor(224,189,26));
   }
   M.Emerger(Debut,SolLocal(Base.X,Base.Y),K);
   const int Jardin=M.Points.Num();
   const FVector Q=Base+Haut*(15+I%5*4);
   M.Amande(Q-Haut*13,Q+Haut,7.,7.,I,FColor(134,68,55),8);
   M.Tige(Q,Q+Haut,7.2,6.8,FColor(70,151,53),10);
   for(int J=0;J<10;++J) {
    const FVector V=Rayon(J*.628+I), S=Q+V*5;
    M.Tige(S,S+Haut*(5+J%4),.22,.1,FColor(107,160,35),4);
    M.Amande(S+Haut*(4+J%4),S+Haut*(8+J%4),.8,.75,J,J%3?FColor(216,31,75):Miel);
    M.Feuille(S+Haut*2,S+V*5+Haut*4,FVector(-V.Y,V.X,0)*1.55,Haut*2,FColor(128,179,43));
    M.Tige(Q+V*6,Q+V*7-Haut*(8+J%5*2),.42,.04,FColor(54,124,61),4);
   }
   M.Emerger(Jardin,SolLocal(Base.X,Base.Y),L);
  }
 }
 if(Code==TEXT("ANT"))
 {
  // Les contrebandiers emprisonnent la lumière dans des cages de vannerie.
  // À l'aurore, le canal devient une rue couverte de voiles de teinturiers.
  const FColor Drap[]={FColor(163,23,96),Miel,FColor(42,58,150)};
  for(int S : {-1,1}) for(int I=0;I<7;++I) {
   const double K=Stade(-1,7-I), L=Stade(1,7-I);
   const FVector B=SolLocal(11*I-29,S*(19+I%3*5));
   const FVector Q=B+Haut*(K*(21+I%3*6)-42*(1-K));
   for(int J=0;J<9;++J) {
    const FVector D=Rayon(J*2.*PI/9.);
    const FVector P=Q+D*6;
    M.Tige(P-Haut*17,Q+Haut*6,.55,.13,Suie,4);
    M.Tige(P-Haut*17,P-Haut*45,1.1,.32,Suie,4);
    M.Tige(P-Haut*6,Q+Haut*(9+J%3*2)+D*7,.65,.04,Suie,4);
   }
   for(int J=0;J<5;++J) {
    const double R=5.5-.97*J;
    M.Tige(Q+Haut*(J*4-15),Q+Haut*(J*4-14.4),R,R,Suie,9);
    M.Amande(Q+Haut*(J*4-14.4),Q+Haut*(J*4-11),R*.73,R*.73,J,FColor(29,213,189));
   }
   const FVector A=B+Haut*(L*(21+I%2*7)-45*(1-L));
   M.Tige(A-Haut*85,A,1.25,.55,Bronze);
   M.Tige(A,A+Haut*3,.86,.08,Miel);
   const FVector C=A-Nord*S*(14+I%3*5)+Haut*(5+I%3);
   M.Tige(A-Haut*7,C,.48,.22,Bronze);
   for(int J=-1;J<=1;++J) {
    const FVector E=Est*(3.1*J);
    M.Tenture(A+E-Est*1.5,C+E-Est*1.5,Est*3,-Haut*(4.+J*.65),Drap[(I+J+1)%3],9);
    M.Tenture(C+E-Est*1.5,C+E-Est*1.5-Haut*(3+J+I%3),Est*3,Nord*S*.8,Drap[(I+J+1)%3],4);
    M.Amande(C+E-Haut*(4+J+I%3),C+E-Haut*(3+J+I%3),.42,.42,J,Miel);
   }
   M.Tige(A-Est*4.8,A+Est*4.8,.29,.29,Miel);
   M.Tige(C-Est*4.8,C+Est*4.8,.29,.29,Miel);
  }
 }
}
