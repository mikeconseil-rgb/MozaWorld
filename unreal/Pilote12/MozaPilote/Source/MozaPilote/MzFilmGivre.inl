// Inclus dans AMzMarcheur::Tick uniquement en mode capture.
// -MzFilmGivre -MzSansTexte -benchmark -fps=24 -MzCapture=.../Plan.png
// -MzPasFilm=24 : repérage à une vue par seconde. Indices identiques au rendu final.
{
 static const bool bFilmGivre=FParse::Param(FCommandLine::Get(),TEXT("MzFilmGivre"));
 // -MzFilmBalcons : quatre montées de huit secondes sur les deux versants.
 static const bool bGuet=FParse::Param(FCommandLine::Get(),TEXT("MzFilmGuet"));
 static const bool bBalcons=bGuet||FParse::Param(FCommandLine::Get(),TEXT("MzFilmBalcons"));
 // -MzFilmHalles : gros plans de quatre secondes sur les deux duos.
 static const bool bLoges=FParse::Param(FCommandLine::Get(),TEXT("MzFilmLoges"));
 static const bool bTravees=bLoges||FParse::Param(FCommandLine::Get(),TEXT("MzFilmTravees"));
 static const bool bHalles=bTravees||FParse::Param(FCommandLine::Get(),TEXT("MzFilmHalles"));
 // -MzFilmSommet : deux ascensions de douze secondes filmées au rang sept.
 static const bool bSommet=FParse::Param(FCommandLine::Get(),TEXT("MzFilmSommet"));
 // -MzAtlasGivre : même cadrage relatif et même pose pour les quinze états.
 // -MzAtlasRetour : éprouver le chemin inverse avec les transitions du jeu.
 static const bool bRetour=FParse::Param(FCommandLine::Get(),TEXT("MzAtlasRetour"));
 static const bool bAtlas=bRetour||FParse::Param(FCommandLine::Get(),TEXT("MzAtlasGivre"));
 if(bAtlas||bFilmGivre||bBalcons||bHalles||bSommet){
  static const int32 PasFilm=[](){
   int32 Valeur=1;
   FParse::Value(FCommandLine::Get(),TEXT("MzPasFilm="),Valeur);
   return FMath::Clamp(Valeur,1,24);
  }();
  static int32 PlanFilm=0,ImageFilm=0,AttenteFilm=0;
  static bool Installation=true;
  if(Temps<1.f||FScreenshotRequest::IsScreenshotRequested())return;
  // Deux chapitres de 42 s. Six secondes restantes au montage pour les titres.
  if(PlanFilm>=(bAtlas?15:bSommet?2:bBalcons||bHalles?4:20)){
   UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
   return;
  }
  AMzZone* Foire=nullptr;
  for(AMzZone* Candidat:Mode->Zones)if(Candidat->Id==TEXT("MAR")){Foire=Candidat;break;}
  if(!Foire){
   UE_LOG(LogTemp,Error,TEXT("Givrecloche absente du pilote"));
   UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
   return;
  }
  const int32 Signe=PlanFilm<(bSommet?1:bBalcons||bHalles?2:10)?-1:1;
  const int32 Plan=bSommet?9:bTravees?(PlanFilm%2?3:1):bHalles?(PlanFilm%2?5:2):bGuet?(PlanFilm%2?7:3):bBalcons?6+PlanFilm%2:PlanFilm%10;
  const int32 IndexVue=bRetour?14-PlanFilm:PlanFilm;
  const int32 Nombre=bAtlas?1:24*(bSommet?12:bHalles?4:bBalcons||Plan==0?8:Plan<=7?2:10);
  const double U=bAtlas?0.:ImageFilm/double(Nombre-1),Lisse=U*U*(3.-2.*U);
  if(Installation){
   if(bRetour&&PlanFilm>0)Foire->ChangerNiveau(-1);
   else Foire->FixerNiveau(bAtlas?IndexVue-7:Plan==0?0:Signe*FMath::Min(7,Plan));
   Mode->ZoneAmbiance=Foire;
   bVol=false; bFixe=true;
   AttenteFilm=bAtlas||bSommet||bHalles||bBalcons||Plan==0?72:24;
   Installation=false;
  }
  const FVector2D CentreFilm=Foire->PlacePeuple;
  const double SolFilm=Foire->Hauteur(CentreFilm.X,CentreFilm.Y);
  FVector OeilFilm,ButFilm;
  const double DebutFilm=Plan==0?0.:Plan<=7?8.+(Plan-1)*2.:Plan==8?2.3:12.3;
  Foire->TempsPose=bAtlas?6.:DebutFilm+ImageFilm/24.;
  if(bAtlas){
   // La place change de hauteur. Garder le même axe et le même recul au-dessus du sol.
   OeilFilm=FVector(CentreFilm+FVector2D(-11.,-60.),SolFilm+31.);
   ButFilm=FVector(CentreFilm+FVector2D(0.,-6.),SolFilm+9.);
  }else if(bSommet){
   const int32 IndexSommet=Signe>0?13:6;
   if(!Foire->Edifices.IsValidIndex(IndexSommet)||!Foire->Edifices[IndexSommet]){
    if(AttenteFilm>0){--AttenteFilm;return;}
    UE_LOG(LogTemp,Error,TEXT("Monument absent du plan %d"),PlanFilm);
    UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
    return;
   }
   const FVector SocleFilm=Foire->Edifices[IndexSommet]->GetRelativeLocation()*.01;
   const double Distance=Signe>0?12.8:20.;
   const double Azimut=Signe*(.31-.53*U);
   const double Portee=FMath::Lerp(51.,Distance,Lisse);
   OeilFilm=SocleFilm+FVector(Portee*FMath::Sin(Azimut),-Portee*FMath::Cos(Azimut),10.+12.*Lisse);
   ButFilm=SocleFilm+FVector(0.,0.,10.+(Signe>0?13.4:11.)*FMath::SmoothStep(.0,.85,U));
  }else if(bHalles){
   const int32 IndexHalle=(Signe>0?7:0)+(bTravees?0:Plan-1);
   if(!Foire->Edifices.IsValidIndex(IndexHalle)||!Foire->Edifices[IndexHalle]){
    if(AttenteFilm>0){--AttenteFilm;return;}
    UE_LOG(LogTemp,Error,TEXT("Halle absente pour le plan %d"),PlanFilm);
    UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
    return;
   }
   const FVector2D Parvis=FVector2D(Foire->Edifices[IndexHalle]->GetRelativeLocation())*.01-FVector2D(0.,bTravees?-(16.84+4.65*Plan):Plan==5&&Signe<0?8.86:7.47);
   ButFilm=FVector(Parvis,Foire->Hauteur(Parvis.X,Parvis.Y)+(bTravees?1.91:1.21));
   OeilFilm=ButFilm+FVector(Signe*(1.-2.*Lisse),bTravees?-8.6+4.15*Lisse:-3.68,bTravees?.24:.48);
   if(bLoges){
    const double Cote=Plan==1?-1.:1.;
    ButFilm+=FVector(Cote*7.16,4.86+Cote*.85,-.48);
    OeilFilm=ButFilm+FVector(Cote*(7.4+.8*Lisse),-8.4+12.*Lisse,3.14-1.72*Lisse);
    if(Cote>0.){
     // Ouvrir le contrechamp sur le lacet avant le retour au perron.
     const double Ouverture=1.-FMath::SmoothStep(.22,.84,Lisse);
     OeilFilm+=FVector(3.5,-2.3,1.1)*Ouverture;
     ButFilm+=FVector(1.65,-.8,-.55)*Ouverture;
    }
   }
  }else if(bBalcons){
   // Reprendre les deux repères du parcours à pied, puis lever la caméra au palier. La caméra ne sert
   // pas de test de collision, les trajets sont vérifiés séparément.
   const auto ParcoursFilm=Foire->Trajet(bGuet?TEXT("guet"):TEXT("balcon"));
   if(ParcoursFilm.Num()!=3){
    UE_LOG(LogTemp,Error,TEXT("Parcours du balcon absent"));
    UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
    return;
   }
   const FVector Depart=ParcoursFilm[0],Arrivee=ParcoursFilm[1];
   const double Avance=FMath::SmoothStep(.09,.85,U);
   const double Hauteur=FMath::Clamp(bGuet?(Avance*11.67-3.92)/5.33:(Avance*15.-3.89)/8.61,0.,1.);
   OeilFilm=FMath::Lerp(Depart,Arrivee,Avance);
   OeilFilm.Z=FMath::Lerp(Depart.Z,Arrivee.Z,Hauteur)+1.7+.56*FMath::SmoothStep(.18,.55,U);
   const double Rotation=FMath::SmoothStep(bGuet?.65:.68,1.,U);
   const double CadrageGuet=bGuet?FMath::SmoothStep(.32,.61,U)*(1.-Rotation):0.;
   const double MonteeGuet=bGuet?FMath::SmoothStep(.28,.50,U)*(1.-FMath::SmoothStep(.50,.65,U)):0.;
   if(bGuet){
    OeilFilm.Z+=1.54*MonteeGuet;
    OeilFilm.Z-=.43*FMath::SmoothStep(.41,.63,U)-3.8*Rotation;
    OeilFilm.X+=Signe*(.86*CadrageGuet+1.63*Rotation-.79*MonteeGuet);
    OeilFilm.Y+=1.48*MonteeGuet-.53*CadrageGuet-1.14*Rotation;
   }
   const double Inclinaison=bGuet?10.-16.*Hauteur-15.*Rotation-3.*CadrageGuet-12.*MonteeGuet:12.+11.*FMath::Sin(PI*Hauteur)-10.*Hauteur-7.*Rotation;
   ButFilm=OeilFilm+FRotator(Inclinaison,90.+Signe*(23.*CadrageGuet-9.*MonteeGuet+(bGuet?-97.:159.)*Rotation),0.).Vector()*10.;
  }else if(Plan==8){
   const double Avance=FMath::SmoothStep(0.,.51,U);
   const FVector2D PiedFilm=CentreFilm+FVector2D(Signe*2.63*Avance,-26.+2.33*Avance);
   OeilFilm=FVector(PiedFilm,Foire->Hauteur(PiedFilm.X,PiedFilm.Y)+1.71);
   ButFilm=OeilFilm+FVector(0.,4.,.37-.48*Avance);
   // Le travelling s’infléchit vers le plateau puis accompagne le
   // carton au-dessus des regards avant de retrouver le plan de départ.
   const double Rapprochement=FMath::SmoothStep(.32,.59,U)-FMath::SmoothStep(.81,1.,U);
   const double PriseFilm=FMath::SmoothStep(.58,.72,U);
   OeilFilm+=FVector(-Signe*.71,1.07,.28-.27*PriseFilm)*Rapprochement;
   ButFilm+=FVector(-Signe*.15,-.83,-.37+.22*PriseFilm)*Rapprochement;
  }else if(Plan==0){
   // Deux regards sur la cathédrale neutre, de la nef puis du chœur.
   const bool Choeur=Signe>0;
   float AzimutFilm=0.f,InclinaisonFilm=0.f;
   if(!Foire->Lieu(Choeur?TEXT("nef_choeur"):TEXT("nef"),OeilFilm,AzimutFilm,InclinaisonFilm)){
    UE_LOG(LogTemp,Error,TEXT("Repère de tournage absent à Givrecloche"));
    UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
    return;
   }
   const FRotator AxeFilm(0.,AzimutFilm,0.);
   OeilFilm+=AxeFilm.RotateVector(Choeur?FVector(5.*Lisse,3.2*Lisse,3.7*Lisse):FVector(12.*Lisse,0.,.65*Lisse));
   ButFilm=OeilFilm+FRotator(InclinaisonFilm+(Choeur?10.:6.)*Lisse,
    AzimutFilm+(Choeur?-27.:4.)*(Lisse-.5),0.).Vector()*18.;
  }else{
   const double Arc=Plan==9?Lisse:(Plan-1+U)/7.;
   const double Angle=Plan==9?.32-.67*Arc:-.31+.63*Arc;
    // Un seul travelling sur les sept rangs. Garder les plans comparatifs fixes.
   const double Recul=FMath::SmoothStep(.0,.78,Arc);
   const double Rayon=Plan==9?55.-4.*Arc:36.+20.*Recul;
   const FVector2D PointFilm=CentreFilm+FVector2D(FMath::Sin(Angle),-FMath::Cos(Angle))*Rayon;
   OeilFilm=FVector(PointFilm,SolFilm+(Plan==9?22.+14.*Arc:11.+11.*Recul));
   ButFilm=FVector(CentreFilm+FVector2D(0.,Plan==9?0.:-13.*(1.-Recul)),SolFilm+(Plan==9?13.+5.*Arc:4.+8.*Recul));
  }
  if(!bAtlas&&Plan!=0)OeilFilm.Z=FMath::Max(OeilFilm.Z,Foire->Hauteur(OeilFilm.X,OeilFilm.Y)+1.5);
  const FRotator VueFilm=(ButFilm-OeilFilm).Rotation();
  Lacet=VueFilm.Yaw; Tangage=VueFilm.Pitch;
  SetActorLocationAndRotation(OeilFilm*100.,VueFilm);
  if(AttenteFilm>0){--AttenteFilm;return;}
  if(bAtlas&&Foire->Niveau!=IndexVue-7){
   UE_LOG(LogTemp,Error,TEXT("Atlas MAR : niveau %g au lieu de %d"),double(Foire->Niveau),IndexVue-7);
   UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
   return;
  }
  FScreenshotRequest::RequestScreenshot(FPaths::ChangeExtension(Capture,TEXT(""))+
   FString::Printf(TEXT("_%02d_%04d.png"),IndexVue,ImageFilm),false,false);
  ImageFilm+=PasFilm;
  if(ImageFilm>=Nombre){++PlanFilm;ImageFilm=0;Installation=true;}
  return;
 }
}
