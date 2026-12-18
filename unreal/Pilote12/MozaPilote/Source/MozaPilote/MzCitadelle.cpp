// Saint-David-de-Falardeau (CIT) : enceinte de pierre a chemin de ronde sur la butte, dix tours (trois ou l'on monte au sommet),
// porte fortifiee, deux pans ecroules franchis par des passerelles de bois, village (cabane de rondins, auberge, forge), foret de conifères
// enneigés, cairns aux points de vue. Le plan (rayon, porte, village, collines, chemins) vient de Donnees/CIT/plan.json,
// ecrit par outils/relief_CIT.py ; la foret suit Donnees/CIT/foret.png. Tout ce qu'on touche a une collision.
#include "MzZone.h"
#include "MzEtendard.h"
#include "ProceduralMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/CollisionProfile.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Misc/FileHelper.h"
#include "Misc/PackageName.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "IImageWrapper.h"
#include "IImageWrapperModule.h"
#include "Modules/ModuleManager.h"

namespace
{
	struct FSecC { TArray<FVector> P, N; TArray<int32> T; TArray<FColor> C; };
	FColor Lin(float r, float g, float b) { return FColor(uint8(FMath::Clamp(r, 0.f, 1.f) * 255), uint8(FMath::Clamp(g, 0.f, 1.f) * 255), uint8(FMath::Clamp(b, 0.f, 1.f) * 255), 255); }
	float Hache(float x, float y) { const float s = FMath::Sin(x * 127.1f + y * 311.7f) * 43758.5453f; return s - FMath::FloorToFloat(s); }
	// À quatorze mètres du mur, la voie rejoint le premier segment
	// du chemin du village. Même tracé pour le sol et la vue de contrôle.
	float DeversPorte(float Avance) { return -.1f*FMath::Max(Avance-14.f,0.f); }

	// constructeur : 3 sections visibles (0 pierre, 1 bois/arbres en couleurs de sommet, 2 braises), une de collision
	struct FBloc
	{
		FSecC S[27]; // 13..19 veilles, 20..26 bois calcinés
		 /* 0 pierre (muraille), 1 bois peint par sommet, 2 braise, 3 rondins, 4 bardeaux, 5 roche, 6 granite du parement, 7 neige, 8 pierre polie, 9 empreintes, 10 fanaux, 11 congères, 12 cloche */ FSecC SC; int32 Cur = 0; FColor Coul = FColor::White; bool bCol = true, bVis = true;
		static void Ajout(FSecC& s, const FVector& a, const FVector& b, const FVector& c, const FColor& Co)
		{
			const FVector n = FVector::CrossProduct(b - a, c - a).GetSafeNormal();
			const int32 i = s.P.Num(); s.P.Add(a * 100.0); s.P.Add(b * 100.0); s.P.Add(c * 100.0);
			s.N.Add(n); s.N.Add(n); s.N.Add(n); s.C.Add(Co); s.C.Add(Co); s.C.Add(Co);
			s.T.Add(i); s.T.Add(i + 2); s.T.Add(i + 1);
		}
		void Tri(const FVector& A, const FVector& B, const FVector& C) { if (bVis) Ajout(S[Cur], A, B, C, Coul); if (bCol) Ajout(SC, A, B, C, Coul); }
		void Quad(const FVector& A, const FVector& B, const FVector& C, const FVector& D) { Tri(A, B, C); Tri(A, C, D); }
		void Face(const FVector& C, const FVector& a, const FVector& b) { Quad(C - a - b, C + a - b, C + a + b, C - a + b); }
		void BoxV(const FVector& C, const FVector& ux, const FVector& uy, const FVector& uz)
		{
			Face(C + ux, uy, uz); Face(C - ux, uz, uy); Face(C + uy, uz, ux); Face(C - uy, ux, uz); Face(C + uz, ux, uy); Face(C - uz, uy, ux);
		}
		// boite : centre, demi-tailles (le long de l'azimut, en travers, en hauteur), azimut en degres
		void Box(const FVector& C, const FVector& H, float Az = 0)
		{
			const float c = FMath::Cos(FMath::DegreesToRadians(Az)), s = FMath::Sin(FMath::DegreesToRadians(Az));
			BoxV(C, FVector(c, s, 0) * H.X, FVector(-s, c, 0) * H.Y, FVector(0, 0, H.Z));
		}
		// boite entre deux hauteurs
		void BoxZ(const FVector2D& P, float z0, float z1, float hx, float hy, float Az) { Box(FVector(P.X, P.Y, (z0 + z1) * 0.5f), FVector(hx, hy, (z1 - z0) * 0.5f), Az); }
		void Poutre(const FVector& A, const FVector& B, float w, float h)
		{
			const FVector D = B - A; const float L = D.Size(); if (L < 1e-3f) return; const FVector dir = D / L;
			FVector cote = FVector::CrossProduct(dir, FVector(0, 0, 1)); if (cote.SizeSquared() < 1e-4) cote = FVector(1, 0, 0); cote.Normalize();
			BoxV((A + B) * 0.5, dir * (L * 0.5f), cote * (w * 0.5f), FVector::CrossProduct(dir, cote).GetSafeNormal() * (h * 0.5f));
		}
		void Tronc(int32 n, const FVector& C0, float r0, float z1, float r1, float Rot = 0.f, const FColor* CoulHaut = nullptr)
		{
			auto Pt = [&](int32 k, float r, float z) { const float a = FMath::DegreesToRadians(Rot + k * 360.f / n); return FVector(C0.X + r * FMath::Cos(a), C0.Y + r * FMath::Sin(a), z); };
			const FColor Bas = Coul;
			for (int32 k = 0; k < n; k++)
			{
				const FVector A = Pt(k, r0, C0.Z), B = Pt(k + 1, r0, C0.Z);
				if (CoulHaut)
				{
					// cone dont la pointe a une autre couleur (neige sur les branches) : triangles a couleur par sommet
					const FVector Hh = FVector(C0.X, C0.Y, z1); const FVector n0 = FVector::CrossProduct(B - A, Hh - A).GetSafeNormal();
					if (bVis) { FSecC& s = S[Cur]; const int32 i = s.P.Num(); s.P.Add(A * 100.0); s.P.Add(B * 100.0); s.P.Add(Hh * 100.0); s.N.Add(n0); s.N.Add(n0); s.N.Add(FVector(0, 0, 1)); s.C.Add(Bas); s.C.Add(Bas); s.C.Add(*CoulHaut); s.T.Add(i); s.T.Add(i + 2); s.T.Add(i + 1); }
					if (bCol) Ajout(SC, A, B, Hh, Bas);
				}
				else if (r1 <= 1e-3f) Tri(A, B, FVector(C0.X, C0.Y, z1));
				else { Quad(A, B, Pt(k + 1, r1, z1), Pt(k, r1, z1)); Tri(FVector(C0.X, C0.Y, z1), Pt(k, r1, z1), Pt(k + 1, r1, z1)); }
			}
		}
		// escalier droit : de A (bas) vers B (haut) au sol, marches de hauteur ~1/3 m, massif plein dessous jusqu'a zBas
		void Escalier(const FVector2D& A, const FVector2D& B, float z0, float z1, float Larg, float zBas)
		{
			const int32 n = FMath::Max(1, FMath::CeilToInt((z1 - z0) / 0.34f)); const FVector2D D = B - A; const float Az = FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X)), L = D.Size() / n;
			for (int32 i = 0; i < n; i++) { const FVector2D P = A + D * ((i + 0.5f) / n); BoxZ(P, zBas, z0 + (z1 - z0) * (i + 1) / n, L * 0.5f + 0.01f, Larg * 0.5f, Az); }
		}
	};

	bool LirePngC(const FString& F, TArray64<uint8>& Brut, int32& L)
	{
		TArray<uint8> D; if (!FFileHelper::LoadFileToArray(D, *F)) return false;
		IImageWrapperModule& M = FModuleManager::LoadModuleChecked<IImageWrapperModule>(TEXT("ImageWrapper"));
		TSharedPtr<IImageWrapper> I = M.CreateImageWrapper(EImageFormat::PNG);
		if (!I.IsValid() || !I->SetCompressed(D.GetData(), D.Num()) || !I->GetRaw(ERGBFormat::Gray, 8, Brut)) return false;
		L = I->GetWidth(); return true;
	}
	FVector2D Pol(float r, float AzDeg) { return FVector2D(r * FMath::Cos(FMath::DegreesToRadians(AzDeg)), r * FMath::Sin(FMath::DegreesToRadians(AzDeg))); }
	FVector2D V2(const TSharedPtr<FJsonValue>& V) { const auto& A = V->AsArray(); return FVector2D(A[0]->AsNumber(), A[1]->AsNumber()); }

	// Ces deux détails doivent rester identifiables lorsque l'enceinte
	// se couvre de cendre ou de givre. Même rampe que le bois à ±0,5.
	void PatineCIT(UProceduralMeshComponent* Finitions, float Etat)
	{
		const float Cendre=FMath::Clamp((-Etat-.5f)/6.f,0.f,1.f);
		const float Givre=FMath::Clamp((Etat-.5f)/6.f,0.f,1.f);
		static const FName ParamCendre(TEXT("Cendre")), ParamGivre(TEXT("Givre"));
		auto Regler = [&](int32 Section,float Gris,float Gel)
		{
			auto* Mat=Cast<UMaterialInstanceDynamic>(Finitions->GetMaterial(Section));
			if(!Mat) return;
			if(Mat->K2_GetScalarParameterValue(ParamCendre)!=Gris)
				Mat->SetScalarParameterValue(ParamCendre,Gris);
			if(Mat->K2_GetScalarParameterValue(ParamGivre)!=Gel)
				Mat->SetScalarParameterValue(ParamGivre,Gel);
		};
		// La neige tassée conserve une ombre bleutée sous la poudreuse.
		// Le bronze du relief prend moins de suie que le bois du tympan.
		Regler(9,Cendre+.19f*Givre,.035f*Givre);
		Regler(12,.14f*Cendre,Givre);
	}

	// pieces d'une tour de l'enceinte (repere : centre P, azimut radial Az)
	const float TOUR = 5.f, H_MUR = 8.f, H_TOUR = 15.f, EP_MUR = 4.f;
}

