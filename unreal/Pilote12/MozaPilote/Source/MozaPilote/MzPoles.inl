// Formes du récit, en mètres. Les rangs 1..7 atteignent leur taille finale
// au niveau correspondant. Les deux ensembles restent enfouis au niveau 0.
// Le nombre de sommets et l'ordre des faces restent stables pendant la mue.
{
 const FVector Est(1,0,0), Nord(0,1,0);
 const FColor Suie(29,22,39), Sang(171,29,29), Miel(255,179,45);
 const FColor Ecume(175,230,229), Mer(29,112,141), Fond(26,59,82);
 const auto Stade=[&](int Signe,int Rang) {
  return FMath::SmoothStep(double(Rang)-1.,double(Rang),Signe*double(Zone.Niveau));
 };

 if(Code==TEXT("RES079"))
 {
  // Teoco. Les deux rives restent au-delà de |y|=10, y compris pendant
  // le déploiement. Les sept appuis de l'axe ouest-est restent dégagés.
  const FColor Granite(83,63,68), Calcaire(202,164,111), Porphyre(142,65,49);
  const int Rangs[]={6,3,1,5,2,4,7};
  for(int I=0;I<7;++I) for(int Signe : {-1,1})
  {
   const int Rang=Rangs[I];
   const double X=-29.+I*10.;
   const double Y=Signe*(24.+4.5*FMath::Sin(I*1.71+Signe));
   const FVector P=SolLocal(X,Y);
   const FVector Vers=Nord*Signe;

   // Eau : deux aqueducs ruinés se remplissent par tronçons. La double
   // arche porte une auge et une chute rejoint le bassin au pied de la pile.
   const int DebutEau=M.Points.Num();
   const double H=15.+I*2.2+Signe*1.7;
   const FVector Canal=P+Haut*H;
   for(int J : {-1,1})
   {
    const FVector Pied=SolLocal(X+J*4.48,Y);
    const FVector Cle=Canal+Est*(J*4.48);
    M.Tige(Pied-Haut*4,Cle,1.83,1.06,Fond,6);
    M.Tige(Cle-Haut*2,Cle,1.48,1.9,Mer,6);
   }
   for(int J=0;J<9;++J)
   {
    const double A=PI*J/9., B=PI*(J+1)/9.;
    const FVector U=Canal+Est*(4.5*FMath::Cos(A))+Haut*(6*FMath::Sin(A)-7.7);
    const FVector V=Canal+Est*(4.5*FMath::Cos(B))+Haut*(6*FMath::Sin(B)-7.7);
    M.Tige(U,V,.88,.88,J==4?Ecume:Mer,5);
   }
   M.Dalle(Canal,Est*5.35,Nord*2.1,Haut*.83,Fond);
   M.Dalle(Canal+Haut*.94,Est*5.4,Nord*2.23,Haut*.29,Ecume);
   const FVector Bassin=SolLocal(X,Y-Signe*5.4);
   M.Tige(Bassin-Haut*2,Bassin+Haut*.75,4.42,4.05,Fond,10);
   M.Tige(Bassin+Haut*.74,Bassin+Haut*.99,3.65,3.48,Mer,10);
   for(int J=-1;J<=1;++J)
   {
    const FVector Source=Canal-Vers*2.1+Est*(J*.98)+Haut*1.14;
    const FVector Fin=Bassin+Est*(J*1.34)+Haut;
    M.Tenture(Source,Fin,Est*.98,-Vers*(1.05+.29*J)+Haut*1.85,J?Mer:Ecume,8);
    M.Amande(Fin-Haut*.24,Fin+Haut*(2.+.45*J),.73,.85,J,Ecume);
   }
   M.Emerger(DebutEau,P,Stade(-1,Rang));

   // Pierre : une enceinte à redans monte vers le sanctuaire. Les pierres
   // hautes portent un œil de bronze à travers lequel le ciel reste visible.
   const int DebutPierre=M.Points.Num();
   const double HauteurMur=9.+3.1*I+2.4*(I%2)+Signe;
   for(int J=0;J<5;++J)
   {
    const double PasMur=HauteurMur/5.;
    const FVector CentreMur=P+Haut*(PasMur*(J+.5)-1.8)+Vers*(.76*J);
    M.Dalle(CentreMur,Est*(5.6-.32*J),Nord*(5.4-.52*J),Haut*(PasMur*.5+1.12),J%2?Granite:Porphyre);
    M.Dalle(CentreMur+Haut*(PasMur*.5+.72),Est*(5.74-.32*J),Nord*(5.53-.52*J),Haut*.31,Calcaire);
   }
   const FVector SommetMur=P+Haut*HauteurMur+Vers*3.04;
   for(int J : {-1,1})
   {
    const FVector BasePilier=SommetMur+Est*(J*3.);
    M.Tige(BasePilier-Haut*2,BasePilier+Haut*6,1.33,.85,Granite,4);
    M.Tige(BasePilier+Haut*6,BasePilier+Haut*9,1.24,.08,Calcaire,4);
    const FVector Talon=SolLocal(X+J*3,Y-Signe*6);
    M.Tige(Talon-Haut*3,BasePilier-Haut*5,2.,1.1,Calcaire,4);
   }
   M.Roue(SommetMur+Haut*3.21,Est,Haut,2.62,Bronze,Miel);
   const FVector PierreHaute=SommetMur+Haut*6.6;
   M.Dalle(PierreHaute,Est*4.8,Nord*1.44,Haut*.55,Granite);
   M.Emerger(DebutPierre,P,Stade(1,Rang));
  }
 }
 if(Code==TEXT("DON"))
 {
  // Les neuf Édits. Côté Glace, les tablettes cristallisées dessinent une
  // couronne suspendue. Côté Feu, les jets suivent le bord du gouffre.
  const FColor Givre(133,208,237), Veine(52,102,153), Braise(255,67,9);
  for(int I=0;I<9;++I)
  {
   const double A=(I-8)*2.*PI/9.+.14;
   const FVector D=Rayon(A), T(-D.Y,D.X,0);
   const FVector P=SolLocal(41*D.X,41*D.Y);
   const int DebutGel=M.Points.Num();
   const FVector Q=P+Haut*(31+I%3*5)+D*3;
   M.Tige(P-Haut*6,Q,5.7,2.8,Fond,6);
   M.Dalle(Q,D*4,T*8,Haut*.84,Veine);
   M.Dalle(Q+Haut*1.2,D*3.5,T*7,Haut*.45,Ecume);
   for(int J : {-1,1})
   {
    const FVector U=Q+T*(J*5);
    M.Tige(U-D*1.6,U-D*9-Haut*7,.41,.41,Givre,5);
    M.Tige(U-D*9-Haut*7,U-D*10-Haut*18,1.37,.05,Givre,5);
    M.Tige(U,U+D*6-Haut*24,1.24,.24,Veine,5);
    M.Tige(U,U+D*2+Haut*(5.+(I+J+1)%4),1.56,.06,Ecume,5);
   }
   const FVector Ecrit=Q-D*9-Haut*14;
   M.Dalle(Ecrit,D*1.56,T*5.33,Haut*8.1,Veine);
   M.Dalle(Ecrit-D*1.55,D*.28,T*4.68,Haut*7.37,Fond);
   for(int J=0;J<6;++J)
    M.Dalle(Ecrit-D*1.91+Haut*(5.3-J*2.14),D*.18,T*(1.2+(I+J)%3*.88),Haut*.33,Givre);
   for(int J=-2;J<=2;++J)
   {
    const FVector Pointe=Ecrit+T*(2*J)-Haut*7.9;
    M.Tige(Pointe,Pointe-Haut*(5.+(I+J+2)%5*2.),.92,.06,J%2?Givre:Veine,5);
   }
   M.Emerger(DebutGel,P,Stade(-1,1+(I*5)%7));

   const int DebutFeu=M.Points.Num();
   const FVector Source=P-D*10-Haut*5;
   M.Tige(Source-Haut*23,Source,4.8,3.3,Suie,7);
   M.Tige(Source,Source+Haut*1.4,3.35,3.91,Sang,7);
   for(int J=0;J<3;++J)
   {
    FVector Dernier=Source;
    for(int N=1;N<=12;++N)
    {
     const double U=N/12.;
     const FVector V=Source+Haut*(U*(1-U)*(113+I%3*29-J*17)-U*U*22.)
      -D*(U*(16+J*4))+T*((J-1)*13*U);
     M.Tige(Dernier,V,1.24-.082*N,1.18-.082*N,J==1?Miel:Braise,4);
     if(N%3==1) M.Amande(V+T*2,V+T*2.64+Haut*(1.65+J),.63,.62,J,J?Braise:Miel,4);
     Dernier=V;
    }
   }
   M.Emerger(DebutFeu,P,Stade(1,1+(I*4)%7));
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
   const FVector Racine=SolLocal(Base.X,Base.Y);
   const FVector P=Racine+Haut*(19+(I*7)%19);
   for(int J=0;J<5;++J) {
    const FVector V=Rayon(J*1.257+I);
    const FVector Pied=SolLocal(Base.X+V.X*6,Base.Y+V.Y*6);
    M.Tige(Pied-Haut*2,P+V*3,1.1,.74,FColor(46,83,47));
    M.Feuille(P+V*3-Haut*7,P+V*11+Haut*2,FVector(-V.Y,V.X,0)*2.73,Haut*4,FColor(108,153,55));
    M.Amande(P-Haut*9,P+Haut*7+V*3,3.6,3.8,J,J%2?FColor(36,84,46):FColor(101,116,43));
    M.Feuille(P+V*4-Haut*6,P+V*6+Haut*11,FVector(-V.Y,V.X,0)*2,V*3,FColor(63,102,43));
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
   // La voilure au-dessus des chapelets d'îles indique le vent dominant.
   const FVector Mat=Q+Haut*(12+I%3);
   M.Tige(Q,Mat,.35,.14,Bronze,5);
   for(int J=0;J<3;++J)
   {
    const FVector V=Mat-Haut*(J*2.75);
    M.Tenture(V,V+Est*(10.+J)-Nord*(I%3-1)*3-Haut*2.,Haut*(-1.48+.18*J),
     Nord*(2.+J*.37)+Haut*1.1,J==1?Miel:Ecume,7);
   }
   M.Emerger(Jardin,SolLocal(Base.X,Base.Y),L);
  }
 }
 if(Code==TEXT("ANT"))
 {
  // Deux quais, dégagés sur l'axe de la ruche. Les cages deviennent des
  // bastions de basalte ou des ateliers de teinture mus par l'eau.
  const FColor Drap[]={FColor(59,109,177),Ecume,FColor(44,158,171)};
  const FColor Basalte(64,56,69), Gres(172,132,90);
  for(int S : {-1,1}) for(int I=0;I<7;++I)
  {
   const FVector B=SolLocal(11*I-29,S*(21+I%3*5));
   const FVector Interieur=Nord*(-S);
   const int DebutRoc=M.Points.Num();
   const FVector Q=B+Haut*(16+I%3*5+S);
   for(int J=0;J<7;++J)
   {
    const FVector D=Rayon(J*2.*PI/7.);
    const FVector Pied=SolLocal(B.X+D.X*5.2,B.Y+D.Y*5.2);
    M.Tige(Pied-Haut*4,Q+D*3.1,1.99,1.26,J%2?Suie:Basalte,5);
    M.Tige(Q+D*3.1,Q+D*4.8+Haut*(2.1+J%3),1.54,.21,Gres,4);
   }
   for(int J=0;J<3;++J)
   {
    const FVector CentreBloc=Q-Haut*(J*4.7);
    M.Tige(CentreBloc-Haut*.65,CentreBloc+Haut*.27,5.1+.47*J,4.8+.47*J,J==1?Bronze:Gres,7);
   }
   M.Tige(Q,Q+Haut*5,3.76,2.4,Basalte,5);
   M.Tige(Q+Haut*5,Q+Haut*(9+I%3),2.58,.17,Gres,5);
   M.Emerger(DebutRoc,B,Stade(-1,7-I));

   const int DebutQuai=M.Points.Num();
   const FVector A=B+Haut*(13+I%2*5+S);
   const FVector C=A+Interieur*10+Haut*(4+I%3);
   M.Tige(B-Haut*4,A,1.25,.55,Bronze);
   M.Tige(A,A+Haut*3,.86,.08,Miel);
   M.Tige(A-Haut*7,C,.48,.22,Bronze);
   for(int J=-1;J<=1;++J)
   {
    const FVector E=Est*(3.1*J);
    M.Tenture(A+E-Est*1.5,C+E-Est*1.5,Est*3,-Haut*(4.+J*.65),Drap[(I+J+1)%3],9);
    const FVector Bas=SolLocal(C.X+E.X,C.Y+S*3.);
    M.Tenture(C+E-Est*1.24,Bas-Est*1.24,Est*2.48,Nord*S*1.32,J?Mer:Ecume,7);
    M.Amande(Bas-Haut*1.8,Bas+Haut*1.4,2.1,2.64,J,Ecume,7);
   }
   M.Tige(A-Est*4.8,A+Est*4.8,.29,.29,Miel);
   M.Tige(C-Est*4.8,C+Est*4.8,.29,.29,Miel);
   const FVector RoueQuai=B+Haut*5.3+Interieur*4;
   M.Roue(RoueQuai,Est,Haut,4.47,Fond,Miel);
   M.Tige(RoueQuai-Interieur*4,RoueQuai+Interieur*.9,.48,.35,Bronze);
   M.Emerger(DebutQuai,B,Stade(1,7-I));
  }
 }
}
