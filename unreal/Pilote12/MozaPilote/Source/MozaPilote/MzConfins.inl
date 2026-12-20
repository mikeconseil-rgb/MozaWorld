// Quatre lieux du registre. La passerelle et son accès sont une seule pièce.
// Les plans sont en mètres. L'entrée se trouve du côté -Y.
 static FVector2D PlanConfins(const FString& Lieu,const FString& Cle,int Rang)
 {
  const bool Froid=Cle==TEXT("Glace");
  if(Lieu==TEXT("DON045")){
   const FVector2D Cour[]={{0,-16},{-14,-5},{8,-10},{13,2},{-15,11},{-9,2},{5,17}};
   FVector2D P=Cour[Rang-1];
   if(Froid){P.X*=-1.; if(Rang==7)P.X=-3.;}
   return P;
  }
  if(Lieu==TEXT("RES345")){
   const FVector2D Halte[]={{0,-17},{13,-7},{-10,-10},{0,1},{16,9},{-13,5},{-2,17}};
   FVector2D P=Halte[Rang-1];
   if(Froid)P.X*=-1.;
   return P;
  }
  if(Lieu==TEXT("RES079")){
   const FVector2D Tribut[]={{0,-17},{-13,-9},{10,-10},{0,4},{16,6},{-15,8},{0,16}};
   FVector2D P=Tribut[Rang-1];
   if(Cle==TEXT("Eau")){P.X*=-1.; if(Rang==5)P.Y-=6.;}
   return P;
  }
  const FVector2D Dune[]={{0,-17},{-14,-7},{9,-10},{12,5},{-16,7},{-9,1},{0,17}};
  FVector2D P=Dune[Rang-1];
  if(Froid){P.X*=-1.;if(Rang==4)P.Y-=5.;}
  return P;
 }
 void BelvedereFrontiere(double Haut,FColor Sol)
 {
  const int N=24;
  for(int J=0;J<N;++J){
   const double H=(J+1.)*Haut/N-.58;
   B(Y*(J*.39-7.)+Z*H,1.58,.209,.146,J%4?Sol:Cuivre);
   if(J%4==0)for(int S:{-1,1}){
    const FVector P=X*S*1.48+Y*(J*.39-7.);
    T(P-Z*1.5,P+Z*(H+1.1),.112,Bois);
   }
  }
  for(int S:{-1,1}){
   T(X*S*1.48-Y*7.+Z*.8,X*S*1.48+Y*2.+Z*(Haut+.59),.091,Os);
   for(int J:{2,6})T(X*S*3.+Y*J-Z*3.,X*S*3.+Y*J+Z*(Haut+2.),.28,Mur);
   Lanterne(X*S*3.+Y*2.+Z*(Haut+1.2));
  }
  for(int J=0;J<12;++J)B(Y*(2.35+J*.38)+Z*(Haut-.58),3.4,.196,.149,J%2?Sol:Bois);
 }
 void Peausserie(FVector C,double L,FColor Fourrure)
 {
  // Silhouette tendue entre quatre ligatures, pattes et queue frangées.
  const double Largeurs[]={.26,.38,.92,.55,.46,.56,.63,.95,.44,.16};
  auto Point=[&](int I,int S){
   return C+(X*S*Largeurs[I]+Z*(1.9-.41*I)-Y*(.29*FMath::Sin(I*.37)))*L;
  };
  for(int I=0;I<9;++I){
   A.Panneau(Point(I,1),Point(I,-1),Point(I+1,-1),Point(I+1,1),Fourrure);
   T(Point(I,1),Point(I+1,1),.034*L,Os);
  }
  for(int S:{-1,1})for(int I:{2,7})T(Point(I,S),C+(X*S*1.15+Z*(I==2?2.2:-2.2))*L,.039,Os);
  A.Amande(C-Z*1.61*L,C-Z*2.55*L,.17*L,.09*L,0,Fourrure);
 }
 void Kobor(int Rang)
 {
  const bool Gel=K==TEXT("Glace");
  const FColor Suie(35,24,35),Pelage(153,75,40),Papier(241,216,156);
  if(Rang==1||Rang==2||Rang==4){
   const int N=Rang==2?3:5;
   if(Rang==1){
    // Au contrôle, deux plateaux chargés de pelleteries. Au trafic, la cuve et ses coulures.
    if(Gel){
     const FVector Q=X*6.+Z*6.;
     T(X*6.-Z,Q+Z,.24,Bois);
     T(Q-X*3.,Q+X*3.,.18,Cuivre);
     for(int I:{-1,1}){
      FVector U=Q+X*I*2.6;
      for(int J:{-1,1})T(U,U+X*J*1.4-Z*3.4,.055,Os);
      A.Tige(U-Z*4.,U-Z*3.4,.78,1.58,Cuivre,12);
      for(int J=0;J<3;++J)T(U-Z*(3.2-J*.48)-X,U-Z*(3.2-J*.48)+X,.26,J%2?Os:Bois);
     }
    }else{
     A.Tige(X*5.-Z,X*5.+Z*2.,1.85,2.38,Bois,12);
     T(X*5.+Z*2.,X*5.+Z*2.22,2.35,Suie);
     for(int I=-2;I<=2;++I)T(X*(5.+I*.62)-Y*2.+Z*2.18,X*(5.+I*.55)-Y*2.+Z*(.1*I),.14,Nuit);
    }
    for(int I:{-1,1}){
     FVector U=X*I*6.3;
     T(U-Z,U+Z*5.8,.19,Bois);
     T(U+Z*5.6,U+X*I*2.65+Z*5.6,.12,Bois);
     Peausserie(U+X*I*1.33+Z*3.18,.82,Gel?Os:Suie);
    }
    return;
   }
   const double BaseH=.46;
   const double L=Rang==4?1.41:1.06;
   const double H=BaseH+4.6*L;
   const double W=N*1.28*L;
   for(int S:{-1,1}){
    T(X*S*W-Z*2.,X*S*W+Z*(H+.9),.24,Bois);
    T(X*S*W-Y*2.1-Z*1.5,X*S*W+Z*(H*.68),.153,Bois);
    Lanterne(X*S*W+Z*(H-.86)-Y*.42);
   }
   for(double V:{BaseH,H})T(-X*W+Z*V,X*W+Z*V,.151,Cuivre);
   for(int J=0;J<N;++J)Peausserie(X*((J-N/2)*2.5*L)+Z*((H+BaseH)*.5),L,Gel?(J%2?Os:Pelage):Suie);
   if(Rang==4){
    Charpente(Z*(H+.34),W+1.,2.47);
    if(!Gel)for(int J=-2;J<=2;++J){
     const FVector C=X*J*3.6-Y*2.;
     A.Tige(C-Z*1.5,C+Z*.6,1.,1.28,Nuit,10);
     A.Amande(C+Z*.51,C+Z*2.24,.61,.57,0,Bord);
    }
   }
  }else if(Rang==5){
   for(int I=0;I<14;++I)for(int S:{-1,1}){
    T(-X*4.6+Y*S*3.+Z*(I*.44-.6),X*4.6+Y*S*3.+Z*(I*.44-.6),.25,Bois);
    T(X*S*4.+Y*3.5+Z*(I*.44-.42),X*S*4.-Y*3.5+Z*(I*.44-.42),.25,Mur);
   }
   Charpente(Z*5.6,5.2,4.);
   B(-Y*3.36+Z*1.85,1.22,.16,2.55,Nuit);
   for(int S:{-1,1})B(X*S*2.76-Y*3.31+Z*2.8,.64,.11,.92,Lampe);
  }else if(Rang==6){
   BelvedereFrontiere(5.6,Bois);
   for(int S:{-1,1})Peausserie(X*S*2.25+Y*2.+Z*2.28,.83,Gel?Pelage:Suie);
  }else{
   // Le Coffre de la Régence, fermé au fer ou ouvert sur son registre.
   if(Gel){
    // La salle des registres se traverse sous les pages du grand livre.
    B(Z*6.28,8.7,4.2,.82,Mur);
    for(int S:{-1,1}){
     B(X*S*5.76+Z*2.2,2.94,4.2,3.3,Mur);
     for(int I=0;I<6;++I)B(X*S*5.76+Z*I-Y*4.26,2.95,.1,.41,I%2?Bois:Mur);
     for(int I=-1;I<=1;++I){
      const FVector P=X*S*2.76+Y*4.21*I;
      T(P-Z*1.3,P+Z*5.5,.27,Bois);
      T(P+Z*3.72,P-X*S*1.61+Z*5.43,.19,Cuivre);
      for(double H:{.45,3.54,5.13})A.Tige(P+Z*H,P+Z*(H+.16),.33,.33,Cuivre,8);
      A.Amande(P-X*S*.39+Z*2.46,P-X*S*.39+Z*3.31,.23,.23,I,Lampe,7);
     }
    }
    for(int I=0;I<11;++I)B(Y*(I*.84-4.2)-Z*.61,2.69,.404,.067,I%3?Bois:Cuivre);
    for(int I=0;I<3;++I)B(Z*(5.61+I*.64)-Y*4.26,8.71,.12,.25,I==1?Cuivre:Bois);
   }else{
    B(Z*3.,8.7,4.2,4.1,Mur);
    for(int I=0;I<8;++I)B(Z*I-Y*4.26,8.71,.1,.41,I%2?Bois:Mur);
   }
   for(int S:{-1,1})B(X*S*6.3-Y*4.45+Z*3.2,.58,.17,4.2,Cuivre);
   if(Gel){
    B(Y*4.+Z*13.,8.71,.67,6.,Toit);
    for(int S:{-1,1}){
     B(X*S*3.91+Y*3.18+Z*13.,3.78,.21,5.37,Papier);
     for(int J=0;J<8;++J)for(int I=0;I<5;++I){
      const FVector C=X*(S*(1.3+1.22*I))+Y*2.86+Z*(9.+J*1.17);
      T(C,C+Z*.66,.09,Nuit);
      if(I==4)T(C,C-X*S*4.91+Z*.68,.08,Bord);
     }
     for(int I=0;I<7;++I)A.Tige(X*S*(1.+I*1.12)+Y*2.5+Z*18.8,X*S*(1.+I*1.12)+Y*2.5+Z*(17.-I%3),.41,.02,Toit,6);
    }
   }else{
    for(int I=0;I<10;++I){
     const double U=(I+.5)*PI/10.;
     A.Dalle(Z*(7.+4.3*FMath::Sin(U))+Y*4.3*FMath::Cos(U),X*8.8,
      (Z*FMath::Cos(U)-Y*FMath::Sin(U))*.71,(Z*FMath::Sin(U)+Y*FMath::Cos(U))*.38,Suie);
    }
    for(int S:{-1,1}){
     T(X*S*8.-Y*4.76+Z,X*(-S*8.)-Y*4.76+Z*8.,.24,Cuivre);
     A.Tige(X*S*7.+Y*2.,X*S*7.+Y*2.+Z*16.,1.54,1.,Nuit,9);
     A.Tige(X*S*7.+Y*2.+Z*15.,X*S*7.+Y*2.+Z*16.,1.16,1.21,Bord,9);
    }
    A.Tige(Z*4.5-Y*4.7,Z*4.5-Y*5.5,3.01,3.,FColor(255,38,24),12);
    B(Z*4.3-Y*5.56,.39,.12,1.18,Nuit);
   }
  }
 }
 void CornesZima(FVector P,double E,FColor C)
 {
  for(int S:{-1,1}){
   const FVector Aile=P+X*S*E;
   A.Tige(P,Aile+Z*.26*E,E*.28,E*.2,Os,8);
   A.Tige(Aile+Z*.26*E,Aile+(X*S*.31+Z*.95)*E,E*.21,.01,C,8);
  }
 }
 void Zima(int Rang)
 {
  const bool Gel=K==TEXT("Glace");
  const FColor Argile(167,73,45),Gres(212,130,70);
  if(Rang==1||Rang==2){
   const double H=Rang==1?2.13:2.4;
   if(Rang==1){
    // Mangeoires et joug. Abri du bouvier ou char de foin du canyon.
    const FVector Q=X*(Gel?7.:-7.);
    if(Gel){
     Charpente(Q+Z*4.,3.55,3.);
     for(int S:{-1,1})for(int J:{-1,1})T(Q+X*S*3.+Y*J*2.5-Z,Q+X*S*3.+Y*J*2.5+Z*4.44,.21,Bois);
     for(int I=0;I<6;++I)B(Q+Y*2.5+Z*(I*.71-.34),3.1,.18,.34,I%2?Mur:Toit);
    }else{
     for(int S:{-1,1}){
      A.Roue(Q+X*S*1.83+Z*.66,Y,Z,1.26,Bois,Cuivre);
      T(Q+X*S*1.44+Y*2.+Z*1.17,Q+X*S*1.44-Y*4.3+Z*.17,.132,Bois);
     }
     B(Q+Z*1.14,1.74,2.,.22,Bois);
     for(int J=-1;J<=1;++J)for(int I=-1;I<=1;++I){
      FVector U=Q+X*I*.93+Y*J*1.2;
      A.Tige(U+Z*1.27,U+Z*(3.53+I*.26),.57,.36,FColor(235,176,70),8);
      T(U+Z*2.26,U+Z*2.45,.53,Bois);
     }
    }
   }
   for(int S:{-1,1}){
    T(X*S*4.-Z*2.,X*S*4.+Z*H,.33,Bois);
    for(int J=0;J<4;++J)T(X*S*4.+Z*H*J*.26,X*S*7.+Z*H*J*.26,.132,Mur);
   }
   for(int S:{-1,1}){
    T(X*S*7.-Z*2.,X*S*7.+Z*H,.25,Bois);
    if(Rang==2)CornesZima(X*S*4.+Z*H,1.12,Gel?Toit:Os);
   }
   if(Rang==2){
    for(int S:{-1,1}){
     T(X*S*4.-Y*4.-Z*2.,X*S*4.-Y*4.+Z*2.3,.26,Bois);
     for(int I=0;I<3;++I)T(X*S*4.+Z*I*.77,X*S*4.-Y*4.+Z*I*.77,.12,Bois);
    }
    B(-Y*4.-Z*.08,4.,.64,.5,Bois);
    B(-Y*4.+Z*.44,3.66,.47,.09,Toit);
   }
  }else if(Rang==4||Rang==5){
   // Les vaches du canyon, tête inclinée, museau et garrot distincts.
   for(int I=-1;I<=1;++I){
    const FVector C=X*I*5.1+Y*(I*I*2.-(Rang==4?6.:0.));
    if(Rang==5&&I!=0){Peausserie(C+Z*2.88,1.23,Gel?Toit:Bois);T(C-Z*1.,C+Z*5.84,.18,Cuivre);continue;}
    const FColor Robe=I==0?FColor(113,60,42):I<0?Os:Mur;
    for(int S:{-1,1})for(int J:{-1,1}){
     const FVector P=C+X*S*.73+Y*J*1.48;
     A.Tige(P-Z*.7,P+Z*2.67,.21,.41,Robe,7);
    }
    A.Amande(C-Y*2.76+Z*2.,C+Y*2.6+Z*2.,1.53,1.56,0,Robe,10);
    A.Amande(C-Y*1.55+Z*2.5,C-Y*3.8+Z*1.3,1.04,.91,0,Robe,9);
    CornesZima(C-Y*2.72+Z*2.58,.95,Gel?Toit:Os);
    T(C-Y*3.39+Z*1.36,C-Y*3.85+Z*1.36,.48,Nuit);
    for(int S:{-1,1})T(C+X*S*.48-Y*3.+Z*2.12,C+X*S*.48-Y*3.32+Z*2.12,.106,Nuit);
    T(C+Y*2.+Z*2.48,C+Y*3.07+Z*.12,.105,Bois);
   }
   for(int S:{-1,1})for(int J=0;J<4;++J){
    const FVector P=X*S*7.+Y*(J*2.-(Rang==4?8.:2.));
    T(P-Z*1.,P+Z*2.4,.17,Bois);
    T(P+Z*1.8,P-Y*2.+Z*1.8,.1,Bois);
   }
  }else if(Rang==6){
   BelvedereFrontiere(6.,Gel?Toit:Argile);
   CornesZima(Y*2.+Z*7.,3.6,Gel?Toit:Os);
  }else{
   if(Gel){
    // Grange encaissée. Les chevrons reprennent le profil des cornes.
    for(int S:{-1,1}){
     for(int J=-2;J<=2;++J){
      FVector U=X*S*10.+Y*J*3.;
      T(U-Z*2.,U+Z*9.,.53,Bois);
      T(U+Z*9.,-X*S*2.+Y*J*3.+Z*17.,.32,Os);
     }
     for(int J=0;J<8;++J)B(X*S*10.+Z*J,.52,6.,.51,J%2?Argile:Gres);
     A.Panneau(X*S*12.-Y*7.+Z*7.43,X*S*12.+Y*7.+Z*7.43,Y*7.+Z*15.43,-Y*7.+Z*15.43,Toit);
     for(int I=1;I<13;++I){
      FVector U=X*S*I-Y*7.+Z*(15.52-I*.67);
      A.Tige(U,U-Z*(1.+I%4),.45,.02,Os,6);
     }
    }
    CornesZima(Z*14.-Y*7.,7.,Toit);
    return;
   }
   for(int J=-4;J<=4;++J){
    const FVector C=X*J*3.69+Y*(3.-.32*J*J);
    const int Nb=7+J%3;
    for(int I=0;I<Nb;++I)A.Tige(C+Z*(I*1.61-3.),C+Z*(I*1.61-1.34),2.67,2.56,I%2?Gres:Argile,7);
    {
     const FVector Q=C-Y*2.73+Z*(Nb*1.61-3.);
     A.Tige(Q,Q-Y*.58,1.22,1.22,Cuivre,16);
     A.Tige(Q-Y*.59,Q-Y*.67,1.11,1.11,Mur,16);
     T(Q-Y*.71,Q-Y*1.23,.52,Lampe);
     A.Amande(C-Y*3.45-Z*.65,C-Y*3.45+Z*3.3,1.,.82,0,Bord);
    }
   }
   CornesZima(Z*9.+Y*2.,6.,Gel?Toit:Cuivre);
  }
 }
 void Teoco(int Rang)
 {
  const bool Noye=K==TEXT("Eau");
  const FColor Basalte(46,45,59),Jade(47,142,126);
  if(Rang==6){BelvedereFrontiere(5.,Noye?Bois:Toit);return;}
  if(Rang==2||Rang==5){
   A.Tige(-Z*1.8,Z,4.5,4.56,Mur,18);
   A.Tige(Z,Z*1.12,3.9,3.9,Noye?Toit:Os,18);
   A.Tige(Z*3.34-X*1.3,Z*3.34+X*1.3,2.24,2.24,Toit,16);
   T(-X*5.+Z*3.34,X*5.+Z*3.34,.28,Bois);
   for(int S:{-1,1}){
    T(X*S*4.5-Z*2.,X*S*4.5+Z*4.,.31,Bois);
    for(int J=0;J<5;J++)A.Amande(X*S*(2.42+.42*J)-Y*2.+Z,X*S*(2.42+.42*J)-Y*2.+Z*2.61,.24,.36,J,Lampe);
   }
   if(Rang==5)for(int J=0;J<6;++J){
    B(Y*3.+Z*(J+1.),5.,1.22,.41,J%2?Basalte:Toit);
    for(int I=-5;I<=5;++I)A.Amande(Y*1.74+Z*(J+1.)+X*I,Y*.39+Z*(J+1.54)+X*I,.24,.31,J,Nuit);
   }
  }else if(Rang==1||Rang==4){
   if(Rang==1){
    for(int S:{-1,1}){
     const FVector P=X*S*5.;
     if(Noye){
      // Les éclusiers amarrent les pirogues au pied de l'escalier.
      T(P-Z*1.3,P+Z*2.,.26,Bois);
      for(int J=0;J<3;++J)T(P+Z*(1.+J*.2),P+Z*(1.17+J*.2),.31,Os);
      T(P+Z*1.22,P+X*S*4.+Y*2.+Z*.1,.07,Os);
     }else{
      for(int J=0;J<5;++J){
       B(P+Z*(1.29*J-.34),1.26-J*.1,1.12,.624,J%2?Jade:Basalte);
       B(P-Y*1.16+Z*(1.29*J-.34),.36,.11,.36,Cuivre);
      }
      A.Amande(P+Z*5.16,P+Z*7.84,.69,.64,0,Lampe);
     }
    }
   }
   const int Nb=Rang==1?3:22;
   const double Large=Rang==1?4.:9.;
   for(int J=0;J<Nb;++J){
    double H=(J+1.)*(Noye?.135:.265)-.62;
    const double D=J*.43-Nb*.22;
    B(Y*D+Z*(H*.5-1.),Large,.23,H*.5+1.,J%2?Mur:Toit);
    for(int S:{-1,1}){
     B(X*S*Large+Y*D+Z*(H+.32),.83,.23,.48,J%3?Jade:Cuivre);
     if(Rang!=1&&J%4==1)A.Tige(X*S*Large+Y*D+Z*H,X*S*Large+Y*D+Z*(H+2.83),.62,.02,Basalte,4);
    }
    if(J%4==2)for(int I=-3;I<=3;++I)B(X*I+Y*D+Z*(H+.025),.28,.13,.045,Os);
   }
   if(Noye){
    const FColor Canal(32,130,162,4);
    if(Rang==1){
     // Les deux bras de l'écluse encadrent une passerelle en pente douce.
     for(int S:{-1,1}){
      B(X*S*3.24-Y*2.-Z*.35,1.46,.81,.34,Canal);
      T(X*S*1.68-Y*4.38-Z*.74,X*S*1.68-Y*.61-Z*.08,.116,Bois);
     }
     for(int I=0;I<12;++I){
      const double H=-.66+.062*I;
      const FVector P=Y*(-4.59+I*.36)+Z*H;
      B(P,1.81,.176,.10,I%3?Bois:Jade);
      if(I%5==0)for(int S:{-1,1}){
       const FVector Appui=P+X*S*1.71;
       T(Appui-Z*.95,Appui+Z*.94,.109,Bois);
       T(Appui+Z*.83,Appui+Z*1.01,.138,Cuivre);
       if(I<10)T(Appui+Z*.76,Appui+Z*1.07+Y*1.8,.048,Os);
      }
     }
    }else B(-Y*2.-Z*.35,Large+.7,Nb*.27,.34,Canal);
    for(int S:{-1,1})for(int I=0;I<9;++I)T(X*S*(2.+I*.54)-Y*4.,X*S*(2.86+I*.54)-Y*4.,.04,Os);
   }
  }else{
   for(int S:{-1,1}){
    for(int J=0;J<11;++J){
     const double U=Noye?(S==1?1.:.47):1.51;
     const FVector Q=X*S*(7.6-FMath::Max(0,J-6)*1.21)+Z*(U*J);
     B(Q,2.62,3.22,U*.53,J%2?Mur:Toit);
     B(Q-Y*3.35,.98,.23,U*.42,J%2?Cuivre:Jade);
     B(Q-Y*3.62,.47,.16,U*.22,Basalte);
    }
    T(X*S*7.6-Z*4.,X*S*7.6+Z,.96,Basalte);
   }
   if(!Noye){
    for(int J=0;J<8;++J)for(int S:{-1,1}){
     double W=7.-J*.81;
     B(X*S*(8.+W)+Z*(J*1.86-1.),W,7.-J*.4,1.,J%2?Jade:Mur);
     B(X*S*(8.+W)+Z*(J*1.86-.08),W+.1,7.3-J*.4,.13,Cuivre);
    }
    B(Z*16.7,10.,3.72,.86,Jade);
    for(int I=-4;I<=4;++I)A.Tige(X*I*2.+Z*17.,X*I*2.+Z*(22.-FMath::Abs(I)),.93,.04,Nuit,4);
    A.Tige(Z*15.6-Y*3.9,Z*15.6-Y*4.6,2.32,2.32,Cuivre,8);
   }else{
    for(int I=-4;I<=4;I++){
     A.Tenture(X*I+Z*11.+Y*1.,X*I-Z*.37-Y*9.,X*1.08,-Y*4.,I%3?FColor(32,177,206):FColor(77,211,221),12);
     for(int J=0;J<7;++J){
      const FVector V=X*(I+.21*FMath::Sin(double(J*I)))+Y*(-8.8-.56*J)+Z*(2.37-.11*J+.34*FMath::Sin(I*J*.67));
      A.Amande(V-X*.72,V+X*.72,.45,.49,0,J%2?Os:Toit);
     }
    }
    B(Y*2.+Z*5.,5.3,1.47,6.1,Jade);
   }
  }
 }
 void Balo(int Rang)
 {
  const bool Gel=K==TEXT("Glace");
  const FColor Verre=Gel?FColor(89,209,227):FColor(230,119,41);
  if(Rang==6){BelvedereFrontiere(5.84,Gel?Toit:Cuivre);return;}
  if(Rang==2||Rang==5){
   // Deux anneaux de soufflage autour du four ou du puits de gel.
   const double R=Rang==2?3.81:4.26;
   if(!Gel){
    for(int I=-1;I<=1;++I){
     const FVector V=X*I*2.12;
     A.Tige(V+Z*7.,V+Z*(15.-I*I*3.),1.31,.83,Mur,10);
     T(V+Z*(14.-I*I*3.),V+Z*(15.-I*I*3.),1.13,Cuivre);
     for(int J=0;J<3;++J)A.Amande(V+Z*(15.-I*I*3.),V+X*(J-1)*.75+Z*(18.-I*I*3.-J*.65),.58,.61,J,J?Lampe:Bord);
    }
   }
   for(int J=0;J<9;++J){
    const double L=R+.8*FMath::Sin(.53*J);
    A.Tige(Z*(J-.96),Z*J,L,L-.18,J==6?Cuivre:J%2?Mur:Toit,14);
   }
   A.Tige(Z*7.9,Z*8.2,R-.8,R-.8,Verre,12);
   B(-Y*(R+.62)+Z*2.,2.01,.51,2.31,Nuit);
   for(int J=0;J<12;++J){
    const double Angle=(J+.5)*PI/12.;
    const FVector U=X*FMath::Cos(Angle)+Z*FMath::Sin(Angle);
    A.Dalle(-Y*(R+1.34)+Z*2.+U*2.12,U*.53,Y*.52,(Z*FMath::Cos(Angle)-X*FMath::Sin(Angle))*.29,J%2?Cuivre:Os);
   }
   A.Amande(-Y*(R+1.16)-Z*.41,-Y*(R+1.16)+Z*3.9,1.61,.51,0,Verre);
   for(int S:{-1,1})for(int I=0;I<3;++I){
    const FVector P=X*S*(R+I*.62)-Y;
    T(P-Z*.6,P+Z*(7.+I*1.1),.22,Os);
    A.Amande(P+Z*(7.+I*1.1),P+Z*(9.5+I*1.1),.67,.67,0,Verre);
   }
   return;
  }
  if(Rang==1){
   // L’atelier laisse un passage libre vers le four. Une canne traverse la gueule du foyer.
   for(int S:{-1,1}){
    const FVector P=X*S*(Gel?6.4:7.6);
    if(Gel){
     for(int J=0;J<12;++J){
      double U=PI*J/12.,V=PI*(J+1)/12.;
      FVector Q=P+X*2.64*FMath::Cos(U)+Z*(4.7*FMath::Sin(U)-.55);
      FVector R=P+X*2.64*FMath::Cos(V)+Z*(4.7*FMath::Sin(V)-.55);
      A.Panneau(Q,R,R+Y*4.,Q+Y*4.,J%2?Verre:Toit);
      T(Q,R,.17,Os);
     }
    }else{
     A.Tige(P-Z,P+Z*2.1,2.43,2.16,Mur,12);
     A.Tige(P+Z*2.1,P+Z*4.7,2.16,1.08,Bois,12);
     T(P+Z*4.7,P+Z*(S==1?7.:5.4),1.,Toit);
     T(P-Y*2.+Z*1.12,P-Y*2.42+Z*1.12,1.11,Nuit);
     T(P-Y*2.44+Z*1.12,P-Y*2.46+Z*1.12,.84,Lampe);
    }
    // Laisser libre la ligne de vue entre les deux verriers.
    FVector U=P+X*S*(Gel?1.06:.48)-Y*3.42;
    B(U-Z*.06,1.24,.74,.84,Bois);
    B(U+Z*.81,1.47,.88,.12,Cuivre);
    for(int J=-1;J<=1;++J){
     FVector V=U+X*J*.77+Z*.92;
     A.Tige(V,V+Z*.76,.29,.34,Verre,10);
     A.Tige(V+Z*.76,V+Z*1.04,.34,.135,Verre,10);
     T(V+Z*1.04,V+Z*1.46,.135,Verre);
     T(V+Z*1.43,V+Z*1.55,.19,Os);
    }
    T(P-Y*2.5+Z*1.12,P-Y*5.+Z*2.11,.072,Cuivre);
    A.Amande(P-Y*2.5+Z*1.12,P-Y*3.6+Z*1.56,.37,.4,0,Gel?Verre:Lampe);
   }
   return;
  }
  const double E=Rang==4?.72:1.04;
  for(int S:{-1,1}){
   for(int I=0;I<3;++I){
    const FVector P=X*S*(3.3*E+I*1.6)+Y*I*1.46;
    const FVector Q=P+Z*(E*(11.-I*2.57))+X*S*I*.52;
    A.Tige(P-Z*2.,Q,.96,.65,Verre,8);
    T(Q,Q+Z*.13,.55,Nuit);
    for(int J=1;J<6;++J){
     const FVector V=FMath::Lerp(P,Q,J/6.);
     T(V,V+Z*.21,.98,J%2?Cuivre:Os);
     if(J%2)A.Tige(V,V+X*S*1.31+Z*(Gel?-1.91:2.26),.36,.055,Verre,6);
    }
   }
  }
    {
   // Fulgurites creuses extraites du sable, fichées à différents angles.
   for(int I=-1;I<=1;++I){
    FVector Pied=X*I*1.53+Y*I*.36;
    FVector Bout=(Pied+X*I*1.24+Z*(I==0?13.:8.)-Y*(I==0?3.9:5.))*E;
    FVector D=(Bout-Pied).GetSafeNormal(),U,V;
    D.FindBestAxisVectors(U,V);
    for(int J=0;J<12;++J){
     const double A0=PI*J/6.,A1=PI*(J+1)/6.;
     const FVector R=U*FMath::Cos(A0)+V*FMath::Sin(A0),S=U*FMath::Cos(A1)+V*FMath::Sin(A1);
     A.Panneau(Pied+R*.69,Pied+S*.69,Bout+S,Bout+R,J%3?Verre:Os);
     A.Panneau(Bout+R,Bout+S,Bout+S*.72,Bout+R*.72,Os);
     A.Panneau(Bout+R*.72,Bout+S*.72,Pied+S*.46,Pied+R*.46,Nuit);
    }
    A.Tige(Bout-D*2.,Bout-D*1.83,.75,.75,Gel?Toit:Lampe,12);
   }
   A.Tige(-Z*1.4,Z*.54,4.,4.6,Toit,12);
   if(Rang==7){
    const FVector Q=Z*16.+Y*1.6;
    if(Gel){
     // Le verre figé forme une voûte au-dessus du bassin.
     for(int J=0;J<16;++J){
      const double U=J*PI/16.;
      const FVector P=Z*9.+X*(12.*FMath::Cos(U))+Z*(14.*FMath::Sin(U));
      const FVector V=Z*9.+X*(12.*FMath::Cos(U+PI/16.))+Z*(14.*FMath::Sin(U+PI/16.));
      T(P,V,.92,Verre);
      A.Panneau(P,P+Y*6.,V+Y*6.,V,Toit);
      A.Tige(P,P-Z*(J%4+1.2),.64,.02,Os,6);
     }
     for(int S:{-1,1})T(X*S*12.-Z,X*S*12.+Z*9.,1.12,Verre);
     return;
    }
    A.Tige(Q-Y*.34,Q+Y*.34,7.,7.,Bord,24);
    A.Roue(Q-Y*.52,X,Z,7.2,Verre,Cuivre);
    for(int I=0;I<24;++I){
     FVector U=X*FMath::Cos(I*PI/12.)+Z*FMath::Sin(I*PI/12.);
     A.Tige(Q+U*7.,Q+U*(I%2?8.4:10.),.65,.03,I%2?Verre:Os,4);
    }
   }
  }
 }
