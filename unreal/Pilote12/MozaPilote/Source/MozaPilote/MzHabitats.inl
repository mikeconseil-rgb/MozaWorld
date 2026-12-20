 // Le bourg grandit depuis les deux extrémités de la rue. Toutes ses
 // maisons partagent le maillage du rang, y compris les vitres et les tuiles.
 void Habitats(const FString& Lieu,int Rang,FVector2D Position)
 {
  if(Rang==3||Rang<1||Rang>7)return;
  Parvis(Lieu,Rang,Position);
  const bool Gel=K==TEXT("Glace"),Fer=K==TEXT("Feu"),Mer=K==TEXT("Eau");
  const bool Vent=K==TEXT("Vent"),Racine=K==TEXT("Sève"),Pierre=K==TEXT("Pierre");
  const bool Clocher=Lieu==TEXT("CIT"),Edit=Lieu==TEXT("DON"),Foire=Lieu==TEXT("MAR");
  const bool Teinture=Lieu==TEXT("ANT"),Jardin=Lieu==TEXT("RES"),Recif=Lieu==TEXT("RES122");
  const bool Cuir=Lieu==TEXT("DON045"),Boeuf=Lieu==TEXT("RES345"),Champ=Lieu==TEXT("RES212");
  const bool Source=Lieu==TEXT("ANT120"),Ruine=Lieu==TEXT("RES079"),Verre=Lieu==TEXT("RES227");
  const FColor Chaume(188,121,55),Ardoise(47,64,89),Terre(148,60,38),Lichen(68,108,67);
  FColor Tuile=Gel?Ardoise:Fer?Terre:Racine?Lichen:Vent?Chaume:Toit;
  FColor Enduit=Gel?FColor(173,194,197):Fer?FColor(185,121,82):
   Mer?FColor(114,163,152):Pierre?FColor(169,140,106):Racine?FColor(154,121,82):FColor(205,153,97);
  FColor Lueur=Fer?FColor(255,150,59):Gel?FColor(255,231,147):Lampe;
  Tuile.A=7; Enduit.A=2; Lueur.A=6;
  const int Sens=Gel||Vent||Mer?1:-1;
  // Dans chaque ligne, les deux premières parcelles sont visibles dès les
  // deux premiers rangs. Les suivantes arrivent par paires après le gardien.
  static const FVector2D Lots[12][10]={
   {{-19.,-16.},{20.,-15.},{-24.,-8.},{-24.,1.},{24.,-7.},{24.,2.},{-23.,10.},{-14.,19.},{-6.,25.},{18.,17.}}, // Saint-David, rue et faubourg
   {{-20.,-14.},{-23.,-6.},{-24.,2.},{-23.,10.},{-16.,18.},{-9.,25.},{21.,-11.},{24.,-2.},{22.,7.},{19.,16.}}, // Puits, deux files décalées
   {{-22.,-11.},{22.,-11.},{-25.,-2.},{25.,-2.},{-22.,7.},{22.,7.},{-20.,15.},{20.,15.},{-7.5,26.5},{7.5,26.5}}, // Foire, tribunes sur deux côtés
   {{20.,-16.},{-22.,12.},{24.,-7.},{25.,2.},{-25.,3.},{-24.,-6.},{-19.,-14.},{21.,11.},{14.,20.},{6.,25.}}, // Exarchat, rang des teinturiers
   {{-21.,-12.},{-25.,1.},{-18.,-5.},{-23.,10.},{-17.,20.},{-8.,24.},{20.,-12.},{23.,-3.},{24.,7.},{17.,18.}}, // Chinampas, deux rives
   {{-20.,-14.},{-25.,1.},{-21.,-6.},{-22.,9.},{-15.,16.},{-7.,23.},{1.,25.},{21.,15.},{25.,7.},{25.,-1.}}, // Cezo, quai et digue
   {{-14.,-21.},{18.,18.},{-22.,-13.},{24.,11.},{-25.,-4.},{24.,2.},{-24.,5.},{24.,-7.},{-23.,14.},{-15.,21.}}, // Kobor, diagonale des séchoirs
   {{-20.,-16.},{21.,-15.},{-21.,-8.},{22.,-7.},{-23.,0.},{23.,1.},{-24.,8.},{23.,10.},{-17.,16.},{-8.,22.}}, // Zima, passage entre les corniches
   {{-18.,-18.},{22.,11.},{-24.,-11.},{25.,2.},{-24.,-2.},{-24.,7.},{17.,19.},{-19.,15.},{-12.,22.},{-3.,26.}}, // Gramir, hameau en croissant
   {{-21.,-12.},{20.,15.},{-23.,-3.},{24.,7.},{-16.,3.},{17.,1.},{-21.,11.},{23.,-8.},{-13.,17.},{12.,-14.}}, // Maulu, cours en quinconce
   {{-21.,-16.},{21.,-16.},{-24.,-7.},{-24.,2.},{24.,-7.},{24.,2.},{-22.,11.},{22.,11.},{-16.,20.},{16.,20.}}, // Teoco, deux terrasses
   {{21.,-14.},{-23.,-9.},{25.,-6.},{-25.,0.},{25.,3.},{-22.,9.},{22.,12.},{15.,20.},{7.,25.},{-14.,19.}}, // Balo, ateliers sous le vent
  };
  const int SiteLogis=Clocher?0:Edit?1:Foire?2:Teinture?3:Jardin?4:Recif?5:Cuir?6:Boeuf?7:Champ?8:Source?9:Ruine?10:11;
  for(int IndexLogis=0;IndexLogis<(Rang<=2?1:2);++IndexLogis){
   const int Numero=Rang<=2?Rang-1:(Rang-3)*2+IndexLogis;
   const double Phase=SiteLogis*1.61+Numero*2.37+Sens*1.17;
   FVector2D Lot=Lots[SiteLogis][Numero];
   // Les pôles inversent l'implantation. Garder le quai maritime
   // de Cezo et la rive cultivée à leur emplacement historique.
   if(Edit?Gel:Sens<0)Lot.X*=-1.;
   if(Source&&Racine){
    // Un logis de chaque côté du sentier qui descend au bassin.
    if(Numero==9)Lot=FVector2D(-11.8,-21.);
    if(Numero==0)Lot=FVector2D(13.,-20.);
   }
   const int Cote=Lot.X>0.?1:-1;
   const bool Haut=!(Edit||Recif||Jardin||Champ||Source)&&
    ((Lot.Y>0.&&((Numero+SiteLogis+Sens+2)%3==0||Numero==8))||(Rang==2&&Foire));
   const FColor OmbreTuile(Tuile.R*.73,Tuile.G*.79,Tuile.B*.9,7);
   // La porte regarde la place ou le chemin de halage, jamais la falaise.
   const double Angle=Cote*(Lot.Y<-9.?1.31:Lot.Y>13.?.48:1.04)+.18*FMath::Sin(Phase);
   const FVector U=X*FMath::Cos(Angle)-Y*FMath::Sin(Angle);
   const FVector V=X*FMath::Sin(Angle)+Y*FMath::Cos(Angle);
   const double Pilotis=Mer||Jardin?.86:0.;
   const FVector O=FVector(Lot-Position,-.55+Pilotis);
   if(Edit)Lueur=Fer?FColor(235,129,43,6):FColor(186,105,54,4);
   // Les traverses s'arrêtent à la voie du quartier. Chaque tronçon
   // suit sa tangente et les planches changent de sens aux virages.
   const FVector Debut=O+Z*(-Pilotis-.047)-V*(Pilotis>0.?4.03:2.67);
   const FVector2D PiedRue=FVector2D(Debut)+Position;
   const double Ligne=Champ?-.32*PiedRue.Y:Teinture?.24*PiedRue.Y:0.;
   const FVector2D Rue=FVector2D(Ligne+Cote*(Recif?9.:Boeuf?8.:5.),FMath::Clamp(PiedRue.Y,-17.6,17.8));
   const FVector Fin=FVector(Rue-Position,Debut.Z);
   const FVector Direction=(Fin-Debut).GetSafeNormal();
   const FVector Devers=Z.Cross(Direction);
   const int N=FMath::Clamp(FMath::CeilToInt((Fin-Debut).Size()/1.05),1,22);
   auto Chemin=[&](double U0){
    return FMath::Lerp(Debut,Fin,U0)+Devers*((Champ||Source?1.84:Ruine||Boeuf?0.:.87)
     *FMath::Sin(U0*PI)*FMath::Sin(Phase));
   };
   for(int J=0;J<N;++J){
    const FVector P=Chemin(double(J)/N),Q=Chemin(double(J+1)/N);
    const FVector Milieu=(P+Q)*.5,Tangente=(Q-P).GetSafeNormal(),CoteRue=Z.Cross(Tangente);
    const double Pas=(Q-P).Size()*.496;
    if(Pilotis>0.||Cuir){
     for(int I:{-1,1}){
      A.Dalle(Milieu+Tangente*I*(Pas*.5)-Z*.12,Tangente*Pas*.486,CoteRue*(1.04+.075*FMath::Sin(J*3.1+I)),Z*.12,
       I>0?FColor(145,84,51,1):FColor(105,63,47,1));
      if(J%4==0)T(Milieu+CoteRue*I*.97-Z*1.8,Milieu+CoteRue*I*.97+Z*.35,.082,Bois);
     }
    }else{
     for(int R=-1;R<=1;++R){
      const double Variation=FMath::Sin(J*3.1+R*2.83+Rang*.39);
      FColor Solive=Racine?FColor(128,103,65,1):Gel?FColor(87,114,142,2):FColor(130,97,84,2);
      if((J+R+Rang)%4==0)Solive=Vent?FColor(152,88,49,1):FColor(163,137,109,2);
      A.Dalle(Milieu+CoteRue*R*.67-Z*(.19+.016*Variation),Tangente*Pas,CoteRue*.325,Z*.19,Solive);
     }
    }
   }
   const double L=2.52+.29*FMath::Cos(Phase)+(Champ||Mer?.19:0.),D=1.96+.27*FMath::Sin(Phase);
   const double H=(Haut?5.94:3.24)+.47*FMath::Cos(Phase)+(Clocher?.62:0.)+(Cote==Sens?.28:0.);
   auto BlocLocal=[&](FVector P,double W,double Prof,double Hauteur,FColor Teinte){
    A.Dalle(P,U*W,V*Prof,Z*Hauteur,Teinte);
   };
   auto Vitre=[&](FVector P,FVector Largeur,FVector Fond){
    A.Dalle(P,Largeur*.52,Fond*.11,Z*.73,Nuit);
    A.Dalle(P-Fond*.122,Largeur*.41,Fond*.025,Z*.61,Lueur);
    A.Dalle(P-Fond*.16,Largeur*.043,Fond*.046,Z*.65,Bois);
    A.Dalle(P-Fond*.16+Z*.17,Largeur*.43,Fond*.046,Z*.043,Bois);
    A.Dalle(P-Z*.76,Largeur*.61,Fond*.24,Z*.081,Cuivre);
   };
   if(Pilotis>0.){
    for(int I=-6;I<=6;++I)BlocLocal(O+V*I*.46-Z*.14,L+.61,.222,.149,I%3?Bois:Cuir?Mur:Toit);
    for(int S:{-1,1})T(O+U*S*(L+.38)-V*3.-Z*3.7,O+U*S*(L+.38)-V*3.+Z*.77,.163,Bois);
    for(int I:{-1,1})for(int J:{-1,1}){
     FVector Pied=O+U*I*(L-.16)+V*J*(D-.12);
     T(Pied-Z*4.,Pied,.21,Bois);
    }
   }else BlocLocal(O-Z*1.83,L+.09,D+.13,1.86,Ardoise);
   BlocLocal(O+Z*(H*.5),L,D,H*.5,Cuir?Bois:Enduit);
   BlocLocal(O+Z*.08,L+.21,D+.29,.14,Mur);
   const FVector Avant=O-V*D;
   BlocLocal(Avant+Z*1.29,.77,.14,1.34,Nuit);
   BlocLocal(Avant-V*.146+Z*1.2,.61,.046,1.18,Bois);
   BlocLocal(Avant-V*.21+Z*1.67,.32,.03,.27,Lueur);
   BlocLocal(Avant-V*.21+Z*1.12-U*.43,.071,.063,.071,Cuivre);
   for(int I=0;I<(Pilotis>0.?6:2);++I)
    BlocLocal(Avant-V*(.35+I*.32)-Z*(I*.19+.49),1.06,.18,.55,Toit);
   for(int S:{-1,1}){
    BlocLocal(Avant+U*S*(L-.1)+Z*H*.5,.14,.18,H*.5,Mur);
    Vitre(Avant+U*S*1.59+Z*1.71,U,V);
    Vitre(O+U*S*L+Z*1.71,V,-U*S);
    if(Haut)Vitre(Avant+U*S*1.09+Z*4.31,U,V);
   }
   // Côté rue, une baie à petits bois et deux consoles sous la corniche.
   // Les façades visibles depuis les sentes restent habitées au crépuscule.
   for(int S:{-1,1}){
    const FVector Arriere=O+V*D+U*S*1.14;
    Vitre(Arriere+Z*1.66,U,-V);
    if(Haut)Vitre(Arriere+Z*4.34,U,-V);
    BlocLocal(Arriere+U*S*(L-1.23)+Z*H*.5,.14,.18,H*.5,Bois);
    T(Arriere+V*.09+Z*(H-.84),Arriere+V*.52+Z*H,.104,Bois);
    const FVector Flanc=O+U*S*L;
    for(int J:{-1,1})BlocLocal(Flanc+V*J*(D-.34)+Z*(H*.5),.135,.111,H*.5,Bois);
    if(Haut)Vitre(Flanc+Z*4.42,V,-U*S);
    if(Clocher||Cuir||Verre){
     T(Flanc-V*1.32+Z*(H-.15),Flanc-U*S*.01-V*.66+Z*(H-1.12),.115,Cuivre);
    }
   }
   if(Haut&&Cote==Sens){
    BlocLocal(Avant-V*.72+Z*3.04,2.55,.91,.12,Bois);
    for(int J=-6;J<=6;++J){
     FVector Main=Avant-V*1.55+U*J*.38;
     T(Main+Z*3.,Main+Z*3.91,.051,Bois);
    }
    BlocLocal(Avant-V*1.55+Z*3.91,2.48,.074,.071,Cuivre);
   }
   if(Haut)BlocLocal(O+Z*2.94,L+.16,D+.18,.14,Bois);
   const FVector Sommet=O+Z*H;
   BlocLocal(Sommet,L+.31,D+.32,.18,Nuit);
   if(Foire&&!Gel&&Numero%3!=1){
    // Deux couronnes de toile tendue. Les festons suivent le bord du toit.
    const FVector Pointe=Sommet+Z*(3.6+.32*FMath::Cos(Phase));
    for(int J=0;J<16;++J){
     auto Bordure=[&](int I){return Sommet+U*((L+.73)*FMath::Cos(I*PI/8.))+V*((D+.81)*FMath::Sin(I*PI/8.));};
     const FVector P=Bordure(J),Q=Bordure(J+1),A0=FMath::Lerp(P,Pointe,.47)-Z*.42,A1=FMath::Lerp(Q,Pointe,.47)-Z*.42;
     const FColor Ruban=J%2?FColor(192,42,37,5):FColor(247,190,102,5);
     A.Panneau(P,Q,A1,A0,Ruban); A.Face(A0,A1,Pointe,Ruban);
     A.Face(P,Q,(P+Q)*.5-Z*.52,Ruban);
     if(!(J%2))T(P,A0,.045,Cuivre);
    }
    T(Pointe,Pointe+Z*1.2,.069,Cuivre);
    A.Tenture(Pointe+Z*1.2,Pointe+Z*.88+U*1.91,-Z*.45,V*.49,Bord,5);
   }else if(Boeuf||(Source&&!Racine&&Numero%2==0)){
    // Charpente cintrée de Zima, voûtes blanches à Maulu.
    auto Arche=[&](int I){
     return Sommet+U*((L+.46)*FMath::Cos(I*PI/10.))+Z*((Source?2.72:1.91)*FMath::Sin(I*PI/10.));
    };
    for(int J=0;J<10;++J){
     const FVector P=Arche(J),Q=Arche(J+1);
     const FColor Couverture=Source?(J%3?FColor(213,175,129,2):Mur):J%2?OmbreTuile:Tuile;
     A.Panneau(P-V*(D+.47),Q-V*(D+.47),Q+V*(D+.47),P+V*(D+.47),Couverture);
     for(int S:{-1,1}){
      const FVector Pignon=V*D*S;
      A.Face(P+Pignon,Q+Pignon,Sommet+Pignon,Enduit);
      T(P+Pignon,Q+Pignon,.116,Source?Cuivre:Os);
     }
    }
    if(Boeuf)for(int S:{-1,1}){
     const FVector PiedCorne=Arche(5)+V*S*(D+.38);
     A.Tige(PiedCorne,PiedCorne+V*S*.44+Z*1.47,.287,.021,Os,9);
    }
    else A.Tige(Arche(5),Arche(5)+Z*1.1,.41,.23,Cuivre,10);
   }else if(Champ){
    // Grenier ventilé surmonté d'un évent et de sa coiffe de chaume.
    A.Tige(Sommet,Sommet+Z*1.48,L+.74,L*.45,Tuile,12);
    A.Tige(Sommet+Z*1.49,Sommet+Z*2.35,L*.42,L*.42,Nuit,12);
    for(int J=0;J<12;++J){
     FVector P=Sommet+(U*FMath::Cos(J*PI/6.)+V*FMath::Sin(J*PI/6.))*L*.43;
     T(P+Z*1.41,P+Z*2.45,.086,Bois);
    }
    A.Tige(Sommet+Z*2.35,Sommet+Z*3.68,L*.73,.18,Tuile,12);
    T(Sommet+Z*3.45,Sommet+Z*4.3,.065,Cuivre);
    A.Tenture(Sommet+Z*4.3,Sommet+Z*4.5+U*2.19,-Z*.39,V*.52,Bord,5);
   }else if(Pierre||Ruine){
    // Maisons à terrasse, acrotères en maçonnerie et lanterneau à degrés.
    for(int S:{-1,1})BlocLocal(Sommet+U*S*L+Z*.36,.17,D,.31,Toit);
    for(int I=0;I<4;++I)BlocLocal(Sommet+Z*(.48+.47*I),L-.52*I,D-.42*I,.25,I==2?Bord:Toit);
    BlocLocal(Sommet+Z*2.21,.55,.53,.17,Cuivre);
   }else if(Vent||Racine){
    // Quatre nappes de chaume cintrées autour d'un évent. Les jardins
    // développent une couronne de feuilles, les relais portent une girouette.
    for(int I=0;I<4;++I){
     double R=L+.81-I*.66;
     A.Tige(Sommet+Z*(I*.64),Sommet+Z*(I*.64+.76),R,FMath::Max(.19,R-.85),I%2?Tuile:OmbreTuile,10);
    }
    T(Sommet+Z*2.,Sommet+Z*3.4,.28,Bois);
    if(Vent)A.Tenture(Sommet+Z*3.3,Sommet+Z*3.74+U*2.6,-Z*.56,V*.71,Bord,4);
    else for(int I=0;I<8;++I){
     FVector Rayon=U*FMath::Cos(I*PI*.25)+V*FMath::Sin(I*PI*.25);
     A.Feuille(Sommet+Z*2.43,Sommet+Z*(3.7+I%2)+Rayon*2.,Z.Cross(Rayon)*.58,Z*.35,I%2?Bord:Lichen);
    }
   }else{
    // Versants à égout retroussé ou coque renversée. Les bandes
    // s'avancent l'une sur la suivante sans occuper la même surface.
    double Fleche=Gel?3.78:Mer?2.25:1.78;
    if(Clocher||Cuir)Fleche+=.76;
    Fleche*=1.+.16*FMath::Sin(Phase);
    const double Large=L+.55;
    for(int S:{-1,1}){
     auto Pente=[&](double Taux){
      double Profil=Mer?1.-Taux*Taux:Edit?FMath::Square(1.-Taux)+.17*Taux*Taux:1.-Taux;
      return Sommet+U*(S*Large*Taux)+Z*(Fleche*Profil);
     };
     for(int I=0;I<5;++I){
      FVector P=Pente(I*.2),Q=Pente(I*.2+.21);
      const FVector Milieu=(P+Q)*.5;
      FVector Pan=(Q-P)*(.51*S);
      A.Dalle(Milieu,Pan,V*(D+.61),Z*.119,I==4&&Gel?Os:I%2?Tuile:OmbreTuile);
      for(int J:{-1,1}){
       const FVector G=V*D*J;
       A.Face(P+G,Q+G,Sommet+G,Enduit);
       A.Face(Q+G,P+G,Sommet+G,Enduit);
      }
     }
     T(Pente(1.)-V*(D+.71),Pente(1.)+V*(D+.71),.137,Bois);
    }
    BlocLocal(Sommet+Z*Fleche,.21,D+.87,.17,Cuivre);
    Vitre(Sommet-V*D+Z*(Fleche*.42),U,V);
    if(Fer||Cuir||Clocher){
     FVector Souche=Sommet+U*1.42+V*.74;
     BlocLocal(Souche+Z*(Fleche*.5),.41,.44,Fleche*.61,Ardoise);
     BlocLocal(Souche+Z*(Fleche*1.11),.54,.56,.18,Cuivre);
    }
   }
   // Signes de métier au seuil de chaque logis.
   const FVector Seuil=Avant+Z*2.78;
   if(Foire||Teinture||Champ||Cuir){
    for(int J=-3;J<=3;++J){
     FVector P=Seuil+U*J*.59;
     A.Tenture(P-U*.295,P-U*.295-V*1.43-Z*.32,U*.587,-Z*.24,J%2?Os:Teinture?FColor(128,39,93):Bord,3);
     if(Teinture&&Haut){
      const FVector Corde=P-U*.29+Z*2.75-V*.52;
      T(Corde,Corde+U*.59,.038,Bois);
      A.Tenture(Corde,Corde-Z*(1.57+.4*FMath::Sin(J*.81+Numero))-V*.18,U*.54,
       V*(.17*FMath::Cos(J*.9)),J%2?FColor(160,36,94,5):FColor(74,137,171,5),6);
     }
    }
   }else if(Boeuf||Source){
    for(int S:{-1,1}){
     FVector P=Seuil-V*.4;
     A.Tige(P,P+U*S*1.23+Z*.3,.28,.18,Os,6);
     A.Tige(P+U*S*1.23+Z*.3,P+U*S*1.55+Z*1.18,.18,.012,Source?Cuivre:Os,6);
    }
   }else if(Verre||Edit||Clocher){
    for(int J=-1;J<=1;++J){
     FVector P=Seuil+U*J*.75-V*.55;
     T(P+V*.55,P,.08,Bois);
     if(Clocher)A.Tige(P-Z*.27,P+Z*.19,.28,.12,Cuivre,8);
     else A.Amande(P-Z*.42,P+Z*.27,.24,.24,0,Verre?FColor(111,224,211):Lueur,8);
    }
   }else if(Recif||Jardin){
    for(int S:{-1,1}){
     FVector P=Avant+U*S*1.62-V*.5+Z*.82;
     BlocLocal(P,.73,.4,.26,Bois);
     for(int J=-1;J<=1;++J)A.Amande(P+U*J*.42,P+U*J*.52+Z*.86,.22,.26,0,Jardin?Lichen:Os);
    }
   }
  }
 }
 // Les ateliers du parvis ne sont pas des logis. Ils bordent le marché
 // au sud sans couper le trajet du client ni l'entrée centrale.
 void Parvis(const FString& Lieu,int Rang,FVector2D Position)
 {
  const bool Forge=Lieu==TEXT("CIT")&&K==TEXT("Feu");
  const bool Lave=Lieu==TEXT("DON")&&K==TEXT("Feu");
  const bool Orgue=Lieu==TEXT("MAR")&&K==TEXT("Glace");
  const bool Peaux=Lieu==TEXT("DON045")&&K==TEXT("Feu");
  const bool Verger=Lieu==TEXT("ANT120")&&K==TEXT("Sève");
  const bool Sable=Lieu==TEXT("RES227")&&K==TEXT("Feu");
  if(!(Forge||Lave||Orgue||Peaux||Verger||Sable))return;
  if(Rang!=4&&Rang!=7)return;
  // À Kobor le premier séchoir occupe déjà la rive droite.
  const int S=Rang==4?-1:1;
  if(Peaux&&S>0)return;
  const FVector P=FVector(FVector2D(S*(Verger?20.4:Orgue?(S<0?20.1:15.3):13.1),
   Verger?-16.3:S<0?-21.8:-22.6)-Position,-.61);
  const FVector U=X*(.83*S)+Y*.558,V=X*(-.558*S)+Y*.83;
  const FColor Brique(124,66,51,2),Charbon(44,37,50,2),Sapin(117,64,37,1);
  const FColor Ambre(249,133,36,6),Eau(73,183,179,4),Ardoise(39,66,91,7);
  auto Bloc=[&](FVector Q,double L,double D,double H,FColor C){A.Dalle(Q,U*L,V*D,Z*H,C);};
  auto Trav=[&](FVector Q,double H,FColor C){
   T(Q-Z*.54,Q+Z*H,.156,C);
   Bloc(Q+Z*.28,.263,.261,.39,Charbon);
   Bloc(Q+Z*(H-.15),.209,.201,.141,Cuivre);
  };
  // Des pavés en éventail amènent au seuil de l'atelier.
  for(int I=-2;I<=2;++I)for(int J=0;J<4;++J){
   Bloc(P-U*(2.12+J*.91)+V*(I*.73)-Z*.16,.444,.351,.19,
    (J+I)%3?Orgue?Ardoise:Charbon:Verger?Sapin:Brique);
  }
  if(Verger){
   // Les terrasses descendent vers le canal. Une noria alimente les bacs.
   for(int I=0;I<3;++I){
    const FVector Centre=P+U*(I*1.42-1.31);
    Bloc(Centre-Z*.54, .71,2.84,1.+I*.36,FColor(103,72,49,2));
    Bloc(Centre+Z*(.46+.36*I),.69,2.82,.09,I?FColor(68,124,45):Eau);
    for(int J=-2;J<=2;++J){
     const FVector Pied=Centre+V*(J*1.03)+Z*(.47+.36*I);
     for(int L=0;L<5;++L){
      const double Az=L*1.257+J*.92;
      FVector D=U*FMath::Cos(Az)+V*FMath::Sin(Az);
      A.Feuille(Pied,Pied+D*.77+Z*(.67+.15*I),Z.Cross(D)*.26,Z*.24,L%2?FColor(65,133,48):FColor(135,175,48));
     }
     if(I)A.Amande(Pied+Z*.56,Pied+Z*1.14,.246,.24,0,J%2?FColor(231,74,29):FColor(240,176,47));
    }
   }
   const FVector Axe=P+U*1.58+Z*2.68;
   if(S<0){
    for(int I:{-1,1})A.Roue(Axe+U*(I*.34),V,Z,2.08,Bois,Cuivre);
    T(Axe-U*.91,Axe+U*.91,.19,Cuivre);
    for(int I=0;I<12;++I){
     const FVector D=V*FMath::Cos(I*PI/6.)+Z*FMath::Sin(I*PI/6.);
     A.Dalle(Axe+D*2.03,U*.485,D*.176,U.Cross(D)*.24,Sapin);
    }
   }else{
    for(int I:{-1,1}){
     const FVector Pied=P+U+V*I*1.43;
     const FVector Cime=Pied+Z*(I==1?4.4:3.36)+U*.84;
     A.Tige(Pied,Cime,.38,.21,Bois,8);
     for(int J=0;J<11;++J){
      FVector Rayon=U*FMath::Cos(J*2.4)+V*FMath::Sin(J*2.4);
      A.Feuille(Cime,Cime+Rayon*2.6+Z*(1.49-.29*(J%7)),Z.Cross(Rayon)*.78,Z*.55,J%2?Toit:Bord);
     }
    }
   }
   return;
  }
  if(Lave){
   // Les bouches maçonnées laissent voir les canaux du Puits sous le parapet.
   for(int J=-2;J<=2;++J){
    FVector C=P+V*J*1.09;
    Bloc(C-Z*.61,1.87,.54,.87,Charbon);
    Bloc(C+Z*.33,1.64,.538,.066,FColor(251,78,14,6));
    for(int I:{-1,1})Bloc(C+U*I*1.71+Z*.33,.154,.547,.37,Brique);
   }
   for(int I:{-1,1}){
    const FVector C=P+V*I*2.29;
    for(int J:{-1,1})Bloc(C+U*J*1.61+Z*1.51,.37,.42,1.59,Charbon);
    for(int J=0;J<10;++J){
     const double Az=(J+.5)*PI*.1;
     FVector D=U*FMath::Cos(Az)+Z*FMath::Sin(Az);
     A.Dalle(C+Z*2.79+D*1.61,D*.34,V*.43,V.Cross(D)*.262,J%2?Brique:Charbon);
    }
    T(C+Z*4.65,C+Z*5.49,.093,Cuivre);
    A.Amande(C+Z*4.71,C+Z*5.74,.24,.25,0,Ambre);
   }
   for(int I:{-1,1})Bloc(P+U*I*1.59+Z*3.01,.201,2.53,.22,Cuivre);
   return;
  }
  const double H=Peaux?3.61:Orgue?3.12:Forge?3.82:3.35;
  Bloc(P-Z*.71,2.33,2.88,.76,Orgue?Ardoise:Charbon);
  for(int I:{-1,1})for(int J:{-1,1})Trav(P+U*I*2.07+V*J*2.54,H,Orgue?Mur:Sapin);
  for(int I:{-1,1}){
   Bloc(P+Z*H+V*I*2.53,2.38,.16,.19,Bois);
   Bloc(P+Z*H+U*I*2.09,.17,2.79,.192,Bois);
  }
  if(Peaux){
   for(int J=-2;J<=2;++J){
    FVector C=P+V*J*1.07;
    T(C-U*2.47+Z*H,C+U*2.47+Z*H,.105,Bois);
    for(int I:{-1,1}){
     const FVector Q=C+U*I*1.88-V*.454+Z*H;
     A.Tenture(Q,Q-Z*(1.73+.19*(J+2)),V*.92,U*(I*.44),J%2?Os:FColor(154,71,43,9),7);
    }
   }
   A.Roue(P-V*2.93+Z*1.54,U,Z,1.38,Bois,Cuivre);
  }else if(Orgue){
   // Le buffet du chœur se prolonge par deux galeries de tuyaux gradués.
   for(int J=-4;J<=4;++J){
    FVector Bas=P+V*(J*.56)+U*1.42+Z*.13;
    double Longueur=3.3+(S<0?J+4:4-J)*.47;
    A.Tige(Bas,Bas+Z*Longueur,.195,.228,Cuivre,10);
    A.Tige(Bas+Z*(Longueur-.14),Bas+Z*Longueur,.252,.265,Os,10);
    A.Tige(Bas+Z*Longueur,Bas+Z*(Longueur+.018),.177,.178,Nuit,10);
    Bloc(Bas-U*.21+Z*.95,.04,.146,.271,Eau);
   }
   for(int J=-4;J<=4;++J)Bloc(P+V*(J*.528)-U*1.77+Z*.55,.42,.248,.49,J%3?Os:Nuit);
   for(int I:{-1,1}){
    const FVector Q=P+U*I*1.75-V*2.63;
    T(Q+Z*H,Q+Z*(H-.54),.061,Cuivre);
    A.Amande(Q+Z*(H-1.51),Q+Z*(H-.45),.327,.346,0,FColor(109,185,224,6),8);
   }
  }else if(Forge){
   const FVector Four=P+U*.69;
   Bloc(Four+Z*1.66,1.32,1.88,1.71,Brique);
   Bloc(Four-U*1.39+Z*1.28,.143,1.38,1.12,Charbon);
   Bloc(Four-U*1.55+Z*1.19,.058,1.05,.76,FColor(217,76,18,6));
   for(int I=-3;I<=3;++I){
    const FVector Barre=Four-U*1.64+V*I*.275;
    T(Barre+Z*.33,Barre+Z*1.98,.067,Charbon);
    A.Tige(Barre+Z*.34,Barre+Z*(.73+.27*FMath::Cos(I*2.4)),.14,.018,Ambre,6);
   }
   Bloc(Four-U*1.69+Z*.38,.171,1.29,.102,Cuivre);
   for(int J:{-1,1}){
    FVector Base=Four+V*J*.91+Z*3.1;
    const double Haut=J>0?4.42:3.03;
    A.Tige(Base,Base+Z*Haut,.83,.49,Brique,8);
    for(int I=0;I<3;++I)A.Tige(Base+Z*(Haut-I*.37),Base+Z*(Haut+.18-I*.37),.73,.73,Charbon,8);
    A.Tige(Base+Z*(Haut+.18),Base+Z*(Haut+.24),.42,.43,Ambre,8);
   }
   A.Roue(P-V*2.96+Z*1.48,U,Z,1.42,Cuivre,Os);
  }else{
   // La lumière traverse les prismes suspendus au râtelier de la verrerie.
   for(int J=-3;J<=3;++J){
    FVector C=P+V*J*.743;
    const double Taille=2.48+.41*FMath::Sin(J*1.73);
    T(C-U*2.37+Z*H,C+U*2.37+Z*H,.103,Cuivre);
    for(int I:{-1,1}){
     const FVector Q=C+U*I*1.63+Z*H;
     A.Tige(Q,Q-Z*.38,.069,.25,Cuivre,7);
     A.Tige(Q-Z*.38,Q-Z*Taille,.245,.215,J%2?Eau:FColor(228,136,45,4),6);
     A.Tige(Q-Z*Taille,Q-Z*(Taille+.48),.215,.01,J%2?Eau:Ambre,6);
    }
   }
  }
  // Le séchoir et la galerie restent ouverts sur la rue.
  for(int I:{-1,1}){
   const FVector Debut=P+Z*(H+.12)+U*I*2.52;
   const FVector Fin=P+Z*(H+(Orgue?2.63:1.32))+U*(Orgue?0.:I*.53);
   if(!Forge&&!Orgue)A.Tenture(Debut-V*3.01,Fin-V*3.01,V*6.02,-Z*.31,Peaux?FColor(156,71,45,5):FColor(201,125,55,5),6);
   if(Orgue&&I<0&&S>0)A.Panneau(Debut-V*3.,Debut+V*3.,Fin+V*3.,Fin-V*3.,Ardoise);
   T(Debut-V*3.,Debut+V*3.,.116,Cuivre);
   if(!Forge)T(Debut-V*3.,Fin-V*3.,.128,Bois);
  }
 }
