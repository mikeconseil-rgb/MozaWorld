#include "MzZone.h"
#include "Components/LocalFogVolumeComponent.h"
#include "MzPisteLoges.h"
#include "Lutrin/LzPartie.h"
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
#include "MzSilhouettes.h"
#include "Engine/StaticMesh.h"
#include "MzCathedrale.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/PointLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "Engine/CollisionProfile.h"
#include "Misc/Paths.h"

static const int32 NIVEAUX[5] = { -7, -4, 0, 4, 7 };

// Décor de Givrecloche : le verre et les cierges gèlent, ou le
// manteau de neige laisse reparaître les fourneaux de la nef.
static int32 PhaseGivrecloche(float Valeur)
{
	return FMath::Clamp(FMath::RoundToInt(Valeur),-7,7);
}
static void HabillerGivrecloche(UProceduralMeshComponent* Nef, float Valeur)
{
	const int32 Phase=PhaseGivrecloche(Valeur);
	Nef->SetMeshSectionVisible(4,Phase>0);
	Nef->SetMeshSectionVisible(5,Phase>0);
	Nef->SetMeshSectionVisible(6,Phase<0);
	Nef->SetMeshSectionVisible(7,Phase<0);
	// Les couronnes et les fourneaux signent le premier palier.
	// Les six suivants s'ajoutent dans les deux sens, y compris au retour à zéro.
	for(int32 Palier=2;Palier<=7;++Palier)
	{
		Nef->SetMeshSectionVisible(6+Palier,Phase>=Palier);
		Nef->SetMeshSectionVisible(12+Palier,Phase<=-Palier);
	}
}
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
	if (Image->GetHeight()!=Image->GetWidth())
	{
		UE_LOG(LogTemp, Error, TEXT("Grille non carrée %s"), *Fichier);
		return false;
	}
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
	Fiche->TryGetStringField(TEXT("recit"), Recit);
	if (!Fiche->TryGetStringField(TEXT("faction_moins"),FactionMoins) ||
		!Fiche->TryGetStringField(TEXT("faction_plus"),FactionPlus) ||
		FactionMoins==FactionPlus || !Lz::Factions().ContainsByPredicate([&](const FLzFaction& F){return F.K==FactionMoins;}) ||
		!Lz::Factions().ContainsByPredicate([&](const FLzFaction& F){return F.K==FactionPlus;}))
	{
		UE_LOG(LogTemp, Error, TEXT("Pôles absents ou invalides pour %s"), *Id);
		return false;
	}
	N = Fiche->GetIntegerField(TEXT("n")); X0 = Fiche->GetNumberField(TEXT("x0")); Z0 = Fiche->GetNumberField(TEXT("z0")); Pas = PasM;
	for (const TSharedPtr<FJsonValue>& P : Fiche->GetArrayField(TEXT("poly"))) { const auto& A = P->AsArray(); Poly.Add(FVector2D(A[0]->AsNumber(), A[1]->AsNumber())); }
	const TArray<TSharedPtr<FJsonValue>>* Pal;
	if (Fiche->TryGetArrayField(TEXT("paliers"), Pal)) for (const auto& V : *Pal) Paliers.Add(V->AsString());
	const TSharedPtr<FJsonObject>* Atm = nullptr; Fiche->TryGetObjectField(TEXT("atm"), Atm);

	const FString Base = Dossier / Id; DossierZone = Base;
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
		// Le front de la crête a cédé vers la nef. Les failles divergent du point de percussion.
        // Le sommet de référence, au fond du massif, reste intact pour les galeries.
        UE_LOG(LogTemp,Display,TEXT("Impact de Givrecloche cap %.2f"),FVector(Ax,0).Rotation().Yaw);
        for(int32 j=FMath::Max(0,jm-Ry);j<=FMath::Min(N-1,jm+Ry);++j)
        for(int32 i=FMath::Max(0,im-Ry);i<=FMath::Min(N-1,im+Ry);++i){
            const int32 P=j*N+i;
            const FVector2D V=FVector2D(X0+i*Pas,Z0+j*Pas)-Sommet;
            const double D=-FVector2D::DotProduct(V,Ax),LateralChoc=FVector2D::DotProduct(V,Ur);
            if(D<2.||D>119.||FMath::Abs(LateralChoc)>104.||Bord[P]<=0)continue;
            const double A=FMath::Abs(LateralChoc+4.*FMath::Sin(D*.094)+1.7*FMath::Sin(.51*D+.22*LateralChoc));
            const double R=FMath::Sqrt(FMath::Square((D-42.)*.72)+FMath::Square(A));
            const double Plaie=FMath::SmoothStep(4.,30.,D)*(1.-FMath::SmoothStep(20.,43.,R));
            const double Fente=FMath::Exp(-FMath::Square((A-.81*D-3.*FMath::Cos(.2*D))/4.8))*
                FMath::SmoothStep(12.,32.,D)*(1.-FMath::SmoothStep(61.,96.,D));
            const double Dent=FMath::Exp(-FMath::Square((R-40.)/9.))*FMath::SmoothStep(6.,24.,D)*
                (1.-FMath::SmoothStep(44.,77.,D))*(.7+.18*FMath::Sin(.37*LateralChoc)+.12*FMath::Cos(.51*D));
            for(int32 K=0;K<5;++K){
                H[K][P]+=float(26.*Dent-(27.+2.*FMath::Sin(LateralChoc*.55))*Plaie-12.*Fente);
                if(Plaie>.19||Fente>.22||Dent>.23)C[K][P]=Dent>.69?Neige:FColor(39,43,54);
            }
        }
        // --- Parvis, socle et abords de la ruine degages aux niveaux hauts (+4, +7) : le pied des tours et le parvis sortent de la neige
		// A tous les niveaux : la ruine reste visitable. Plus bas que 0, la glace monte en bancs le long des bas-cotes (4 m a -7),
		// mais la nef centrale, le chœur, le portail et la breche restent des passages (pentes douces, on peut gravir les bancs).
		for (int32 k = 0; k < 5; k++) for (int32 p = 0; p < N * N; p++)
		{
			if (Bord[p] <= 0.f) continue;
			const FVector2D Lc = MondeVersLocal(FVector2D(X0 + (p % N) * Pas, Z0 + (p / N) * Pas));
			const float dx = FMath::Max(0.f, FMath::Max(-92.f - (float)Lc.X, (float)Lc.X - 66.f)), dy = FMath::Max(0.f, FMath::Abs((float)Lc.Y) - 38.f);
			const float dd = FMath::Sqrt(dx * dx + dy * dy), Marge = k < 3 ? 16.f : 32.f; if (dd > Marge) continue; // sous 0 : marge courte, le massif et ses grottes ne bougent pas // seulement les abords : le massif reste entier
			auto Dans = [](float a, float lo, float hi, float m) { return FMath::SmoothStep(lo - m, lo, a) * (1.f - FMath::SmoothStep(hi, hi + m, a)); };
			const float Lx = Lc.X, Ly = Lc.Y, Ay = FMath::Abs(Ly);
			const float Banc = FMath::Max(0.f, (3 - k) / 3.f) * 4.2f * Dans(Ay, 12.f, 19.f, 5.f) * Dans(Lx, -30.f, 34.f, 6.f) * (1.f - Dans(Lx, -20.f, -13.f, 3.f) * Dans(Ly, -26.f, -10.f, 3.f)); // pas de banc devant la breche
			H[k][p] = FMath::Lerp(H[k][p], FMath::Min(H[k][p], SolCath - 1.2f + 0.45f * 1.5f * dd + Banc), 1.f - FMath::SmoothStep(Marge * 0.5f, Marge, dd));
		}
		// --- Grottes dans le massif : bouches, galeries, salles ; le relief s'ouvre aux bouches
		PreparerGrottes(Bord);
		// --- Creux sous la ruine : aux niveaux ou la glace ne remplit pas la nef, le relief passe sous les cryptes
		Creux.SetNumZeroed(Pixels.Num());
		for (int32 s = 0; s < Pixels.Num(); s++) Creux[s] = DansCreux(PosXY[s].X, PosXY[s].Y) ? 1 : 0;
	}
	// Terrasse étroite du quartier, raccordée aux hauteurs du biome par un talus.
	// Le sol du marcheur et le maillage lisent les mêmes cinq grilles.
	PlacePeuple=MzSilhouettes::Clairiere(*this);
	for(int32 Etape=0;Etape<5;++Etape)
	{
		float Assise=-1.e8f;
		for(int32 U=-5;U<=5;++U) for(int32 V=-6;V<=5;++V)
			Assise=FMath::Max(Assise,HauteurPalier(Etape,PlacePeuple.X+U*5.,PlacePeuple.Y+V*5.));
		for(int32 Ligne=0;Ligne<N;++Ligne) for(int32 Colonne=0;Colonne<N;++Colonne)
		{
			const double DX=X0+Colonne*Pas-PlacePeuple.X,DY=Z0+Ligne*Pas-PlacePeuple.Y;
			if (FMath::Abs(DX)>69. || FMath::Abs(DY)>69.) continue;
			const double D=FMath::Sqrt(DX*DX+DY*DY);
			// Un bord irrégulier, commun au terrain et à la marche. La bande
   // intérieure accueille les habitations et les bosquets de lisière.
   const double Limite=60.+4.3*FMath::Sin(DX*.113+DY*.08)+3.6*FMath::Cos(DY*.16);
   const float Poids=1.f-FMath::SmoothStep(32.f,float(Limite),float(D));
			float& Valeur=H[Etape][Ligne*N+Colonne];
			Valeur=FMath::Lerp(Valeur,Assise+(Id==TEXT("RES122")?0.f:float(.022*DY+.13*FMath::Sin(DX*.34))),Poids);
		}
	}
	Reconstruire(true);
	if (Mat) Sol->SetMaterial(0, Mat);
	if (Id == TEXT("MAR")) { Habiller(); Reconstruire(false); }
	if (Id == TEXT("CIT")) { HabillerCIT(); Reconstruire(false); }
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
	// Chaque bâtiment ouvre son propre sentier dans la couleur du relief.
	// Les points d'arrivée sont ceux de l'atelier, y compris après permutation.
	const FString& PeupleSol=Niveau<0.f?FactionMoins:FactionPlus;
	const float Intensite=FMath::Abs(Niveau);
	const bool Forge=PeupleSol==TEXT("Feu"), Glace=PeupleSol==TEXT("Glace");
	const FColor Terre=Forge?FColor(80,53,47):Glace?FColor(95,122,148):
		PeupleSol==TEXT("Eau")?FColor(78,101,83):PeupleSol==TEXT("Sève")?FColor(108,123,60):
		PeupleSol==TEXT("Vent")?FColor(191,132,77):FColor(155,124,110);
	FVector2D Arrivees[7];
	const bool FoireGivree=Id==TEXT("MAR");
 const int NbVoies=FMath::Clamp(FMath::CeilToInt(Intensite),0,7);
	for(int V=0;V<NbVoies;++V)Arrivees[V]=MzSilhouettes::Implantation(PeupleSol,V+1,Id);
	// Préparer les deux lacets une seule fois par reconstruction.
    const int32 RangLoges=FMath::Abs(FMath::RoundToInt(Niveau));
    const float Loges=FoireGivree && RangLoges>=1 && RangLoges<=3 ?FMath::SmoothStep(0.f,1.f,Intensite)*(1.f-FMath::SmoothStep(3.f,4.f,Intensite)):0.f;
    FVector2D Lacets[2][16];
    if(Loges>0.f){
        for(int32 Cote=0;Cote<2;++Cote)for(int32 J=0;J<=15;++J)
            Lacets[Cote][J]=Arrivees[0]+FVector2D(MzPisteLoges(Cote?1:-1,15.8+4.65*RangLoges,J*2.));
    }
    const uint8 AlphaNiveau = uint8(FMath::Clamp((Niveau + 7.f) / 14.f, 0.f, 1.f) * 255.f); // le materiau lit le niveau dans l'alpha
	for (int32 s = 0; s < NS; s++)
	{
		const int32 q = Pixels[s], i = q % NF, j = q / NF;
		float Zs = Anneau[s] ? 0.f : HQ(i, j);
		const float Cr = (Crateres.Num() && !Anneau[s]) ? CreuxLaser(PosXY[s].X, PosXY[s].Y) : 0.f;   // crateres du fusil laser
		Zs -= Cr;
		if (Creux.Num() && Creux[s] && Zs < SolCath + 1.5f) Zs = SolCath - 22.f; // sous les cryptes, cache par le socle
		Pos[s] = FVector(PosXY[s].X * 100.f, PosXY[s].Y * 100.f, Zs * 100.f);
		FVector Pente(HQ(i - 1, j) - HQ(i + 1, j), HQ(i, j - 1) - HQ(i, j + 1), 2 * PasF);
		if (Cr != 0.f) { const FVector2D& Pc = PosXY[s]; Pente.X += CreuxLaser(Pc.X + PasF, Pc.Y) - CreuxLaser(Pc.X - PasF, Pc.Y); Pente.Y += CreuxLaser(Pc.X, Pc.Y + PasF) - CreuxLaser(Pc.X, Pc.Y - PasF); }
		Nor[s] = Pente.GetSafeNormal();
		const int32 ci = FMath::Min(i / Sub, N - 2), cj = FMath::Min(j / Sub, N - 2); const float fu = float(i - ci * Sub) / Sub, fv = float(j - cj * Sub) / Sub;
		float R = 0, G = 0, Bl = 0;
		for (int32 c = 0; c < 4; c++)
		{
			const int32 p = (cj + (c >> 1)) * N + ci + (c & 1); const float w = ((c & 1) ? fu : 1 - fu) * ((c >> 1) ? fv : 1 - fv);
			const FColor& a = C[A][p]; const FColor& b = C[B][p];
			R += w * FMath::Lerp<float>(a.R, b.R, K); G += w * FMath::Lerp<float>(a.G, b.G, K); Bl += w * FMath::Lerp<float>(a.B, b.B, K);
		}
		if (NbVoies && !Anneau[s] && FMath::Abs(PosXY[s].X-PlacePeuple.X)<33. && FMath::Abs(PosXY[s].Y-PlacePeuple.Y)<70.)
		{
			const FVector2D Piste(PosXY[s].X-PlacePeuple.X,PosXY[s].Y-PlacePeuple.Y);
			const double Grain=FMath::Sin(Piste.X*2.17+Piste.Y*.73)*FMath::Cos(Piste.Y*1.77);
			float Trace=0.f,Suie=0.f;
   if(Piste.Y<-26.){
    const double D=-Piste.Y;
    const double Ecart=FMath::Abs(Piste.X-RouteVillage(D))+.27*Grain;
    const double Portee=35.+4.5*Intensite;
    Trace=float(FMath::Min(1.f,Intensite)*(1.-FMath::SmoothStep(Portee-8.,Portee,D))
      *(1.-FMath::SmoothStep(1.1,3.4,Ecart)));
   }
			for(int V=0;V<NbVoies;++V){
				const FVector2D D=V==0?FVector2D(0,-29):V==1||V==2?Arrivees[0]:FVector2D(0,-3);
				const FVector2D E=V==0?FVector2D(0,-3):Arrivees[V], DE=E-D;
				const double T=FMath::Clamp(FVector2D::DotProduct(Piste-D,DE)/FMath::Max(1.,DE.SizeSquared()),0.,1.);
				const float Distance=float((Piste-D-DE*T).Size()+.39*Grain);
				const float Force=FMath::SmoothStep(0.f,1.f,Intensite-V);
				Trace=FMath::Max(Trace,Force*(1.f-FMath::SmoothStep(1.15f,3.25f,Distance)));
				const float Rayon=V==0||V==2?3.f:6.f;
				Suie=FMath::Max(Suie,Force*(1.f-FMath::SmoothStep(Rayon*.52f,Rayon+2.4f,float((Piste-Arrivees[V]).Size()+Grain))));
			}
			float Poids=.83f*FMath::Max(Trace,Suie);
   float Ton=(1.f+.13f*float(Grain))*(1.f-Suie*(Forge?.56f:.28f));
   FColor SolRoute=Terre;
   if(FoireGivree){
    // La bifurcation se détache avant les deux étals. Son coude rejoint le pied du guet.
    float VersGuet=0.f;
    if(NbVoies>=3 && Piste.Y < -9.){
        const FVector2D DepartGuet=Arrivees[2]+FVector2D(Glace?-6.2:6.2,-9.25);
        const FVector2D Coude(DepartGuet.X,-23.9);
        const FVector2D Bifurcation(0.,-25.8);
        auto DistanceVoie=[&](FVector2D Debut,FVector2D Fin){
            const FVector2D AxeVoie=Fin-Debut;
            const double Avance=FMath::Clamp(FVector2D::DotProduct(Piste-Debut,AxeVoie)/FMath::Max(.001,AxeVoie.SizeSquared()),0.,1.);
            return (Piste-Debut-AxeVoie*Avance).Size();
        };
        const double Ecart=FMath::Min(DistanceVoie(Bifurcation,Coude),DistanceVoie(Coude,DepartGuet+FVector2D(0.,4.)));
        VersGuet=FMath::SmoothStep(2.f,3.f,Intensite)*float(1.-FMath::SmoothStep(.68,2.04,Ecart+.18*Grain));
        Trace=FMath::Max(Trace,VersGuet);
    }
    float CheminLoge=0.f;
    if(Loges>0.f && FMath::Abs(Piste.X)<15. && Piste.Y>1. && Piste.Y<28.){
        const int32 Cote=Piste.X>0.?1:0;
        double Dist2=16.;
        for(int32 J=1;J<=15;++J){
            const FVector2D Delta=Lacets[Cote][J]-Lacets[Cote][J-1],Depuis=Piste-Lacets[Cote][J-1];
            const double U=FMath::Clamp(FVector2D::DotProduct(Depuis,Delta)/FMath::Max(.001,Delta.SizeSquared()),0.,1.);
            Dist2=FMath::Min(Dist2,(Depuis-Delta*U).SizeSquared());
        }
        CheminLoge=Loges*float(1.-FMath::SmoothStep(.62,1.85,FMath::Sqrt(Dist2)+.14*Grain));
        Trace=FMath::Max(Trace,CheminLoge);
    }
    // Le terrassement de la foire recouvre les anciennes strates rocheuses.
    // Garder les crevasses des versants et les impacts de laser intacts.
    const double Bord=FMath::Max(FMath::Abs(Piste.X)/33.,FMath::Abs(Piste.Y)/43.);
    const float Couche=FMath::Min(1.f,Intensite)*float(FMath::SmoothStep(.72,.94,Nor[s].Z)
     *(1.-FMath::SmoothStep(.73,1.,Bord)));
    // Des stries de vent restent visibles au-delà de la neige piétinée.
    const float Ride=float(10.*FMath::Sin(Piste.X*.52+Piste.Y*.19)+6.*Grain);
    const float Passage=FMath::Max(Trace,Suie);
    const float Tassage=FMath::SmoothStep(2.f,6.f,Intensite);
    const float Poudre=Couche*(Glace?FMath::Lerp(.39f+.46f*Passage,.87f,Tassage):.79f+.08f*Passage);
    R=FMath::Lerp(R,Glace?173.f-19.f*Tassage+Ride:169.f+Ride,Poudre);
    G=FMath::Lerp(G,Glace?196.f-14.f*Tassage+Ride:177.f+Ride,Poudre);
    Bl=FMath::Lerp(Bl,Glace?218.f-15.f*Tassage+Ride:187.f+Ride,Poudre);
    // Deux sillons du traîneau convergent vers la passerelle du marché.
    const double Axe=FMath::Abs(Piste.X-RouteVillage(FMath::Max(26.,-Piste.Y)));
    const double Sillon=1.-FMath::SmoothStep(.14,1.02,FMath::Abs(Axe-1.24));
    const float Patins=Trace*float(Sillon*FMath::SmoothStep(19.,28.,-Piste.Y));
    SolRoute=Forge?FColor(123,95,79):FColor(85,121,143);
    Ton=(1.f-.32f*CheminLoge-.37f*VersGuet)*(1.f+.082f*float(Grain))*(1.f-.16f*Suie-.19f*Patins);
    Poids=.85f*FMath::Max(Trace,.74f*Suie);
   }
   R=FMath::Lerp(R,SolRoute.R*Ton,Poids);
   G=FMath::Lerp(G,SolRoute.G*Ton,Poids);
   Bl=FMath::Lerp(Bl,SolRoute.B*Ton,Poids);
		}
		if (FoireGivree && !Anneau[s] && Nor[s].Z<.72 && (PosXY[s]-Sommet).SizeSquared()<14400.) {
            // La neige ne tient que sur les replats de la cuvette.
            const float Face=float(1.-FMath::SmoothStep(.32,.72,Nor[s].Z));
            R=FMath::Lerp(R,29.f,Face);
            G=FMath::Lerp(G,35.f,Face);
            Bl=FMath::Lerp(Bl,44.f,Face);
        }
        if (Cr > 0.f) { const float f = 1.f - 0.82f * FMath::Clamp(Cr / 1.2f, 0.f, 1.f); R *= f; G *= f; Bl *= f; }
		if (Crateres.Num() && !Anneau[s])
		{	// anneau brule autour du bourrelet, strie de trainees rayonnantes
			float Br = 0.f;
			for (const FVector4& Q : Crateres)
			{
				const float dx = PosXY[s].X - float(Q.X), dy = PosXY[s].Y - float(Q.Y), d = FMath::Sqrt(dx * dx + dy * dy) / float(Q.Z);
				if (d > 1.3f && d < 2.6f) { const float Raie = FMath::Pow(FMath::Abs(FMath::Sin(FMath::Atan2(dy, dx) * 5.5f + float(Q.X))), 4.f); Br = FMath::Max(Br, (1.f - FMath::Abs(d - 1.95f) / 0.65f) * (0.45f + 0.55f * Raie)); }
			}
			if (Br > 0.f) { const float f = 1.f - 0.7f * FMath::Clamp(Br, 0.f, 1.f); R *= f; G *= f; Bl *= f; }
		}
		if (Cr < 0.f) { const float f = 1.f + 0.45f * FMath::Clamp(-Cr / 0.8f, 0.f, 1.f); R = FMath::Min(R * f, 255.f); G = FMath::Min(G * f, 255.f); Bl = FMath::Min(Bl * f, 255.f); }   // terre fraiche rejetee, plus claire   // sol noirci au fond du cratere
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
			if (Bouches.Num() && EstTrou((PosXY[a] + PosXY[b] + PosXY[c] + PosXY[d]) * 0.25f)) continue; // le relief s'ouvre a la bouche des grottes
			Tri.Append({ a, c, b, b, c, d });
		}
		Sol->CreateMeshSection(0, Pos, Tri, Nor, UV, Col, Tan, false);
	}
	else Sol->UpdateMeshSection(0, Pos, Nor, UV, Col, Tan);
	if(PhaseGivrecloche(NiveauConstruit)!=PhaseGivrecloche(Niveau))
	{
		TInlineComponentArray<UProceduralMeshComponent*> PiecesNef;
		GetComponents(PiecesNef);
		for(UProceduralMeshComponent* Nef : PiecesNef)
			if(Nef->ComponentHasTag(TEXT("NefGivrecloche"))) HabillerGivrecloche(Nef,Niveau);
	}
	if (AuroreDyn) AuroreDyn->SetScalarParameterValue(TEXT("Force"), .53f * FMath::Clamp((Niveau - 1.5f) / 5.5f, 0.f, 1.f));
	if (AuroreComp) AuroreComp->SetVisibility(Niveau > 1.5f);
	if (BoisDyn) { BoisDyn->SetScalarParameterValue(TEXT("Cendre"), FMath::Clamp((-Niveau - 0.5f) / 6.f, 0.f, 1.f)); BoisDyn->SetScalarParameterValue(TEXT("Givre"), FMath::Clamp((Niveau - 0.5f) / 6.f, 0.f, 1.f)); }
	if (VitrailDyn) VitrailDyn->SetScalarParameterValue(TEXT("Casse"), FMath::Lerp(0.9f, 0.12f, FMath::Clamp((Niveau + 7.f) / 14.f, 0.f, 1.f)));
	// rais des vitraux : presque rien a 0, colonnes de lumiere doree et bleue a +7, lueur rouge sourde a -7
	{
		const float kp = FMath::Clamp(Niveau / 7.f, 0.f, 1.f), km = FMath::Clamp(-Niveau / 7.f, 0.f, 1.f);
		for (int32 i = 0; i < Rais.Num(); i++) if (Rais[i])
		{
			const float f = Niveau >= 0.f ? 0.03f + FMath::Pow(kp, 1.3f) : 0.03f + 0.22f * km;
			Rais[i]->SetLightColor(Niveau >= 0.f ? RaisCoul[i] : FMath::Lerp(RaisCoul[i], FLinearColor(1.f, 0.12f, 0.05f), FMath::Min(1.f, km * 2.f)));
			Rais[i]->SetIntensity(90000.f * f); Rais[i]->SetVisibility(f > 0.035f);
		}
	}
	// lumieres des cryptes et des grottes : les grottes sont noires a -7, lumineuses a +7
	{
		const float kl = FMath::Clamp((Niveau + 7.f) / 14.f, 0.f, 1.f);
		for (int32 i = 0; i < Lumieres.Num(); i++) if (Lumieres[i])
		{
			const uint8 G = LumGrotte[i]; const float f = G == 1 ? FMath::Lerp(0.12f, 1.6f, kl) : G == 2 ? FMath::Lerp(1.7f, 0.12f, kl) : G == 3 ? 1.6f * kl * kl : FMath::Lerp(0.6f, 1.2f, kl);
			Lumieres[i]->SetIntensity(LumBase[i] * f); Lumieres[i]->SetVisibility(f > 0.02f);
		}
	}
	for (int32 e = 0; e < Etals.Num(); e++)
	{
		Etals[e]->SetWorldLocation(FVector(EtalsXY[e].X * 100.f, EtalsXY[e].Y * 100.f, (Hauteur(EtalsXY[e].X, EtalsXY[e].Y) + EtalsDz[e] + (EtalsToujours[e] ? 0.f : -1.4f * FMath::Clamp((-2.f - Niveau) / 2.f, 0.f, 1.f))) * 100.f)); // aux niveaux bas les etals sont a demi pris dans la glace
		
	}
	MzSilhouettes::Dessiner(*this, Sol, bPremier);
	NiveauConstruit = Niveau;
}
void AMzZone::Tick(float Dt)
{
	Super::Tick(Dt);
	MzSilhouettes::AnimerFaune(*this,TempsPose>=0.?TempsPose:GetWorld()->GetTimeSeconds());
	if (N == 0) return;
	if (FeuFollet) AnimerFeuFollet(Dt);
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

// Décalques de neige uniquement. Conserver Hauteur pour la marche.
// Les deux triangles du relief sont (a,c,b) et (b,c,d).
double AMzZone::HauteurSurface(double X, double Y) const
{
 const auto* Section=Sol?Sol->GetProcMeshSection(0):nullptr;
 if(!Section||NF<2||PasF<=0.f)return Hauteur(X,Y);
 const double U=(X-X0)/PasF,V=(Y-Z0)/PasF;
 const int32 I=FMath::FloorToInt(U),J=FMath::FloorToInt(V);
 if(I<0||J<0||I>=NF-1||J>=NF-1||!Grille.IsValidIndex((J+1)*NF+I+1))return Hauteur(X,Y);
 const auto& Sommets=Section->ProcVertexBuffer;
 const int32 Q=J*NF+I;
 const int32 A=Grille[Q],B=Grille[Q+1],IndiceC=Grille[Q+NF],D=Grille[Q+NF+1];
 if(!Sommets.IsValidIndex(A)||!Sommets.IsValidIndex(B)||!Sommets.IsValidIndex(IndiceC)||!Sommets.IsValidIndex(D))return Hauteur(X,Y);
 const double Fx=U-I,Fy=V-J;
 if(Fx+Fy<=1.)return .01*((1.-Fx-Fy)*Sommets[A].Position.Z+Fx*Sommets[B].Position.Z+Fy*Sommets[IndiceC].Position.Z);
 return .01*((Fx+Fy-1.)*Sommets[D].Position.Z+(1.-Fy)*Sommets[B].Position.Z+(1.-Fx)*Sommets[IndiceC].Position.Z);
}

float AMzZone::Hauteur(float X, float Z) const
{
	if (N == 0) return 0;
	int32 A, B; float K; Echantillons(Niveau, A, B, K);
	const float u = FMath::Clamp((X - X0) / Pas, 0.f, N - 1.001f), v = FMath::Clamp((Z - Z0) / Pas, 0.f, N - 1.001f);
	const int32 i = int32(u), j = int32(v); const float fu = u - i, fv = v - j;
	auto HP = [&](int32 a, int32 b) { const int32 p = b * N + a; return FMath::Lerp(H[A][p], H[B][p], K); };
	const float Hh = FMath::Lerp(FMath::Lerp(HP(i, j), HP(i + 1, j), fu), FMath::Lerp(HP(i, j + 1), HP(i + 1, j + 1), fu), fv);
	return Crateres.Num() ? Hh - CreuxLaser(X, Z) : Hh;
}

// Crateres du fusil laser d'Arnaud : une cuvette lisse par tir, retiree du relief (maillage et hauteur du marcheur).
float AMzZone::CreuxLaser(float X, float Z) const
{
	float S = 0;
	for (const FVector4& Cr : Crateres)
	{
		const float dx = float(Cr.X) - X, dz = float(Cr.Y) - Z, r = float(Cr.Z), d2 = dx * dx + dz * dz;
		if (d2 < r * r) { const float k = 1.f - d2 / (r * r); S += float(Cr.W) * k * k; }
		else if (d2 < r * r * 2.25f) { const float e = (FMath::Sqrt(d2) - r) / (0.5f * r); S -= float(Cr.W) * 0.34f * FMath::Sin(PI * e); }   // bourrelet de terre rejetee autour
	}
	return FMath::Clamp(S, -1.5f, 6.f);
}
bool AMzZone::Creuser(float Xm, float Zm, float RayonM, float ProfM)
{
	if (N == 0 || !Contient(Xm, Zm)) return false;
	const float Ici = Hauteur(Xm, Zm);
	if (SolIgnore(Xm, Zm, Ici) || SousTerre(Xm, Zm, Ici)) return false;
	float Dist = 0; PlusProche(FVector2D(Xm, Zm), Dist); if (Dist < RayonM + 6.f) return false;   // pas au bord de la zone
	if (CreuxLaser(Xm, Zm) >= 5.9f) return false;
	if (Crateres.Num() >= 16) Crateres.RemoveAt(0);
	Crateres.Add(FVector4(Xm, Zm, RayonM, ProfM));
	Reconstruire(false);
	return true;
}

FMzAmbiance AMzZone::Ambiance() const { int32 A, B; float K; Echantillons(Niveau, A, B, K); return FMzAmbiance::Melange(Amb[A], Amb[B], K); }

FString AMzZone::FactionActive() const
{
	return Lz::Alignement(PalierVisible(),FactionMoins,FactionPlus);
}

FString AMzZone::TextePalier() const
{
	if (Paliers.Num() < 5) return FString();
	const int32 L = PalierVisible();
	return Paliers[L <= -6 ? 0 : L < 0 ? 1 : L == 0 ? 2 : L <= 5 ? 3 : 4];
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
		// collision de la ruine : maillage invisible a part (sols, murs, piles, marches, eboulis), le marcheur s'y appuie
		UProceduralMeshComponent* KC = NewObject<UProceduralMeshComponent>(this); KC->SetupAttachment(RootComponent);
		KC->bUseAsyncCooking = false; KC->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName); KC->SetVisibility(false); KC->SetHiddenInGame(true); KC->SetCastShadow(false);
		KC->RegisterComponent(); KC->SetWorldLocationAndRotation(FVector(Ce.X, Ce.Y, SolCath) * 100.f, FRotator(0, AzFacade + 180.f, 0)); KC->SetWorldScale3D(FVector(1.5f));
		FMzRuine Info;
		MzConstruireCathedrale(K, KC, Info);
		K->ComponentTags.Add(TEXT("NefGivrecloche"));
		HabillerGivrecloche(K,Niveau);
		if (FParse::Param(FCommandLine::Get(), TEXT("MzVoirKC"))) { KC->SetVisibility(true); KC->SetHiddenInGame(false); K->SetVisibility(false); if (UMaterialInterface* Mv = Matiere(TEXT("M_MzLanterne"))) KC->SetMaterial(0, Mv); } // depannage : on voit la collision a la place de la ruine
		{ FString Sd; if (FParse::Value(FCommandLine::Get(), TEXT("MzSonde="), Sd)) // depannage : carte des hauteurs de la collision (x0_y0_x1_y1_pas, repere local)
		{
			TArray<FString> Pa; Sd.ParseIntoArray(Pa, TEXT("_")); const float x0 = FCString::Atof(*Pa[0]), y0 = FCString::Atof(*Pa[1]), x1 = FCString::Atof(*Pa[2]), y1 = FCString::Atof(*Pa[3]), st = FCString::Atof(*Pa[4]);
			const FTransform Tk = KC->GetComponentTransform();
			for (float y = y1; y >= y0 - 0.01f; y -= st) { FString Li = FString::Printf(TEXT("MzSonde y %6.1f :"), y); for (float x = x0; x <= x1 + 0.01f; x += st) { FHitResult Hs; const FVector A = Tk.TransformPosition(FVector(x, y, 6.f) * 100.f), Bz = Tk.TransformPosition(FVector(x, y, -1.f) * 100.f);
				if (KC->LineTraceComponent(Hs, A, Bz, FCollisionQueryParams(SCENE_QUERY_STAT(MzSonde), true))) Li += FString::Printf(TEXT(" %4.1f"), Tk.InverseTransformPosition(Hs.ImpactPoint).Z / 100.f); else Li += TEXT("   . "); } UE_LOG(LogTemp, Display, TEXT("%s"), *Li); }
		} }
		{ FString Dp; if (FParse::Value(FCommandLine::Get(), TEXT("MzDump="), Dp)) // depannage : boites de collision autour d'un point local x_y_rayon
		{
			UE_LOG(LogTemp, Display, TEXT("MzDump noms : zone %s, K=%s KC=%s"), *GetName(), *K->GetName(), *KC->GetName());
			TArray<FString> Pa; Dp.ParseIntoArray(Pa, TEXT("_")); FVector2D Q(FCString::Atof(*Pa[0]), FCString::Atof(*Pa[1])); const float R = Pa.Num() > 2 ? FCString::Atof(*Pa[2]) : 2.f;
			if (Pa.Num() > 3) { const FVector Lw = KC->GetComponentTransform().InverseTransformPosition(FVector(Q.X, Q.Y, FCString::Atof(*Pa[3])) * 100.f) / 100.f; UE_LOG(LogTemp, Display, TEXT("MzDump monde -> local (%.2f %.2f %.2f) ; local -> monde de (%.2f %.2f 0) = %s"), Lw.X, Lw.Y, Lw.Z, Q.X, Q.Y, *LocalVersMonde(FVector(Q.X, Q.Y, 0)).ToString()); Q = FVector2D(Lw); }
			if (const FProcMeshSection* Se = KC->GetProcMeshSection(0)) for (int32 t = 0; t + 2 < Se->ProcIndexBuffer.Num(); t += 3)
			{
				const FVector A = Se->ProcVertexBuffer[Se->ProcIndexBuffer[t]].Position / 100.f, B2 = Se->ProcVertexBuffer[Se->ProcIndexBuffer[t + 1]].Position / 100.f, C2 = Se->ProcVertexBuffer[Se->ProcIndexBuffer[t + 2]].Position / 100.f;
				FBox Bx(ForceInit); Bx += A; Bx += B2; Bx += C2; if (Bx.Max.X > Q.X - R && Bx.Min.X < Q.X + R && Bx.Max.Y > Q.Y - R && Bx.Min.Y < Q.Y + R && Bx.Min.Z < 6.f)
					UE_LOG(LogTemp, Display, TEXT("MzDump tri %d : (%.2f %.2f %.2f) (%.2f %.2f %.2f) (%.2f %.2f %.2f)"), t / 3, A.X, A.Y, A.Z, B2.X, B2.Y, B2.Z, C2.X, C2.Y, C2.Z);
			}
		} }
		if (UMaterialInterface* Go = Matiere(TEXT("MI_MzGothique"))) K->SetMaterial(0, Go); else if (Pierre) K->SetMaterial(0, Pierre);   // vrai gres taille (Poly Haven)
		// Une source diffuse sous un treuil sur deux pour les deux lanternes du treuil.
		for(int32 TraveeFeu:{1,3,5}){
			auto* FeuNef=NewObject<UPointLightComponent>(this);
			FeuNef->SetupAttachment(RootComponent);
			FeuNef->SetMobility(EComponentMobility::Movable);
			FeuNef->SetRelativeLocation(RootComponent->GetComponentTransform().InverseTransformPosition(LocalVersMonde(FVector(-27.5+5.5*TraveeFeu,0,TraveeFeu==5?5.95:4.76))*100.));
			FeuNef->SetIntensityUnits(ELightUnits::Candelas);
			FeuNef->SetIntensity(TraveeFeu==5?46.f:81.f);
			FeuNef->SetLightColor(FLinearColor(1.f,.49f,.19f));
			FeuNef->SetSourceRadius(90.f);
			FeuNef->SetAttenuationRadius(1340.f);
			FeuNef->SetMaxDrawDistance(7600.f);
			FeuNef->SetCastShadows(false);
			FeuNef->RegisterComponent();
		}
		// Reflets des verres du Chapitre sur les consoles du chœur.
		for(int32 RiveRose:{-1,1}){
			auto* RefletRose=NewObject<UPointLightComponent>(this);
			RefletRose->SetupAttachment(RootComponent);
			RefletRose->SetMobility(EComponentMobility::Movable);
			RefletRose->SetRelativeLocation(RootComponent->GetComponentTransform().InverseTransformPosition(LocalVersMonde(FVector(36.9,RiveRose*3.12,10.15))*100.));
			RefletRose->SetIntensityUnits(ELightUnits::Candelas);
			RefletRose->SetIntensity(43.f);
			RefletRose->SetLightColor(RiveRose<0?FLinearColor(.22f,.62f,1.f):FLinearColor(1.f,.51f,.19f));
			RefletRose->SetSourceRadius(83.f);
			RefletRose->SetAttenuationRadius(695.f);
			RefletRose->SetMaxDrawDistance(13500.f);
			RefletRose->SetCastShadows(false);
			RefletRose->RegisterComponent();
		}
		// rais de lumiere : un projecteur par vitrail de la nef, sans ombre, qui eclaire la brume volumetrique
		{
			const FLinearColor Teintes[] = { FLinearColor(1.f, 0.6f, 0.18f), FLinearColor(0.22f, 0.42f, 1.f), FLinearColor(1.f, 0.32f, 0.42f), FLinearColor(1.f, 0.82f, 0.5f) };
			for (int32 v = 0; v < Info.Vitraux.Num(); v++)
			{
				const bool bRo = v == Info.Vitraux.Num() - 1; const FVector P = LocalVersMonde(Info.Vitraux[v]), D = (LocalVersMonde(Info.Vitraux[v] + Info.VitrauxN[v] + FVector(0, 0, bRo ? -0.55f : -2.6f)) - P).GetSafeNormal();
				USpotLightComponent* L = NewObject<USpotLightComponent>(this); L->SetupAttachment(RootComponent); L->RegisterComponent(); L->SetMobility(EComponentMobility::Movable);
				L->SetWorldLocation(P * 100.f); L->SetWorldRotation(D.Rotation()); L->SetIntensityUnits(ELightUnits::Candelas);
				const bool bRose = v == Info.Vitraux.Num() - 1;
				L->SetInnerConeAngle(bRose ? 10.f : 5.f); L->SetOuterConeAngle(bRose ? 22.f : 13.f); L->SetAttenuationRadius(5200.f); L->SetSourceRadius(bRose ? 300.f : 120.f);
				L->SetCastShadows(false); L->SetVolumetricScatteringIntensity(2.f); L->SetAttenuationRadius(6500.f);
				Rais.Add(L); RaisCoul.Add(bRose ? FLinearColor(1.f, 0.7f, 0.85f) : Teintes[v % 4]);
			}
			// les rais visibles : un prisme additif (M_MzRai) du vitrail jusqu'au sol, en repere local puis vers le monde
			if (UMaterialInterface* Mr = Matiere(TEXT("M_MzRai")))
			{
				TArray<FVector> Pr, Nr2; TArray<int32> Tr2; TArray<FVector2D> Ur; TArray<FColor> Cr;
				for (int32 v = 0; v < Info.Vitraux.Num(); v++)
				{
					const bool bRose = v == Info.Vitraux.Num() - 1;
					const FVector O = Info.Vitraux[v], Nn = Info.VitrauxN[v], D = Nn + FVector(0, 0, bRose ? -0.55f : -2.6f);
					const float t = (O.Z - 0.5f) / -D.Z; const FVector Fin = O + D * t;
					const FVector Ua = FVector::CrossProduct(FVector(0, 0, 1), Nn).GetSafeNormal(), Va = FVector::CrossProduct(D.GetSafeNormal(), Ua).GetSafeNormal();
					const float w = bRose ? 3.2f : 1.4f, h = bRose ? 3.2f : 3.2f;
					const FVector Co[4] = { Ua * w + Va * h, -Ua * w + Va * h, -Ua * w - Va * h, Ua * w - Va * h };
					const FColor Ct = (bRose ? FLinearColor(1.f, 0.7f, 0.85f) : RaisCoul[v]).ToFColor(false);
					for (int32 f = 0; f < 4; f++)
					{
						const int32 b = Pr.Num(); const FVector A0 = Co[f], A1 = Co[(f + 1) % 4];
						Pr.Add(LocalVersMonde(O + A0) * 100.f); Pr.Add(LocalVersMonde(O + A1) * 100.f); Pr.Add(LocalVersMonde(Fin + A0 * 1.25f) * 100.f); Pr.Add(LocalVersMonde(Fin + A1 * 1.25f) * 100.f);
						Ur.Add(FVector2D(0, 0)); Ur.Add(FVector2D(1, 0)); Ur.Add(FVector2D(0, 1)); Ur.Add(FVector2D(1, 1));
						for (int32 k = 0; k < 4; k++) { Nr2.Add(FVector(0, 0, 1)); Cr.Add(Ct); }
						Tr2.Append({ b, b + 2, b + 1, b + 1, b + 2, b + 3 });
					}
				}
				UProceduralMeshComponent* RV = NewObject<UProceduralMeshComponent>(this); RV->SetupAttachment(RootComponent); RV->RegisterComponent(); RV->SetWorldLocation(FVector::ZeroVector); RV->SetWorldRotation(FRotator::ZeroRotator);
				RV->CreateMeshSection(0, Pr, Tr2, Nr2, Ur, Cr, TArray<FProcMeshTangent>(), false);
				RV->SetMaterial(0, Mr); RV->SetCastShadow(false); RV->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			}
		}
		if (UMaterialInterface* V = Matiere(TEXT("M_MzVitrail"))) { K->SetMaterial(1, V); VitrailDyn = K->CreateDynamicMaterialInstance(1, V); } else if (Lanterne) K->SetMaterial(1, Lanterne);
		if (Lanterne) K->SetMaterial(2, Lanterne);
		if (UMaterialInterface* MS = Matiere(TEXT("M_MzSol")))
		{
			for(int32 SectionNef : {3,4,6}) K->SetMaterial(SectionNef,MS);
			for(int32 SectionNef=8;SectionNef<20;++SectionNef) K->SetMaterial(SectionNef,MS);
		}
		if (Lanterne) for(int32 SectionNef : {5,7}) K->SetMaterial(SectionNef,Lanterne);
		for (const FVector& P : Info.Braseros) AjouterLumiere(LocalVersMonde(P), FLinearColor(1.f, 0.48f, 0.16f), 45.f, 17.f, false);
		for (const FVector& P : Info.Lueurs) AjouterLumiere(LocalVersMonde(P), FLinearColor(1.f, 0.55f, 0.25f), 5.f, 12.f, false);
	}
	// Grottes : galerie de glace depuis le versant sud, salle de la cloche sous le sommet, sortie au nord
	if (Grotte.Num() > 1)
	{
		auto Comp = [this](bool bCol) { UProceduralMeshComponent* G = NewObject<UProceduralMeshComponent>(this); G->SetupAttachment(RootComponent); G->bUseAsyncCooking = false;
			if (bCol) { G->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName); G->SetVisibility(false); G->SetHiddenInGame(true); G->SetCastShadow(false); } else G->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			G->RegisterComponent(); G->SetWorldLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator); return G; };
		UProceduralMeshComponent* G = Comp(false); UProceduralMeshComponent* GC = Comp(true);
		TArray<FVector> Froides, Chaudes; MzConstruireGrotte(G, GC, Grotte, Froides, Chaudes);
		if (UMaterialInterface* MS = Matiere(TEXT("M_MzSol"))) G->SetMaterial(0, MS);
		if (UMaterialInterface* Gi = Matiere(TEXT("M_MzGivre"))) G->SetMaterial(1, Gi);
		for (const FVector& P : Froides) AjouterLumiere(P, FLinearColor(0.35f, 0.75f, 1.f), 30.f, 24.f, true);
		for (const FVector& P : Chaudes) AjouterLumiere(P, FLinearColor(0.9f, 0.75f, 0.55f), 22.f, 34.f, true);
	}
	// Bronze disloqué dans la faille, au-dessous de la crête.
	{
		UProceduralMeshComponent* Cl = NewObject<UProceduralMeshComponent>(this); Cl->SetupAttachment(RootComponent); Cl->RegisterComponent();
		Cl->bUseAsyncCooking = false; Cl->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName); // le bronze enfoui arrete le marcheur dans la salle de la grotte
		// Les éboulis suivent la cloche. Ne les poser que sur le terrain commun aux cinq grilles.
        MzConstruireCloche(Cl,78.f,[this](const FVector& Local){
            float Bas=10000.f;
            const FVector Offset=FVector((Sommet-Coeur).GetSafeNormal(),0.).Rotation().RotateVector(Local);
            for(int32 Palier=0;Palier<5;++Palier){
                const float Reference=HauteurPalier(Palier,Sommet.X,Sommet.Y);
                Bas=FMath::Min(Bas,float(HauteurPalier(Palier,Sommet.X+Offset.X,Sommet.Y+Offset.Y)-Reference));
            }
            return Bas;
        });
		UMaterialInterface* Metal=Matiere(TEXT("M_MzSol"));
        if(!Metal) Metal=Matiere(TEXT("M_MzBronze"));
        if(!Metal) Metal=Pierre;
        if(Metal){ Cl->SetMaterial(0,Metal); Cl->SetMaterial(3,Metal); }
		if (UMaterialInterface* Gi = Matiere(TEXT("M_MzGivre"))) Cl->SetMaterial(1, Gi);
		if (Pierre) Cl->SetMaterial(2, Pierre);
        // Même grain et mêmes strates que le massif, sans maçonnerie sur les éboulis.
        if (auto* Relief=Sol->GetMaterial(0)) {

            Cl->SetMaterial(2,Relief);
        }
		const FVector2D AxeChoc=(Sommet-Coeur).GetSafeNormal();
        Cl->SetRelativeRotation(FVector(AxeChoc,0).Rotation());
        Etals.Add(Cl); EtalsXY.Add(Sommet); EtalsDz.Add(-56.f); EtalsToujours.Add(1);
        // Deux nappes au ras des éboulis. Le brouillard suit les cinq reliefs.
        for(double Signe:{-1.,1.}){
            const FVector2D Site=Sommet-AxeChoc*(Signe>0.?65.:45.)+FVector2D(-AxeChoc.Y,AxeChoc.X)*(Signe*24.);
            auto* Nappe=NewObject<ULocalFogVolumeComponent>(this);
            Nappe->SetupAttachment(RootComponent);
            Nappe->SetRelativeScale3D(FVector(Signe>0.?5.:3.8));
            Nappe->SetRadialFogExtinction(.32f);Nappe->SetHeightFogExtinction(.52f);
            Nappe->SetFogPhaseG(.68f);Nappe->SetFogAlbedo(FLinearColor(.68f,.81f,.94f));
            Nappe->RegisterComponent();
            Etals.Add(Nappe);EtalsXY.Add(Site);EtalsDz.Add(1.f);EtalsToujours.Add(1);
        }
		// sommet (ajouts du livre) : l'abri tiede sous la levre de la cloche, le col derriere la cloche (poses sur le relief du niveau courant)
		const FVector2D AxS = (Sommet - Coeur).GetSafeNormal(), UrS(-AxS.Y, AxS.X);
		AbriMAR = Sommet + FVector2D(AxS * AbriAxe + UrS * AbriLat);
		// l'abri veut un replat : on descend sous la levre de la cloche jusqu'a la premiere pente douce (sinon les pierres pendent sur la falaise)
		{ float Pmin = 1e9f; for (float d = -AbriAxe; d <= 56.f; d += 2.f) for (float l = -16.f; l <= 16.f; l += 4.f)
		{
			const FVector2D Pa = Sommet - AxS * d + UrS * l; float Pmax = 0.f;
			for (const FVector2D& Dd : { AxS, UrS }) Pmax = FMath::Max(Pmax, FMath::Abs(Hauteur(Pa.X + Dd.X * 3.f, Pa.Y + Dd.Y * 3.f) - Hauteur(Pa.X - Dd.X * 3.f, Pa.Y - Dd.Y * 3.f)) / 6.f);
			if (Pmax + d * 0.004f < Pmin) { Pmin = Pmax + d * 0.004f; AbriMAR = Pa; }
		} UE_LOG(LogTemp, Display, TEXT("MozaPilote : abri a %.0f m du sommet, pente %.2f"), FVector2D::Distance(AbriMAR, Sommet), Pmin); } ColMAR = Sommet + UrS * 68.f;
		for (int32 q = 1; q <= 2; q++)
		{
			const FVector2D Ancre = q == 1 ? AbriMAR : ColMAR; const float H0 = Hauteur(Ancre.X, Ancre.Y);
			UProceduralMeshComponent* SV = NewObject<UProceduralMeshComponent>(this); SV->SetupAttachment(RootComponent); SV->RegisterComponent(); SV->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			UProceduralMeshComponent* SC = NewObject<UProceduralMeshComponent>(this); SC->SetupAttachment(RootComponent); SC->bUseAsyncCooking = false;
			SC->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName); SC->SetVisibility(false); SC->SetHiddenInGame(true); SC->SetCastShadow(false); SC->RegisterComponent();
			MzConstruireSommet(SV, SC, q, q == 1 ? (Sommet - AbriMAR) : UrS, [&](float x, float y) { return Hauteur(Ancre.X + x, Ancre.Y + y) - H0; });
			if (UMaterialInterface* MS = Matiere(TEXT("M_MzSol"))) SV->SetMaterial(0, MS);
			if (UMaterialInterface* Va = Matiere(TEXT("M_MzVapeur"))) SV->SetMaterial(1, Va);
			if (Lanterne) SV->SetMaterial(2, Lanterne);
			for (UProceduralMeshComponent* X : { SV, SC }) { Etals.Add(X); EtalsXY.Add(Ancre); EtalsDz.Add(0.f); EtalsToujours.Add(1); }
			if (q == 1) AjouterLumiere(FVector(Ancre, H0 + 1.2f), FLinearColor(1.f, 0.62f, 0.3f), 40.f, 14.f, 0);
		}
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
// ============================== Givrecloche : repere de la ruine, creux, grottes, lieux et parcours d'essai
static const float LACET_CATH = 355.f; // la facade regarde l'azimut 175

