 // Saint-David, le Puits des Édits et la Foire de Givrecloche.
 static FVector2D PlanNord(const FString& Lieu,const FString& Cle,int Rang)
 {
  const FVector2D Memoire[]={{0,-15},{-13,-6},{8,-11},{0,5},{14,5},{-10,1},{0,15}};
  const FVector2D Fonderie[]={{0,-16},{14,-4},{-9,-10},{-2,4},{-15,7},{10,0},{4,16}};
  const FVector2D Jade[]={{0,-16},{14,-5},{-10,-11},{0,0},{-15,7},{12,1},{0,15}};
  const FVector2D Lave[]={{0,-16},{-14,-5},{10,-11},{-2,1},{14,8},{-13,3},{-2,15}};
  // Dégager le départ des 21 marches et le palier des toitures voisines.
  const FVector2D Foire[]={{0,-16},{-14,-6},{9,-12},{-2,4},{14,4},{-12,12},{1,16}};
  const FVector2D Chapitre[]={{0,-16},{14,-6},{-9,-11},{1,3},{-14,6},{12,14.5},{0,15}};
  const bool Gel=Cle==TEXT("Glace");
  if(Lieu==TEXT("CIT"))return (Gel?Memoire:Fonderie)[Rang-1];
  if(Lieu==TEXT("DON"))return (Gel?Jade:Lave)[Rang-1];
  return (Gel?Chapitre:Foire)[Rang-1];
 }

 void DeFoire(FVector C,double R,int Valeur){
   const FColor Laque(154,27,24);
   B(C,R,R,R,K==TEXT("Glace")?FColor(206,231,234):Os);
   auto Point=[&](double U,double V){
    const FVector P=C+X*U*R+Z*V*R-Y*R;
    A.Tige(P,P-Y*.043,R*.133,R*.133,Nuit,10);
   };
   if(Valeur%2)Point(0,0);
   for(int S:{-1,1}){
    if(Valeur>=2)Point(.55*S,.55*S);
    if(Valeur>=4)Point(-.55*S,.55*S);
    if(Valeur==6)Point(.55*S,0);
    const FVector P=C+X*S*R;
    T(P,P+X*S*.049,R*.18,Laque);
   }
   T(C+Z*R,C+Z*(R+.045),R*.21,Laque);
  }
 void EnseignesFoire(const AMzZone& Zone,int Palier,UProceduralMeshComponent* Bordure)
 {
  const bool Gel=K==TEXT("Glace");
  const FColor Saphir(32,75,144),Neige(206,231,234),Laiton(237,171,63),Laque(154,27,24);
  // Le couronnement suit les montants intérieurs des deux étals.
  // La voie médiane reste libre même depuis le balcon du fond.
  for(int S:{-1,1}){
   const FVector Dehors=X*S;
   const FVector Pied=Dehors*2.91;
   // Quand la tribune ouvre, les grands mâts cèdent la vue au spectacle.
   // Les sceaux et les cordes restent fixés aux jambages du passage.
   if(Palier>=4){
    const FVector Montant=Pied-Y*.206;
    B(Pied+Z*2.75,.192,.157,1.56,Gel?Nuit:Bois);
    for(int J=0;J<Palier;++J){
     const FVector Fixation=Montant+Z*(1.31+.425*J);
     if(Gel){
      B(Fixation,.167,.082,.159,Saphir);
      T(Fixation-Y*.083-Z*.081,Fixation-Y*.085+Z*.085,.047,Neige);
     }else{
      A.Dalle(Fixation,(X+Z)*.096,(Z-X)*.096,Y*.074,Cuivre);
      A.Dalle(Fixation-Y*.079,(X+Z)*.057,(Z-X)*.057,Y*.018,Laque);
     }
    }
    continue;
   }
   const double H=7.55+.48*Palier;
   T(Pied+Z*3.95,Pied+Z*H,.177,Bois);
   for(double Hauteur:{5.9,H-.27})T(Pied+Z*Hauteur,Pied+Z*(Hauteur+.19),.234,Cuivre);
   if(Gel){
    // Membrure recourbée comme la proue des Maisons de la Dérive.
    auto Arc=[&](double U){
     return Pied+Dehors*(3.64*U*U)+Z*(H+.36-(H-5.35)*U)+Y*(1.12*U);
    };
    for(int J=0;J<12;++J){
     const FVector U=Arc(J/12.),V=Arc((J+1)/12.);
     A.Tige(U,V,.241-J*.007,.234-J*.007,J%4?Neige:Laiton,8);
     T(U-Y*.18,V-Y*.18,.054,Saphir);
    }
    T(Arc(1.),Pied+Z*5.24,.155,Bois);
    T(Arc(1.),Pied+Dehors*3.64+Z*4.82,.146,Bois);
    for(int J=0;J<Palier;++J){
     const double U=FMath::Sqrt(.061+J*.121);
     const FVector Bec=Arc(U);
     const FVector Bas=Bec-Z*(Bec.Z-5.39);
     T(Bas,Bec,.068,Laiton);
     A.Tige(Bas,Bas+Z*.44,.124,.103,Saphir,8);
    }
    const FVector Bras=Pied+Z*(H-.4)-Dehors*1.32;
    T(Pied+Z*(H-.4),Bras,.126,Bois);
    T(Pied+Z*(H-1.3),Bras+Dehors*.22,.073,Cuivre);
    const FVector LevreCloche=Bras-Z*1.65;
    T(Bras,LevreCloche+Z*.77,.053,Nuit);
    A.Tige(LevreCloche,LevreCloche+Z*.52,.72,.371,Laiton,14);
    A.Tige(LevreCloche+Z*.52,LevreCloche+Z*.79,.371,.092,Cuivre,14);
    T(LevreCloche-Z*.06,LevreCloche+Z*.073,.749,Neige);
    T(LevreCloche-Z*.29,LevreCloche,.127,Nuit);
   }else{
    // La bannière des Forges se déploie vers le toit, sous sept sceaux.
    const FVector Sommet=Pied+Z*H;
    const FVector Bras=Sommet+Dehors*3.82-Z*1.01;
    T(Sommet,Bras,.136,Cuivre);
    T(Bras,Pied+Dehors*3.82+Z*4.67,.109,Bois);
    T(Pied+Z*(H-1.68),Sommet+Dehors*1.44-Z*.38,.104,Bois);
    A.Tige(Sommet,Sommet+Z*.84,.31,.018,Laiton,6);
    auto Toile=[&](double U,double V){
     const double Chute=(H-5.98)*(.49+.43*FMath::Abs(2.*U-1.));
     return FMath::Lerp(Sommet,Bras,U)-Z*(Chute*V)-Y*(.056+.39*V*FMath::Sin(7.*U+V));
    };
    for(int J=0;J<12;++J){
     const double U=J/12.,V=(J+1)/12.;
     for(int D=0;D<4;++D){
      const double A0=D*.25,A1=A0+.25;
      const FVector P0=Toile(U,A0),P1=Toile(V,A0),P2=Toile(V,A1),P3=Toile(U,A1);
      const FColor C=J%3?Laque:FColor(96,21,41,5);
      A.Panneau(P0,P1,P2,P3,C);
      A.Panneau(P3,P2,P1,P0,C);
     }
     T(Toile(U,1.),Toile(V,1.),.054,Laiton);
    }
    for(int J=0;J<Palier;++J){
     const FVector Attache=Toile(.1+J*.13,.12)-Y*.044;
     A.Dalle(Attache,(X+Z)*.149,(Z-X)*.149,Y*.05,Laiton);
    }
   }
  }
  // Avant la grande halle, les forains montent une travée par veillée.
  // Les appuis des deux rives laissent toute l’allée centrale dégagée.
  if(Palier>0&&Palier<4){
   // Réutiliser uniquement les boîtes du passage, même si la bordure reçoit
   // plus tard d’autres enfants. Les appuis excédentaires restent désactivés.
   int Curseur=0;
   auto AppuiFoire=[&](FVector Centre,FVector Demi){
    UBoxComponent* Appui=nullptr;
    while(!Appui&&Curseur<Bordure->GetNumChildrenComponents()){
     auto* Candidat=Bordure->GetChildComponent(Curseur++);
     if(Candidat&&Candidat->ComponentHasTag(TEXT("MzAppuiFoire")))
      Appui=Cast<UBoxComponent>(Candidat);
    }
    if(!Appui){
     Appui=NewObject<UBoxComponent>(Bordure->GetOwner());
     Appui->ComponentTags.Add(FName(TEXT("MzAppuiFoire")));
     Appui->SetupAttachment(Bordure);
     Appui->SetCollisionEnabled(ECollisionEnabled::NoCollision);
     Appui->SetCollisionResponseToAllChannels(ECR_Ignore);
     Appui->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
     Appui->SetCanEverAffectNavigation(false);
     Appui->SetGenerateOverlapEvents(false);
     Appui->RegisterComponent();
     Curseur=Bordure->GetNumChildrenComponents();
    }
    Appui->SetRelativeLocation((A.Origine+Centre)*100.);
    Appui->SetBoxExtent(Demi*100.);
    Appui->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
   };
   auto Peau=[&](FVector P0,FVector P1,FVector P2,FVector P3,FColor Teinte){
    A.Panneau(P0,P1,P2,P3,Teinte);
    A.Panneau(P3,P2,P1,P0,Teinte);
   };
   // Les lés de feutre couvrent les madriers de la voie provisoire.
   auto SolFoire=[&](double Dx,double Dy){
    const FVector2D Monde=Zone.PlacePeuple+FVector2D(A.Origine)+FVector2D(Dx,Dy);
    return FVector(Dx,Dy,Zone.Hauteur(Monde.X,Monde.Y)-A.Origine.Z+.174);
   };
   const double Fin=15.8+4.65*Palier;
   const int Les=FMath::CeilToInt((Fin-9.)/.63);
   for(int J=0;J<Les;++J){
    const double U=9.+(Fin-9.)*J/Les,V=9.+(Fin-9.)*(J+1)/Les;
    const FColor Fond=Gel?(J%2?FColor(26,65,117,5):FColor(30,73,133,5)):(J%2?FColor(105,21,36,5):FColor(121,25,37,5));
     // Le passage sur madriers couvre le microrelief visuel de la neige.
     const FVector Milieu=SolFoire(0.,(U+V)*.5);
     B(Milieu-Z*.165,1.814,(V-U)*.5,.165,Fond);
     AppuiFoire(Milieu-Z*.165,FVector(1.814,(V-U)*.5,.165));
     // Deux galons et une frange, dans le sens de la marche.
     const FVector Dessus=Milieu+Z*.009;
     for(int S:{-1,1}){
      const FVector Fil=Dessus+X*(1.58*S);
      B(Fil,.045,(V-U)*.497,.006,Gel?Neige:Laiton);
      A.Dalle(Fil-X*(.17*S),(X+Y)*.063,(Y-X)*.063,Z*.005,Gel?Saphir:Laque);
     }
     if(J==Les-1){
      B(Dessus+Y*((V-U)*.32),1.75,.054,.007,Gel?Neige:Laiton);
      for(int I=-17;I<=17;++I){
       const FVector Frange=Dessus+X*(I*.097)+Y*((V-U)*.46);
       T(Frange,Frange+Y*.068-Z*(.18+.034*(I%2)),.022,I%3?Os:Laiton);
      }
     }
    for(int S:{-1,1}){
     const FVector P=SolFoire(S*1.82,U),Q=SolFoire(S*1.82,V);
     T(P,Q,.051,Gel?Neige:Laiton);
     if(J%6==3){
      const FVector Feu=SolFoire(S*2.26,U);
      T(Feu-Z*.12,Feu+Z*.57,.088,Bois);
      T(Feu+Z*.51,Feu+Z*.81,.166,Gel?Neige:Laiton);
      A.Tige(Feu+Z*.81,Feu+Z*1.02,.216,.023,Nuit,6);
     }
    }
   }
   // Le treizième lot reste scellé. Douze signes entourent la cire.
   const FVector Autel=SolFoire(0.,Fin+2.66)-Z*.174;
   // Les loges des forains arrivent sur patins. La neige reste ouverte
   // au centre, entre les voitures et les deux piliers de la procession.
   for(int S:{-1,1}){
    const FVector Rive=X*S;
    const FVector Loge=SolFoire(5.85*S,Fin+5.9+S*.85)-Z*.174;
    for(int Cote:{-1,1}){
     const FVector Patin=Loge+Y*(Cote*.87);
     T(Patin-X*2.21,Patin+X*2.21,.138,Bois);
     for(int D:{-1,1}){
      const FVector Talon=Patin+X*(D*2.21);
      T(Talon,Talon+X*(D*.42)+Z*.36,.123,Cuivre);
      T(Patin+X*(D*1.41),Patin+X*(D*1.41)+Z*.52,.154,Bois);
     }
    }
    B(Loge+Z*.49,2.18,1.19,.15,Bois);
    B(Loge+Z*1.58,1.98,1.02,1.02,Gel?FColor(21,49,75,1):FColor(68,27,33,1));
    AppuiFoire(Loge+Z*1.4,FVector(2.14,1.16,1.59));
    // Perron au niveau du plancher. Les deux girons absorbent la pente
    // entre le patin et le premier pas sans modifier le relief du village.
    const FVector Seuil=Loge+Rive*3.01+Z*.6;
    const FColor Planches=Gel?FColor(51,82,116,1):FColor(104,57,44,1);
    B(Seuil-Z*.093,.871,1.04,.093,Planches);
    AppuiFoire(Seuil-Z*.093,FVector(.871,1.04,.093));
    const double NeigeAuPied=SolFoire(10.69*S,Loge.Y).Z-.174;
    for(int J=1;J<=2;++J){
     const FVector Nez=Seuil+Rive*(.65+.44*J)-Z*((Seuil.Z-NeigeAuPied)*J/3.);
     B(Nez-Z*.106,.22,1.04,.106,Planches);
     B(Nez+Rive*.183-Z*.028,.036,1.044,.033,Gel?Neige:Cuivre);
     AppuiFoire(Nez-Z*.106,FVector(.22,1.04,.106));
    }
    for(int D:{-1,1}){
     const FVector CoinSeuil=Seuil+Rive*.754+Y*(D*.962);
     T(CoinSeuil-Z*1.14,CoinSeuil+Z*.86,.079,Bois);
     T(CoinSeuil+Z*.75,CoinSeuil+Z*.75-Rive*1.54,.061,Cuivre);
     T(CoinSeuil+Z*.81,CoinSeuil+Z*.89,.11,Gel?Neige:Laiton);
     if(D<0){
      T(CoinSeuil+Z*.89,CoinSeuil+Z*1.23,.137,Lampe);
      A.Tige(CoinSeuil+Z*1.23,CoinSeuil+Z*1.47,.192,.028,Nuit,8);
      const FName Etiquette(S<0?TEXT("MzFanalGauche"):TEXT("MzFanalDroite"));
      UPointLightComponent* Flamme=nullptr;
      for(int J=0;J<Bordure->GetNumChildrenComponents();++J){
       auto* Enfant=Bordure->GetChildComponent(J);
       if(Enfant&&Enfant->ComponentHasTag(Etiquette)){
        Flamme=Cast<UPointLightComponent>(Enfant);
        break;
       }
      }
      if(!Flamme){
       Flamme=NewObject<UPointLightComponent>(Bordure->GetOwner());
       Flamme->ComponentTags.Add(Etiquette);
       Flamme->ComponentTags.Add(FName(TEXT("MzFanalLoge")));
       Flamme->SetupAttachment(Bordure);
       Flamme->SetMobility(EComponentMobility::Movable);
       Flamme->SetIntensityUnits(ELightUnits::Candelas);
       Flamme->SetAttenuationRadius(471.f);
       Flamme->SetCastShadows(false);
       Flamme->SetSourceRadius(32.f);
       Flamme->SetMaxDrawDistance(6500.f);
       Flamme->RegisterComponent();
      }
      Flamme->SetRelativeLocation((A.Origine+CoinSeuil+Z*1.09+Rive*.17)*100.);
      Flamme->SetIntensity(Gel?22.f:17.f);
      Flamme->SetLightColor(Gel?FLinearColor(.66f,.81f,1.f):FLinearColor(1.f,.51f,.19f));
      Flamme->SetVisibility(true);
     }
    }
    // Porte latérale de la loge. Un hublot éclaire le pignon.
    const FVector Porte=Loge+Rive*2.01+Z*1.53;
    B(Porte,.065,.651,.94,Nuit);
    for(int L=-2;L<=2;++L)
     B(Porte+Rive*.074+Y*(L*.226),.039,.105,.86,L%2?Bois:FColor(85,46,39,1));
    for(int L:{-1,1}){
     B(Porte+Rive*.122+Z*(L*.68),.034,.568,.071,Cuivre);
     B(Porte+Rive*.146+Y*(L*.443)+Z*(L*.68),.022,.039,.042,Nuit);
    }
    const FVector Oeil=Porte+Z*.226;
    A.Tige(Oeil+Rive*.108,Oeil+Rive*.18,.342,.31,Nuit,12);
    A.Tige(Oeil+Rive*.18,Oeil+Rive*.202,.242,.242,Gel?FColor(88,141,168,6):FColor(216,114,40,6),12);
    B(Oeil+Rive*.22,.024,.027,.254,Cuivre);
    B(Oeil+Rive*.22,.024,.254,.027,Cuivre);
    // Un losange de mise sur les Forges, trois tuyaux sur la Dérive.
    const FVector Insigne=Porte+Rive*.151-Z*.392;
    if(Gel){
     for(int J=-1;J<=1;++J){
      const FVector Note=Insigne+Y*(J*.107)-Z*.138;
      T(Note,Note+Z*(.265+.068*J),.033,Neige);
     }
    }else{
     A.Dalle(Insigne,(Y+Z)*.137,(Y-Z)*.137,X*.027,Laiton);
     A.Dalle(Insigne+Rive*.033,(Y+Z)*.078,(Y-Z)*.078,X*.012,Laque);
    }
    T(Porte+Rive*.12-Y*.422-Z*.176,Porte+Rive*.239-Y*.422-Z*.176,.06,Laiton);
    for(int J=-2;J<=2;++J){
     const FVector Baie=Loge-Y*1.045+X*(J*.741)+Z*1.59;
     B(Baie,.31,.042,.573,Nuit);
     const bool Veille=J==(S<0?1:-2);
     const FColor Verre=Gel?FColor(54,93,119,6):FColor(144,66,29,6);
     B(Baie-Y*.052,.251,.021,.467,J==S||J==2?Nuit:Verre);
     if(Veille){
      // Derrière la vitre, le guetteur se penche au bord du rideau.
      const FVector Profil=Baie-Y*.082-Rive*.072-Z*(S<0?.019:.128);
      A.Amande(Profil-Z*.091,Profil+Z*.211,.106,.008,0,Nuit,10);
      Peau(Profil-X*.139-Z*.359,Profil+X*.139-Z*.359,Profil+X*.073-Z*.064,Profil-X*.073-Z*.064,Nuit);
      T(Profil+Z*.034,Profil+Z*.015-Rive*.128,.031,Nuit);
      Peau(Profil+Z*.112-X*.119,Profil+Z*.112+X*.119,Profil+Z*.249+Rive*.106+X*.023,Profil+Z*.249+Rive*.106-X*.023,Nuit);
     }
     B(Baie-Y*.089,.026,.028,.496,Bois);
     B(Baie-Y*.094+Z*.08,.257,.037,.028,Bois);
     B(Baie-Y*.094-Z*.55,.36,.13,.046,Neige);
    }
    for(int D:{-1,1}){
     const FVector Coin=Loge+X*(D*1.97)-Y*1.08;
     T(Coin+Z*.53,Coin+Z*2.8,.114,Cuivre);
     T(Coin+Y*2.16+Z*.53,Coin+Y*2.16+Z*2.8,.114,Cuivre);
     const FVector Lisse=Loge+Y*(D*1.05)+Z*2.62;
     B(Lisse,2.13,.135,.119,Bois);
     // Les bourrelets de neige se tassent contre les patins.
     for(int Cote:{-1,1}){
      const FVector Butte=SolFoire(Loge.X+D*1.82,Loge.Y+Cote*.94)-Z*.41;
      A.Amande(Butte-X*D*.85+Z*.2,Butte+X*D*.69+Z*.17,.31,.34,0.,FColor(143,165,192,4),11);
      A.Amande(Butte-X*D*.23+Z*.23,Butte+X*D*.87+Z*.16,.22,.24,0.,Neige,9);
     }
    }
    if(Gel){
     const FVector Faite=Loge+Z*4.29;
     for(int D:{-1,1}){
      const FVector BordLoge=Loge+Y*(D*1.49)+Z*2.48;
      const FVector Pente=(Faite-BordLoge)*.5;
      A.Dalle((Faite+BordLoge)*.5,X*2.37,Pente,X.Cross(Pente).GetSafeNormal()*.127,Saphir);
      T(BordLoge-X*2.37,BordLoge+X*2.37,.13,Neige);
      for(int J=-3;J<=3;++J){
       const FVector Bec=BordLoge+X*(J*.62);
       T(Bec,Faite+X*(J*.62),.151,FColor(69,105,147,4));
       A.Tige(Bec-Z*(.38+.17*(J%2)),Bec,.008,.082,Neige,6);
      }
     }
     for(int D:{-1,1}){
      const FVector P=Faite+X*(D*2.39);
      T(P,P+X*(D*.51)+Z*.55,.135,Laiton);
      T(P,Faite,.155,FColor(118,154,187,4));
      const FVector Pignon=Loge+X*(D*1.973);
      A.Face(Pignon-Y*(D*1.43)+Z*2.5,Pignon+Z*4.26,Pignon+Y*(D*1.43)+Z*2.5,Nuit);
     }
    }else{
     const FVector Pinacle=Loge+Z*4.35;
     auto Pan=[&](double Angle,double U){
      return Pinacle+(X*(2.96*FMath::Cos(Angle))+Y*(1.88*FMath::Sin(Angle)))*U-Z*(2.52*U-.82*U*U);
     };
     for(int J=0;J<16;++J){
      const double U=J*PI/8.,V=(J+1)*PI/8.;
      for(int D=0;D<4;++D){
       const double Bas=D*.247+.012,Haut=Bas+.247;
       Peau(Pan(U,Bas),Pan(V,Bas),Pan(V,Haut),Pan(U,Haut),J%2?FColor(116,24,34,5):FColor(88,18,46,5));
      }
      T(Pan(U,1.),Pan(V,1.),.084,Laiton);
     }
     T(Pinacle-Z*.11,Pinacle+Z*1.04,.082,Cuivre);
     Peau(Pinacle+Z*.39,Pinacle+Z*1.02,Pinacle+Rive*1.21+Z*.86,Pinacle+Rive*.75+Z*.42,Laque);
    }
    const FVector Sommet=Loge-Rive*1.96-Y*1.08+Z*2.78;
    const FVector Attache=Autel+Rive*2.27+Z*3.26;
    auto Corde=[&](double U){return FMath::Lerp(Attache,Sommet,U)-Z*(2.36*U*(1.-U));};
    for(int J=0;J<10;++J){
     const FVector P=Corde(J*.1);
     T(P,Corde((J+1)*.1),.024,Nuit);
     if(J%2){
      T(P,P-Z*.19,.022,Cuivre);
      A.Amande(P-Z*.48,P-Z*.14,.115,.115,0.,Gel?Neige:Lampe,8);
     }
    }
   }
   // La piste fait le tour de chaque voiture et rejoint son escalier.
   for(int S:{-1,1}){
    auto Piste=[&](double J){return MzPisteLoges(S,Fin,J);};
    // Jalons courts sur la rive extérieure du virage.
    for(int Repere:{15,25}){
     const FVector Tangente=(Piste(Repere+.1)-Piste(Repere-.1)).GetSafeNormal();
     const FVector Exterieur=Tangente.Cross(Z)*S;
     const FVector Borne=Piste(Repere)+Exterieur*1.34;
     const FVector PiedJalon=SolFoire(Borne.X,Borne.Y)-Z*.26;
     const FVector TeteJalon=PiedJalon+Z*(Repere==25?.69:.57)+Exterieur*.08;
     T(PiedJalon,TeteJalon,.068,Bois);
     T(TeteJalon-Z*.26,TeteJalon,.084,Gel?Saphir:Laque);
     T(TeteJalon-Z*.16,TeteJalon-Z*.105,.088,Gel?Neige:Laiton);
     A.Amande(TeteJalon-Z*.02,TeteJalon+Z*.106,.117,.106,0.,Neige,7);
    }
    for(int J=0;J<=30;++J){
     const FVector Avant=(Piste(J+.1)-Piste(J-.1)).GetSafeNormal();
     const FVector Pied=Piste(J)+Avant.Cross(Z)*(J%2?.098:-.098);
     const FVector Travers=Avant.Cross(Z);
     auto SurNeige=[&](FVector P){
      const FVector2D Site=Zone.PlacePeuple+FVector2D(A.Origine+P);
      P.Z=Zone.HauteurSurface(Site.X,Site.Y)-A.Origine.Z+.006;
      return P;
     };
     // La pointe et le talon suivent séparément la triangulation fine.
     for(int Bout=0;Bout<2;++Bout){
      const FVector CentrePas=Pied+Avant*(Bout?.048:-.091);
      const FVector MilieuPas=SurNeige(CentrePas);
      auto Semelle=[&](int N){
       const double Angle=N*PI/5.;
       return SurNeige(CentrePas+Travers*((Bout?.073:.058)*FMath::Cos(Angle))+Avant*((Bout?.089:.043)*FMath::Sin(Angle)));
      };
      for(int L=0;L<10;++L)
       A.Face(MilieuPas,Semelle(L+1),Semelle(L),L<5?FColor(39,51,72,4):FColor(62,78,104,4));
     }
    }
   }
   // Un seul fanal mobile pour les trois étapes de la procession.
   UPointLightComponent* Veilleuse=nullptr;
   for(int I=0;I<Bordure->GetNumChildrenComponents();++I){
    auto* Enfant=Bordure->GetChildComponent(I);
    if(Enfant&&Enfant->ComponentHasTag(TEXT("MzVeilleuseFoire"))){
     Veilleuse=Cast<UPointLightComponent>(Enfant);
     break;
    }
   }
   if(!Veilleuse){
    Veilleuse=NewObject<UPointLightComponent>(Bordure->GetOwner());
    Veilleuse->ComponentTags.Add(FName(TEXT("MzVeilleuseFoire")));
    Veilleuse->SetupAttachment(Bordure);
    Veilleuse->SetMobility(EComponentMobility::Movable);
    Veilleuse->SetIntensityUnits(ELightUnits::Candelas);
    Veilleuse->SetAttenuationRadius(630.f);
    Veilleuse->SetCastShadows(false);
    Veilleuse->SetSourceRadius(56.f);
    Veilleuse->SetMaxDrawDistance(9200.f);
    Veilleuse->RegisterComponent();
   }
   Veilleuse->SetRelativeLocation((A.Origine+Autel-Y*3.26+Z*2.68)*100.);
   Veilleuse->SetIntensity(Gel?39.f:52.f);
   Veilleuse->SetLightColor(Gel?FLinearColor(.72f,.89f,1.f):FLinearColor(1.f,.58f,.29f));
   Veilleuse->SetVisibility(true);
   if(!Gel){
    const FVector Fut=SolFoire(0.,Fin+1.04)-Z*.174;
    AppuiFoire(Fut+Z*.46,FVector(.385,.385,.47));
   }
   const FVector Moyeu=Autel+Z*3.64;
   for(int S:{-1,1}){
    const FVector Pilier=Autel+X*(S*2.27);
    T(Pilier-Z*.57,Pilier+Z*3.69,.142,Bois);
    T(Pilier+Z*2.44,Moyeu+X*(S*1.15),.103,Cuivre);
    T(Pilier+Z*3.39,Pilier+Z*3.99,.309,Gel?Neige:Laiton);
    A.Tige(Pilier+Z*3.99,Pilier+Z*4.72,.4,.015,Gel?Saphir:Laque,8);
   }
   T(Autel-X*2.27+Z*3.64,Autel+X*2.27+Z*3.64,.161,Bois);
   A.Tige(Moyeu+Y*.11,Moyeu-Y*.05,1.27,1.27,Gel?Nuit:FColor(79,12,33,5),36);
   for(int J=0;J<12;++J){
    const double Angle=J*PI/6.;
    const FVector Rayon=X*FMath::Cos(Angle)+Z*FMath::Sin(Angle);
    const FVector Tangente=Z*FMath::Cos(Angle)-X*FMath::Sin(Angle);
    const FVector Repere=Moyeu-Y*.111+Rayon*.996;
    A.Dalle(Repere,Rayon*.256,Tangente*.225,Y*.052,J%2?(Gel?Saphir:Laque):Nuit);
    if(Gel){
     T(Repere-Rayon*.16-Y*.083,Repere+Rayon*(.34+.093*(J%3))-Y*.083,.088,Neige);
    }else{
     A.Dalle(Repere-Y*.075,(Rayon+Tangente)*.092,(Rayon-Tangente)*.092,Y*.03,Laiton);
    }
    T(Moyeu+Rayon*.39-Y*.09,Moyeu+Rayon*.75-Y*.09,.039,Laiton);
    T(Moyeu+Rayon*1.27,Moyeu+(Rayon*.8660254+Tangente*.5)*1.27,.078,Cuivre);
   }
   T(Moyeu-Y*.05,Moyeu-Y*.23,.438,Laiton);
   T(Moyeu-Y*.23,Moyeu-Y*.31,.36,Laque);
   A.Dalle(Moyeu-Y*.33,(X+Z)*.153,(X-Z)*.153,Y*.039,Os);
   for(int S:{-1,1})AppuiFoire(Autel+X*(S*2.27)+Z*1.82,FVector(.15,.15,2.18));
   for(int I=0;I<Palier;++I){
    const FVector AxeFoire=Y*(15.8+I*4.65);
    for(int S:{-1,1}){
     const FVector Rive=X*S;
     const FVector Mat=AxeFoire+Rive*5.45;
     const double H=Gel?6.35+I*.52:8.25+I*.93;
     T(SolFoire(Mat.X,Mat.Y)-Z*.47,Mat+Z*H,.21,Bois);
     const FVector BasMat=SolFoire(Mat.X,Mat.Y)-Z*.47;
     const FVector HautMat=Mat+Z*H;
     AppuiFoire((BasMat+HautMat)*.5,FVector(.21,.21,FMath::Max(.01,(HautMat.Z-BasMat.Z)*.5)));
     for(double NiveauLien:{.36,3.45,H-.29})
      T(Mat+Z*NiveauLien,Mat+Z*(NiveauLien+.22),.27,Cuivre);
     const FVector Ancrage=Mat+Z*H;
     const FVector Arriere=Ancrage+Y*(Gel?3.54:4.1)+Z*(Gel?.46:0.);
     T(Ancrage,Arriere,.149,Bois);
     T(Mat+Z*3.48,Arriere,.12,Bois);
     if(I+1<Palier)T(Arriere,Ancrage+Y*4.65+Z*(Gel?.52:.93),.148,Cuivre);
     if(Gel){
      // Une coque renversée. Les nervures se rejoignent à la quille.
      auto Courbe=[&](double U){
       return Mat-Rive*(5.45*U*U)+Z*(H+5.1*U-1.12*U*U);
      };
      T(Mat+Z*3.48,Courbe(.535),.115,Bois);
      for(int J=0;J<12;++J){
       const FVector P=Courbe(J/12.),Q=Courbe((J+1)/12.);
       T(P,Q,.211,Neige);
       T(P-Y*.17,Q-Y*.17,.085,Cuivre);
       const FVector Recul=Y*3.54+Z*.46;
       Peau(P,Q,Q+Recul,P+Recul,J%4?Saphir:Nuit);
       T(P+Recul,Q+Recul,.093,Neige);
       if(J%3==1){
        const FVector Bas=P-Z*(1.11+.27*J);
        T(P,Bas,.048,Cuivre);
        A.Tige(Bas,Bas+Z*(.81+.18*J),.14,.105,Laiton,10);
        T(Bas,Bas+Z*.16,.157,Nuit);
       }
      }
      if(S>0){
       const FVector P=Courbe(1.);
       A.Tige(P,P+Z*1.92,.32,.017,Neige,6);
       T(P+Z*.39,P+Z*.62,.29,Laiton);
      }
     }else{
      // Un dais suspendu en chaînette entre les deux mâts du tirage.
      const FVector Pointe=Mat+Z*H;
      A.Tige(Pointe,Pointe+Z*1.42,.37,.018,Laiton,6);
      auto Drap=[&](double U,double V){
       return Pointe-Rive*(U*5.45)+Y*(4.1*V)-Z*(2.41*U*(2.-U)+1.84*V*(1.-V));
      };
      T(Mat+Z*3.48,Drap(1.56/5.45,0.),.115,Bois);
      for(int J=0;J<8;++J){
       const double U=J/8.,V=(J+1)/8.;
       const FColor Ton=J%2?Laque:FColor(87,18,40,5);
       for(int D=0;D<4;++D)
        Peau(Drap(U,D*.25),Drap(V,D*.25),Drap(V,(D+1)*.25),Drap(U,(D+1)*.25),Ton);
       const FVector P=Drap(U,0.),Q=Drap(V,0.);
       T(P,Q,.072,Laiton);
       Peau(P,Q,Q-Z*.49+Rive*.19,P-Z*.49-Rive*.19,Ton);
       T(Drap(U,1.),Drap(V,1.),.093,Cuivre);
      }
      if(S>0){
       const FVector Pendule=Drap(1.,0.);
       T(Pendule,Pendule-Z*.76,.062,Cuivre);
       DeFoire(Pendule-Z*1.28,.55,I+1);
      }
     }
    }
   }
  }
  // Une première mise au seuil, deux autres à chaque agrandissement.
  // Les treize cartons suivent les marches, sans collision supplémentaire.
  const int Cases=FMath::Clamp(2*Palier-1,0,13);
  const int Melodie[12]={0,2,1,3,4,2,3,1,0,1,3,2};
  for(int J=1;J<=Cases;++J){
   const FVector SolCase=Y*(J*1.12-4.)+Z*((J<3?-1.04+J*.25:-.5)+.009);
   const FColor Passement=Gel?Neige:Laiton;
   if(Gel){
    // Portée bleue sur le bois, touches d’ivoire et dièses en ébène.
    B(SolCase,1.53,.53,.005,FColor(26,58,84,2));
    for(int S:{-1,1}){
     B(SolCase+X*S*1.19+Z*.009,.31,.508,.005,Neige);
     if(J%7!=3&&J%7!=0)B(SolCase+X*S*1.05+Y*.405+Z*.019,.184,.09,.005,Nuit);
    }
    if(J<13){
     for(int I=-2;I<=2;++I)B(SolCase+X*I*.28+Z*.01,.015,.532,.004,FColor(86,162,188,4));
     const FVector Note=SolCase+X*((Melodie[J-1]-2)*.28)-Y*.123+Z*.018;
     A.Tige(Note,Note+Z*.012,.162,.162,Laiton,10);
     B(Note+Y*.21+X*.135,.027,.247,.007,Laiton);
    }
   }else{
    // Piste de feutre. Les mises se lisent comme les faces des dés.
    B(SolCase,1.33,.54,.005,J%2?FColor(24,65,55,5):FColor(31,78,63,5));
    for(int S:{-1,1}){
     B(SolCase+X*S*1.256+Z*.009,.037,.54,.004,Laiton);
     A.Dalle(SolCase+X*S*.934+Z*.01,(X+Y)*.105,(X-Y)*.105,Z*.005,Laque);
    }
    if(J<13){
     const int Valeur=1+(J-1)%6;
     for(int I=0;I<Valeur;++I){
      const FVector Mise=SolCase+X*((I-(Valeur-1)*.5)*.246)+Z*.009;
      A.Tige(Mise,Mise+Z*.011,.096,.096,Os,9);
     }
    }
   }
   if(J==13){
    // Le dernier carton reste plein, scellé pour la Maison.
    B(SolCase+Z*.018,.62,.409,.012,Passement);
    B(SolCase+Z*.033,.556,.345,.006,Gel?Saphir:Laque);
    A.Dalle(SolCase+Z*.044,(X+Y)*.145,(X-Y)*.145,Z*.005,Os);
   }
  }
  for(int S:{-1,1}){
   // À l'ouverture de la tribune les marchands déposent les grandes
   // enseignes et allument les fanaux des deux passages latéraux.
   // La halle remplace le grand signal de son côté dès son ouverture.
   if(Palier>=4||(Palier>=2&&S==(Gel?1:-1))){
    for(int J=0;J<2;++J){
     const FVector Base=X*S*(J?7.89:2.91)-Y*1.42;
     const FVector Verre=Base+Z*(J?2.42:2.14);
     T(Base+Z*.78,Verre,.081,Bois);
     A.Tige(Verre-Z*.29,Verre-Z*.17,.13,.24,Cuivre,6);
     A.Tige(Verre-Z*.17,Verre+Z*.2,.216,.151,Gel?FColor(128,218,251,6):FColor(255,144,37,6),6);
     A.Tige(Verre+Z*.2,Verre+Z*.45,.293,.046,Gel?Neige:Laque,6);
    }
    continue;
   }
   // Deux mâts signalent les comptoirs depuis la route. Les charges
   // restent à l’extérieur des auvents, sans traverser la voie centrale.
   const FVector Exterieur=X*S;
   const FVector Mat=Exterieur*7.89+Y*.58;
   const FVector Tete=Mat+Z*(Gel?7.42:9.31);
   T(Mat+Z*1.2,Tete,.148,Bois);
   T(Mat+Z*4.1,Tete-Exterieur*1.53,.091,Cuivre);
   T(Tete+Exterieur*.26,Tete-Exterieur*1.53,.112,Laiton);
   if(!Gel){
    const FVector Traverse=Tete+Exterieur*2.94;
    T(Tete,Traverse,.137,Cuivre);
    T(Tete-Z*1.32,Tete+Exterieur*1.18,.099,Cuivre);
    const FVector CentreDe=Tete+Exterieur*1.65-Z*1.72;
    DeFoire(CentreDe,.91,S<0?5:2);
    for(int J:{-1,1}){
     const FVector Coin=CentreDe+X*J*.78;
     T(Coin+Z*.9,Coin+Z*1.72,.052,Nuit);
     T(Coin-Z*.98,Coin+Z*.98,.072,Laque);
    }
    B(CentreDe-Z*.96,1.04,1.,.068,Cuivre);
    A.Tenture(Traverse,Traverse-Z*2.13,-Exterieur*.31,-Y*.25,Laque,7);
   }else{
    // Une portée de tuyaux en éventail reprend le petit positif des artisans.
    const FVector Socle=Mat+Z*5.19+Exterieur*1.19;
    B(Socle,1.29,.41,.16,Bois);
    T(Mat+Z*3.22,Socle+Exterieur*.97,.131,Cuivre);
    T(Socle-Exterieur*1.23-Y*.41,Socle+Exterieur*1.23-Y*.41,.082,Neige);
    for(int J=-2;J<=2;++J){
     const FVector Pied=Socle+Exterieur*(J*.435);
     const FVector Bec=Pied+Z*(4.88-.88*FMath::Abs(J))+Exterieur*(J*.33);
     const FVector Direction=(Bec-Pied).GetSafeNormal();
     A.Tige(Pied,Bec,.182,.229,Laiton,9);
     A.Tige(Bec-Direction*.57,Bec-Direction*.23,.241,.25,Saphir,9);
     A.Tige(Bec-Direction*.23,Bec,.269,.296,Neige,9);
     A.Tige(Bec,Bec+Direction*.037,.193,.193,Nuit,9);
    }
   }
  }
 }
 void Nord(const FString& Lieu,int Rang)
 {
  const bool Gel=K==TEXT("Glace");
  const FColor Jade(77,201,159),Lave(240,65,8,4),Laque(154,27,24),Laiton(237,171,63);
  const FColor Saphir(32,75,144),Neige(206,231,234),Feutre(28,100,74);
  auto Radial=[&](double U){return X*FMath::Cos(U)+Y*FMath::Sin(U);};
  auto Cloche=[&](FVector C,double R){
   A.Tige(C,C+Z*R*.17,R,R,Laiton,20);
   A.Tige(C+Z*R*.17,C+Z*R*.48,R,.66*R,Cuivre,20);
   A.Tige(C+Z*R*.48,C+Z*R*1.24,.66*R,.49*R,Cuivre,20);
   A.Tige(C+Z*R*1.24,C+Z*R*1.48,.51*R,.18*R,Laiton,20);
   T(C+Z*R*1.41,C+Z*R*1.85,R*.13,Nuit);
   T(C,C-Z*R*.42,R*.068,Nuit);
   A.Amande(C-Z*R*.67,C-Z*R*.27,R*.22,R*.22,0,Laiton,10);
  };
  auto Ogive=[&](FVector P,double L,double H){
   for(int S:{-1,1}){
    FVector Pied=P+X*S*L;
    T(Pied-Z*3.,Pied+Z*H,.47,Mur);
    B(Pied+Z*H,.74,.72,.32,Toit);
    FVector V=Pied+Z*H;
    for(int J=1;J<=7;++J){
     double U=J/7.;
     FVector W=P+X*S*L*(1.-U*U)+Z*(H+L*1.38*U);
     T(V,W,.49,J%2?Mur:Toit);
     V=W;
    }
   }
  };
  auto Etal=[&](FVector P,double Largeur){
   if(Lieu==TEXT("MAR")){
    // Une façade de bordages sous la coque, de madriers sous le feutre.
    // Le relief reste en retrait du nez du comptoir et de ses montants.
    B(P+Z*.33,Largeur,1.287,.83,FColor(48,30,34,1));
    const FColor Brun(101,51,31,1),Fauve(132,73,41,1);
    const FColor Bleu(43,72,89,1),Marine(30,54,74,1);
    const FVector Face=P-Y*1.307;
    if(Gel){
     for(int J=0;J<6;++J){
      const FVector Latte=Face+Z*(-.352+.27*J);
      B(Latte,Largeur,.019,.129,J%2?Bleu:Marine);
     }
    }else{
     const int N=FMath::CeilToInt(Largeur*4.);
     const double PasBois=Largeur/N;
     for(int J=0;J<N;++J){
      const FVector Latte=Face+X*((2*J+1)*PasBois-Largeur)+Z*.33;
      B(Latte,PasBois-.009,.019,.82,(J%3==1)?Fauve:Brun);
     }
    }
    for(int S:{-1,1}){
     const FVector Attache=Face+X*(S*(Largeur-.42))-Y*.039;
     B(Attache+Z*.35,.066,.017,.78,Gel?Nuit:Cuivre);
     for(double H:{.13,.91})T(Attache+Z*H,Attache+Z*H-Y*.035,.041,Gel?Neige:Laiton);
    }
    B(Face+Z*1.069-Y*.032,Largeur,.025,.044,Gel?FColor(85,142,164,2):FColor(62,31,28,1));
   }else B(P+Z*.33,Largeur,1.3,.83,Bois);
   B(P+Z*1.22,Largeur+.14,1.39,.11,Gel?Neige:Feutre);
   for(int S:{-1,1})T(P+X*S*Largeur-Z*2.,P+X*S*Largeur+Z*4.8,.18,Mur);
   if(Lieu!=TEXT("MAR")){
    for(int J=-4;J<4;++J){
     const FVector Q=P+X*(J*Largeur*.25);
     A.Tenture(Q+Y*1.4+Z*4.91,Q-Y*2.1+Z*3.9,X*Largeur*.25,Z*.44,J%2?Os:Bord,6);
    }
   }else if(Gel){
    // Coques retournées. Deux pans de bardeaux recouvrent les membrures.
    const FColor ArdoiseBleue(32,65,94,2),VerreBleu(76,142,166,4);
    auto Coque=[&](int I,int J){
     const double U=I/4.,V=J/3.;
     return P+X*(Largeur+.24)*U+Y*(V*1.93-.31)+Z*(5.62-1.48*V*V+.63*U*U);
    };
    for(int I=-4;I<=4;++I){
     for(int J=-3;J<3;++J){
      const FVector V=Coque(I,J),W=Coque(I,J+1);
      if(I!=4)A.Panneau(V,Coque(I+1,J),Coque(I+1,J+1),W,J==-3||J==2?VerreBleu:ArdoiseBleue);
      if(I%2==0)T(V,W,.072,I==4||I==-4?Laiton:Neige);
     }
     if(I==4)continue;
     T(Coque(I,0),Coque(I+1,0),.14,Neige);
     for(int C:{-3,3})T(Coque(I,C),Coque(I+1,C),.088,Neige);
     const FVector Dent=Coque(I,-3);
     A.Tige(Dent-Z*(I%2?.32:.56),Dent,.012,.10,VerreBleu,6);
    }
    for(int S:{-1,1}){
     const FVector Sommet=Coque(S*4,0);
     T(P+X*S*Largeur+Z*4.62,Sommet,.14,Bois);
     T(Sommet,Sommet+X*S*.41+Z*.58,.095,Cuivre);
    }
   }else{
    // Deux verts voisins de la foire, galon de cuivre et lambrequins de suie.
    const FColor Pin(27,76,62,5),Sapin(32,86,68,5),Vin(89,22,36,5);
    for(int J=-4;J<4;++J){
     const FVector Q=P+X*(J*Largeur*.25),Large=X*Largeur*.25;
     const FVector Ourlet=Q-Y*2.1+Z*3.9;
     A.Tenture(Q+Y*1.4+Z*4.91,Ourlet,Large,Z*.44,J%2?Pin:Sapin,6);
     T(Ourlet,Ourlet+Large,.083,Laiton);
     if(J%2==0)A.Tenture(Q+Y*1.4+Z*4.935,Ourlet+Z*.025,X*.061,Z*.44,Cuivre,6);
     const FVector Pointe=Ourlet+Large*.5-Z*(J==-1||J==0?.78:.5);
     A.Panneau(Ourlet,Ourlet+Large,Pointe+Large*.17,Pointe-Large*.17,Vin);
     T(Pointe-Large*.17,Pointe+Large*.17,.044,Laiton);
    }
    for(int S:{-1,1}){
     const FVector Appui=P+X*S*Largeur;
     T(Appui+Z*3.02,Appui-Y*2.1+Z*3.9,.105,Cuivre);
     T(Appui+Z*4.8,Appui+Y*1.4+Z*4.91,.095,Bois);
    }
   }
   if(Lieu==TEXT("MAR")){
    for(int S:{-1,1}){
     const FVector Crochet=P+X*S*(Largeur-.33)-Y*1.59;
     // Capuchon et embase de métal, lumière limitée à la fenêtre du fanal.
     const FVector Verre=Crochet+Z*2.86;
     T(Verre+Z*.47,Crochet+Z*(Gel?5.36:4.41),.034,Cuivre);
     A.Tige(Verre-Z*.25,Verre+Z*.24,.14,.19,Gel?FColor(134,201,218,4):FColor(240,152,62,4),6);
     A.Tige(Verre+Z*.24,Verre+Z*.51,.29,.064,Nuit,6);
     A.Tige(Verre-Z*.36,Verre-Z*.25,.076,.2,Cuivre,6);
     for(int D:{-1,1})T(Verre+X*D*.14-Z*.25,Verre+X*D*.18+Z*.24,.02,Cuivre);
    }
   }
   T(P-X*Largeur+Z*4.66,P+X*Largeur+Z*4.66,.16,Bois);
  };
  if(Rang==1){
   // Le chemin relie le seuil au cœur du quartier.
   const bool Puits=Lieu==TEXT("DON"),Foire=Lieu==TEXT("MAR");
   const FColor Pavement=Puits?(Gel?Jade:Mur):Foire?Bois:Gel?Toit:Mur;
   for(int J=0;J<14;++J){
    const FVector Q=Y*(J*1.12-4.);
    B(Q-Z*(J<3?1.83-J*.25:1.29),1.86,.548,.79,J%5?Pavement:Cuivre);
    for(int S:{-1,1}){
     B(Q+X*S*2.04-Z*(J<3?1.72-J*.25:1.18),.17,.552,.76,J%3?Nuit:Os);
     if(J==7||J==12){
      const FVector V=Q+X*S*2.46;
      T(V-Z*2.,V+Z*.68,.19,Bois);
      Lanterne(V+Z*1.22);
     }
    }
   }
  }
  if(Rang==6){
   // Escalier de service en bois, dominos ou glace sablée.
   const bool Edit=Lieu==TEXT("DON"),Lot=Lieu==TEXT("MAR");
   const double Pas=Lot?.22:Edit?.27:.245;
   const int Nb=Lot?21:Edit?26:24;
   const double H=Pas*Nb-.6;
   for(int J=0;J<=Nb;++J){
    const FVector Q=Y*((J-Nb)*.41)+Z*(J*Pas-.6);
    if(Lot){
     // Planches de mélèze ou ardoise bleue, nez de marche rapporté.
     const FColor Marche=Gel?(J%3?FColor(32,67,87,1):FColor(39,80,96,1)):Bois;
     B(Q,1.65,.212,.13,Marche);
     B(Q-Y*.209+Z*.102,1.655,.019,.019,Gel?FColor(132,177,182,1):Cuivre);
     if(J%7==0)B(Q-Y*.215+Z*.052,.89,.009,.015,Gel?Neige:Laiton);
    }else B(Q,1.65,.212,.13,Edit?(J%2?Nuit:Os):Gel?Toit:Bois);
    if(Edit&&J%2==0)for(int S:{-1,1})T(Q+X*S*.8+Z*.13,Q+X*S*.8+Z*.147,.13,Nuit);
    if(J%5==0)for(int S:{-1,1})T(Q+X*S*1.52-Z*(J*Pas+1.),Q+X*S*1.52+Z*.97,.086,Cuivre);
   }
   for(int S:{-1,1}){
    const FVector Q=X*S*1.52-Y*Nb*.41;
    T(Q-Z*.83,X*S*1.52+Z*(H-.23),.18,Bois);
    T(Q+Z*.43,X*S*1.52+Z*(H+1.03),.085,Laiton);
    for(int D:{-1,1}){
     const FVector P=X*S*2.87+Y*(3.65+D*2.94);
     T(P-Z*2.,P+Z*(H+2.25),.23,Mur);
     if(!Lot)Lanterne(P+Z*(H+2.31));
    }
   }
   B(Y*3.65+Z*H,3.12,3.49,.155,Gel?Toit:Mur);
   if(Lot){
    // Les petites incrustations suivent le bord des contremarches,
    // en dehors de la ligne de marche. Le septième pas rappelle le tirage.
    for(int J=1;J<=Nb;++J){
     const FVector Q=Y*((J-Nb)*.41-.221)+Z*(J*Pas-.6);
     for(int S:{-1,1}){
      const FVector Bordure=Q+X*S*1.19;
      if(Gel){
       for(int Cran=-1;Cran<=1;++Cran)
        B(Bordure+X*Cran*.109,.034,.012,.036+.019*((J+Cran+1)%3),FColor(90,202,249,6));
      }else{
       B(Bordure,.185,.012,.036,Laiton);

       for(int Cran=0;Cran<=J%3;++Cran)T(Bordure+X*(Cran-.5*(J%3))*.112-Y*.014,Bordure+X*(Cran-.5*(J%3))*.112-Y*.026,.029,Laque);
      }
      if(J%7==0)B(Bordure-X*S*.32,.102,.012,.072,Gel?Saphir:Laque);
     }
    }
    for(int S:{-1,1}){
     const FVector Pied=X*S*1.52-Y*Nb*.41;
     for(int J:{0,10,20}){
      const FVector Fanal=Pied+Y*(J*.41)+Z*(J*Pas+.46);
      T(Fanal,Fanal+Z*.17,.122,Cuivre);
      A.Tige(Fanal+Z*.17,Fanal+Z*.51,.158,.113,Gel?FColor(115,204,239,6):FColor(255,137,52,6),6);
      A.Tige(Fanal+Z*.51,Fanal+Z*.65,.197,.046,Gel?Neige:Laque,6);
     }
    }
    // Au sixième rang, le toit annonce le métier visible sur le balcon.
    const FVector Cime=Y*4.27+Z*(H+5.31);
    for(int S:{-1,1})for(int D:{-1,1}){
     const FVector Poteau=X*S*2.87+Y*(3.65+D*2.94);
     const FVector Tete=Poteau+Z*(H+5.31);
     T(Poteau+Z*(H+2.19),Tete,.158,Bois);
     const FVector Console=Poteau+Z*(H+3.45);
     const FVector Crochet=Console+X*S*.89;
     T(Console,Crochet+X*S*.14,.116,Cuivre);
     T(Console-Z*.74,Crochet-X*S*.27,.082,Bois);
     Lanterne(Crochet-Z*1.14);
     T(Poteau+Z*(H+2.14),Poteau+Z*(H+2.37),.247,Laiton);
     T(Tete-Z*1.3,Tete-X*S*1.24,.14,Cuivre);
     T(Tete,Tete-X*S*2.87,.16,Bois);
     T(Tete,Tete-Y*D*2.94,.17,Bois);
    }
    if(Gel){
     // Toiture en ailes de glace relevées au vent, doublée de nervures.
     for(int S:{-1,1}){
      auto Aile=[&](int J,int D){
       const double U=J/8.;
       return Cime+X*S*U*4.43+Y*(D*(3.89-.94*U)-.62)+Z*(.21+4.42*U*U*U+.56*D*U);
      };
      for(int J=0;J<8;++J){
       const FVector P=Aile(J,-1),Q=Aile(J+1,-1);
       A.Panneau(P,Q,Aile(J+1,1),Aile(J,1),J%2?Saphir:FColor(58,137,184,4));
       T(P,Q,.142,Neige);
       T(P,Aile(J,1),.081,Cuivre);
       if(J%2)A.Tige(P-Z*(.44+.061*J),P,.022,.126,Neige,7);
      }
      T(Aile(8,-1),Aile(8,1),.17,Laiton);
      for(int D:{-1,1}){
       const FVector Ancre=X*S*2.87+Y*(3.65+D*2.94)+Z*(H+5.31);
       T(Ancre,Aile(7,D),.133,Saphir);
       T(Ancre,Aile(5,D),.142,Bois);
       T(Aile(8,D),Aile(8,D)+Z*1.63,.095,Cuivre);
       A.Tige(Aile(8,D)+Z*1.13,Aile(8,D)+Z*2.18,.32,.018,Neige,8);
      }
      T(Aile(5,-1),X*S*2.87+Y*.71+Z*(H+4.12),.18,Nuit);
     }
    }else{
     T(Cime-Z*.12,Cime+Z*2.21,.39,Bois);
     // Lanterne octogonale à persiennes au-dessus du comptoir des mises.
     for(int I=0;I<8;++I){
      const FVector U=Radial((I+.5)*PI/4.),V=Radial((I+1.5)*PI/4.);
      const FVector Pied=Cime+U*4.44,Epaule=Cime+U*1.92+Z*2.2;
      A.Panneau(Pied,Cime+V*4.44,Cime+V*1.92+Z*2.2,Epaule,I%2?Laque:FColor(89,15,29,5));
      T(Pied,Epaule,.115,Laiton);
      T(Pied,Cime+U*1.4,.134,Bois);
      T(Pied+Z*.22,Cime+V*4.44+Z*.22,.091,Laiton);
      T(Pied,Cime+V*4.44,.135,Cuivre);
      T(Epaule,Epaule+Z*2.85,.12,Nuit);
      A.Panneau(Epaule,Cime+V*1.92+Z*2.2,Cime+V*1.92+Z*4.81,Epaule+Z*2.61,FColor(246,134,49,6));
      T(Epaule+Z*1.42,Cime+V*1.92+Z*3.62,.088,Cuivre);
      const FVector Pointe=Cime+Z*7.35;
      A.Panneau(Epaule+Z*2.61,Cime+V*1.92+Z*4.81,Pointe+V*.16,Pointe+U*.16,Laque);
      T(Epaule+Z*2.61,Pointe,.086,Laiton);
     }
    }
    const FVector Comptoir=Y*5.1+Z*(H+.14);
    Etal(Comptoir,2.56);
    const FVector Plateau=Comptoir+Z*1.33;
    // Le revers du comptoir porte le même compte que le chemin.
    // Douze marques autour du treizième lot réservé à la Maison.
    const FVector Dossier=Plateau+Y*.91;
    for(int Cote:{-1,1}){
     const FVector Base=Dossier+X*Cote*2.18;
     T(Base-Z*.17,Base+Z*1.19,.094,Bois);
     T(Base+Z*1.12,Dossier+X*Cote*1.69+Z*.52,.068,Cuivre);
    }
    if(Gel){
     // Une rose de glace cerclée de plomb entre les deux jeux de tuyaux.
     const FVector Coeur=Dossier+Z*2.04;
     auto Rayon=[this](double Angle){return X*FMath::Sin(Angle)+Z*FMath::Cos(Angle);};
     for(int J=0;J<12;++J){
      const double Angle=PI*J/6.;
      const FVector U=Rayon(Angle),V=Rayon(Angle+PI/6.),W=Rayon(Angle+PI/12.);
      const FVector P=Coeur+U*.78,Q=Coeur+V*.78,R=Coeur+W*.98;
      T(P,Q,.045,Neige);
      T(P,R,.043,Neige);
      T(Q,R,.043,Neige);
      if(J%2)T(Coeur+U*.24,P,.042,FColor(160,220,237,6));
      const FVector Arete=Coeur+W*.55-Y*.083;
      const FColor Verre=J%2?FColor(56,148,181,4):FColor(101,206,226,6);
      A.Face(P,Q,Arete,Verre);
      A.Face(Q,P,Arete,Verre);
     }
     A.Tige(Coeur+Y*.063,Coeur-Y*.073,.29,.29,Laiton,12);
     A.Tige(Coeur-Y*.073,Coeur-Y*.094,.232,.232,Nuit,12);
     A.Dalle(Coeur-Y*.106,(X+Z)*.094,(Z-X)*.094,Y*.016,FColor(168,223,255,6));
     for(int Cote:{-1,1})T(Dossier+X*Cote*1.42,Coeur+Rayon(Cote*PI/3.)*.78,.065,Saphir);
    }else{
     // Treize lames de laiton et de laque sur le pivot du boulier.
     const FVector Centre=Dossier+Z*.18;
     for(int J=-6;J<=6;++J){
      const double Angle=J*PI/14.;
      const FVector U=X*FMath::Sin(Angle)+Z*FMath::Cos(Angle);
      const FVector V=X*FMath::Cos(Angle)-Z*FMath::Sin(Angle);
      const FVector Pointe=Centre+U*(J%2?1.94:2.14);
      const FVector Pied=Centre+U*.38;
      const FColor Ton=J%2?FColor(102,19,41,5):Laque;
      const FVector L=Pointe-V*.18,R=Pointe+V*.18;
      A.Panneau(Pied-V*.034,L,R,Pied+V*.034,Ton);
      A.Panneau(Pied+V*.034,R,L,Pied-V*.034,Ton);
      T(Pied-V*.034,L,.025,Cuivre);
      T(L,R,.047,Laiton);
      const FVector Clou=Pointe-U*.21-Y*.027;
      if(J)A.Dalle(Clou,U*.082,V*.029,Y*.018,Nuit);
      else A.Dalle(Clou,(X+Z)*.078,(Z-X)*.078,Y*.024,Laiton);
     }
     T(Dossier-X*2.18,Dossier+X*2.18,.112,Bois);
    }
    if(Gel){
     // Le positif du balcon compte treize tuyaux. Les deux ailes
     // descendent vers le carton muet et sa marque sans perforation.
     B(Plateau+Z*.141,1.94,.41,.141,Bois);
     // Le sommier sombre sépare les touches du rebord enneigé.
     B(Plateau-Y*.672+Z*.078,1.568,.367,.082,Nuit);
     for(int J=-6;J<=6;++J){
      const FVector Pied=Plateau+X*(J*.279)+Z*.282;
      const FVector Bec=Pied+Z*(.68+.245*FMath::Abs(J));
      A.Tige(Pied,Bec,.105,.128,Laiton,12);
      A.Tige(Bec-Z*.24,Bec-Z*.091,.132,.136,Saphir,12);
      A.Tige(Bec-Z*.091,Bec,.139,.153,Neige,12);
      A.Tige(Pied+Z*.13,Pied+Z*.188,.126,.126,FColor(254,165,57,6),12);
      B(Pied+Z*.26-Y*.113,.061,.012,.044,Nuit);
      B(Plateau+X*(J*.226)-Y*.692+Z*(J==2?.182:.218),.099,.276,.058,Os);
      if(J%3)B(Plateau+X*(J*.226+.11)-Y*.581+Z*.308,.048,.171,.058,Nuit);
     }
    }else{
     // Les trois dés totalisent treize. Les deux feutres voisins
     // distinguent à peine les deux tables de mise sous la brume.
     for(int S:{-1,1}){
      B(Plateau+X*S*1.124,.987,.78,.042,S<0?Feutre:FColor(33,107,78));
      DeFoire(Plateau+X*S*1.24+Z*.471,.387,S<0?6:4);
     }
     DeFoire(Plateau+Z*.57,.57,3);
     // Cornières de cuivre sur les trois dés de la Maison.
     for(int J=-1;J<=1;++J){
      const double R=J?.387:.57;
      const FVector Face=Plateau+X*(J*1.24)+Z*(J?.471:.57)-Y*R;
      for(int D:{-1,1})for(int Cote:{-1,1}){
       const FVector Coin=Face+X*(D*R)+Z*(Cote*R);
       T(Coin,Coin-X*(D*R*.28),.023,Cuivre);
       T(Coin,Coin-Z*(Cote*R*.28),.023,Cuivre);
       T(Coin,Coin+Y*(R*.33),.023,Cuivre);
      }
     }
     for(int J=-2;J<=2;++J){
      const FVector Jeton=Plateau+X*(J*.31+(J<0?-.22:.25))-Y*1.03;
      for(int I=0;I<=3+J;++I)
       A.Tige(Jeton+Z*(I*.056),Jeton+Z*(I*.056+.054),.136,.136,I%2?Laque:Laiton,12);
     }
    }
    const FVector Sceau=Comptoir-Y*1.39+Z*.65;
    B(Sceau,.379,.048,.461,Laiton);
    B(Sceau-Y*.053,.326,.026,.408,Gel?Saphir:Laque);
    // Le dernier billet est intact. À côté, les mises déjà poinçonnées.
    for(int J=-1;J<=1;++J){
     const FVector Billet=Sceau+X*(J*.625)-Y*.097+Z*(J?(.14-.103*FMath::Abs(J)):0.);
     B(Billet,.207,.024,.29,J?FColor(198,154,91):Os);
     B(Billet+Z*.228-Y*.028,.207,.01,.028,Gel?Saphir:Laque);
     T(Billet+Z*.248-Y*.04,Billet+Z*.248-Y*.083,.039,Laiton);
     if(!J){
      // Une pince en losange maintient intact le billet de la Maison.
      const FVector Pince=Billet+Z*.19-Y*.059;
      A.Dalle(Pince,(X+Z)*.074,(Z-X)*.074,Y*.012,Nuit);
      A.Dalle(Pince-Y*.016,(X+Z)*.051,(Z-X)*.051,Y*.012,Laiton);
      continue;
     }
     if(Gel){
      // Sur les billets de la Dérive, une portée et deux notes en miroir.
      for(int Ligne=-2;Ligne<=2;++Ligne)
       B(Billet+Z*(Ligne*.061)-Y*.03,.178,.006,.005,Saphir);
      for(int Note:{-1,1}){
       const FVector Son=Billet+X*Note*.081+Z*(J*Note*.061-.061)-Y*.043;
       T(Son,Son-Y*.013,.036,Nuit);
       B(Son+X*.03+Z*.079,.007,.009,.08,Nuit);
      }
      continue;
     }
     for(int Cran=0;Cran<3;++Cran){
      const FVector Trou=Billet+X*((Cran+J)%2?.092:-.092)+Z*(.11-.138*Cran);
      T(Trou-Y*.026,Trou-Y*.031,.044,Nuit);
     }
    }
   }
   else if(Edit)Hampe(X*2.+Y*5.+Z*H,5.);
   else Cloche(Y*4.8+Z*(H+1.12),1.44);
   return;
  }

 if(Lieu==TEXT("CIT")){
  if(Rang==1){
   if(Gel){
    Charpente(Z*4.36,4.8,1.54);
    for(int S:{-1,1})for(int J=0;J<20;++J){
     const FVector V=X*S*(J+.5)*.23-Y*1.83+Z*(6.9-J*.125);
     T(V,V-Y*.16,.087,Laiton);
    }
   }else{
    T(-X*4.+Z*5.,X*4.+Z*3.5,.38,Bois);
    Cloche(X*2.72+Z*2.3,.76);
   }
   for(int S:{-1,1}){
    T(X*S*3.-Z*2.,X*S*3.+Z*(Gel?4.9:S>0?3.8:5.),.38,Bois);
    Lanterne(X*S*3.-Y*.6+Z*2.75);
   }
   if(Gel)for(int J=0;J<12;++J){
    const FVector Q=X*(J%2?.17:-.17)+Y*(J*.7-3.)-Z*.47;
    T(Q-Z*.38,Q,.118,Nuit);
    for(int I=-1;I<=1;++I)T(Q+X*I*.096+Y*.15-Z*.38,Q+X*I*.096+Y*.15,.043,Nuit);
   }
  }else if(Rang==2){
   if(Gel){
    for(int I=-1;I<=1;++I)Ogive(Y*I*3.,3.5,4.);
    Charpente(Z*8.,4.85,4.);
    for(int I=-3;I<=3;++I)Lanterne(X*I-Y*3.+Z*3.);
   }else{
    for(int I=-1;I<=1;++I){
     const FVector C=X*I*3.;
     A.Tige(C-Z*2.,C+Z*2.6,1.47,1.35,Mur,12);
     T(C+Z*2.6,C+Z*2.73,1.19,Lave);
     T(C-Y*1.55+Z*.94,C+Z*4.,.12,Cuivre);
    }
   }
  }else if(Rang==4){
   if(Gel){
    for(int J=0;J<3;++J)Ogive(Y*(J*3.-3.),5.,8.);
    Charpente(Z*14.9,6.,4.2);
    A.Roue(Z*9.-Y*3.25,X,Z,3.27,Os,Laiton);
    for(int J=0;J<8;++J){
     const FVector V=X*FMath::Sin(J*PI/4.)+Z*FMath::Cos(J*PI/4.);
     A.Amande(Z*9.-Y*3.23+V*.4,Z*9.-Y*3.23+V*2.98,.54,.29,J,J%2?Lampe:Saphir);
    }
    Cloche(-Y*3.+Z*3.71,1.3);
   }else{
    for(int S:{-1,1})for(int D:{-1,1}){
     const FVector V=X*S*6.4+Y*D*2.;
     T(V-Z*2.,V+Z*15.,.48,Nuit);
     T(V+Z*6.,V-X*S*4.+Z*15.,.36,Bois);
    }
    B(Z*15.,7.62,2.64,.56,Bois);
    Cloche(Z*4.94,5.61);
    // Le métal tombe d'une poche inclinée dans une rigole jusqu'au moule.
    const FVector Q=X*7.-Y*4.;
    A.Tige(Q+Z*5.,Q-X*2.+Z*8.,1.74,2.18,Bois,14);
    T(Q-X*2.+Z*8.,Q-X*2.+Z*8.17,1.95,Lave);
    for(int C:{-1,1}){
     T(Q+Y*C*2.-Z,Q+Y*C*2.+Z*10.,.23,Bois);
     T(Q+Y*C*2.+Z*6.,Q+Z*6.,.17,Cuivre);
    }
    const FVector Jet=Q-X*3.87;
    T(Q-X*2.+Z*8.16,Jet+Z*7.67,.48,Lampe);
    T(Jet+Z*7.67,Jet-X*.72+Z*.48,.38,Lave);
    for(int J=0;J<6;++J){
     const FVector R=Jet-X*(.72+J*1.32);
     B(R-Z*.5,.69,.71,.84,Nuit);
     B(R+Z*.38,.68,.47,.076,Lampe);
    }
    T(Jet-X*7.51-Z,Jet-X*7.51+Z*.38,1.44,Bois);
    T(Jet-X*7.51+Z*.38,Jet-X*7.51+Z*.51,1.19,Lave);
    T(-Y*5.61+Z*5.,X*1.22-Y*3.77+Z*7.66,.16,Nuit);
    T(X*1.22-Y*3.77+Z*7.66,-Y*3.45+Z*9.15,.16,Nuit);
   }
  }else if(Rang==5){
   if(Gel){
    for(int J=-2;J<=2;++J){
     const FVector V=Y*J*3.5;
     Ogive(V,2.81,4.);
     A.Tenture(V-X*2.2+Z*5.,V-X*2.2+Z*1.,X*.84,Y*.3,Saphir);
    }
    Charpente(Z*7.6,3.6,9.);
   }else{
    for(int J=-1;J<=1;++J){
     const FVector Q=Y*J*4.;
     T(Q-Z*2.,Q+Z*(7.+J*3.),.76,Mur);
     T(Q+Z*(7.+J*3.),Q+X*4.+Z*(10.+J*3.),.49,Bois);
     T(Q+X*4.+Z*(10.+J*3.),Q+X*4.+Z*4.,.12,Cuivre);
     Cloche(Q+X*4.+Z*1.68,1.31);
    }
   }
  }else if(Rang==7){
   if(Gel){
    for(int S:{-1,1}){
     const FVector P=X*S*5.;
     B(P+Z*7.,2.91,2.73,9.,Mur);
     B(P+Z*16.,3.27,3.18,.55,Os);
     for(int J=-1;J<=1;++J)B(P+X*J*1.33-Y*2.8+Z*11.9,.33,.16,2.83,Lampe);
     A.Tige(P+Z*16.,P+Z*29.,4.4,.11,Toit,4);
     T(P+Z*28.,P+Z*32.,.19,Laiton);
     T(P-X*1.34+Z*30.5,P+X*1.34+Z*30.5,.17,Laiton);
    }
    Ogive(FVector::ZeroVector,4.,13.);
   }else{
    for(int I=-2;I<=2;++I){
     const FVector P=X*I*3.78;
     const double H=20.-FMath::Abs(I)*3.;
     A.Tige(P-Z*2.,P+Z*H,2.2,1.38,Mur,10);
     for(int J=1;J<4;++J)T(P+Z*(H-J*2.),P+Z*(H-J*2.+.38),1.66,Cuivre);
     for(int J=-1;J<=1;++J)A.Amande(P+X*J*.61+Z*H,P+X*J*1.24+Z*(H+5.-J*J*1.83),.89,.74,J,J?Lave:FColor(255,142,26,4));
    }
   }
  }
  return;
 }

 if(Lieu==TEXT("DON")){
  const FColor Ton=Gel?Jade:Lave;
  if(Rang==1){
   for(int S:{-1,1}){
    const FVector P=X*S*4.34;
    T(P-Z*2.,P+Z*6.,.37,Laque);
    T(P+Z*4.5,P+Z*4.86,.44,Ton);
    Lanterne(P+X*S*1.26+Z*4.27);
    T(P+X*S*1.63+Z*5.86,P+X*S*2.86+Z*(Gel?6.41:4.78),.3,Nuit);
   }
   if(Gel){
    B(Z*6.13,6.21,.48,.33,Nuit);
    B(Z*5.26,6.,.31,.16,Ton);
   }else for(int S:{-1,1}){
    B(X*S*5.23+Z*6.13,1.72,.48,.33,Nuit);
    B(X*S*5.23+Z*5.26,1.48,.31,.16,Ton);
    A.Amande(X*S*5.+Z*6.3,X*S*5.7+Z*9.1,.8,.68,0,Lave);
   }
  }else if(Rang==2||Rang==5){
   for(int I=0;I<9;++I){
    const FVector C=X*FMath::Sin((I-4)*.36)*4.7+Y*FMath::Cos((I-4)*.36)*4.7;
    const double H=Gel?(Rang==5?3.18:1.77)+(4-FMath::Abs(I-4))*.37:.37;
    B(C+Z*(H*.5-.81), .68,.47,H*.5+.81,Gel?Jade:Mur);
    for(int J=0;J<3;++J){
     if(Gel)B(C-Y*.48+Z*(H-1.32+J*.38),.28+.09*((J+I)%3),.09,.089,Nuit);
     else B(C+X*(J-1)*.45+Z*(H-.11),.11,.47,.14,Rang==5?Lave:Cuivre);
    }
    if(Gel&&Rang==5)T(C+Z*(H-1.),C+Z*(H+.48),.43,Laiton);
    if(!Gel&&Rang==5)A.Amande(C+Z*(H-.62),C+Z*(3.+I*.64),.69,.84,I,I%2?Lave:FColor(255,142,26,4));
   }
  }else if(Rang==4){
   for(int I=0;I<9;++I){
    const double Angle=2.*PI*I/9.;
    const FVector V=Radial(Angle),U=Z.Cross(V);
    const double H=Gel?1.76:.93;
    A.Dalle(V*5.+Z*(H*.5-.9),V*1.26,U*1.89,Z*(H*.5+.86),I%2?Mur:Nuit);
    A.Dalle(V*5.+Z*H,V*1.47,U*2.21,Z*.26,Ton);
    for(int J=0;J<3;++J)A.Dalle(V*6.32+Z*(H-1.-J*.56),V*.09,U*(.63+J*.21),Z*.13,Laiton);
    if(!Gel){
     FVector P=V*2.61;
     for(int J=1;J<=9;++J){
      const double Tps=J/9.;
      const FVector Q=V*(2.61+Tps*6.)+Z*((6.+I%3*2.)*4.*Tps*(1.-Tps));
      A.Tige(P,Q,.34,.36,J%3?Lave:FColor(255,142,26,4),8);
      P=Q;
     }
    }
   }
   T(-Z*1.8,Z*(Gel?.44:.31),4.12,Ton);
   if(Gel){
    // Treuil à manivelle, corde, seau et demi-toit recourbé.
    for(int S:{-1,1}){
     T(X*S*4.88-Z*1.5,X*S*4.88+Z*9.63,.39,Laque);
     for(int D:{-1,1}){
      FVector V=X*S*6.6+Y*D*2.8+Z*9.4;
      T(V,V+X*S*1.4+Z*1.31,.26,Laiton);
      Lanterne(V-Z*1.04);
     }
     A.Panneau(-X*6.6+Y*S*2.8+Z*9.4,X*6.6+Y*S*2.8+Z*9.4,X*6.6+Z*11.,-X*6.6+Z*11.,Jade);
    }
    T(-X*5.41+Z*7.36,X*6.1+Z*7.36,.34,Bois);
    A.Roue(X*5.6+Z*7.36,Y,Z,1.72,Laque,Laiton);
    for(int I=-4;I<=4;++I)T(X*I*.24+Z*7.36,X*(I*.24+.21)+Z*7.36,.56,Os);
    T(Z*7.,Z*5.43,.115,Os);
    for(int S:{-1,1})T(Z*5.43,Z*4.47+X*S*1.28,.13,Cuivre);
    A.Tige(Z*2.52,Z*4.47,1.04,1.32,Bois,12);
    for(int I:{0,1})T(Z*(2.68+1.58*I),Z*(2.86+1.58*I),1.17+I*.21,Laiton);
   }
  }else if(Rang==7){
   if(Gel){
    for(int J=0;J<4;++J){
     const double R=8.41-J*1.29,H=J*5.42;
     B(Z*(H+1.33),R*.67,R*.56,2.68,Laque);
     for(int S:{-1,1})for(int D:{-1,1}){
      const FVector P=X*S*R+Y*D*R*.83;
      T(P+Z*(H+4.),P*1.18+Z*(H+5.87),.32,Laiton);
      Lanterne(P+Z*(H+3.));
     }
     for(int I=0;I<4;++I){
      auto Coin=[&](int N){return X*(N%4<2?R:-R)+Y*((N+1)%4<2?R*.83:-R*.83);};
      const FVector V=Coin(I),U=Coin(I+1);
      A.Panneau(V+Z*(H+4.),U+Z*(H+4.),U*.37+Z*(H+6.),V*.37+Z*(H+6.),I%2?Toit:Jade);
     }
     for(int I=-2;I<=2;++I)B(X*I*.91-Y*(R*.56+.05)+Z*(H+2.),.28,.09,.85,Lampe);
    }
    A.Tige(Z*21.,Z*29.,1.26,.05,Laiton,6);
   }else{
    // Trois vasques superposées, neuf chutes entre chaque étage.
    A.Tige(-Z*2.,Z*16.,2.84,.82,Nuit,12);
    for(int I=0;I<3;++I){
     const double R=9.-I*2.72,H=1.8+I*6.3;
     A.Tige(Z*(H-2.65),Z*H,R*.46,R,Mur,18);
     A.Tige(Z*(H-.37),Z*H,R+.12,R+.12,Cuivre,18);
     A.Tige(Z*H,Z*(H+.12),R-.29,R-.29,Lave,18);
     for(int J=0;J<9;++J){
      const FVector V=Radial((J+.5*I)*2.*PI/9.);
      FVector P=V*(R-.46)+Z*(H+.08);
      for(int L=1;L<=7;++L){
       const double U=L/7.;
       const FVector Q=V*(R-.46+2.6*U)+Z*(H+4.*U-(I?10.22:6.6)*U*U);
       A.Tige(P,Q,.29,.32,L%3?Lave:FColor(255,142,26,4),7);
       P=Q;
      }
     }
    }
    for(int I=-2;I<=2;++I){
     const double H=25.-I*I*1.76;
     A.Amande(X*I*.81+Z*14.,X*I*1.84+Z*H,.81,.83,I,I%2?Lave:FColor(255,142,26,4));
     A.Amande(X*I*1.98+Z*(H+.53),X*I*2.07+Z*(H+1.9),.42,.43,0,Lave);
    }
   }
  }
  return;
 }
 // La maison prend le treizième lot.
 if(Rang==1){
  for(int S:{-1,1}){
   Etal(X*S*5.4,2.49);
   if(!Gel)DeFoire(X*S*5.4+Z*2.08,.75,1);
   else for(int I=-3;I<=3;++I){
    const FVector U=X*(S*5.4+I*.48)+Z*1.32;
    T(U,U+Z*(1.72+I*.26),.19,Laiton);
    T(U+Z*(1.72+I*.26),U+Z*(1.74+I*.26),.13,Nuit);
   }
  }
  // Deux retours séparés laissent le ciel ouvert sur le grand axe.
  for(int S:{-1,1}){
   const FVector Angle=X*S*2.91+Z*4.58;
   const FVector Bout=Angle-X*S*.68+Z*.81;
   T(Angle-Z*.56,Bout,.106,Gel?Neige:Cuivre);
   T(Angle+Z*.07,Bout,.082,Bois);
   if(Gel){
    A.Tige(Bout-Z*.36,Bout,.025,.165,Neige,7);
    A.Tige(Bout,Bout+Z*.48,.165,.011,Saphir,7);
   }else{
    A.Dalle(Bout,(X+Z)*.22,(X-Z)*.22,Y*.064,Laiton);
    A.Dalle(Bout-Y*.071,(X+Z)*.151,(X-Z)*.151,Y*.025,Laque);
   }
  }
 }else if(Rang==2||Rang==5){
  for(int J=-1;J<=1;++J){
   const FVector C=Y*J*4.2;
   Etal(C,4.2);
   for(int S:{-1,1}){
    const FVector P=C+X*S*2.2;
    if(Gel){
     // La craie guide la mise, la règle se prolonge sur la table voisine.
     B(P+Z*1.41,1.63,1.18,.091,FColor(54,105,122));
     B(P+Z*1.514,1.01,.94,.013,FColor(45,83,102));
     // Les lots ouverts révèlent les lames d’un petit orgue à cartons.
     const FVector Coffre=P+Z*1.73;
     B(Coffre,.88,.61,.20,Bois);
     B(Coffre+Z*.216,.92,.62,.045,Laiton);
     B(Coffre+Y*.48+Z*.76,.884,.096,.54,Saphir);
     for(int L=-2;L<=2;++L){
      const FVector Tube=Coffre+X*L*.302+Z*.26;
      const FVector TeteTube=Tube+Z*(1.27-.19*FMath::Abs(L+J*.5));
      A.Tige(Tube,TeteTube,.101,.128,Laiton,9);
      A.Tige(TeteTube-Z*.13,TeteTube,.134,.143,Neige,9);
     }
     B(Coffre-Y*.58+Z*.11,.51,.13,.232,Os);
     for(int L=-2;L<=2;++L)B(Coffre+X*L*.18-Y*.72+Z*(.13+.077*((L+J)%2)),.041,.017,.057,Nuit);
     for(int I=0;I<6;++I)B(P+X*(I*.42-1.05)-Y*1.045+Z*1.514,.028,.102,.013,Neige);
     if(Rang==5&&S==1)A.Dalle(P+X*1.27+Z*1.52,(X+Y)*.14,(Y-X)*.14,Z*.015,Neige);
    }else{
     // La glace opaque et les deux feutres rendent le tirage incertain.
     B(P+Z*1.41,1.63,1.18,.091,S<0?Feutre:FColor(32,109,79));
     B(P+Z*2.351,.86,.86,.85,FColor(154,194,203,2));
     B(P+Z*2.99,.874,.874,.083,Neige);
     B(P+Z*2.351,.114,.885,.86,Laque);
     B(P+Z*2.351,.883,.885,.087,Laque);
     T(P-Y*.89+Z*2.35,P-Y*.98+Z*2.35,.225,Laiton);
    }
   }
  }
  // Deux lanternes de corne encadrent le guichet sur la façade sud.
  for(int S:{-1,1}){
   const FVector BaseGuichet=X*S*3.25-Y*6.54;
   const FVector Flamme=BaseGuichet+Z*2.62;
   T(Flamme+Z*.42,BaseGuichet+Z*4.12,.054,Cuivre);
   T(BaseGuichet+Z*4.12,BaseGuichet+Z*4.12+Y*1.2,.074,Cuivre);
   A.Tige(Flamme-Z*.42,Flamme+Z*.37,.247,.338,Gel?FColor(129,213,245,6):FColor(243,139,54,6),8);
   A.Tige(Flamme+Z*.37,Flamme+Z*.67,.436,.08,Nuit,8);
   A.Tige(Flamme-Z*.54,Flamme-Z*.42,.17,.295,Laiton,8);
  }
  // Trois travées reliées par une seule enseigne. Le faîte porte la
  // silhouette du métier au-dessus des auvents de chaque comptoir.
  if(Gel){
   const FColor Verre(62,148,188,4),Nacre(146,204,218,2);
   const FVector Crete=Z*(Rang==2?7.4:8.6);
   for(int S:{-1,1}){
    for(int J=-3;J<3;++J){
     const FVector Base=X*S*3.9+Y*J*2.+Z*5.77;
     const FVector Haut=Crete+Y*J*2.;
     A.Panneau(Base,Base+Y*2.,Haut+Y*2.,Haut,J%2?Verre:Nacre);
     T(Base,Haut,.097,Neige);
     T(Base,Base+Y*2.,.13,Saphir);
    }
    for(int J:{-1,1}){
     const FVector Sommet=Crete+Y*J*6.;
     const FVector Appui=X*S*3.9+Y*J*6.+Z*5.77;
     T(Appui,Sommet,.143,Neige);
     T(Appui,Appui-Z*1.27,.105,Saphir);
     T(Appui,Appui+X*S*.51+Z*.63,.111,Laiton);
    }
   }
   T(Crete-Y*6.32,Crete+Y*6.32,.177,Neige);
   if(Rang==5){
    // Les trois pavillons acoustiques de la Dérive portent la réponse vers la vallée.
    for(int I=-1;I<=1;++I){
     const FVector Socle=Crete+Y*(I*2.76);
     const FVector Gorge=Socle+Z*(I==0?4.18:2.21);
     const FVector Axe=(X*(I*.69)-Y*.72+Z*.77).GetSafeNormal();
     const FVector Coude=Gorge+Axe*.98;
     const FVector LevreCor=Coude+Axe*1.56;
     T(Socle-Z*.43,Gorge,.35,Cuivre);
     T(Socle+Z*.18,Socle+Z*.48,.53,Neige);
     for(int D:{-1,1})T(Socle+X*D*1.95-Z*1.47,Gorge-Z*.48,.111,Saphir);
     A.Tige(Gorge-Z*.13,Coude,.34,.48,Laiton,12);
     // Une gorge ouverte au lieu du disque qui bouchait le pavillon.
     const FVector U=Axe.Cross(Z).GetSafeNormal(),V=Axe.Cross(U);
     auto RayonCor=[&](int J){return U*FMath::Cos(J*PI/8.)+V*FMath::Sin(J*PI/8.);};
     for(int J=0;J<16;++J){
      const FVector P=RayonCor(J),Q=RayonCor(J+1);
      const FVector Debut=Coude+Axe*.93;
      A.Panneau(Coude+P*.48,Coude+Q*.48,Debut+Q*.71,Debut+P*.71,Cuivre);
      A.Panneau(Debut+P*.71,Debut+Q*.71,LevreCor+Q*1.43,LevreCor+P*1.43,J%4?Laiton:Neige);
      T(LevreCor+P*1.43,LevreCor+Q*1.43,.121,J<8?FColor(255,208,115,6):FColor(154,210,240,6));
     }
     A.Tige(Coude,Coude+Axe*.78,.44,.648,Nuit,16);
    }
   }
   const FVector Front=Crete-Y*6.14;
   for(int I=-3;I<=3;++I){
    const FVector Base=Front+X*I*.55-Z*(Rang==2?1.63:2.77);
    const FVector Bec=Base+Z*(Rang==2?2.63-.48*FMath::Abs(I):4.63-.91*FMath::Abs(I));
    A.Tige(Base,Bec,.196,.234,Laiton,10);
    A.Tige(Bec-Z*.28,Bec,.252,.269,Saphir,10);
    A.Tige(Bec,Bec+Z*.052,.274,.274,Neige,10);
   }
  }else{
   // Les mâts du pavillon de la banque reprennent les piquets du camp.
   const FColor Vin(108,24,43,5),Ocre(210,126,48,5);
   const double H=Rang==2?7.6:9.2;
   for(int S:{-1,1}){
    const FVector Mat=X*S*3.61;
    T(Mat+Z*4.25,Mat+Z*(H+1.1),.159,Bois);
    if(Rang==2)A.Tige(Mat+Z*(H+.62),Mat+Z*(H+1.24),.235,.012,Laiton,8);
   }
   auto Toile=[&](int I,int J){
    const double U=I/4.,V=J/5.;
    return X*(U*(3.61+.58*FMath::Abs(V)))+Y*V*6.27+Z*(5.28+(H-5.28-1.52*(1.-U*U))*FMath::Square(1.-FMath::Abs(V)));
   };
   for(int I=-4;I<4;++I){
    for(int J=-5;J<5;++J){
     A.Panneau(Toile(I,J),Toile(I+1,J),Toile(I+1,J+1),Toile(I,J+1),I%2?Vin:Laque);
     if(I%2==0)T(Toile(I,J),Toile(I,J+1),.041,Ocre);
    }
    const FVector Q=Toile(I,-5);
    T(Q,Toile(I+1,-5),.099,Laiton);
    if(Rang==5)A.Tenture(Q,Q-Z*(I%2?.67:1.12),X*1.04,-Y*.15,I%2?Ocre:Vin,4);
   }
   for(int S:{-1,1})for(int D:{-1,1}){
    const FVector Fin=Toile(S*4,D*5);
    T(Fin,X*S*4.2+Y*D*4.2+Z*4.65,.109,Bois);
   }
   T(-X*3.61+Z*H,X*3.61+Z*H,.105,Cuivre);
   if(Rang==5){
    // Le boulier de la banque compte douze mises. Le sceau reste hors des axes.
    for(int S:{-1,1}){
     const FVector Base=X*S*3.61+Z*H;
     T(Base,Base+Z*4.34,.21,Bois);
     T(Base+Z*4.34,Z*(H+5.81),.175,Laiton);
     T(Base+Z*2.15,Toile(4*S,3),.109,Cuivre);
     T(Base+Z*2.15,Toile(4*S,-3),.109,Cuivre);
     A.Tige(Base+Z*4.11,Base+Z*5.15,.32,.03,Laque,8);
    }
    for(int Ligne=0;Ligne<3;++Ligne){
     const FVector Centre=Z*(H+1.+1.24*Ligne);
     T(Centre-X*3.61,Centre+X*3.61,.101,Cuivre);
     for(int J=0;J<4;++J){
      const FVector Jeton=Centre+X*((J-1.5)*1.12+(J<Ligne+1?-1.14:1.14));
      const FColor Email=J<Ligne+1?FColor(188,31,33,5):FColor(247,181,77,6);
      A.Tige(Jeton-X*.48,Jeton-X*.24,.28,.56,Email,12);
      A.Tige(Jeton-X*.24,Jeton+X*.24,.56,.56,Email,12);
      A.Tige(Jeton+X*.24,Jeton+X*.48,.56,.28,Email,12);
      A.Tige(Jeton-X*.051,Jeton+X*.051,.576,.576,Os,12);
     }
    }
    A.Dalle(Z*(H+5.73),(X+Z)*.57,(Z-X)*.57,Y*.159,Laiton);
    A.Dalle(Z*(H+5.73)-Y*.18,(X+Z)*.41,(Z-X)*.41,Y*.079,Vin);
   }
   const FVector Sceau=Z*(H-.74)-Y*.17;
   A.Dalle(Sceau,(X+Z)*.58,Y*.14,(Z-X)*.58,Laiton);
   A.Dalle(Sceau-Y*.155,(X+Z)*.43,Y*.04,(Z-X)*.43,Laque);
   T(Sceau+Z*.74,Sceau+Z*.89+Y*.17,.065,Nuit);
  }
 }else if(Rang==4){
  if(Gel){
   // Porte traversante sous la tribune d’orgue. Le passage conserve
   // 4,4 mètres de largeur et le clavier reste au-dessus du linteau.
   for(int S:{-1,1}){
    B(X*S*5.1+Z*2.,2.9,2.35,3.,Saphir);
    for(int J=0;J<5;++J){
     const FVector Pied=X*S*(2.39+J*1.23)-Y*2.394;
     B(Pied+Z*1.48,.112,.105,1.65,J?Mur:Laiton);
     if(J>0)B(Pied-X*S*.61+Z*1.59,.364,.051,.925,FColor(36,68,103,2));
    }
    for(int J:{-1,1}){
     const FVector Pied=X*S*2.15+Y*J*2.43;
     T(Pied-Z*.82,Pied+Z*3.27,.139,Laiton);
     T(Pied+Z*2.37,Pied-X*S*.7+Z*3.26,.133,Cuivre);
     Lanterne(Pied+X*S*.4+Y*J*.47+Z*2.23);
    }
   }
   B(Z*4.13,2.2,2.35,.87,Mur);
   for(int J=-4;J<=4;++J)B(Y*J*.52+Z*3.22,2.18,.095,.089,Bois);
   for(int I=-8;I<=8;++I){
    // La coupe en berceau laisse voir le joug de la cloche derrière la tribune.
    const double H=9.9+.105*I*I+.62*(FMath::Abs(I)%2);
    const FVector P=X*I*.91;
    T(P+Z*4.,P+Z*H,.421,Laiton);
    T(P+Z*(H-.3),P+Z*H,.45,Cuivre);
    T(P+Z*H,P+Z*(H+.017),.32,Nuit);
    const FVector Bouche=P-Y*.409+Z*(5.98+.028*I*I);
    B(Bouche,.264,.041,.286,Nuit);
    B(Bouche-Z*.287,.294,.077,.046,Neige);
    A.Dalle(Bouche+Z*.37,X*.28,(Z-Y)*.103,(Z+Y)*.038,Cuivre);
    T(P+Z*(H-.83),P+Z*(H-.66),.445,Neige);
    B(P-Y*2.7+Z*3.2,.42,1.16,.22,Os);
    if(I%3)B(P-Y*2.41+Z*3.63,.23,.77,.23,Nuit);
   }
   // Deux étraves raidissent le buffet. Les cadres restent sur les joues latérales.
   for(int S:{-1,1}){
    const FVector Pilier=X*S*7.86;
    T(Pilier-Z*.95,Pilier+Z*17.43,.35,Nuit);
    for(int D:{-1,1}){
     const FVector Pied=Pilier+Y*D*2.22;
     T(Pied+Z*4.44,Pilier+Z*16.85,.22,Saphir);
     T(Pied+Z*4.39,Pilier+Z*9.44,.119,Laiton);
    }
    FVector Dernier=Z*8.57-Y*.8;
    for(int I=1;I<=12;++I){
     const double U=I/12.;
     const FVector Courbe=Pilier*U+Z*(8.57+8.76*U*U*U)-Y*.8;
     T(Dernier,Courbe,.235,Saphir);
     T(Dernier+Z*.23,Courbe+Z*.23,.105,Neige);
     if(I%3==0)T(Courbe,Courbe+Y*.8,.111,Cuivre);
     Dernier=Courbe;
    }
    A.Tige(Pilier+Z*17.36,Pilier+Z*19.24,.6,.025,Laiton,7);
    T(Pilier-Y*.83+Z*13.,Pilier-Y*.83+Z*17.33,.102,Neige);
    Lanterne(Pilier-Y*.83+Z*12.77);
   }
   B(Z*5.02-Y*.71,7.99,.23,.196,Nuit);
   B(Z*5.24-Y*.85,8.08,.15,.061,Laiton);
   A.Roue(X*6.-Y*2.61+Z*1.41,X,Z,1.33,Cuivre,Os);
  }else{
   // Chapiteau des dés. Deux mâts de forge tendent une toile de lie-de-vin.
   // Le creux entre les pointes préserve la vue sur la roue du septième rang.
   const FColor Serge(88,20,34,5),Doublure(48,16,30,5),FerNoir(45,38,47,10);
   for(int S:{-1,1}){
    const FVector Mat=X*S*4.35;
    T(Mat-Z*2.,Mat+Z*14.9,.29,FerNoir);
    for(int Anneau=0;Anneau<4;++Anneau)T(Mat+Z*(11.8+.82*Anneau),Mat+Z*(12.+.82*Anneau),.36,Cuivre);
    A.Tige(Mat+Z*14.9,Mat+Z*16.3,.45,.025,Laiton,8);
    // Pennons fendus dans le même vent, cousus sur le mât de chaque maison.
    for(int L:{-1,1}){
     auto Fil=[&](double U,double Bord){
      return Mat+X*U*(3.4+.6*L)+Y*(.53*FMath::Sin(7.*U)+.35*U)
        +Z*(14.73+L*(.38+.27*U)+Bord*(.38-.31*U)-.4*U+.22*FMath::Sin(6.*U));
     };
     for(int J=0;J<9;++J){
      const double U=J/9.,V=(J+1)/9.;
      A.Panneau(Fil(U,-1.),Fil(V,-1.),Fil(V,1.),Fil(U,1.),J==2?Laiton:Laque);
      T(Fil(U,L),Fil(V,L),.043,Laiton);
     }
    }
    for(int D:{-1,1}){
     auto Toile=[&](int I,int J){
      const double U=I/8.,V=J/5.;
      const double H=7.1+6.8*FMath::Pow(U,2.3);
      const FVector Faite=X*S*4.35*U+Z*H;
      const FVector Rive=X*S*8.*U+Y*D*(6.65-1.45*U)+Z*(5.9-.72*FMath::Sin(PI*U));
      return FMath::Lerp(Faite,Rive,V)-Z*((H-5.)*.24*FMath::Sin(PI*V));
     };
     for(int I=0;I<=8;++I){
      for(int J=0;J<5;++J){
       const FVector P=Toile(I,J),Q=Toile(I,J+1);
       if(I<8){
        const FVector R=Toile(I+1,J),W=Toile(I+1,J+1);
        if(S*D>0)A.Panneau(P,R,W,Q,I%3?Serge:Doublure);
        else A.Panneau(P,Q,W,R,I%3?Serge:Doublure);
       }
       if(I%2==0&&(I||S>0))T(P,Q,I==8?.115:.061,I==8?Cuivre:Laiton);
      }
      if(I==8)continue;
      const FVector P=Toile(I,5),Q=Toile(I+1,5),Bas=(P+Q)*.5-Z*(I%2?.82:1.24);
      T(P,Q,.105,Cuivre);
      A.Panneau(P,Q,(Q+Bas)*.5-Z*.35,(P+Bas)*.5-Z*.35,Doublure);
      T(Bas+Z*.32,Bas-Z*.04,.067,Laiton);
      if((I==0&&S>0)||I==5){
       const FVector Colonne=Toile(8,5);
       if(I){
        T(Colonne-Z*8.,Colonne,.23,FerNoir);
        T(Colonne,Mat+Z*13.9,.16,Cuivre);
        T(Colonne-Z*2.,Toile(6,5),.14,Cuivre);
       }
       T(P,P-Z*1.34,.045,FerNoir);
       Lanterne(P-Z*1.34);
      }
     }
    }
    // Les dés restent visibles sur leurs tables, à l'écart de l'allée.
    const FVector Table=X*S*4.35-Y*3.35;
    B(Table-Z*.28,1.56,1.43,1.17,FerNoir);
    B(Table+Z*.96,1.67,1.54,.09,Feutre);
    DeFoire(Table+Z*2.11,1.06,S<0?5:6);
    for(int D:{-1,1}){
     const FVector Pilastre=Table+X*D*1.49-Y*1.37;
     const FVector Sommet=Table-Y*1.37+Z*4.12;
     T(Pilastre-Z*.82,Pilastre+Z*3.23,.126,Cuivre);
     T(Pilastre+Z*3.23,Sommet,.14,Laiton);
     T(Pilastre+Z*2.73,Pilastre+Z*3.3,.17,FerNoir);
     T(Pilastre+Z*3.3,Pilastre+Z*4.9,.067,Cuivre);
    }
    const FVector Sceau=Table-Y*1.49+Z*4.06;
    A.Dalle(Sceau,(X+Z)*.42,(Z-X)*.42,Y*.106,Laiton);
    A.Dalle(Sceau-Y*.122,(X+Z)*.31,(Z-X)*.31,Y*.054,Laque);
   }
  }
 }else if(Rang==7){
 // Les deux monuments se lisent par-dessus la tribune du quatrième rang.
  if(Gel){
   // Beffroi ajouré. Les douze nervures se rejoignent au-dessus du joug.
   for(int I=0;I<12;++I){
    const FVector U=Radial(I*PI/6.),V=Radial((I+1)*PI/6.);
    const FVector Pied=U*8.3, Epaule=U*5.85+Z*18., Corniche=U*6.7+Z*29.;
    T(Pied-Z*3.,Epaule,.42,Saphir);
    // Deux grandes baies en ogive dégagent le débattement du bronze.
    if(I%6==0||I%6==1||I%6==5){
     T(Epaule,Corniche,.41,Bois);
     T(Epaule+Z*.18,Epaule+Z*1.16,.52,Laiton);
     if(I%6==0)T(Epaule,V*6.7+Z*29.,.095,Laiton);
    }
    T(Epaule,V*5.85+Z*18.,.29,Bois);
    T(Corniche,V*6.7+Z*29.,.31,Neige);
    const FVector Arete=U*3.1+Z*32., Suite=V*3.1+Z*32.;
    A.Panneau(Corniche,V*6.7+Z*29.,Suite,Arete,I%2?Saphir:Toit);
    A.Panneau(Arete,Suite,V*.29+Z*39.,U*.29+Z*39.,I%2?Toit:Saphir);
    T(Corniche,Arete,.12,Neige);
    T(Arete,U*.29+Z*39.,.11,Neige);
    A.Tige(Corniche-Z*(I%2?1.7:3.15),Corniche,.035,.33,Neige,6);
    if(!(I%2))Lanterne(Epaule);
   }
   for(int S:{-1,1})for(int D:{-1,1}){
    const FVector Pied=(X*(D*.8660254)+Y*(S*.5));
    FVector Dernier=Pied*6.38+Z*24.86;
    for(int J=1;J<=9;++J){
     const double U=J/9.;
     const FVector Noeud=X*(D*5.525*(1.-U*U))+Y*(S*(3.19+3.51*U))+Z*(24.86+3.14*U);
     T(Dernier,Noeud,.33,Bois);
     T(Dernier-Z*.32,Noeud-Z*.32,.092,Laiton);
     Dernier=Noeud;
    }
   }
   T(-Y*6.7+Z*28.,Y*6.7+Z*28.,.51,Bois);
   for(int D:{-1,1}){
    T(Y*D*6.56+Z*28.,Y*D*6.56+Z*29.,.65,Cuivre);
    T(Y*D*6.1+Z*28.,Y*D*6.1+Z*28.57,.71,Laiton);
   }
   T(Z*38.8,Z*41.,.16,Laiton);
  }else{
   // Roue des lots. Douze plaques percées et une lame d'or sans trou.
   const FVector Moyeu=Z*21.;
   for(int S:{-1,1}){
    const FVector Axe=Moyeu+Y*S*1.45;
    for(int D:{-1,1}){
     const FVector Base=X*D*6.4+Y*S*3.7;
     T(Base-Z*2.,Axe,.55,Nuit);
     T(Base+Z*2.,Base+Z*7.,.69,Cuivre);
    }
    T(Axe,Axe+Y*S*.55,1.21,Nuit);
    T(Axe+Y*S*.54,Axe+Y*S*.63,1.09,Laiton);
    T(Axe+Y*S*.63,Axe+Y*S*.69,.85,Laque);
   }
   T(Moyeu-Y*2.2,Moyeu+Y*2.2,.56,Cuivre);
   // Le cliquet indique la case sans décréter de gain.
   for(int S:{-1,1}){
    const FVector Cadran=Moyeu+Y*S*1.43;
    T(Cadran,Cadran+Z*4.84,.223,Laiton);
    A.Tige(Cadran+Z*4.72,Cadran+Z*5.84,.64,.03,Lampe,6);
   }

  }
 }
 }

