#include "MzZone.h"
#include "ProceduralMeshComponent.h"
#include "IImageWrapper.h"
#include "IImageWrapperModule.h"
#include "Misc/FileHelper.h"
#include "Modules/ModuleManager.h"
#include "Dom/JsonObject.h"
#include "Materials/MaterialInterface.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/PackageName.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

static const int32 NIVEAUX[5] = { -7, -4, 0, 4, 7 };
static const float LARGEUR_BORD = 20.f; // metres : rampe vers la hauteur 0 au bord de chaque zone
static const TCHAR* SUFFIXES[5] = { TEXT("m7"), TEXT("m4"), TEXT("p0"), TEXT("p4"), TEXT("p7") };

FMzAmbiance FMzAmbiance::Melange(const FMzAmbiance& A, const FMzAmbiance& B, float K)
{
	FMzAmbiance O;
	O.Soleil = FMath::Lerp(A.Soleil, B.Soleil, K); O.Horizon = FMath::Lerp(A.Horizon, B.Horizon, K); O.Zenith = FMath::Lerp(A.Zenith, B.Zenith, K);
	O.SoleilI = FMath::Lerp(A.SoleilI, B.SoleilI, K); O.Brume = FMath::Lerp(A.Brume, B.Brume, K);
	O.Azimut = FMath::Lerp(A.Azimut, B.Azimut, K); O.Elevation = FMath::Lerp(A.Elevation, B.Elevation, K);
	return O;
}

static bool LirePng(const FString& Fichier, ERGBFormat Format, int32 Bits, TArray64<uint8>& Brut, int32& Largeur)
{
	TArray<uint8> Donnees;
	if (!FFileHelper::LoadFileToArray(Donnees, *Fichier)) { UE_LOG(LogTemp, Error, TEXT("MozaPilote : fichier introuvable %s"), *Fichier); return false; }
	IImageWrapperModule& Module = FModuleManager::LoadModuleChecked<IImageWrapperModule>(TEXT("ImageWrapper"));
	TSharedPtr<IImageWrapper> Image = Module.CreateImageWrapper(EImageFormat::PNG);
	if (!Image.IsValid() || !Image->SetCompressed(Donnees.GetData(), Donnees.Num()) || !Image->GetRaw(Format, Bits, Brut)) { UE_LOG(LogTemp, Error, TEXT("MozaPilote : PNG illisible %s"), *Fichier); return false; }
	Largeur = Image->GetWidth();
	return true;
}

static FLinearColor Couleur(const TSharedPtr<FJsonObject>& O, const TCHAR* Cle)
{
	const TArray<TSharedPtr<FJsonValue>>* T;
	if (O.IsValid() && O->TryGetArrayField(Cle, T) && T->Num() >= 3) return FLinearColor((*T)[0]->AsNumber(), (*T)[1]->AsNumber(), (*T)[2]->AsNumber());
	return FLinearColor::White;
}

AMzZone::AMzZone()
{
	PrimaryActorTick.bCanEverTick = true;
	Sol = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Sol"));
	RootComponent = Sol;
	Sol->bUseAsyncCooking = true;
	Sol->SetCollisionEnabled(ECollisionEnabled::NoCollision); // le marcheur suit Hauteur(), pas la physique
}