FVector AMzZone::LocalVersMonde(const FVector& L) const { return FVector(Coeur.X, Coeur.Y, SolCath) + FRotator(0, LACET_CATH, 0).RotateVector(L * 1.5f); }

FVector2D AMzZone::MondeVersLocal(const FVector2D& P) const
{
	const FVector V = FRotator(0, -LACET_CATH, 0).RotateVector(FVector(P.X - Coeur.X, P.Y - Coeur.Y, 0)) / 1.5f;
	return FVector2D(V.X, V.Y);
}

bool AMzZone::DansCreux(float X, float Z) const
{
	if (Id != TEXT("MAR")) return false;
	const FVector2D L = MondeVersLocal(FVector2D(X, Z));
	return L.X > -49.f && L.X < 59.f && FMath::Abs(L.Y) < 32.f;
}

float AMzZone::HBil(int32 k, const FVector2D& P) const
{
	const float u = FMath::Clamp((P.X - X0) / Pas, 0.f, N - 1.001f), v = FMath::Clamp((P.Y - Z0) / Pas, 0.f, N - 1.001f);
	const int32 i = int32(u), j = int32(v); const float fu = u - i, fv = v - j;
	auto HP = [&](int32 a, int32 b) { return H[k][b * N + a]; };
	return FMath::Lerp(FMath::Lerp(HP(i, j), HP(i + 1, j), fu), FMath::Lerp(HP(i, j + 1), HP(i + 1, j + 1), fu), fv);
}

