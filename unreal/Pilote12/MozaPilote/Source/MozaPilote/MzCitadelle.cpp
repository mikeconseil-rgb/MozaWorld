// Saint-David-de-Falardeau (CIT) : enceinte de pierre a chemin de ronde sur la butte, dix tours (trois ou l'on monte au sommet),
// porte fortifiee, deux pans ecroules franchis par des passerelles de bois, village (isba, auberge, forge), foret de conifères
// enneigés, cairns aux points de vue. Le plan (rayon, porte, village, collines, chemins) vient de Donnees/CIT/plan.json,
// ecrit par outils/relief_CIT.py ; la foret suit Donnees/CIT/foret.png. Tout ce qu'on touche a une collision.
#include "MzZone.h"
#include "ProceduralMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/CollisionProfile.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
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
		FSecC S[3]; FSecC SC; int32 Cur = 0; FColor Coul = FColor::White; bool bCol = true, bVis = true;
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
	const FColor C_BOIS = Lin(.28f, .17f, .10f), C_BOIS2 = Lin(.36f, .23f, .13f), C_ECORCE = Lin(.78f, .76f, .70f), C_BARDEAU = Lin(.16f, .12f, .10f), C_FER = Lin(.06f, .06f, .065f);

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
				const FVector2D P = A0 + D * (m + c * 5.f) + Ext * 2.5f; B.BoxZ(P, Hp - 2.f, Hp + 12.f, 2.4f, 3.f, Az);
				for (int32 k = -1; k <= 1; k++) B.BoxZ(P + D * (k * 1.6f) + Ext * 2.6f, Hp + 12.f, Hp + 13.4f, 0.5f, 0.4f, Az);
			}
			B.BoxZ(A0 + D * m + Ext * 3.6f, Hp + 5.4f, Hp + 12.f, 2.7f, 1.8f, Az); // voute du passage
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
		for (float s = 0.6f; s < L - 0.6f; s += 2.2f)
		{
			if (bEcroule && s > m - 6.5f && s < m + 6.5f) continue;
			B.BoxZ(A0 + D * s + Ext * 1.7f, Hp + H_MUR, Hp + H_MUR + 1.5f, 0.6f, 0.3f, Az);
		}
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
			B.Escalier(A0 + D * s0 + Int * 3.3f, A0 + D * s1 + Int * 3.3f, Hp, Hp + H_MUR, 2.4f, Hp - 1.f);
			B.BoxZ(A0 + D * (s1 + 1.3f) + Int * 3.3f, Hp - 1.f, Hp + H_MUR, 1.3f, 1.2f, Az); // palier qui rejoint le chemin de ronde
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

	// ======================= VILLAGE : isba, auberge, forge autour d'une petite place, face a la place
	{
		const FVector2D Vc = VillageCIT; const float Hv = Hauteur(Vc.X, Vc.Y); const float AzCit = FMath::RadiansToDegrees(FMath::Atan2(-Vc.Y, -Vc.X));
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
			B.Cur = 1; B.bCol = false;
			for (int32 r = 0; r < nR; r++)
			{
				B.Coul = (r % 2) ? C_BOIS : C_BOIS2; const float z0 = Hv + 0.5f + r * hR;
				B.BoxZ(P, z0, z0 + hR, Dp + 0.25f * (r % 2), W + 0.25f * ((r + 1) % 2), AzF);
			}
			B.bCol = true; B.Cur = 0; B.bVis = false; B.BoxZ(P, Hv + 0.5f, Hv + 0.5f + nR * hR, Dp, W, AzF); B.bVis = true; // collision des murs
			const float Hm = Hv + 0.5f + nR * hR;
			B.Cur = 1; B.bCol = false; B.Coul = Lin(.03f, .025f, .02f);
			B.BoxZ(P + F * (Dp + 0.02f), Hv + 0.5f, Hv + 2.6f, 0.05f, 0.7f, AzF); // porte
			for (int32 e = 0; e < (Genre == 1 ? 2 : 1); e++) for (int32 c = -1; c <= 1; c += 2) B.BoxZ(P + F * (Dp + 0.02f) + Tg * (c * W * 0.55f), Hv + 1.6f + e * 3.4f, Hv + 2.6f + e * 3.4f, 0.05f, 0.55f, AzF);
			B.Coul = C_ECORCE; for (int32 k = 0; k < 8; k++) { const float ze = Hv + Rs.FRandRange(1.f, Hm - Hv - 1.f); B.BoxZ(P + F * (Dp + 0.32f) + Tg * Rs.FRandRange(-W + 0.5f, W - 0.5f), ze, ze + 0.55f, 0.03f, 0.35f, AzF); } // ecorces clouees
			// toit a deux pans (faitage parallele a la facade) et pignons
			B.Coul = C_BARDEAU; const float Hf = Hm + W * 0.75f;
			for (int32 c = -1; c <= 1; c += 2) B.Poutre(FVector(FVector2D(P + F * (c * (Dp + 0.8f))), Hm - 0.2f), FVector(FVector2D(P), Hf), 2.f * W + 1.2f, 0.25f);
			B.Coul = C_BOIS;
			for (int32 c = -1; c <= 1; c += 2) { const FVector2D Q = P + Tg * (c * W); B.Tri(FVector(FVector2D(Q + F * Dp), Hm), FVector(FVector2D(Q - F * Dp), Hm), FVector(FVector2D(Q), Hf - 0.2f)); B.Tri(FVector(FVector2D(Q - F * Dp), Hm), FVector(FVector2D(Q + F * Dp), Hm), FVector(FVector2D(Q), Hf - 0.2f)); }
			B.bCol = true; B.Cur = 0; B.bVis = false; B.BoxZ(P, Hm, Hf - 1.f, Dp * 0.6f, W, AzF); B.bVis = true;
			if (Genre == 1)
			{
				// auberge : balcon de bois sur la facade, enseigne
				B.Cur = 1; B.Coul = C_BOIS2; B.BoxZ(P + F * (Dp + 0.8f), Hv + 3.6f, Hv + 3.8f, 0.8f, W * 0.7f, AzF);
				B.bCol = false; B.BoxZ(P + F * (Dp + 1.55f), Hv + 3.8f, Hv + 4.8f, 0.05f, W * 0.7f, AzF); B.bCol = true;
				B.Coul = C_FER; B.BoxZ(P + F * (Dp + 1.f) + Tg * (W - 0.6f), Hv + 2.8f, Hv + 2.9f, 1.f, 0.05f, AzF); B.Coul = C_BOIS2; B.BoxZ(P + F * (Dp + 1.6f) + Tg * (W - 0.6f), Hv + 2.f, Hv + 2.8f, 0.05f, 0.6f, AzF);
			}
			else { B.Cur = 1; B.Coul = C_BOIS2; B.BoxZ(P + F * (Dp + 1.f), Hv + 0.5f, Hv + 0.75f, 1.f, 1.8f, AzF); } // perron de l'isba
			AjouterLumiere(FVector(FVector2D(P + F * (Dp + 1.f)), Hv + 2.8f), FLinearColor(1.f, 0.55f, 0.2f), 25.f, 14.f, 2);
			AjouterLumiere(FVector(FVector2D(P + F * (Dp + 1.f)), Hv + 2.8f), FLinearColor(0.5f, 0.75f, 1.f), 20.f, 14.f, 3);
		};
		Batir(0, AzCit + 75.f, 19.f);   // isba
		Batir(1, AzCit - 75.f, 21.f);   // auberge a etage
		Batir(2, AzCit + 180.f, 17.f);  // forge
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

	// composant principal : pierre, bois, braises ; collision a part (invisible), comme a Givrecloche
	auto NouveauComp = [this](bool bCollision) { UProceduralMeshComponent* G = NewObject<UProceduralMeshComponent>(this); G->SetupAttachment(RootComponent); G->bUseAsyncCooking = false;
		if (bCollision) { G->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName); G->SetVisibility(false); G->SetHiddenInGame(true); G->SetCastShadow(false); } else G->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		G->RegisterComponent(); G->SetWorldLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator); return G; };
	UProceduralMeshComponent* K = NouveauComp(false);
	for (int32 s = 0; s < 3; s++) K->CreateMeshSection(s, B.S[s].P, B.S[s].T, B.S[s].N, TArray<FVector2D>(), B.S[s].C, TArray<FProcMeshTangent>(), false);
	if (Pierre) K->SetMaterial(0, Pierre); if (Bois) K->SetMaterial(1, Bois); if (Braise) K->SetMaterial(2, Braise);
	const int32 TriBat = (B.S[0].T.Num() + B.S[1].T.Num() + B.S[2].T.Num()) / 3;

	// ======================= FORET : coniferes enneiges (trois etages de branches), sous-bois ; troncs en collision
	TArray64<uint8> Fo; int32 LF = 0; int32 nArbres = 0, TriArbres = 0;
	if (LirePngC(DossierZone / TEXT("foret.png"), Fo, LF) && LF == N)
	{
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
			const float h = Hauteur(jx, jy), Ht = 8.f + 9.f * Hache(jx * 1.3f, jy * 0.4f), r = 0.18f + 0.025f * Ht, Rot = 360.f * Hache(jx, jy * 2.f);
			A.Coul = Lin(.13f, .08f, .05f); A.Tronc(5, FVector(jx, jy, h - 0.4f), r, h + Ht * 0.45f, r * 0.6f, Rot);
			const float vg = Hache(jx * 2.1f, jy * 1.7f);
			for (int32 e = 0; e < 3; e++)
			{
				const float z0 = h + Ht * (0.18f + 0.26f * e), z1 = h + Ht * (0.55f + 0.22f * e), Rb = Ht * (0.24f - 0.055f * e) * (0.85f + 0.3f * vg);
				A.Coul = Lin(.035f + .02f * vg, .07f + .03f * vg, .045f); const FColor Neige = Lin(.38f + .1f * e, .41f + .1f * e, .46f + .1f * e);
				A.Tronc(7, FVector(jx, jy, z0), Rb, z1, 0.f, Rot + e * 25.f, &Neige);
			}
			if (Hache(jx * 0.9f, jy * 1.9f) < 0.35f) { A.Coul = Lin(.05f, .08f, .05f); const FColor Ne = Lin(.32f, .35f, .38f); const FVector2D Q = FVector2D(jx, jy) + Pol(2.6f, Rot); A.Tronc(5, FVector(Q.X, Q.Y, Hauteur(Q.X, Q.Y) - 0.1f), 0.9f, Hauteur(Q.X, Q.Y) + 1.1f, 0.f, Rot, &Ne); } // buisson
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
	KC->CreateMeshSection(0, B.SC.P, B.SC.T, B.SC.N, TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), true);
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : Saint-David, plateau a %.1f m, enceinte de %.0f m, %d triangles batis, %d arbres (%d triangles), %d de collision"), Hp, Re, TriBat, nArbres, TriArbres, B.SC.T.Num() / 3);
}