// Les coordonnées locales partent du pivot réel, sans rebâtir les maillages en jeu.
 void MecanismeFoire(bool Battant)
 {
  const FColor Laiton(237,171,63),Laque(154,27,24);
  if(K==TEXT("Glace")){
   if(Battant){
    T(-Z*1.25,-Z*8.09,.17,Laiton);
    T(-Z*8.74,-Z*9.29,.158,Cuivre);
    A.Tige(-Z*9.29,-Z*9.58,.158,.28,Laiton,12);
    // Le grand cercle de la masse vient au bord intérieur de la lèvre.
    for(int J=-4;J<4;++J){
     const double U=J*PI/8.,V=(J+1)*PI/8.;
     A.Tige(-Z*(8.09+.81*FMath::Sin(U)),-Z*(8.09+.81*FMath::Sin(V)),
       .81*FMath::Cos(U),.81*FMath::Cos(V),J==-1||J==0?FColor(255,206,103):Cuivre,16);
    }
    return;
   }
   T(FVector::ZeroVector,-Z*2.09,.61,Nuit);
   // Lèvre creuse, avec un retour intérieur visible quand la cloche se lève.
   const FVector2D Profil[]={{.48,-1.27},{1.91,-2.13},{2.45,-5.38},{3.62,-6.86},{3.62,-7.46},{3.23,-7.46},{2.06,-5.43},{1.48,-2.47},{.18,-1.9}};
   for(int I=0;I<24;++I){
    auto Point=[&](int J,int L){
     const double Angle=J*PI/12.;
     return (X*FMath::Cos(Angle)+Y*FMath::Sin(Angle))*Profil[L].X+Z*Profil[L].Y;
    };
    for(int L=0;L<8;++L){
     A.Panneau(Point(I,L),Point(I+1,L),Point(I+1,L+1),Point(I,L+1),L>4?Nuit:L==1||L==2?Cuivre:Laiton);
    }
    T(Point(I,2),Point(I+1,2),.097,Laiton);
    T(Point(I,4),Point(I+1,4),.076,Laiton);
    // Frise de douze pendeloques en cuivre bruni, une par note.
    auto Flanc=[&](int Face,double H){
     return FMath::Lerp(Point(Face,1),Point(Face,2),H);
    };
    T(Flanc(I,.16),Flanc(I+1,.16),.088,Nuit);
    T(Flanc(I,.21),Flanc(I+1,.21),.062,Laiton);
    T(Flanc(I,.88),Flanc(I+1,.88),.079,Laiton);
    if(I%2){
     const FVector Haut=Flanc(I,.23),Bas=Flanc(I,.78);
     const FVector G=FMath::Lerp(Flanc(I,.44),Flanc(I-1,.44),.46);
     const FVector D=FMath::Lerp(Flanc(I,.44),Flanc(I+1,.44),.46);
     for(const FVector& Coin:{G,D}){
      T(Haut,Coin,.068,Nuit);
      T(Coin,Bas,.068,Nuit);
     }
     T(Flanc(I,.34),Flanc(I,.58),.096,Laiton);
    }
    if(!(I%2))T(Point(I,1),Point(I,2),.083,Laiton);
   }
   return;
  }
  const FVector Moyeu=FVector::ZeroVector;
   auto Rayon=[&](int I){const double Angle=I*2.*PI/13.;return X*FMath::Sin(Angle)+Z*FMath::Cos(Angle);};
   for(int I=0;I<13;++I){
    const FVector U=Rayon(I),V=Rayon(I+1);
    T(Moyeu+U*8.6,Moyeu+V*8.6,.36,Cuivre);
    T(Moyeu+U*5.8,Moyeu+V*5.8,.22,Laque);
    T(Moyeu,Moyeu+U*8.7,.17,Nuit);
    const FVector Debut=U*.94+V*.06,Fin=V*.94+U*.06;
    A.Panneau(Moyeu+Debut*6.,Moyeu+Fin*6.,Moyeu+Fin*8.4,Moyeu+Debut*8.4,I?Laque:Laiton);
    const FVector Centre=Moyeu+(U+V)*3.6;
    // Plaques de jeu rivetées, les douze lots portent le même œillet.
    for(int CoteRivet:{-1,1}){
     const FVector Attache=Centre+(V-U)*(2.42*CoteRivet);
     T(Attache-Y*.12,Attache+Y*.12,.114,Laiton);
     T(Attache+(U+V)*.38-Y*.082,Attache+(U+V)*.38+Y*.082,.064,Cuivre);
    }
    if(I){
     T(Centre-Y*.095,Centre+Y*.095,.568,FColor(92,45,29));
     T(Centre-Y*.12,Centre+Y*.12,.528,FColor(187,123,52));
     T(Centre-Y*.137,Centre+Y*.137,.432,Nuit);
    }
    else{
     // Le treizième lot reste sous clef. La serrure tourne avec la plaque.
     const FVector R=(U+V).GetSafeNormal(),D=(V-U).GetSafeNormal();
     A.Dalle(Centre,(R+D)*.67,(R-D)*.67,Y*.19,Nuit);
     A.Dalle(Centre,(R+D)*.48,(R-D)*.48,Y*.24,FColor(240,196,107));
     for(int Face:{-1,1}){
      const FVector Cire=Centre+Y*(Face*.25);
      const FVector Trou=Cire+R*.119;
      T(Trou,Trou+Y*(Face*.088),.212,Nuit);
      A.Dalle(Cire-R*.143+Y*(Face*.053),D*.105,R*.205,Y*.048,Nuit);
     }
    }
    T(Moyeu+U*8.65,Moyeu+U*9.23,.19,Laiton);
   }
 }
