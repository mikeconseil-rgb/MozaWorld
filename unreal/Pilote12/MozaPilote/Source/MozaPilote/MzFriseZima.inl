// Fin de AMzParcoursLave::ConstruireDecor(). Les bouviers de RES345 comptent
// les strates du canyon, une par génération de bêtes (conteur_D.md, § Zima).
// L'aloès en étoile vient du brief de la zone. Pas de panneau rapporté :
// les pigments suivent les deux faces de piles existantes, hors des coulées.
{
	struct FPeintureZima
	{
		enum ETerre { Argile, Ocre, Os, Charbon, NbTerres };
		struct FLot
		{
			TArray<FVector> V, N;
			TArray<int32> I;
		} Lots[NbTerres];
		FVector Ancrage, Droite, Face;
		FVector2D Pied;
		double S = 1., Sens = 1.;
		FRandomStream Usure{34521};

		// Unités de dessin : 100 unités = 4,2 m. Les réserves de pierre
		// en bordure de pile restent visibles même sur la face étroite.
		void Poser(double X, double Z, double Taille, double Orientation = 1.)
		{
			Pied = FVector2D(X,Z);
			S = Taille;
			Sens = Orientation;
		}
		FVector Point(FVector2D P, int32 Couche) const
		{
			return Ancrage + Droite*(4.2*(Pied.X+S*Sens*P.X-50.))
				+ FVector(0,0,4.2*(Pied.Y+S*P.Y)) + Face*(.47+.32*Couche);
		}
		void Facette(ETerre TeinteZ, int32 Couche, FVector2D A, FVector2D B, FVector2D C)
		{
			FLot& LotZ = Lots[TeinteZ];
			const FVector P = Point(A,Couche), Q = Point(B,Couche), R = Point(C,Couche);
			const double Aire = FVector::DotProduct(FVector::CrossProduct(Q-P,R-P),Face);
			if (FMath::Abs(Aire)<.001) return;
			const int32 K = LotZ.V.Num();
			LotZ.V.Append({P,Q,R});
			LotZ.N.Append({Face,Face,Face});
			LotZ.I.Append({K,K+(Aire>0 ? 2 : 1),K+(Aire>0 ? 1 : 2)});
		}
		// Trait continu, la troisième composante est le demi-diamètre du pinceau.
		void Trait(ETerre Terre, int32 Couche, std::initializer_list<FVector> Noeuds)
		{
			const FVector* D = Noeuds.begin();
			FVector2D Gauche(0,0), Droit(0,0);
			for (const FVector* P = D; P != Noeuds.end(); ++P)
			{
				const FVector Tgte = *(P+1 == Noeuds.end() ? P : P+1) - *(P == D ? P : P-1);
				const FVector2D Rayon = FVector2D(-Tgte.Y,Tgte.X).GetSafeNormal()*P->Z;
				const FVector2D Centre(P->X,P->Y);
				if (P!=D)
				{
					Facette(Terre,Couche,Gauche,Droit,Centre+Rayon);
					Facette(Terre,Couche,Droit,Centre-Rayon,Centre+Rayon);
				}
				Gauche = Centre+Rayon;
				Droit = Centre-Rayon;
			}
		}
		void Tache(ETerre Terre, int32 Couche, double X, double Y, double Rx, double Ry)
		{
			FVector2D Centre(X,Y), Avant(X+Rx,Y);
			for (int32 K=1; K<=12; ++K)
			{
				const double A = K*UE_DOUBLE_PI/6.;
				const FVector2D Apres(X+Rx*FMath::Cos(A),Y+Ry*FMath::Sin(A));
				Facette(Terre,Couche,Centre,Avant,Apres);
				Avant = Apres;
			}
		}
		void Bovin(ETerre Robe, bool Veau, double Pas)
		{
			// Le membre éloigné est à demi effacé. Jarret anguleux à
			// l'arrière, genou droit à l'avant, sabot projeté vers l'avant.
			Trait(Robe==Ocre ? Charbon : Argile,0,{{32,26,4},{33,17,2.8},{36+Pas,9,1.8},{40+Pas,1,1.4},{44+Pas,1,.75}});
			Trait(Robe==Ocre ? Charbon : Argile,0,{{59,27,4},{57,17,2.4},{52-Pas,10,1.5},{50-Pas,1,1.3},{54-Pas,1,.85}});
			Trait(Robe,1,{{25,34,1},{18,32,1.25},{13,24,.95},{12,16,.76},{8,11,1.9},{5,10,0}});
			Trait(Robe,1,{{24,30,6},{23,23,5.3},{18,15,2.3},{17,11,1.5},{16-Pas,2,1.3},{20-Pas,1,.95}});
			Trait(Robe,1,{{65,27,5},{66,18,2.5},{69+Pas,12,1.6},{72+Pas,2,1.4},{76+Pas,1,.9}});
			// Le profil du dos remonte vers le garrot, celui du ventre
			// s'arrondit derrière le poitrail. Cou, fanon et chanfrein.
			Trait(Robe,1,{{17,29,1},{19,29,5.5},{25,29,8},{33,28,9},{45,27,9.5},
				{55,28,9.8},{61,29,11.8},{67,29,10},{72,30,6.8},{79,35,4.5}});
			Facette(Robe,1,{65,24},{77,30},{71,16});
			Trait(Robe,1,{{76,35,3},{80,36,5.8},{84,35,5.2},{89,31,3.2},{93,30,2.8}});
			Trait(Robe,1,{{79,38,1.1},{74,38,2.1},{69,40,0}});
			if (!Veau)
			{
				Trait(Os,2,{{80,39,2.5},{74,43,2.2},{68,48,1.6},{64,54,1.1},{63,61,0}});
				Trait(Os,2,{{83,39,2.6},{89,44,2.2},{93,51,1.45},{94,57,.9},{92,64,0}});
			}
			Tache(Charbon,3,83,36.3,1.32,1.15);
			Tache(Charbon,3,91.8,30.5,.93,.7);
			const ETerre TerreClaire = Robe==Os ? Argile : Os;
			Trait(TerreClaire,2,{{66,37,.4},{68,31,1.45},{72,27,.6}});
			Tache(TerreClaire,2,30,31,4.7,3.6);
			Tache(TerreClaire,2,35,27,2.4,1.8);
			Tache(TerreClaire,2,25,27,1.4,1.65);
			Trait(TerreClaire,2,{{57,34,.2},{55,31,1.4},{55,25,.85},{57,23,.1}});
			// Éclats irréguliers de pigment autour des flancs.
			for (int32 K=0; K<17; ++K)
			{
				const double X=Usure.FRandRange(28,62), Y=Usure.FRandRange(22,33);
				Facette(Argile,3,{X,Y},{X+Usure.FRandRange(.65f,2.6f),Y+.37},{X-.26,Y+Usure.FRandRange(.25f,1.1f)});
			}
		}
		void Gardien()
		{
			// Pas en avant, genou fléchi, bâton de compte et bouclier de cuir.
			Trait(Ocre,1,{{16,27,2.7},{11,15,2.1},{3,2,1.25},{8,1,.64}});
			Trait(Os,1,{{17,27,2.8},{23,14,1.95},{24,2,1.25},{30,1,.57}});
			Trait(Os,1,{{17,23,6.2},{17,31,3.2},{19,43,6.1},{21,46,2.3},{22,51,1.9}});
			Tache(Os,1,22,54,4.4,5.4);
			Facette(Os,1,{25,55},{28,53},{25,52});
			Trait(Os,1,{{22,43,2.5},{30,37,1.65},{37,44,1.25}});
			Trait(Os,1,{{33,1,.72},{37,44,1.1},{38,61,.8}});
			Tache(Ocre,2,38,61,1.7,1.8);
			Trait(Ocre,1,{{15,43,2.2},{6,34,1.6},{9,31,1.4}});
			Trait(Argile,2,{{5,17,0},{6,24,4.6},{8,32,5.8},{10,40,4.5},{13,47,0}});
			Trait(Os,3,{{5,17,.2},{6,24,.9},{8,32,.74},{10,40,.93},{13,47,.2}});
			for (int32 K=-2; K<=2; ++K)
				Trait(Ocre,4,{{5.+K,32.-.6+4*K,.47},{11.+K,32.+.6+4*K,.47}});
		}
		void Aloes()
		{
			for (int32 K=-4; K<=4; ++K)
			{
				const double A = K*.39, Lf = (K%2==0 ? 19. : 15.);
				const double X = Lf*FMath::Sin(A), Y = Lf*FMath::Cos(A);
				Trait(K%2==0 ? Ocre : Os,1+(K%2!=0),
					{{0,0,.9},{.32*X,.33*Y+2.2,2.1},{.73*X,.78*Y+1.8,1.12},{X,Y,0}});
			}
		}
		void Peindre(double X, int32 Cote, bool Entree, bool Inverser)
		{
			Face = Entree ? FVector(-1,0,0) : FVector(0,-Cote,0);
			Droite = FVector(Face.Y,-Face.X,0);
			Ancrage = 100.*(FVector(X,23.9*Cote,2.9)+Face*(Entree ? 2.3 : 2.35));
			const double Vers = Inverser ? -1. : 1.;
			Poser(50-50*Vers,0,1,Vers);
			// Lignes de sol dédoublées, lacunes et bâtons de compte.
			for (double Y : {3.,69.,139.})
			{
				Trait(Ocre,0,{{1,Y,.1},{19,Y-1,1.3},{64,Y+.5,1.1},{98,Y,.12}});
				Trait(Os,0,{{8,Y-2,.18},{34,Y-3,.63},{55,Y-2,.19}});
				for (int32 K=0; K<5; ++K)
					Trait(Os,0,{{71.+4*K,Y-4,.6},{73.+4*K,Y-1,.95}});
			}
			Poser(50-50*Vers,73,1,Vers);
			Bovin(Entree ? Ocre : Os,false,2.);
			Poser(50+44*Vers,144,.88,-Vers);
			Bovin(Entree ? Os : Ocre,false,-2.);
			Poser(50-48*Vers,6,.92,Vers);
			Gardien();
			Poser(50-12*Vers,8,.63,Vers);
			Bovin(Os,true,-1.);
			Poser(50+35*Vers,41,.77);
			Aloes();
			Poser(50-28*Vers,120,1.);
			Tache(Ocre,0,0,0,8.3,8.3);
			Tache(Os,1,0,0,5.6,5.6);
		}
	} Peinture;

	for (int32 Cote : {-1,1})
	{
		Peinture.Peindre(14.,Cote,false,Cote>0);
		Peinture.Peindre(14.,Cote,true,Cote<0);
		Peinture.Peindre(116.,Cote,false,Cote<0);
	}
	auto* Frise = NewObject<UProceduralMeshComponent>(this);
	Frise->SetupAttachment(RootComponent);
	Frise->SetMobility(EComponentMobility::Movable);
	Frise->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Frise->SetCastShadow(false);
	Frise->bAffectDistanceFieldLighting = false;
	Frise->RegisterComponent();
	const FLinearColor Pigments[] = {
		{.74f,.18f,.055f}, {1.345f,.607f,.153f}, {1.64f,1.423f,1.02f}, {.013f,.008f,.004f}
	};
	for (int32 K=0; K<FPeintureZima::NbTerres; ++K)
	{
		const auto& Couche = Peinture.Lots[K];
		Frise->CreateMeshSection(K,Couche.V,Couche.I,Couche.N,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
		auto* Terre = Roche(Pigments[K],0.f,.95f,0.f,TEXT("rock_wall_08"),.88f,.25f);
		Terre->SetScalarParameterValue(TEXT("Lueur"),0.f);
		Frise->SetMaterial(K,Terre);
	}
}