bool AMzZone::LieuCIT(const FString& NomL, FVector& PosM, float& Cap, float& Tangage) const
{
	if (ToursCIT.Num() < 10) return false;
	const float Hp = SolCIT, Re = RayonCIT;
	auto CapVers = [](const FVector2D& D) { return FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X)); };
	auto Pose = [&](const FVector2D& P, float dz, const FVector2D& Cible, float Tg) { PosM = FVector(P.X, P.Y, Hauteur(P.X, P.Y) + dz); Cap = CapVers(Cible - P); Tangage = Tg; };
	if (NomL == TEXT("porte")) { const FVector2D P = Pol(Re + 34.f, PorteCIT + 8.f); Pose(P, 1.7f, Pol(Re, PorteCIT), 8.f); return true; }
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
	if (NomL == TEXT("foret") && CheminsCIT.Num() > 1) { const TArray<FVector2D>& Cc = CheminsCIT[1]; const FVector2D P = Cc[2], Q = Cc[3]; Pose(P, 1.7f, Q, 3.f); return true; }
	if (NomL == TEXT("colline") && SommetsCIT.Num() > 2) { const FVector2D S = SommetsCIT[2]; Pose(S + (S.GetSafeNormal() * 4.f), 1.7f, FVector2D::ZeroVector, -6.f); return true; }
	if (NomL == TEXT("ravin") && CheminsCIT.Num() > 4) { const TArray<FVector2D>& Cc = CheminsCIT[4]; Pose(Cc[5], 1.7f, Cc[8], 2.f); return true; }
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
		R.Add(SolP(A0 + D * 2.f + Int * 3.3f)); R.Add(FVector(A0 + D * 16.f + Int * 3.3f, Hp + H_MUR)); R.Add(FVector(A0 + D * 17.3f, Hp + H_MUR));
		for (int32 k = 0; k <= 10; k++) { const int32 t = (2 + k) % 10; R.Add(FVector(ToursCIT[t].P, Hp + H_MUR)); const FVector2D M = (ToursCIT[t].P + ToursCIT[(t + 1) % 10].P) * 0.5f; if (k < 10) R.Add(FVector(M, Hp + H_MUR)); }
		// redescendre par l'escalier du pan 1, puis monter a la tour 2 par son escalier
		R.Add(FVector(A0 + D * 17.3f, Hp + H_MUR)); R.Add(FVector(A0 + D * 16.f + Int * 3.3f, Hp + H_MUR)); R.Add(SolP(A0 + D * 1.f + Int * 3.3f)); R.Add(SolP(A0 + D * 1.f + Int * 9.f));
		const FTourCIT& T = ToursCIT[2]; const FVector2D Rt = Pol(1.f, T.Az); const float Long = FMath::CeilToInt(H_TOUR / 0.34f) * 0.5f;
		R.Add(SolP(T.P - Rt * (TOUR + Long + 3.f))); R.Add(FVector(T.P - Rt * (TOUR + 0.5f), Hp + H_TOUR)); R.Add(FVector(T.P, Hp + H_TOUR));
		R.Add(FVector(T.P - Rt * (TOUR + 0.5f), Hp + H_TOUR)); R.Add(SolP(T.P - Rt * (TOUR + Long + 3.f)));
		R.Add(SolP(Rp * (Re - 12.f))); R.Add(SolP(Rp * (Re + 6.f)));
	}
	else if (NomL == TEXT("collines"))
	{
		// village -> sommet de la grande colline (a travers la foret) -> village -> colline du nord-est -> ravin gele -> colline de l'ouest
		for (int32 c : { 1, 2, 3, 4, 5 }) if (CheminsCIT.IsValidIndex(c)) { const TArray<FVector2D>& L = CheminsCIT[c]; for (const FVector2D& P : L) R.Add(SolP(P)); }
	}
	return R;
}