bool AMzZone::Charger(const FString& Dossier, const TSharedPtr<FJsonObject>& Fiche, float PasM, float HMinM, float HMaxM)
{
	Id = Fiche->GetStringField(TEXT("id")); Nom = Fiche->GetStringField(TEXT("nom")); Type = Fiche->GetStringField(TEXT("type"));
	Fiche->TryGetStringField(TEXT("pole_moins"), PoleMoins); Fiche->TryGetStringField(TEXT("pole_plus"), PolePlus);
	N = Fiche->GetIntegerField(TEXT("n")); X0 = Fiche->GetNumberField(TEXT("x0")); Z0 = Fiche->GetNumberField(TEXT("z0")); Pas = PasM;
	for (const TSharedPtr<FJsonValue>& P : Fiche->GetArrayField(TEXT("poly"))) { const auto& A = P->AsArray(); Poly.Add(FVector2D(A[0]->AsNumber(), A[1]->AsNumber())); }
	const TArray<TSharedPtr<FJsonValue>>* Pal;
	if (Fiche->TryGetArrayField(TEXT("paliers"), Pal)) for (const auto& V : *Pal) Paliers.Add(V->AsString());
	const TSharedPtr<FJsonObject>* Atm = nullptr; Fiche->TryGetObjectField(TEXT("atm"), Atm);

	const FString Base = Dossier / Id;
	TArray64<uint8> Brut; int32 L = 0;
	if (!LirePng(Base / TEXT("masque.png"), ERGBFormat::Gray, 8, Brut, L) || L != N) return false;
	// Maillage : grille fine (Sub points par pixel), interieur = test du polygone, plus un anneau de sommets
	// poses exactement sur le bord du polygone a hauteur 0 : bord droit, sans dents de scie ni vide entre voisines.
	FString Fin; FParse::Value(FCommandLine::Get(), TEXT("MzFin="), Fin);
	Sub = (Id == TEXT("MAR") || Id == Fin) ? 2 : 1;
	NF = (N - 1) * Sub + 1; PasF = Pas / Sub;
	TArray<uint8> Ded; Ded.SetNumUninitialized(NF * NF);
	for (int32 j = 0; j < NF; j++) for (int32 i = 0; i < NF; i++) Ded[j * NF + i] = Contient(X0 + i * PasF, Z0 + j * PasF) ? 1 : 0;
	Grille.Init(-1, NF * NF);
	BordFin.SetNumZeroed(NF * NF);
	for (int32 j = 0; j < NF; j++) for (int32 i = 0; i < NF; i++)
	{
		const int32 q = j * NF + i; const bool bDedans = Ded[q] != 0; bool bAnneau = false;
		if (!bDedans) for (int32 dj = -1; dj <= 1 && !bAnneau; dj++) for (int32 di = -1; di <= 1; di++)
		{ const int32 a = i + di, b = j + dj; if (a >= 0 && b >= 0 && a < NF && b < NF && Ded[b * NF + a]) { bAnneau = true; break; } }
		if (!bDedans && !bAnneau) continue;
		FVector2D P(X0 + i * PasF, Z0 + j * PasF); float Dist = 0; const FVector2D Q = PlusProche(P, Dist);
		if (bAnneau) P = Q; else BordFin[q] = FMath::SmoothStep(0.f, LARGEUR_BORD, Dist);
		Grille[q] = Pixels.Num(); Pixels.Add(q); PosXY.Add(P); Anneau.Add(bAnneau ? 1 : 0);
	}
	TArray<float> Bord; Bord.SetNumZeroed(N * N); // meme rampe a la resolution du relief, cuite dans les hauteurs
	for (int32 j = 0; j < N; j++) for (int32 i = 0; i < N; i++)
	{
		const FVector2D P(X0 + i * Pas, Z0 + j * Pas); float Dist = 0; PlusProche(P, Dist);
		Bord[j * N + i] = Contient(P.X, P.Y) ? FMath::SmoothStep(0.f, LARGEUR_BORD, Dist) : 0.f;
	}
	if (Sub > 1)
	{
		// micro-relief : ondulation douce partout (neige), grain plus fort sur les pentes raides (roche)
		MicroA.SetNumUninitialized(NF * NF); MicroB.SetNumUninitialized(NF * NF);
		for (int32 j = 0; j < NF; j++) for (int32 i = 0; i < NF; i++)
		{
			const FVector2D P(X0 + i * PasF, Z0 + j * PasF);
			MicroA[j * NF + i] = 0.22f * FMath::PerlinNoise2D(P / 9.f) + 0.06f * FMath::PerlinNoise2D(P / 2.3f);
			MicroB[j * NF + i] = 1.1f * FMath::PerlinNoise2D(P / 6.f + FVector2D(37, 11)) + 0.45f * FMath::PerlinNoise2D(P / 2.1f + FVector2D(5, 71));
		}
	}
	for (int32 k = 0; k < 5; k++)
	{
		if (!LirePng(Base / FString::Printf(TEXT("relief_%s.png"), SUFFIXES[k]), ERGBFormat::Gray, 16, Brut, L) || L != N) return false;
		const uint16* P16 = reinterpret_cast<const uint16*>(Brut.GetData());
		H[k].SetNumUninitialized(N * N);
		for (int32 p = 0; p < N * N; p++) H[k][p] = (HMinM + (HMaxM - HMinM) * P16[p] / 65535.f) * Bord[p];
		if (!LirePng(Base / FString::Printf(TEXT("couleur_%s.png"), SUFFIXES[k]), ERGBFormat::BGRA, 8, Brut, L) || L != N) return false;
		C[k].SetNumUninitialized(N * N);
		for (int32 p = 0; p < N * N; p++) C[k][p] = FLinearColor::FromSRGBColor(FColor(Brut[p * 4 + 2], Brut[p * 4 + 1], Brut[p * 4], 255)).ToFColor(false); // le materiau lit la couleur de sommet en lineaire
		const TSharedPtr<FJsonObject>* A = nullptr;
		if (Atm && (*Atm)->TryGetObjectField(FString::FromInt(NIVEAUX[k]), A))
		{
			Amb[k].Soleil = Couleur(*A, TEXT("sun")); Amb[k].Horizon = Couleur(*A, TEXT("hor")); Amb[k].Zenith = Couleur(*A, TEXT("top"));
			(*A)->TryGetNumberField(TEXT("sunI"), Amb[k].SoleilI); (*A)->TryGetNumberField(TEXT("fog"), Amb[k].Brume);
			(*A)->TryGetNumberField(TEXT("az"), Amb[k].Azimut); (*A)->TryGetNumberField(TEXT("el"), Amb[k].Elevation);
		}
	}
	// materiau propre a la zone s'il existe (M_MzSol_<Id>), sinon le materiau commun
	const FString Propre = FString::Printf(TEXT("/Game/MozaPilote/M_MzSol_%s"), *Id);
	UMaterialInterface* Mat = FPackageName::DoesPackageExist(Propre) ? LoadObject<UMaterialInterface>(nullptr, *(Propre + TEXT(".M_MzSol_") + Id)) : nullptr;
	if (!Mat) Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzSol.M_MzSol"));
	if (!Mat) Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/EngineDebugMaterials/VertexColorViewMode_ColorOnly.VertexColorViewMode_ColorOnly"));
	Reconstruire(true);
	if (Mat) Sol->SetMaterial(0, Mat);
	if (Id == TEXT("MAR")) { Habiller(); Reconstruire(false); }
	return true;
}

