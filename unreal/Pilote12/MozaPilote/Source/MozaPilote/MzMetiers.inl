 // Repères communs aux deux chantiers des Éclusiers.
 void Ponton(FVector C,int DemiLongueur,double Largeur)
 {
  for(int I=-DemiLongueur;I<=DemiLongueur;++I){
   FVector P=C+Y*(I*.6);
   B(P,Largeur+.06*FMath::Cos(I*4.),.299,.14,I%4?Bois:Mur);
   if(I%5==0)for(int S:{-1,1}){
    const FVector Q=P+X*S*(Largeur-.14);
    T(Q-Z*3.,Q+Z*.86,.18,Bois);
    T(Q+Z*.48,Q+Z*.69,.22,Os);
   }
  }
 }
 void Chaloupe(FVector C,double Taille)
 {
  Coque(C,9.*Taille,3.*Taille);
  // Fermer la quille sous la ligne de flottaison et dessiner le ressac.
  for(int I=-12;I<12;++I){
   auto Bordage=[&](int J,double S){
    const double V=J/12.;
    return C+FVector(9.*Taille*V,.75*Taille*(1.-V*V)*S,2.8*V*V);
   };
   for(int S:{-1,1}){
    A.Panneau(Bordage(I,S),Bordage(I+1,S),Bordage(I+1,0)-Z*.85,Bordage(I,0)-Z*.85,Bois);
    if(I%3)T(C+X*I*.63*Taille+Y*S*(1.04+.48*Taille)+Z*.28,
     C+X*(I+.83)*.63*Taille+Y*S*(1.05+.48*Taille)+Z*.29,.042,Os);
   }
  }
  for(int S:{-1,1}){
   const FVector Q=C+X*S*8.95*Taille;
   T(Q+Z*(2.8*Taille),Q+Z*(5.2*Taille),.18,Cuivre);
   T(Q+Z*(4.9*Taille),C+Z*19.*Taille,.058,Os);
  }
  T(C,C+Z*20.*Taille,.21,Bois);
  // Une voile de misaine rayée et un foc, gonflés par le même vent.
  for(int S:{-1,1})for(int J=0;J<10;++J){
   auto Ourlet=[&](int I,bool BordExterne){
    const double V=I*.1;
    const double L=S>0?8.8*(1.-V):6.7-2.5*V;
    return C+FVector(S*(.22+(BordExterne?L:0.)),-.29-1.6*FMath::Sin(V*PI),5.+V*(S>0?13.7:10.8))*Taille;
   };
   A.Panneau(Ourlet(J,false),Ourlet(J,true),Ourlet(J+1,true),Ourlet(J+1,false),
     S>0?Os:J==1||J==7?Os:FColor(183,57,31));
   if(J==9||J==0)T(Ourlet(J,false),Ourlet(J,true),.082,Bois);
  }
  A.Tenture(C+Z*19.8*Taille,C+(Z*19.+X*4.)*Taille,-Z*.98,Y*1.04,Bord,9);
  Lanterne(C+(Z*3.45-X*6.)*Taille);
 }
 void Havre(int Rang)
 {
  if(Rang==1){
   Ponton(Y*14.-Z*.39,32,2.8);
   for(int I=0;I<3;++I)B(-Y*(5.56+.42*I)-Z*(.48+.15*I),2.46,.22,.15,Bois);
   for(int J=0;J<=12;++J)B(-X*(J*.61+2.85)+Y*10.-Z*.39,.309,1.25,.14,Bois);
   for(int S:{-1,1}){
    T(X*S*3.-Z*2.,X*S*3.+Z*5.2,.22,Bois);
    Lanterne(X*S*3.+Z*5.);
   }
   T(-X*3.+Z*5.,X*3.+Z*5.,.16,Bois);
   for(int J=-4;J<=4;++J)A.Tenture(X*J*.62+Z*5.,X*J*.62+Z*(4.-.26*(J%2)),X*.45,Y*.33,J%2?Os:Bord);
  }else if(Rang==2){
   Logis(false);
   for(int I=0;I<6;++I){
    const FVector Q=X*(4.6-I*1.38)-Y*5.7;
    T(Q-Z*1.3,Q+Z*3.6,.085,Bois);
    for(int J=0;J<3;++J)A.Amande(Q+X*.62*J+Z*.95,Q+X*.62*J+Z*3.,.23,.18,J,J%2?Os:Toit);
   }
  }else if(Rang==4){
   Chaloupe(-Z*.84,.89);
   for(int I=-5;I<=5;++I){
    const FVector P=X*I*.72-Y*3.4;
    T(P+Z*1.8,P+Z*4.8,.041,Os);
    T(P+Z*(2.3+.079*I*I),P+Z*(2.7+.079*I*I),.19,Cuivre);
    if(I<5)T(P+Z*4.75,P+X*.72+Z*4.75,.063,Os);
   }
  }else if(Rang==5){
   // Grue à flèche avec moufle, corde et casier à claire-voie.
   T(-Z*3.,Z*14.,.45,Bois);
   T(Z*6.,X*8.+Z*14.,.32,Bois);
   T(-X*2.+Z*12.,X*8.+Z*14.,.36,Cuivre);
   A.Roue(X*7.7+Z*14.,X,Z,.84,Nuit,Os);
   T(X*8.+Z*14.,X*8.+Z*5.,.077,Os);
   for(int I=0;I<=4;++I)B(X*8.+Z*(3.+I*.42),1.56,1.15,.104,Bois);
   for(int S:{-1,1})T(X*(8.+S*1.36)+Z*3.,X*8.+Z*5.4,.09,Cuivre);
  }else if(Rang==6){
   for(int J=0;J<24;++J)B(-X*J*.43+Z*(J*.27-.32),.22,1.48,.147,J%3?Bois:Toit);
   for(int S:{-1,1}){
    T(Y*S*1.26-Z*.55,-X*10.2+Y*S*1.26+Z*5.86,.18,Bois);
    for(int J=4;J<=20;J+=4)T(-X*J*.43+Y*S*1.26-Z*1.5,-X*J*.43+Y*S*1.26+Z*(J*.27-.34),.13,Mur);
   }
   Ponton(-X*12.+Z*5.96,12,1.99);
   for(int S:{-1,1})for(int I:{-1,0,1})T(-X*12.+X*S*1.79+Y*I*6.-Z*3.,-X*12.+X*S*1.79+Y*I*6.+Z*7.,.25,Bois);
   Charpente(-X*12.+Z*10.5,3.,7.);
   for(int S:{-1,1})for(int I:{-1,1})T(-X*12.+X*S*1.79+Y*I*6.+Z*6.,-X*12.+X*S*1.79+Y*I*6.+Z*11.,.16,Bois);
  }else if(Rang==7){
   Chaloupe(-Z*.84,1.26);
   Coque(-X*3.-Y*7.-Z*.78,5.,1.73);
   for(int S:{-1,1})T(X*S*4.-Y*7.+Z*3.,X*S*7.-Y*10.+Z*.42,.12,Bois);
  }
 }
 void Bain(FVector C,double R,double H,FColor Couleur)
 {
  const FVector Haut=C+Z*H;
  A.Tige(C-Z*1.6,Haut-Z*.23,R*.79,R,Bois,24);
  A.Tige(Haut-Z*.24,Haut,R*.96,R*.96,Couleur,24);
  for(int J=0;J<24;++J){
   const double Angle=J*PI/12.;
   const FVector U=X*FMath::Cos(Angle)+Y*FMath::Sin(Angle);
   const FVector V=X*FMath::Cos(Angle+PI/12.)+Y*FMath::Sin(Angle+PI/12.);
   T(C+U*R*.84-Z*.8,Haut+U*R,.125,J%2?Mur:Bois);
   for(double Ht:{.03,.59})T(Haut+U*R-Z*Ht,Haut+V*R-Z*Ht,.14,Cuivre);
   if(J%3==0)T(Haut+U*R*.73+Z*.026,Haut+V*R*.73+Z*.026,.045,Os);
  }
  T(Haut-X*R*.56,Haut-X*R*.92+Z*2.5,.091,Bois);
 }
 void Teinturerie(int Rang)
 {
  const FColor Prune(104,19,95), Framboise(192,33,88), Lilas(178,85,180);
  if(Rang==1){
   for(int S:{-1,1}){
    T(X*S*4.-Z*2.,X*S*4.+Z*6.,.21,Bois);
    Bain(X*S*5.5,2.,1.14,S<0?Framboise:Prune);
   }
   T(-X*5.+Z*6.,X*5.+Z*6.,.21,Cuivre);
   for(int J=-5;J<=5;J++)A.Tenture(X*(J*.78-.31)+Z*6.,X*(J*.78-.31)+Z*(4.2+.36*(J%2)),X*.63,Y*.63,J%3?Lilas:Framboise);
  }else if(Rang==2){
   Logis(false);
   for(int I=0;I<3;I++){
    const FVector Q=X*(I-1)*4.-Y*6.4;
    Bain(Q,1.85,1.61,I==0?Prune:I==1?Lilas:Framboise);
    A.Tenture(Q+Z*4.+Y*2.4,Q+Z*1.52,X*.91,-Y*.41,Os);
   }
  }else if(Rang==6){
   for(int J=0;J<26;++J)B(X*J*.39+Z*(J*.25-.36),.197,1.26,.128,J%3?Mur:Bois);
   for(int S:{-1,1}){
    T(Y*S*1.13-Z*.55,X*10.+Y*S*1.13+Z*5.84,.15,Bois);
    for(int J=4;J<=24;J+=4)T(X*J*.39+Y*S*1.13-Z*1.7,X*J*.39+Y*S*1.13+Z*(J*.25-.38),.11,Mur);
   }
   for(int J=-14;J<=14;++J)B(X*10.9+Y*J*.72+Z*5.9,1.46,.36,.143,J%3?Bois:Cuivre);
   for(int J=-2;J<=2;++J)for(int S:{-1,1}){
    const FVector Pied=X*(10.9+S*1.3)+Y*J*4.9;
    T(Pied-Z*2.,Pied+Z*7.,.22,Mur);Lanterne(Pied+Z*7.5);
   }
  }else{
   // La même pièce de tissu descend du rouleau dans la cuve et
   // ressort colorée. Des bandes plus claires marquent la capillarité.
   const double H=Rang==7?19.:Rang==5?12.:9.;
   const int N=Rang==7?5:3;
   const double R=Rang==7?2.13:1.81;
   for(int S:{-1,1}){
    const FVector P=X*(S*R*N);
    T(P-Z*3.,P+Z*(H+1.),.28,Bois);
    T(P-Y*4.-Z,P+Z*(H*.69),.18,Bois);
    Hampe(P+Z*H,3.4);
   }
   T(-X*(R*N+.5)+Z*H,X*(R*N+.5)+Z*H,.29,Cuivre);
   for(int I=0;I<N;++I){
    const FVector Q=X*((I-N/2)*2.*R);
    const FColor Couleur=(I+Rang)%3==0?Framboise:(I+Rang)%3==1?Prune:Lilas;
    Bain(Q-Y*2.4,R*.96,2.,Couleur);
    for(int J=0;J<9;++J){
     auto Tissu=[&](int Ligne,int Colonne){
      double V=Ligne/9.;
      return Q+X*((Colonne-4.)*R*.181)+Z*(H-(H-1.88)*V)
       -Y*(2.4*V+(.9+.26*FMath::Cos(Colonne*PI))*FMath::Sin(V*PI));
     };
     for(int C=0;C<8;++C)A.Panneau(Tissu(J,C),Tissu(J,C+1),Tissu(J+1,C+1),Tissu(J+1,C),
       J<2?Os:J==2||C==0||C==7?FColor(236,151,187):Couleur);
    }
    A.Tenture(Q-X*.7-Y*2.4+Z*2.,Q-X*.7-Y*(2.4+R)+Z*2.24,X*1.4,Z*.44,Couleur);
    A.Tenture(Q-X*.7-Y*(2.4+R)+Z*2.24,Q-X*.7-Y*(2.62+R)+Z*.34,X*1.4,-Y*.36,Couleur);
   }
  }
 }

 // La pierre ferme le quai à Cezo. À l'Exarchat elle porte les nasses
 // de Vespérine, seuls repères lumineux de la mangrove nocturne.
 void Penurie(const FString& Lieu,int Rang)
 {
  if(Lieu==TEXT("ANT")){
   const FColor Larve(44,211,182,6),Pourpre(119,30,86,5);
   if(Rang==1){
    for(int S:{-1,1})for(int I=0;I<3;++I){
     const FVector P=X*S*(3.9+I*1.39)+Y*I*1.21;
     T(P-Z*1.6,P+Z*(3.4+I),.25,Bois);
     A.Tige(P+Z*(2.44+I),P+Z*(3.53+I),.67,.51,Pourpre,8);
     A.Amande(P+Z*(2.57+I)-Y*.65,P+Z*(3.3+I)-Y*.65,.18,.24,0,Larve);
    }
    return;
   }
   const double R=Rang==7?7.2:4.58;
   for(int S:{-1,1})for(int J=-1;J<=1;++J){
    const FVector W=X*S*R*.68+Y*J*R*.54;
    T(W*1.42-Z*2.,W+Z*R*1.66,.39,Bois);
    T(W+Z*R*1.66,Z*R*2.43,.31,Cuivre);
    const FVector N=W+Z*(1.5+J*.66);
    T(N,W+Z*R*1.23,.083,Os);
    A.Amande(N-Z*.91,N+Z*1.12,.97,.89,0,Pourpre,9);
    for(int I=-1;I<=1;++I)T(N+X*I*.28-Y*.71,N+X*I*.28-Y*.95,.087,Larve);
   }
   for(int J=0;J<11;++J){
    const double Rayon=R*(.22+.78*FMath::Sin((J+.5)*PI/11.));
    const FVector P=Z*R*(.72+J*.17);
    A.Tige(P,P+Z*R*.18,Rayon,Rayon*.96,J%3?Mur:Pourpre,12);
    for(int I=0;I<12;++I){
     const double U=I*PI/6.;
     const FVector D=X*FMath::Cos(U)+Y*FMath::Sin(U),Q=P+D*Rayon*.98+Z*R*.08;
     A.Tige(Q-D*.21,Q+D*.12,.36,.33,Cuivre,6);
     T(Q+D*.11,Q+D*.16,.23,(I+J)%4?Nuit:Larve);
    }
   }
   return;
  }
  const FColor Corail(222,59,47,5);
  if(Rang==1){
   for(int S:{-1,1})for(int J=0;J<6;++J){
    FVector Q=X*S*(3.47+J*.81)+Y*(J*.8);
    A.Tige(Q-Z*1.7,Q+Z*(4.6-J*.39)-X*S*1.1,1.22,.34,J%2?Toit:Mur,6);
   }
   return;
  }
  // Deux plateaux inégaux. Le corail est rationné par les commis du quai.
  const double E=Rang==4?.57:1.;
  if(Rang==7){
   // Le fléau de la balance traverse la haute guérite du quai.
   for(int I=0;I<10;++I){
    const double R=3.92-I*.163;
    A.Tige(Z*(I*1.63-1.3),Z*(I*1.63+.4),R,R-.15,I%3?Toit:Mur,8);
   }
   T(Z*14.6,Z*15.42,3.71,Cuivre);
   for(int S:{-1,1})for(int J:{-1,1}){
    const FVector Pilier=X*S*1.7+Y*J*1.7;
    T(Pilier+Z*15.,Pilier+Z*21.,.24,Bois);
   }
   A.Tige(Z*16.,Z*20.,1.29,1.29,FColor(252,134,24,6),8);
   A.Tige(Z*20.,Z*21.36,3.89,2.67,Mur,8);
   A.Tige(Z*21.36,Z*27.,2.69,.07,Bord,8);
   Hampe(Z*25.,4.);
  }
  A.Tige(-Z*2.,Z*19.*E,1.9*E,.77*E,Mur,8);
  T((-X*11.+Z*12.)*E,(X*11.+Z*18.)*E,.49*E,Cuivre);
  A.Roue(Z*15.*E-Y*E,X,Z,E*2.,Cuivre,Os);
  for(int S:{-1,1}){
   const FVector Q=(X*S*9.+Z*(15.+S*2.45))*E,P=Q-Z*8.*E;
   for(int J=0;J<3;++J){
    const FVector U=X*FMath::Cos(J*2.094)+Y*FMath::Sin(J*2.094);
    T(Q,P+U*E*3.37,.112*E,Os);
   }
   A.Tige(P-Z*E*1.27,P,1.48*E,3.44*E,Cuivre,18);
   if(S<0)for(int J=-1;J<=1;++J){
    FVector C=P+X*J*1.33*E;
    T(C,C+Z*E*3.,.27*E,Corail);
    for(int I:{-1,1})T(C+Z*E*1.1,C+X*I*.92*E+Z*E*2.3,.19*E,Corail);
   }
  }
 }
