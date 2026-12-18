// Habillage du parcours de lave (17 dec. 2026) : tout ce qui se voit et ne joue pas. Le trace jouable (positions, tailles et
// collisions des plateformes) reste celui de MzParcoursLave.cpp : ici on cache les volumes simples sous des orgues de basalte,
// on borde la cuve de rochers, on fait eclairer la lave, on ajoute braises, fumees, portique, braseros et l'ambiance locale.
#include "MzParcoursLave.h"
#include "MzEtendard.h"
#include "MzMarcheur.h"
#include "MzZone.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/BoxComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/LocalFogVolumeComponent.h"
#include "ProceduralMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

static const float D_LEN = 146.f, D_LARG = 20.f, D_TOUR_U = 100.f;
static const FLinearColor COUL_BRAISE(1.f, 0.38f, 0.06f);

UMaterialInstanceDynamic* AMzParcoursLave::Roche(const FLinearColor& Coul, float Chaleur, float Rugosite, float Metal, const TCHAR* Texture, float Desature, float Echelle)
{
	if (!MatBasalte) return nullptr;
	UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(MatBasalte, this);
	D->SetVectorParameterValue(TEXT("Teinte"), Coul); D->SetScalarParameterValue(TEXT("Chaleur"), Chaleur);
	D->SetScalarParameterValue(TEXT("Rugosite"), Rugosite); D->SetScalarParameterValue(TEXT("Metal"), Metal);
	D->SetScalarParameterValue(TEXT("Desature"), Desature); D->SetScalarParameterValue(TEXT("Echelle"), Echelle);
	D->SetScalarParameterValue(TEXT("LaveZ"), Ly * 100.f);
	if (Texture)
	{
		UTexture2D* Di = LoadObject<UTexture2D>(nullptr, *FString::Printf(TEXT("/Game/MozaPilote/PolyHaven/%s_Diffuse.%s_Diffuse"), Texture, Texture));
		UTexture2D* No = LoadObject<UTexture2D>(nullptr, *FString::Printf(TEXT("/Game/MozaPilote/PolyHaven/%s_nor_gl.%s_nor_gl"), Texture, Texture));
		if (Di) D->SetTextureParameterValue(TEXT("Diffuse"), Di); if (No) D->SetTextureParameterValue(TEXT("Normale"), No);
	}
	Roches.Add(D); return D;
}

void AMzParcoursLave::MajLaveZ() { for (UMaterialInstanceDynamic* D : Roches) if (D) D->SetScalarParameterValue(TEXT("LaveZ"), Ly * 100.f); }

void AMzParcoursLave::MajHabit(const FPlat& P) const
{	// l'habit suit la collision ; il s'enfonce un peu a l'atterrissage et les pierres qui flottent tanguent a peine (la collision reste plate)
	if (!P.Habit) return;
	const float Enf = P.Choc > 0.f ? -0.09f * FMath::Sin(PI * (1.f - P.Choc)) : 0.f, Tg = (P.Genre == 2 || P.Genre == 3) ? 1.6f : 0.f, t = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	P.Habit->SetRelativeLocation(FVector(P.U, -P.V, P.Top + Enf) * 100.f);
	if (Tg > 0.f) P.Habit->SetRelativeRotation(FRotator(Tg * FMath::Sin(t * 0.9f + P.Phase * 3.f + P.U), 0, Tg * FMath::Sin(t * 0.7f + P.U * 0.3f)));
}