bool AMzZone::EstTrou(const FVector2D& P) const
{
	for (const FBouche& Bo : Bouches)
	{
		const FVector2D D = P - Bo.P, Lt(-Bo.O.Y, Bo.O.X); const float s = FVector2D::DotProduct(D, Bo.O), l = FMath::Abs(FVector2D::DotProduct(D, Lt));
		if (s > -4.5f && s < 1.5f && l < Bo.Demi + 1.f) return true;
	}
	return false;
}

bool AMzZone::DansGrotte(float X, float Z, float Pied) const
{
	const FVector2D P(X, Z);
	for (int32 i = 0; i + 1 < Grotte.Num(); i++)
	{
		const FVector2D A = Grotte[i].P, AB = Grotte[i + 1].P - A; const float t0 = FVector2D::DotProduct(P - A, AB) / FMath::Max(AB.SizeSquared(), 1e-4), t = FMath::Clamp(t0, 0.f, 1.f);
		if ((i == 0 && t0 < 0.f) || (i + 2 == Grotte.Num() && t0 > 1.f)) continue; // au-dela des bouches : dehors, le relief redevient le sol
		const float d = FVector2D::Distance(P, A + AB * t); const FMzNoeudGrotte& n = Grotte[t < 0.5f ? i : i + 1];
		if (d < n.Demi + 5.f && Pied > n.Sol - 3.f && Pied < n.Sol + n.Haut + 2.f) return true;
	}
	return false;
}

