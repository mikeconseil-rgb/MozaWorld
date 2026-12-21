// Deux spectateurs des halles, personnages Blender pondérés sur leur squelette.
static void InstallerPublic(AMzZone& Zone,USceneComponent* Piece,int Rang,bool Glace)
{
 if(Rang!=2&&Rang!=5)return;
 const bool Petit=Rang==5;
 const FString Nom=Petit?TEXT("Arnaud"):TEXT("Origine");
 const FString Racine=TEXT("/Game/MozaPilote/Tenues/");
 auto Charger=[&](const FString& Objet){return Racine+Objet+TEXT(".")+Objet;};
 auto* Corps=LoadObject<USkeletalMesh>(nullptr,*Charger(TEXT("Corps")+Nom));
 auto* Habit=LoadObject<USkeletalMesh>(nullptr,*Charger(TEXT("Tenue")+Nom));
 auto* Repos=LoadObject<UAnimSequence>(nullptr,*Charger(Nom+TEXT("_repos")));
 if(!Corps||!Repos||!Habit){UE_LOG(LogTemp,Warning,TEXT("Public absent %s"),*Nom);return;}
 auto* Acteur=NewObject<USkeletalMeshComponent>(&Zone);
 Acteur->SetupAttachment(Piece);Acteur->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 Acteur->SetCanEverAffectNavigation(false);Acteur->SetSkeletalMesh(Corps);
 Acteur->ComponentTags.Add(TEXT("MzPublic"));Acteur->SetCullDistance(5200.f);
 Acteur->RegisterComponent();Acteur->PlayAnimation(Repos,true);Acteur->SetPlayRate(Petit?1.17f:.86f);
 auto* Tenue=NewObject<USkeletalMeshComponent>(&Zone);
 Tenue->SetupAttachment(Acteur);Tenue->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 Tenue->SetCanEverAffectNavigation(false);Tenue->SetSkeletalMesh(Habit);
 Tenue->SetCullDistance(5200.f);Tenue->RegisterComponent();Tenue->SetLeaderPoseComponent(Acteur);
 #include "MzPalette.inl"
 auto* Drap=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/Tenues/M_Atelier.M_Atelier"));
 if(Drap)for(FName Slot:Tenue->GetMaterialSlotNames()){
  auto* Dyn=UMaterialInstanceDynamic::Create(Drap,Tenue);
  const bool Cape=Slot==TEXT("Garance")||Slot==TEXT("Grenat")||Slot==TEXT("Petrole")||Slot==TEXT("Ardoise");
  const bool Broderie=Slot==TEXT("Safran")||Slot==TEXT("Orfin")||Slot==TEXT("Laiton");
  const bool Chair=Slot==TEXT("Derme")||Slot==TEXT("OmbrePeau");
  FLinearColor Ton=Palette.FindRef(Slot);
  if(Cape)Ton=Glace?FLinearColor(.016f,.111f,.19f):FLinearColor(.21f,.026f,.014f);
  if(Broderie)Ton=Glace?FLinearColor(.41f,.59f,.68f):FLinearColor(.66f,.24f,.058f);
  Dyn->SetVectorParameterValue(TEXT("Couleur"),Ton);
  Dyn->SetScalarParameterValue(TEXT("Trame"),Cape?1.f:0.f);
  Dyn->SetScalarParameterValue(TEXT("Peau"),Chair?1.f:0.f);
  Dyn->SetScalarParameterValue(TEXT("Metal"),Broderie?.58f:0.f);
  Dyn->SetScalarParameterValue(TEXT("Rugosite"),Broderie?.32f:.83f);
  Dyn->SetScalarParameterValue(TEXT("Emissif"),Chair?.1f:.034f);
  Tenue->SetMaterialByName(Slot,Dyn);
 }
 if(Drap)for(FName Slot:Acteur->GetMaterialSlotNames()){
  const bool Accent=Slot==TEXT("EcharpeJaune")||Slot==TEXT("BretelleBlanche");
  if(!Accent&&Slot!=TEXT("CombinaisonRouge")&&Slot!=TEXT("ChemiseGrise"))continue;
  auto* M=UMaterialInstanceDynamic::Create(Drap,Acteur);
  const FColor Couleur=Glace?(Accent?FColor(204,237,248):FColor(28,108,143)):(Accent?FColor(240,160,71):FColor(143,48,31));
  M->SetVectorParameterValue(TEXT("Couleur"),FLinearColor::FromSRGBColor(Couleur));
  M->SetScalarParameterValue(TEXT("Rugosite"),.8f);M->SetScalarParameterValue(TEXT("Trame"),1.f);
  Acteur->SetMaterialByName(Slot,M);
 }
 Acteur->SetVisibility(false,true);
 UE_LOG(LogTemp,Display,TEXT("Public animé %s"),*Nom);
}
static void PlacerPublic(AMzZone& Zone,USceneComponent* Piece,USceneComponent* Acteur,int Rang,double Temps)
{
 const bool Pret=Piece->GetRelativeScale3D().X>.985;
 if(Acteur->IsVisible()!=Pret)Acteur->SetVisibility(Pret,true);
 if(!Pret)return;
 const bool Gel=Zone.Niveau>0.;
 const double S=Rang==5?-1.:1.;
 const FVector2D Place=FVector2D(Piece->GetRelativeLocation())*.01+FVector2D(S*.28,1.24-(Rang==5&&!Gel?8.86:7.47));
 const double Cycle=FMath::Fmod(Temps+(Rang==5?.32:0.),4.);
 const double Regard=FMath::SmoothStep(.3,1.5,Cycle)-FMath::SmoothStep(2.1,3.7,Cycle);
 Acteur->SetRelativeLocationAndRotation(FVector(Place,Zone.Hauteur(Place.X,Place.Y))*100.-Piece->GetRelativeLocation(),FRotator(0.,-180.+S*(Gel?28.:42.)*(Regard-.45),0.));
}