// Orgue de basalte : colonnes hexagonales serrees (joints sombres), dessus plat a la hauteur de la collision, rangee du bord
// plus basse et inegale ; les colonnes descendent sous la lave. Repere de l'habit : origine au centre du dessus.
void AMzParcoursLave::Habiller(FPlat& P, bool bRond, float DemiU, float DemiV, float Taille, UMaterialInterface* Mat, int32 Graine)
{
	USceneComponent* H = NewObject<USceneComponent>(this); H->SetMobility(EComponentMobility::Movable); H->SetupAttachment(RootComponent); H->RegisterComponent();
	P.Habit = H; MajHabit(P);
	UProceduralMeshComponent* M = NewObject<UProceduralMeshComponent>(this); M->SetMobility(EComponentMobility::Movable); M->SetupAttachment(H); M->RegisterComponent();
	M->SetCollisionEnabled(ECollisionEnabled::NoCollision); M->bAffectDistanceFieldLighting = false;
	FRandomStream R(Graine);
	TArray<FVector> V, V1, V3; TArray<int32> Tr, Tr1, Tr3; TArray<FVector> N, N1, N3;
	// trois familles le long du parcours : 0 orgues serrees, 1 grandes dalles, 2 blocs penches (les grandes plateformes restent en orgues)
	const bool bGrandP = Taille > 0.9f, bDansLave = P.U > 5.f && P.U < D_LEN - 13.f && FMath::Abs(P.V) < D_LARG - 1.f; const int32 Fam = bGrandP ? 0 : (Graine / 17) % 3;   // nappe et eboulis seulement dans la cuve (pas sur le sable)
	const bool bGue = bRond && bDansLave && P.U < 30.f;
	const float S = bGue ? P.Rayon / 4.45f : Taille * (Fam == 1 ? 1.55f : Fam == 2 ? 1.2f : 1.f), Jeu = Fam == 1 ? 0.06f : 0.045f, Fond = -(P.Haut + 2.5f);
	const float Rmax = bRond ? P.Rayon : 0.f;
	auto Quad = [&](const FVector& A, const FVector& B, const FVector& C, const FVector& D, bool bDessus = false)
	{	// A B C D dans le sens trigonometrique vu de l'exterieur
		TArray<FVector>& Vv = bDessus ? V1 : V; TArray<FVector>& Nv = bDessus ? N1 : N; TArray<int32>& Tv = bDessus ? Tr1 : Tr;
		const FVector Nn = FVector::CrossProduct(C - A, B - A).GetSafeNormal(); const int32 i = Vv.Num();
		Vv.Append({ A * 100.f, B * 100.f, C * 100.f, D * 100.f }); Nv.Append({ Nn, Nn, Nn, Nn }); Tv.Append({ i, i + 1, i + 2, i, i + 2, i + 3 });
	};
	const int32 Qm = FMath::CeilToInt((FMath::Max(DemiU, DemiV) + S) / (1.5f * S)) + 1;
	for (int32 q = -Qm; q <= Qm; q++) for (int32 r = -2 * Qm; r <= 2 * Qm; r++)
	{
		const float X = 1.5f * S * q, Y = 1.7320508f * S * (r + q * 0.5f);
		float Bord;   // distance du bord de la colonne au bord de la plateforme (negatif : deborde)
		if (bRond) Bord = Rmax - (FMath::Sqrt(X * X + Y * Y) + S * 0.9f);
		else Bord = FMath::Min(DemiU - (FMath::Abs(X) + S), DemiV - (FMath::Abs(Y) + S * 0.87f));
		if (Bord < -0.12f) continue;
		const bool bAuBord = !bGue && Bord < S * 0.9f;
		// bord non praticable : colonnes de 45 cm plus basses a 30 cm plus hautes ; dessus a peine decales (dalles : plats)
		const float Haut = bAuBord ? R.FRandRange(-0.45f, 0.3f) : (Fam == 1 ? -R.FRand() * 0.02f : -R.FRand() * R.FRand() * 0.07f);
		const bool bCasse = bAuBord && R.FRand() < 0.6f; const FVector2D Pc(R.FRandRange(-1.f, 1.f), R.FRandRange(-1.f, 1.f));   // sommet casse en biais (seulement au bord, la ou l'on ne se pose pas)
		const float Pente = bCasse ? 0.32f : (Fam == 2 ? 0.07f : 0.f);   // blocs penches : dessus legerement incline
		auto Incl = [&](const FVector& Q) { return Pente > 0.f ? FVector(Q.X, Q.Y, Q.Z + ((Q.X - X) * Pc.X + (Q.Y - Y) * Pc.Y) * Pente - (bCasse ? S * 0.3f : 0.f)) : Q; };
		const float Rc = S - Jeu, Rb = Rc * 0.9f, Biseau = 0.07f;
		FVector Ht[6], Hb[6], Ba[6];
		for (int32 k = 0; k < 6; k++)
		{
			const float A = PI / 3.f * k; const FVector2D C(FMath::Cos(A), FMath::Sin(A));
			Ht[k] = FVector(X + C.X * Rb, Y + C.Y * Rb, Haut); Hb[k] = FVector(X + C.X * Rc, Y + C.Y * Rc, Haut - Biseau); Ba[k] = FVector(X + C.X * Rc, Y + C.Y * Rc, Fond);
		}
		for (int32 k = 0; k < 6; k++) { Ht[k] = Incl(Ht[k]); Hb[k] = Incl(Hb[k]); }
		{ const FVector Ctr = Incl(FVector(X, Y, Haut)); const FVector Nt = bCasse ? FVector(-Pc.X * Pente, -Pc.Y * Pente, 1.f).GetSafeNormal() : FVector(0, 0, 1);
		  const int32 i = V1.Num(); V1.Add(Ctr * 100.f); N1.Add(Nt); for (int32 k = 0; k < 6; k++) { V1.Add(Ht[k] * 100.f); N1.Add(Nt); }
		  for (int32 k = 0; k < 6; k++) Tr1.Append({ i, i + 1 + (k + 1) % 6, i + 1 + k }); }
		for (int32 k = 0; k < 6; k++) { const int32 k2 = (k + 1) % 6; Quad(Ht[k], Ht[k2], Hb[k2], Hb[k], true); Quad(Hb[k], Hb[k2], Ba[k2], Ba[k]); }
	}
	M->CreateMeshSection(0, V, Tr, N, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
	M->CreateMeshSection(1, V1, Tr1, N1, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
	if (Mat) M->SetMaterial(0, Mat);
	M->SetMaterial(1, HabitDessus ? HabitDessus : Mat);
	if (bGue)
	{
		// La pierre bleue reprend la texture des orgues avec des veines plus fines.
		auto* PierreBleue = Roche(FLinearColor(0.022f,0.36f,0.44f),0.f,0.94f,0.f,TEXT("rock_face_03"),0.95f,1.12f);
		PierreBleue->SetScalarParameterValue(TEXT("Lueur"),0.f);
		M->SetMaterial(1, PierreBleue);
	}
	else if (!bRond && bDansLave && P.U < 50.f && Teinte)
	{
		// Marquer la lèvre des marches à la hauteur exacte de la collision.
		const FVector Centre(P.U-DemiU+0.11f,P.V,P.Top-0.06f);
		Forme(Cube,Centre,FVector(0.24f,DemiV*1.6f,0.14f),FLinearColor(0.055f,0.42f,0.52f),0.32f,false);
	}
	if (HabitPied && !bGrandP && bDansLave)   // les grandes plateformes reposent sur le sable : pas d eboulis dans la lave
	{	// pied de la plateforme : eboulis de basalte qui plongent dans la lave, croute rougeoyante (la lave est a -Top dans l'habit)
		const int32 Nb = bRond ? FMath::Max(8, int32(Rmax * 5.f)) : FMath::Max(10, int32((DemiU + DemiV) * 3.f));
		for (int32 k = 0; k < Nb; k++)
		{
			const float A = 2.f * PI * (k + R.FRand() * 0.5f) / Nb; FVector2D Q(FMath::Cos(A), FMath::Sin(A));
			if (bRond) Q *= Rmax + R.FRandRange(0.f, 0.45f);
			else { const float Sx = FMath::Abs(Q.X) / DemiU, Sy = FMath::Abs(Q.Y) / DemiV; Q /= FMath::Max(Sx, Sy); Q += Q.GetSafeNormal() * R.FRandRange(0.f, 0.45f); }
			const float Rb = R.FRandRange(0.14f, 0.34f), Zh = -P.Top + R.FRandRange(-0.05f, 0.3f), Zb = -P.Top - 0.6f;
			const int32 i0 = V3.Num();
			for (int32 j = 0; j < 6; j++) { const float B = PI / 3.f * j + A; V3.Add(FVector(Q.X + FMath::Cos(B) * Rb, Q.Y + FMath::Sin(B) * Rb, Zh + R.FRandRange(-0.06f, 0.06f)) * 100.f); N3.Add(FVector(0, 0, 1)); }
			for (int32 j = 0; j < 6; j++) { const float B = PI / 3.f * j + A; V3.Add(FVector(Q.X + FMath::Cos(B) * Rb * 1.25f, Q.Y + FMath::Sin(B) * Rb * 1.25f, Zb) * 100.f); N3.Add(FVector(FMath::Cos(B), FMath::Sin(B), 0.3f).GetSafeNormal()); }
			for (int32 j = 1; j < 5; j++) Tr3.Append({ i0, i0 + j + 1, i0 + j });
			for (int32 j = 0; j < 6; j++) { const int32 j2 = (j + 1) % 6; Tr3.Append({ i0 + j, i0 + j2, i0 + 6 + j2, i0 + j, i0 + 6 + j2, i0 + 6 + j }); }
		}
		M->CreateMeshSection(3, V3, Tr3, N3, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
		M->SetMaterial(3, HabitPied);
	}
	if (HabitFente && !bGrandP && bDansLave)   // pas sous les grandes plateformes posees sur le sable : la nappe s'y voyait dans l'ombre
	{	// sous les colonnes, une nappe de lave qui rougeoie dans les joints
		const float Ex = (bRond ? Rmax : FMath::Max(DemiU, DemiV)) * 0.68f, Zf = -0.6f;   // sous les colonnes du bord, invisible de cote
		TArray<FVector> Vf; TArray<int32> Tf; TArray<FVector> Nf; const int32 Nb = 24;
		Vf.Add(FVector(0, 0, Zf) * 100.f); Nf.Add(FVector(0, 0, 1));
		for (int32 k = 0; k < Nb; k++) { const float A = 2.f * PI * k / Nb; Vf.Add(FVector((bRond ? FMath::Cos(A) * Ex : FMath::Clamp(FMath::Cos(A) * 1.5f, -1.f, 1.f) * DemiU * 0.68f), (bRond ? FMath::Sin(A) * Ex : FMath::Clamp(FMath::Sin(A) * 1.5f, -1.f, 1.f) * DemiV * 0.68f), Zf) * 100.f); Nf.Add(FVector(0, 0, 1)); }
		for (int32 k = 0; k < Nb; k++) Tf.Append({ 0, 1 + (k + 1) % Nb, 1 + k });
		M->CreateMeshSection(2, Vf, Tf, Nf, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
		M->SetMaterial(2, HabitFente);
	}
	P.C->SetVisibility(false);   // la collision simple reste, invisible
}

void AMzParcoursLave::Gerbe(const FVector& Pos, int32 Nombre, const FLinearColor& Co, float Vitesse, float Montee, float Vie)
{
	if (!Etincelles) return;
	int32 n = 0;
	for (int32 i = 0; i < Gerbes.Num() && n < Nombre; i++)
	{
		FEtincelle& E = Gerbes[i]; if (E.Vie > 0.f) continue;
		n++; E.P = Pos; E.V = FMath::VRand() * Vitesse * (0.5f + FMath::FRand() * 0.5f) + FVector(0, 0, Montee); E.Vie = E.Vie0 = Vie * (0.7f + FMath::FRand() * 0.6f);
		const bool bArtifice = Vitesse > 8.f; E.Taille = bArtifice ? 1.4f : 0.28f;   // feux d'artifice : plus gros et bien plus lumineux, lisibles en plein jour
		Etincelles->SetCustomDataValue(i, 0, Co.R); Etincelles->SetCustomDataValue(i, 1, Co.G); Etincelles->SetCustomDataValue(i, 2, Co.B); Etincelles->SetCustomDataValue(i, 3, bArtifice ? 160.f : 40.f);
	}
	if (n) Etincelles->MarkRenderStateDirty();
}

void AMzParcoursLave::ConstruireDecor()
{
	MatFeu = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzFeu.M_MzFeu"));
	MatBoule = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzBoule.M_MzBoule"));
	MatEtincelle = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzEtincelle.M_MzEtincelle"));
	MatBasalte = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzBasalte.M_MzBasalte"));
	UMaterialInterface* MatFumee = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzFumeeLave.M_MzFumeeLave"));
	if (!MatBasalte || !MatFeu || !MatBoule || !MatEtincelle) { UE_LOG(LogTemp, Warning, TEXT("MozaPilote lave : materiaux de l'habillage absents (lancer Scripts/mz_lave.py)")); return; }
	auto FeuA = [&](float Intensite, const FLinearColor& Co = FLinearColor::White, float Vitesse = 2.2f) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(MatFeu, this); D->SetScalarParameterValue(TEXT("Intensite"), Intensite); D->SetVectorParameterValue(TEXT("Couleur"), Co); D->SetScalarParameterValue(TEXT("Vitesse"), Vitesse); return D; };
	auto BouleFeu = [&](float Intensite, const FLinearColor& Co = FLinearColor::White) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(MatBoule, this); D->SetScalarParameterValue(TEXT("Intensite"), Intensite); D->SetVectorParameterValue(TEXT("Couleur"), Co); return D; };
	auto Lumiere = [&](const FVector& PosM, float Cd, const FLinearColor& Co, float RayonM) {
		UPointLightComponent* L = NewObject<UPointLightComponent>(this); L->SetMobility(EComponentMobility::Movable); L->SetupAttachment(RootComponent); L->RegisterComponent();
		L->SetRelativeLocation(FVector(PosM.X, -PosM.Y, PosM.Z) * 100.f); L->SetIntensityUnits(ELightUnits::Candelas); L->SetIntensity(Cd); L->SetLightColor(Co);
		L->SetAttenuationRadius(RayonM * 100.f); L->SetCastShadows(false); L->SetSourceRadius(60.f); return L; };
	auto SolH = [&](float U, float V) { return Zone->Hauteur(X0 + U * Sa + V * Ca, Z0 + U * Ca - V * Sa) - Ly; };

	UMaterialInstanceDynamic* Basalte = Roche(FLinearColor(0.016f, 0.015f, 0.016f), 0.f, 0.9f, 0.f, TEXT("rock_face_03"));        // flancs : basalte noir, lueur seulement au pied
	UMaterialInstanceDynamic* BasalteChaud = Roche(FLinearColor(0.016f, 0.014f, 0.014f), 1.4f, 0.85f, 0.f, TEXT("rock_face_03"));
	Basalte->SetScalarParameterValue(TEXT("Lueur"), 0.2f); BasalteChaud->SetScalarParameterValue(TEXT("Lueur"), 0.25f);
	{ UMaterialInstanceDynamic* Pied = Roche(FLinearColor(0.02f, 0.016f, 0.015f), 1.8f, 0.85f, 0.f, TEXT("rock_face_03")); Pied->SetScalarParameterValue(TEXT("Lueur"), 0.9f); HabitPied = Pied; }
	HabitDessus = Roche(FLinearColor(0.076f, 0.098f, 0.115f), 0.f, 0.94f, 0.f, TEXT("rock_face_03"), 0.7f, 0.6f); if (UMaterialInstanceDynamic* Dd = Cast<UMaterialInstanceDynamic>(HabitDessus)) Dd->SetScalarParameterValue(TEXT("Lueur"), 0.f);                         // dessus poli par les pas, mat, distinct des flancs
	if (MatFeu) { UMaterialInstanceDynamic* F = UMaterialInstanceDynamic::Create(MatFeu, this); F->SetVectorParameterValue(TEXT("Couleur"), FLinearColor(1.f, 0.28f, 0.03f)); F->SetScalarParameterValue(TEXT("Intensite"), 6.f); HabitFente = F; }
	UMaterialInstanceDynamic* Paroi = Roche(FLinearColor(0.07f, 0.066f, 0.063f), 0.f, 0.9f, 0.f, TEXT("rock_wall_08"), 0.8f, 0.25f);
	UMaterialInstanceDynamic* Or = Roche(FLinearColor(0.95f, 0.62f, 0.2f), 0.f, 0.42f, 0.5f, TEXT("rock_face_03"), 1.f, 0.8f);
	UMaterialInstanceDynamic* Laque = Roche(FLinearColor(0.42f, 0.03f, 0.018f), 0.f, 0.38f, 0.f, TEXT("wood_trunk_wall"), 0.9f, 0.6f);
	UMaterialInstanceDynamic* Noir = Roche(FLinearColor(0.05f, 0.045f, 0.045f), 0.f, 0.5f, 0.f, TEXT("roof_planks"), 0.9f, 0.6f);

	// ---- plateformes : orgues de basalte autour de la collision simple
	for (int32 i = 0; i < Plats.Num(); i++)
	{
		FPlat& P = Plats[i]; const FVector Sc = P.C->GetRelativeScale3D(); const bool bRond = P.C->GetStaticMesh() == Cylindre;
		if (FMath::Abs(P.V) > D_LARG) { P.C->SetMaterial(0, Paroi); continue; }                 // parois de la cuve
		if (P.Genre == 1) { P.C->SetMaterial(0, Or); continue; }                                   // dalles d'or qui glissent
		if (!bRond && P.Haut < 1.f && i != iDepart && i != iArrivee) { P.C->SetMaterial(0, Basalte); continue; } // marches des escaliers
		const bool bGrand = i == iDepart || i == iArrivee;
		Habiller(P, bRond, Sc.X * 0.5f, Sc.Y * 0.5f, bGrand ? 0.95f : 0.55f, P.Genre == 2 ? BasalteChaud : Basalte, 1000 + i * 17);
	}
	// les pastilles de braise des marches et autres pieces simples gardent leur matiere

	// ---- rochers : bord de cuve irregulier, eboulis dans la lave, coulees figees dehors
	if (UStaticMesh* Bloc = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/Modeles/boulder_01/boulder_01/StaticMeshes/boulder_01.boulder_01")))
	{
		const FVector Ext = Bloc->GetBounds().BoxExtent * 2.f; const float K = 100.f / FMath::Max3(Ext.X, Ext.Y, Ext.Z);
		auto Ism = [&](UMaterialInterface* Mat) { UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(this); C->SetMobility(EComponentMobility::Movable); C->SetStaticMesh(Bloc); C->SetupAttachment(RootComponent); C->RegisterComponent();
			C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->bAffectDistanceFieldLighting = false; C->SetMaterial(0, Mat); return C; };
		// dehors, le sol est plus bas que la lave : pas de degrade incandescent (LaveZ tres bas), seulement des fissures pour les coulees chaudes
		UMaterialInstanceDynamic* Sec = Roche(FLinearColor(0.065f, 0.06f, 0.058f), 0.f, 0.9f, 0.f, TEXT("rock_wall_08"), 0.8f, 0.25f); Roches.Remove(Sec); Sec->SetScalarParameterValue(TEXT("LaveZ"), -1e7f);
		UMaterialInstanceDynamic* SecChaud = Roche(FLinearColor(0.05f, 0.042f, 0.04f), 0.7f, 0.8f, 0.f, TEXT("rock_face_03")); Roches.Remove(SecChaud); SecChaud->SetScalarParameterValue(TEXT("LaveZ"), -1e7f);
		UInstancedStaticMeshComponent* Rocs = Ism(Paroi), *Chauds = Ism(SecChaud), *Coulees = Ism(Sec), *Dehors = Ism(Sec);
		FRandomStream R(3451);
		auto Poser = [&](UInstancedStaticMeshComponent* C, float U, float V, float Z, const FVector& TailleM) {
			C->AddInstance(FTransform(FRotator(R.FRandRange(-12.f, 12.f), R.FRand() * 360.f, R.FRandRange(-12.f, 12.f)), FVector(U, -V, Z) * 100.f, TailleM * K)); };
		for (float U = -6.f; U < D_LEN - 1.f; U += 1.6f + R.FRand() * 0.8f) for (int32 c = -1; c <= 1; c += 2)
		{
			const float L = 2.2f + R.FRand() * 2.6f, Hh = 1.4f + R.FRand() * 2.4f;
			Poser(Rocs, U, c * (D_LARG + 1.2f + R.FRand() * 1.6f), FMath::Max(0.3f, SolH(U, c * (D_LARG + 2.f))) + Hh * 0.18f, FVector(L, L * (0.7f + R.FRand() * 0.5f), Hh));
			if (U > 5.f && U < D_LEN - 13.f && R.FRand() < 0.55f) { const float l = 0.7f + R.FRand() * 1.3f; Poser(R.FRand() < 0.3f ? Chauds : Rocs, U + R.FRand(), c * (D_LARG - 0.4f - R.FRand() * 0.9f), -0.15f, FVector(l, l, l * 0.7f)); }
			if (R.FRand() < 0.45f) { const float Vv = c * (D_LARG + 4.5f + R.FRand() * 9.f), l = 2.f + R.FRand() * 4.f; Poser(R.FRand() < 0.12f ? Chauds : Coulees, U, Vv, SolH(U, Vv) + 0.1f, FVector(l, l * 0.6f, 0.35f + R.FRand() * 0.3f)); }
			if (R.FRand() < 0.25f) { const float Vv = c * (D_LARG + 3.f + R.FRand() * 5.f), l = 1.f + R.FRand() * 1.8f; Poser(Dehors, U, Vv, SolH(U, Vv) + l * 0.25f, FVector(l, l, l * 0.8f)); }
		}
		// Les deux rives ne culminent pas au même endroit. Réutiliser le lot
		// de roches sèches, en laissant les escaliers et le gué dégagés.
		for (int32 Cote : {-1, 1})
		{
			for (float U = -12.f; U < D_LEN + 15.f; U += R.FRandRange(4.f,8.f))
			{
				const float V = Cote * (D_LARG + R.FRandRange(14.f,24.f));
				const float Crete = 0.5f + 0.5f * FMath::Sin(U * 0.081f + Cote * 1.7f);
				const float H = (8.f + Crete * 26.f) * R.FRandRange(0.7f,1.24f);
				const float Base = SolH(U,V);
				const FVector Echelle = FVector(19.f, 17.f, H * 2.f) * K;
				const FRotator Rot(R.FRandRange(-9.f,9.f),R.FRandRange(-180.f,180.f),Cote*8.f);
				const FVector Centre = FVector(U,-V, Base + H*0.12f) * 100.f;
				Dehors->AddInstance(FTransform(Rot,Centre-Rot.RotateVector(Bloc->GetBounds().Origin*Echelle),Echelle));
			}
		}
	}

	// Ancienne fonderie. Les pièces décoratives sont regroupées par matériau.
	// Le tablier et les arcs laissent libre la trajectoire des trois sauts.
	auto Lot = [&](UStaticMesh* Mesh, UMaterialInterface* Mat)
	{
		auto* Inst = NewObject<UInstancedStaticMeshComponent>(this);
		Inst->SetupAttachment(RootComponent);
		Inst->SetMobility(EComponentMobility::Movable);
		Inst->SetStaticMesh(Mesh);
		Inst->SetMaterial(0,Mat);
		Inst->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Inst->bAffectDistanceFieldLighting = false;
		Inst->RegisterComponent();
		return Inst;
	};
	auto* Mur = Lot(Cube,Paroi);
	auto* Fer = Lot(Cube,Noir);
	auto* Cuivre = Lot(Cube,Or);
	auto* Volcan = Lot(Cylindre,Basalte);
	auto* Filon = Lot(Cube,FeuA(1.45f,FLinearColor(1.f,.49f,.17f)));
	Filon->SetCastShadow(false);
	auto BlocForge = [](UInstancedStaticMeshComponent* C, FVector Centre, FVector Taille, FRotator Ang = FRotator::ZeroRotator)
	{
		C->AddInstance(FTransform(Ang,Centre*100.f,Taille));
	};
	auto Barre = [&](UInstancedStaticMeshComponent* C, FVector A, FVector B, float Ep, float Prof)
	{
		BlocForge(C,(A+B)*.5,FVector((B-A).Size()+.035f,Ep,Prof),FRotationMatrix::MakeFromX(B-A).Rotator());
	};
	// Deux aqueducs en pierre, un à demi effondré. Rochers aux pieds des piles.
	for (int32 Signe : {-1,1})
	{
		const float Y = Signe*23.9f;
		const float H = Signe<0 ? 10.f : 14.f;
		for (int32 I=0; I<8; ++I)
		{
			const float X = 14.f+I*17.f;
			const bool Ruine = Signe<0 && (I==3 || I==4);
			const float Sommet = Ruine ? 5.f : H+8.f;
			BlocForge(Mur,{X,Y,(Sommet-9.f)/2},{4.6f,4.7f,Sommet+9.f});
			for (float Z : {1.2f,Sommet-1.f,Sommet})
				BlocForge(Fer,{X,Y,Z},{5.3f,5.4f,.56f});
			if (Ruine) continue;
			BlocForge(Volcan,{X,Y,Sommet+2.f},{3.1f,3.1f,4.f});
			BlocForge(Cuivre,{X,Y,Sommet+3.7f},{3.1f,3.1f,.22f});
			BlocForge(Fer,{X,Y,Sommet+4.3f},{3.4f,3.4f,.9f});
			// Coulées suspendues à des gargouilles de bronze.
			if ((I+Signe)%3==0 || I==1)
			{
				BlocForge(Fer,{X,Y-Signe*3.7f,H},{2.7f,4.9f,1.7f});
				BlocForge(Cuivre,{X,Y-Signe*6.1f,H},{2.95f,.42f,1.91f});
				for (int32 J=-2; J<=2; ++J)
				{
					const float Dec = J*.41f;
					Barre(Filon,{X+Dec,Y-Signe*6.42f,H+.3f},{X+Dec*1.43f,Y-Signe*7.65f,-.35f},.48f,.52f);
				}
			}
			if (I==7 || (Signe<0 && I==2)) continue;
			BlocForge(Mur,{X+8.5f,Y,H+7.f},{17.f,3.6f,1.8f});
			BlocForge(Cuivre,{X+8.5f,Y,H+8.f},{17.f,3.9f,.16f});
			for (int32 J=0; J<17; ++J)
			{
				const float A = PI*(J+.5f)/17.f;
				BlocForge(Mur,{X+8.5f+6.7f*FMath::Cos(A),Y,H+6.7f*FMath::Sin(A)},
					{1.32f,4.15f,1.62f},FRotator(FMath::RadiansToDegrees(A)-90.f,0,0));
			}
		}
	}
	// Roues solaires sur les deux rives. Le centre dégagé cadre la montée.
	for (int32 Signe : {-1,1})
	{
		const FVector O(52.f,16.f*Signe,11.7f);
		auto R = [&](int32 I,float Rayon)
		{
			const float A=PI*I/20.f;
			return O+FVector(0,Rayon*FMath::Cos(A),Rayon*FMath::Sin(A));
		};
		for (int32 I=0; I<40; ++I)
		{
			Barre(Fer,R(I,7.f),R(I+1,7.f),.73f,.65f);
			Barre(Cuivre,R(I,6.47f),R(I+1,6.47f),.2f,.24f);
			Barre(Filon,R(I,2.5f),R(I+1,2.5f),.13f,.13f);
			if (I%2==0) Barre(Cuivre,R(I,I%4 ? 3.f : 6.5f),R(I+2,I%4 ? 6.5f : 3.f),.29f,.27f);
		}
		for (int32 C : {-1,1})
		{
			BlocForge(Volcan,O+FVector(0,C*4.3f,-10.5f),{2.2f,2.2f,12.f});
			BlocForge(Cuivre,O+FVector(0,C*4.3f,-5.3f),{2.4f,2.4f,.33f});
		}
	}

	// ---- portique du depart : poteaux ronds sur socles, linteau courbe, lanternes
	for (float V : { -4.f, 4.f })
	{
		Forme(Cube, FVector(5.f, V, 1.55f), FVector(1.7f, 1.7f, 0.7f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Basalte);
		Forme(Cylindre, FVector(5.f, V, 1.9f + 3.f), FVector(0.95f, 0.95f, 6.f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Laque);
		Forme(Cylindre, FVector(5.f, V, 2.05f), FVector(1.15f, 1.15f, 0.3f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Noir);
	}
	Forme(Cube, FVector(5.f, 0.f, 6.55f), FVector(0.65f, 10.6f, 0.55f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Laque);       // nuki
	Forme(Cube, FVector(5.f, 0.f, 7.15f), FVector(0.4f, 1.3f, 0.75f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Or);            // plaque
	{
		const int32 Ns = 15; const float Demi = 6.8f;
		auto Zc = [&](float V) { return 7.75f + 0.95f * FMath::Pow(FMath::Abs(V) / Demi, 2.6f); };
		for (int32 s = 0; s < Ns; s++)
		{
			const float V0 = -Demi + 2.f * Demi * s / Ns, V1 = -Demi + 2.f * Demi * (s + 1) / Ns, Vm = (V0 + V1) * 0.5f;
			const FVector Dir(0.f, -(V1 - V0), Zc(V1) - Zc(V0)); const FRotator Ro = FRotationMatrix::MakeFromY(Dir).Rotator(); const float Lg = Dir.Size() * 1.06f;
			Forme(Cube, FVector(5.f, Vm, (Zc(V0) + Zc(V1)) * 0.5f), FVector(0.9f, Lg, 0.5f), FLinearColor::Black, 0.f, false)->SetRelativeRotation(Ro);
			Pieces.Last()->SetMaterial(0, Laque);
			Forme(Cube, FVector(5.f, Vm, (Zc(V0) + Zc(V1)) * 0.5f + 0.33f), FVector(1.12f, Lg, 0.2f), FLinearColor::Black, 0.f, false)->SetRelativeRotation(Ro);
			Pieces.Last()->SetMaterial(0, Noir);
		}
	}
	{
		UStaticMesh* Lan[3] = { LoadObject<UStaticMesh>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/Modeles/wooden_lantern_01/wooden_lantern_01/StaticMeshes/wooden_lantern_01.wooden_lantern_01")),
			LoadObject<UStaticMesh>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/Modeles/wooden_lantern_01/wooden_lantern_01/StaticMeshes/wooden_lantern_01_door.wooden_lantern_01_door")),
			LoadObject<UStaticMesh>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/Modeles/wooden_lantern_01/wooden_lantern_01/StaticMeshes/wooden_lantern_01_handle.wooden_lantern_01_handle")) };
		const float Kl = Lan[0] ? 70.f / FMath::Max(1.f, Lan[0]->GetBounds().BoxExtent.Z * 2.f) : 1.f;
		for (float V : { -2.4f, 2.4f })
		{
			for (UStaticMesh* Ms : Lan) if (Ms && Lan[0]) { UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this); C->SetMobility(EComponentMobility::Movable); C->SetStaticMesh(Ms); C->SetupAttachment(RootComponent); C->RegisterComponent();
				C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetRelativeLocation(FVector(5.f, -V, 5.55f) * 100.f - FVector(0, 0, Lan[0]->GetBounds().Origin.Z * Kl)); C->SetRelativeScale3D(FVector(Kl)); Pieces.Add(C); }
			UStaticMeshComponent* G = Forme(Boule, FVector(5.f, V, 5.55f), FVector(0.16f, 0.16f, 0.25f), FLinearColor(1.f, 0.35f, 0.08f), 1.2f, false); G->SetCastShadow(false);
			LumFeux.Add(Lumiere(FVector(5.f, V, 5.0f), 0.85f, FLinearColor(1.f, 0.62f, 0.32f), 14.f));
			Forme(Cylindre, FVector(5.f, V, 6.25f), FVector(0.03f, 0.03f, 0.3f), FLinearColor(0.05f, 0.04f, 0.03f), 0.f, false);
		}
	}

	FMzEtendards Bannieres;
	for (float V : {-4.f,4.f})
	{
		Bannieres.Ajouter(FVector(4.49f,V,6.62f), FVector::RightVector, 1.18f, FColor(10,35,49));
		for (float H : {2.26f,3.95f,6.77f})
			Forme(Cylindre, FVector(5.f,V,H), FVector(1.04f,1.04f,0.13f), FLinearColor::Black, 0.f, false)->SetMaterial(0,Or);
	}
	Bannieres.Poser(this, LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzCouleur.M_MzCouleur")));

	// ---- braseros de l'arrivee
	for (int32 k = 0; k < 2; k++)
	{
		const float V = k ? 5.f : -5.f, Uc = D_LEN - 9.f;
		Forme(Cylindre, FVector(Uc, V, 2.4f), FVector(1.25f, 1.25f, 4.8f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Basalte);
		Forme(Cylindre, FVector(Uc, V, 0.9f), FVector(1.8f, 1.8f, 1.8f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Basalte);
		Forme(Cylindre, FVector(Uc, V, 4.95f), FVector(1.7f, 1.7f, 0.3f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Or);
		Forme(Boule, FVector(Uc, V, 5.45f), FVector(2.5f, 2.5f, 1.1f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Or);
		UStaticMeshComponent* Br = Forme(Boule, FVector(Uc, V, 5.95f), FVector(2.05f, 2.05f, 0.4f), FLinearColor::Black, 0.f, false); Br->SetMaterial(0, BouleFeu(10.f)); Br->SetCastShadow(false);
		if (Flammes.IsValidIndex(k)) { Flammes[k]->SetRelativeLocation(FVector(Uc, -V, 7.f) * 100.f); Flammes[k]->SetMaterial(0, FeuA(5.f)); }
		for (int32 f = 0; f < 3; f++) { UStaticMeshComponent* Fl = Forme(Cone, FVector(Uc + (f - 1) * 0.45f, V + (f == 1 ? 0.4f : -0.3f), 6.7f), FVector(1.1f, 1.1f, 1.6f), FLinearColor::Black, 0.f, false); Fl->SetMaterial(0, FeuA(4.f, FLinearColor(1.f, 0.8f, 0.6f), 2.8f)); Fl->SetCastShadow(false); FlammesFeu.Add(Fl); }
		LumFeux.Add(Lumiere(FVector(Uc, V, 8.5f), 200.f, FLinearColor(1.f, 0.5f, 0.16f), 22.f));
	}

	// ---- feu : geyser, boules, lettres, etincelles
	if (Geyser) { Geyser->SetMaterial(0, FeuA(4.f, FLinearColor(1.f, 0.7f, 0.5f), 4.f)); Geyser->SetCastShadow(false);
		GeyserCoeur = Forme(Cylindre, FVector(D_TOUR_U, 0.f, -4.f), FVector(1.6f, 1.6f, 1.f), FLinearColor::Black, 0.f, false); GeyserCoeur->SetMaterial(0, BouleFeu(9.f)); GeyserCoeur->SetCastShadow(false); }
	for (UStaticMeshComponent* B : Boules) { B->SetMaterial(0, BouleFeu(9.f)); B->SetCastShadow(false); }
	if (Lettres) Lettres->SetMaterial(0, BouleFeu(5.f, FLinearColor(1.f, 0.85f, 0.65f)));
	if (Etincelles) { Etincelles->SetNumCustomDataFloats(4); Etincelles->SetMaterial(0, MatEtincelle); }

	// ---- la lave eclaire : lumieres sans ombres le long du lac, sur les boules, le geyser
	for (int32 i = 0; i < 8; i++) { const float U = 12.f + i * 16.5f; LumLave.Add(Lumiere(FVector(U, (i % 2) ? 9.f : -9.f, 1.6f), 520.f, FLinearColor(1.f, 0.32f, 0.07f), 26.f)); }
	for (int32 i = 0; i < Boules.Num(); i++) LumBoules.Add(Lumiere(FVector(120.f, 0, 0), 0.f, FLinearColor(1.f, 0.42f, 0.1f), 16.f));
	LumGeyser = Lumiere(FVector(D_TOUR_U, 0.f, 3.f), 0.f, FLinearColor(1.f, 0.4f, 0.1f), 30.f);
	Eclair = Lumiere(FVector(D_LEN, 0.f, 30.f), 0.f, FLinearColor::White, 120.f);

	// ---- braises qui montent, fumees et vapeurs
	{
		Braises = NewObject<UInstancedStaticMeshComponent>(this); Braises->SetMobility(EComponentMobility::Movable); Braises->SetStaticMesh(Boule); Braises->SetupAttachment(RootComponent); Braises->RegisterComponent();
		Braises->SetCollisionEnabled(ECollisionEnabled::NoCollision); Braises->SetCastShadow(false); Braises->SetNumCustomDataFloats(4); Braises->SetMaterial(0, MatEtincelle);
		PBraises.SetNum(320);
		for (int32 i = 0; i < PBraises.Num(); i++) { PBraises[i].Age = FMath::FRand(); PBraises[i].Duree = 0.01f; Braises->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0, 0, -100000.f), FVector(0.01f)));
			Braises->SetCustomDataValue(i, 0, 1.f); Braises->SetCustomDataValue(i, 1, 0.3f + FMath::FRand() * 0.35f); Braises->SetCustomDataValue(i, 2, 0.05f); Braises->SetCustomDataValue(i, 3, 30.f + FMath::FRand() * 50.f); }
		Traine = NewObject<UInstancedStaticMeshComponent>(this); Traine->SetMobility(EComponentMobility::Movable); Traine->SetStaticMesh(Boule); Traine->SetupAttachment(RootComponent); Traine->RegisterComponent();
		Traine->SetCollisionEnabled(ECollisionEnabled::NoCollision); Traine->SetCastShadow(false); Traine->SetMaterial(0, BouleFeu(7.f));
		for (int32 i = 0; i < 2 * 14; i++) Traine->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0, 0, -100000.f), FVector(0.01f)));
		if (MatFumee)
		{
			Fumees = NewObject<UInstancedStaticMeshComponent>(this); Fumees->SetMobility(EComponentMobility::Movable); Fumees->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane")));
			Fumees->SetupAttachment(RootComponent); Fumees->RegisterComponent(); Fumees->SetCollisionEnabled(ECollisionEnabled::NoCollision); Fumees->SetCastShadow(false); Fumees->SetNumCustomDataFloats(2);
			Fumees->SetMaterial(0, MatFumee); Fumees->SetUsingAbsoluteLocation(true); Fumees->SetUsingAbsoluteRotation(true); Fumees->SetUsingAbsoluteScale(true);
			Fumees->SetWorldTransform(FTransform::Identity);
			PFumees.SetNum(44);
			for (int32 i = 0; i < PFumees.Num(); i++) { PFumees[i].Age = FMath::FRand(); PFumees[i].Duree = 0.01f; Fumees->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0, 0, -100000.f), FVector(0.01f)), true); }
		}
	}

	// ---- brume de chaleur : une nappe invisible juste au-dessus de la lave, qui ne fait que deformer ce qu'on voit au travers
	if (UMaterialInterface* Mc = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzChaleur.M_MzChaleur")))
	{
		UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this); C->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"))); C->SetupAttachment(RootComponent); C->RegisterComponent();
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetCastShadow(false); C->bAffectDynamicIndirectLighting = false; C->SetMaterial(0, Mc);
		C->SetRelativeLocation(FVector(D_LEN * 0.5f - 2.f, 0.f, 0.7f) * 100.f); C->SetRelativeScale3D(FVector(D_LEN + 4.f, D_LARG * 2.f, 1.f));
	}
	// ---- ambiance du parcours : post-traitement local, brume rougeoyante basse
	{
		UBoxComponent* B = NewObject<UBoxComponent>(this); B->SetupAttachment(RootComponent); B->RegisterComponent(); B->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		B->SetRelativeLocation(FVector(D_LEN * 0.5f, 0.f, 15.f) * 100.f); B->SetBoxExtent(FVector(D_LEN * 0.5f + 25.f, D_LARG + 25.f, 45.f) * 100.f); B->SetHiddenInGame(true);
		UPostProcessComponent* Pp = NewObject<UPostProcessComponent>(this); Pp->SetupAttachment(B); Pp->RegisterComponent();
		Pp->bUnbound = false; Pp->BlendRadius = 2500.f; Pp->Priority = 5.f; Pp->BlendWeight = 1.f;
		FPostProcessSettings& S = Pp->Settings;
		S.bOverride_BloomIntensity = true; S.BloomIntensity = 0.26f;
		S.bOverride_AutoExposureBias = true; S.AutoExposureBias = -0.92f;
		S.bOverride_ColorGain = true; S.ColorGain = FVector4(0.97f, 1.f, 1.05f, 1.f);
		S.bOverride_ColorSaturation = true; S.ColorSaturation = FVector4(1.f, 1.f, 1.f, 0.96f);
		S.bOverride_VignetteIntensity = true; S.VignetteIntensity = 0.32f;
		S.bOverride_SceneFringeIntensity = true; S.SceneFringeIntensity = 0.f;
		{
		ULocalFogVolumeComponent* F = NewObject<ULocalFogVolumeComponent>(this); F->SetupAttachment(RootComponent); F->RegisterComponent();
		const float Base = ULocalFogVolumeComponent::GetBaseVolumeSize();
		F->SetRelativeLocation(FVector(D_LEN * 0.5f - 4.f, 0.f, 0.f) * 100.f); F->SetRelativeScale3D(FVector((D_LEN * 0.5f + 4.f) * 100.f / Base, (D_LARG + 3.f) * 100.f / Base, 900.f / Base));
		F->SetRadialFogExtinction(0.0f); F->SetHeightFogExtinction(0.35f); F->SetHeightFogFalloff(350.f); F->SetHeightFogOffset(0.f);
		F->SetFogAlbedo(FLinearColor(0.25f, 0.2f, 0.18f)); F->SetFogEmissive(FLinearColor(0.18f, 0.035f, 0.006f)); }
	}
	MajLaveZ();
}

void AMzParcoursLave::AnimerDecor(float Dt, AMzMarcheur* M)
{
	if (!MatBasalte) return;
	const FTransform A = GetActorTransform();
	// lumieres de la lave : scintillement lent
	if (M)
	{	// atterrissage sur une plateforme : elle s'enfonce un peu, gerbe de braises au pied
		UPrimitiveComponent* Sol = M->SolComp;
		if (Sol && Sol != DernierSol && TempsFete <= 0.f) for (int32 i = 0; i < Plats.Num(); i++) if (FPlat& P = Plats[i]; P.C == Sol && P.Habit && i != iDepart && i != iArrivee) { P.Choc = 1.f; const FVector Pd = M->PiedsM(); float U, V; Local(Pd, U, V); Gerbe(FVector(U, V, P.Top + 0.1f), 10, FLinearColor(1.f, 0.45f, 0.08f), 3.f, 2.f, 0.5f); break; }
		DernierSol = Sol;
	}
	for (FPlat& P : Plats) if (P.Habit) { if (P.Choc > 0.f) P.Choc = FMath::Max(0.f, P.Choc - Dt * 2.5f); MajHabit(P); }
	for (int32 i = 0; i < LumLave.Num(); i++) LumLave[i]->SetIntensity(520.f * (0.85f + 0.15f * FMath::Sin(T * (1.3f + i * 0.17f) + i)));
	for (int32 i = 0; i < LumFeux.Num(); i++) LumFeux[i]->SetIntensity((i < 2 ? 0.85f : 200.f) * (0.8f + 0.2f * FMath::Sin(T * 11.f + i * 2.1f) * FMath::Sin(T * 7.3f + i)));
	for (int32 i = 0; i < FlammesFeu.Num(); i++) FlammesFeu[i]->SetRelativeScale3D(FVector(1.1f * (1.f + 0.25f * FMath::Sin(T * 10.f + i * 1.7f)), 1.1f * (1.f + 0.25f * FMath::Cos(T * 9.f + i)), 1.6f * (1.f + 0.35f * FMath::Sin(T * 8.f + i * 2.3f))));
	// geyser : coeur de feu, lumiere, gerbe a la retombee
	if (Geyser && GeyserCoeur)
	{
		GeyserCoeur->SetVisibility(GeyserH > 0.2f); GeyserCoeur->SetRelativeScale3D(FVector(1.7f, 1.7f, GeyserH + 5.f)); GeyserCoeur->SetRelativeLocation(FVector(D_TOUR_U, 0.f, -5.f + (GeyserH + 5.f) * 0.5f) * 100.f);
		LumGeyser->SetIntensity(GeyserH > 0.2f ? 600.f * GeyserH : 0.f); LumGeyser->SetRelativeLocation(FVector(D_TOUR_U, 0.f, GeyserH * 0.6f + 1.f) * 100.f);
		if (GeyserH < GeyserAvant && GeyserAvant > 12.f && GeyserH <= 12.f) Gerbe(FVector(D_TOUR_U, 0.f, GeyserH), 45, COUL_BRAISE, 7.f, 4.f, 1.6f);
		GeyserAvant = GeyserH;
	}
	// boules de feu : lumiere qui suit, trainee
	for (int32 b = 0; b < Boules.Num() && b < 2; b++)
	{
		const FVector Pw = Boules[b]->GetComponentLocation(); const float H = Pw.Z / 100.f - Ly;
		if (LumBoules.IsValidIndex(b)) { LumBoules[b]->SetWorldLocation(Pw); LumBoules[b]->SetIntensity(3000.f * FMath::Clamp((H + 2.f) / 3.f, 0.f, 1.f)); }
		TArray<FVector>& S = Sillage[b]; S.Insert(Pw, 0); if (S.Num() > 14) S.SetNum(14);
		TArray<FTransform> Tf; Tf.Reserve(14);
		for (int32 k = 0; k < 14; k++)
		{
			const FVector P = S.IsValidIndex(k) ? S[k] : Pw; const bool bVis = (P.Z / 100.f - Ly) > -1.5f && k > 0;
			Tf.Add(FTransform(FRotator::ZeroRotator, bVis ? A.InverseTransformPosition(P) : FVector(0, 0, -100000.f), FVector(bVis ? 1.9f * (1.f - k / 15.f) : 0.01f)));
		}
		Traine->BatchUpdateInstancesTransforms(b * 14, Tf, false, true, true);
	}
	// braises qui montent du lac
	if (Braises)
	{
		TArray<FTransform> Tf; Tf.Reserve(PBraises.Num());
		for (FParticule& P : PBraises)
		{
			P.Age += Dt / P.Duree;
			if (P.Age >= 1.f)
			{
				const bool bTour = FMath::FRand() < 0.25f;
				const float U = bTour ? D_TOUR_U + FMath::FRandRange(-13.f, 13.f) : FMath::FRandRange(6.f, D_LEN - 14.f), V = bTour ? FMath::FRandRange(-13.f, 13.f) : FMath::FRandRange(-D_LARG + 0.5f, D_LARG - 0.5f);
				P.P = FVector(U, V, 0.1f); P.V = FVector(FMath::FRandRange(-0.4f, 0.6f), FMath::FRandRange(-0.4f, 0.4f), 0.6f + FMath::FRand() * 1.2f);
				P.Age = 0.f; P.Duree = 2.5f + FMath::FRand() * 3.5f; P.Taille = 0.035f + FMath::FRand() * 0.05f; P.Graine = FMath::FRand() * 10.f;
			}
			P.P += (P.V + FVector(FMath::Sin(T * 2.3f + P.Graine) * 0.5f, FMath::Cos(T * 1.9f + P.Graine) * 0.5f, 0)) * Dt;
			const float S = P.Taille * (1.f - P.Age * 0.8f) * (P.Age < 0.08f ? P.Age / 0.08f : 1.f);
			Tf.Add(FTransform(FRotator::ZeroRotator, FVector(P.P.X, -P.P.Y, P.P.Z) * 100.f, FVector(FMath::Max(S, 0.001f))));
		}
		Braises->BatchUpdateInstancesTransforms(0, Tf, false, true, true);
	}
	// fumees : bouffees tournees vers la camera
	if (Fumees && M)
	{
		APlayerController* PC = Cast<APlayerController>(M->GetController());
		const FVector Cam = PC && PC->PlayerCameraManager ? PC->PlayerCameraManager->GetCameraLocation() : M->GetActorLocation();
		TArray<FTransform> Tf; Tf.Reserve(PFumees.Num());
		for (int32 i = 0; i < PFumees.Num(); i++)
		{
			FParticule& P = PFumees[i];
			P.Age += Dt / P.Duree;
			if (P.Age >= 1.f)
			{
				// panaches localises : quelques events fixes de la lave, la fumee monte en colonne et se dissipe
				static const FVector2D Events[7] = { FVector2D(D_TOUR_U, 0.f), FVector2D(18.f, 9.f), FVector2D(42.f, -12.f), FVector2D(64.f, 14.f), FVector2D(82.f, -6.f), FVector2D(122.f, 11.f), FVector2D(134.f, -13.f) };
				const FVector2D E = Events[i % 7];
				P.P = FVector(E.X + FMath::FRandRange(-1.2f, 1.2f), E.Y + FMath::FRandRange(-1.2f, 1.2f), 0.3f); P.V = FVector(FMath::FRandRange(0.1f, 0.4f), FMath::FRandRange(-0.15f, 0.15f), 1.3f + FMath::FRand() * 0.9f);
				P.Age = 0.f; P.Duree = 5.f + FMath::FRand() * 3.f; P.Taille = 1.8f + FMath::FRand() * 1.6f; P.Graine = FMath::FRand();
				Fumees->SetCustomDataValue(i, 1, P.Graine);
			}
			P.P += P.V * Dt;
			Fumees->SetCustomDataValue(i, 0, P.Age);
			const FVector Pw = A.TransformPosition(FVector(P.P.X, -P.P.Y, P.P.Z) * 100.f);
			const FQuat Q = FRotationMatrix::MakeFromZ((Cam - Pw).GetSafeNormal()).ToQuat();
			Tf.Add(FTransform(Q, Pw, FVector(P.Taille * (1.f + P.Age * 2.2f))));
		}
		Fumees->BatchUpdateInstancesTransforms(0, Tf, true, true, true);
	}
	// eclair des feux d'artifice et des chutes
	if (Eclair) { EclairE = FMath::Max(0.f, EclairE - Dt * 6.f); Eclair->SetIntensity(EclairE * EclairE * 5000.f); }   // eclair bref : le heros garde ses couleurs
}