bool AMzZone::SolIgnore(float X, float Z, float Pied) const
{
	if (Id != TEXT("MAR")) return false;
	const float T = Hauteur(X, Z);
	if (T < SolCath + 1.5f && DansCreux(X, Z)) return true;      // sous la ruine : les sols sont ceux de l'edifice et des cryptes
	if (T > Pied + 0.3f && DansGrotte(X, Z, Pied)) return true;  // dans une grotte (la montagne au-dessus de la tete) : on marche sur le sol de la grotte ; a la bouche, le relief reste le sol
	return false;
}

bool AMzZone::SousTerre(float X, float Z, float Pied) const
{
	if (Id != TEXT("MAR")) return false;
	return (DansCreux(X, Z) && Pied < SolCath - 1.5f) || (Hauteur(X, Z) > Pied + 2.f && DansGrotte(X, Z, Pied));
}

void AMzZone::AjouterLumiere(const FVector& PosM, const FLinearColor& Co, float Cd, float RayonM, uint8 Genre)
{
	UPointLightComponent* L = NewObject<UPointLightComponent>(this); L->SetupAttachment(RootComponent); L->SetMobility(EComponentMobility::Movable);
	L->SetIntensityUnits(ELightUnits::Candelas); L->SetIntensity(Cd); L->SetLightColor(Co); L->SetAttenuationRadius(RayonM * 100.f);
	L->SetCastShadows(false); L->SetSourceRadius(15.f); L->RegisterComponent(); L->SetWorldLocation(PosM * 100.f);
	Lumieres.Add(L); LumBase.Add(Cd); LumGrotte.Add(Genre);
}

