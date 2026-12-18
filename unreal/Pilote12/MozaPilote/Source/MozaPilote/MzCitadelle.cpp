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

	// constructeur : 3 sections visibles (0 pierre, 1 bois/arbres en couleurs de sommet, 2 braises), une de collision
	struct FBloc
	{
		FSecC S[6]; /* 0 pierre (muraille), 1 bois peint par sommet, 2 braise, 3 rondins, 4 bardeaux, 5 roche */ FSecC SC; int32 Cur = 0; FColor Coul = FColor::White; bool bCol = true, bVis = true;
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
	// parement : pierres de tailles inegales en assises irregulieres, en legere saillie sur une face (pas de collision)
	auto Parement = [&](const FVector2D& O, const FVector2D& D, const FVector2D& Nf, float L, float z0, float z1, float Ep, int32 Graine)
	{
		FRandomStream Rp(Graine); const bool bc = B.bCol; const int32 cc = B.Cur; const FColor co = B.Coul; B.bCol = false; B.Cur = 0;
		const float Az = FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X));
		for (float z = z0; z < z1 - 0.15f; )
		{
			const float h = FMath::Min(Rp.FRandRange(0.45f, 0.95f), z1 - z); float u = -Rp.FRandRange(0.f, 0.6f);
			while (u < L)
			{
				const float l = Rp.FRandRange(0.6f, 1.7f), a = FMath::Max(u, 0.f), b = FMath::Min(u + l, L);
				if (b - a > 0.15f) { const float t = Rp.FRandRange(0.03f, 0.14f), g = Rp.FRandRange(0.86f, 1.08f); B.Coul = FColor(uint8(FMath::Min(255.f, 255 * g)), uint8(FMath::Min(255.f, 252 * g)), uint8(FMath::Min(255.f, 246 * g)));
					B.BoxZ(O + D * ((a + b) * 0.5f) + Nf * (Ep + t * 0.5f - 0.04f), z + 0.03f, z + h - 0.03f, (b - a) * 0.5f - 0.04f, t * 0.5f + 0.04f, Az); }
				u += l;
			}
			z += h;
		}
		B.bCol = bc; B.Cur = cc; B.Coul = co;
	};

	// ======================= ENCEINTE : dix pans, dix tours aux angles ; la porte au milieu du pan qui regarde le village
	TArray<FVector2D> V; for (int32 i = 0; i < 10; i++) V.Add(Pol(Re, PorteCIT + 18.f + 36.f * i));
	const int32 PanPorte = 9, Ecroules[2] = { 3, 6 };
	for (int32 i = 0; i < 10; i++)
	{
		const FVector2D A = V[i], Bv = V[(i + 1) % 10], D = (Bv - A).GetSafeNormal(), Ext = FVector2D(D.Y, -D.X).GetSafeNormal() * (FVector2D::DotProduct(FVector2D(D.Y, -D.X), (A + Bv) * 0.5f) > 0 ? 1.f : -1.f);
		const float Az = FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X)), L = FVector2D::Distance(A, Bv) - 2.f * TOUR;
		const FVector2D A0 = A + D * TOUR; // debut du mur, contre la tour
		auto Mur = [&](float s0, float s1, float zHaut) { if (s1 - s0 < 0.05f) return; B.Cur = 0; B.BoxZ(A0 + D * ((s0 + s1) * 0.5f), Hp - 2.f, zHaut, (s1 - s0) * 0.5f, EP_MUR * 0.5f, Az); };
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
				for (int32 k = -1; k <= 1; k++) B.BoxZ(P + D * (k * 1.6f) + Ext * 1.3f, Hp + 12.f, Hp + 13.4f, 0.5f, 0.4f, Az);
			}
			B.BoxZ(A0 + D * m + Ext * 3.8f, Hp + 5.4f, Hp + 12.f, 2.7f, 1.7f, Az); // voute du passage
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
			for (float s = g0; s < g1; s += 2.f) Mur(s, FMath::Min(s + 2.f, g1), Hp + 1.5f + 2.5f * Hache(s, i));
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
				B.bCol = t > 0.7f; B.BoxV(FVector(P.X, P.Y, Hauteur(P.X, P.Y) + t * 0.3f), Ro.RotateVector(FVector(t, 0, 0)), Ro.RotateVector(FVector(0, t * 0.7f, 0)), Ro.RotateVector(FVector(0, 0, t * 0.5f))); B.bCol = true;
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
		B.Cur = 0;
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
	// tours : base pleine jusqu'au chemin de ronde, salle ouverte sur quatre piliers qu'on traverse, plate-forme a merlons ou toit de bardeaux
	for (int32 i = 0; i < 10; i++)
	{
		const float Az = PorteCIT + 18.f + 36.f * i; const FVector2D P = V[i], Rad = Pol(1.f, Az), Tg(-Rad.Y, Rad.X);
		const bool bMonte = i == 2 || i == 5 || i == 8; FTourCIT T; T.P = P; T.Az = Az; T.bEscalier = bMonte; ToursCIT.Add(T);
		B.Cur = 0;
		B.BoxZ(P, Hp - 2.f, Hp + H_MUR, TOUR, TOUR, Az);
		for (int32 f = 0; f < 4; f++) { const FVector2D Nf = Pol(1.f, Az + 90.f * f), Df(-Nf.Y, Nf.X); Parement(P + Nf * 0.f - Df * TOUR, Df, Nf, 2.f * TOUR, Hp + 2.f, Hp + H_MUR, TOUR, 500 + i * 4 + f); }
		for (int32 f = 0; f < 4; f++) { const FVector2D Nf = Pol(1.f, Az + 90.f * f), Df(-Nf.Y, Nf.X); for (float u = -TOUR + 0.5f; u < TOUR - 0.3f; u += 1.4f) for (int32 k = 0; k < 3; k++) B.BoxZ(P + Df * u + Nf * (TOUR + 0.15f + k * 0.2f), Hp + H_TOUR - 1.5f + k * 0.4f, Hp + H_TOUR - 1.1f + k * 0.4f, 0.2f, 0.15f + k * 0.2f, Az + 90.f * f); } // consoles des machicoulis
		B.BoxZ(P, Hp + H_TOUR - 0.3f, Hp + H_TOUR, TOUR + 0.75f, TOUR + 0.75f, Az); // plate-forme portee par les consoles
		B.BoxZ(P + Rad * TOUR, Hp - 2.f, Hp + 3.f, 0.8f, TOUR + 0.6f, Az); // talus a la base, cote exterieur
		for (int32 a = -1; a <= 1; a += 2) for (int32 b = -1; b <= 1; b += 2) B.BoxZ(P + Rad * (a * 4.f) + Tg * (b * 4.f), Hp + H_MUR, Hp + H_TOUR - 1.f, 1.f, 1.f, Az);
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
			B.Cur = 1; B.Coul = C_BARDEAU; B.bCol = false;
			B.Tronc(4, FVector(P.X, P.Y, Hp + H_TOUR), TOUR * 1.55f, Hp + H_TOUR + 7.f, 0.f, Az + 45.f); // toit en pavillon
			B.bCol = true;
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
		FRandomStream Pavage(145);
		const float Rayon = Re + 7.4f;
		auto PointPave = [&](float D, float E, float Hausse)
		{
			const FVector2D P = Pol(Rayon + E, 90.f - FMath::RadiansToDegrees(D / Rayon));
			return FVector(P, Hauteur(P.X,P.Y) + Hausse);
		};
		const float Fin = Rayon * FMath::DegreesToRadians(90.f - PorteCIT);
		B.Cur = 5;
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
					const FVector Coins[] = {PointPave(D,E-L,Rehausse), PointPave(F,E-L,Rehausse),
						PointPave(F,E+L,Rehausse), PointPave(D,E+L,Rehausse)};
					B.Quad(Coins[0],Coins[1],Coins[2],Coins[3]);
					const FVector Epaisseur(0,0,0.16f);
					for (int32 J = 0; J < 4; ++J)
					{
						const FVector& Deb = Coins[J];
						const FVector& Bout = Coins[(J+1)%4];
						B.Quad(Deb,Deb - Epaisseur,Bout-Epaisseur,Bout);
					}
				}
				D += Longueur;
			}
		}
		FMzEtendards Bannieres;
		for (int32 I = 0; I * 6.f < Fin - 3.f; ++I)
		{
			const FVector Pied = PointPave(I * 6.f + 3.f, 2.85f, 0.f);
			const FVector Radial = FVector(Pied.X,Pied.Y,0).GetSafeNormal();
			B.Cur = 0;
			B.Coul = FColor::White;
			B.Tronc(8,Pied-FVector(0,0,0.24f),0.36f,Pied.Z+0.62f,0.25f);
			B.Cur = 1;
			B.Coul = FColor(171,95,25);
			B.Tronc(8,Pied+FVector(0,0,0.62f),0.29f,Pied.Z+0.71f,0.29f);
			if (I % 5 != 2) continue;
			const FVector Tete = Pied + FVector(0,0,4.8f);
			B.Coul = C_BOIS;
			B.Poutre(Pied,Tete+FVector(0,0,0.28f),0.15f,0.15f);
			B.Poutre(Tete-Radial*1.95f,Tete+Radial*0.26f,0.10f,0.10f);
			Bannieres.Ajouter(Tete-Radial*0.98f, Radial, 1.52f, FColor(9,46,71));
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
				B.Cur=0; B.Coul=FColor::White;
				Cadre(X,2.22f,.48f,.63f,2.77f);
				for (float Z : {.29f,1.f,4.72f,5.1f}) Cadre(X,Z,.67f,.79f,.16f);
				B.Cur=3;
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
			Bannieres.Ajouter(Pos(0,-1.83f,7.34f),Radial,1.01f,FColor(12,39,64));
		}
		Bannieres.Poser(this, Bois);
		B.bCol = true;
		B.Coul = FColor::White;
	}

	// composant principal : pierre, bois, braises ; collision a part (invisible), comme a Givrecloche
	auto NouveauComp = [this](bool bCollision) { UProceduralMeshComponent* G = NewObject<UProceduralMeshComponent>(this); G->SetupAttachment(RootComponent); G->bUseAsyncCooking = false;
		if (bCollision) { G->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName); G->SetVisibility(false); G->SetHiddenInGame(true); G->SetCastShadow(false); } else G->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		G->RegisterComponent(); G->SetWorldLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator); return G; };
	UProceduralMeshComponent* K = NouveauComp(false);
	for (int32 s = 0; s < 6; s++) K->CreateMeshSection(s, B.S[s].P, B.S[s].T, B.S[s].N, TArray<FVector2D>(), B.S[s].C, TArray<FProcMeshTangent>(), false);
	if (Pierre) K->SetMaterial(0, Pierre); if (Bois) K->SetMaterial(1, Bois); if (Braise) K->SetMaterial(2, Braise);
	// vraies textures (Poly Haven, CC0) : pierre de muraille, rondins, bardeaux, roche ; neige accumulee selon la pente et le niveau (MPC_MzNiveau)
	if (UMaterialInterface* Mu = Matiere(TEXT("MI_MzMuraille"))) K->SetMaterial(0, Mu);
	K->SetMaterial(3, Matiere(TEXT("MI_MzRondins")) ? Matiere(TEXT("MI_MzRondins")) : Bois);
	K->SetMaterial(4, Matiere(TEXT("MI_MzBardeaux")) ? Matiere(TEXT("MI_MzBardeaux")) : Bois);
	K->SetMaterial(5, Matiere(TEXT("MI_MzRoche")) ? Matiere(TEXT("MI_MzRoche")) : Pierre);
	int32 TriBat = 0; for (int32 s = 0; s < 6; s++) TriBat += B.S[s].T.Num() / 3;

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
			J->SetCollisionEnabled(ECollisionEnabled::NoCollision); J->bAffectDistanceFieldLighting = false; J->bAffectDynamicIndirectLighting = false; J->SetCullDistances(0, 11000);
			J->RegisterComponent(); J->SetWorldLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator); Forets[3 + k] = J;
		}
		// pose un sapin dont le pied est en (x, y, z) metres, haut de Ht metres
		auto PoserSapin = [&](float x, float y, float z, float Ht, float Yaw, float Sel, bool bJeune = false)
		{
			const int32 k = FMath::Clamp(int32(Sel * 3.f), 0, 2); const float Ec2 = Ht / HautSapins[k]; const FRotator R(0, Yaw, 0);
			const FVector Eche(Ec2 * (0.9f + 0.2f * Hache(y, x)), Ec2 * (0.9f + 0.2f * Hache(x * 3.f, y)), Ec2);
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
	if (NomL == TEXT("porte")) { const FVector2D P = Pol(Re + 48.f, PorteCIT + 10.f); Vise(P, 3.5f, Pol(Re, PorteCIT), Hp + 6.f); return true; }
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
