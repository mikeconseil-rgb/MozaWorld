 // Le bourg grandit depuis les deux extrémités de la rue. Toutes ses
 // maisons partagent le maillage du rang, y compris les vitres et les tuiles.
 void Habitats(const FString& Lieu,int Rang,FVector2D Position)
 {
  if(Rang==3||Rang<1||Rang>7)return;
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
  FColor Lueur=Fer?FColor(255,137,32):Gel?FColor(255,231,147):Lampe;
  Tuile.A=7; Enduit.A=2; Lueur.A=6;
  const int Sens=Gel||Vent||Mer?1:-1;
  // Sept parcelles par rive. La maison de rang 1 lance la rue,
  // celle du rang 2 marque l'autre rive. Les quatre paires suivantes
  // peuvent occuper le même côté, laissant de vraies trouées sur le relief.
  const FVector2D Parcelles[]={{11.,-22.},{19.6,-16.4},{24.,-8.},{25.,1.},
   {23.,10.},{17.7,18.1},{9.3,23.6}};
  // 0..6 côté du premier atelier, 7..13 rive opposée. Les quais et
  // les vergers longent le relief, les foires gardent deux parvis ouverts.
  const int Plans[][10]={
   {0,9,1,2,4,11,5,12,6,13}, // Saint-David
   {1,7,2,8,3,9,4,12,5,6},   // Édits
   {1,8,3,9,4,10,5,11,6,13}, // Foire
   {0,8,1,10,2,11,4,12,6,13},// Teinturiers
   {0,7,1,8,2,10,3,12,5,6},  // Îles
   {1,7,2,8,3,9,4,10,6,12},  // Récif
   {0,8,1,9,3,10,5,11,6,12}, // Taïga
   {0,7,1,8,2,9,3,10,4,11},  // Canyon
   {1,7,3,8,4,9,5,10,6,11},  // Steppe
   {0,9,2,10,3,11,4,12,5,13},// Oasis
   {0,7,1,8,2,9,3,10,4,11},  // Pyramide
   {0,8,1,9,2,10,3,11,5,12}  // Verrerie
  };
  const int SiteLogis=Clocher?0:Edit?1:Foire?2:Teinture?3:Jardin?4:Recif?5:Cuir?6:Boeuf?7:Champ?8:Source?9:Ruine?10:11;
  for(int IndexLogis=0;IndexLogis<(Rang<=2?1:2);++IndexLogis){
   const int Numero=Rang<=2?Rang-1:(Rang-3)*2+IndexLogis;
   const int Terrain=Plans[SiteLogis][Numero];
   int Cote=Terrain<7?Sens:-Sens;
   const int Place=Terrain%7;
   const double Phase=SiteLogis*1.61+Numero*2.37+Sens*1.17;
   const bool Haut=!(Edit||Recif||Jardin)&&((Place>=2&&((Terrain+SiteLogis+Sens+2)%3==0||Place==6))||(Rang==2&&(Foire||Champ)));
   const FColor OmbreTuile(Tuile.R*.73,Tuile.G*.79,Tuile.B*.9,7);
   FVector2D Lot=Parcelles[Place];
   Lot.X=(Lot.X+.66*FMath::Sin(Phase))*Cote;
   Lot.Y+=.39*FMath::Cos(Phase);
   // Les quais suivent deux jetées parallèles. La barque et la voie
   // d'eau restent visibles entre les appontements, même du sud.
   if(Recif&&Mer){
    const FVector2D Jetee[]={{-20.,-14.},{-25.,1.},{-21.,-6.},{-22.,9.},{-15.,16.},
     {-7.,23.},{1.,25.},{21.,15.},{25.,7.},{25.,-1.}};
    Lot=Jetee[Numero];
   }else if(Jardin&&Vent){
    const FVector2D Rives[]={{-21.,-12.},{-25.,1.},{-18.,-5.},{-23.,10.},{-17.,20.},
     {-8.,24.},{20.,-12.},{23.,-3.},{24.,7.},{17.,18.}};
    Lot=Rives[Numero];
   }else if(Edit){
    const FVector2D Bourg[]={{-20.,-14.},{-23.,-6.},{-24.,2.},{-23.,10.},{-16.,18.},
     {-9.,25.},{21.,-11.},{24.,-2.},{22.,7.},{19.,16.}};
    Lot=Bourg[Numero];
    if(Gel)Lot.X*=-1.;
   }
   Cote=Lot.X>0.?1:-1;
   const double Angle=Cote*(Place<2?1.14:Place>=5?.16:.89)+.31*FMath::Sin(Phase*.76);
   const FVector U=X*FMath::Cos(Angle)-Y*FMath::Sin(Angle);
   const FVector V=X*FMath::Sin(Angle)+Y*FMath::Cos(Angle);
   const double Pilotis=Mer||Jardin?.86:0.;
   const FVector O=FVector(Lot-Position,-.55+Pilotis);
   if(Edit)Lueur=FColor(186,105,54,4);
   // Les sentes des habitations rejoignent la voie centrale à pente douce.
   const FVector Axe=FVector(-Cote*1.,0.,0.);
   const FVector Debut=O+Z*(-Pilotis-.06)-V*2.31;
   const int N=FMath::FloorToInt((Lot.X*Cote-4.)/1.02);
   for(int J=0;J<N;++J){
    const FVector Milieu=Debut+Axe*(J*1.02)+Y*(.59*FMath::Sin(.37*J+Phase));
    for(int R=-1;R<=1;++R){
     const double Variation=FMath::Sin(J*3.1+R*2.83+Rang*.39);
     FColor Solive=Mer||Vent?Bois:Racine?FColor(128,103,65,1):Gel?FColor(87,114,142,2):FColor(130,97,84,2);
     if((J+R+Rang)%4==0)Solive=Mer||Vent?FColor(152,88,49,1):FColor(163,137,109,2);
     B(Milieu+Y*R*.74-Z*(.79+.037*Variation),.484,.351,.71,Solive);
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
   if(Pierre||Ruine){
    // Maisons à terrasse, acrotères en maçonnerie et lanterneau à degrés.
    for(int S:{-1,1})BlocLocal(Sommet+U*S*L+Z*.36,.17,D,.31,Toit);
    for(int I=0;I<4;++I)BlocLocal(Sommet+Z*(.48+.47*I),L-.52*I,D-.42*I,.25,I==2?Bord:Toit);
    BlocLocal(Sommet+Z*2.21,.55,.53,.17,Cuivre);
   }else if(Vent||Racine){
    // Quatre nappes de chaume cintrées autour d'un évent. Les jardins
    // développent une couronne de feuilles, les relais portent une girouette.
    for(int I=0;I<4;++I){
     double R=L+.81-I*.66;
     A.Tige(Sommet+Z*(I*.64),Sommet+Z*(I*.64+.76),R,R-.85,I%2?Tuile:OmbreTuile,10);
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
     A.Tenture(P,P-V*1.43-Z*.32,U*.604,-Z*.24,J%2?Os:Teinture?FColor(128,39,93):Bord,3);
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