void AMzZone::PreparerGrottes(const TArray<float>& Bord)
{
	const FVector2D S = Sommet; float Hs = 1e9f; for (int32 k = 0; k < 5; k++) Hs = FMath::Min(Hs, HBil(k, S));
	const float Hb = Hs - 52.f; // sol de la salle de la cloche : sa voute frole le bronze enfoui (la cloche descend a ~21 m sous le sol du sommet)
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : grottes, sommet par niveau %.0f %.0f %.0f %.0f %.0f"), HBil(0, S), HBil(1, S), HBil(2, S), HBil(3, S), HBil(4, S));
	auto Hmin = [&](const FVector2D& P) { float m = 1e9f; for (int32 k = 0; k < 5; k++) m = FMath::Min(m, HBil(k, P)); return m; };
	auto Hmax = [&](const FVector2D& P) { float m = -1e9f; for (int32 k = 0; k < 5; k++) m = FMath::Max(m, HBil(k, P)); return m; };
	auto BordEn = [&](const FVector2D& P) { const int32 i = FMath::Clamp(FMath::RoundToInt((P.X - X0) / Pas), 0, N - 1), j = FMath::Clamp(FMath::RoundToInt((P.Y - Z0) / Pas), 0, N - 1); return Bord[j * N + i]; };
	const FVector2D Ax = (S - Coeur).GetSafeNormal();
	struct FChoix { FVector2D P, O; float Sol = 0, Note = 1e9f; };
	// bouche : on part du sommet et on descend le versant jusqu'a la hauteur de la salle ; on garde la direction ou le versant change le moins d'un niveau a l'autre
	auto Chercher = [&](const FVector2D& Dir0)
	{
		FChoix Best;
		for (float a = -90.f; a <= 90.f; a += 15.f)
		{
			const FVector2D Dir = Dir0.GetRotated(a); float rLow = 0, hLow = 1e9f, rF = 0; bool bOk = false;
			for (float r = 40.f; r < 240.f; r += 2.5f)
			{
				const FVector2D P = S + Dir * r; if (!Contient(P.X, P.Y) || BordEn(P) < 0.6f) break;
				if (FVector2D::Distance(P, Coeur) < 130.f) continue; // pas dans les abords de la ruine
				const float hm = Hmin(P); if (hm < hLow) { hLow = hm; rLow = r; }
				if (hm <= Hb + 1.f) { bOk = true; rF = r; break; }
			}
			const float r = bOk ? rF : rLow; if (r <= 0) continue;
			const FVector2D P = S + Dir * r; const float Note = (Hmax(P) - Hmin(P)) + (bOk ? 0.f : 200.f) + 0.02f * r;
			if (Note < Best.Note) { Best.P = P; Best.O = Dir; Best.Sol = Hmin(P) - 0.3f; Best.Note = Note; }
		}
		return Best;
	};
	const FChoix Sud = Chercher(-Ax), Nord = Chercher(Ax);
	if (Sud.Note > 1e8f || Nord.Note > 1e8f) { UE_LOG(LogTemp, Warning, TEXT("MozaPilote : pas de place pour les grottes")); return; }
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : grottes, salle de la cloche a %.0f m (sommet %.0f), bouche sud a %.0f m (ecart %.1f), bouche nord a %.0f m (ecart %.1f)"), Hb, Hs, Sud.Sol, Sud.Note, Nord.Sol, Nord.Note);
	// chemin : bouche sud -> salle de glace -> salle de la cloche (sous le sommet) -> bouche nord
	Grotte.Reset(); int32 iFinA = 0;
	auto Ajoute = [&](const FVector2D& A, const FVector2D& Bp, float HA, float HB, bool bDebut)
	{
		const float L = (Bp - A).Size(); const int32 n = FMath::Max(2, FMath::CeilToInt(L / 3.5f)); const FVector2D T = (Bp - A) / L, Lt(-T.Y, T.X);
		for (int32 i = bDebut ? 0 : 1; i <= n; i++)
		{
			const float t = float(i) / n; FMzNoeudGrotte Nn;
			Nn.P = A + (Bp - A) * t + Lt * (6.f * FMath::Sin(PI * t) * FMath::Sin(2.f * PI * t * 1.3f + 0.5f));
			Nn.Sol = FMath::Lerp(HA, HB, FMath::SmoothStep(0.f, 1.f, t)); Grotte.Add(Nn);
		}
	};
	Ajoute(Sud.P + Sud.O * 2.5f, S, Sud.Sol, Hb, true); iFinA = Grotte.Num() - 1;
	Ajoute(S, Nord.P + Nord.O * 2.5f, Hb, Nord.Sol, false);
	// le coude sous le sommet est arrondi : des anneaux larges sur un angle vif se croiseraient
	for (int32 it = 0; it < 40; it++) { TArray<FVector2D> Q; for (const FMzNoeudGrotte& g : Grotte) Q.Add(g.P); for (int32 i = 3; i + 3 < Grotte.Num(); i++) Grotte[i].P = Q[i] * 0.5f + (Q[i - 1] + Q[i + 1]) * 0.25f; }
	{ float dm = 1e9f; for (int32 i = 0; i < Grotte.Num(); i++) { const float d = FVector2D::Distance(Grotte[i].P, S); if (d < dm) { dm = d; iFinA = i; } } }
	TArray<float> Dist; Dist.Add(0); for (int32 i = 1; i < Grotte.Num(); i++) Dist.Add(Dist[i - 1] + FVector2D::Distance(Grotte[i].P, Grotte[i - 1].P));
	const float dGl = Dist[iFinA] * 0.42f, dCl = Dist[iFinA], dFin = Dist.Last();
	float CouvMin = 1e9f;
	for (int32 i = 0; i < Grotte.Num(); i++)
	{
		FMzNoeudGrotte& n = Grotte[i]; const float d1 = Dist[i] - dGl, d2 = Dist[i] - dCl;
		const float g1 = FMath::Exp(-FMath::Square(d1 / 11.f)), g2 = FMath::Exp(-FMath::Square(d2 / 15.f));
		n.Demi = 3.4f + 10.f * g1 + 17.f * g2 + ((Dist[i] < 6.f || dFin - Dist[i] < 6.f) ? 1.f : 0.f);
		n.Haut = 5.6f + 7.f * g1 + 21.f * FMath::Exp(-FMath::Square(d2 / 14.f));
		n.Glace = (i <= iFinA && Dist[i] < dGl + 24.f) ? 1 : 0;
		if (Dist[i] < 8.f || dFin - Dist[i] < 8.f) continue; // la hotte des bouches est refaite plus bas
		const FVector2D T = (Grotte[FMath::Min(i + 1, Grotte.Num() - 1)].P - Grotte[FMath::Max(i - 1, 0)].P).GetSafeNormal(), Lt(-T.Y, T.X);
		float c = Hmin(n.P) - (n.Sol + n.Haut); if (c < 3.f) n.Haut = FMath::Max(4.8f, n.Haut - (3.f - c));
		for (int32 sd = -1; sd <= 1; sd += 2) { const float c2 = Hmin(n.P + Lt * (sd * n.Demi * 0.6f)) - (n.Sol + n.Haut * 0.8f); if (c2 < 2.f) n.Haut = FMath::Max(4.8f, n.Haut - (2.f - c2) / 0.8f); }
		CouvMin = FMath::Min(CouvMin, Hmin(n.P) - (n.Sol + n.Haut));
	}
	// la galerie ne doit jamais affleurer : le relief est releve au-dessus d'elle (sinon on voit la neige du versant a travers la paroi)
	for (int32 j = 0; j < N; j++) for (int32 i = 0; i < N; i++)
	{
		const int32 p = j * N + i; if (Bord[p] <= 0.f) continue; const FVector2D Pm(X0 + i * Pas, Z0 + j * Pas);
		for (int32 g = 0; g + 1 < Grotte.Num(); g++)
		{
			if (Dist[g] < 10.f || dFin - Dist[g + 1] < 10.f) continue; // les bouches ont leur hotte
			const FVector2D A = Grotte[g].P, AB = Grotte[g + 1].P - A; const float t = FMath::Clamp(FVector2D::DotProduct(Pm - A, AB) / FMath::Max(AB.SizeSquared(), 1e-4f), 0.f, 1.f);
			const float d = FVector2D::Distance(Pm, A + AB * t); const FMzNoeudGrotte& n = Grotte[t < 0.5f ? g : g + 1];
			const float a = 1.f - FMath::SmoothStep(n.Demi + 3.f, n.Demi + 12.f, d); if (a <= 0.f) continue;
			const float Cv = n.Sol + n.Haut * 1.12f + 1.5f;
			for (int32 k = 0; k < 5; k++) if (H[k][p] < Cv) H[k][p] = FMath::Lerp(H[k][p], Cv, a);
		}
	}
	iGlace = 0; iCloche = iFinA; for (int32 i = 0; i <= iFinA; i++) if (FMath::Abs(Dist[i] - dGl) < FMath::Abs(Dist[iGlace] - dGl)) iGlace = i;
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : grottes, %d noeuds sur %.0f m, roche au-dessus au moins %.1f m"), Grotte.Num(), dFin, CouvMin);
	// bouches : terrasse plane devant l'entree, hotte de roche au-dessus de la galerie, trou dans le maillage (EstTrou)
	Bouches.Reset();
	for (int32 e = 0; e < 2; e++)
	{
		const FChoix& Ch = e == 0 ? Sud : Nord; const FMzNoeudGrotte& n = e == 0 ? Grotte[0] : Grotte.Last();
		FBouche Bo; Bo.P = Ch.P; Bo.O = Ch.O; Bo.Sol = Ch.Sol; Bo.Demi = n.Demi; Bo.Haut = n.Haut; Bouches.Add(Bo);
		const FVector2D Lt(-Bo.O.Y, Bo.O.X);
		for (int32 j = 0; j < N; j++) for (int32 i = 0; i < N; i++)
		{
			const int32 p = j * N + i; if (Bord[p] <= 0.f) continue; const FVector2D D = FVector2D(X0 + i * Pas, Z0 + j * Pas) - Bo.P; if (D.SizeSquared() > 50.f * 50.f) continue;
			const float s = FVector2D::DotProduct(D, Bo.O), l = FMath::Abs(FVector2D::DotProduct(D, Lt));
			for (int32 k = 0; k < 5; k++)
			{
				if (s >= -1.f) { const float a = (1.f - FMath::SmoothStep(6.f, 24.f, s)) * (1.f - FMath::SmoothStep(Bo.Demi + 2.f, Bo.Demi + 10.f, l)); H[k][p] = FMath::Lerp(H[k][p], Bo.Sol - 0.35f, a); }
				else { const float b = FMath::SmoothStep(1.f, 5.f, -s) * (1.f - FMath::SmoothStep(Bo.Demi + 3.f, Bo.Demi + 10.f, l)), Cible = Bo.Sol + Bo.Haut + 1.8f; if (H[k][p] < Cible) H[k][p] = FMath::Lerp(H[k][p], Cible, b); }
			}
		}
		// pas de micro-relief sur la terrasse et la hotte
		if (MicroA.Num()) for (int32 q = 0; q < NF * NF; q++) { const FVector2D P(X0 + (q % NF) * PasF, Z0 + (q / NF) * PasF); if (FVector2D::Distance(P, Bo.P) < Bo.Demi + 14.f) { MicroA[q] = 0; MicroB[q] = 0; } }
	}
	// pas de micro-relief sur les abords de la ruine (le socle affleure)
	if (MicroA.Num()) for (int32 q = 0; q < NF * NF; q++) { const FVector2D L = MondeVersLocal(FVector2D(X0 + (q % NF) * PasF, Z0 + (q / NF) * PasF)); if (L.X > -95.f && L.X < 70.f && FMath::Abs(L.Y) < 42.f) { MicroA[q] = 0; MicroB[q] = 0; } }
}