void AMzZone::HabillerCIT()
{
	FString Texte; TSharedPtr<FJsonObject> Plan;
	if (!FFileHelper::LoadFileToString(Texte, *(DossierZone / TEXT("plan.json"))) || !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texte), Plan) || !Plan.IsValid())
	{ UE_LOG(LogTemp, Warning, TEXT("MozaPilote : plan de Saint-David illisible")); return; }
	auto Matiere = [](const TCHAR* NomM) -> UMaterialInterface* { const FString C = FString::Printf(TEXT("/Game/MozaPilote/%s"), NomM); return FPackageName::DoesPackageExist(C) ? LoadObject<UMaterialInterface>(nullptr, *(C + TEXT(".") + NomM)) : nullptr; };
	UMaterialInterface* Pierre = Matiere(TEXT("M_MzPierre")); UMaterialInterface* Bois = Matiere(TEXT("M_MzCouleur")); if (!Bois) Bois = Matiere(TEXT("M_MzSol"));
	UMaterialInterface* Braise = Matiere(TEXT("M_MzLanterne"));
	UMaterialInterface* CouleurLocale=Bois;
	if (Bois && Bois->GetName() == TEXT("M_MzCouleur")) { BoisDyn = UMaterialInstanceDynamic::Create(Bois, this); Bois = BoisDyn; }
	RayonCIT = Plan->GetNumberField(TEXT("enceinte")); PorteCIT = Plan->GetNumberField(TEXT("porte")); VillageCIT = V2(Plan->GetField<EJson::Array>(TEXT("village")));
	for (const auto& Cc : Plan->GetArrayField(TEXT("collines"))) SommetsCIT.Add(V2(Cc->AsObject()->GetField<EJson::Array>(TEXT("p"))));
	for (const auto& Cc : Plan->GetArrayField(TEXT("chemins"))) { TArray<FVector2D> L; for (const auto& P : Cc->AsObject()->GetArrayField(TEXT("pts"))) L.Add(V2(P)); CheminsCIT.Add(L); }
	const float Hp = Hauteur(0, 0); SolCIT = Hp; const float Re = RayonCIT;
	FRandomStream Rs(1931);
	FBloc B;
	// modeles Poly Haven (CC0) poses en instances Nanite : pied du modele (centre du bas de sa boite) en Pm metres
	TMap<FString, UInstancedStaticMeshComponent*> Ismes;
	auto Ism = [&](const FString& Id, const FString& Part) -> UInstancedStaticMeshComponent*
	{
		const FString Cle = Id + Part; if (UInstancedStaticMeshComponent** T = Ismes.Find(Cle)) return *T;
		UStaticMesh* M = LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/MozaPilote/PolyHaven/Modeles/%s/%s/StaticMeshes/%s%s.%s%s"), *Id, *Id, *Id, *Part, *Id, *Part));
		UInstancedStaticMeshComponent* C = nullptr;
		if (M) { C = NewObject<UInstancedStaticMeshComponent>(this); C->SetupAttachment(RootComponent); C->SetStaticMesh(M); C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->bAffectDistanceFieldLighting = false; C->SetCullDistances(0, 14000); C->RegisterComponent(); C->SetWorldLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator); }
		Ismes.Add(Cle, C); return C;
	};
	// modele centre en Cm (m), axe X le long de Ax, dimensions Dm (m) : sert a sculpter le troll en rochers
	auto Sculpter = [&](const FString& Id, const FVector& Cm, const FVector& Ax, const FVector& Dm, float Roule)
	{
		UInstancedStaticMeshComponent* C = Ism(Id, TEXT("")); if (!C) return;
		const FBoxSphereBounds Bo = C->GetStaticMesh()->GetBounds(); const FVector Ec = Dm * 100.f / (Bo.BoxExtent * 2.f);
		const FQuat Q = FRotationMatrix::MakeFromXZ(Ax.GetSafeNormal(), FVector(0, 0, 1)).ToQuat() * FQuat(FVector(1, 0, 0), FMath::DegreesToRadians(Roule));
		C->AddInstance(FTransform(Q, Cm * 100.f - Q.RotateVector(Bo.Origin * Ec), Ec), true);
	};
	auto Poser = [&](const FString& Id, const FVector& Pm, float Yaw, float Ech, std::initializer_list<const TCHAR*> Parts = { TEXT("") })
	{
		UInstancedStaticMeshComponent* C0 = Ism(Id, TEXT("")); if (!C0) return;
		const FBoxSphereBounds Bo = C0->GetStaticMesh()->GetBounds(); const FVector Pied(Bo.Origin.X, Bo.Origin.Y, Bo.Origin.Z - Bo.BoxExtent.Z); const FRotator R(0, Yaw, 0);
		const FTransform T(R, Pm * 100.f - R.RotateVector(Pied * Ech), FVector(Ech));
		for (const TCHAR* Pa : Parts) if (UInstancedStaticMeshComponent* C = Ism(Id, Pa)) C->AddInstance(T, true);
	};
	const FColor C_BOIS = Lin(.28f, .17f, .10f), C_BOIS2 = Lin(.36f, .23f, .13f), C_ECORCE = Lin(.78f, .76f, .70f), C_BARDEAU = Lin(.16f, .12f, .10f), C_FER = Lin(.06f, .06f, .065f);
	// rondin : cylindre couche a sept faces (cabanes, passerelles)
	auto Rondin = [&](const FVector& A, const FVector& Bp, float r)
	{
		const FVector Dd = (Bp - A).GetSafeNormal(); FVector U = FVector::CrossProduct(Dd, FVector(0, 0, 1)); if (U.SizeSquared() < 1e-4) U = FVector(1, 0, 0); U.Normalize(); const FVector Vv = FVector::CrossProduct(Dd, U);
		const int32 n = 7;
		for (int32 k = 0; k < n; k++)
		{
			const float a0 = 2 * PI * k / n, a1 = 2 * PI * (k + 1) / n; const FVector p0 = (U * FMath::Cos(a0) + Vv * FMath::Sin(a0)) * r, p1 = (U * FMath::Cos(a1) + Vv * FMath::Sin(a1)) * r;
			B.Tri(A + p0, A + p1, Bp + p1); B.Tri(A + p0, Bp + p1, Bp + p0);
			B.Tri(A, A + p1, A + p0); B.Tri(Bp, Bp + p0, Bp + p1); // bouts sciés
		}
	};
	// Parement remonté avec les pierres de la cathédrale. Les blocs sont
	// grenus dans la masse, avec des angles émoussés et une assise humide.
	auto Parement = [&](const FVector2D& O, const FVector2D& D, const FVector2D& Nf, float L, float z0, float z1, float Ep, int32 Graine)
	{
		FRandomStream Rp(Graine);
		const bool bc = B.bCol;
		const int32 cc = B.Cur;
		const FColor co = B.Coul;
		B.bCol = false;
		const bool Retour = D.Y*Nf.X - D.X*Nf.Y < 0;
		auto Local = [&](float U,float Z,float Prof) { return FVector(O+D*U+Nf*(Ep+Prof),Z); };
		auto Face = [&](FVector A,FVector P,FVector Q,FVector R)
		{
			if (Retour) B.Quad(A,R,Q,P);
			else B.Quad(A,P,Q,R);
		};
		for (float Z = z0; Z < z1 - .07f;)
		{
			const float Taille = Rp.FRandRange(.31f,.73f);
			const float Haut = Z+Taille+.18f<z1 ? Taille : z1-Z;
			for (float U=0; U<L-.07f;)
			{
				const float Longueur = Rp.FRandRange(.52f,Rp.FRand()<.19f ? 2.1f : 1.39f);
				const float Largeur = U+Longueur+.31f<L ? Longueur : L-U;
				const float Epaisseur = Rp.FRandRange(.032f,.081f);
				const float Creux = Rp.FRandRange(.008f,.02f);
				const float Bas = Z+.007f, Dessus=Z+Haut-.008f;
				const float Gauche=U+.008f, Droite=U+Largeur-.009f;
				const float Teinte = Rp.FRandRange(.22f,.47f)*FMath::Clamp(.57f+(Z-z0)/2.f,.57f,1.f);
				const float Fer=Rp.FRandRange(-.15f,.21f);
				B.Cur=6;
				B.Coul=Lin(Teinte*(.92f+Fer),Teinte*.985f,Teinte*(1.05f-Fer));
				// Une face et deux chanfreins par côté. Pas de boîte cachée dans le mur.
				const FVector2D Coins[]={{Gauche,Bas},{Droite,Bas},{Droite,Dessus},{Gauche,Dessus}};
				FVector Bord[4], Interieur[4], Pied[4];
				for (int32 K=0;K<4;++K)
				{
					const float Usure=Creux*Rp.FRandRange(.65f,Rp.FRand()<.086f ? 4.7f : 1.65f);
					const float X=Coins[K].X+Rp.FRandRange(-.006f,.006f), Y=Coins[K].Y+Rp.FRandRange(-.006f,.006f);
					Pied[K]=Local(X,Y,-.011f);
					Bord[K]=Local(X,Y,Epaisseur-Creux);
					Interieur[K]=Local(X+(K==0 || K==3 ? Usure : -Usure),Y+(K<2 ? Usure : -Usure),Epaisseur);
				}
				Face(Interieur[0],Interieur[1],Interieur[2],Interieur[3]);
				for(int32 K=0;K<4;++K)
				{
					const int32 J=(K+1)%4;
					Face(Interieur[K],Bord[K],Bord[J],Interieur[J]);
					Face(Bord[K],Pied[K],Pied[J],Bord[J]);
				}
				U+=Largeur;
			}
			Z+=Haut;
		}
		// Le bandeau de granite conserve une fine ligne de neige. Aux joints
		// discontinus se forment de petites grappes de glaçons effilés.
		const float Az=FMath::RadiansToDegrees(FMath::Atan2(D.Y,D.X));
		for (float U=0;U<L-.1f;)
		{
			const float Largeur=FMath::Min(L-U,Rp.FRandRange(1.54f,2.9f));
			const float Haut=z1-.17f;
			B.Cur=6;
			B.Coul=Lin(.32f,.28f,.2f);
			B.Box(Local(U+Largeur*.5f,Haut,.12f),FVector(Largeur*.5f-.012f,.18f,.112f),Az);
			B.Cur=7;
			B.Coul=FColor::White;
			B.Box(Local(U+Largeur*.5f,Haut+.126f,.135f),FVector(Largeur*.5f,.193f,.033f),Az);
			if (Rp.FRand()<.37f)
			{
				for(int32 J=0;J<6;++J)
				{
					const float W=Rp.FRandRange(.015f,.054f);
					const FVector Racine=Local(U+J*.084f,Haut+.11f,.318f);
					const FVector Pointe=Racine-FVector(0,0,W*Rp.FRandRange(4.f,14.f));
					B.Cur=1;
					B.Coul=Lin(.55f,.77f,.93f);
					for(int32 K=0;K<5;++K)
						B.Tri(Racine+FVector(Pol(W,72.f*(K+1)),0),Racine+FVector(Pol(W,72.f*K),0),Pointe);
				}
			}
			U+=Largeur;
		}
		B.bCol=bc; B.Cur=cc; B.Coul=co;
	};

	// Le signal des amoureux : une paire de lanternes, une seule éclairée.
	// La ferronnerie protège le verre et dessine une ogive par-dessus le feu.
	auto Signal = [&](FVector CentreFeu, FVector2D Exterieur, bool Allume)
	{
		const FVector Vers(Exterieur,0), Verticale(0,0,1);
		const FVector Cote = FVector::CrossProduct(Verticale,Vers);
		const bool AvantCol = B.bCol;
		const int32 AvantCur = B.Cur;
		const FColor AvantCoul = B.Coul;
		B.bCol=false;
		B.Cur=1;
		B.Coul=C_FER;
		auto PointFeu=[&](float X,float Y,float Z)
		{
			return CentreFeu+Vers*X+Cote*Y+Verticale*Z;
		};
		B.Poutre(PointFeu(-1.16f,0,.8f), PointFeu(.18f,0,.8f),.08f,.08f);
		B.Poutre(PointFeu(-1.13f,0,.19f), PointFeu(-.41f,0,.8f),.06f,.06f);
		B.Poutre(PointFeu(-.87f,0,-.3f), PointFeu(-.87f,0,.99f),.085f,.085f);
		B.Poutre(PointFeu(0,0,.82f),PointFeu(0,0,.45f),.032f,.032f);
		B.Tronc(8,PointFeu(0,0,-.36f),.11f,CentreFeu.Z-.26f,.235f);
		B.Tronc(8,PointFeu(0,0,.25f),.33f,CentreFeu.Z+.46f,.064f);
		B.Coul=Lin(.58f,.27f,.058f);
		for (float Z : {-.27f,.24f})
			B.Tronc(8,PointFeu(0,0,Z),.25f,CentreFeu.Z+Z+.037f,.25f);
		B.Cur=Allume ? 2 : 1;
		B.Coul=Allume ? FColor::White : Lin(.014f,.052f,.088f);
		B.Tronc(8,PointFeu(0,0,-.25f),.169f,CentreFeu.Z+.25f,.187f);
		B.Cur=1;
		B.Coul=C_FER;
		for (int32 J=0;J<8;++J)
		{
			const FVector Pied=PointFeu(0,0,-.26f)+FVector(Pol(.209f,45.f*J),0);
			const FVector Tete=PointFeu(0,0,.26f)+FVector(Pol(.238f,45.f*J),0);
			B.Poutre(Pied,Tete,.026f,.026f);
			B.Poutre(Pied+Verticale*.27f,Tete+FVector(Pol(.091f,45.f*J+90.f),0),.018f,.018f);
		}
		if(Allume) AjouterLumiere(CentreFeu,FLinearColor(1.f,.38f,.11f),2.35f,4.9f,0);
		B.bCol=AvantCol;
		B.Cur=AvantCur;
		B.Coul=AvantCoul;
	};


	// La neige s'accumule à l'abri des saillies. Même grille lissée pour
	// les remblais contre la maçonnerie et les congères le long du chemin.
	FSecC& GrilleNeige = B.S[11];
	auto Nappe = [&](int32 Longueur, int32 Largeur, const auto& Echantillon)
	{
		const int32 Debut=GrilleNeige.P.Num();
		auto Index = [&](int32 Ligne, int32 Colonne) { return Debut+Ligne*(Largeur+1)+Colonne; };
		for (int32 Ligne=0; Ligne<=Longueur; ++Ligne)
			for (int32 Colonne=0; Colonne<=Largeur; ++Colonne)
			{
				float Albedo=1.f;
				const FVector P=Echantillon(Ligne,Colonne,Albedo);
				GrilleNeige.P.Add(P*100.);
				GrilleNeige.N.Add(FVector::UpVector);
				GrilleNeige.C.Add(Lin(Albedo,Albedo*.969f+.031f,Albedo*.921f+.079f));
			}
		const FVector AxeLong=GrilleNeige.P[Index(1,0)]-GrilleNeige.P[Debut];
		const FVector AxeCourt=GrilleNeige.P[Index(0,1)]-GrilleNeige.P[Debut];
		const bool Retour=FVector::CrossProduct(AxeLong,AxeCourt).Z<0;
		for (int32 Ligne=0; Ligne<=Longueur; ++Ligne)
			for (int32 Colonne=0; Colonne<=Largeur; ++Colonne)
			{
				const int32 A=Index(Ligne,Colonne);
				const FVector Longitudinal=GrilleNeige.P[Index(FMath::Min(Ligne+1,Longueur),Colonne)]-
					GrilleNeige.P[Index(FMath::Max(Ligne-1,0),Colonne)];
				const FVector Transversal=GrilleNeige.P[Index(Ligne,FMath::Min(Colonne+1,Largeur))]-
					GrilleNeige.P[Index(Ligne,FMath::Max(Colonne-1,0))];
				const FVector Normale=FVector::CrossProduct(Longitudinal,Transversal).GetSafeNormal();
				GrilleNeige.N[A]=Retour ? -Normale : Normale;
				if (Ligne<Longueur && Colonne<Largeur)
				{
					const int32 Suiv=Index(Ligne+1,Colonne);
					if (Retour) GrilleNeige.T.Append({A,Suiv,A+1,Suiv,Suiv+1,A+1});
					else GrilleNeige.T.Append({A,A+1,Suiv,Suiv,A+1,Suiv+1});
				}
			}
	};
	auto Depot = [&](FVector2D Origine, FVector2D Dir, FVector2D Vers, float Longueur, float Portee, float Epaisseur)
	{
		const int32 NbPas=FMath::Max(12,FMath::CeilToInt(Longueur/.22f));
		const float Phase=Origine.X*.79f+Origine.Y*1.77f;
		Nappe(NbPas,10,[&](int32 Ligne,int32 Colonne,float& Albedo)
		{
			const float U=Longueur*Ligne/NbPas, Q=Colonne*.1f;
			const float Vent=.52f+.27f*FMath::Sin(U*1.09f+Phase)+.21f*FMath::Cos(U*2.34f-Phase);
			const float Bout=FMath::Min(1.f,FMath::Min(U,Longueur-U)*1.68f);
			const float Avance=Q*Portee*(.59f+.65f*Vent+.076f*FMath::Cos(U*4.4f+Q*5.f));
			const FVector2D P=Origine+Dir*U+Vers*(Avance-.15f);
			const float Profil=FMath::Square(1.f-Q*Q);
			const float Bosse=Epaisseur*Bout*Profil*(.43f+.68f*Vent+.08f*FMath::Sin(7.f*Q+2.7f*U));
			Albedo=.347f+.117f*FMath::SmoothStep(.0f,.115f,Bosse)+Vent*.015f;
			return FVector(P,Hauteur(P.X,P.Y)+Bosse-.027f);
		});
	};
	// ======================= ENCEINTE : dix pans, dix tours aux angles ; la porte au milieu du pan qui regarde le village
	TArray<FVector2D> V; for (int32 i = 0; i < 10; i++) V.Add(Pol(Re, PorteCIT + 18.f + 36.f * i));
	const int32 PanPorte = 9, Ecroules[2] = { 3, 6 };
	for (int32 i = 0; i < 10; i++)
	{
		const FVector2D A = V[i], Bv = V[(i + 1) % 10], D = (Bv - A).GetSafeNormal(), Ext = FVector2D(D.Y, -D.X).GetSafeNormal() * (FVector2D::DotProduct(FVector2D(D.Y, -D.X), (A + Bv) * 0.5f) > 0 ? 1.f : -1.f);
		const float Az = FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X)), L = FVector2D::Distance(A, Bv) - 2.f * TOUR;
		const FVector2D A0 = A + D * TOUR; // debut du mur, contre la tour
		auto Mur = [&](float s0, float s1, float zHaut) { if (s1 - s0 < 0.05f) return; B.Cur=6; B.Coul=Lin(.25f,.235f,.22f); B.BoxZ(A0 + D * ((s0 + s1) * 0.5f), Hp - 2.f, zHaut, (s1 - s0) * 0.5f, EP_MUR * 0.5f, Az); };
		const bool bPorte = i == PanPorte, bEcroule = i == Ecroules[0] || i == Ecroules[1];
		const float m = L * 0.5f;
		if (bPorte)
		{
			Mur(0, m - 2.6f, Hp + H_MUR); Mur(m + 2.6f, L, Hp + H_MUR);
			B.BoxZ(A0 + D * m, Hp + 5.4f, Hp + H_MUR, 2.7f, EP_MUR * 0.5f, Az); // linteau : le chemin de ronde passe au-dessus
			// avant-corps de la porte : deux massifs qui avancent de 3 m, avec merlons
			for (int32 c = -1; c <= 1; c += 2)
			{
				const FVector2D P = A0 + D * (m + c * 5.f) + Ext * 3.8f; B.BoxZ(P, Hp - 2.f, Hp + 12.f, 2.4f, 1.75f, Az); // en avant de la face exterieure : le chemin de ronde reste libre
				for (int32 k = -1; k <= 1; k++)
				{
					const FVector2D MerlonPorte=P+D*(k*1.6f)+Ext*1.3f;
					B.bVis=false;
					B.BoxZ(MerlonPorte,Hp+12.f,Hp+13.4f,.5f,.4f,Az);
					B.bVis=true; B.bCol=false;
					const int32 LitsPorte=c>0 ? 4+k : (k==1 ? 1 : 2);
					for(int32 LitPorte=0;LitPorte<LitsPorte;++LitPorte)
						B.BoxZ(MerlonPorte+D*(.047f*LitPorte*c),Hp+12.f+.387f*LitPorte,Hp+12.375f+.387f*LitPorte,
							.58f-.036f*LitPorte,.46f,Az+LitPorte*2.f*c);
					B.bCol=true;
				}
			}
			B.BoxZ(A0 + D * m + Ext * 3.8f, Hp + 5.4f, Hp + 12.f, 2.7f, 1.7f, Az); // voute du passage
			// Portail du village. L'ogive est un tympan rapporté au-dessus du
			// linteau. Le passage de 5,2 x 5,4 m et les créneaux restent libres.
			{
				B.bCol=false;
				const FVector2D SeuilPorte=A0+D*m;
				const FColor OrFin=Lin(.94f,.57f,.147f), Laiton=Lin(.54f,.259f,.063f);
				const FColor Azur=Lin(.015f,.121f,.175f), Nuit=Lin(.011f,.033f,.055f);
				auto Portail=[&](float U,float H,float Avance)
				{
					return FVector(SeuilPorte+D*U+Ext*(5.55f+Avance),Hp+H);
				};
				Parement(SeuilPorte-D*2.6f,D,Ext,5.2f,Hp+5.4f,Hp+12.f,5.5f,2357);
				for(int32 CotePorte : {-1,1})
				{
					const float Milieu=CotePorte*5.f;
					Parement(SeuilPorte+D*(Milieu-2.4f),D,Ext,4.8f,Hp-.55f,Hp+12.f,5.55f,2370+CotePorte);
					Parement(SeuilPorte+Ext*2.05f,Ext,D*CotePorte,3.5f,Hp-.55f,Hp+12.f,7.4f,2380+CotePorte);
					B.Cur=6;
					B.Coul=Lin(.39f,.349f,.28f);
					for(float HauteurBande : {.47f,11.74f})
						B.Box(Portail(Milieu,HauteurBande,.11f),FVector(2.46,.26,.19),Az);
					for(int32 J=0;J<9;++J)
					{
						const float Valeur=J%3==1 ? .46f : .38f;
						B.Coul=Lin(Valeur,Valeur*.91f,Valeur*.78f);
						B.Box(Portail(CotePorte*2.96f,.305f+.6f*J,.206f),FVector(.35,.225,.289),Az);
					}
					B.Box(Portail(CotePorte*3.12f,5.24f,.23f),FVector(.516,.39,.16),Az);
					B.Cur=1; B.Coul=Laiton;
					B.Poutre(Portail(CotePorte*2.69f,.28f,.46f),Portail(CotePorte*2.69f,5.16f,.46f),.11f,.11f);
					// Claveaux rayonnants, avec deux filets de bronze et un fond d'ardoise.
					auto Ogive=[&](float U,float Large,float Prof)
					{
						return Portail(CotePorte*(2.62f+Large)*(1.f-U*U),5.4f+(2.19f+Large)*U,Prof);
					};
					for(int32 J=0;J<10;++J)
					{
						const float U=J*.1f, W=U+.1f;
						B.Cur=1; B.Coul=Nuit;
						const FVector SommePortail=Portail(0,5.4f,.135f);
						if(CotePorte>0) B.Tri(SommePortail,Ogive(U,.18f,.135f),Ogive(W,.18f,.135f));
						else B.Tri(SommePortail,Ogive(W,.18f,.135f),Ogive(U,.18f,.135f));
						B.Cur=6;
						const float Nuance=.4f+.109f*Hache(J,CotePorte);
						B.Coul=Lin(Nuance,Nuance*.91f,Nuance*.76f);
						const float ReliefArc=.375f+.052f*Hache(CotePorte,J);
						const FVector BasArc=Ogive(U+.002f,0,ReliefArc),HautArc=Ogive(W-.002f,0,ReliefArc);
						const FVector DosBas=Ogive(U+.002f,.72f,ReliefArc),DosHaut=Ogive(W-.002f,.72f,ReliefArc);
						const FVector FaceArc[]={BasArc,DosBas,DosHaut,HautArc};
						const FVector ProfondeurArc=FVector(Ext,0)*(ReliefArc+.03f);
						if(CotePorte>0) B.Quad(BasArc,DosBas,DosHaut,HautArc);
						else B.Quad(HautArc,DosHaut,DosBas,BasArc);
						for(int32 ChantArc=0;ChantArc<4;++ChantArc)
						{
							const FVector& OrigineArc=FaceArc[ChantArc];
							const FVector& FinArc=FaceArc[(ChantArc+1)%4];
							if(CotePorte>0) B.Quad(OrigineArc,OrigineArc-ProfondeurArc,FinArc-ProfondeurArc,FinArc);
							else B.Quad(FinArc,FinArc-ProfondeurArc,OrigineArc-ProfondeurArc,OrigineArc);
						}
						B.Cur=1; B.Coul=Laiton;
						B.Poutre(Ogive(U,.7f,.29f),Ogive(W,.7f,.29f),.37f,.14f);
						B.Coul=OrFin;
						B.Poutre(Ogive(U,.018f,.3f),Ogive(W,.018f,.3f),.34f,.105f);
					}
					// Deux pans de laine indigo. Les galons épousent les plis
					// et remontent au milieu de la double queue d'hirondelle.
					auto DrapPorte=[&](float U,float Tissu)
					{
						const float Pli=.109f*FMath::Sin(6.f*U+.86f*Tissu+CotePorte);
						return Portail(CotePorte*5.24f+1.08f*U+.15f*Tissu*Tissu,
							10.93f-Tissu*(6.78f+1.08f*FMath::Abs(U))+Tissu*Tissu*Tissu*
								(.35f*Hache(FMath::RoundToFloat(10.f*U),CotePorte)+
								(CotePorte<0 ? 1.28f*FMath::Max(0.f,.93f-U) : 0.f)),.53f+Pli+.11f*Tissu);
					};
					B.Coul=C_FER;
					B.Poutre(Portail(CotePorte*5.24f-1.45f,10.94f,.54f),Portail(CotePorte*5.24f+1.45f,10.94f,.54f),.16f,.16f);
					for(int32 Bout : {-1,1})
					{
						B.Coul=OrFin;
						B.Poutre(Portail(CotePorte*5.24f+Bout*1.3f,10.94f,.024f),Portail(CotePorte*5.24f+Bout*1.3f,10.94f,.69f),.165f,.165f);
					}
					// La potence subsiste au neutre. Les couleurs sont hissées
					// dès la première veille, puis retirées en repassant par zéro.
					for(int32 J=0;J<20;++J)
					{
						const float U=J*.1f-1.f, W=U+.1f;
						for(int32 K=0;K<16;++K)
						{
							const float T0=K/16.f,T1=(K+1)/16.f;
							if(K>=13 && (J==5 || (CotePorte<0 && J==15))) continue;
							const bool Galon=J==0 || J==19 || K==14;
							B.Cur=13; B.Coul=Galon ? Lin(.64f,.9f,1.f) : (K==15 ? Nuit : Lin(.018f,.244f,.49f));
							B.Quad(DrapPorte(U,T1),DrapPorte(W,T1),DrapPorte(W,T0),DrapPorte(U,T0));
							B.Cur=20; B.Coul=Galon ? Lin(.97f,.29f,.016f) : (K==15 ? Nuit : Lin(.482f,.021f,.006f));
							B.Quad(DrapPorte(U,T1),DrapPorte(W,T1),DrapPorte(W,T0),DrapPorte(U,T0));
						}
					}
					for(int32 J=0;J<8;++J)
					{
						auto RayonDrape=[&](int32 K)
						{
							const float AngleDrap=K*PI/4.f;
							return DrapPorte(.68f*FMath::Cos(AngleDrap),.32f+.14f*FMath::Sin(AngleDrap))+FVector(Ext*.06f,0);
						};
						B.Cur=13; B.Coul=Lin(.81f,.97f,1.f);
						if(J<4) B.Poutre(RayonDrape(J),RayonDrape(J+4),.097f,.097f);
						B.Cur=20; B.Coul=OrFin;
						B.Poutre(RayonDrape(J),RayonDrape(J+2),.097f,.097f);
					}
				}
				// Girih décagonal. Deux couronnes croisées sur émail bleu nuit.
				auto Blason=[&](int32 K,float R,float Prof)
				{
					const float Phase=PI*K/10.f;
					return Portail(R*FMath::Sin(Phase),9.94f+R*FMath::Cos(Phase),Prof);
				};
				B.Cur=1;
				for(int32 J=0;J<20;J+=2)
				{
					B.Coul=Nuit;
					B.Tri(Portail(0,9.94f,.35f),Blason(J+2,1.64f,.35f),Blason(J,1.64f,.35f));
					B.Coul=Laiton;
					B.Poutre(Blason(J,1.64f,.25f),Blason(J+2,1.64f,.25f),.43f,.145f);
					B.Coul=OrFin;
					const float Entrelacs=J%4==0 ? .48f : .53f;
					B.Poutre(Blason(J,1.39f,Entrelacs),Blason(J+6,1.39f,Entrelacs),.084f,.084f);
					B.Poutre(Blason(J,.52f,.53f),Blason(J+2,.52f,.53f),.069f,.069f);
				}
				B.Cur=10; B.Coul=FColor::White;
				for(int32 J=0;J<20;J+=2)
					B.Tri(Portail(0,9.94f,.57f),Blason(J+2,.36f,.55f),Blason(J,.36f,.55f));

				// Les sept veilles transforment le front de la porte. Le cadran
				// suspendu témoigne des quarante jours d'attente au col. À
				// l'opposé, le treuil arraché n'a laissé que ses chaînes.
				const FColor GivreVerre=Lin(.39f,.692f,.93f), Craie=Lin(.755f,.841f,.96f);
				const FColor Charbon=Lin(.028f,.017f,.013f), Fonte=Lin(.224f,.044f,.016f);
				auto Cadran=[&](int32 K,float R,float Prof)
				{
					const float AngleCadran=PI*K/20.f;
					return Portail(R*FMath::Sin(AngleCadran),17.08f+R*FMath::Cos(AngleCadran),Prof);
				};
				for(int32 Degre=0;Degre<7;++Degre)
				{
					for(int32 SensPorte : {-1,1})
					{
						const float Ancrage=(4.24f+Degre*1.96f)*SensPorte;
						const float HauteurAile=Degre<2 ? 12.f : 8.3f;
						const float PorteeGivre=Degre<2 ? 7.25f+2.f*Degre : 8.1f-.89f*Degre;
						const float ReculAile=Degre<2 ? -.76f : -3.f;
						const FVector Racine=Portail(Ancrage,HauteurAile-.21f,ReculAile);
						B.Cur=13+Degre; B.Coul=GivreVerre;
						// La glace se répand aussi au ras du chemin. Les
						// deux rangs restent au-delà des montants du passage.
						const FVector PiedEtat=Portail(Ancrage,.01f,Degre<2 ? .86f : -1.36f);
						for(int32 PointeEtat=-1;PointeEtat<=1;++PointeEtat)
						{
							const FVector AttacheEtat=PiedEtat+FVector(D*(.54f*PointeEtat),-.31f);
							const float TailleEtat=1.2f+.27f*Degre+1.78f*Hache(Ancrage,PointeEtat);
							B.Cur=13+Degre; B.Coul=PointeEtat==0 ? Craie : GivreVerre;
							B.Tronc(6,AttacheEtat,.48f,AttacheEtat.Z+TailleEtat,.027f,Az);
							B.Cur=20+Degre; B.Coul=Charbon;
							B.Tronc(6,AttacheEtat,.425f,AttacheEtat.Z+TailleEtat*.6f,.265f,Az);
							B.Coul=Lin(.951f,.149f,.008f);
							B.Tronc(6,AttacheEtat+FVector(0,0,TailleEtat*.6f),.268f,AttacheEtat.Z+TailleEtat,.01f,Az);
						}
						B.Cur=13+Degre; B.Coul=GivreVerre;
						B.Tronc(8,Racine,.818f,Racine.Z+PorteeGivre*.61f,.328f,Az);
						B.Coul=Craie;
						B.Tronc(8,Racine+FVector(0,0,PorteeGivre*.61f),.389f,Racine.Z+PorteeGivre,.0f,Az);
						B.Coul=OrFin;
						B.Tronc(8,Racine+FVector(0,0,PorteeGivre*.57f),.48f,Racine.Z+PorteeGivre*.61f,.48f,Az);
						if(Degre>0)
						{
							const float AncienSommet=Degre==1 ? 18.44f : (Degre==2 ? 19.77f : HauteurAile+PorteeGivre+.34f);
							const FVector VersCentre=Portail(Ancrage-1.96f*SensPorte,AncienSommet,Degre<3 ? -.76f : -3.f);
							B.Coul=Craie;
							B.Poutre(Racine+FVector(0,0,PorteeGivre*.21f),VersCentre,.35f,.32f);
						}
						// Les câbles du contrepoids cèdent un par un.
						B.Cur=20+Degre;
						const float TailleFer=3.4f+Hache(Degre,SensPorte)*7.53f;
						const FVector PointeFer=Racine+FVector(D*(.83f*SensPorte+2.9f*Hache(SensPorte,Degre)),TailleFer);
						B.Coul=Charbon;
						B.Poutre(Racine,PointeFer,.547f,.61f);
						B.Poutre(Racine+FVector(D*1.16,0),FMath::Lerp(Racine,PointeFer,.72f),.27f,.26f);
						B.Coul=Fonte;
						B.Poutre(PointeFer-FVector(D*1.52,1.42),PointeFer+FVector(D*1.45,-.68),.25f,.31f);
						const float CoteChaine=SensPorte*(Degre<2 ? 3.89f : FMath::Abs(Ancrage)-.46f);
						const FVector Poids=Portail(CoteChaine,
							HauteurAile-(2.4f+5.f*Hache(SensPorte+2,Degre)),ReculAile+1.62f);
						B.Coul=Charbon;
						B.Poutre(PointeFer,Poids,.09f,.09f);
						B.Tronc(6,Poids,.35f,Poids.Z+.94f,.21f,Az);
						B.Coul=Fonte;
						B.Tronc(6,Poids+FVector(0,0,.157),.391f,Poids.Z+.28f,.376f,Az);
						if(Degre>=2)
						{
							B.Coul=Charbon;
							const FVector AncreMur=Portail(Ancrage,HauteurAile,-2.31f);
							B.Poutre(Racine,AncreMur,.41f,.41f);
							for(int32 Loque=0;Loque<5;++Loque)
							{
								const FVector CoinLoque=AncreMur+FVector(D*((Loque-2)*.29f),0);
								B.Coul=Loque==0 ? Fonte : Charbon;
								B.Poutre(CoinLoque,CoinLoque-FVector(D*.35,3.32f+3.21f*Hache(Loque,Ancrage)),.268f,.232f);
							}
						}
					}
				}
				B.Cur=16;
				for(int32 DentHeure=0;DentHeure<40;++DentHeure)
				{
					B.Coul=Craie;
					B.Poutre(Cadran(DentHeure,4.33f,-.71f),Cadran(DentHeure+1,4.33f,-.71f),.36f,.254f);
					B.Coul=OrFin;
					B.Poutre(Cadran(DentHeure,4.03f,-.47f),Cadran(DentHeure+1,4.03f,-.47f),.195f,.125f);
					B.Poutre(Cadran(DentHeure,4.01f,-.47f),Cadran(DentHeure,DentHeure%4==0 ? 3.41f : 3.78f,-.47f),.109f,.118f);
					if(DentHeure%4==0)
					{
						B.Coul=GivreVerre;
						B.Poutre(Cadran(DentHeure,3.48f,-.58f),Cadran(DentHeure+12,3.48f,-.58f),.158f,.202f);
					}
				}
				B.Coul=OrFin;
				B.Poutre(Cadran(0,0,-.39f),Cadran(5,3.53f,-.39f),.14f,.179f);
				B.Poutre(Cadran(0,0,-.39f),Cadran(33,2.33f,-.39f),.18f,.227f);
				B.Box(Cadran(0,0,-.4f),FVector(.33,.27,.33),Az);
				B.Coul=GivreVerre;
				B.Poutre(Cadran(0,0,-.69f),Cadran(20,4.24f,-.69f),.21f,.21f);
				// De la porte au premier méandre de la piste. Le vent y laisse
				// apparaître les deux bandes polies par les patins des traîneaux.
				auto Approche=[&](float Avance,float CotePiste,float Hausse)
				{
					const float Devers=DeversPorte(Avance);
					const FVector2D PtSol=SeuilPorte+Ext*Avance+D*(CotePiste+Devers);
					return FVector(PtSol,Hauteur(PtSol.X,PtSol.Y)+Hausse);
				};
				FRandomStream UsurePorte(2777);
				B.Cur=8;
				for(int32 File=-2;File<=2;++File)
				{
					const float Ecart=.74f*File;
					for(float DebutPave=2.f;DebutPave<46.f;)
					{
						const float FinPave=DebutPave+UsurePorte.FRandRange(.65f,1.08f);
						const float Decapage=FMath::PerlinNoise2D(FVector2D(DebutPave*.29,File*.71+.46));
						const float Couvert=(FMath::Abs(File)==1 ? -.48f : -.09f)+FMath::SmoothStep(25.f,47.f,DebutPave)*.55f;
						if(Decapage>Couvert || DebutPave<7.f)
						{
							const float DemiPave=UsurePorte.FRandRange(.321f,.362f);
							const float TeintePave=UsurePorte.FRandRange(.326f,.477f);
							B.Coul=Lin(TeintePave*.9f,TeintePave,TeintePave*1.11f);
							const float Saillie=DebutPave<9.f ? .029f : .039f;
							const FVector TablePorte[]={
								Approche(DebutPave,Ecart-DemiPave,Saillie),Approche(FinPave-.044f,Ecart-DemiPave,Saillie),
								Approche(FinPave-.044f,Ecart+DemiPave,Saillie),Approche(DebutPave,Ecart+DemiPave,Saillie)};
							B.Quad(TablePorte[0],TablePorte[1],TablePorte[2],TablePorte[3]);
							for(int32 BordPave=0;BordPave<4;++BordPave)
							{
								const FVector Chute(0,0,.18);
								const FVector& Premier=TablePorte[BordPave];
								const FVector& Second=TablePorte[(BordPave+1)%4];
								B.Quad(Premier,Premier-Chute,Second-Chute,Second);
							}
						}
						DebutPave=FinPave;
					}
				}
				// Neige repoussée par les patins le long des deux accotements.
				// La sortie du chemin de ronde reste dégagée au pied du porche.
				for(int32 Rive : {-1,1})
				{
					Nappe(152,12,[&](int32 Ligne,int32 Colonne,float& Albedo)
					{
						const float DistPorte=14.f+Ligne*.215f;
						const float Travers=Colonne/6.f-1.f;
						const float VaguePorte=FMath::PerlinNoise2D(FVector2D(DistPorte*.28,Rive*2.76));
						const float GrainPorte=FMath::PerlinNoise2D(FVector2D(DistPorte*1.5,Travers*2.8+Rive*.35));
						const float Talus=2.84f+.21f*VaguePorte+Travers*(1.18f+.22f*FMath::Sin(DistPorte*.65f+Rive));
						const float Bordure=FMath::Square(1.f-Travers*Travers)*FMath::SmoothStep(0.f,11.f,float(FMath::Min(Ligne,152-Ligne)));
						const float Accumulation=Bordure*(.21f+.26f*VaguePorte+.065f*GrainPorte+
							.12f*FMath::Cos(DistPorte*.91f+2.f*Rive)+.07f*Rive)-.047f;
						Albedo=.297f+.146f*FMath::SmoothStep(-.012f,.18f,Accumulation)+.029f*GrainPorte;
						return Approche(DistPorte,Rive*Talus,Accumulation);
					});
				}
				// Restes des clôtures à neige des bûcherons. Quelques travées
				// abattues du côté du vent laissent apercevoir le versant nu.
				FRandomStream CloturePorte(1557);
				for(int32 PanBois=0;PanBois<3;++PanBois)
				{
					const int32 CoteBois=PanBois==1 ? -1 : 1;
					const float Amorce=16.8f+PanBois*6.8f;
					FVector PrecedentBois=FVector::ZeroVector;
					for(int32 Potelet=0;Potelet<=4;++Potelet)
					{
						const float Abscisse=Amorce+Potelet*1.91f;
						const float EcartBois=CoteBois*(4.24f+.17f*Potelet+.34f*PanBois);
						const FVector BaseBois=Approche(Abscisse,EcartBois,0.f);
						const FVector TeteBois=BaseBois+FVector(D*(CoteBois*CloturePorte.FRandRange(.02f,.26f)),
							CloturePorte.FRandRange(.82f,1.19f));
						B.Cur=1; B.Coul=C_BOIS;
						B.Poutre(BaseBois-FVector(0,0,.16),TeteBois,.161f,.154f);
						B.Cur=11; B.Coul=Lin(.38f,.402f,.461f);
						B.Tronc(7,TeteBois-FVector(0,0,.022),.137f,TeteBois.Z+.094f,.064f,Az);
						if(Potelet>0)
						{
							const bool Rompue=Potelet==PanBois+1;
							const FVector TraverseA=PrecedentBois-FVector(0,0,.22);
							const FVector TraverseB=Rompue ? BaseBois : TeteBois-FVector(0,0,.22);
							B.Cur=1; B.Coul=C_BOIS2;
							B.Poutre(TraverseA,TraverseB,.107f,.151f);
							if(!Rompue)
							{
								B.Cur=11; B.Coul=Lin(.354f,.381f,.45f);
								B.Poutre(TraverseA+FVector(0,0,.089),TraverseB+FVector(0,0,.089),.132f,.054f);
							}
						}
						PrecedentBois=TeteBois;
					}
				}
				for(int32 Relais=0;Relais<4;++Relais)
					for(int32 Rive : {-1,1})
					{
						const FVector Piquet=Approche(18.f+Relais*8.4f,3.03f*Rive,0);
						B.Cur=6; B.Coul=Lin(.27f,.25f,.23f);
						B.Tronc(8,Piquet-FVector(0,0,.21),.32f,Piquet.Z+.64f,.205f,Az);
						B.Cur=1; B.Coul=Laiton;
						B.Tronc(8,Piquet+FVector(0,0,.61),.23f,Piquet.Z+.72f,.24f,Az);
						B.Cur=(Relais%2==0)==(Rive>0) ? 10 : 1;
						B.Coul=B.Cur==10 ? FColor::White : Azur;
						B.Tronc(8,Piquet+FVector(0,0,.72),.16f,Piquet.Z+1.02f,.18f,Az);
						B.Cur=1; B.Coul=C_FER;
						B.Tronc(8,Piquet+FVector(0,0,1.01),.289f,Piquet.Z+1.27f,.045f,Az);
					}
				B.bCol=true;
			}
			// battants ouverts vers la cour, ferrures
			B.Cur = 1; B.Coul = C_BOIS;
			for (int32 c = -1; c <= 1; c += 2)
			{
				const FVector2D Gond = A0 + D * (m + c * 2.5f) - Ext * 2.1f; const FVector2D Dir = (D * (-c * 0.31f) - Ext * 0.95f).GetSafeNormal(); // ouvert a 72 degres vers la cour
				const float AzB = FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X)); B.BoxZ(Gond + Dir * 1.25f, Hp, Hp + 5.2f, 1.25f, 0.12f, AzB);
				B.Coul = C_FER; for (float h : { 1.f, 4.f }) B.BoxZ(Gond + Dir * 1.25f, Hp + h, Hp + h + 0.14f, 1.27f, 0.15f, AzB); B.Coul = C_BOIS;
			}
			MonteesCIT.Add(-1);
		}
		else if (bEcroule)
		{
			// le milieu du pan s'est effondre : chicot de 3 m, eboulis de part et d'autre ; une passerelle de bois garde le chemin de ronde
			const float g0 = m - 6.f, g1 = m + 6.f; Mur(0, g0, Hp + H_MUR); Mur(g1, L, Hp + H_MUR);
			for (int32 J=0;J<6;++J)
			{
				const float s=g0+2.f*J;
				const float Dessus=Hp+1.5f+2.5f*Hache(s,i);
				Mur(s,s+2.f,Dessus);
				// La cassure découvre le même granite que le parement inférieur.
				if (Dessus>Hp+1.6f)
					Parement(A0+D*s,D,Ext,2.f,Hp+1.5f,Dessus,EP_MUR*.5f,1910+i*6+J);
				B.bCol=false; B.Cur=7; B.Coul=FColor::White;
				B.BoxZ(A0+D*(s+1.f),Dessus-.026f,Dessus+.072f,.997f,EP_MUR*.5f+.035f,Az);
				B.bCol=true;
			}
			B.Cur = 0;
			for (int32 k = 0; k < 26; k++)
			{
				const float s = Rs.FRandRange(g0 - 1.f, g1 + 1.f), o = Rs.FRandRange(2.5f, 8.f) * (Rs.FRand() < 0.65f ? 1.f : -1.f), t = Rs.FRandRange(0.4f, 1.2f);
				const FVector2D P = A0 + D * s + Ext * o; const FRotator Ro(Rs.FRandRange(-20.f, 20.f), Rs.FRandRange(0.f, 360.f), Rs.FRandRange(-20.f, 20.f));
				// Éclats autour des blocs maçonnés, sans modifier leur collision.
				for (int32 Eclat = 0; Eclat < 4; ++Eclat)
				{
					const FVector2D Q = P + Pol(t * (0.75f + Eclat*0.24f), Ro.Yaw + 137.f * Eclat);
					if (Q.Size() > Re + 5.f) continue;
					const float Taille = t * (0.15f + 0.12f*Eclat);
					Sculpter(TEXT("boulder_01"), FVector(Q,Hauteur(Q.X,Q.Y)+Taille*0.09f),
						FVector(D,0), FVector(1.5f,1.f,0.89f)*Taille, Ro.Roll*Eclat);
				}
				// Même enveloppe de collision. Arêtes ébréchées, parement en
				// granite sur les cassures, joints du mur sur les flancs intacts.
				const FVector CentreBloc(P.X,P.Y,Hauteur(P.X,P.Y)+t*.3f);
				B.bVis=false;
				B.bCol=t>.7f;
				B.BoxV(CentreBloc,Ro.RotateVector(FVector(t,0,0)),Ro.RotateVector(FVector(0,.7f*t,0)),Ro.RotateVector(FVector(0,0,.5f*t)));
				B.bVis=true;
				B.bCol=false;
				FRandomStream Fracture(345+i*131+k);
				// Trois familles de débris du transept : moellons éclatés,
				// claveaux à moulure de cuivre et dalles où la neige accroche.
				const bool Claveau=t>.75f && k%3==1;
				const bool Givre=!Claveau && k%4!=1;
				const float Frac=Fracture.FRandRange(.42f,.96f);
				const float Teinte=Fracture.FRandRange(.198f,.395f);
				const float PointeX=Fracture.FRandRange(-.28f,.28f);
				const int32 Casse=Fracture.RandRange(0,7);
				const float Versant=Fracture.FRandRange(-.53f,.48f);
				auto LocalBloc = [&](float X,float Y,float Z)
				{
					return CentreBloc+Ro.RotateVector(FVector(X,Y,Z)*t);
				};
				FVector Dessus[8], Assise[8], Epaule[8], Neve[8], Renflement[8], NormaleGivre[8];
				const FVector2D Tranche[]={{-1,-.44},{-.74,-.7},{.7,-.7},{1,-.5},{1,.46},{.69,.7},{-.81,.7},{-1,.56}};
				const FVector PointeHaute=LocalBloc(PointeX,0,.51f);
				const FVector Verticale=Ro.RotateVector(FVector::UpVector);
				for(int32 J=0;J<8;++J)
				{
					const FVector2D Coin=Tranche[J]*Fracture.FRandRange(.88f,1.06f);
					const float Bris=(J==Casse || J==(Casse+1)%8) ? Frac : 1.f;
					const float Y=Coin.Y*(Claveau ? .83f+Coin.X*.18f : 1.f);
					Assise[J]=LocalBloc(Coin.X,Y,-.5f);
					Epaule[J]=LocalBloc(Coin.X*.97f,Y*.97f,Fracture.FRandRange(.12f,.36f)*Bris);
					const float R=Bris*Fracture.FRandRange(.71f,.97f);
					const float Z=Claveau ? .48f : Fracture.FRandRange(.35f,.48f)*Bris;
					Dessus[J]=LocalBloc(Coin.X*R,Y*R,Z);
					// Sur la cassure, le vent dénude la pierre. La neige s'arrondit
					// avant de rentrer dans la dalle sans laisser de chant vertical.
					const float Bord=FMath::Clamp(.68f+float(Coin.X)*Versant+Fracture.FRandRange(-.16f,.18f),.26f,.98f);
					const FVector RayonGivre=(Dessus[J]-PointeHaute)*Bord;
					Neve[J]=PointeHaute+RayonGivre-Verticale*(.008f*t);
					Renflement[J]=PointeHaute+.64*RayonGivre+Verticale*(t*(.023f+.047f*Bord)*Bris);
					NormaleGivre[J]=(Verticale+.34*RayonGivre.GetSafeNormal()).GetSafeNormal();
				}
				for(int32 J=0;J<8;++J)
				{
					const int32 Suiv=(J+1)%8;
					B.Cur=6;
					B.Coul=Lin(Teinte*.86f,Teinte*.925f,Teinte);
					B.Quad(Assise[J],Assise[Suiv],Epaule[Suiv],Epaule[J]);
					B.Coul=Lin(Teinte*1.13f,Teinte,Teinte*.93f);
					B.Quad(Epaule[J],Epaule[Suiv],Dessus[Suiv],Dessus[J]);
					B.Tri(PointeHaute,Dessus[J],Dessus[Suiv]);
					if(J>0 && J<7) B.Tri(Assise[0],Assise[Suiv],Assise[J]);
					if(Givre)
					{
						B.Cur=11;
						B.Coul=Lin(.435f,.455f,.49f);
						B.Tri(PointeHaute+Verticale*(.087f*t),Renflement[J],Renflement[Suiv]);
						B.Quad(Renflement[J],Neve[J],Neve[Suiv],Renflement[Suiv]);
						const FColor LisiereGivre=Lin(.282f,.302f,.337f);
						GrilleNeige.N.Last(8)=Verticale;
						for (int32 Decalage : {7,5,4,2}) GrilleNeige.N.Last(Decalage)=NormaleGivre[J];
						for (int32 Decalage : {6,3,1,0}) GrilleNeige.N.Last(Decalage)=NormaleGivre[Suiv];
						for (int32 Decalage : {4,3,1}) GrilleNeige.C.Last(Decalage)=LisiereGivre;
					}
				}
				if(Claveau)
				{
					// Les filets sont brisés du même côté que la pierre.
					for(float Cote : {-1.f,1.f})
					{
						const float Fin=Casse==3 || Casse==4 ? .24f : .68f;
						B.Cur=6; B.Coul=Lin(.38f,.315f,.232f);
						B.Poutre(LocalBloc(-.46f,.182f*Cote,.485f),LocalBloc(Fin,.27f*Cote,.485f),.136f*t,.147f*t);
						B.Cur=1; B.Coul=Lin(.447f,.226f,.076f);
						B.Poutre(LocalBloc(-.47f,.182f*Cote,.563f),LocalBloc(Fin,.27f*Cote,.563f),.039f*t,.027f*t);
					}
				}
				B.Cur=0;
				B.Coul=FColor::White;
				B.bCol=true;
			}
			// Moellons sauvés du vieux clocher dans la partie basse de la brèche.
			Parement(A0+D*g0,D,Ext,g1-g0,Hp-.28f,Hp+1.5f,EP_MUR*.5f,800+i);
			for (int32 Cote : {-1,1})
			{
				const FVector2D Fixation=A0+D*(m+Cote*6.74f)+Ext*(EP_MUR*.5f);
				Signal(FVector(Fixation+Ext*.96f,Hp+2.38f),Ext,Cote<0);
				B.bCol=false;
				B.Cur=3; B.Coul=C_BOIS2;
				const FVector2D Montant=Fixation+D*Cote*.55f+Ext*.16f;
				B.BoxZ(Montant,Hp-.04f,Hp+4.28f,.2f,.22f,Az);
				for(float Z : {.63f,3.66f,4.15f})
				{
					B.Cur=1; B.Coul=C_FER;
					B.BoxZ(Montant,Hp+Z,Hp+Z+.105f,.23f,.25f,Az);
				}
				B.Cur=7; B.Coul=FColor::White;
				B.BoxZ(Montant,Hp+4.25f,Hp+4.32f,.25f,.27f,Az);
				B.bCol=true;
			}
			B.Cur = 1; B.Coul = C_BOIS2;
			const FVector2D Pa = A0 + D * (g0 - 0.5f), Pb = A0 + D * (g1 + 0.5f);
			B.BoxZ((Pa + Pb) * 0.5f, Hp + H_MUR - 0.25f, Hp + H_MUR + 0.02f, (g1 - g0 + 1.f) * 0.5f, 1.6f, Az); // tablier
			for (int32 c = -1; c <= 1; c += 2) B.BoxZ((Pa + Pb) * 0.5f + FVector2D(-D.Y, D.X) * (c * 1.55f), Hp + H_MUR + 0.9f, Hp + H_MUR + 1.05f, (g1 - g0 + 1.f) * 0.5f, 0.07f, Az); // garde-corps
			for (float s = g0; s <= g1 + 0.01f; s += 3.f) for (int32 c = -1; c <= 1; c += 2)
			{
				const FVector2D P = A0 + D * s + FVector2D(-D.Y, D.X) * (c * 1.55f);
				B.BoxZ(P, Hp + 1.5f, Hp + H_MUR + 1.05f, 0.12f, 0.12f, Az); // poteaux
			}
		}
		else Mur(0, L, Hp + H_MUR);
		// merlons du cote exterieur (le chemin de ronde a 4 m de large) ; pas au-dessus de la passerelle
		B.Cur=6; B.Coul=Lin(.34f,.31f,.27f);
		if (!bPorte) Depot(A0+Ext*(EP_MUR*.5f),D,Ext,L,1.7f,.47f);
		// machicoulis : consoles a trois ressauts sous un parapet porte en avant du mur, merlons et creneaux irreguliers
		auto Machi = [&](float s0, float s1)
		{
			if (s1 - s0 < 1.f) return;
			for (float s = s0 + 0.4f; s < s1 - 0.3f; s += 1.5f) for (int32 k = 0; k < 3; k++) B.BoxZ(A0 + D * s + Ext * (EP_MUR * 0.5f + 0.15f + k * 0.22f), Hp + H_MUR - 1.6f + k * 0.45f, Hp + H_MUR - 1.15f + k * 0.45f, 0.22f, 0.15f + k * 0.22f, Az);
			B.BoxZ(A0 + D * ((s0 + s1) * 0.5f) + Ext * (EP_MUR * 0.5f + 0.72f), Hp + H_MUR - 0.3f, Hp + H_MUR + 0.7f, (s1 - s0) * 0.5f, 0.2f, Az); // parapet
			B.bVis = false; B.BoxZ(A0 + D * ((s0 + s1) * 0.5f) + Ext * (EP_MUR * 0.5f + 0.3f), Hp + H_MUR - 0.3f, Hp + H_MUR, (s1 - s0) * 0.5f, 0.32f, Az); B.bVis = true; // on ne tombe pas dans les machicoulis
			for (float s = s0 + 0.5f; s < s1 - 0.5f; s += 2.1f) { const float l = 0.45f + 0.2f * Hache(s, i * 3.f); B.BoxZ(A0 + D * s + Ext * (EP_MUR * 0.5f + 0.72f), Hp + H_MUR + 0.7f, Hp + H_MUR + 1.55f + 0.25f * Hache(s * 2.f, i), l, 0.2f, Az); }
		};
		if (bEcroule) { Machi(0.f, m - 6.5f); Machi(m + 6.5f, L); } else Machi(0.f, L);
		// parement de pierres inegales sur la face exterieure (et interieure, plus sobre)
		Parement(A0, D, Ext, bEcroule ? m - 6.f : bPorte ? m - 5.f - 2.4f : L, Hp - 1.f, Hp + H_MUR - 1.6f, EP_MUR * 0.5f, 100 + i);
		if (bPorte) Parement(A0 + D * (m + 7.4f), D, Ext, L - m - 7.4f, Hp - 1.f, Hp + H_MUR - 1.6f, EP_MUR * 0.5f, 400 + i);
		if (bEcroule) Parement(A0 + D * (m + 6.f), D, Ext, L - m - 6.f, Hp - 1.f, Hp + H_MUR - 1.6f, EP_MUR * 0.5f, 200 + i);
		if (!bEcroule && !bPorte && i != 1 && i != 5) Parement(A0, D, -Ext, L, Hp - 0.5f, Hp + H_MUR, EP_MUR * 0.5f, 300 + i);
		// hourds de bois sur quelques pans (galerie couverte en encorbellement)
		if (i == 1 || i == 5 || i == 8)
		{
			B.Cur = 1; B.Coul = C_BOIS2; const float s0 = L * 0.25f, s1 = L * 0.75f;
			B.bCol = false;
			B.BoxZ(A0 + D * ((s0 + s1) * 0.5f) + Ext * 2.6f, Hp + H_MUR - 1.f, Hp + H_MUR + 2.4f, (s1 - s0) * 0.5f, 0.6f, Az);
			B.Coul = C_BARDEAU; B.Poutre(FVector(FVector2D(A0 + D * s0 + Ext * 3.4f), Hp + H_MUR + 2.4f), FVector(FVector2D(A0 + D * s1 + Ext * 3.4f), Hp + H_MUR + 2.4f), 2.6f, 0.2f);
			B.bCol = true;
		}
		// escaliers d'acces au chemin de ronde, contre la face interieure des pans 1 et 5
		if (i == 1 || i == 5)
		{
			B.Cur = 0; const FVector2D Int = -Ext; const float s0 = 4.f, s1 = s0 + 24.f * 0.5f;
			B.Escalier(A0 + D * s0 + Int * 3.15f, A0 + D * s1 + Int * 3.15f, Hp, Hp + H_MUR, 2.4f, Hp - 1.f);
			B.BoxZ(A0 + D * (s1 + 1.3f) + Int * 3.2f, Hp - 1.f, Hp + H_MUR, 1.3f, 1.4f, Az); // palier qui rejoint le chemin de ronde (il mord sur le mur : pas de fente entre les deux)
			MonteesCIT.Add(i);
		}
	}
	// Tours de guet, beffrois de levage et charpentes brisées.
	for (int32 i = 0; i < 10; i++)
	{
		const float Az = PorteCIT + 18.f + 36.f * i; const FVector2D P = V[i], Rad = Pol(1.f, Az), Tg(-Rad.Y, Rad.X);
		const bool bMonte = i == 2 || i == 5 || i == 8; FTourCIT T; T.P = P; T.Az = Az; T.bEscalier = bMonte; ToursCIT.Add(T);
		B.Cur=6; B.Coul=Lin(.32f,.3f,.28f);
		Depot(P+Rad*(TOUR+.8f)-Tg*(TOUR+1.25f),Tg,Rad,2.f*(TOUR+1.25f),1.35f,.49f);
		for (int32 Signe : {-1,1})
		{
			Depot(P+Tg*(Signe*TOUR)-Rad*TOUR,Rad,Tg*Signe,2.f*TOUR,1.49f,.39f);
			Depot(P+Tg*(Signe*(TOUR+.6f))+Rad*(TOUR-1.24f),Rad,Tg*Signe,2.74f,1.33f,.5f);
		}
		B.BoxZ(P, Hp - 2.f, Hp + H_MUR, TOUR, TOUR, Az);
		for (int32 f = 0; f < 4; f++) { const FVector2D Nf = Pol(1.f, Az + 90.f * f), Df(-Nf.Y, Nf.X); Parement(P - Df * TOUR, Df, Nf, 2.f * TOUR, Hp - .44f, Hp + H_MUR, TOUR, 500 + i * 4 + f); }
		for (int32 f = 0; f < 4; f++) { const FVector2D Nf = Pol(1.f, Az + 90.f * f), Df(-Nf.Y, Nf.X); for (float u = -TOUR + 0.5f; u < TOUR - 0.3f; u += 1.4f) for (int32 k = 0; k < 3; k++) B.BoxZ(P + Df * u + Nf * (TOUR + 0.15f + k * 0.2f), Hp + H_TOUR - 1.5f + k * 0.4f, Hp + H_TOUR - 1.1f + k * 0.4f, 0.2f, 0.15f + k * 0.2f, Az + 90.f * f); } // consoles des machicoulis
		B.BoxZ(P, Hp + H_TOUR - 0.3f, Hp + H_TOUR, TOUR + 0.75f, TOUR + 0.75f, Az); // plate-forme portee par les consoles
		B.BoxZ(P + Rad * TOUR, Hp - 2.f, Hp + 3.f, 0.8f, TOUR + 0.6f, Az); // talus a la base, cote exterieur
		Parement(P-Tg*(TOUR+.6f),Tg,Rad,2.f*(TOUR+.6f),Hp-.38f,Hp+3.f,TOUR+.8f,1200+i);
		// Retours courts du soubassement. Les pierres d'angle coiffent les deux faces.
		for (int32 Signe : {-1,1})
		{
			Parement(P+Rad*(TOUR-.8f),Rad,Tg*Signe,1.6f,Hp-.38f,Hp+3.f,TOUR+.6f,1470+i*2+Signe);
			Parement(P+Tg*(Signe*TOUR),Tg*Signe,-Rad,.60f,Hp-.38f,Hp+3.f,-TOUR+.8f,1570+i*2+Signe);
			B.bCol=false; B.Cur=6;
			for(int32 Rang=0;Rang<7;++Rang)
			{
				const float Z=Hp-.42f+Rang*.48f;
				const FVector2D Coin=P+Rad*(TOUR+.71f)+Tg*(Signe*(TOUR+.51f));
				B.Coul=Lin(.355f,.305f,.244f);
				B.BoxZ(Coin,Z,Z+.465f,Rang%2==0?.23f:.19f,Rang%2==0?.19f:.23f,Az);
			}
			B.bCol=true; B.Cur=0; B.Coul=FColor::White;
		}
		if(i==3 || i==4 || i==6 || i==7)
			Signal(FVector(P+Rad*(TOUR+.93f),Hp+4.7f),Rad,i==4 || i==6);
		B.Cur=6; B.Coul=Lin(.35f,.32f,.29f);
		for (int32 a : {-1,1}) for (int32 b : {-1,1})
		{
			const FVector2D Pile=P+Rad*(4.f*a)+Tg*(4.f*b);
			B.BoxZ(Pile,Hp+H_MUR,Hp+H_TOUR-1.f,1.f,1.f,Az);
			B.bCol=false;
			for (int32 J=0;J<9;++J)
			{
				const float Bas=Hp+H_MUR+J*(2.f/3.f);
				const float Teinte=.25f+.18f*Hache(i*10.f+J,a+3.f*b);
				B.Coul=Lin(Teinte,Teinte*.93f,Teinte*.84f);
				B.BoxZ(Pile,Bas+.009f,Bas+.657f,1.026f,1.032f,Az);
			}
			B.Coul=Lin(.35f,.32f,.29f);
			B.bCol=true;
		}
		B.BoxZ(P, Hp + H_TOUR - 1.f, Hp + H_TOUR, TOUR, TOUR, Az); // plafond de la salle = sol du sommet
		if (bMonte)
		{
			// merlons sur trois cotes ; le cote de la cour reste ouvert sur l'escalier
			for (int32 k = -2; k <= 2; k++) { B.BoxZ(P + Rad * 4.6f + Tg * (k * 2.f), Hp + H_TOUR, Hp + H_TOUR + 1.5f, 0.4f, 0.55f, Az); for (int32 c = -1; c <= 1; c += 2) B.BoxZ(P + Tg * (c * 4.6f) + Rad * (k * 2.f), Hp + H_TOUR, Hp + H_TOUR + 1.5f, 0.55f, 0.4f, Az); }
			for (int32 c = -1; c <= 1; c += 2) B.BoxZ(P - Rad * 4.6f + Tg * (c * 3.6f), Hp + H_TOUR, Hp + H_TOUR + 1.5f, 0.4f, 1.f, Az);
			// escalier droit depuis la cour jusqu'au sommet, sur un massif de pierre
			const int32 n = FMath::CeilToInt(H_TOUR / 0.34f); const float Long = n * 0.5f;
			B.Escalier(P - Rad * (TOUR + Long), P - Rad * TOUR, Hp, Hp + H_TOUR, 2.4f, Hp - 1.f);
			// lumiere au sommet : feu rouge a -7, lanterne de givre a +7
			const FVector Lp(P.X, P.Y, Hp + H_TOUR + 2.f);
			AjouterLumiere(Lp, FLinearColor(1.f, 0.32f, 0.1f), 60.f, 30.f, 2); AjouterLumiere(Lp, FLinearColor(0.45f, 0.7f, 1.f), 40.f, 30.f, 3);
			B.Cur = 2; B.bCol = false; B.Coul = FColor::White; B.Tronc(6, FVector(P.X, P.Y, Hp + H_TOUR), 0.6f, Hp + H_TOUR + 0.5f, 0.4f); B.bCol = true; // brasero
		}
		else
		{
			// Beffrois de levage de la vieille fonderie. Une des deux cages
			// du portail s'est affaissée. Sur l'autre, la poulie est restée
			// prisonnière des étriers après la chute de la cloche.
			B.bCol=false;
			const bool Debout=i==9 || i==1 || i==6;
			const float FlecheFer=Debout ? (i==9 ? 7.5f : 5.1f) : 2.8f;
			const FColor FerNoir=Lin(.041f,.036f,.033f), Rouille=Lin(.328f,.134f,.038f);
			auto ForgeTour=[&](float FaceTour,float LargeTour,float Elev)
			{
				return FVector(P+Rad*FaceTour+Tg*LargeTour,Hp+H_TOUR+Elev);
			};
			// Les contreforts débordent des assises sans mordre sur la ronde.
			for(int32 BordTour : {-1,1})
			{
				const float LargePile=BordTour*4.09f;
				for(int32 AssiseTour=0;AssiseTour<13;++AssiseTour)
				{
					const float EpTour=1.4f-AssiseTour*.077f;
					const float TeinteTour=.23f+.14f*Hache(AssiseTour+1,i+BordTour*7);
					B.Cur=6; B.Coul=Lin(TeinteTour,TeinteTour*.91f,TeinteTour*.84f);
					B.Box(ForgeTour(4.99f+EpTour*.46f,LargePile,-14.8f+AssiseTour*.982f),
						FVector(EpTour*.55f,.74f-.019f*AssiseTour,.482f),Az);
					if(AssiseTour%4==2)
					{
						B.Coul=Lin(.415f,.378f,.315f);
						B.Box(ForgeTour(5.f+EpTour*.48f,LargePile,-14.36f+AssiseTour*.982f),
							FVector(EpTour*.59f,.84f-.019f*AssiseTour,.102f),Az);
					}
				}
				B.Cur=1; B.Coul=FerNoir;
				B.Poutre(ForgeTour(5.23f,LargePile,-3.37f),ForgeTour(5.23f,LargePile,-.38f),.27f,.32f);
				// Demi-ogives sous le plancher du treuil, avec cintres rouillés.
				for(int32 SegmentFer=0;SegmentFer<8;++SegmentFer)
				{
					auto CintreTour=[&](float Progression)
					{
						return ForgeTour(5.14f,BordTour*3.17f*(1.f-Progression*Progression),-4.32f+Progression*3.36f);
					};
					const FVector ArceauA=CintreTour(.125f*SegmentFer);
					const FVector ArceauB=CintreTour(.125f*(SegmentFer+1));
					B.Cur=6; B.Coul=Lin(.34f,.307f,.261f);
					B.Poutre(ArceauA,ArceauB,.49f,.385f);
					B.Cur=1; B.Coul=Rouille;
					B.Poutre(ArceauA+FVector(Rad*.26,0),ArceauB+FVector(Rad*.26,0),.071f,.083f);
				}
				// Crénelage fracturé, avec des lits de pierre encore en porte-à-faux.
				for(int32 DentTour=0;DentTour<9;++DentTour)
				{
					const int32 NombreLits=1+int32(Hache(i*17.f+DentTour,BordTour)*4.94f);
					for(int32 LitTour=0;LitTour<NombreLits;++LitTour)
					{
						const float ErosionTour=Hache(LitTour*31.f+DentTour,BordTour+12.f*i);
						B.Cur=6; B.Coul=Lin(.21f+.16f*ErosionTour,.195f+.13f*ErosionTour,.18f+.11f*ErosionTour);
						B.Box(ForgeTour(BordTour*4.95f,(DentTour-4)*1.148f,.22f+.446f*LitTour),
							FVector(.48,.564f-.067f*ErosionTour,.214),Az+(LitTour==NombreLits-1 ? ErosionTour*9.f-4.f : 0.f));
					}
				}
				B.Cur=1; B.Coul=FerNoir;
				for(int32 PanTour : {-1,1})
				{
					const float SommetFer=Debout ? FlecheFer : (BordTour>0 ? 4.87f : 1.85f)+PanTour*.51f;
					const FVector AxeFer=ForgeTour(PanTour*2.24f,BordTour*2.96f,SommetFer);
					B.Poutre(ForgeTour(PanTour*2.24f,BordTour*3.58f,0),AxeFer,.454f,.49f);
					B.Poutre(ForgeTour(PanTour*3.6f,BordTour*4.27f,.19f),AxeFer-FVector(0,0,.48),.23f,.31f);
					B.Coul=Rouille;
					B.Box(AxeFer-FVector(0,0,.34),FVector(.316,.33,.125),Az);
					B.Coul=FerNoir;
					if(Debout)
					{
						const FVector FaiteTour=ForgeTour(PanTour*2.24f,0,FlecheFer+1.68f);
						B.Poutre(AxeFer,FaiteTour,.32f,.36f);
						B.Poutre(ForgeTour(PanTour*2.24f,BordTour*3.16f,FlecheFer-1.72f),FaiteTour,.17f,.22f);
					}
				}
			}
			B.Cur=1; B.Coul=FerNoir;
			if(Debout)
			{
				B.Poutre(ForgeTour(-2.73f,0,FlecheFer+1.63f),ForgeTour(2.73f,0,FlecheFer+1.63f),.35f,.38f);
				B.Poutre(ForgeTour(-2.93f,0,FlecheFer*.55f),ForgeTour(2.93f,0,FlecheFer*.55f),.54f,.54f);
				for(int32 FlancTour : {-1,1})
				{
					B.Poutre(ForgeTour(FlancTour*2.24f,-3.52f,FlecheFer*.55f),ForgeTour(FlancTour*2.24f,3.52f,FlecheFer*.55f),.52f,.45f);
					B.Poutre(ForgeTour(-2.48f,FlancTour*2.96f,FlecheFer),ForgeTour(2.48f,FlancTour*2.96f,FlecheFer),.45f,.42f);
				}
				auto Jante=[&](int32 Numero,float RayonRoue)
				{
					const float ThetaTour=PI*Numero/16.f;
					return ForgeTour(2.66f,FMath::Cos(ThetaTour)*RayonRoue,FlecheFer*.55f+FMath::Sin(ThetaTour)*RayonRoue);
				};
				for(int32 DentFer=0;DentFer<32;++DentFer)
				{
					B.Coul=Rouille; B.Poutre(Jante(DentFer,2.28f),Jante(DentFer+1,2.28f),.29f,.28f);
					B.Coul=FerNoir; B.Poutre(Jante(DentFer,1.96f),Jante(DentFer+1,1.96f),.17f,.125f);
					if(DentFer%4==0) B.Poutre(Jante(DentFer,0),Jante(DentFer,2.23f),.28f,.206f);
					if(DentFer%2==0) B.Poutre(Jante(DentFer,2.28f),Jante(DentFer,2.63f),.22f,.23f);
				}
				B.Coul=Rouille; B.Box(Jante(0,0),FVector(.386,.397,.397),Az);
				Signal(ForgeTour(5.81f,0,-2.19f),Rad,i==9);
			}
			else
			{
				// Deux fermes rompues s'appuient sur le noyau de maçonnerie.
				for(int32 Chevron=0;Chevron<4;++Chevron)
				{
					const float ProfTour=2.6f-Chevron*1.73f;
					B.Coul=Chevron%2 ? C_BOIS : FerNoir;
					B.Poutre(ForgeTour(ProfTour,-3.58f,.28f),ForgeTour(ProfTour,3.87f,4.56f+Chevron*.21f),.339f,.427f);
				}
				B.Poutre(ForgeTour(-3.36f,2.93f,4.45f),ForgeTour(3.31f,2.93f,4.1f),.55f,.52f);
				B.Poutre(ForgeTour(2.77f,-3.41f,1.32f),ForgeTour(-2.76f,-4.11f,2.03f),.36f,.38f);
			}
			B.bCol=true;
		}
	}
	// lumieres de la porte et de la cour
	{
		const FVector2D Pp = Pol(Re + 4.f, PorteCIT);
		AjouterLumiere(FVector(Pp.X, Pp.Y, Hp + 6.f), FLinearColor(1.f, 0.4f, 0.12f), 50.f, 26.f, 2); AjouterLumiere(FVector(Pp.X, Pp.Y, Hp + 6.f), FLinearColor(0.5f, 0.75f, 1.f), 35.f, 26.f, 3);
		AjouterLumiere(FVector(0, 0, Hp + 10.f), FLinearColor(1.f, 0.35f, 0.1f), 40.f, 60.f, 2);
	}
	// terrains libres pour les batiments a venir : quatre emplacements marques par des bornes de pierre
	B.Cur = 0;
	for (int32 k = 0; k < 4; k++)
	{
		const FVector2D Cc = Pol(42.f, PorteCIT + 180.f + (k - 1.5f) * 55.f);
		for (int32 a = -1; a <= 1; a += 2) for (int32 b = -1; b <= 1; b += 2) B.BoxZ(Cc + FVector2D(a * 9.f, b * 9.f), Hp - 0.3f, Hp + 0.5f, 0.3f, 0.3f, 0.f);
	}

	// ======================= VILLAGE : cabane de rondins, auberge, forge autour d'une petite place, face a la place
	{
		const FVector2D Vc = VillageCIT; const float Hv = Hauteur(Vc.X, Vc.Y); const float AzCit = FMath::RadiansToDegrees(FMath::Atan2(-Vc.Y, -Vc.X));
		TArray<FVector> Fumees; // sommets des cheminees (m), d'ou monte la fumee
		auto Batir = [&](int32 Genre, float AzPos, float Dist)
		{
			const FVector2D P = Vc + Pol(Dist, AzPos); const float AzF = AzPos + 180.f; // la facade regarde la place
			const FVector2D F = Pol(1.f, AzF), Tg(-F.Y, F.X);
			const float W = Genre == 1 ? 7.f : Genre == 2 ? 4.f : 5.f, Dp = Genre == 1 ? 5.f : Genre == 2 ? 3.5f : 4.f; // demi-largeur, demi-profondeur
			B.Cur = 0; B.BoxZ(P, Hv - 1.5f, Hv + 0.5f, Dp + 0.3f, W + 0.3f, AzF); // soubassement de pierre
			if (Genre == 2)
			{
				// forge : appentis ouvert sur la place, foyer, cheminee, enclume, auge
				B.BoxZ(P - F * (Dp - 0.3f), Hv + 0.5f, Hv + 4.5f, 0.3f, W, AzF);
				B.BoxZ(P - F * (Dp - 1.3f) + Tg * (W - 1.3f), Hv + 0.5f, Hv + 1.4f, 1.f, 1.f, AzF); // foyer
				B.BoxZ(P - F * (Dp - 1.3f) + Tg * (W - 1.3f), Hv + 1.4f, Hv + 8.5f, 0.7f, 0.7f, AzF); // cheminee
				Fumees.Add(FVector(FVector2D(P - F * (Dp - 1.3f) + Tg * (W - 1.3f)), Hv + 8.6f));
				B.Cur = 2; B.bCol = false; B.BoxZ(P - F * (Dp - 1.3f) + Tg * (W - 1.3f), Hv + 1.4f, Hv + 1.55f, 0.8f, 0.8f, AzF); B.bCol = true;
				AjouterLumiere(FVector(FVector2D(P - F * (Dp - 1.3f) + Tg * (W - 1.3f)), Hv + 2.2f), FLinearColor(1.f, 0.45f, 0.12f), 70.f, 18.f, 0);
				B.Cur = 0; B.Coul = FColor::White; B.BoxZ(P + F * 0.5f, Hv + 0.5f, Hv + 1.f, 0.35f, 0.25f, AzF); B.Coul = C_FER; B.Cur = 1; B.BoxZ(P + F * 0.5f, Hv + 1.f, Hv + 1.35f, 0.6f, 0.2f, AzF); // enclume
				B.Coul = C_BOIS; B.BoxZ(P + Tg * (-W + 1.2f) + F * 1.f, Hv + 0.5f, Hv + 1.2f, 1.f, 0.45f, AzF); // auge
				B.Coul = C_BOIS; for (int32 a = -1; a <= 1; a += 2) B.BoxZ(P + F * (Dp - 0.3f) + Tg * (a * (W - 0.3f)), Hv + 0.5f, Hv + 4.f, 0.18f, 0.18f, AzF);
				B.Coul = C_BARDEAU; B.bCol = false; B.Poutre(FVector(FVector2D(P + F * (Dp + 0.6f)), Hv + 3.9f), FVector(FVector2D(P - F * (Dp + 0.3f)), Hv + 5.f), 2.f * W + 1.f, 0.25f); B.bCol = true;
				return;
			}
			// murs de rondins : bandes alternees, ecorce de bouleau clouee sur la facade ; une porte et des fenetres sombres
			const int32 nR = Genre == 1 ? 22 : 10; const float hR = 0.32f;
			B.Cur = 3; B.bCol = false;
			for (int32 r = 0; r < nR; r++)
			{
				// rondins ronds croises aux angles (queue d'aronde a la russe), bouts qui depassent, teintes inegales
				const float z = Hv + 0.5f + r * hR + 0.17f; const bool bFace = r % 2 == 0;
				for (int32 c = -1; c <= 1; c += 2)
				{
					const float g = 0.85f + 0.3f * Hache(r * 1.7f, c + Genre * 3.f); const FColor Cb = (r + (c > 0)) % 3 ? C_BOIS : C_BOIS2;
					B.Coul = FColor(uint8(FMath::Min(255.f, Cb.R * g)), uint8(FMath::Min(255.f, Cb.G * g)), uint8(FMath::Min(255.f, Cb.B * g)));
					const float rr = 0.18f + 0.025f * Hache(r, c * 2.f + Genre);
					if (bFace) Rondin(FVector(FVector2D(P + F * (c * Dp) - Tg * (W + 0.45f)), z), FVector(FVector2D(P + F * (c * Dp) + Tg * (W + 0.45f)), z), rr);
					else Rondin(FVector(FVector2D(P + Tg * (c * W) - F * (Dp + 0.45f)), z), FVector(FVector2D(P + Tg * (c * W) + F * (Dp + 0.45f)), z), rr);
				}
			}
			// givre : liseres blancs sur les rondins du bas et les bouts (neige collee par le vent)
			B.Coul = C_ECORCE; for (int32 c = -1; c <= 1; c += 2) for (int32 r = 0; r < 3; r++) B.BoxZ(P + F * (c * (Dp + 0.14f)), Hv + 0.5f + r * hR * 2.f + 0.33f, Hv + 0.5f + r * hR * 2.f + 0.37f, 0.03f, W + 0.3f, AzF);
			B.Cur = 3; B.Coul = C_BOIS; B.BoxZ(P, Hv + 0.5f, Hv + 0.5f + nR * hR, Dp - 0.06f, W - 0.06f, AzF); // mur plein derriere les rondins (plus de jour entre les rangs)
			B.bCol = true; B.Cur = 0; B.bVis = false; B.BoxZ(P, Hv + 0.5f, Hv + 0.5f + nR * hR, Dp, W, AzF); B.bVis = true; // collision des murs
			const float Hm = Hv + 0.5f + nR * hR;
			B.Cur = 1; B.bCol = false; B.Coul = Lin(.03f, .025f, .02f);
			B.BoxZ(P + F * (Dp + 0.2f), Hv + 0.5f, Hv + 2.6f, 0.05f, 0.7f, AzF); // porte
			for (int32 e = 0; e < (Genre == 1 ? 2 : 1); e++) for (int32 c = -1; c <= 1; c += 2) { B.BoxZ(P + F * (Dp + 0.2f) + Tg * (c * W * 0.55f), Hv + 1.6f + e * 3.4f, Hv + 2.6f + e * 3.4f, 0.05f, 0.55f, AzF); B.Coul = C_BOIS2; for (int32 v = -1; v <= 1; v += 2) B.BoxZ(P + F * (Dp + 0.24f) + Tg * (c * W * 0.55f + v * 0.62f), Hv + 1.5f + e * 3.4f, Hv + 2.7f + e * 3.4f, 0.04f, 0.07f, AzF); B.Coul = Lin(.03f, .025f, .02f); }

			// toit a deux pans (faitage parallele a la facade) et pignons
			B.Coul = C_BARDEAU; const float Hf = Hm + W * 0.75f;
			for (int32 c = -1; c <= 1; c += 2)
			{
				// bardeaux : rangs qui se recouvrent, planchettes de largeurs et de teintes inegales ; neige sur le haut du pan, liseré de givre a l'egout
				const FVector Eg(FVector2D(P + F * (c * (Dp + 0.8f))), Hm - 0.2f), Fa(FVector2D(P), Hf); const int32 nRg = 9; B.Cur = 4;
				B.Poutre(Eg + FVector(0, 0, -0.08f), Fa + FVector(0, 0, -0.08f), 2.f * W + 1.2f, 0.12f); // voligeage
				for (int32 j = 0; j < nRg; j++)
				{
					const FVector Ra = FMath::Lerp(Eg, Fa, float(j) / nRg), Rb = FMath::Lerp(Eg, Fa, FMath::Min(1.f, (j + 1.35f) / nRg)) + FVector(0, 0, 0.03f);
					for (float u = -W - 0.6f + 0.25f * (j % 2); u < W + 0.6f; )
					{
						const float l = FMath::Min(0.35f + 0.3f * Hache(u * 3.f, j + c * 7.f), W + 0.6f - u); const float g = 0.75f + 0.5f * Hache(u * 5.f + j, c);
						B.Coul = FColor(uint8(FMath::Min(255.f, C_BARDEAU.R * g)), uint8(FMath::Min(255.f, C_BARDEAU.G * g)), uint8(FMath::Min(255.f, C_BARDEAU.B * g)));
						const FVector Du(FVector2D(Tg * (u + l * 0.5f)), 0.f); B.Poutre(Ra + Du, Rb + Du, l - 0.04f, 0.05f); u += l;
					}
				}
				B.Coul = C_ECORCE; B.Poutre(FMath::Lerp(Eg, Fa, 0.45f) + FVector(0, 0, 0.1f), Fa + FVector(0, 0, 0.12f), 2.f * W + 0.6f, 0.08f); // neige
				B.Poutre(Eg + FVector(0, 0, 0.06f), FMath::Lerp(Eg, Fa, 0.08f) + FVector(0, 0, 0.06f), 2.f * W + 1.2f, 0.05f); // givre a l'egout
			}
			B.Coul = C_BOIS; B.Cur = 3;
			for (int32 c = -1; c <= 1; c += 2) { const FVector2D Q = P + Tg * (c * W); B.Tri(FVector(FVector2D(Q + F * Dp), Hm), FVector(FVector2D(Q - F * Dp), Hm), FVector(FVector2D(Q), Hf - 0.2f)); B.Tri(FVector(FVector2D(Q - F * Dp), Hm), FVector(FVector2D(Q + F * Dp), Hm), FVector(FVector2D(Q), Hf - 0.2f)); }
			B.bCol = true; B.Cur = 0; B.bVis = false; B.BoxZ(P, Hm, Hf - 1.f, Dp * 0.6f, W, AzF); B.bVis = true;
			// cheminee de pierre contre le pignon, qui fume
			{
				const FVector2D Qc = P + Tg * (W + 0.42f) + F * (Dp * 0.35f);
				B.Cur = 0; B.Coul = FColor::White; B.bCol = false; B.BoxZ(Qc, Hv - 0.3f, Hf + 1.1f, 0.45f, 0.42f, AzF); B.BoxZ(Qc, Hf + 1.1f, Hf + 1.35f, 0.55f, 0.52f, AzF); B.bCol = true;
				Fumees.Add(FVector(Qc, Hf + 1.4f));
			}
			if (Genre == 1)
			{
				// auberge : balcon de bois sur la facade, enseigne
				B.Cur = 1; B.Coul = C_BOIS2; B.BoxZ(P + F * (Dp + 0.8f), Hv + 3.6f, Hv + 3.8f, 0.8f, W * 0.7f, AzF);
				B.bCol = false; B.BoxZ(P + F * (Dp + 1.55f), Hv + 3.8f, Hv + 4.8f, 0.05f, W * 0.7f, AzF); B.bCol = true;
				B.Coul = C_FER; B.BoxZ(P + F * (Dp + 1.f) + Tg * (W - 0.6f), Hv + 2.8f, Hv + 2.9f, 1.f, 0.05f, AzF); B.Coul = C_BOIS2; B.BoxZ(P + F * (Dp + 1.6f) + Tg * (W - 0.6f), Hv + 2.f, Hv + 2.8f, 0.05f, 0.6f, AzF);
			}
			else { B.Cur = 1; B.Coul = C_BOIS2; B.BoxZ(P + F * (Dp + 1.f), Hv + 0.5f, Hv + 0.75f, 1.f, 1.8f, AzF); } // perron de la cabane de rondins
			Poser(TEXT("wooden_lantern_01"), FVector(FVector2D(P + F * (Dp + 0.9f) + Tg * 1.1f), Hv + 0.75f), AzF, 1.6f, { TEXT(""), TEXT("_door"), TEXT("_handle") }); // lanterne de bois au pied du perron
			AjouterLumiere(FVector(FVector2D(P + F * (Dp + 1.f)), Hv + 2.8f), FLinearColor(1.f, 0.55f, 0.2f), 25.f, 14.f, 2);
			AjouterLumiere(FVector(FVector2D(P + F * (Dp + 1.f)), Hv + 2.8f), FLinearColor(0.5f, 0.75f, 1.f), 20.f, 14.f, 3);
		};
		Batir(0, AzCit + 75.f, 19.f);   // cabane de rondins
		Batir(1, AzCit - 75.f, 21.f);   // auberge a etage
		Batir(2, AzCit + 180.f, 17.f);  // forge
		// fumee des cheminees : bouffees ouvertes et animees par M_MzFumee (WPO), 40 par cheminee
		if (UMaterialInterface* Mfu = Matiere(TEXT("M_MzFumee")))
		{
			UProceduralMeshComponent* Fu = NewObject<UProceduralMeshComponent>(this); Fu->SetupAttachment(RootComponent); Fu->RegisterComponent(); Fu->SetWorldLocation(FVector::ZeroVector);
			TArray<FVector> Pf; TArray<int32> Tf; TArray<FVector> Nf; TArray<FVector2D> U0, U1;
			for (int32 c = 0; c < Fumees.Num(); c++) for (int32 i = 0; i < 40; i++)
			{
				const int32 b = Pf.Num(); const float G = (i + 0.5f) / 40.f + c * 0.37f;
				for (int32 k = 0; k < 4; k++) { Pf.Add(Fumees[c] * 100.f); Nf.Add(FVector(0, 0, 1)); U0.Add(FVector2D(k & 1, k >> 1)); U1.Add(FVector2D(G, 0)); }
				Tf.Append({ b, b + 1, b + 3, b, b + 3, b + 2 });
			}
			Fu->CreateMeshSection(0, Pf, Tf, Nf, U0, U1, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
			Fu->SetMaterial(0, Mfu); Fu->SetCastShadow(false); Fu->SetCollisionEnabled(ECollisionEnabled::NoCollision); Fu->SetBoundsScale(400.f);
		}
		// puits au milieu de la place
		B.Cur = 0; B.Coul = FColor::White; B.Tronc(8, FVector(Vc.X, Vc.Y, Hv - 0.3f), 1.2f, Hv + 0.9f, 1.2f);
		B.Cur = 1; B.Coul = C_BOIS; for (int32 c = -1; c <= 1; c += 2) B.BoxZ(Vc + FVector2D(c * 1.1f, 0), Hv + 0.9f, Hv + 2.6f, 0.1f, 0.1f, 0); B.bCol = false; B.BoxZ(Vc, Hv + 2.6f, Hv + 2.75f, 1.3f, 0.12f, 0); B.bCol = true;
	}
	// ======================= CAIRNS aux sommets des collines (points de vue)
	B.Cur = 0; B.Coul = FColor::White;
	for (const FVector2D& S : SommetsCIT)
	{
		const float h = Hauteur(S.X, S.Y);
		for (int32 k = 0; k < 4; k++) { const float t = 0.9f - 0.18f * k; B.Box(FVector(S.X + 3.f, S.Y, h - 0.2f + k * 0.7f + t * 0.4f), FVector(t, t * 0.8f, t * 0.45f), Rs.FRandRange(0.f, 90.f)); }
		B.Cur = 1; B.Coul = C_BOIS; B.BoxZ(S + FVector2D(-2.f, 1.f), h - 0.5f, h + 2.2f, 0.09f, 0.09f, 0); B.bCol = false; B.BoxZ(S + FVector2D(-2.f, 1.f), h + 1.7f, h + 1.95f, 0.6f, 0.04f, 30.f); B.bCol = true; B.Cur = 0; B.Coul = FColor::White;
	}

	// ======================= AJOUTS DU LIVRE : pont du troll, chemin creux des bucherons, marais mal gele, cote aux loups
	auto DistLigne = [](const FVector2D& Q, const TArray<FVector2D>& L) { float d = 1e9f; for (int32 k = 0; k + 1 < L.Num(); k++) { const FVector2D E = L[k + 1] - L[k]; const float t = FMath::Clamp(FVector2D::DotProduct(Q - L[k], E) / FMath::Max(E.SizeSquared(), 1e-3f), 0.f, 1.f); d = FMath::Min(d, FVector2D::Distance(Q, L[k] + E * t)); } return d; };
	const FColor C_ROC = Lin(.20f, .21f, .19f), C_ROC2 = Lin(.15f, .16f, .15f), C_LOUP = Lin(.11f, .11f, .12f), C_JONC = Lin(.42f, .37f, .22f);
	const TSharedPtr<FJsonObject>* Op = nullptr;
	if (Plan->TryGetObjectField(TEXT("pont"), Op))
	{
		// le pont : une arche de pierre en dos d'ane au-dessus du torrent gele ; tablier et parapets en collision, piles enfoncees dans les berges
		const float Az = (*Op)->GetNumberField(TEXT("az")), r0 = (*Op)->GetNumberField(TEXT("r0")), r1 = (*Op)->GetNumberField(TEXT("r1"));
		const FVector2D A = Pol(r0, Az), U = Pol(1.f, Az), Tv(-U.Y, U.X); const float L = r1 - r0, Demi = 2.4f;
		const float zA = Hauteur(A.X, A.Y) + 0.12f, zB = Hauteur(A.X + U.X * L, A.Y + U.Y * L) + 0.12f;
		auto ZT = [&](float f) { return FMath::Lerp(zA, zB, f) + 1.6f * FMath::Sin(f * PI); };
		const FVector2D Mi = A + U * (L * 0.5f); const float zc = Hauteur(Mi.X, Mi.Y);
		PontCIT[0] = FVector(A, zA); PontCIT[1] = FVector(A + U * L, zB);
		B.Cur = 0; B.Coul = FColor::White; B.bCol = true;
		const int32 nT = 16;
		for (int32 k = 0; k < nT; k++)
		{
			const float f0 = float(k) / nT, f1 = float(k + 1) / nT;
			const FVector P0(A + U * (L * f0), ZT(f0)), P1(A + U * (L * f1), ZT(f1));
			B.Poutre(P0 - FVector(0, 0, 0.35f), P1 - FVector(0, 0, 0.35f), 2.f * Demi, 0.7f); // tablier
			for (int32 c = -1; c <= 1; c += 2) B.Poutre(P0 + FVector(Tv * (c * (Demi - 0.25f)), 0.55f), P1 + FVector(Tv * (c * (Demi - 0.25f)), 0.55f), 0.5f, 1.1f); // parapets
			// tympans : de l'intrados de l'arche (ou du fond des berges) jusque sous le tablier
			const float fm = (f0 + f1) * 0.5f, t = (fm - 0.5f) / 0.33f, zTop = ZT(fm) - 0.7f;
			const FVector2D Pm = A + U * (L * fm); const float zSol = Hauteur(Pm.X, Pm.Y) - 1.f;
			const float zBas = FMath::Abs(t) < 1.f ? FMath::Max(zSol, zc + (zTop - 1.2f - zc) * FMath::Sqrt(1.f - t * t)) : zSol;
			if (zTop - zBas > 0.2f) B.BoxZ(Pm, zBas, zTop, L / nT * 0.5f + 0.02f, Demi - 0.1f, Az);
		}
		// claveaux de l'arche, en saillie sur les deux faces
		B.bCol = false;
		for (int32 k = 0; k <= 20; k++) { const float t = -1.f + 2.f * k / 20.f, f = 0.5f + 0.33f * t; const FVector2D Pm = A + U * (L * f); const float zTop = ZT(f) - 0.7f, z = zc + (zTop - 1.2f - zc) * FMath::Sqrt(FMath::Max(0.f, 1.f - t * t)); B.Box(FVector(Pm, z + 0.1f), FVector(0.35f, Demi + 0.12f, 0.45f), Az + 6.f * t); }
		// le troll : une masse de roc assise sur le parapet aval, les jambes pendues au-dessus du torrent (environ 4 m debout)
		const FVector2D S = A + U * (L * 0.52f) + Tv * (Demi - 0.25f); const float zs = ZT(0.52f) + 1.1f; TrollCIT = S;
		// sculpte en rochers Poly Haven (boulder_01) : un troll petrifie, neige sur les epaules ; a defaut, l'ancien troll en blocs
		if (Ism(TEXT("boulder_01"), TEXT("")))
		{
			const FVector Up(0, 0, 1), Ux(U, 0), Tx(Tv, 0);
			Sculpter(TEXT("boulder_01"), FVector(S + Tv * 0.35f, zs + 0.75f), Ux, FVector(2.1f, 1.9f, 2.f), 0.f);          // tronc
			Sculpter(TEXT("boulder_01"), FVector(S + Tv * 0.6f, zs + 1.65f), Ux, FVector(2.7f, 1.5f, 1.f), 12.f);          // epaules voutees
			Sculpter(TEXT("boulder_01"), FVector(S + Tv * 1.1f, zs + 2.05f), Tx, FVector(1.05f, 0.95f, 0.85f), 30.f);      // tete basse
			Sculpter(TEXT("boulder_01"), FVector(S + Tv * 1.62f, zs + 1.95f), Tx, FVector(0.55f, 0.35f, 0.32f), 70.f);     // nez
			for (int32 c = -1; c <= 1; c += 2)
			{
				const FVector Ep(S + Tv * 0.55f + U * (c * 1.15f), zs + 1.55f), Co(S + Tv * 1.2f + U * (c * 1.3f), zs + 0.7f), Ma(S + Tv * 1.6f + U * (c * 0.8f), zs + 0.2f);
				const FVector Ha(S + Tv * 0.2f + U * (c * 0.55f), zs + 0.15f), Ge(S + Tv * 1.55f + U * (c * 0.6f), zs + 0.05f), Pi(S + Tv * 1.9f + U * (c * 0.65f), zs - 1.75f);
				auto Membre = [&](const FVector& A0, const FVector& A1, float Ep2, float Rl) { Sculpter(TEXT("boulder_01"), (A0 + A1) * 0.5f, A1 - A0, FVector((A1 - A0).Size() + Ep2 * 0.6f, Ep2, Ep2 * 0.9f), Rl); };
				Membre(Ep, Co, 0.65f, 20.f * c); Membre(Co, Ma, 0.58f, 50.f * c);                                                          // bras trop longs
				Sculpter(TEXT("boulder_01"), Ma, Tx, FVector(0.7f, 0.6f, 0.45f), 15.f * c);                                               // mains sur les genoux
				Membre(Ha, Ge, 0.8f, 10.f * c); Membre(Ge, Pi, 0.62f, 35.f * c);                                                          // cuisses, jambes pendantes
				Sculpter(TEXT("boulder_01"), Pi + FVector(Tv * 0.25f, -0.1f), Tx, FVector(0.95f, 0.6f, 0.35f), 5.f);                       // pieds
			}
		}
		else
		{
		B.Cur = 1; B.Coul = C_ROC;
		B.Tronc(9, FVector(S + Tv * 0.35f, zs - 0.1f), 1.05f, zs + 1.55f, 0.8f, 10.f);                      // tronc massif
		B.Box(FVector(S + Tv * 0.55f, zs + 1.6f), FVector(0.75f, 1.25f, 0.42f), Az + 90.f);                  // epaules
		B.Coul = C_ROC2; B.Tronc(7, FVector(S + Tv * 1.05f, zs + 1.75f), 0.5f, zs + 2.45f, 0.36f, 20.f);    // tete basse, tendue en avant
		B.Poutre(FVector(S + Tv * 1.45f, zs + 2.1f), FVector(S + Tv * 1.85f, zs + 1.85f), 0.24f, 0.3f);      // nez
		B.Coul = C_ROC;
		for (int32 c = -1; c <= 1; c += 2)
		{
			const FVector Ep(S + Tv * 0.55f + U * (c * 1.15f), zs + 1.55f), Co(S + Tv * 1.2f + U * (c * 1.3f), zs + 0.7f), Ma(S + Tv * 1.6f + U * (c * 0.8f), zs + 0.2f);
			B.Poutre(Ep, Co, 0.55f, 0.55f); B.Poutre(Co, Ma, 0.5f, 0.5f); B.Box(Ma, FVector(0.35f, 0.3f, 0.22f), Az);   // bras trop longs, mains sur les genoux
			const FVector Ha(S + Tv * 0.2f + U * (c * 0.55f), zs + 0.15f), Ge(S + Tv * 1.55f + U * (c * 0.6f), zs + 0.05f), Pi(S + Tv * 1.9f + U * (c * 0.65f), zs - 1.75f);
			B.Poutre(Ha, Ge, 0.7f, 0.65f); B.Poutre(Ge, Pi, 0.55f, 0.55f); B.Box(Pi + FVector(Tv * 0.25f, -0.1f), FVector(0.5f, 0.3f, 0.18f), Az + 90.f); // cuisses, jambes pendantes, pieds
		}
		}
		B.bVis = false; B.bCol = true; B.Box(FVector(S + Tv * 0.5f, zs + 1.f), FVector(1.f, 1.3f, 1.1f), Az + 90.f); B.bVis = true; // on ne traverse pas le troll
		B.Cur = 0; B.Coul = FColor::White;
	}
	if (Plan->HasField(TEXT("creux")))
	{
		for (const auto& P : Plan->GetArrayField(TEXT("creux"))) CreuxCIT.Add(V2(P));
		const TSharedPtr<FJsonObject> M = Plan->GetObjectField(TEXT("marais")); MaraisCIT = V2(M->GetField<EJson::Array>(TEXT("p"))); MaraisR = M->GetNumberField(TEXT("r"));
		// marais mal gele : joncs, souches noyees
		B.Cur = 1; B.bCol = false; FRandomStream Rj(404);
		for (int32 k = 0; k < 260; k++)
		{
			const float a = Rj.FRandRange(0.f, 360.f), rr = MaraisR * FMath::Sqrt(Rj.FRandRange(0.1f, 1.05f)); const FVector2D Q = MaraisCIT + Pol(rr, a); const float h = Hauteur(Q.X, Q.Y);
			B.Coul = C_JONC; for (int32 t = 0; t < 4; t++) { const FVector2D Qt = Q + Pol(0.3f, a + t * 90.f); B.Poutre(FVector(Qt, h - 0.1f), FVector(Qt + Pol(0.15f, a + 40.f * t), h + Rj.FRandRange(0.8f, 1.7f)), 0.04f, 0.04f); }
		}
		for (int32 k = 0; k < 9; k++) { const FVector2D Q = MaraisCIT + Pol(MaraisR * Rj.FRandRange(0.2f, 0.8f), Rj.FRandRange(0.f, 360.f)); const float h = Hauteur(Q.X, Q.Y); B.Coul = Lin(.09f, .07f, .06f); B.Tronc(6, FVector(Q, h - 0.3f), 0.35f, h + Rj.FRandRange(1.f, 3.5f), 0.12f, Rj.FRandRange(0.f, 60.f)); }
		// le feu follet bleu : une lumiere qui flotte lentement le long du chemin creux
		FeuFollet = NewObject<UPointLightComponent>(this); FeuFollet->SetupAttachment(RootComponent); FeuFollet->RegisterComponent();
		FeuFollet->SetMobility(EComponentMobility::Movable); FeuFollet->SetIntensityUnits(ELightUnits::Candelas); FeuFollet->SetIntensity(60.f);
		FeuFollet->SetLightColor(FLinearColor(0.3f, 0.6f, 1.f)); FeuFollet->SetAttenuationRadius(1600.f); FeuFollet->SetSourceRadius(25.f); FeuFollet->SetCastShadows(false);
		AnimerFeuFollet(0.f);
	}
	if (Plan->TryGetObjectField(TEXT("loups"), Op))
	{
		// cote aux loups : des loups de pierre noire guettent la route au sommet de la bosse (silhouettes immobiles)
		LoupsCIT = V2((*Op)->GetField<EJson::Array>(TEXT("p")));
		const TArray<FVector2D>& Ro = CheminsCIT.IsValidIndex(2) ? CheminsCIT[2] : CheminsCIT[0]; FRandomStream Rl(77);
		B.Cur = 1;
		for (int32 k = 0; k < 6; k++)
		{
			const float a = 360.f * k / 6.f + Rl.FRandRange(-20.f, 20.f); FVector2D Q = LoupsCIT + Pol(Rl.FRandRange(9.f, 22.f), a);
			if (DistLigne(Q, Ro) < 7.f) Q += Pol(7.f, a);
			const float h = Hauteur(Q.X, Q.Y), Ac = FMath::RadiansToDegrees(FMath::Atan2(LoupsCIT.Y - Q.Y, LoupsCIT.X - Q.X)) + Rl.FRandRange(-40.f, 40.f);
			const FVector2D F = Pol(1.f, Ac), Lt(-F.Y, F.X); const bool bAssis = k % 3 == 0;
			B.Coul = C_LOUP; B.bCol = false;
			const FVector Ha(Q - F * 0.6f, h + (bAssis ? 0.35f : 0.75f)), Ep(Q + F * 0.55f, h + (bAssis ? 1.05f : 0.85f));
			B.Poutre(Ha, Ep, 0.42f, 0.5f);                                                                  // corps
			const FVector Te = Ep + FVector(F * 0.45f, bAssis ? 0.55f : 0.3f); B.Poutre(Ep, Te, 0.26f, 0.3f); // cou
			B.Box(Te, FVector(0.22f, 0.15f, 0.15f), Ac); B.Poutre(Te, Te + FVector(F * 0.35f, bAssis ? 0.12f : -0.08f), 0.11f, 0.1f); // tete, museau
			for (int32 c = -1; c <= 1; c += 2) B.Poutre(Te + FVector(Lt * (c * 0.08f), 0.12f), Te + FVector(Lt * (c * 0.1f) - F * 0.04f, 0.3f), 0.05f, 0.08f); // oreilles
			for (int32 c = -1; c <= 1; c += 2) { B.Poutre(FVector(FVector2D(Ep) + Lt * (c * 0.14f), Ep.Z - 0.15f), FVector(FVector2D(Ep) + Lt * (c * 0.14f) + F * 0.05f, h), 0.1f, 0.1f); B.Poutre(FVector(FVector2D(Ha) + Lt * (c * 0.15f), Ha.Z - 0.1f), FVector(FVector2D(Ha) + Lt * (c * 0.2f) + F * (bAssis ? 0.35f : -0.05f), h), 0.11f, 0.11f); }
			B.Poutre(Ha, FVector(FVector2D(Ha) - F * 0.55f, h + 0.25f), 0.1f, 0.12f);                    // queue basse
			B.bVis = false; B.bCol = true; B.Box(FVector(Q, h + 0.5f), FVector(0.8f, 0.3f, 0.5f), Ac); B.bVis = true;
		}
		// un poteau de bois au pied de la cote, des marques de griffes
		const FVector2D Pq = Ro.Num() > 1 ? Ro[1] : LoupsCIT; B.Coul = C_BOIS; B.bCol = true; B.BoxZ(Pq + Pol(4.f, 0.f), Hauteur(Pq.X + 4.f, Pq.Y) - 0.5f, Hauteur(Pq.X + 4.f, Pq.Y) + 2.4f, 0.12f, 0.12f, 0);
		B.Cur = 0; B.Coul = FColor::White;
	}

	// Promenade de la brèche à la porte, assises posées sur la butte.
	{
		B.bCol = false;
		B.bVis = true;
		FRandomStream Pavage(145), Gel(421);
		const float Rayon = Re + 7.4f;
		auto PointPave = [&](float D, float E, float Hausse)
		{
			const FVector2D P = Pol(Rayon + E, 90.f - FMath::RadiansToDegrees(D / Rayon));
			return FVector(P, Hauteur(P.X,P.Y) + Hausse);
		};
		const float Fin = Rayon * FMath::DegreesToRadians(90.f - PorteCIT);
		// Le chemin des sept veilles. Un relais de plus à chaque degré.
		// Les ornements restent hors du gabarit de marche et sans collision.
		for(int32 Veille=0;Veille<7;++Veille)
		{
			const float D=(Fin-4.f)*(.08f+.133f*Veille);
			const FVector Pied=PointPave(D,-2.98f,-.14f);
			const FVector Axe=FVector(Pied.X,Pied.Y,0).GetSafeNormal();
			const FVector Lat(-Axe.Y,Axe.X,0);
			const FVector Z(0,0,1);
			const float HauteurVeille=2.15f+.18f*Veille;
			B.Cur=13+Veille;
			B.Coul=Lin(.092f,.15f,.196f);
			B.Tronc(8,Pied,.24f,Pied.Z+HauteurVeille,.102f);
			B.Coul=Lin(.71f,.338f,.085f);
			const FVector Centre=Pied+Z*HauteurVeille;
			B.Poutre(Centre-Lat*.58,Centre+Lat*.58,.11f,.09f);
			// Rosace à losanges ajourés et franges de longueurs croissantes.
			for(int32 Cote : {-1,1})
			{
				const FVector Coin=Centre+Lat*(Cote*.47);
				B.Poutre(Coin,Centre+Z*.64,.055f,.075f);
				B.Poutre(Coin,Centre-Z*.56,.055f,.075f);
			}
			B.Coul=Lin(.31f,.78f,.87f);
			B.Tronc(6,Centre-Z*.21,.086f,Centre.Z+.3f,.025f);
			for(int32 Fil=0;Fil<=Veille;++Fil)
			{
				const FVector A=Centre+Lat*((Fil-.5*Veille)*.125)+Axe*.135;
				B.Poutre(A-Z*.08,A-Z*(.77+.12*(Fil%3)),.061f,.036f);
			}
			// Sur l'autre versant, les bois calcinés envahissent le talus.
			B.Cur=20+Veille;
			B.Coul=Lin(.107f,.058f,.048f);
			for(int32 Branche=0;Branche<3;++Branche)
			{
				const FVector Base=Pied+Lat*((Branche-1)*.33);
				const FVector CimeBrulee=Base+Z*(HauteurVeille*(Branche==1?1.2:.76))-Axe*.45+Lat*((Branche-1)*.37);
				B.Coul=Lin(.081f,.043f,.047f);
				B.Poutre(Base,CimeBrulee,.18f,.21f);
				const FVector Fourche=FMath::Lerp(Base,CimeBrulee,.65f);
				B.Poutre(Fourche,Fourche+Lat*.39+Z*.54,.09f,.1f);
				B.Coul=Lin(.83f,.14f,.035f);
				B.Poutre(CimeBrulee-Z*.13,CimeBrulee+Z*.065,.16f,.19f);
			}
		}
		B.Cur = 8;
		B.Coul = FColor(134,151,166);
		for (int32 Rang = -2; Rang <= 2; ++Rang)
		{
			for (float D = -9.f; D < Fin; )
			{
				const float Longueur = Pavage.FRandRange(0.68f, 1.35f);
				const float E = Rang * 0.71f, Rehausse = Pavage.FRandRange(0.012f, 0.027f);
				const float L = 0.34f - (FMath::Abs(Rang) == 2 ? Pavage.FRandRange(0.f,0.14f) : 0.f);
				const float F = D + Longueur - 0.033f;
				if (FMath::Abs(Rang) != 2 || Pavage.FRand() > 0.29f)
				{
					// Les joints suivent l'arrondi de la voie. L'eau a écaillé
					// chaque angle différemment, surtout du côté du talus.
					const float Usure = FMath::Abs(Rang)==2 ? .17f : .083f;
					auto Eclat = [&]() { return Gel.FRandRange(.013f,Usure); };
					const FVector2D Trace[] = {{D+Eclat(),E-L},{F-Eclat(),E-L},{F,E-L+Eclat()},{F,E+L-Eclat()},
						{F-Eclat(),E+L},{D+Eclat(),E+L},{D,E+L-Eclat()},{D,E-L+Eclat()}};
					const FVector SommetPave = PointPave((F+D)*.5f,E,Rehausse+.003f);
					const float Patine=.22f+.14f*Hache(D,Rang);
					B.Coul=Lin(Patine*.83f,Patine,Patine*1.09f);
					FVector Bord[8], Table[8];
					for (int32 J=0; J<8; ++J)
					{
						Bord[J]=PointPave(Trace[J].X,Trace[J].Y,Rehausse-.022f);
						Table[J]=FMath::Lerp(Bord[J],SommetPave,.072)+FVector(0,0,Gel.FRandRange(.018f,.021f));
					}
					const FVector Epaisseur(0,0,.16);
					for (int32 J=0; J<8; ++J)
					{
						const int32 Suite=(J+1)%8;
						B.Tri(SommetPave,Table[J],Table[Suite]);
						for (int32 Face=0; Face<3; ++Face) B.S[8].N.Last(Face)=FVector::UpVector;
						B.Quad(Table[J],Bord[J],Bord[Suite],Table[Suite]);
						B.Quad(Bord[J],Bord[J]-Epaisseur,Bord[Suite]-Epaisseur,Bord[Suite]);
					}
				}
				D += Longueur;
			}
		}
		// Dépôts discontinus sur la bordure exposée. Le bord fond dans le
		// sol sali et la crête claire s'étire dans le sens du vent.
		for (float Cote : {-1.f,1.f})
		{
			const int32 Longueur=FMath::CeilToInt((Fin+9.f)/.19f);
			Nappe(Longueur,16,[&](int32 Ligne,int32 Colonne,float& Albedo)
			{
				const float D=Ligne*.19f-9.f;
				const float Vent=.5f+.5f*FMath::Sin(.81f*D+1.1f*Cote);
				const float Vague=.5f+.5f*FMath::Cos(.49f*D-1.9f*Cote);
				const float Fondu=FMath::Clamp(FMath::Min(Ligne,Longueur-Ligne)*.07f,0.f,1.f);
				const float Q=Colonne*.125f-1.f;
				const float Axe=Cote*(2.91f+.16f*FMath::Sin(.97f*D)+.15f*FMath::Cos(1.88f*D));
				const float Decoupe=FMath::PerlinNoise2D(FVector2D(D*1.44,Cote*4.13+Q*.58));
				const float E=Axe+Q*(.69f+.23f*Vague+.36f*Vent+.22f*Decoupe)+.055f*FMath::Sin(Q*5.f+D*1.34f);
				const float Profil=FMath::Square(1.f-Q*Q);
				// La route découvre le sol gris là où le vent coupe la congère.
				const float Souffle=FMath::PerlinNoise2D(FVector2D(D*.64+Q*.32,E*1.18));
				const float TraceVent=FMath::PerlinNoise2D(FVector2D(D*.34+E*.67,E*3.58));
				// Les petites ondulations ne résistent qu'au creux d'un dépôt.
				// Sous trois centimètres, le gravier absorbe les plaques isolées.
				const float DepotVent=-.058f+.205f*Vent+.105f*Vague;
				const float Continuite=Fondu*FMath::SmoothStep(.029f,.101f,DepotVent);
				const float EpNeige=Continuite*(DepotVent+.052f*Souffle);
				const float Ride=.019f*FMath::Sin(8.f*E+2.f*D)+.024f*TraceVent;
				const float Poudre=FMath::PerlinNoise2D(FVector2D(D*2.17+E*4.1,E*4.83-D*.95));
				const float Somme=Profil*(EpNeige*(1.f+Cote*.55f*Q)+Ride*Continuite)-.019f+
					Continuite*(.014f*Souffle+.012f*Poudre)*(1.f-Q*Q)-.024f*Q*Q*Q*Q;
				// Au ras du sol, la neige se teinte de poussière. Le shader
				// M_MzTex sature les valeurs supérieures à 1 / 2,2.
				const float Sec=FMath::SmoothStep(-.018f,.113f,Somme);
				const float Humide=Cote<0.f ? .248f : .309f;
				Albedo=FMath::Lerp(Humide,.462f,Sec)+.034f*TraceVent+.032f*Poudre;
				return PointPave(D,E,Somme);
			});
		}

		// Mia : cuvettes en trompe-l'œil tangent au terrain. Les normales
		// rentrent vers le coussinet, sans rebord vertical ni cylindre.
		FSecC& Traces=B.S[9];
		FRandomStream Piste(417);
		for (int32 I=0; I<64; ++I)
		{
			const float D=.88f+I*.305f+Piste.FRandRange(-.029f,.029f);
			const float E=-1.945f-.087f*FMath::Sin(I*.43f)+(I%2==0?.067f:-.067f);
			const FVector CentrePatte=PointPave(D,E,0);
			const FVector Droite=FVector(CentrePatte.X,CentrePatte.Y,0).GetSafeNormal()
				.RotateAngleAxis(Piste.FRandRange(-9.f,9.f),FVector::UpVector);
			const FVector Avant(Droite.Y,-Droite.X,0);
			const float Ton=Piste.FRandRange(.32f,.44f);
			auto TracePatte = [&](float X,float Y,float Rx,float Ry)
			{
				const FVector Q=CentrePatte+X*Avant+Y*Droite;
				const int32 Base=Traces.P.Num();
				auto Point = [&](FVector P,FVector Normale,float Teinte)
				{
					P.Z=Hauteur(P.X,P.Y)+.002f;
					Traces.P.Add(P*100.);
					Traces.N.Add(Normale.GetSafeNormal());
					Traces.C.Add(Lin(Teinte*.89f,Teinte,Teinte*1.11f));
				};
				Point(Q,FVector::UpVector,Ton);
				constexpr int32 Segments=10;
				for(int32 J=0;J<Segments;++J)
				{
					const float Angle=2.f*PI*J/Segments;
					const FVector RayonLocal=Avant*(Rx*FMath::Cos(Angle))+Droite*(Ry*FMath::Sin(Angle));
					Point(Q+RayonLocal*.69,FVector::UpVector-RayonLocal.GetSafeNormal()*.68,Ton*.9f);
					Point(Q+RayonLocal,FVector::UpVector,.68f);
					const int32 A=Base+1+J*2, Suiv=Base+1+((J+1)%Segments)*2;
					Traces.T.Append({Base,Suiv,A,A,Suiv,A+1,A+1,Suiv,Suiv+1});
				}
			};
			TracePatte(-.024f,0,.038f,.047f);
			for (float Signe : {-1.f,1.f})
			{
				TracePatte(.026f,Signe*.054f,.022f,.016f);
				TracePatte(.055f,Signe*.021f,.025f,.018f);
			}
		}
		for (int32 I = 0; I * 6.f < Fin - 3.f; ++I)
		{
			const FVector Pied = PointPave(I * 6.f + 3.f, 2.85f, 0.f);
			const FVector Radial = FVector(Pied.X,Pied.Y,0).GetSafeNormal();
			// Balises de veille. Un fanal allumé indique le prochain relais ;
			// ceux éteints portent encore le givre du matin sur leur chaperon.
			const bool Drapeau=I%5==2, Allume=I%5==0 || I%5==3;
			const float Azimut=Radial.Rotation().Yaw+22.5f;
			const float Taille=.44f+.14f*Hache(I,41);
			auto SectionBalise = [&](float Bas,float R0,float Haut,float R1)
			{
				B.Tronc(8,Pied+FVector(0,0,Bas),R0,Pied.Z+Haut,R1,Azimut);
			};
			B.Cur=6; B.Coul=Lin(.23f,.231f,.245f);
			SectionBalise(-.24f,.386f,.173f,.363f);
			B.Coul=Lin(.36f,.341f,.32f);
			SectionBalise(.162f,.317f,Taille,.253f);
			B.Cur=1; B.Coul=C_FER;
			SectionBalise(Taille-.01f,.254f,Taille+.084f,.303f);
			B.Coul=Lin(.57f,.272f,.067f);
			SectionBalise(Taille+.08f,.301f,Taille+.111f,.296f);
			if(!Drapeau)
			{
				const float Assise=Taille+.105f;
				const float Toit=Assise+(Allume ? .408f : .271f);
				B.Cur=Allume ? 10 : 1; B.Coul=Allume ? FColor::White : Lin(.044f,.119f,.142f);
				if(Allume)
				{
					// Portée resserrée : les flaques d'ambre restent disjointes.
					AjouterLumiere(Pied+FVector(0,0,Assise+.194f),FLinearColor(1.f,.425f,.109f),1.76f,2.54f,0);
				}
				SectionBalise(Assise,.148f,Toit,.174f);
				B.Cur=1; B.Coul=C_FER;
				for(int32 J=0;J<8;++J)
				{
					const FVector2D Offset=Pol(1.f,Azimut+J*45.f);
					B.Poutre(Pied+FVector(Offset*.166f,Assise),Pied+FVector(Offset*.204f,Toit),.037f,.034f);
				}
				SectionBalise(Assise+.087f,.182f,Assise+.112f,.184f);
				SectionBalise(Toit-.078f,.195f,Toit-.051f,.198f);
				SectionBalise(Toit-.021f,.232f,Toit+.036f,.327f);
				B.Coul=Lin(.043f,.091f,.112f);
				SectionBalise(Toit+.023f,.331f,Toit+.243f,.052f);
				B.Coul=Lin(.68f,.334f,.071f);
				SectionBalise(Toit+.22f,.068f,Toit+.334f,.018f);
				if(!Allume)
				{
					B.Cur=7; B.Coul=FColor::White;
					SectionBalise(Toit+.075f,.304f,Toit+.262f,.062f);
				}
				continue;
			}
			B.Cur=1;
			const FVector Tete = Pied + FVector(0,0,4.8f);
			B.Coul = C_BOIS;
			B.Poutre(Pied,Tete+FVector(0,0,0.28f),0.15f,0.15f);
			B.Poutre(Tete-Radial*1.95f,Tete+Radial*0.26f,0.10f,0.10f);
			for(int32 CouleurVeille : {13,20})
			{
				B.Cur=CouleurVeille;
				B.Coul=CouleurVeille==13 ? Lin(.034f,.325f,.516f) : Lin(.531f,.038f,.009f);
				const FVector HampeA=Tete-Radial*1.74f,HampeB=Tete-Radial*.22f;
				const FVector QueueA=HampeA-FVector(0,0,2.17),QueueB=HampeB-FVector(0,0,1.62);
				B.Quad(HampeA,HampeB,QueueB,QueueA);
				B.Quad(QueueA,QueueB,HampeB,HampeA);
			}
			B.Cur = 2;
			B.Tronc(8,Tete+FVector(0,0,0.18f),0.12f,Tete.Z+0.49f,0.045f);
		}
		// Portes de veille sur les sections droites, au-delà des blocs de la brèche.
		for (float D : {21.f, 78.f, 135.f, 192.f})
		{
			const FVector Centre = PointPave(D,0.f,0.f);
			const FVector Radial = FVector(Centre.X,Centre.Y,0).GetSafeNormal();
			const FVector Tangente(Radial.Y,-Radial.X,0);
			auto Pos = [&](float E, float Av, float Z)
			{
				return Centre+Radial*E+Tangente*Av+FVector(0,0,Z);
			};
			const float Angle = Radial.Rotation().Yaw;
			auto Cadre = [&](float E, float Z, float DX, float DY, float DZ)
			{
				B.Box(Pos(E,0,Z),FVector(DX,DY,DZ),Angle);
			};
			for (float Cote : {-1.f,1.f})
			{
				const float X = 3.27f*Cote;
				// Les piédroits sont taillés dans la pierre des remparts. Une
				// âme en retrait laisse lire le mortier entre les tambours.
				B.Cur=6; B.Coul=Lin(.19f,.17f,.16f);
				Cadre(X,2.22f,.46f,.61f,2.77f);
				for(int32 J=0;J<10;++J)
				{
					const float Grain=Hache(D+J,Cote);
					const float Patine=.22f+.17f*Grain+.038f*FMath::Min(J,3);
					const float Relief=.024f*Grain;
					B.Coul=Lin(Patine*.94f,Patine*.965f,Patine*(.96f+.17f*Grain));
					Cadre(X,.23f+.48f*J,.482f+Relief,.634f+Relief,.234f);
				}
				B.Coul=Lin(.35f,.31f,.27f);
				Cadre(X,-.118f,.74f,.84f,.292f);
				for (float Z : {.29f,1.f,4.72f,5.1f})
				{
					B.Cur=6; B.Coul=Lin(.385f,.336f,.288f);
					Cadre(X,Z,.65f,.78f,.129f);
					B.Coul=Lin(.28f,.247f,.218f);
					Cadre(X,Z-.142f,.585f,.712f,.037f);
					B.Cur=7; B.Coul=FColor::White;
					Cadre(X,Z+.141f,.657f,.79f,.023f);
				}
				const FVector2D BasePilier(Pos(X,0,0)), Axe(Radial), Avance(Tangente);
				for (int32 Signe : {-1,1})
					Depot(BasePilier+Avance*(.84f*Signe)-Axe*1.07f,Axe,Avance*Signe,2.14f,1.16f,.41f);
				Depot(BasePilier+Axe*(.74f*Cote)-Avance*1.15f,Avance,Axe*Cote,2.3f,1.32f,.52f);
				B.Cur=3; B.Coul=FColor::White;
				B.Poutre(Pos(X,0,3.13f),Pos(X*.38f,0,5.53f),.47f,.49f);
				for (float T : {-1.f,1.f})
				{
					B.Cur=1; B.Coul=C_FER;
					const FVector Lanterne = Pos(X,T*1.13f,3.45f);
					B.Poutre(Pos(X,T*.48f,4.25f),Pos(X,T*1.34f,4.25f),.11f,.12f);
					B.Poutre(Pos(X,T*1.13f,4.25f),Lanterne,.038f,.038f);
					B.Tronc(6,Lanterne+FVector(0,0,.3),.34f,Lanterne.Z+.62f,.065f);
					B.Tronc(6,Lanterne-FVector(0,0,.35),.18f,Lanterne.Z-.25f,.27f);
					B.Cur=2;
					B.Tronc(6,Lanterne-FVector(0,0,.25),.19f,Lanterne.Z+.31f,.22f);
					B.Cur=1;
					for (int32 J=0; J<6; ++J)
					{
						const FVector Offset(Pol(.22f,J*60.f),0);
						B.Poutre(Lanterne+Offset-FVector(0,0,.27),Lanterne+Offset+FVector(0,0,.34),.036f,.036f);
					}
				}
				B.Cur=4;
				B.Poutre(Pos(0,0,7.8f),Pos(4.7f*Cote,0,5.36f),3.18f,.3f);
				B.Cur=1; B.Coul=C_BOIS;
				B.Poutre(Pos(0,-1.6f,7.74f),Pos(4.7f*Cote,-1.6f,5.3f),.22f,.21f);
				B.Coul=Lin(.79f,.45f,.09f);
				B.Poutre(Pos(0,-1.74f,7.74f),Pos(4.7f*Cote,-1.74f,5.3f),.065f,.062f);
			}
			B.Cur=3; B.Coul=FColor::White;
			Cadre(0,5.45f,4.36f,.67f,.24f);
			B.Cur=1; B.Coul=C_FER;
			Cadre(0,6.46f,.14f,.17f,1.19f);
			// Sur le pignon, un relief de la cloche fendue (l'original
			// dort sous la montagne) et quarante clous pour les jours d'attente.
			B.Cur=1;
			const FColor Bronze=Lin(.82f,.41f,.076f);
			const FColor VertDeGris=Lin(.029f,.124f,.119f);
			const FColor Nuit=Lin(.012f,.024f,.033f);
			auto Relief = [&](float E,float Z,float Prof)
			{
				return Pos(E,-1.85f-Prof,Z);
			};
			auto Motif = [&](float Xa,float Za,float Xb,float Zb,float Ep,float Prof)
			{
				B.Poutre(Relief(Xa,Za,Prof),Relief(Xb,Zb,Prof),Ep,Ep);
			};
			B.Coul=Nuit;
			B.Tri(Relief(3.62f,5.68f,0),Relief(-3.62f,5.68f,0),Relief(0,7.56f,0));
			B.Coul=VertDeGris;
			B.Tri(Relief(3.15f,5.76f,.014f),Relief(-3.15f,5.76f,.014f),Relief(0,7.39f,.014f));
			B.Coul=Bronze;
			for (float Signe : {-1.f,1.f})
			{
				Motif(0,7.56f,Signe*3.62f,5.68f,.078f,.046f);
				for (int32 I=0; I<4; ++I)
				{
					const float X=.94f+I*.34f;
					Motif(Signe*X,6.044f,Signe*(X+.21f),6.54f-I*.124f,.051f,.057f);
				}
			}
			// Demi-cloche de bronze repoussé. Le profil porte deux filets,
			// un bourrelet à la bouche et une vraie cassure en zigzag.
			B.Cur=12;
			struct FProfilCloche { float Rayon, NiveauLocal, Fissure, Ecart; };
			const FProfilCloche Profil[]={
				{.718f,5.951f,-.106f,.058f},{.736f,6.025f,-.065f,.056f},
				{.702f,6.083f,-.028f,.052f},{.635f,6.103f,-.016f,.051f},
				{.552f,6.198f, .054f,.046f},{.517f,6.303f, .129f,.046f},
				{.479f,6.394f,-.089f,.041f},{.436f,6.623f, .028f,.037f},
				{.457f,6.644f, .041f,.037f},{.448f,6.699f, .083f,.035f},
				{.401f,6.717f, .095f,.032f},{.357f,6.837f, .164f,.017f},
				{.212f,6.956f, .092f,0.f},{.091f,6.993f, .011f,0.f}
			};
			constexpr int32 Pans=10;
			for(int32 Signe : {-1,1})
			{
				auto Coque = [&](int32 Rang,int32 Pan,float Retrait)
				{
					const FProfilCloche& P=Profil[Rang];
					const float Joint=FMath::Acos((P.Fissure+Signe*P.Ecart)/P.Rayon);
					const float A=FMath::Lerp(Signe>0 ? 0.f : PI,Joint,float(Pan)/Pans);
					return Relief(P.Rayon*FMath::Cos(A),P.NiveauLocal,
						.078f+(.81f*P.Rayon-Retrait)*FMath::Sin(A));
				};
				auto FaceBronze = [&](FVector A,FVector E,FVector F,FVector G)
				{
					if(Signe>0) B.Quad(A,E,F,G);
					else B.Quad(A,G,F,E);
				};
				for(int32 Rang=0;Rang<int32(UE_ARRAY_COUNT(Profil))-1;++Rang)
				{
					const bool Filet=Rang==0 || Rang==2 || Rang==8;
					for(int32 J=0;J<Pans;++J)
					{
						const float Patine=Hache(J+Signe*15,Rang);
						const float Or=.46f+.18f*Patine+.021f*J;
						B.Coul=Filet ? Lin(.94f,.577f,.183f) :
							(J<2 && Patine<.64f ? Lin(.116f,.178f,.143f) : Lin(Or,Or*.443f,Or*.101f));
						FaceBronze(Coque(Rang,J,0),Coque(Rang,J+1,0),
							Coque(Rang+1,J+1,0),Coque(Rang+1,J,0));
						if(Rang==0)
						{
							B.Coul=Lin(.139f,.062f,.035f);
							FaceBronze(Coque(0,J,.13f),Coque(0,J+1,.13f),Coque(0,J+1,0),Coque(0,J,0));
						}
					}
					B.Coul=Nuit;
					FaceBronze(Coque(Rang,Pans,0),Coque(Rang,Pans,.058f),
						Coque(Rang+1,Pans,.058f),Coque(Rang+1,Pans,0));
				}
			}
			B.Coul=Bronze;
			B.Tronc(10,Relief(0,6.967f,.1f),.10f,Centre.Z+7.112f,.068f);
			B.Tronc(10,Relief(0,5.767f,.28f),.057f,Centre.Z+5.876f,.134f);
			B.Tronc(10,Relief(0,5.876f,.28f),.134f,Centre.Z+5.979f,.056f);
			B.Cur=1; B.Coul=C_BOIS2;
			for (float Signe : {-1.f,1.f})
				B.Poutre(Pos(Signe*3.27f,-1.85f,5.49f),Pos(Signe*3.27f,.67f,5.49f),.36f,.37f);
			B.Poutre(Relief(-4.28f,5.49f,0),Relief(4.28f,5.49f,0),.42f,.39f);
			B.Coul=Bronze;
			for (int32 J=0;J<40;++J)
			{
				const float X=(J-19.5f)*.2f;
				B.Box(Relief(X,5.49f,.22f),FVector(.037f,.027f,.052f),Angle);
			}
		}
		B.bCol = true;
		B.Coul = FColor::White;
	}

	// Le bras nord du transept. On l'aperçoit au-dessus du talus, au
	// débouché du porche. La cloche a disparu sous la montagne : il reste
	// le joug rompu et deux chaînes de longueurs inégales dans la travée.
	{
		const FVector Origine(49.f,109.f,Hp);
		const FVector LargeurNef(-.34202,.93969,0);
		const FVector FondNef(.93969,.34202,0);
		auto Nef = [&](float U,float Prof,float Z)
		{
			return Origine+U*LargeurNef+Prof*FondNef+FVector(0,0,Z);
		};
		FRandomStream Hiver(4041);
		const FColor Calcaire=Lin(.47f,.398f,.31f);
		const FColor OmbreNef=Lin(.199f,.21f,.241f);
		const FColor Laiton=Lin(.68f,.34f,.076f);
		auto Assise = [&](float U,float Prof,float Z,float L,float E,float Ht)
		{
			B.BoxV(Nef(U,Prof,Z),FondNef*(E*.5f),LargeurNef*(L*.5f),FVector(0,0,Ht*.5f));
		};
		auto Pilier = [&](float U,float Prof,float Fin,float Rayon,bool Pointe)
		{
			const FVector Centre=Nef(U,Prof,0);
			const float Bas=FMath::Min(Hauteur(Centre.X,Centre.Y)-Hp-2.4f,-1.f);
			// Seul le noyau porte la collision ; les moulures sont décoratives.
			B.bVis=false; B.bCol=true;
			Assise(U,Prof,(Fin+Bas)*.5f,Rayon*1.8f,Rayon*1.9f,Fin-Bas);
			B.bVis=true; B.bCol=false; B.Cur=6;
			int32 Rang=0;
			for(float Z=Bas;Z<Fin-.01f;)
			{
				const float Ht=FMath::Min(Fin-Z,Hiver.FRandRange(.48f,.91f));
				const float Ton=Hiver.FRandRange(.22f,.46f);
				B.Coul=Lin(Ton,Ton*.935f,Ton*.81f);
				Assise(U,Prof,Z+Ht*.5f,Rayon*Hiver.FRandRange(1.95f,2.06f),Rayon*2.08f,Ht+.014f);
				if (Rang++%4==0)
				{
					B.Coul=OmbreNef;
					Assise(U,Prof,Z,Rayon*2.35f,Rayon*2.43f,.16f);
				}
				Z+=Ht;
			}
			B.Coul=Calcaire;
			for (int32 Signe : {-1,1})
			{
				const float Decal=U+Signe*Rayon*.63f;
				B.Tronc(9,Nef(Decal,Prof-Rayon,Bas),.235f*Rayon,Hp+Fin-.24f,.198f*Rayon);
				B.Tronc(9,Nef(Decal,Prof-Rayon,Fin-.62f),.23f*Rayon,Hp+Fin-.27f,.385f*Rayon);
			}
			Assise(U,Prof,Fin-.16f,2.55f*Rayon,2.65f*Rayon,.32f);
			B.Cur=7; B.Coul=FColor::White;
			Assise(U,Prof,Fin+.022f,2.58f*Rayon,2.68f*Rayon,.095f);
			B.Cur=6; B.Coul=OmbreNef;
			if(Pointe)
			{
				B.Tronc(8,Nef(U,Prof,Fin),Rayon*.84f,Hp+Fin+3.6f*Rayon,.046f);
				B.Cur=1; B.Coul=Laiton;
				B.Tronc(8,Nef(U,Prof,Fin+3.17f*Rayon),.15f,Hp+Fin+4.12f*Rayon,.025f);
			}
			else for(int32 I=-1;I<=1;++I)
			{
				const float Ht=Hiver.FRandRange(.21f,1.27f);
				Assise(U+Rayon*.58f*I,Prof,Fin+Ht*.5f,Rayon*.57f,Rayon*1.46f,Ht);
			}
		};
		// Deux arcs de cercle, joints au sommet et interrompus par la chute
		// du clocher. Les deux cordons intérieurs reprennent l'arc brisé.
		auto Ogive = [&](float U,float Prof,float Bas,float Rayon,float Ep,int32 GardeG,int32 GardeD)
		{
			for(int32 Signe : {-1,1})
			{
				const int32 Nb=Signe==-1 ? GardeG : GardeD;
				auto Cle = [&](int32 I,float R,float Av)
				{
					const float A=(PI/3.f)*I/17.f;
					return Nef(U+Signe*(R*FMath::Cos(A)-Rayon),Prof+Av,Bas+R*FMath::Sin(A));
				};
				for(int32 J=0;J<Nb;++J)
				{
					const float R=2.f*Rayon;
					B.Cur=6; B.Coul=(J%4==0 ? Calcaire : Lin(.33f,.308f,.28f));
					B.Poutre(Cle(J,R,0),Cle(J+1,R,0),Ep*1.58f,Ep);
					B.Coul=Calcaire;
					B.Poutre(Cle(J,R-Ep*.44f,-Ep*.78f),Cle(J+1,R-Ep*.44f,-Ep*.78f),Ep*.185f,Ep*.25f);
					B.Cur=7; B.Coul=FColor::White;
					B.Poutre(Cle(J,R+.52f*Ep,0),Cle(J+1,R+.52f*Ep,0),Ep*1.63f,.079f);
				}
			}
		};
		Pilier(-5.2f,0,12.19f,.96f,true);
		Pilier(5.2f,0,11.45f,1.11f,false);
		Pilier(11.9f,0,7.7f,.91f,false);
		Pilier(-11.9f,0,9.23f,.85f,false);
		Ogive(0,0,6.12f,5.2f,1.04f,17,17);
		Ogive(-8.55f,0,4.64f,3.35f,.76f,9,13);
		Ogive(8.55f,0,4.64f,3.35f,.76f,12,7);
		for(int32 Signe : {-1,1})
		{
			Pilier(Signe*5.2f,8.36f,Signe>0 ? 6.15f : 14.21f,.94f,Signe<0);
			B.Cur=6; B.Coul=Calcaire;
			B.Poutre(Nef(Signe*5.2f,0,6.1f),Nef(Signe*5.2f,8.36f,5.93f),.81f,.67f);
			B.Poutre(Nef(Signe*5.2f,0,8.28f),Nef(Signe*11.9f,0,4.9f),.62f,.77f);
		}
		// Rosace à dix pétales. Verre ambré et cobalt encore sertis côté
		// montagne, quelques plombs arrachés côté brèche.
		constexpr float CentreRose=9.76f;
		auto Rose = [&](float IndexRose,float R,float Av=0.f)
		{
			const float A=PI*IndexRose/30.f;
			return Nef(R*FMath::Cos(A),Av,CentreRose+R*FMath::Sin(A));
		};
		for(int32 I=0;I<60;++I)
		{
			B.Cur=6; B.Coul=Calcaire;
			B.Poutre(Rose(I,3.22f),Rose(I+1,3.22f),.48f,.29f);
			B.Cur=1; B.Coul=Laiton;
			B.Poutre(Rose(I,2.99f,-.13f),Rose(I+1,2.99f,-.13f),.098f,.082f);
			B.Poutre(Rose(I,.57f),Rose(I+1,.57f),.152f,.143f);
		}
		for(int32 I=0;I<10;++I)
		{
			if(I==4 || I==5) continue;
			const float A=I*6.f;
			const FVector Pied=Rose(A,.56f), Bout=Rose(A,3.06f);
			for(int32 Signe : {-1,1})
			{
				const FVector Milieu=Rose(A+Signe*2.26f,2.02f);
				const FVector Coude=Rose(A+Signe*1.68f,2.69f);
				B.Cur=6; B.Coul=Calcaire;
				B.Poutre(Pied,Milieu,.167f,.14f);
				B.Poutre(Milieu,Coude,.153f,.136f);
				B.Poutre(Coude,Bout,.169f,.151f);
				if (Signe<0 && (I==2 || I==7)) continue;
				B.Cur=1;
				B.Coul=I%3==0 ? Lin(.96f,.37f,.028f) : Lin(.015f,.19f,.31f);
				B.Tri(Pied,Milieu,Rose(A,1.85f));
				B.Tri(Milieu,Coude,Rose(A,1.85f));
				if (I%2==0) B.Tri(Coude,Bout,Rose(A,1.85f));
			}
		}
		for (int32 Signe : {-1,1})
		{
			B.Cur=6; B.Coul=Calcaire;
			B.Poutre(Nef(Signe*4.91f,0,6.04f),Rose(Signe>0 ? -6.f : 36.f,3.21f),.38f,.39f);
			B.Cur=3; B.Coul=FColor::White;
			const float FinJoug=Signe>0?.92f:.35f;
			B.Poutre(Nef(Signe*5.28f,0,6.18f),Nef(Signe*FinJoug,0,5.81f),.57f,.49f);
			B.Cur=1; B.Coul=C_FER;
			for(int32 J=0;J<(Signe>0 ? 12 : 7);++J)
			{
				const float Z=5.76f-J*.196f;
				Assise(Signe*(FinJoug+.36f),0,Z,J%2==0?.073f:.14f,.11f,.215f);
			}
			B.Coul=Laiton;
			Assise(Signe*(FinJoug+.36f),0,5.86f,.19f,.645f,.55f);
			B.Cur=6; B.Coul=OmbreNef;
			for(int32 I=0;I<36;++I)
			{
				const float U=Signe*Hiver.FRandRange(2.1f,10.3f);
				const float Prof=Hiver.FRandRange(-3.6f,3.2f);
				const FVector Site=Nef(U,Prof,0);
				const float Ha=Hauteur(Site.X,Site.Y);
				const float R=Hiver.FRandRange(.3f,1.22f);
				Sculpter(TEXT("boulder_01"),FVector(Site.X,Site.Y,Ha+R*.14f),LargeurNef,FVector(1.43f,1.05f,.86f)*R,Hiver.FRandRange(-47.f,41.f));
			}
		}
		B.bVis=true;
		B.bCol=true;
		B.Cur=0;
		B.Coul=FColor::White;
	}

	// composant principal : pierre, bois, braises ; collision a part (invisible), comme a Givrecloche
	auto NouveauComp = [this](bool bCollision) { UProceduralMeshComponent* G = NewObject<UProceduralMeshComponent>(this); G->SetupAttachment(RootComponent); G->bUseAsyncCooking = false;
		if (bCollision) { G->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName); G->SetVisibility(false); G->SetHiddenInGame(true); G->SetCastShadow(false); } else G->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		G->RegisterComponent(); G->SetWorldLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator); return G; };
	UProceduralMeshComponent* K = NouveauComp(false);
	// Les couches au ras du sol et les flammes reçoivent la lumière,
	// sans soumettre toute la promenade aux cartes d'ombres virtuelles.
	UProceduralMeshComponent* Finitions=NouveauComp(false);
	Finitions->SetCastShadow(false);
	auto Support = [&](int32 Section) { return Section==2 || Section>=7 ? Finitions : K; };
	for (int32 s=0;s<UE_ARRAY_COUNT(B.S);++s)
	{
		const FSecC& Lot=B.S[s];
		Support(s)->CreateMeshSection(s,Lot.P,Lot.T,Lot.N,TArray<FVector2D>(),Lot.C,TArray<FProcMeshTangent>(),false);
	}
	if (Pierre) K->SetMaterial(0, Pierre);
	if (Bois) K->SetMaterial(1, Bois);
	if (Braise) Finitions->SetMaterial(2, Braise);
	if(UMaterialInterface* Verre=Matiere(TEXT("M_MzTeinte")))
	{
		auto* Fanal=UMaterialInstanceDynamic::Create(Verre,this);
		Fanal->SetVectorParameterValue(TEXT("Couleur"),FLinearColor(.92f,.353f,.065f));
		Fanal->SetScalarParameterValue(TEXT("Emissif"),3.1f);
		Fanal->SetScalarParameterValue(TEXT("Rugosite"),.61f);
		Finitions->SetMaterial(10,Fanal);
	}
	else Finitions->SetMaterial(10,Braise ? Braise : Bois);
	// vraies textures (Poly Haven, CC0) : pierre de muraille, rondins, bardeaux, roche ; neige accumulee selon la pente et le niveau (MPC_MzNiveau)
	if (UMaterialInterface* Mu = Matiere(TEXT("MI_MzMuraille"))) K->SetMaterial(0, Mu);
	K->SetMaterial(3, Matiere(TEXT("MI_MzRondins")) ? Matiere(TEXT("MI_MzRondins")) : Bois);
	K->SetMaterial(4, Matiere(TEXT("MI_MzBardeaux")) ? Matiere(TEXT("MI_MzBardeaux")) : Bois);
	K->SetMaterial(5, Matiere(TEXT("MI_MzRoche")) ? Matiere(TEXT("MI_MzRoche")) : Pierre);
	// Une seule grainure par bloc. La maçonnerie photographique ne tapisse
	// plus les faces individuelles ; le mortier reste visible dans les joints.
	auto Surface = [&](int32 Section, const TCHAR* Texture, float Frequence,
		float Gain, float Accroche, float Rugosite)
	{
		UMaterialInterface* Parent = Matiere(TEXT("M_MzTex"));
		if (!Parent) { Support(Section)->SetMaterial(Section, Pierre); return; }
		auto* Instance = UMaterialInstanceDynamic::Create(Parent,this);
		auto Charger = [&](const TCHAR* NomParam, const TCHAR* Suffixe)
		{
			const FString NomTex=FString(Texture)+Suffixe;
			const FString Chemin=TEXT("/Game/MozaPilote/PolyHaven/")+NomTex+TEXT(".")+NomTex;
			if (auto* Carte=LoadObject<UTexture2D>(nullptr,*Chemin))
				Instance->SetTextureParameterValue(NomParam,Carte);
		};
		Charger(TEXT("Diffuse"),TEXT("_Diffuse"));
		Charger(TEXT("Normale"),TEXT("_nor_gl"));
		Instance->SetScalarParameterValue(TEXT("Echelle"),Frequence);
		Instance->SetScalarParameterValue(TEXT("Gain"),Gain);
		Instance->SetScalarParameterValue(TEXT("Accroche"),Accroche);
		Instance->SetScalarParameterValue(TEXT("Rugosite"),Rugosite);
		Instance->SetScalarParameterValue(TEXT("Teinte"),1.f);
		Instance->SetScalarParameterValue(TEXT("Sombre"),.92f);
		Support(Section)->SetMaterial(Section,Instance);
	};
	Surface(6,TEXT("rock_face_03"),.37f,1.41f,.79f,.89f);
	Surface(7,TEXT("snow_02"),.26f,1.06f,1.07f,.94f);
	Surface(8,TEXT("rock_face_03"),.44f,1.56f,.57f,.73f);
	// La congère possède déjà sa propre neige. Le masque global de givre
	// y contribue peu pour préserver le dégradé humide des bords.
	Surface(11,TEXT("snow_02"),.43f,1.34f,.49f,.91f);
	ParementsCIT=Finitions;
	VeilleCIT=FMath::Clamp(FMath::RoundToInt(Niveau),-7,7);
	for(int32 I=0;I<7;++I)
	{
		Finitions->SetMaterial(13+I,Bois);
		Finitions->SetMaterial(20+I,Bois);
		Finitions->SetMeshSectionVisible(13+I,VeilleCIT>I);
		Finitions->SetMeshSectionVisible(20+I,VeilleCIT< -I);
	}
	// Deux instances sœurs, sans modifier les autres sections en couleurs
	// de sommet. Le matériau de secours reste utilisable sans paramètres.
	for(int32 Section : {9,12})
	{
		UMaterialInterface* Mat=Bois;
		if(BoisDyn) Mat=UMaterialInstanceDynamic::Create(CouleurLocale,this);
		Finitions->SetMaterial(Section,Mat);
	}
	if(BoisDyn) PatineCIT(Finitions,Niveau);
	bTracesMia=Niveau>-6.f;
	Finitions->SetMeshSectionVisible(9,bTracesMia);
	int32 TriBat = 0; for (int32 s = 0; s < UE_ARRAY_COUNT(B.S); s++) TriBat += B.S[s].T.Num() / 3;

	// ======================= FORET : coniferes enneiges (trois etages de branches), sous-bois ; troncs en collision
	TArray64<uint8> Fo; int32 LF = 0; int32 nArbres = 0, TriArbres = 0;
	if (LirePngC(DossierZone / TEXT("foret.png"), Fo, LF) && LF == N)
	{
		// vrais sapins : fir_sapling_medium de Poly Haven (CC0, photogrammetrie), trois sujets de 6 a 9 m, en Nanite ; a defaut, les cones
		UInstancedStaticMeshComponent* Forets[6] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr }; FVector PiedSapin[3]; float HautSapins[3] = { 1.f, 1.f, 1.f }; bool bSapins = true;
		for (int32 k = 0; k < 3; k++)
		{
			const FString Nm = FString::Printf(TEXT("fir_sapling_medium_%c_LOD0"), TCHAR('a' + k));
			UStaticMesh* M = LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/MozaPilote/PolyHaven/Modeles/fir_sapling_medium/fir_sapling_medium_1k/StaticMeshes/%s.%s"), *Nm, *Nm));
			if (!M) { bSapins = false; break; }
			const FBoxSphereBounds Bo = M->GetBounds(); PiedSapin[k] = FVector(Bo.Origin.X, Bo.Origin.Y, Bo.Origin.Z - Bo.BoxExtent.Z); HautSapins[k] = Bo.BoxExtent.Z * 2.f / 100.f;
			UInstancedStaticMeshComponent* F = NewObject<UInstancedStaticMeshComponent>(this); F->SetupAttachment(RootComponent); F->SetStaticMesh(M);
			F->SetCollisionEnabled(ECollisionEnabled::NoCollision); F->SetCastShadow(true);
			F->bAffectDistanceFieldLighting = false; F->bAffectDynamicIndirectLighting = false; // hors de la scene Lumen : 13 000 sapins y coutaient ~6 ms
			F->RegisterComponent(); F->SetWorldLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator);
			Forets[k] = F;
			// jeunes sapins du sous-bois : meme modele, effaces au-dela de 110 m
			UInstancedStaticMeshComponent* J = NewObject<UInstancedStaticMeshComponent>(this); J->SetupAttachment(RootComponent); J->SetStaticMesh(M);
			J->SetCollisionEnabled(ECollisionEnabled::NoCollision); J->SetCastShadow(false); J->bAffectDistanceFieldLighting = false; J->bAffectDynamicIndirectLighting = false; J->SetCullDistances(0, 11000);
			J->RegisterComponent(); J->SetWorldLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator); Forets[3 + k] = J;
		}
		// pose un sapin dont le pied est en (x, y, z) metres, haut de Ht metres
		auto PoserSapin = [&](float x, float y, float z, float Ht, float Yaw, float Sel, bool bJeune = false)
		{
			// Garder dégagées les maisons sur patins et la voie qui mène à la porte.
			if (FVector2D::Distance(FVector2D(x,y),PlacePeuple)<31. ||
				(FMath::Abs(x-PlacePeuple.X)<20. && y<PlacePeuple.Y && y>PlacePeuple.Y-55.)) return;
			const int32 k = FMath::Clamp(int32(Sel * 3.f), 0, 2); const float Ec2 = Ht / HautSapins[k]; const FRotator R(0, Yaw, 0);
			// Devant le transept, ménager des fenêtres entre les cimes.
			// Les ramifications se détachent mieux sans les masques superposés.
			const float Proximite=FMath::SmoothStep(91.f,108.f,y)*(1.f-FMath::SmoothStep(125.f,150.f,y));
			const float Fenetre=Proximite*FMath::SmoothStep(4.f,17.f,x)*(1.f-FMath::SmoothStep(48.f,74.f,x));
			const float Eclaircie=Fenetre*(.31f+.66f*Hache(x*.147f,y*.173f));
			// Dégager le jour de l'ogive. Deux bouquets de part et d'autre
			// conservent une silhouette pleine au lieu de fines branches superposées.
			const float Trouee=Fenetre*(1.f-FMath::SmoothStep(3.f,13.f,FMath::Abs(x-32.f)));
			const float Largeur=Ec2*(1.f-Eclaircie*.14f);
			const FVector Eche(Largeur*(.9f+.2f*Hache(y,x)),Largeur*(.9f+.2f*Hache(x*3.f,y)),Ec2*(1.f-Eclaircie*.24f-Trouee*.38f));
			Forets[k + (bJeune ? 3 : 0)]->AddInstance(FTransform(R, FVector(x, y, z) * 100.f - R.RotateVector(PiedSapin[k] * Eche), Eche), true);
		};
		// Lisière en contrebas du rempart, hors de la voie et du parvis.
		if (bSapins)
		{
			FRandomStream Lisiere(827);
			for (int32 I = 0; I < 65; ++I)
			{
				const float Angle = Lisiere.FRandRange(-43.f,121.f);
				const FVector2D P = Pol(Lisiere.FRandRange(110.f,144.f), Angle);
				bool SurPiste = false;
				for (const auto& It : CheminsCIT) if (DistLigne(P,It)<6.f) SurPiste = true;
				if (SurPiste) continue;
				PoserSapin(P.X,P.Y,Hauteur(P.X,P.Y)-.32f,Lisiere.FRandRange(7.f,19.f),I*137.f,Lisiere.FRand());
			}
		}
		const int32 NC = 8; TArray<FBloc> Ch; Ch.SetNum(NC * NC);
		const float Ec = 6.2f; const float Ext = (N - 1) * Pas;
		for (float y = Z0; y < Z0 + Ext; y += Ec) for (float x = X0; x < X0 + Ext; x += Ec)
		{
			const float jx = x + (Hache(x, y) - 0.5f) * Ec * 0.8f, jy = y + (Hache(y + 3.1f, x) - 0.5f) * Ec * 0.8f;
			const int32 i = FMath::Clamp(FMath::RoundToInt((jx - X0) / Pas), 0, N - 1), j = FMath::Clamp(FMath::RoundToInt((jy - Z0) / Pas), 0, N - 1);
			const float m = Fo[j * N + i] / 255.f; if (m < 0.05f || Hache(jx * 0.37f, jy * 0.71f) > m * 0.85f) continue;
			if (!Contient(jx, jy)) continue;
			const int32 ci = FMath::Clamp(int32((jx - X0) / Ext * NC), 0, NC - 1), cj = FMath::Clamp(int32((jy - Z0) / Ext * NC), 0, NC - 1);
			FBloc& A = Ch[cj * NC + ci]; A.Cur = 1; A.bCol = false;
			{ bool bRoute = false; for (const TArray<FVector2D>& Cr : CheminsCIT) if (DistLigne(FVector2D(jx, jy), Cr) < 3.5f) { bRoute = true; break; } if (bRoute) continue; } // jamais d'arbre sur une route
			if (!LoupsCIT.IsZero() && FVector2D::Distance(FVector2D(jx, jy), LoupsCIT) < 26.f) continue; // la cote aux loups est une clairiere : on les voit guetter
			if (!MaraisCIT.IsZero() && FVector2D::Distance(FVector2D(jx, jy), MaraisCIT) < MaraisR + 3.f) continue; // pas d'arbre dans le marais
			const bool bGrand = CreuxCIT.Num() > 1 && DistLigne(FVector2D(jx, jy), CreuxCIT) < 22.f; // grands pins du chemin des bucherons
			const float Bosquet = FMath::PerlinNoise2D(FVector2D(jx, jy) * 0.024f);
			if (!bGrand && Bosquet < -0.23f) continue;
			const float h = Hauteur(jx, jy), Ht = (bGrand ? 21.f : 9.f + Bosquet * 13.f) + 10.f * Hache(jx * 1.3f, jy * 0.4f), r = 0.18f + 0.025f * Ht, Rot = 360.f * Hache(jx, jy * 2.f);
			if (bSapins)
			{
				PoserSapin(jx, jy, h - 0.25f, Ht, Rot, Hache(jx * 1.3f, jy * 0.7f));
				{
					const float q = Hache(jy * 2.3f, jx * 0.4f); const FVector2D Q = FVector2D(jx, jy) + Pol(2.4f, Rot + 140.f); const float hq = Hauteur(Q.X, Q.Y);
					if (q < 0.06f) Poser(TEXT("tree_stump_01"), FVector(Q.X, Q.Y, hq - 0.15f), Rot * 3.f, 1.4f + q * 6.f);
					else if (q < 0.10f) Poser(TEXT("dead_tree_trunk"), FVector(Q.X, Q.Y, hq - 0.2f), Rot * 5.f, 1.2f);
					else if (q < 0.15f) Poser(TEXT("boulder_01"), FVector(Q.X, Q.Y, hq - 0.4f), Rot * 7.f, 0.9f + q * 5.f);
				}
				if (Hache(jx * 0.9f, jy * 1.9f) < 0.35f) { const FVector2D Q = FVector2D(jx, jy) + Pol(3.2f, Rot); PoserSapin(Q.X, Q.Y, Hauteur(Q.X, Q.Y) - 0.1f, 2.f + 3.f * Hache(Q.X, Q.Y), Rot * 2.f, Hache(Q.Y, Q.X), true); } // jeune sapin du sous-bois
			}
			else
			{
			A.Coul = Lin(.13f, .08f, .05f); A.Tronc(5, FVector(jx, jy, h - 0.4f), r, h + Ht * 0.45f, r * 0.6f, Rot);
			const float vg = Hache(jx * 2.1f, jy * 1.7f);
			for (int32 e = 0; e < 3; e++)
			{
				const float z0 = h + Ht * (0.18f + 0.26f * e), z1 = h + Ht * (0.55f + 0.22f * e), Rb = Ht * (0.24f - 0.055f * e) * (0.85f + 0.3f * vg);
				A.Coul = Lin(.035f + .02f * vg, .07f + .03f * vg, .045f); const FColor Neige = Lin(.38f + .1f * e, .41f + .1f * e, .46f + .1f * e);
				A.Tronc(7, FVector(jx, jy, z0), Rb, z1, 0.f, Rot + e * 25.f, &Neige);
			}
			if (Hache(jx * 0.9f, jy * 1.9f) < 0.35f) { A.Coul = Lin(.05f, .08f, .05f); const FColor Ne = Lin(.32f, .35f, .38f); const FVector2D Q = FVector2D(jx, jy) + Pol(2.6f, Rot); A.Tronc(5, FVector(Q.X, Q.Y, Hauteur(Q.X, Q.Y) - 0.1f), 0.9f, Hauteur(Q.X, Q.Y) + 1.1f, 0.f, Rot, &Ne); } // buisson
			}
			// collision du tronc (dans le composant principal de collision)
			B.bVis = false; B.bCol = true; B.Tronc(6, FVector(jx, jy, h - 0.5f), FMath::Max(r, 0.3f), h + 3.f, FMath::Max(r, 0.3f)); B.bVis = true;
			nArbres++;
		}
		for (FBloc& A : Ch)
		{
			if (A.S[1].T.Num() == 0) continue;
			UProceduralMeshComponent* G = NouveauComp(false); G->CreateMeshSection(0, A.S[1].P, A.S[1].T, A.S[1].N, TArray<FVector2D>(), A.S[1].C, TArray<FProcMeshTangent>(), false);
			if (Bois) G->SetMaterial(0, Bois); G->SetCastShadow(true); G->LDMaxDrawDistance = 160000.f; G->SetCachedMaxDrawDistance(160000.f);
			TriArbres += A.S[1].T.Num() / 3;
		}
	}
	UProceduralMeshComponent* KC = NouveauComp(true);
	KC->CreateMeshSection(0, B.SC.P, B.SC.T, B.SC.N, TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), true); MzCollisionFraiche(KC);
	// aurores (Memoire, +7) : rideaux de lumiere au-dessus de la ville ; le materiau les eteint sous +2
	if (UMaterialInterface* Au = Matiere(TEXT("M_MzAurore")))
	{
		AuroreDyn = UMaterialInstanceDynamic::Create(Au, this);
		TArray<FVector> P, Nm; TArray<int32> T; TArray<FVector2D> UV; TArray<FColor> Co; FRandomStream Ra(7713);
		for (int32 r = 0; r < 5; r++)
		{
			const float a0 = PorteCIT + 150.f + r * 47.f + Ra.FRandRange(-12.f, 12.f), Rr = Ra.FRandRange(450.f, 850.f), z0 = Hp + Ra.FRandRange(200.f, 300.f), Ht = Ra.FRandRange(150.f, 260.f), Larg = Ra.FRandRange(900.f, 1500.f);
			const FVector2D O = Pol(Rr, a0), Dir = Pol(1.f, a0 + 90.f + Ra.FRandRange(-25.f, 25.f)), Nn = Pol(1.f, a0);
			const int32 nS = 72, b = P.Num();
			for (int32 i = 0; i <= nS; i++)
			{
				const float f = float(i) / nS, w = 70.f * FMath::Sin(f * 9.f + r) + 25.f * FMath::Sin(f * 23.f + r * 2.f), env = FMath::Sin(f * PI);
				const FVector2D Q = O + Dir * ((f - 0.5f) * Larg) + Nn * w;
				P.Add(FVector(Q.X, Q.Y, z0) * 100.f); P.Add(FVector(Q.X, Q.Y, z0 + Ht * (0.55f + 0.45f * env)) * 100.f);
				Nm.Add(FVector(Nn.X, Nn.Y, 0)); Nm.Add(FVector(Nn.X, Nn.Y, 0));
				UV.Add(FVector2D(f * 8.f + r, 0)); UV.Add(FVector2D(f * 8.f + r, 1));
				const FColor Ca(255, 255, 255, uint8(255 * env)); Co.Add(Ca); Co.Add(Ca);
				if (i < nS) { const int32 k = b + i * 2; T.Append({ k, k + 1, k + 2, k + 1, k + 3, k + 2 }); }
			}
		}
		AuroreComp = NouveauComp(false); AuroreComp->CreateMeshSection(0, P, T, Nm, UV, Co, TArray<FProcMeshTangent>(), false);
		AuroreComp->SetMaterial(0, AuroreDyn); AuroreComp->SetCastShadow(false);
	}
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : Saint-David, plateau a %.1f m, enceinte de %.0f m, %d triangles batis, %d arbres (%d triangles), %d de collision"), Hp, Re, TriBat, nArbres, TriArbres, B.SC.T.Num() / 3);
}

