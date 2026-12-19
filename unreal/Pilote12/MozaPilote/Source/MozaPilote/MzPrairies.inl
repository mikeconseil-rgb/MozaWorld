 // Les jardins, le relais et la source. Le même plan sert au sol et aux pièces.
 static FVector2D PlanPrairies(const FString& Lieu,const FString& Cle,int Rang)
 {
  const double S=Cle==TEXT("Vent")||Cle==TEXT("Glace")?1.:-1.;
  const FVector2D Jardins[]={{0,-16},{-14*S,-5},{7*S,-10},{14*S,3},{-16*S,10},{-6*S,1},{5*S,15}};
  const FVector2D Relais[]={{-4*S,-16},{13*S,-7},{-10*S,-10},{-13*S,6},{15*S,6},{4*S,-3},{2*S,16}};
  const FVector2D Source[]={{0,-15},{-12*S,-8},{10*S,-9},{0,0},{0,0},{-8*S,-1},{0,13}};
  return Lieu==TEXT("RES")?Jardins[Rang-1]:Lieu==TEXT("RES212")?Relais[Rang-1]:Source[Rang-1];
 }

 void Prairies(const FString& Lieu,int Rang)
 {
  const bool VentP=K==TEXT("Vent"), GelP=K==TEXT("Glace");
  const double S=VentP||GelP?1.:-1.;
  const FColor Orge(236,179,63),Vert(112,169,43),Rose(194,49,64),Ronce(67,42,57);
  auto Radial=[&](double Angle){return X*FMath::Cos(Angle)+Y*FMath::Sin(Angle);};
  auto Feuillage=[&](FVector P,double R){
   for(int I=0;I<7;++I){
    const FVector U=Radial(I*.885);
    A.Feuille(P,P+U*R+Z*(1.+(I%3)*.53),Z.Cross(U)*R*.25,Z*R*.34,I%2?Vert:Toit);
   }
  };
  // Le départ est à hauteur de marche, le palier est à 5,6 m.
  if(Rang==6){
   const double Sens=Lieu==TEXT("RES212")?-S:S;
   const FColor SolP=GelP?Toit:Bois;
   for(int J=0;J<=24;++J){
    const FVector P=Y*(J*.39)+Z*(J*.24-.61);
    B(P,1.42,.199,.138,J%4?SolP:Mur);
    if(J%4==0)for(double C:{-1.,1.})T(P+X*C*1.38-Z*(J*.24+1.),P+X*C*1.38+Z*1.17,.091,Mur);
   }
   for(double C:{-1.,1.}){
    T(X*C*1.38+Z*.56,X*C*1.38+Y*9.36+Z*6.32,.082,Cuivre);
    T(X*C*1.22-Z*.93,X*C*1.22+Y*9.36+Z*4.9,.2,Mur);
   }
   for(int J=-2;J<=16;++J){
    const FVector P=X*Sens*(J*.59)+Y*10.92+Z*5.15;
    B(P,.303,1.39,.15,SolP);
    if(J%4==0)for(double C:{-1.,1.}){
     const FVector Q=P+Y*C*1.31;
     T(Q-Z*8.,Q+Z*1.31,.14,Mur);
     if(J>0)A.Tenture(Q+Z*1.21,Q-X*Sens*2.36+Z*1.21,Z*.081,-Z*.28,Os);
    }
   }
   if(Lieu==TEXT("RES212"))Charpente(Y*10.92+X*Sens*4.72+Z*8.2,5.6,1.9);
   for(int I:{0,16}){
    const FVector P=X*Sens*(I*.59)+Y*12.23+Z*6.42;
    if(Lieu==TEXT("RES212"))T(P,P+Z*2.,.16,Bois);
    else if(Lieu==TEXT("RES"))Feuillage(P,2.);
    else Lanterne(P+Z*.61);
   }
   return;
  }
  if(Lieu==TEXT("RES")){
   auto Mais=[&](FVector P,double H){
    T(P,P+Z*H,.109,Vert);
    for(int I=0;I<4;++I){
     const FVector U=Radial(I*2.44);
     const FVector Noeud=P+Z*H*(.18+.14*I);
     A.Feuille(Noeud,Noeud+U*H*.4+Z*H*.17,Z.Cross(U)*.56,Z*.85,I%2?Vert:Bord);
    }
    A.Amande(P+Z*H*.63,P+Z*H*1.04,.39,.39,0,VentP?Orge:Ronce);
    if(!VentP)for(int J=0;J<3;++J){
     const FVector Q=P+Z*H*(.73+J*.11)+Radial(J*2.)*.27;
     A.Amande(Q-Z*.41,Q+Z*.52,.43,.4,J,J%2?Rose:Mur);
    }
   };
   auto Ile=[&](FVector C,double R){
    A.Tige(C-Z*4.,C-Z*.53,.16*R,R,Bois,9);
    A.Tige(C-Z*.53,C,R,R*1.03,VentP?Vert:Toit,9);
    for(int I=0;I<12;++I){
     const FVector U=Radial(I*PI/6.);
     const FVector BordIle=C+U*R;
     A.Tenture(BordIle,BordIle-Z*(2.6+I%4)+U*.46,Z.Cross(U)*.39,-U*.84,VentP?Vert:Mur);
     if(I%2)A.Amande(BordIle-U,BordIle-U+Z*2.4,.31,.31,I,Rose);
    }
    for(int I=-1;I<=1;++I)for(int J=-1;J<=1;++J)Mais(C+X*I*R*.44+Y*J*R*.43,4.8+I*.56+J*.31);
    if(!VentP)for(int J=0;J<6;++J){
     const FVector U=Radial(J*PI/3.);
     A.Tige(C+U*R*.84,C+U*R*.65-Z*(C.Z+1.),.54,.13,Ronce,5);
    }
   };
   if(Rang==1){
    for(int C:{-1,1}){
     const FVector P=X*C*3.;
     T(P-Z*2.,P+Z*5.,.21,Bois);
     Feuillage(P+Z*4.7,2.59);
     A.Tenture(P+Z*4.4,P+Y*4.+Z*(VentP?4.:.16),X*.22,-Z*1.26,Bord);
    }
    for(int J=-5;J<8;++J)if(VentP||J!=4)B(Y*J*.59-Z*.44,2.23,.29,.12,J%2?Bois:Mur);
    if(!VentP)for(int C:{-1,1}){
     const FVector P=X*C*3.2;
     for(int I=0;I<14;++I){
      auto Courbe=[&](double D){return P+X*FMath::Cos(D*.47)*C+Y*(D*.69-3.)+Z*(.31+1.13*FMath::Sin(D*.47));};
      T(Courbe(I),Courbe(I+1),.47,Ronce);
      if(I%2)A.Tige(Courbe(I),Courbe(I)-X*C*.93+Z*1.44,.26,.01,Os,5);
     }
    }
   }else if(Rang==2){
    for(int I=-2;I<=2;++I){
     B(X*I*2.,.93,4.,1.,Mur);
     for(int J=-2;J<=2;++J)Mais(X*I*2.+Y*J*1.48+Z*.91,3.2+.44*FMath::Cos(3.*I+J));
    }
   }else if(Rang==4){
    Ile(Z*(VentP?7.:5.),6.5);
    if(VentP)Voile(Z*7.,11.,6.);
    else Ramure(-Z,6.);
   }else if(Rang==5){
    for(int C:{-1,1})T(X*C*3.-Z*2.,X*C*3.+Z*11.,.26,Bois);
    B(Z*11.,3.55,.31,.27,Cuivre);
    for(int C:{-1,0,1}){
     const FVector P=X*C*1.86+Z*(4.+C*1.3);
     T(P,X*C*1.86+Z*11.,.09,VentP?Os:Ronce);
     A.Tige(P-Z*1.5,P,.54,.9,Bois,9);
     A.Tige(P-Z*.16,P,.94,.94,Orge,9);
     Feuillage(P,1.);
    }
   }else if(Rang==7){
    Ile(Z*(VentP?16.:9.),7.);
    if(VentP){
     Ile(-X*8.+Z*11.,3.);
     A.Tenture(-X*8.+Z*11.,Z*16.,Y*1.1,-Z*2.,Bois,15);
     Voile(Z*16.,11.,-7.);
    }else{
     // Les racines se referment sur le champ. Une double mâchoire dentée tranche la canopée.
     A.Tige(Z*8.,Z*18.,2.8,1.68,Ronce,9);
     // Vue en coupe de face. La lèvre du bas avance vers le pont.
     A.Tige(Z*21.+Y*2.,Z*21.-Y*1.1,6.54,6.12,Ronce,18);
     for(int C:{-1,1}){
      for(int J=0;J<14;++J){
       auto Levre=[&](int N){
        const double U=N*PI/14.;
        return Z*21.+X*(8.74*FMath::Cos(U))+Z*C*(6.37*FMath::Sin(U))-Y*(1.7+(C<0?3.6:1.)*FMath::Sin(U));
       };
       FVector P=Levre(J),Q=Levre(J+1),M=(P+Q)*.5;
       A.Panneau(P,Q,Z*21.+Y*2.+(Q-Z*21.)*.36,Z*21.+Y*2.+(P-Z*21.)*.36,Ronce);
       T(P,Q,1.28,Rose);
       T(P+Y*1.63,Q+Y*1.63,1.63,Toit);
       A.Tige(M-Y*.82,M*.81+Z*(21.*.19-C*(J%3?2.4:3.5))-Y*1.84,.91,.023,Os,6);
      }
      const FVector Coude=X*C*10.+Z*7.-Y*3.;
      A.Tige(Z*13.,Coude,1.93,1.46,Ronce,8);
      A.Tige(Coude,Coude+X*C*2.-Z*9.-Y*8.,1.46,.41,Ronce,8);
     }
     for(int J=-3;J<=3;++J){
      const FVector U=X*J*1.58-Y*5.+Z*9.;
      A.Tenture(U,U-Z*9.-Y*3.,X*.31,Y*2.,Ronce,10);
      A.Amande(U-Z*4.,U-Z*1.5,1.,1.,J,Rose);
     }
    }
   }
   return;
  }
  if(Lieu==TEXT("RES212")){
   auto Gerbe=[&](FVector P,double H){
    for(int I=0;I<7;++I){
     FVector U=Radial(I*.89);
     T(P+U*.44,P+Z*H+U*.56,.087,VentP?Orge:Vert);
     A.Amande(P+Z*H+U*.56,P+Z*(H+.86)+U*.78,.17,.16,I,VentP?Lampe:Bord);
    }
    T(P+Z*H*.46,P+Z*H*.55,.69,Rose);
   };
   if(Rang==1){
    T(-Z*2.,Z*6.,.29,Bois);
    A.Roue(Z*4.53-Y*.32,X,Z,1.02,Cuivre,Os);
    T(Z*3.12-Y*.33,Z*3.57-Y*.33,.14,Cuivre);
    for(int I=-2;I<=2;++I)T(X*I*.29+Z*3.-Y*.36,X*I*.29+Z*2.41-Y*.36,.068,Orge);
    for(int C:{-1,1}){
     A.Roue(Y*C*1.4+Z*.57,X,Z,1.17,Cuivre,Cuivre);
     T(X*1.77+Y*C*1.23+Z*.69,X*4.67+Y*C*1.23-Z*.54,.09,Bois);
    }
    B(Z*.76,1.89,1.29,.22,Bois);
    for(int J:{-1,1})Gerbe(X*J+Z*.91,1.3);
    if(VentP)Hampe(Z*5.,3.);else Feuillage(-Z*.81,3.);
   }else if(Rang==2){
    for(int I=-2;I<=2;++I){
     B(X*I*2.-Z*.72,.84,4.5,.33,Bois);
     for(int J=-2;J<=2;++J){
      const FVector P=X*I*2.+Y*J*1.72-Z*.43;
      if(VentP)Gerbe(P,1.82+.29*FMath::Sin(J*1.2+I));
      else Feuillage(P,2.14);
     }
    }
   }else if(Rang==4){
    if(VentP){
     A.Tige(-Z*3.,Z*15.,5.3,2.64,Os,12);
     A.Tige(Z*15.,Z*19.,4.5,.13,Mur,12);
     B(-Y*4.31+Z,1.,.27,1.82,Bois);
     const FVector Moyeu=Z*11.-Y*5.;
     T(Z*11.,Moyeu,.67,Cuivre);
     for(int I=0;I<4;++I){
      const double Angle=I*PI*.5+.61;
      const FVector U=X*FMath::Cos(Angle)+Z*FMath::Sin(Angle),V=Y.Cross(U);
      T(Moyeu,Moyeu+U*9.,.19,Bois);
      for(int J=2;J<9;++J){
       const FVector Q=Moyeu+U*J;
       A.Panneau(Q,Q+U,Q+U+V*2.,Q+V*2.,J==7?Rose:Os);
       T(Q,Q+V*2.,.075,Bois);
      }
     }
    }else{
     for(int I:{-1,1})for(int J:{-1,1})T(X*I*5.+Y*J*3.-Z*2.,X*I*5.+Y*J*3.+Z*6.,.43,Bois);
     Charpente(Z*5.8,6.5,4.4);
     B(Z*3.+Y*3.,4.92,.28,3.6,Mur);
     Ramure(-Z,12.);
     for(int J=-4;J<=4;++J)A.Tige(X*J*1.39-Y*5.-Z,X*J*.31+Z*7.4,.17,.84,Ronce);
    }
   }else if(Rang==5){
    for(int J=-2;J<=2;++J)for(int I=-1;I<=1;++I)Gerbe(X*J*1.55+Y*I*2.-Z*.61,4.1-.63*FMath::Abs(J));
    if(!VentP)Ramure(-Z,7.);
   }else if(Rang==7){
    if(VentP)for(int I=-1;I<=1;++I){
     const double R=I==0?5.6:3.34;
     const FVector C=X*I*9.6+Z*(I==0?20.:11.+I);
     A.Tige(C-Z*R*1.53,C-Z*R*.27,R*.23,R,Mur,14);
     A.Tige(C-Z*R*.27,C+Z*R*.53,R,R*.94,Orge,14);
     A.Tige(C+Z*R*.53,C+Z*R*1.13,R*.94,R*.26,Mur,14);
     for(int J=0;J<12;++J){
      FVector U=Radial(J*PI/6.);
      T(C+U*R*.21-Z*R*1.53,C+U*R*1.02-Z*R*.27,.088,Os);
      T(C+U*R*1.02-Z*R*.27,C+U*R*.96+Z*R*.53,.088,Os);
     }
     const FVector Panier=C-Z*(R*1.53+2.);
     T(Panier,C-Z*R*1.5,.15,Cuivre);
     B(Panier,1.,1.,.61,Bois);
     T(Panier,X*I*8.-Z,.071,Os);
    }else{
     // Les sacs du tribut pendent aux branches, avec leur sceau en laiton.
     Ramure(-Z,24.);
     for(int J=0;J<11;++J){
      const FVector U=Radial(J*2.4),Coude=U*6.+Z*(12.+J*.7),Cime=Coude+U*5.+Z*4.;
      A.Tige(Z*9.,Coude,1.67,.92,Bois,8);
      A.Tige(Coude,Cime,.95,.41,Mur,8);
      A.Amande(Cime-Z*3.,Cime+Z*4.,5.,4.4,J,J%3?Toit:Vert,9);
      const FVector Sac=Cime-Z*(7.+J%3);
      T(Cime,Sac,.093,Cuivre);
      // Le tribut de Gramir est une gerbe liée, pas un fruit du verger.
       for(int I=-3;I<=3;++I){
        FVector Pied=Sac+X*I*.24;
        T(Pied-Z*2.,Sac+X*I*.35+Z*1.64,.119,Orge);
        A.Amande(Sac+X*I*.35+Z*1.4,Sac+X*I*.49+Z*(2.6+.31*(I%2)),.28,.26,I,Os);
       }
       T(Sac-Z*.46,Sac-Z*.19,.96,Cuivre);
      T(Sac+Z,Sac+Z*1.39,.68,Rose);
      T(Sac-Y*.68,Sac-Y*1.05,.66,Cuivre);
     }
     for(int I=-4;I<=4;++I){
      const FVector P=X*I*1.86-Y*3.;
      T(P+Z*4.,X*I*1.12+Z*18.,.124,Ronce);
      Gerbe(P+Z*4.,3.63);
      T(P-Z,P+Z*4.,.16,Bois);
     }
    }
   }
   return;
  }
  // Les portes opposées de Maulu entourent une seule source.
  auto Masque=[&](FVector P,double R){
   const FColor Fourrure=GelP?Toit:Cuivre;
   A.Amande(P-Z*R,P+Z*R,R,R*.81,0,Fourrure,12);
   A.Amande(P-Z*R*.89-Y*R*.84,P-Y*R*.84,R*.58,R*.47,0,Fourrure,10);
   A.Amande(P-Z*R*.72-Y*R*1.24,P-Z*R*.34-Y*R*1.24,R*.32,R*.17,0,Nuit);
   for(int C:{-1,1}){
    const FVector Oreille=P+X*C*R*.63+Z*R*.39;
    const FVector OeilP=P+X*C*R*.44-Y*R*.69+Z*R*.16;
    A.Amande(OeilP-X*C*R*.24,OeilP+X*C*R*.24+Z*R*.13,.19*R,.17*R,0,Nuit);
    T(OeilP-Y*R*.15,OeilP-Y*R*.15+Z*R*.12,.095*R,Lampe);
    if(GelP){
     const FVector Coude=Oreille+X*C*R*1.09+Z*R*.17;
     A.Tige(Oreille,Coude,R*.34,R*.19,Os,9);
     A.Tige(Coude,Coude+X*C*R*.26+Z*R*1.01,R*.19,.01,Os,9);
    }else{
     const FVector Pointe=Oreille+X*C*R*.48+Z*R*1.62;
     A.Tige(Oreille,Pointe,R*.51,.026,Cuivre,4);
     A.Tige(Oreille-Y*R*.27,Pointe-Y*R*.084,R*.23,.023,Ronce,4);
     Feuillage(P+X*C*R*.53+Z*R*.88,R*.93);
    }
   }
  };
  if(Rang==1){
   for(int C:{-1,1}){
    const FVector P=X*C*6.;
    if(GelP){
     A.Tige(P-Z*2.,P+Z*4.,1.62,1.,Mur,7);
     A.Tige(P+Z*4.,P+X*C*1.94+Z*8.,1.08,.02,Os,8);
     Masque(P+Z*3.67-Y,1.6);
    }else{
     T(P-Z,P+Z*3.,.54,Bois);
     Feuillage(P+Z*3.,3.6);
     Feuillage(P-Z*.3,3.);
     Lanterne(P+Z*1.8-Y*.63);
    }
    for(int J=-5;J<=6;++J){
     const FVector D=X*C*2.3+Y*J*1.01;
     B(D-Z*.65,.46,.43,.27,J%3?Mur:Cuivre);
     if(J%4==0)T(D-Z*.5,D+Z*.14,.29,GelP?Toit:Orge);
    }
   }
  }else if(Rang==2){
   for(int I=-1;I<=1;++I){
    FVector P=X*I*3.5;
    A.Tige(P-Z*2.,P+Z*.81,1.06,1.71,Mur,9);
    T(P+Z*.81,P+Z*.89,1.46,FColor(48,168,194));
    if(!GelP)Feuillage(P+Y*1.34+Z*.74,2.);
    else A.Amande(P+Y*1.03,P+Y*1.03+Z*(4.+I),.78,.81,I,Toit);
   }
  }else if(Rang==4){
   A.Tige(-Z*2.,Z*.28,7.2,7.2,FColor(39,148,184),28);
   for(int J=0;J<24;++J){
    const FVector U=Radial(PI*J/12.);
    T(U*7.-Z*2.,U*7.+Z*(.56+.22*(J%2)),1.,J%2?Mur:Toit);
    if(GelP)A.Tige(U*(J%6)+Z*.28,U*(J%6)+Z*.42,1.,1.,Toit,6);
    else if(J%4==0)Feuillage(U*6.,2.23);
   }
   T(-Z,Z*5.,.85,Mur);
   Masque(Z*6.21,2.68);
   for(int I=-2;I<=2;++I)A.Tenture(Z*4.82-Y*4.+X*I*.28,-Y*5.+X*I*.43,X*.31,-Y*.47,FColor(98,212,232));
  }else if(Rang==5){
   for(int J=0;J<42;++J){
    const FVector U=Radial(PI*J/21.);
    if(U.Y<-.43||FMath::Abs(U.X)<.29)continue;
    const FVector Q=U*16.;
    if(GelP){
     T(Q-Z*2.,Q+Z*.97,1.32,Mur);
     A.Tige(Q+Z*.8,Q+U*2.+Z*(3.+J%4+U.Y*3.),1.21,.013,Toit,6);
    }else if(J%2==1){
     const FVector V=Radial(PI*(J+2)/21.)*16.;
     T(Q-Z*2.,Q+Z*3.,.33,Bois);
     if(V.Y>-7.&&FMath::Abs(V.X)>4.6)A.Tenture(Q+Z*3.,V+Z*3.,Z*.42,-Z*1.3,Rose);
     Feuillage(Q+Z*3.,3.);
     Feuillage(Q-Z*.52,3.5);
    }
   }
  }else if(Rang==7){
   for(int C:{-1,1}){
    T(X*C*4.1-Z*2.,X*C*4.1+Z*14.,1.2,Mur);
    T(X*C*4.+Z*9.,Z*13.,.81,Toit);
    if(!GelP){
     Ramure(X*C*8.-Z,15.);
     for(int J=0;J<6;++J){
      A.Feuille(Z*12.,Z*12.+(X*C*FMath::Cos(J*.27)+Z*FMath::Sin(J*.27))*18.,Z.Cross(X)*2.,Z*3.,J%2?Vert:Toit);
     }
    }
    else for(int J=0;J<4;++J)A.Tige(X*C*(6.+J*1.7)-Z,X*C*(6.+J*1.7)+Z*(14.-2.*J),1.4,.03,Toit,6);
   }
   B(Z*13.,6.13,1.51,1.1,Toit);
   Masque(Z*17.47,5.04);
  }
 }