void AMzZone::Echantillons(float Lv, int32& A, int32& B, float& K) const
{
	Lv = FMath::Clamp(Lv, -7.f, 7.f);
	A = 0; while (A < 3 && Lv > NIVEAUX[A + 1]) A++;
	B = A + 1; K = (Lv - NIVEAUX[A]) / float(NIVEAUX[B] - NIVEAUX[A]);
}

FVector2D AMzZone::PlusProche(const FVector2D& P, float& Dist) const
{
	FVector2D M = P; float D2 = TNumericLimits<float>::Max();
	for (int32 i = 0, j = Poly.Num() - 1; i < Poly.Num(); j = i++)
	{
		const FVector2D A = Poly[j], AB = Poly[i] - A; const float T = FMath::Clamp(FVector2D::DotProduct(P - A, AB) / FMath::Max(AB.SizeSquared(), 1e-6), 0.0, 1.0);
		const FVector2D Q = A + AB * T; const float d = FVector2D::DistSquared(P, Q);
		if (d < D2) { D2 = d; M = Q; }
	}
	Dist = FMath::Sqrt(D2);
	return M;
}

void AMzZone::Reconstruire(bool bPremier)
{
	int32 A, B; float K; Echantillons(Niveau, A, B, K);
	const int32 NS = Pixels.Num();
	TArray<FVector> Pos; TArray<FVector> Nor; TArray<FColor> Col; TArray<FVector2D> UV; TArray<FProcMeshTangent> Tan;
	Pos.SetNumUninitialized(NS); Nor.SetNumUninitialized(NS); Col.SetNumUninitialized(NS); UV.SetNumUninitialized(NS);
	// relief du niveau courant, puis grille fine (Catmull-Rom) et micro-relief
	HB.SetNumUninitialized(N * N);
	for (int32 p = 0; p < N * N; p++) HB[p] = FMath::Lerp(H[A][p], H[B][p], K);
	auto HP = [&](int32 i, int32 j) { return HB[FMath::Clamp(j, 0, N - 1) * N + FMath::Clamp(i, 0, N - 1)]; };
	HF.SetNumUninitialized(NF * NF);
	if (Sub == 1) HF = HB;
	else
	{
		auto CR = [](float a, float b, float c, float d, float t) { return 0.5f * ((2 * b) + (-a + c) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (-a + 3 * b - 3 * c + d) * t * t * t); };
		for (int32 j = 0; j < NF; j++) for (int32 i = 0; i < NF; i++)
		{
			const int32 ci = i / Sub, cj = j / Sub; const float fu = float(i % Sub) / Sub, fv = float(j % Sub) / Sub;
			float L[4];
			for (int32 r = 0; r < 4; r++) L[r] = CR(HP(ci - 1, cj - 1 + r), HP(ci, cj - 1 + r), HP(ci + 1, cj - 1 + r), HP(ci + 2, cj - 1 + r), fu);
			HF[j * NF + i] = CR(L[0], L[1], L[2], L[3], fv);
		}
		TArray<float> Lisse = HF;
		auto HL = [&](int32 i, int32 j) { return Lisse[FMath::Clamp(j, 0, NF - 1) * NF + FMath::Clamp(i, 0, NF - 1)]; };
		for (int32 j = 0; j < NF; j++) for (int32 i = 0; i < NF; i++)
		{
			const int32 q = j * NF + i; if (BordFin[q] <= 0) continue;
			const float Pente = FVector2D(HL(i + 1, j) - HL(i - 1, j), HL(i, j + 1) - HL(i, j - 1)).Size() / (2 * PasF);
			HF[q] += BordFin[q] * (MicroA[q] + FMath::SmoothStep(0.45f, 1.1f, Pente) * MicroB[q]);
		}
	}
	auto HQ = [&](int32 i, int32 j) { return HF[FMath::Clamp(j, 0, NF - 1) * NF + FMath::Clamp(i, 0, NF - 1)]; };
	const uint8 AlphaNiveau = uint8(FMath::Clamp((Niveau + 7.f) / 14.f, 0.f, 1.f) * 255.f); // le materiau lit le niveau dans l'alpha
	for (int32 s = 0; s < NS; s++)
	{
		const int32 q = Pixels[s], i = q % NF, j = q / NF;
		Pos[s] = FVector(PosXY[s].X * 100.f, PosXY[s].Y * 100.f, Anneau[s] ? 0.f : HQ(i, j) * 100.f);
		Nor[s] = FVector(HQ(i - 1, j) - HQ(i + 1, j), HQ(i, j - 1) - HQ(i, j + 1), 2 * PasF).GetSafeNormal();
		const int32 ci = FMath::Min(i / Sub, N - 2), cj = FMath::Min(j / Sub, N - 2); const float fu = float(i - ci * Sub) / Sub, fv = float(j - cj * Sub) / Sub;
		float R = 0, G = 0, Bl = 0;
		for (int32 c = 0; c < 4; c++)
		{
			const int32 p = (cj + (c >> 1)) * N + ci + (c & 1); const float w = ((c & 1) ? fu : 1 - fu) * ((c >> 1) ? fv : 1 - fv);
			const FColor& a = C[A][p]; const FColor& b = C[B][p];
			R += w * FMath::Lerp<float>(a.R, b.R, K); G += w * FMath::Lerp<float>(a.G, b.G, K); Bl += w * FMath::Lerp<float>(a.B, b.B, K);
		}
		Col[s] = FColor(uint8(R), uint8(G), uint8(Bl), AlphaNiveau);
		UV[s] = FVector2D(PosXY[s].X / 4.f, PosXY[s].Y / 4.f);
	}
	if (bPremier)
	{
		TArray<int32> Tri;
		for (int32 j = 0; j + 1 < NF; j++) for (int32 i = 0; i + 1 < NF; i++)
		{
			const int32 a = Grille[j * NF + i], b = Grille[j * NF + i + 1], c = Grille[(j + 1) * NF + i], d = Grille[(j + 1) * NF + i + 1];
			if (a < 0 || b < 0 || c < 0 || d < 0) continue;
			Tri.Append({ a, c, b, b, c, d });
		}
		Sol->CreateMeshSection(0, Pos, Tri, Nor, UV, Col, Tan, false);
	}
	else Sol->UpdateMeshSection(0, Pos, Nor, UV, Col, Tan);
	for (int32 e = 0; e < Etals.Num(); e++)
	{
		Etals[e]->SetWorldLocation(FVector(EtalsXY[e].X * 100.f, EtalsXY[e].Y * 100.f, Hauteur(EtalsXY[e].X, EtalsXY[e].Y) * 100.f));
		Etals[e]->SetVisibility(Niveau > -3.f, true);
	}
	NiveauConstruit = Niveau;
}
void AMzZone::Tick(float Dt)
{
	Super::Tick(Dt);
	if (N == 0) return;
	Niveau = FMath::FInterpConstantTo(Niveau, float(NiveauCible), Dt, 1.2f);
	if (FMath::Abs(Niveau - NiveauConstruit) > 0.02f || (Niveau == NiveauCible && NiveauConstruit != Niveau)) Reconstruire(false);
}