bool AMzZone::LieuCIT(const FString& NomL, FVector& PosM, float& Cap, float& Tangage) const
{
	if (ToursCIT.Num() < 10) return false;
	const float Hp = SolCIT, Re = RayonCIT;
	auto CapVers = [](const FVector2D& D) { return FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X)); };
	auto Pose = [&](const FVector2D& P, float dz, const FVector2D& Cible, float Tg) { PosM = FVector(P.X, P.Y, Hauteur(P.X, P.Y) + dz); Cap = CapVers(Cible - P); Tangage = Tg; };
	auto Vise = [&](const FVector2D& P, float dz, const FVector2D& Q, float zQ) { PosM = FVector(P.X, P.Y, Hauteur(P.X, P.Y) + dz); Cap = CapVers(Q - P); Tangage = FMath::RadiansToDegrees(FMath::Atan2(zQ - PosM.Z, FVector2D::Distance(P, Q))); };
	if (NomL == TEXT("porte"))
	{
		const FVector2D VersVillage=Pol(1.f,PorteCIT), Lateral(-VersVillage.Y,VersVillage.X);
		const FVector2D Seuil=VersVillage*(Re*FMath::Cos(PI/10.f));
		const float Recul=42.f;
		const FVector2D P=Seuil+VersVillage*Recul+Lateral*DeversPorte(Recul);
		Vise(P,4.15f,Seuil+VersVillage*5.55f,Hp+4.82f);
		return true;
	}
	if (NomL == TEXT("foret") && CheminsCIT.Num() > 1) { const TArray<FVector2D>& Cc = CheminsCIT[1]; const FVector2D P = Cc[2], Q = Cc[3]; Vise(P, 1.7f, Q, Hauteur(Q.X, Q.Y) + 7.f); return true; }
	if (NomL == TEXT("ronde"))
	{
		const FVector2D A = ToursCIT[3].P, Bv = ToursCIT[4].P, D = (Bv - A).GetSafeNormal(); const FVector2D P = A + D * 7.f;
		PosM = FVector(P.X, P.Y, Hp + H_MUR + 1.7f); Cap = CapVers(D) + 4.f; Tangage = -4.f; return true;
	}
	if (NomL == TEXT("tour"))
	{
		const FTourCIT& T = ToursCIT[5]; const FVector2D P = T.P - Pol(2.5f, T.Az);
		PosM = FVector(P.X, P.Y, Hp + H_TOUR + 1.7f); Cap = T.Az + 180.f + 30.f; Tangage = -16.f; return true;
	}
	if (NomL == TEXT("cour")) { const FVector2D P = Pol(Re - 20.f, PorteCIT + 180.f + 20.f); Pose(P, 1.7f, ToursCIT[5].P, 10.f); return true; }
	if (NomL == TEXT("village")) { const FVector2D P = VillageCIT + Pol(34.f, FMath::RadiansToDegrees(FMath::Atan2(-VillageCIT.Y, -VillageCIT.X)) + 20.f); Pose(P, 1.7f, VillageCIT, 2.f); return true; }
	if (NomL == TEXT("colline") && SommetsCIT.Num() > 2) { const FVector2D S = SommetsCIT[2]; Pose(S + (S.GetSafeNormal() * 4.f), 1.7f, FVector2D::ZeroVector, -6.f); return true; }
	if (NomL == TEXT("ravin") && CheminsCIT.Num() > 4) { const TArray<FVector2D>& Cc = CheminsCIT[4]; Pose(Cc[5], 1.7f, Cc[8], 2.f); return true; }
	if (NomL == TEXT("pont") && !PontCIT[0].IsZero()) { const FVector2D M = (FVector2D(PontCIT[0]) + FVector2D(PontCIT[1])) * 0.5f, U = (FVector2D(PontCIT[1]) - FVector2D(PontCIT[0])).GetSafeNormal(), Tv(-U.Y, U.X); const FVector2D P = M + Tv * 34.f + U * 6.f; Vise(P, 2.f, TrollCIT, Hauteur(TrollCIT.X, TrollCIT.Y) + 6.f); return true; }
	if (NomL == TEXT("creux") && CreuxCIT.Num() > 1) { const FVector2D D = (CreuxCIT[1] - CreuxCIT[0]).GetSafeNormal(); const FVector2D P = CreuxCIT[0] + D * 10.f; Vise(P, 1.7f, CreuxCIT[1], Hauteur(CreuxCIT[1].X, CreuxCIT[1].Y) + 3.f); return true; }
	if (NomL == TEXT("marais") && CreuxCIT.Num() > 1) { const FVector2D P = MaraisCIT + (CreuxCIT.Last() - MaraisCIT).GetSafeNormal() * (MaraisR + 9.f); Vise(P, 3.f, MaraisCIT, Hauteur(MaraisCIT.X, MaraisCIT.Y)); return true; }
	if (NomL == TEXT("loups") && CheminsCIT.IsValidIndex(2)) { const FVector2D P = CheminsCIT[2][1] + (LoupsCIT - CheminsCIT[2][1]).GetSafeNormal() * 25.f; Vise(P, 1.7f, LoupsCIT, Hauteur(LoupsCIT.X, LoupsCIT.Y) + 2.f); return true; }
	if (NomL == TEXT("haut")) { const FVector2D P = Pol(Re + 230.f, PorteCIT - 25.f); PosM = FVector(P.X, P.Y, Hp + 95.f); Cap = CapVers(-P); Tangage = -18.f; return true; }
	return false;
}

