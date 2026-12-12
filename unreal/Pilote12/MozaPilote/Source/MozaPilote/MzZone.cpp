#include "MzZone.h"
#include "ProceduralMeshComponent.h"
#include "IImageWrapper.h"
#include "IImageWrapperModule.h"
#include "Misc/FileHelper.h"
#include "Modules/ModuleManager.h"
#include "Dom/JsonObject.h"
#include "Materials/MaterialInterface.h"

static const int32 NIVEAUX[5] = { -7, -4, 0, 4, 7 };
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
	// masque elargi d'un pixel pour fermer les joints entre zones voisines
	Grille.Init(-1, N * N);
	for (int32 j = 0; j < N; j++) for (int32 i = 0; i < N; i++)
	{
		bool bDedans = false;
		for (int32 dj = -1; dj <= 1 && !bDedans; dj++) for (int32 di = -1; di <= 1; di++)
		{ const int32 a = i + di, b = j + dj; if (a >= 0 && b >= 0 && a < N && b < N && Brut[b * N + a] > 127) { bDedans = true; break; } }
		if (bDedans) { Grille[j * N + i] = Pixels.Num(); Pixels.Add(j * N + i); }
	}
	for (int32 k = 0; k < 5; k++)
	{
		if (!LirePng(Base / FString::Printf(TEXT("relief_%s.png"), SUFFIXES[k]), ERGBFormat::Gray, 16, Brut, L) || L != N) return false;
		const uint16* P16 = reinterpret_cast<const uint16*>(Brut.GetData());
		H[k].SetNumUninitialized(N * N);
		for (int32 p = 0; p < N * N; p++) H[k][p] = HMinM + (HMaxM - HMinM) * P16[p] / 65535.f;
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
	UMaterialInterface* Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzSol.M_MzSol"));
	if (!Mat) Mat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/EngineDebugMaterials/VertexColorViewMode_ColorOnly.VertexColorViewMode_ColorOnly"));
	Reconstruire(true);
	if (Mat) Sol->SetMaterial(0, Mat);
	return true;
}

void AMzZone::Echantillons(float Lv, int32& A, int32& B, float& K) const
{
	Lv = FMath::Clamp(Lv, -7.f, 7.f);
	A = 0; while (A < 3 && Lv > NIVEAUX[A + 1]) A++;
	B = A + 1; K = (Lv - NIVEAUX[A]) / float(NIVEAUX[B] - NIVEAUX[A]);
}

void AMzZone::Reconstruire(bool bPremier)
{
	int32 A, B; float K; Echantillons(Niveau, A, B, K);
	const int32 NS = Pixels.Num();
	TArray<FVector> Pos; TArray<FVector> Nor; TArray<FColor> Col; TArray<FVector2D> UV; TArray<FProcMeshTangent> Tan;
	Pos.SetNumUninitialized(NS); Nor.SetNumUninitialized(NS); Col.SetNumUninitialized(NS); UV.SetNumUninitialized(NS);
	auto HPix = [&](int32 i, int32 j) { i = FMath::Clamp(i, 0, N - 1); j = FMath::Clamp(j, 0, N - 1); const int32 p = j * N + i; return FMath::Lerp(H[A][p], H[B][p], K); };
	for (int32 s = 0; s < NS; s++)
	{
		const int32 p = Pixels[s], i = p % N, j = p / N;
		Pos[s] = FVector((X0 + i * Pas) * 100.f, (Z0 + j * Pas) * 100.f, HPix(i, j) * 100.f);
		Nor[s] = FVector(HPix(i - 1, j) - HPix(i + 1, j), HPix(i, j - 1) - HPix(i, j + 1), 2 * Pas).GetSafeNormal();
		const FColor& a = C[A][p]; const FColor& b = C[B][p];
		Col[s] = FColor(FMath::Lerp<float>(a.R, b.R, K), FMath::Lerp<float>(a.G, b.G, K), FMath::Lerp<float>(a.B, b.B, K), 255);
		UV[s] = FVector2D(i * Pas / 4.f, j * Pas / 4.f);
	}
	if (bPremier)
	{
		TArray<int32> Tri;
		for (int32 j = 0; j + 1 < N; j++) for (int32 i = 0; i + 1 < N; i++)
		{
			const int32 a = Grille[j * N + i], b = Grille[j * N + i + 1], c = Grille[(j + 1) * N + i], d = Grille[(j + 1) * N + i + 1];
			if (a < 0 || b < 0 || c < 0 || d < 0) continue;
			Tri.Append({ a, c, b, b, c, d });
		}
		Sol->CreateMeshSection(0, Pos, Tri, Nor, UV, Col, Tan, false);
	}
	else Sol->UpdateMeshSection(0, Pos, Nor, UV, Col, Tan);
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
