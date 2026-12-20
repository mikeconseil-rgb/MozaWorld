// Capeline en panneaux froncés. Le dos regarde -Y dans le repère importé.
// Les coutures suivent le patron propre au peuple et non le signe de la zone.
void AMzMarcheur::HabillerPeuple(const FString& Peuple)
{
	if (Maillages.Num()!=2 || Peuple==PeuplePorte) return;
	PeuplePorte=Peuple;
	struct FPatron { FColor Drap, Doublure, Galon; int32 NbPlisCape; double Longueur; };
	static const TMap<FString,FPatron> Patrons = {
		{TEXT("Glace"),{{41,59,120},{152,211,228},{253,177,60},8,32}},
		{TEXT("Feu"),{{143,25,31},{53,32,42},{255,113,44},4,28}},
		{TEXT("Pierre"),{{66,60,77},{126,111,106},{237,184,82},5,31}},
		{TEXT("Vent"),{{91,62,134},{180,155,204},{250,223,165},3,37}},
		{TEXT("Eau"),{{17,61,100},{30,154,158},{224,138,87},6,33}},
		{TEXT("Sève"),{{28,75,55},{120,159,65},{238,198,97},7,34}}
	};
	const FPatron* P=Patrons.Find(Peuple);
	UE_LOG(LogTemp,Display,TEXT("Tenues : %s"), *Peuple);
	for (const auto& Tissu : TissusPeuple)
	{
		if (auto* Mat=Tissu.Matiere.Get())
			Mat->SetVectorParameterValue(TEXT("Couleur"),P ? FLinearColor::FromSRGBColor(Tissu.bBord ? P->Doublure : P->Drap) : Tissu.Origine);
	}
	for (int32 H=0;H<2;++H)
	{
		auto* S=Maillages[H];
		auto*& Cape=Capelines[H];
		if (Cape) Cape->ClearAllMeshSections();
		if (!P || !S->GetSkeletalMeshAsset()) continue;
		const FName Os(TEXT("poitrine"));
		const auto& Ref=S->GetSkeletalMeshAsset()->GetRefSkeleton();
		const int32 IndexOs=Ref.FindBoneIndex(Os);
		if (IndexOs==INDEX_NONE) continue;
		if (!Cape)
		{
			auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/Tenues/M_Atelier.M_Atelier"));
			if (!Base) continue;
			FTransform Repos=FTransform::Identity;
			for (int32 I=IndexOs;I!=INDEX_NONE;I=Ref.GetParentIndex(I)) Repos*=Ref.GetRefBonePose()[I];
			Cape=NewObject<UProceduralMeshComponent>(this);
			Cape->SetupAttachment(S,Os);
			Cape->SetRelativeTransform(Repos.Inverse());
			Cape->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Cape->SetCanEverAffectNavigation(false);
			Cape->SetVisibility(S->IsVisible());
			Cape->RegisterComponent();
			for (int32 J=0;J<3;++J)
			{
				auto* M=UMaterialInstanceDynamic::Create(Base,Cape);
				M->SetScalarParameterValue(TEXT("Trame"),J==2 ? 0.f : 1.f);
				M->SetScalarParameterValue(TEXT("Grain"),.15f);
				M->SetScalarParameterValue(TEXT("Metal"),J==2 ? .48f : 0.f);
				M->SetScalarParameterValue(TEXT("Rugosite"),J==2 ? .36f : .84f);
				M->SetScalarParameterValue(TEXT("Emissif"),J==2 ? .14f : .048f);
				Cape->SetMaterial(J,M);
			}
		}
		const double K=H==1 ? .70 : 1.;
		const double Haut=H==1 ? 101. : 153.;
		const int32 NbPlisCape=P->NbPlisCape;
		// Le col enveloppe la nuque et le bas se déploie derrière la ceinture.
		auto Point=[&](double U,double V)
		{
			const double A=U*(2.98-.52*V);
			const double W=FMath::Abs(U);
			const double Onde=FMath::Cos(PI*NbPlisCape*U);
			double L=P->Longueur;
			switch(NbPlisCape)
			{
				case 8: L+=3.*FMath::Abs(Onde)-6.*W; break; // glaçons
				case 4: L+=8.*(1.-W)-4.*FMath::Abs(Onde); break; // cloche
				case 5: L-=3.*FMath::FloorToDouble(W*3.); break; // gradins
				case 3: L+=10.*U-5.*W; break; // voile en biais
				case 6: L+=3.*FMath::Sin(U*10.)-4.*W; break;
				case 7: L+=4.*Onde-6.*W; break; // feuilles
			}
			const double Rayon=11.+14.*(1.-FMath::Exp(-7.*V))+5.*V+Onde*V*1.6;
			const double Epaule=FMath::Square(FMath::Sin(A))*(H==1?10.:5.)*(1.-FMath::Exp(-10.*V));
   return FVector(K*(11.+17.*(1.-FMath::Exp(-8.*V))+2.*V+Epaule)*FMath::Sin(A),
				-K*(Rayon+.4*Epaule)*FMath::Cos(A),Haut-K*(V*(L+(1.-W)*(NbPlisCape==3?12.:NbPlisCape==8?8.:NbPlisCape==5?5.:0.))*(1.-.34*FMath::Square(FMath::Sin(A)))+2.*W));
		};
		for (int32 J=0;J<3;++J)
		{
			auto* M=CastChecked<UMaterialInstanceDynamic>(Cape->GetMaterial(J));
			M->SetVectorParameterValue(TEXT("Couleur"),FLinearColor::FromSRGBColor(J==0 ? P->Drap : J==1 ? P->Doublure : P->Galon));
			TArray<FVector> Sommets,Normales;
			TArray<FVector2D> UV;
			TArray<int32> Faces;
			constexpr int32 N=84;
			const double Bords[]={0.,.08,.16,.24,.34,.46,.60,.72,.81,.84,.94,.97,1.};
			for(int32 R=0;R<12;++R) for(int32 I=0;I<N;++I)
			{
				const int32 Section=(R==8 || R==10 || I==1 || I==N-2) ? 2 :
					(R==9 || R==0 || I==0 || I==N-1) ? 1 : 0;
				if(Section!=J) continue;
				const int32 Debut=Sommets.Num();
				for(int32 Q=0;Q<4;++Q)
				{
					const double U=2.*(I+Q%2)/N-1.,V=Bords[R+Q/2];
					Sommets.Add(Point(U,V));
					UV.Add(FVector2D(U,V));
					const FVector DU=Point(U+.003,V)-Point(U-.003,V);
					const FVector DV=Point(U,V+.003)-Point(U,V-.003);
					Normales.Add(FVector::CrossProduct(DV,DU).GetSafeNormal());
				}
				for(int32 Coin : {0,1,2,2,1,3,2,1,0,3,1,2}) Faces.Add(Debut+Coin);
			}
			   // Broderie en relief, cousue sur le patron. Les deux pans portent le
   // même signe, inversé au pli. Les points de couture suivent les fronces.
   if(J==2) for(int Cote:{-1,1}) for(int Dos:{0,1}){
    auto Fil=[&](double X0,double Y0,double X1,double Y1){
     const FVector2D Delta(X1-X0,Y1-Y0);
     const FVector2D Perp=FVector2D(-Delta.Y,Delta.X).GetSafeNormal()*.059;
     const int Nb=FMath::Max(2,FMath::CeilToInt(Delta.Size()*9.));
     for(int Q=0;Q<=Nb;++Q){
      const FVector2D Centre=FVector2D(X0,Y0)+Delta*(double(Q)/Nb);
      const int Premiere=Sommets.Num();
      for(int Face:{-1,1}){
       const FVector2D C=Centre+Perp*Face;
       const double U=Cote*((Dos?.245:.837)+C.X*(Dos?.122:.092)), V=.51+C.Y*(Dos?.27:.24);
       const FVector DU=Point(U+.003,V)-Point(U-.003,V);
       const FVector DV=Point(U,V+.003)-Point(U,V-.003);
       const FVector Normale=FVector::CrossProduct(DV,DU).GetSafeNormal();
       Sommets.Add(Point(U,V)+Normale*(.26*K));
       Normales.Add(Normale);
       UV.Add(FVector2D(U,V));
      }
      if(Q>0)for(int Coin:{0,1,2,2,1,3,2,1,0,3,1,2})Faces.Add(Premiere-2+Coin);
     }
    };
    switch(NbPlisCape){
     case 8: // Sonde à glace
      Fil(0,-1,0,1);Fil(-.78,-.34,.78,-.34);Fil(-.64,.4,0,1);Fil(0,1,.64,.4);break;
     case 4: // Enclume
      Fil(-1,-.68,1,-.68);Fil(-1,-.68,.53,.72);Fil(1,-.68,-.53,.72);Fil(-.78,.72,.78,.72);break;
     case 5: // Compas
      Fil(-.86,.91,0,-.95);Fil(0,-.95,.86,.91);Fil(-.72,.28,.72,.28);break;
     case 3: // Aviron
      Fil(-.75,.82,.85,-.97);Fil(-.75,.82,-.15,.65);Fil(-.75,.82,-.61,.14);Fil(-.61,.14,0,0);Fil(-.15,.65,0,0);break;
     case 6: // Vannes
      for(int F:{-1,1}){Fil(.63*F,-.89,.63*F,.89);Fil(-.63,F*.32,.63,F*.32);}break;
     case 7: // Rameau
      Fil(0,-.97,0,.95);for(int F:{-1,1}){Fil(0,.58,.81*F,-.03);Fil(0,-.1,.56*F,-.64);}break;
    }
   }
   Cape->CreateMeshSection(J,Sommets,Faces,Normales,UV,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
		}
		// Arpenteurs du Roy. Équipement dans le repère de la poitrine (cm).
		// L'étui monte du côté opposé à la caméra d'épaule. Les jalons restent
		// derrière l'écharpe et libèrent le bras du fusil et l'axe du viseur.
		if (Peuple==TEXT("Pierre") && !FParse::Param(FCommandLine::Get(),TEXT("MzSansJalons")))
		{
			auto* Atelier=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/Tenues/M_Atelier.M_Atelier"));
			if (!Atelier) continue;
			const FColor Tons[]={{65,38,32},{232,176,74},{248,231,183},{182,33,25}};
			for(int32 Lot=0;Lot<4;++Lot)
			{
				auto* Matiere=Cast<UMaterialInstanceDynamic>(Cape->GetMaterial(3+Lot));
				if (!Matiere)
				{
					Matiere=UMaterialInstanceDynamic::Create(Atelier,Cape);
					Matiere->SetVectorParameterValue(TEXT("Couleur"),FLinearColor::FromSRGBColor(Tons[Lot]));
					Matiere->SetScalarParameterValue(TEXT("Metal"),Lot==1?.55f:0.f);
					Matiere->SetScalarParameterValue(TEXT("Rugosite"),Lot==1?.34f:.68f);
					Matiere->SetScalarParameterValue(TEXT("Emissif"),Lot==0?.035f:.14f);
					Matiere->SetScalarParameterValue(TEXT("Grain"),.13f);
					Cape->SetMaterial(3+Lot,Matiere);
				}
				TArray<FVector> Verts,Normes;
				TArray<FVector2D> Coords;
				TArray<int32> Tris;
				const FVector Origine(0.,0.,Haut);
				auto Tourner=[&](int32 Teinte,FVector A,FVector B,double RA,double RB)
				{
					if (Lot!=Teinte) return;
					const FVector Axe=(B-A).GetSafeNormal();
					FVector X,Y;
					Axe.FindBestAxisVectors(X,Y);
					Y=FVector::CrossProduct(Axe,X);
					const int32 Deb=Verts.Num();
					constexpr int32 Seg=12;
					for (int32 I=0;I<=Seg;++I)
					{
						const double Angle=2.*PI*I/Seg;
						const FVector D=X*FMath::Cos(Angle)+Y*FMath::Sin(Angle);
						const FVector N=(D*(B-A).Size()+Axe*(RA-RB)).GetSafeNormal();
						Verts.Add(Origine+(A+D*RA)*K);
						Verts.Add(Origine+(B+D*RB)*K);
						Normes.Add(N); Normes.Add(N);
						Coords.Add(FVector2D(double(I)/Seg,0.)); Coords.Add(FVector2D(double(I)/Seg,1.));
						if (I<Seg)
							for (int32 Coin:{0,1,2,2,1,3}) Tris.Add(Deb+2*I+Coin);
						if (I>0 && I<Seg-1)
							for (int32 Coin:{0,2*I,2*I+2,1,2*I+3,2*I+1}) Tris.Add(Deb+Coin);
					}
				};
				// Fourreau de cuir cerclé de laiton, deux sangles d'arrimage.
				const FVector Bord(21.,-26.,-5.);
				const FVector AxeEtui(.75,.17,.66);
				const FVector Travers(.66,0.,-.75);
				Tourner(0,Bord-AxeEtui*49.,Bord,4.8,6.);
				for(double D:{-49.,-44.,-28.,-9.,-2.})
				{
					const FVector T=Bord+AxeEtui*D;
					const double Rayon=6.35+.024*D;
					Tourner(1,T,T+AxeEtui*1.7,Rayon,Rayon);
				}
				for(double D:{-9.,-34.})
				{
					const FVector T=Bord+AxeEtui*D;
					Tourner(0,T,T+FVector(0.,22.,1.),3.,2.3);
				}
				// Départs décalés pour séparer les mires même en contre-jour.
				for(int32 Jalon:{-1,1})
				{
					const FVector Orig=Bord+Travers*(2.8*Jalon);
					const FVector Ax=(AxeEtui+Travers*(.095*Jalon)).GetSafeNormal();
					const int32 Marques=Jalon==1?10:8;
					for(int32 J=0;J<Marques;++J)
						Tourner(3-J%2,Orig+Ax*(6.*J),Orig+Ax*(6.*(J+1)),1.92,1.92);
					const FVector Bout=Orig+Ax*(6.*Marques);
					Tourner(1,Bout,Bout+Ax*2.,2.15,2.15);
					if(Jalon==1)
					{
						// Traverse de visée avec encoche centrale.
						for(double Cote:{-1.,1.})
						{
							const FVector Viseur=Bout+Travers*(7.*Cote);
							Tourner(1,Bout,Viseur,1.1,1.1);
							Tourner(0,Viseur,Viseur+Ax*3.8,1.4,.72);
						}
					}
				}
				// Chaîne graduée sur le plastron, terminée par un fil à plomb.
				for(double Signe:{-1.,1.})
				{
					auto Lien=[&](double T){
						return FVector(Signe*17.*(1.-T),13.+12.*T+3.*FMath::Sin(PI*T),-6.-13.*T);
					};
					for(int32 J=0;J<10;++J)
					{
						const double Ep=J%3==0?1.15:.63;
						Tourner(1,Lien(J*.1),Lien((J+1)*.1),Ep,Ep);
					}
				}
				Tourner(1,{0.,25.,-19.},{0.,25.,-23.},.64,.64);
				Tourner(1,{0.,25.,-23.},{0.,25.,-25.},1.2,2.6);
				Tourner(1,{0.,25.,-25.},{0.,25.,-31.},2.6,.13);
				Cape->CreateMeshSection(3+Lot,Verts,Tris,Normes,Coords,TArray<FColor>(),TArray<FProcMeshTangent>(),false);
			}
		}
	}
}