bool AMzZone::Lieu(const FString& NomL, FVector& PosM, float& Cap, float& Tangage) const
{
	if (NomL==TEXT("quartier") || NomL==TEXT("faune"))
	{
		const bool Detail=NomL==TEXT("faune");
		const FVector2D P=PlacePeuple+(Detail?MzSilhouettes::Implantation(FactionActive(),3,Id):FVector2D(0,2));
		const FVector2D V=P+(Detail?FVector2D(3,-12.5):FVector2D(15,-52));
		const double Base=Hauteur(P.X,P.Y);
		PosM=FVector(V,FMath::Max(Base+(Detail?3.4:22.),Hauteur(V.X,V.Y)+3.));
		const FRotator Regard=(FVector(P,Base+(Detail?3.1:10.))-PosM).Rotation();
		Cap=Regard.Yaw; Tangage=Regard.Pitch;
		return true;
	}
	if (Id == TEXT("CIT")) return LieuCIT(NomL, PosM, Cap, Tangage);
	if (NomL==TEXT("sentier") && (Id==TEXT("RES212") || Id==TEXT("RES079") || Id==TEXT("RES345")))
	{
		const FVector2D P=MzSilhouettes::Site(*this);
		const bool bTemple=Id==TEXT("RES079"), bMoulin=Id==TEXT("RES212");
		const FVector2D Debut=P+(bTemple?FVector2D(-11.5,0):bMoulin?FVector2D(-19,-13):FVector2D(26,-13));
		const FVector2D Direction=(bTemple?FVector2D(3.9,1.45):bMoulin?FVector2D(2.7,4.25):FVector2D(-1.6,4.25)).GetSafeNormal();
		const FVector2D Oeil=Debut-Direction*5.;
		PosM=FVector(Oeil,Hauteur(Oeil.X,Oeil.Y)+1.7);
		Cap=FMath::RadiansToDegrees(FMath::Atan2(Direction.Y,Direction.X));
		Tangage=5.f;
		return true;
	}
	if (Id != TEXT("MAR") && NomL == TEXT("embleme"))
	{
		const FVector2D P=MzSilhouettes::Site(*this);
		const bool bPuits=Id==TEXT("DON");
		const bool bEst=Id==TEXT("RES345");
		const float Recul=bPuits ? 104.f : Id==TEXT("RES") ? 88.f : 69.f;
		float HMax=Hauteur(P.X,P.Y);
		for (int32 I=-4; I<=4; ++I) for (int32 J=-4; J<=4; ++J)
			HMax=FMath::Max(HMax,Hauteur(P.X+I*10.f,P.Y+J*10.f));
		const double XCamera=P.X+(bEst?Recul:-Recul);
		const float Alt=FMath::Max(HMax+18.f,Hauteur(XCamera,P.Y)+7.f);
		PosM=FVector(XCamera,P.Y,Alt);
		Cap=bEst?180.f:0.f;
		const float Vise=bPuits ? HMax+5.f : Id==TEXT("RES122") ? HMax+9.f : Hauteur(P.X,P.Y)+12.f;
		Tangage=FMath::RadiansToDegrees(FMath::Atan2(Vise-Alt,Recul));
		return true;
	}
	if (Id != TEXT("MAR")) return false;
	struct FL { const TCHAR* N; FVector L; float Cap, Tg; };
	static const FL Locaux[] = {
		{ TEXT("nef"), FVector(-31.f, -2.f, 1.15f), 4.f, 14.f },
		{ TEXT("nef_choeur"), FVector(2.f, -3.f, 1.15f), 2.f, 14.f },
		{ TEXT("galerie"), FVector(-24.75f, 6.3f, 15.2f), -90.f, -24.f },
		{ TEXT("breche"), FVector(-16.5f, -30.f, 1.15f), 90.f, 6.f },
		{ TEXT("crypte_entree"), FVector(19.f, 0.f, 2.f), 0.f, -26.f },
		{ TEXT("crypte"), FVector(34.6f, -5.5f, -4.85f), 14.f, 6.f },
		{ TEXT("ossuaire"), FVector(21.5f, 11.75f, -10.85f), 180.f, 2.f },
		{ TEXT("salle"), FVector(-8.6f, 12.6f, -10.7f), -140.f, 5.f },
		{ TEXT("gargouille"), FVector(-14.f, -3.f, 1.15f), 50.f, 28.f },
		{ TEXT("dalle"), FVector(-8.f, -1.f, 2.2f), 20.f, -22.f },
		{ TEXT("pierre_blanche"), FVector(-70.f, 9.f, 1.f), -15.f, 2.f },
		{ TEXT("gardien"), FVector(42.5f, -3.5f, -4.85f), 22.f, 8.f },
	};
	if (NomL.StartsWith(TEXT("L")) && NomL.Contains(TEXT("_"))) // vue de depannage : Lx_y_z_cap_tangage (x, y locaux de la ruine, z en metres du monde)
	{
		TArray<FString> Pa; NomL.Mid(1).ParseIntoArray(Pa, TEXT("_")); if (Pa.Num() < 5) return false;
		const FVector M = LocalVersMonde(FVector(FCString::Atof(*Pa[0]), FCString::Atof(*Pa[1]), 0.f));
		PosM = FVector(M.X, M.Y, FCString::Atof(*Pa[2])); Cap = LACET_CATH + FCString::Atof(*Pa[3]); Tangage = FCString::Atof(*Pa[4]); return true;
	}
	if ((NomL == TEXT("abri") || NomL == TEXT("col")) && !ColMAR.IsZero())
	{
		const FVector2D AxS = (Sommet - Coeur).GetSafeNormal(), UrS(-AxS.Y, AxS.X);
		const FVector2D P = NomL == TEXT("abri") ? AbriMAR - AxS * 8.f + UrS * 5.f : ColMAR - AxS * 16.f, Q = NomL == TEXT("abri") ? AbriMAR : ColMAR; // le col se regarde dans l'axe du passage, entre les deux epaules
		PosM = FVector(P, FMath::Max(Hauteur(P.X, P.Y), Hauteur(Q.X, Q.Y) - 1.f) + (NomL == TEXT("abri") ? 3.f : 2.2f)); Cap = FMath::RadiansToDegrees(FMath::Atan2(Q.Y - P.Y, Q.X - P.X)); Tangage = FMath::RadiansToDegrees(FMath::Atan2(Hauteur(Q.X, Q.Y) + 1.5f - PosM.Z, FVector2D::Distance(P, Q))); return true;
	}
	for (const FL& l : Locaux) if (NomL == l.N) { PosM = LocalVersMonde(l.L); Cap = LACET_CATH + l.Cap; Tangage = l.Tg; return true; }
	if (Grotte.Num() < 2 || Bouches.Num() < 2) return false;
	auto VersCap = [](const FVector2D& D) { return FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X)); };
	if (NomL == TEXT("grotte_glace_entree") || NomL == TEXT("grotte_cloche_entree"))
	{
		const FBouche& Bo = Bouches[NomL == TEXT("grotte_glace_entree") ? 0 : 1]; const FVector2D P = Bo.P + Bo.O * 26.f + FVector2D(-Bo.O.Y, Bo.O.X) * 5.f;
		PosM = FVector(P.X, P.Y, FMath::Max(Hauteur(P.X, P.Y), Bo.Sol) + 3.f); Cap = VersCap(Bo.P - P); Tangage = -2.f; return true;
	}
	if (NomL.StartsWith(TEXT("gn")) && Grotte.Num() > 3) // depannage : gn<k> = depuis le noeud k-2, on regarde le noeud k
	{
		const int32 k = FMath::Clamp(FCString::Atoi(*NomL.Mid(2)), 2, Grotte.Num() - 1); const FMzNoeudGrotte& n = Grotte[k - 2];
		PosM = FVector(n.P.X, n.P.Y, n.Sol + 1.7f); Cap = VersCap(Grotte[k].P - n.P); Tangage = 5.f; return true;
	}
	if (NomL == TEXT("grotte_glace") || NomL == TEXT("grotte_cloche"))
	{
		const bool bGl = NomL == TEXT("grotte_glace"); const int32 c = bGl ? iGlace : iCloche, a = FMath::Max(0, c - (bGl ? 3 : 4));
		const FMzNoeudGrotte& n = Grotte[a];
		if (bGl) { PosM = FVector(n.P.X, n.P.Y, n.Sol + 1.8f); Cap = VersCap(Grotte[c].P - n.P); Tangage = 8.f; return true; }
		const FMzNoeudGrotte& m = Grotte[c]; const FVector2D D = (m.P - n.P).GetSafeNormal(); const FVector2D P = Grotte[FMath::Max(0, c - 2)].P; // au seuil de la salle, dans l'axe de la galerie : on leve les yeux vers le bronze
		PosM = FVector(P.X, P.Y, Grotte[FMath::Max(0, c - 2)].Sol + 1.7f); Cap = VersCap(m.P - P); Tangage = FMath::Min(25.f, FMath::RadiansToDegrees(FMath::Atan2(m.Haut * 0.5f, FVector2D::Distance(P, m.P) + 0.1f))); return true;
	}
	return false;
}