void AMzZone::ChangerNiveau(int32 Delta) { NiveauCible = FMath::Clamp(NiveauCible + Delta, -7, 7); }

bool AMzZone::Contient(float X, float Z) const
{
	bool b = false;
	for (int32 i = 0, j = Poly.Num() - 1; i < Poly.Num(); j = i++)
		if ((Poly[i].Y > Z) != (Poly[j].Y > Z) && X < (Poly[j].X - Poly[i].X) * (Z - Poly[i].Y) / (Poly[j].Y - Poly[i].Y) + Poly[i].X) b = !b;
	return b;
}

float AMzZone::Hauteur(float X, float Z) const
{
	if (N == 0) return 0;
	int32 A, B; float K; Echantillons(Niveau, A, B, K);
	const float u = FMath::Clamp((X - X0) / Pas, 0.f, N - 1.001f), v = FMath::Clamp((Z - Z0) / Pas, 0.f, N - 1.001f);
	const int32 i = int32(u), j = int32(v); const float fu = u - i, fv = v - j;
	auto HP = [&](int32 a, int32 b) { const int32 p = b * N + a; return FMath::Lerp(H[A][p], H[B][p], K); };
	return FMath::Lerp(FMath::Lerp(HP(i, j), HP(i + 1, j), fu), FMath::Lerp(HP(i, j + 1), HP(i + 1, j + 1), fu), fv);
}