TArray<FVector> AMzZone::TrajetCIT(const FString& NomL) const
{
	TArray<FVector> R; if (ToursCIT.Num() < 10) return R;
	const float Hp = SolCIT, Re = RayonCIT; auto SolP = [&](const FVector2D& P) { return FVector(P.X, P.Y, Hauteur(P.X, P.Y)); };
	const FVector2D Rp = Pol(1.f, PorteCIT);
	if (NomL == TEXT("citadelle"))
	{
		// village -> porte -> cour -> escalier du pan 1 -> tour du chemin de ronde (toutes les tours, les deux passerelles) -> escalier de la tour 2 -> sortie
		R.Add(SolP(VillageCIT)); if (CheminsCIT.Num()) for (const FVector2D& P : CheminsCIT[0]) R.Add(SolP(P));
		R.Add(SolP(Rp * (Re + 2.f))); R.Add(SolP(Rp * (Re - 4.f))); R.Add(SolP(Rp * (Re - 12.f)));
		// pan 1 : de V1 vers V2 ; escalier contre la face interieure
		const FVector2D V1 = ToursCIT[1].P, V2 = ToursCIT[2].P, D = (V2 - V1).GetSafeNormal(); const FVector2D Int = -FVector2D(D.Y, -D.X).GetSafeNormal() * (FVector2D::DotProduct(FVector2D(D.Y, -D.X), (V1 + V2) * 0.5f) > 0 ? 1.f : -1.f);
		const FVector2D A0 = V1 + D * TOUR;
		{ const FVector2D W = A0 - D * 2.f + Int * 12.f; R.Add(SolP((Rp * (Re - 12.f) + W) * 0.5f * 0.75f)); R.Add(SolP(W)); } // on contourne l'escalier par la cour pour aborder son pied de face
		R.Add(SolP(A0 + D * 2.f + Int * 3.3f)); R.Add(FVector(A0 + D * 16.f + Int * 3.3f, Hp + H_MUR)); R.Add(FVector(A0 + D * 17.3f - Int * 0.6f, Hp + H_MUR)); R.Add(FVector(A0 + D * 22.f - Int * 0.3f, Hp + H_MUR)); // on regagne le milieu du chemin de ronde
		for (int32 k = 0; k <= 10; k++) { const int32 t = (2 + k) % 10; R.Add(FVector(ToursCIT[t].P, Hp + H_MUR)); const FVector2D M = (ToursCIT[t].P + ToursCIT[(t + 1) % 10].P) * 0.5f; if (k < 10) R.Add(FVector(M, Hp + H_MUR)); }
		// redescendre par l'escalier du pan 1, puis monter a la tour 2 par son escalier
		R.Add(FVector(A0 + D * 17.3f, Hp + H_MUR)); R.Add(FVector(A0 + D * 16.f + Int * 3.3f, Hp + H_MUR)); R.Add(SolP(A0 + D * 1.f + Int * 3.3f)); R.Add(SolP(A0 + D * 1.f + Int * 9.f));
		const FTourCIT& T = ToursCIT[2]; const FVector2D Rt = Pol(1.f, T.Az); const float Long = FMath::CeilToInt(H_TOUR / 0.34f) * 0.5f;
		R.Add(SolP(T.P - Rt * (TOUR + Long + 3.f))); R.Add(FVector(T.P - Rt * (TOUR + 0.5f), Hp + H_TOUR)); R.Add(FVector(T.P, Hp + H_TOUR));
		R.Add(FVector(T.P - Rt * (TOUR + 0.5f), Hp + H_TOUR)); R.Add(SolP(T.P - Rt * (TOUR + Long + 3.f)));
		R.Add(SolP(Rp * (Re - 12.f))); R.Add(SolP(Rp * (Re + 6.f)));
	}
	else if (NomL == TEXT("livre"))
	{
		// la cote aux loups, le chemin creux jusqu'au bord du marais, puis le pont du troll (on traverse et on revient)
		if (CheminsCIT.IsValidIndex(2)) { const TArray<FVector2D>& L = CheminsCIT[2]; for (int32 k = 0; k < 3; k++) R.Add(SolP(L[k])); for (int32 k = 2; k >= 0; k--) R.Add(SolP(L[k])); }
		if (CreuxCIT.Num() > 1) { for (const FVector2D& P : CreuxCIT) R.Add(SolP(P)); R.Add(SolP(CreuxCIT[1] + (MaraisCIT - CreuxCIT[1]).GetSafeNormal() * 14.f)); R.Add(SolP(CreuxCIT[1])); }
	}
	else if (NomL == TEXT("pont"))
	{
		// le pont du troll : on l'aborde, on traverse, on revient
		if (!PontCIT[0].IsZero()) { const FVector2D U = (FVector2D(PontCIT[1]) - FVector2D(PontCIT[0])).GetSafeNormal(); R.Add(SolP(FVector2D(PontCIT[0]) - U * 14.f)); R.Add(PontCIT[0]); R.Add(PontCIT[1]); R.Add(SolP(FVector2D(PontCIT[1]) + U * 12.f)); R.Add(PontCIT[1]); R.Add(PontCIT[0]); R.Add(SolP(FVector2D(PontCIT[0]) - U * 14.f)); }
	}
	else if (NomL == TEXT("collines"))
	{
		// village -> sommet de la grande colline (a travers la foret) -> village -> colline du nord-est -> ravin gele -> colline de l'ouest
		for (int32 c : { 1, 2, 3, 4, 5 }) if (CheminsCIT.IsValidIndex(c)) { const TArray<FVector2D>& L = CheminsCIT[c]; for (const FVector2D& P : L) R.Add(SolP(P)); }
	}
	for (FVector& Q : R) if (FVector2D::Distance(FVector2D(Q), VillageCIT) < 3.f) { Q.X += 4.f; Q.Z = Hauteur(Q.X, Q.Y); } // le puits est au centre de la place : on passe a cote
	return R;
}

