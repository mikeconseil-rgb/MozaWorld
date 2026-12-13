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
#include "MzCathedrale.h"
#include "Materials/MaterialInstanceDynamic.h"

static const int32 NIVEAUX[5] = { -7, -4, 0, 4, 7 };
static const float LARGEUR_BORD = 55.f; // metres : rampe vers la hauteur 0 au bord de chaque zone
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
		if (bAnneau) P = Q; else BordFin[q] = FMath::SmoothStep(0.f, LargeurBord(), Dist);
		Grille[q] = Pixels.Num(); Pixels.Add(q); PosXY.Add(P); Anneau.Add(bAnneau ? 1 : 0);
	}
	TArray<float> Bord; Bord.SetNumZeroed(N * N); // meme rampe a la resolution du relief, cuite dans les hauteurs
	for (int32 j = 0; j < N; j++) for (int32 i = 0; i < N; i++)
	{
		const FVector2D P(X0 + i * Pas, Z0 + j * Pas); float Dist = 0; PlusProche(P, Dist);
		Bord[j * N + i] = Contient(P.X, P.Y) ? FMath::SmoothStep(0.f, LargeurBord(), Dist) : 0.f;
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
	Coeur = Centre();
	if (Id == TEXT("MAR"))
	{
		// --- Implantation. Le pic du relief n'est qu'a ~190 m du centre : la cathedrale (agrandie 1,5 fois) est decalee a l'oppose
		// du pic, autant que la frontiere de la zone le permet, pour laisser au massif la place d'un vrai versant.
		int32 pMax = 0; for (int32 p = 1; p < N * N; p++) if (H[4][p] > H[4][pMax]) pMax = p;
		Sommet = FVector2D(X0 + (pMax % N) * Pas, Z0 + (pMax / N) * Pas);
		// le sommet est ramene vers le centre jusqu'a avoir 125 m de versant de tous les cotes (la zone est un polygone a coins)
		float Db = 0; { const FVector2D S0 = Sommet; for (float t = 0.f; t <= 1.f; t += 0.01f) { Sommet = FMath::Lerp(S0, Centre(), t); PlusProche(Sommet, Db); if (Db >= 125.f) break; } }
		const FVector2D Ax0 = (Sommet - Centre()).GetSafeNormal();
		for (float Dec = 80.f; Dec >= 0.f; Dec -= 10.f) { Coeur = Centre() - Ax0 * Dec; float Dc = 0; PlusProche(Coeur, Dc); if (Dc >= 165.f) break; }
		const FVector2D Ax = (Sommet - Coeur).GetSafeNormal(), Ur(-Ax.Y, Ax.X); const float DistC = (Sommet - Coeur).Size();
		const int32 im = FMath::RoundToInt((Sommet.X - X0) / Pas), jm = FMath::RoundToInt((Sommet.Y - Z0) / Pas), Ry = FMath::CeilToInt(270.f / Pas);
		const int32 ic = FMath::RoundToInt((Coeur.X - X0) / Pas), jc = FMath::RoundToInt((Coeur.Y - Z0) / Pas), Rc = FMath::CeilToInt(310.f / Pas);
		UE_LOG(LogTemp, Display, TEXT("MozaPilote : Givrecloche, sommet a %.0f m du coeur et %.0f m de la frontiere, coeur decale de %.0f m"), DistC, Db, (Coeur - Centre()).Size());
		// --- Sommet : l'aiguille du relief est remplacee par une crete alpine massive (arete large, epaulements, faces striees,
		// couloirs de neige) perpendiculaire a l'axe cathedrale-sommet, avec la cuvette d'impact ou la cloche du titan s'est fichee.
		const FColor Neige = FLinearColor(0.82f, 0.86f, 0.92f).ToFColor(false), Roche = FLinearColor(0.085f, 0.085f, 0.095f).ToFColor(false);
		for (int32 k = 0; k < 5; k++)
		{
			const float Ht = FMath::Min(H[k][pMax] - 70.f, 1.6f * (Db - 45.f) + 9.f), Fond = H[k][jc * N + ic]; // le sommet reste sous le versant qui descend vers la frontiere
			const float PenteSud = FMath::Clamp((Ht - Fond) / FMath::Max(DistC - 34.f - 112.f, 30.f), 0.9f, 1.5f); // la face sud descend jusqu'au chevet
			for (int32 j = FMath::Max(0, jm - Ry); j <= FMath::Min(N - 1, jm + Ry); j++) for (int32 i = FMath::Max(0, im - Ry); i <= FMath::Min(N - 1, im + Ry); i++)
			{
				const int32 p = j * N + i; const FVector2D Pm(X0 + i * Pas, Z0 + j * Pas); if (Bord[p] <= 0) continue;
				const FVector2D Dp = Pm - Sommet; const float dd = Dp.Size();
				const float a = FVector2D::DotProduct(Dp, Ur), b = FVector2D::DotProduct(Dp, Ax), aa = FMath::Abs(a), ab = FMath::Abs(b);
				const float Bosse = 1.6f * FMath::Sin(i * 0.9f) * FMath::Cos(j * 1.1f) + 0.9f * FMath::Sin(i * 0.53f + j * 0.37f);
				// ligne de crete : descend en deux epaulements de part et d'autre du sommet, puis plonge
				const float Hc = Ht - 0.2f * aa - 24.f * FMath::SmoothStep(55.f, 80.f, aa) - 30.f * FMath::SmoothStep(120.f, 150.f, aa) - 1.5f * FMath::Max(0.f, aa - 150.f) + 5.f * FMath::Sin(a * 0.085f + 1.3f) + 2.f * FMath::Sin(a * 0.21f);
				const float Larg = FMath::Lerp(34.f, 8.f, FMath::SmoothStep(40.f, 95.f, aa));           // arete large au sommet, fine sur les epaulements
				const float Pente = b > 0 ? 1.45f : PenteSud;                                              // face nord raide, face sud vers la cathedrale
				const float Strie = 2.f * FMath::Sin(a * 0.11f + 0.8f * FMath::Sin(a * 0.05f)) + 0.8f * FMath::Sin(a * 0.23f + b * 0.04f); // nervures larges, pas de palissade
				float T = ab < Larg ? Hc + Bosse * 0.6f - 9.f * FMath::Square(ab / Larg) : -9.f + Hc - (ab - Larg) * Pente + Strie * FMath::Min(1.f, (ab - Larg) / 12.f) + Bosse * 0.5f;
				// impact ancien : cuvette sous la cloche, bourrelet de roche souleve autour
				T += 3.f * FMath::Exp(-FMath::Square((dd - 48.f) / 9.f));
				// replat d'impact horizontal sous la cloche (collier d'eboulis pose dessus), raccorde a la crete sans falaise
				T = FMath::Lerp(Ht - 9.f, FMath::Min(T, Ht - 9.f + 4.f), FMath::SmoothStep(56.f, 86.f, dd));
				// pres de la frontiere de la zone le massif redescend en versant (pas de mur) ; l'ancienne aiguille est rabotee
				float DistB = 0; PlusProche(Pm, DistB); const float Versant = 1.6f * DistB;
				T = FMath::Min(FMath::Min(T, Versant), Ht - 7.f); // jamais de mur vers la frontiere ; le replat de la cloche reste le point culminant
				const float Plafond = FMath::Min(Ht - 7.f - 0.6f * FMath::Max(0.f, dd - 40.f), Versant);
				if (dd < 60.f || T > H[k][p] || H[k][p] > Plafond)
				{
					H[k][p] = (dd < 60.f) ? T : FMath::Max(T, FMath::Min(H[k][p], Plafond));
					C[k][p] = (ab < Larg + 3.f || (FMath::Sin(a * 0.13f + 2.f + 1.6f * FMath::Sin(b * 0.035f)) > 0.9f && ab > Larg + 14.f) || (dd > 58.f && dd < 74.f)) ? Neige : Roche; // neves sur l'arete, couloirs, bourrelet givre
				}
			}
		}
		// les neves et la roche sont des couleurs par point de la grille de 2,5 m : un flou leger leur donne des bords doux,
	// que le materiau decoupe ensuite avec du bruit (plus de bords en escalier)
		for (int32 k = 0; k < 5; k++) for (int32 pass = 0; pass < 2; pass++)
		{
			TArray<FColor> Src = C[k];
			for (int32 j = 1; j + 1 < N; j++) for (int32 i = 1; i + 1 < N; i++)
			{
				int32 r = 0, g = 0, b = 0;
				for (int32 dj = -1; dj <= 1; dj++) for (int32 di = -1; di <= 1; di++) { const FColor& s = Src[(j + dj) * N + i + di]; r += s.R; g += s.G; b += s.B; }
				C[k][j * N + i] = FColor(r / 9, g / 9, b / 9, Src[j * N + i].A);
			}
		}
		// --- Cirque de la cathedrale : la glace monte plus haut aux niveaux bas pour ne laisser depasser que les fleches,
		// et le cirque degage est plus large aux niveaux hauts pour que l'edifice tienne.
		const float Monte[5] = { 30.f, 20.f, 14.f, 0.f, 0.f };
		for (int32 k = 0; k < 5; k++)
		{
			const float Fond = H[k][jc * N + ic];
			for (int32 j = FMath::Max(0, jc - Rc); j <= FMath::Min(N - 1, jc + Rc); j++) for (int32 i = FMath::Max(0, ic - Rc); i <= FMath::Min(N - 1, ic + Rc); i++)
			{
				const int32 p = j * N + i; const float dd = FVector2D((i - ic) * Pas, (j - jc) * Pas).Size();
				if (Monte[k] > 0) H[k][p] += Monte[k] * (1.f - FMath::SmoothStep(80.f, 185.f, dd)) * FMath::Min(1.f, Bord[p]);
				else { const float x = FMath::Max(0.f, dd - 112.f), dS = FVector2D(X0 + i * Pas - Sommet.X, Z0 + j * Pas - Sommet.Y).Size(); H[k][p] = FMath::Min(H[k][p], Fond + 0.9f * x + 0.004f * x * x + 4.f * FMath::Max(0.f, 115.f - dS)); } // le talus ne mord pas le replat de la cloche // talus en pente douce et continue, plus de mur
			}
		}
		// --- Pas de mur au bord de la zone : le sol ne monte pas plus vite qu'un versant (pente 0,85) depuis la frontiere,
		// ni ne descend plus vite (le petit mur strie du bord est venait d'un massif coupe par la rampe de 55 m)
		for (int32 p = 0; p < N * N; p++)
		{
			if (Bord[p] <= 0.f) continue;
			float DistB = 0; PlusProche(FVector2D(X0 + (p % N) * Pas, Z0 + (p / N) * Pas), DistB);
			if (DistB > 260.f) continue;
			for (int32 k = 0; k < 5; k++) H[k][p] = FMath::Clamp(H[k][p], -0.85f * DistB, 0.85f * DistB);
		}
	}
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

// rampe vers la hauteur 0 au bord : assez longue pour que deux zones voisines se raccordent sans mur
float AMzZone::LargeurBord() const { return LARGEUR_BORD; }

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
	// vitraux : presque tout est brise et sombre a -7, davantage de panneaux tiennent vers +7 (mais la casse reste)
	if (VitrailDyn) VitrailDyn->SetScalarParameterValue(TEXT("Casse"), FMath::Lerp(0.85f, 0.35f, FMath::Clamp((Niveau + 7.f) / 14.f, 0.f, 1.f)));
	for (int32 e = 0; e < Etals.Num(); e++)
	{
		Etals[e]->SetWorldLocation(FVector(EtalsXY[e].X * 100.f, EtalsXY[e].Y * 100.f, (Hauteur(EtalsXY[e].X, EtalsXY[e].Y) + EtalsDz[e] + (EtalsToujours[e] ? 0.f : -1.4f * FMath::Clamp((-2.f - Niveau) / 2.f, 0.f, 1.f))) * 100.f)); // aux niveaux bas les etals sont a demi pris dans la glace
		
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
	const FVector2D Ce = Coeur; // coeur de la foire : la cathedrale et son parvis
	// Cathedrale a deux tours, a la maniere de Cologne : posee sur la dalle du parvis telle qu'elle est au niveau +7 (-18 m).
	// Elle ne bouge pas : c'est la glace qui monte autour d'elle. A -7 seules les deux fleches ajourees depassent du dome,
	// a 0 on voit les tours a partir du beffroi, a +7 tout l'edifice est degage dans le cirque. La facade regarde l'azimut 175 (le glacier ouvert, dos a la montagne).
	const float AzFacade = 175.f;
	{
		UProceduralMeshComponent* K = NewObject<UProceduralMeshComponent>(this); K->SetupAttachment(RootComponent); K->RegisterComponent();
		K->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		K->SetWorldLocationAndRotation(FVector(Ce.X, Ce.Y, -19.f) * 100.f, FRotator(0, AzFacade + 180.f, 0));
		K->SetWorldScale3D(FVector(1.5f)); // fleches a ~163 m, la hauteur de Cologne
		MzConstruireCathedrale(K);
		if (Pierre) K->SetMaterial(0, Pierre);
		if (UMaterialInterface* V = Matiere(TEXT("M_MzVitrail"))) { K->SetMaterial(1, V); VitrailDyn = K->CreateDynamicMaterialInstance(1, V); } else if (Lanterne) K->SetMaterial(1, Lanterne);
		if (Lanterne) K->SetMaterial(2, Lanterne);
	}
	// Cloche titanesque tombee au sommet du pic, de guingois, a demi enfoncee : elle suit la hauteur du sommet
	{
		UProceduralMeshComponent* Cl = NewObject<UProceduralMeshComponent>(this); Cl->SetupAttachment(RootComponent); Cl->RegisterComponent();
		Cl->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		MzConstruireCloche(Cl, 78.f);
		if (UMaterialInterface* Br = Matiere(TEXT("M_MzBronze"))) Cl->SetMaterial(0, Br); else if (Pierre) Cl->SetMaterial(0, Pierre);
		if (UMaterialInterface* Gi = Matiere(TEXT("M_MzGivre"))) Cl->SetMaterial(1, Gi);
		if (Pierre) Cl->SetMaterial(2, Pierre);
		Etals.Add(Cl); EtalsXY.Add(Sommet); EtalsDz.Add(-0.28f * 78.f + 1.f); EtalsToujours.Add(1); // enterree aux deux tiers (le sol du constructeur est a 0,28 x hauteur ; +4 m pour la cuvette)
	}	// Etals de la foire : en eventail sur le parvis devant la facade, poses sur la glace du niveau courant
	for (int32 e = 0; e < 12; e++)
	{
		const float Ang = AzFacade + (e / 2 - 2.5f) * 21.f, Ray = (e % 2) ? 114.f : 96.f; const FVector2D P = Ce + FVector2D(FMath::Cos(FMath::DegreesToRadians(Ang)), FMath::Sin(FMath::DegreesToRadians(Ang))) * Ray;
		USceneComponent* G = Groupe(FVector(P.X, P.Y, 0), Ang + 90.f);
		Piece(G, Cube, Pierre, FVector(0, 0, 0.5f), FVector(3.2f, 1.4f, 1));
		Piece(G, Cube, Toile, FVector(0, 0.2f, 2.7f), FVector(3.8f, 2.6f, 0.12f), FRotator(0, 0, 14));
		for (int32 c = -1; c <= 1; c += 2) Piece(G, Cube, Pierre, FVector(c * 1.7f, 0.9f, 1.5f), FVector(0.12f, 0.12f, 3));
		Piece(G, Boule, Lanterne, FVector(1.9f, -0.9f, 2.3f), FVector(0.5f));
		Piece(G, Cube, Pierre, FVector(1.9f, -0.9f, 1.1f), FVector(0.1f, 0.1f, 2.2f));
		// marchandises : caisses, tonneau, bloc de glace
		Piece(G, Cube, Pierre, FVector(-2.6f, 0.3f, 0.4f), FVector(0.8f, 0.8f, 0.8f), FRotator(0, 20, 0));
		Piece(G, Cube, Pierre, FVector(-2.5f, 0.2f, 1.1f), FVector(0.6f, 0.6f, 0.6f), FRotator(0, -15, 0));
		Piece(G, Cyl, Toile, FVector(2.7f, 0.6f, 0.55f), FVector(0.8f, 0.8f, 1.1f));
		Piece(G, Cube, Matiere(TEXT("M_MzGivre")), FVector(0.6f, -1.5f, 0.45f), FVector(0.9f, 0.9f, 0.9f), FRotator(0, 30, 0));
		Etals.Add(G); EtalsXY.Add(P); EtalsDz.Add(0.f); EtalsToujours.Add(0);
	}
	// Chemin de lanternes de corne vers le parvis, avec des traces de pas : visibles a tous les niveaux, elles percent la brume a -7
	for (int32 e = 0; e < 12; e++)
	{
		const float Ray = 86.f + e * 9.f, Lat = (e % 2) ? 3.5f : -3.5f, a = FMath::DegreesToRadians(AzFacade);
		const FVector2D P = Ce + FVector2D(FMath::Cos(a), FMath::Sin(a)) * Ray + FVector2D(-FMath::Sin(a), FMath::Cos(a)) * Lat;
		USceneComponent* G = Groupe(FVector(P.X, P.Y, 0), AzFacade + 90.f);
		Piece(G, Cube, Pierre, FVector(0, 0, 1.7f), FVector(0.14f, 0.14f, 3.4f));
		Piece(G, Cube, Pierre, FVector(Lat > 0 ? -0.35f : 0.35f, 0, 3.3f), FVector(0.8f, 0.08f, 0.08f));
		Piece(G, Boule, Lanterne, FVector(Lat > 0 ? -0.7f : 0.7f, 0, 2.9f), FVector(0.6f));
		Etals.Add(G); EtalsXY.Add(P); EtalsDz.Add(0.f); EtalsToujours.Add(1);
	}
	// traces de pas le long du chemin : chacune suit le sol pour rester posee sur la pente
	for (int32 t = 0; t < 110; t++)
	{
		const float Ray = 84.f + t * 1.0f, a = FMath::DegreesToRadians(AzFacade), Lat = ((t % 2) ? 0.28f : -0.28f) + 0.5f * FMath::Sin(t * 0.21f);
		const FVector2D P = Ce + FVector2D(FMath::Cos(a), FMath::Sin(a)) * Ray + FVector2D(-FMath::Sin(a), FMath::Cos(a)) * Lat;
		USceneComponent* G = Groupe(FVector(P.X, P.Y, 0), AzFacade);
		Piece(G, Cube, Pierre, FVector(0, 0, -0.03f), FVector(0.34f, 0.15f, 0.08f));
		Etals.Add(G); EtalsXY.Add(P); EtalsDz.Add(0.f); EtalsToujours.Add(1);
	}
}