FMzAmbiance AMzZone::Ambiance() const { int32 A, B; float K; Echantillons(Niveau, A, B, K); return FMzAmbiance::Melange(Amb[A], Amb[B], K); }

FString AMzZone::TextePalier() const
{
	if (Paliers.Num() < 5) return FString();
	const int32 L = NiveauCible;
	return Paliers[L <= -6 ? 0 : L <= -2 ? 1 : L <= 1 ? 2 : L <= 5 ? 3 : 4];
}


void AMzZone::Habiller()
{
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Cone = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
	UStaticMesh* Cyl = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	UStaticMesh* Boule = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	auto Matiere = [](const TCHAR* Nom) -> UMaterialInterface* { const FString C = FString::Printf(TEXT("/Game/MozaPilote/%s"), Nom); return FPackageName::DoesPackageExist(C) ? LoadObject<UMaterialInterface>(nullptr, *(C + TEXT(".") + Nom)) : nullptr; };
	UMaterialInterface* Pierre = Matiere(TEXT("M_MzPierre")); UMaterialInterface* Toile = Matiere(TEXT("M_MzToile")); UMaterialInterface* Lanterne = Matiere(TEXT("M_MzLanterne"));
	auto Groupe = [this](const FVector& PosM, float Lacet) { USceneComponent* G = NewObject<USceneComponent>(this); G->SetupAttachment(RootComponent); G->RegisterComponent(); G->SetWorldLocationAndRotation(PosM * 100.f, FRotator(0, Lacet, 0)); return G; };
	// position et taille en metres (les formes de base du moteur font 1 m)
	auto Piece = [this](USceneComponent* G, UStaticMesh* M, UMaterialInterface* Mat, const FVector& PosM, const FVector& TailleM, const FRotator& Rot = FRotator::ZeroRotator)
	{
		UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this); C->SetStaticMesh(M); if (Mat) C->SetMaterial(0, Mat);
		C->SetMobility(EComponentMobility::Movable); C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetupAttachment(G); C->RegisterComponent();
		C->SetRelativeLocationAndRotation(PosM * 100.f, Rot); C->SetRelativeScale3D(TailleM);
	};
	const FVector2D Ce = Centre();
	// Cathedrale : posee sur la dalle du parvis telle qu'elle est au niveau +7 (-18 m). Elle ne bouge pas : c'est la glace
	// qui monte autour d'elle. A -7 seule la fleche depasse du dome, a +7 la nef est degagee dans le cirque.
	USceneComponent* K = Groupe(FVector(Ce.X, Ce.Y, -19.f), 0.f);
	Piece(K, Cube, Pierre, FVector(4, 0, 13), FVector(44, 16, 26));                                   // nef
	Piece(K, Cube, Pierre, FVector(4, 0, 26), FVector(43.9f, 11.3f, 11.3f), FRotator(0, 0, 45));     // toit a deux pans
	Piece(K, Cube, Pierre, FVector(4, 0, 7), FVector(40, 27, 14));                                    // bas-cotes
	Piece(K, Cyl, Pierre, FVector(26, 0, 13), FVector(16, 16, 26));                                   // abside
	Piece(K, Cone, Pierre, FVector(26, 0, 30.5f), FVector(17, 17, 9));
	for (int32 i = 0; i < 6; i++) for (int32 c = -1; c <= 1; c += 2)
	{
		const float X = -12.f + i * 6.6f;
		Piece(K, Cube, Pierre, FVector(X, c * 14.2f, 11), FVector(1.6f, 2.6f, 22));                   // contreforts
		Piece(K, Cube, Pierre, FVector(X, c * 11.2f, 20.5f), FVector(1.0f, 6.5f, 1.2f), FRotator(0, 0, c * 32.f)); // arcs-boutants
		Piece(K, Cone, Pierre, FVector(X, c * 14.2f, 25), FVector(2.2f, 2.2f, 6));                    // pinacles
		if (i < 5) Piece(K, Cube, Lanterne, FVector(X + 3.3f, c * 8.05f, 19), FVector(2.2f, 0.3f, 9)); // vitraux eclaires
	}
	Piece(K, Cube, Pierre, FVector(-24, 0, 31), FVector(13, 13, 62));                                 // clocher
	Piece(K, Cube, Pierre, FVector(-24, 0, 63), FVector(15, 15, 2));                                  // corniche
	Piece(K, Cone, Pierre, FVector(-24, 0, 81), FVector(13.5f, 13.5f, 34));                           // fleche
	for (int32 a = -1; a <= 1; a += 2) for (int32 b = -1; b <= 1; b += 2) Piece(K, Cone, Pierre, FVector(-24 + a * 6.2f, b * 6.2f, 69), FVector(3, 3, 10));
	for (int32 a = 0; a < 4; a++)                                                                     // abat-sons eclaires, sur les quatre faces
	{
		const FRotator R(0, a * 90.f, 0); const FVector D = R.RotateVector(FVector(6.55f, 0, 0));
		Piece(K, Cube, Lanterne, FVector(-24, 0, 52) + D, FVector(0.3f, 3.2f, 10), R);
	}
	Piece(K, Cyl, Lanterne, FVector(-30.6f, 0, 36), FVector(7, 7, 0.4f), FRotator(90, 0, 0));         // rosace
	Piece(K, Cube, Lanterne, FVector(-30.6f, 0, 5), FVector(0.4f, 4.5f, 10));                          // portail
	// Etals de la foire : en cercle autour du parvis, poses sur la glace du niveau courant
	for (int32 e = 0; e < 12; e++)
	{
		const float Ang = e * 30.f + 15.f, Ray = (e % 2) ? 52.f : 44.f; const FVector2D P = Ce + FVector2D(FMath::Cos(FMath::DegreesToRadians(Ang)), FMath::Sin(FMath::DegreesToRadians(Ang))) * Ray;
		USceneComponent* G = Groupe(FVector(P.X, P.Y, 0), Ang + 90.f);
		Piece(G, Cube, Pierre, FVector(0, 0, 0.5f), FVector(3.2f, 1.4f, 1));
		Piece(G, Cube, Toile, FVector(0, 0.2f, 2.7f), FVector(3.8f, 2.6f, 0.12f), FRotator(0, 0, 14));
		for (int32 c = -1; c <= 1; c += 2) Piece(G, Cube, Pierre, FVector(c * 1.7f, 0.9f, 1.5f), FVector(0.12f, 0.12f, 3));
		Piece(G, Boule, Lanterne, FVector(1.9f, -0.9f, 2.3f), FVector(0.5f));
		Piece(G, Cube, Pierre, FVector(1.9f, -0.9f, 1.1f), FVector(0.1f, 0.1f, 2.2f));
		Etals.Add(G); EtalsXY.Add(P);
	}
}