void AMzZone::AnimerFeuFollet(float Dt)
{
	if(ParementsCIT && BoisDyn) PatineCIT(ParementsCIT,Niveau);
	const int32 EtapeVeille=FMath::Clamp(FMath::RoundToInt(Niveau),-7,7);
	if(ParementsCIT && EtapeVeille!=VeilleCIT)
	{
		VeilleCIT=EtapeVeille;
		for(int32 I=0;I<7;++I)
		{
			ParementsCIT->SetMeshSectionVisible(13+I,VeilleCIT>I);
			ParementsCIT->SetMeshSectionVisible(20+I,VeilleCIT< -I);
		}
	}
	// L'Oubli efface les traces de Mia. Aucun maillage à régénérer.
	if (ParementsCIT && bTracesMia!=(Niveau>-6.f))
	{
		bTracesMia=Niveau>-6.f;
		ParementsCIT->SetMeshSectionVisible(9,bTracesMia);
	}
	if (!FeuFollet || CreuxCIT.Num() < 2) return;
	TempsFeu += Dt;
	float Lt = 0; for (int32 k = 0; k + 1 < CreuxCIT.Num(); k++) Lt += FVector2D::Distance(CreuxCIT[k], CreuxCIT[k + 1]);
	float s = FMath::Fmod(TempsFeu * 0.9f, 2.f * Lt); if (s > Lt) s = 2.f * Lt - s; // va et vient lent
	FVector2D P = CreuxCIT[0], D(1, 0);
	for (int32 k = 0; k + 1 < CreuxCIT.Num(); k++) { const float l = FVector2D::Distance(CreuxCIT[k], CreuxCIT[k + 1]); if (s <= l) { D = (CreuxCIT[k + 1] - CreuxCIT[k]) / l; P = CreuxCIT[k] + D * s; break; } s -= l; }
	P += FVector2D(-D.Y, D.X) * (2.5f * FMath::Sin(TempsFeu * 0.37f));
	FeuFollet->SetWorldLocation(FVector(P.X, P.Y, Hauteur(P.X, P.Y) + 1.4f + 0.5f * FMath::Sin(TempsFeu * 0.8f)) * 100.f);
	FeuFollet->SetIntensity(45.f + 20.f * FMath::Sin(TempsFeu * 2.3f) * FMath::Sin(TempsFeu * 0.7f));
}