TArray<FVector> AMzZone::Trajet(const FString& NomL) const
{
	if (Id == TEXT("CIT")) return TrajetCIT(NomL);
	TArray<FVector> R; if (Id != TEXT("MAR")) return R;
	 if((NomL==TEXT("logeG")||NomL==TEXT("logeD"))&&FMath::Abs(NiveauCible)>=1&&FMath::Abs(NiveauCible)<=3)
 {
  const double S=NomL==TEXT("logeG")?-1.:1.;
  const FString& Peuple=NiveauCible<0?FactionMoins:FactionPlus;
  const FVector2D Etal=PlacePeuple+MzSilhouettes::Implantation(Peuple,1,Id);
  const FVector2D Loge=Etal+FVector2D(S*5.85,21.7+4.65*FMath::Abs(NiveauCible)+S*.85);
  const FVector2D Depart=Loge+FVector2D(S*8.3,0.);
  R.Add(FVector(Depart,Hauteur(Depart.X,Depart.Y)));
  R.Add(FVector(Loge+FVector2D(S*2.28,0.),Hauteur(Loge.X,Loge.Y)+.6));
  R.Add(FVector(Depart,Hauteur(Depart.X,Depart.Y)));
  return R;
 }
 if(NomL==TEXT("sceau")&&FMath::Abs(NiveauCible)>=1&&FMath::Abs(NiveauCible)<=3)
 {
  // Passer entre le fût et le joueur, sous le dispositif, puis revenir.
  const FString& Peuple=NiveauCible<0?FactionMoins:FactionPlus;
  const FVector2D Origine=PlacePeuple+MzSilhouettes::Implantation(Peuple,1,Id);
  const double Fin=15.8+4.65*FMath::Abs(NiveauCible);
  for(double Dy:{Fin-3.,Fin+5.,Fin-3.}){
   const FVector2D P=Origine+FVector2D(NiveauCible<0?.82:0.,Dy);
   R.Add(FVector(P,Hauteur(P.X,P.Y)+(Dy<Fin?.174:0.)));
  }
  return R;
 }
 if(NomL==TEXT("travees")&&FMath::Abs(NiveauCible)>=1&&FMath::Abs(NiveauCible)<=3)
 {
  const FString& Peuple=NiveauCible<0?FactionMoins:FactionPlus;
  const FVector2D Etal=PlacePeuple+MzSilhouettes::Implantation(Peuple,1,Id);
  auto Repere=[&](double Dy){
   const FVector2D P=Etal+FVector2D(0.,Dy);
   R.Add(FVector(P,Hauteur(P.X,P.Y)+.174));
  };
  Repere(10.5);
  Repere(15.8);
  Repere(15.8+4.65*FMath::Abs(NiveauCible)-1.35);
  Repere(10.5);
  return R;
 }
	if (NomL == TEXT("guet") && FMath::Abs(NiveauCible)>=3)
	{
		const FString& Peuple = NiveauCible<0 ? FactionMoins : FactionPlus;
		const FVector2D CentreGuet=PlacePeuple+MzSilhouettes::Implantation(Peuple,3,Id);
		double Base=Hauteur(CentreGuet.X,CentreGuet.Y);
		for(int U:{-1,1}) for(int V:{-1,1})
			Base=FMath::Max(Base,double(Hauteur(CentreGuet.X+4.*U,CentreGuet.Y+3.*V)));
		const FVector2D Axe=CentreGuet+FVector2D(Peuple==TEXT("Glace")?-6.2:6.2,0.);
		const FVector2D Depart=Axe-FVector2D(0.,9.25);
		R.Add(FVector(Depart,Hauteur(Depart.X,Depart.Y)));
		R.Add(FVector(Axe+FVector2D(0.,2.42),Base+.64+13.*.22-.6+.13));
		R.Add(FVector(Depart,Hauteur(Depart.X,Depart.Y)));
		return R;
	}
	if (Id == TEXT("MAR") && NomL == TEXT("balcon") && FMath::Abs(NiveauCible)>=6)
	{
		// Essai aller-retour à pied sur le sixième ouvrage. Le point haut
		// exige un contrôle de hauteur en plus de la proximité en plan.
		const FString& Peuple = NiveauCible<0 ? FactionMoins : FactionPlus;
		const FVector2D Pied = PlacePeuple+MzSilhouettes::Implantation(Peuple,6,Id);
		double Base = Hauteur(Pied.X,Pied.Y);
		for (int U:{-1,1}) for (int V:{-1,1})
			Base=FMath::Max(Base,double(Hauteur(Pied.X+4.*U,Pied.Y+3.*V)));
		// Laisser le temps de retrouver le sol avant le rayon de validation de 1,30 m.
		const FVector2D Depart = Pied-FVector2D(0.,12.5);
		R.Add(FVector(Depart,Hauteur(Depart.X,Depart.Y)));
		R.Add(FVector(Pied+FVector2D(0.,2.5),Base+.64+21.*.22-.6+.155));
		R.Add(FVector(Depart,Hauteur(Depart.X,Depart.Y)));
		return R;
	}
	if (NomL == TEXT("cathedrale"))
	{
		// parvis, portail, nef, croisee, cryptes (deux niveaux, salle du fond), retour, eboulis, galerie, breche, sortie
		const float Pt[][3] = { {-76,0,-0.3f}, {-53,0,-0.3f}, {-40,0,0}, {-20,-3,0}, {-6,-2.5f,0}, {15,-3,0}, {23,0,0}, {34.5f,0,-6}, {42,0,-6}, {35.5f,6,-6}, {35.5f,11.6f,-6}, {32,11.75f,-6.2f},
			{23,11.75f,-12}, {-6,11.75f,-12}, {-10,11.75f,-12}, {-14,4,-12}, {-10,11.75f,-12}, {23,11.75f,-12}, {32.5f,11.75f,-6.1f}, {35.5f,11.6f,-6}, {35.5f,5,-6}, {37,0,-6}, {34,0,-5.8f}, {24.5f,0,0},
			{20,4,0}, {17.5f,10,0}, {-9,10,14}, {-12,7.6f,14}, {-25,7.6f,14}, {-12,7.6f,14}, {-9,10,14}, {17.5f,10,0}, {6,-2,0}, {-16.5f,-6,0}, {-16.5f,-12.5f,0}, {-16.5f,-17,0}, {-16.5f,-24,0}, {-16.5f,-31,0} };
		for (const auto& p : Pt) R.Add(LocalVersMonde(FVector(p[0], p[1], p[2])));
	}
	else if (NomL == TEXT("breche")) { const float Pt[][2] = { {-16.5f, -6}, {-16.5f, -12.5f}, {-16.5f, -17}, {-16.5f, -24}, {-16.5f, -12.5f} }; for (const auto& p : Pt) R.Add(LocalVersMonde(FVector(p[0], p[1], 0))); } // essai court de la breche
	else if (NomL == TEXT("sommet") && !ColMAR.IsZero())
	{
		// ajouts du livre : de l'abri tiede sous la cloche au col, on s'assoit sur le banc, on passe sur l'autre versant
		const FVector2D AxS = (Sommet - Coeur).GetSafeNormal(), UrS(-AxS.Y, AxS.X); auto SolP = [&](const FVector2D& P) { return FVector(P, Hauteur(P.X, P.Y)); };
		R.Add(SolP(AbriMAR - AxS * 14.f)); R.Add(SolP(AbriMAR - AxS * 1.5f)); R.Add(SolP(AbriMAR - AxS * 14.f)); R.Add(SolP(Sommet - AxS * 58.f + UrS * 32.f)); R.Add(SolP(ColMAR - AxS * 12.f - UrS * 6.f)); // on contourne la cloche par le versant R.Add(SolP(ColMAR - AxS * 4.f)); R.Add(SolP(ColMAR));
		R.Add(SolP(ColMAR + AxS * 10.f)); R.Add(SolP(ColMAR)); R.Add(SolP(ColMAR - AxS * 12.f));
	}
	else if (NomL == TEXT("grottes") && Grotte.Num() > 1 && Bouches.Num() > 1)
	{
		const FBouche& A = Bouches[0]; const FBouche& Bz = Bouches[1];
		R.Add(FVector(A.P + A.O * 14.f, A.Sol)); R.Add(FVector(A.P + A.O * 4.f, A.Sol));
		for (int32 i = 0; i < Grotte.Num(); i += 2) R.Add(FVector(Grotte[i].P, Grotte[i].Sol));
		R.Add(FVector(Grotte.Last().P, Grotte.Last().Sol)); R.Add(FVector(Bz.P + Bz.O * 14.f, Bz.Sol));
	}
	return R;
}
