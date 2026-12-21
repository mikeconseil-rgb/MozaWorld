// Mia. Distances de parcours en mètres, modèle en centimètres.
void AMzMarcheur::SuivreMia(float Delta, AMzModeDeJeu& Monde)
{
 const FVector Moi=PiedsM();
 const FVector Avant=FRotator(0,Lacet,0).Vector();
 const FVector Droite(-Avant.Y,Avant.X,0);
 const double Dt=FMath::Min(.08,double(Delta));
 if(Mia.Num()==0){
  auto* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/M_MzCouleur.M_MzCouleur"));
  const FVector Origines[]={{0,0,0},{24,0,57},{-10,0,40},{26,-7,71},{26,7,71},{17,-7,40},{17,7,40},{-19,-7,40},{-19,7,40}};
  struct FPeauMia { TArray<FVector> P,N; TArray<int32> I; TArray<FColor> C; };
  FPeauMia Peaux[9];
  auto Forme=[&](int32 Id,FVector O,FVector R,double Angle,double Pointe,FColor Ton){
   auto& A=Peaux[Id];const FRotator Rot(Angle,0,0);
   const int32 Base=A.P.Num();
   for(int J=0;J<=10;++J)for(int I=0;I<16;++I){
    const double H=PI*(J*.1-.5),U=PI*I/8.,K=1.-Pointe*FMath::Sin(H);
    const FVector V(FMath::Cos(H)*FMath::Cos(U),FMath::Cos(H)*FMath::Sin(U),FMath::Sin(H));
    A.P.Add(O-Origines[Id]+Rot.RotateVector(V*R*FVector(K,K,1)));
    A.N.Add(Rot.RotateVector((V/R).GetSafeNormal()));A.C.Add(Ton);
    const int A0=Base+J*16+I,B0=Base+J*16+(I+1)%16;
    if(J<10){if(J)A.I.Append({A0,A0+16,B0});if(J<9)A.I.Append({B0,A0+16,B0+16});}
   }
  };
  #include "MzMiaFormes.inl"
  for(int J=0;J<9;++J){
   auto* M=NewObject<UProceduralMeshComponent>(this);
   if(J){const int Parent=J==3||J==4?1:0;M->SetupAttachment(Mia[Parent]);M->SetRelativeLocation(Origines[J]-Origines[Parent]);}
   else {M->SetupAttachment(GetRootComponent());M->SetAbsolute(true,true,true);}
   M->SetCollisionEnabled(ECollisionEnabled::NoCollision);M->SetCanEverAffectNavigation(false);
   auto& A=Peaux[J]; M->CreateMeshSection(0,A.P,A.I,A.N,TArray<FVector2D>(),A.C,TArray<FProcMeshTangent>(),false);
   M->SetMaterial(0,Mat);M->RegisterComponent();Mia.Add(M);
  }
  MiaPos=Moi+Droite*.74;MiaCap=Lacet;MiaDelai=.75;
 }
 const bool Vol=EnVol();
 if(Mia[0]->IsVisible()==Vol)Mia[0]->SetVisibility(!Vol,true);
 if(Vol){MiaPos=Moi;MiaEtat=0;MiaDelai=0;return;}
 MiaDelai-=Dt;
 const double Distance=FVector::Dist2D(Moi,MiaPos);
 if(Distance>54||FMath::Abs(MiaPos.Z-Moi.Z)>16||MiaCoincee>2.5){
  MiaPos=Moi+Droite*(MiaTour%2?-.58:.58);MiaEtat=0;MiaDelai=.5;MiaCoincee=0;
  UE_LOG(LogTemp,Verbose,TEXT("Mia rappel au pied"));
 }
 if(MiaEtat==0)MiaPos.Z=Moi.Z;
 if(MiaEtat==0&&MiaDelai<=0){
  const double Cote=(++MiaTour%2)?1.:-1.;
  MiaBut=Moi+Avant*(20.+MiaTour%3*5.)+Droite*Cote*4.;
  MiaLieu.Empty();double Meilleur=45.;
  if(auto* Z=Monde.ZoneEn(Moi.X,Moi.Y)){
   auto Offrir=[&](FVector2D P,FString Nom,bool Cache){
    const double D=FVector2D::Distance(P,FVector2D(Moi));
    const FString Cle=Z->Id+TEXT("/")+Nom;
    if(D<2.5){MiaVus.Add(Cle);return;}
    const double Score=D-(Cache?13.:0.);
    if(D>40||Score>=Meilleur||MiaVus.Contains(Cle)||!Z->Contient(P.X,P.Y))return;
    MiaBut=FVector(P,0);MiaLieu=Cle;Meilleur=Score;
   };
   Offrir(Z->Coeur,TEXT("cœur de la zone"),false);Offrir(Z->Sommet,TEXT("sommet"),false);
   if(Z->Id==TEXT("MAR")){
    const auto Acces=Z->Trajet(TEXT("grottes"));
    if(Acces.Num()>2){Offrir(FVector2D(Acces[1]),TEXT("grotte de glace"),true);Offrir(FVector2D(Acces.Last()),TEXT("grotte de la cloche"),true);}
    if(!Z->AbriMAR.IsZero())Offrir(Z->AbriMAR,TEXT("abri"),true);
    if(!Z->ColMAR.IsZero())Offrir(Z->ColMAR,TEXT("col"),false);
   }
  }
  MiaEtat=1;MiaDelai=8.;
  UE_LOG(LogTemp,Display,TEXT("Mia depart %.1f m %s"),FVector::Dist2D(Moi,MiaBut),*MiaLieu);
 }
 if(MiaEtat==1&&(FVector::Dist2D(MiaBut,MiaPos)<1.2||MiaDelai<=0||Distance>42)){
  const bool Trouve=!MiaLieu.IsEmpty()&&FVector::Dist2D(MiaBut,MiaPos)<1.2;
  if(Trouve){
   MiaVus.Add(MiaLieu);FString Zone,Nom;MiaLieu.Split(TEXT("/"),&Zone,&Nom);
   if(GEngine)GEngine->AddOnScreenDebugMessage(6812,4,FColor::Cyan,TEXT("Mia a repéré : ")+Nom);
  }
  UE_LOG(LogTemp,Display,TEXT("Mia demi-tour %.2f m indice %d"),Distance,int(Trouve));
  MiaEtat=2;MiaDelai=Trouve?3.2:1.;
 }
 if(MiaEtat==2&&MiaDelai<=0){MiaEtat=3;MiaDelai=8.;}
 if(MiaEtat==3&&MiaDelai<=0)MiaCoincee=3.;
 if(MiaEtat==3&&Distance<2.){MiaEtat=0;MiaDelai=1.3;UE_LOG(LogTemp,Display,TEXT("Mia retour"));}
 const bool Course=MiaEtat==1||MiaEtat==3;
 const FVector But=MiaEtat==1?MiaBut:Moi;
 const FVector Dir=(But-MiaPos).GetSafeNormal2D();
 double Pas=0;
 if(Course){
  FCollisionQueryParams Params(SCENE_QUERY_STAT(Mia),false,this);
  for(double Angle:{0.,36.,-36.,72.,-72.}){
   const FVector D=Dir.RotateAngleAxis(Angle,FVector::UpVector);
   FVector Q=MiaPos+D*Dt*(MiaEtat==1?6.8:12.);
   const double Relief=Monde.Hauteur(Q.X,Q.Y);
   Q.Z=Relief;
   FHitResult Sol;
   const double Haut=MiaPos.Z+(MiaEtat==0||Distance<2.?1.6:.65);
   if(GetWorld()->LineTraceSingleByChannel(Sol,FVector(Q.X,Q.Y,Haut)*100,FVector(Q.X,Q.Y,MiaPos.Z-2.)*100,ECC_Visibility,Params)&&Sol.ImpactNormal.Z>.48){
    Q.Z=Sol.ImpactPoint.Z*.01;
    if(!Monde.SolIgnore(Q.X,Q.Y,MiaPos.Z)&&Relief<MiaPos.Z+.65)Q.Z=FMath::Max(Q.Z,Relief);
   }
   if(FMath::Abs(Q.Z-MiaPos.Z)>(Distance<2.?1.55:.54+Dt*6.))continue;
   FHitResult Mur;
   const double Dessus=FMath::Max(MiaPos.Z,Q.Z)+.51;
   if(GetWorld()->LineTraceSingleByChannel(Mur,FVector(MiaPos.X,MiaPos.Y,Dessus)*100,FVector(Q.X+D.X*.22,Q.Y+D.Y*.22,Dessus)*100,ECC_Visibility,Params)&&Mur.ImpactNormal.Z<.55)continue;
   Pas=FVector::Dist2D(Q,MiaPos);MiaPos=Q;MiaCap=FMath::FixedTurn(MiaCap,D.Rotation().Yaw,Dt*520.);break;
  }
 }else MiaCap=FMath::FixedTurn(MiaCap,Dir.Rotation().Yaw,Dt*190.);
 if(Pas<.001&&Course&&MiaCoincee==0.)UE_LOG(LogTemp,Display,TEXT("Mia obstacle pied %.2f sol %.2f relief %.2f"),Moi.Z,MiaPos.Z,Monde.Hauteur(MiaPos.X,MiaPos.Y));
 MiaCoincee=Course&&Pas<.001?MiaCoincee+Dt:0.;
 MiaPhase+=Pas*3.3;
 const double T=GetWorld()->GetTimeSeconds(),G=Course?FMath::Sin(MiaPhase):0.;
 Mia[0]->SetWorldLocationAndRotation(MiaPos*100+FVector(0,0,2.*G*G),FRotator(0,MiaCap,0));
 Mia[1]->SetRelativeRotation(FRotator(MiaEtat==2?-22.+9.*FMath::Sin(6*T):3.*G,Course?0.:12.*FMath::Sin(T*3),MiaEtat==0?9.:0.));
 Mia[2]->SetRelativeRotation(FRotator(0,(Course?3.:9.)*FMath::Sin(12*T),0));
 for(int I=3;I<=4;I++)Mia[I]->SetRelativeRotation(FRotator(-9.*FMath::Abs(G)+6.*FMath::Sin(9*T+I),0,0));
 for(int I=5;I<9;I++){
  const double Swing=(I==5||I==8?1.:-1.)*G;
  Mia[I]->SetRelativeRotation(FRotator(32.*Swing,0,0));
  Mia[I]->SetRelativeLocation(FVector(I<7?17:-19,(I%2)?-7:7,40.-5.*Swing*Swing));
 }
}
