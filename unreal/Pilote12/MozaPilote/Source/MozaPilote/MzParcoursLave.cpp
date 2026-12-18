#include "MzParcoursLave.h"
#include "MzModeDeJeu.h"
#include "MzMarcheur.h"
#include "MzZone.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "ProceduralMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

// Le prenom ecrit dans le ciel a l'arrivee.
static const TCHAR* PRENOM = TEXT("ARNAUD");
static const float LEN = 146.f, LARG = 20.f, TOUR_U = 100.f, TOUR_R = 14.f, FOND = -45.f;
// Endroit choisi hors ligne dans les reliefs de RES345 : c'est le rectangle ou le sol varie le moins a tous les niveaux
// (moins de 9 m d'ecart de -7 a +7). Origine (depart du parcours) et cap, dans le repere web en metres.
static const float SITE_X = 190.7f, SITE_Z = 829.1f, SITE_A = 2.3562f;

// Lettres en cases de 5 x 7 (une ligne par rangee, du haut vers le bas).
static const TCHAR* Glyphe(TCHAR C)
{
	switch (C)
	{
	case 'A': return TEXT(".###.#...##...#######...##...##...#");
	case 'B': return TEXT("####.#...##...#####.#...##...#####.");
	case 'C': return TEXT(".#####....#....#....#....#.....####");
	case 'D': return TEXT("####.#...##...##...##...##...#####.");
	case 'E': return TEXT("######....#....####.#....#....#####");
	case 'F': return TEXT("######....#....####.#....#....#....");
	case 'G': return TEXT(".#####....#....#..###...##...#.####");
	case 'H': return TEXT("#...##...##...#######...##...##...#");
	case 'I': return TEXT("#####..#....#....#....#....#..#####");
	case 'J': return TEXT("..###...#....#....#....##...#.###..");
	case 'K': return TEXT("#...##..#.#.#..##...#.#..#..#.#...#");
	case 'L': return TEXT("#....#....#....#....#....#....#####");
	case 'M': return TEXT("#...###.###.#.##...##...##...##...#");
	case 'N': return TEXT("#...###..##.#.##..###...##...##...#");
	case 'O': return TEXT(".###.#...##...##...##...##...#.###.");
	case 'P': return TEXT("####.#...##...#####.#....#....#....");
	case 'Q': return TEXT(".###.#...##...##...##.#.##..#..##.#");
	case 'R': return TEXT("####.#...##...#####.#.#..#..#.#...#");
	case 'S': return TEXT(".#####....#.....###.....#....#####.");
	case 'T': return TEXT("#####..#....#....#....#....#....#..");
	case 'U': return TEXT("#...##...##...##...##...##...#.###.");
	case 'V': return TEXT("#...##...##...##...##...#.#.#...#..");
	case 'W': return TEXT("#...##...##...##...##.#.###.###...#");
	case 'X': return TEXT("#...##...#.#.#...#...#.#.#...##...#");
	case 'Y': return TEXT("#...##...#.#.#...#....#....#....#..");
	case 'Z': return TEXT("#####....#...#...#...#...#....#####");
	default: return TEXT("...................................");
	}
}

AMzParcoursLave::AMzParcoursLave()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Racine"));
}

AMzParcoursLave* AMzParcoursLave::Installer(AMzModeDeJeu* Mode)
{
	if (!Mode) return nullptr;
	for (AMzZone* Zo : Mode->Zones) if (Zo && Zo->Id == TEXT("RES345"))
	{
		AMzParcoursLave* P = Mode->GetWorld()->SpawnActor<AMzParcoursLave>();
		if (P) P->Construire(Zo);
		return P;
	}
	return nullptr;
}

void AMzParcoursLave::Noter(const FString& L)
{
	UE_LOG(LogTemp, Display, TEXT("MozaPilote lave : %s"), *L);
	Journal += L + TEXT("\n");
	FFileHelper::SaveStringToFile(Journal, *(FPaths::ProjectSavedDir() / TEXT("MzLave.txt")));
}

// La lave couvre le sol de la cuve au niveau actuel de la zone : le parcours monte et descend avec le relief.
float AMzParcoursLave::NiveauLave() const
{
	float Mx = -1e9f;
	for (float U = -8.f; U <= LEN + 2.f; U += 4.f) for (float V = -LARG - 3.f; V <= LARG + 3.f; V += 4.f)
		Mx = FMath::Max(Mx, Zone->Hauteur(X0 + U * Sa + V * Ca, Z0 + U * Ca - V * Sa));
	return Mx + 1.f;
}

UStaticMeshComponent* AMzParcoursLave::Forme(UStaticMesh* M, const FVector& PosM, const FVector& TailleM, const FLinearColor& Co, float Emissif, bool bCollision)
{
	UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this);
	C->SetMobility(EComponentMobility::Movable); C->SetStaticMesh(M); C->SetupAttachment(RootComponent); C->RegisterComponent();
	// repere local de l'acteur : X = u, Y = -v (l'axe Y d'Unreal part de l'autre cote), Z = hauteur au-dessus de la lave
	C->SetRelativeLocation(FVector(PosM.X, -PosM.Y, PosM.Z) * 100.f); C->SetRelativeScale3D(TailleM);
	if (bCollision) { C->SetCollisionEnabled(ECollisionEnabled::QueryOnly); C->SetCollisionResponseToAllChannels(ECR_Block); }
	else C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (Teinte) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Teinte, this); D->SetVectorParameterValue(TEXT("Couleur"), Co); D->SetScalarParameterValue(TEXT("Emissif"), Emissif); C->SetMaterial(0, D); }
	else if (Emissif > 0.5f && Feu) C->SetMaterial(0, Feu);
	else if (Secours) C->SetMaterial(0, Secours);
	if (Emissif > 0.5f) C->SetCastShadow(false);
	Pieces.Add(C);
	return C;
}

// pave : centre (u, v), demi-tailles, sommet a Top au-dessus de la lave, pied a Bas
AMzParcoursLave::FPlat& AMzParcoursLave::Pave(float U, float V, float DemiU, float DemiV, float Top, float Bas, const FLinearColor& Co, float Emissif, bool bCollision)
{
	FPlat P; P.U = U; P.V = V; P.Top = Top; P.Haut = Top - Bas; P.Rayon = FMath::Min(DemiU, DemiV);
	P.C = Forme(Cube, FVector(U, V, (Top + Bas) * 0.5f), FVector(DemiU * 2.f, DemiV * 2.f, Top - Bas), Co, Emissif, bCollision);
	Plats.Add(P); return Plats.Last();
}

// pierre ronde (le cylindre du moteur fait 1 m de diametre et 1 m de haut)
AMzParcoursLave::FPlat& AMzParcoursLave::Pierre(float U, float V, float Rayon, float Top, float Bas, const FLinearColor& Co, float Emissif)
{
	FPlat P; P.U = U; P.V = V; P.Top = Top; P.Haut = Top - Bas; P.Rayon = Rayon;
	P.C = Forme(Cylindre, FVector(U, V, (Top + Bas) * 0.5f), FVector(Rayon * 2.f, Rayon * 2.f, Top - Bas), Co, Emissif, true);
	Plats.Add(P); return Plats.Last();
}

// deplace une plateforme ; si le marcheur est pose dessus, il est entraine
void AMzParcoursLave::Placer(FPlat& P, float U, float V, float Top, AMzMarcheur* M)
{
	const FVector Avant = P.C->GetComponentLocation();
	P.U = U; P.V = V; P.Top = Top;
	P.C->SetRelativeLocation(FVector(U, -V, Top - P.Haut * 0.5f) * 100.f); MajHabit(P);
	if (M && M->SolComp == P.C) { const FVector D = P.C->GetComponentLocation() - Avant; M->Pousser(FVector(D.X, D.Y, 0)); }
}

// La nappe de lave : une grille fine, creusee en entonnoir a l'endroit du tourbillon.
// UV0 = (u, v) en metres ; UV1 = position par rapport au centre du tourbillon, en rayons (au-dela de 1 : lave calme).
void AMzParcoursLave::ConstruireLave()
{
	Lave = NewObject<UProceduralMeshComponent>(this); Lave->SetMobility(EComponentMobility::Movable); Lave->SetupAttachment(RootComponent); Lave->RegisterComponent();
	const float U0 = 5.f, U1 = LEN - 13.f, Pas = 1.f; const int32 Nu = FMath::RoundToInt((U1 - U0) / Pas) + 1, Nv = FMath::RoundToInt(2.f * LARG / Pas) + 1;
	TArray<FVector> P; TArray<int32> Tr; TArray<FVector> N; TArray<FVector2D> A, B; P.Reserve(Nu * Nv);
	for (int32 j = 0; j < Nv; j++) for (int32 i = 0; i < Nu; i++)
	{
		const float U = U0 + i * Pas, V = -LARG + j * Pas, R = FMath::Sqrt(FMath::Square(U - TOUR_U) + V * V) / TOUR_R;
		const float Creux = R < 1.f ? -5.5f * FMath::Pow(1.f - R, 2.2f) : 0.f;
		const float Sol = Zone->Hauteur(X0 + U * Sa + V * Ca, Z0 + U * Ca - V * Sa) - Ly;   // le creux ne descend pas sous le relief (sinon le sable perce)
		P.Add(FVector(U, -V, FMath::Max(Creux, FMath::Min(0.f, Sol + 0.15f))) * 100.f); N.Add(FVector(0, 0, 1)); A.Add(FVector2D(U, V)); B.Add(FVector2D((U - TOUR_U) / TOUR_R, V / TOUR_R));
	}
	for (int32 j = 0; j + 1 < Nv; j++) for (int32 i = 0; i + 1 < Nu; i++) { const int32 a = j * Nu + i, b = a + 1, c = a + Nu, d = c + 1; Tr.Append({ a, b, c, b, d, c }); } // face du dessus seulement (la nappe ne se voit jamais par-dessous)
	Lave->CreateMeshSection(0, P, Tr, N, A, B, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
	Lave->SetCollisionEnabled(ECollisionEnabled::NoCollision); Lave->SetCastShadow(false);
	UMaterialInterface* Ml = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzLave.M_MzLave"));
	if (Ml)
	{
		auto* Coulee = UMaterialInstanceDynamic::Create(Ml, this);
		Coulee->SetScalarParameterValue(TEXT("Eclat"), 0.76f);
		Lave->SetMaterial(0, Coulee);
	}
	else if (Feu) Lave->SetMaterial(0, Feu);
}

void AMzParcoursLave::Construire(AMzZone* Zo)
{
	Zone = Zo; X0 = SITE_X; Z0 = SITE_Z; Sa = FMath::Sin(SITE_A); Ca = FMath::Cos(SITE_A);
	Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")); Cylindre = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	Boule = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")); Cone = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cone.Cone"));
	Teinte = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzTeinte.M_MzTeinte"));
	Secours = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzPierre.M_MzPierre")); Feu = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzLanterne.M_MzLanterne"));
	if (!Teinte) UE_LOG(LogTemp, Warning, TEXT("MozaPilote lave : M_MzTeinte absent (lancer Scripts/mz_lave.py dans l'editeur) ; materiaux de secours"));
	Ly = NiveauLave();
	SetActorLocationAndRotation(FVector(X0 * 100.f, Z0 * 100.f, Ly * 100.f), FRotator(0, Cap(), 0));
	const FLinearColor Basalte(0.035f, 0.028f, 0.026f), BasalteC(0.09f, 0.065f, 0.055f), Braise(0.3f, 0.07f, 0.03f), Or(0.75f, 0.52f, 0.16f), Rouge(0.42f, 0.04f, 0.02f), FeuC(1.f, 0.42f, 0.08f);
	ConstruireLave();
	// la cuve de basalte, ses dents, les escaliers (marches de 40 cm : le marcheur les monte sans sauter)
	Pave(LEN * 0.5f - 4.f, -LARG - 1.5f, LEN * 0.5f + 5.f, 1.5f, 0.7f, FOND, Basalte); Pave(LEN * 0.5f - 4.f, LARG + 1.5f, LEN * 0.5f + 5.f, 1.5f, 0.7f, FOND, Basalte);
	iDepart = Plats.Num(); Pave(-1.f, 0.f, 7.f, LARG + 3.f, 1.2f, FOND, BasalteC);
	for (int32 i = 1; i <= 60; i++) Pave(-8.f - (i - 1) * 0.8f - 0.4f, 0.f, 0.4f, 5.f, 1.2f - i * 0.4f, FOND, BasalteC);
	iArrivee = Plats.Num(); Pave(LEN - 6.f, 0.f, 7.f, LARG + 3.f, 1.5f, FOND, BasalteC);
	for (int32 i = 1; i <= 60; i++) Pave(LEN + 1.f + (i - 1) * 0.8f + 0.4f, 0.f, 0.4f, 5.f, 1.5f - i * 0.4f, FOND, BasalteC);
	// portique du depart, colonnes et flammes de l'arrivee
	// (portique et braseros : voir ConstruireDecor ; seules les flammes, animees ici, sont creees maintenant)
	for (float V : { -5.f, 5.f }) Flammes.Add(Forme(Cone, FVector(LEN - 9.f, V, 5.6f), FVector(1.6f, 1.6f, 2.2f), FeuC, 14.f, false));
	(void)Rouge; (void)Or;

	// 1. pierres de gue
	Pierre(11.f, 0.f, 2.4f, 0.9f, -3.f, BasalteC); Pierre(17.5f, 2.5f, 2.2f, 0.9f, -3.f, BasalteC); Pierre(24.f, -1.5f, 2.2f, 0.9f, -3.f, BasalteC);
	// 2. les trois marches : saut (3,1 m), double saut (7,2 m), triple saut (13,7 m)
	Pave(31.f, 0.f, 2.6f, 2.6f, 3.1f, -3.f, Basalte); Pave(39.f, 0.f, 2.6f, 2.6f, 7.2f, -3.f, Basalte);
	iTour = Plats.Num(); Pave(47.5f, 0.f, 3.f, 3.f, 13.7f, -3.f, Basalte);
	// des pastilles de braise sur le flanc de chaque marche : une, deux, trois = le nombre de sauts
	for (int32 m = 0; m < 3; m++) for (int32 k = 0; k <= m; k++) { const float U = m == 0 ? 31.f : m == 1 ? 39.f : 47.5f, D = m == 2 ? 3.f : 2.6f, Top = m == 0 ? 3.1f : m == 1 ? 7.2f : 13.7f;
		Forme(Boule, FVector(U - D - 0.05f, (k - m * 0.5f) * 1.1f, Top - 0.8f), FVector(0.28f, 0.45f, 0.45f), FLinearColor(.12f,.038f,.004f), .38f, false); }
	// 3. deux dalles qui glissent d'un bord a l'autre
	Pave(57.f, 0.f, 2.6f, 2.6f, 10.5f, 9.7f, Or, 0.1f).Genre = 1; Plats.Last().Phase = 0.f;
	Pave(66.f, 0.f, 2.6f, 2.6f, 7.5f, 6.7f, Or, 0.1f).Genre = 1; Plats.Last().Phase = 1.f;
	// 4. pierres qui s'enfoncent quand on s'y pose
	Pierre(71.5f, 1.5f, 2.3f, 4.6f, -0.4f, Braise, 0.6f).Genre = 2; Pierre(76.5f, -1.5f, 2.3f, 3.f, -2.f, Braise, 0.6f).Genre = 2; Pierre(81.5f, 0.5f, 2.3f, 1.6f, -3.4f, Braise, 0.6f).Genre = 2;
	// une pierre sure au bord du tourbillon, pour attendre la ronde sans s'enfoncer
	Pierre(86.6f, 0.f, 1.9f, 1.2f, -3.f, BasalteC);
	// 5. le tourbillon : quatre pierres en ronde, un geyser au milieu
	for (int32 i = 0; i < 4; i++) { Ronde.Add(Plats.Num()); FPlat& P = Pierre(TOUR_U - 9.f, 0.f, 2.5f, 1.f, -2.5f, BasalteC); P.Genre = 3; P.Phase = i * PI * 0.5f; }
	Geyser = Forme(Cylindre, FVector(TOUR_U, 0.f, -4.f), FVector(3.2f, 3.2f, 1.f), FeuC, 16.f, false);
	// 6. pierres de sortie, et les boules de feu qui sautent entre elles
	Pierre(118.5f, 0.f, 2.4f, 1.f, -3.f, BasalteC); Pierre(125.5f, 0.f, 2.4f, 1.f, -3.f, BasalteC);
	for (float U : { 122.f, 129.3f }) Boules.Add(Forme(Boule, FVector(U, 0.f, -3.f), FVector(2.1f, 2.1f, 2.1f), FeuC, 18.f, false));

	// le ciel de l'arrivee : le prenom en cases de feu (5 m chacune), face au joueur, et les etincelles
	Lettres = NewObject<UInstancedStaticMeshComponent>(this); Lettres->SetMobility(EComponentMobility::Movable); Lettres->SetStaticMesh(Cube); Lettres->SetupAttachment(RootComponent); Lettres->RegisterComponent();
	Lettres->SetCollisionEnabled(ECollisionEnabled::NoCollision); Lettres->SetCastShadow(false);
	Etincelles = NewObject<UInstancedStaticMeshComponent>(this); Etincelles->SetMobility(EComponentMobility::Movable); Etincelles->SetStaticMesh(Boule); Etincelles->SetupAttachment(RootComponent); Etincelles->RegisterComponent();
	Etincelles->SetCollisionEnabled(ECollisionEnabled::NoCollision); Etincelles->SetCastShadow(false);
	// lettres et etincelles tres lumineuses : hors de l'eclairage global (Lumen), sinon elles teignent le heros en or pendant la fete
	for (UInstancedStaticMeshComponent* I : { Lettres, Etincelles }) { I->bAffectDynamicIndirectLighting = false; I->bAffectDistanceFieldLighting = false; I->SetVisibleInRayTracing(false); }
	if (Teinte) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Teinte, this); D->SetVectorParameterValue(TEXT("Couleur"), FLinearColor(1.f, 0.62f, 0.14f)); D->SetScalarParameterValue(TEXT("Emissif"), 16.f); Lettres->SetMaterial(0, D); Etincelles->SetMaterial(0, D); }
	else if (Feu) { Lettres->SetMaterial(0, Feu); Etincelles->SetMaterial(0, Feu); }
	{
		const FString Nom(PRENOM); const float Case = 5.f, LargeurL = 6.f * Case, Total = Nom.Len() * LargeurL - Case;
		// on ecrit colonne par colonne, de gauche a droite (le joueur regarde vers +u : sa droite est le +Y local)
		for (int32 l = 0; l < Nom.Len(); l++) { const TCHAR* G = Glyphe(FChar::ToUpper(Nom[l]));
			for (int32 c = 0; c < 5; c++) for (int32 r = 0; r < 7; r++) if (G[r * 5 + c] == '#')
				CasesLettres.Add(FTransform(FRotator::ZeroRotator, FVector(LEN + 190.f, -Total * 0.5f + l * LargeurL + c * Case + Case * 0.5f, 24.f + (6 - r) * Case) * 100.f, FVector(1.2f, Case * 0.94f, Case * 0.94f))); }
	}
	Gerbes.SetNum(640);
	for (int32 i = 0; i < Gerbes.Num(); i++) Etincelles->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0, 0, -100000.f), FVector(0.01f)));

	ConstruireDecor();

	// robot d'essai : l'ordre des plateformes a atteindre
	bRobot = FParse::Param(FCommandLine::Get(), TEXT("MzLaveRobot"));
	if (!bRobot)
	{
		FString Valeur;
		if (FFileHelper::LoadFileToString(Valeur, *(FPaths::ProjectSavedDir() / TEXT("ZimaRecord.txt"))))
		{
			float Secondes = 0.f;
			if (LexTryParseString(Secondes,*Valeur) && FMath::IsFinite(Secondes) && Secondes > 0.f)
			{
				MeilleurTemps = Secondes;
				AllumerSceau();
			}
		}
	}
	if (bRobot) for (int32 i = 0; i < Plats.Num(); i++) { const FPlat& P = Plats[i]; if (i != iDepart && i != iArrivee && P.Haut < 30.f && P.U > 8.f && P.U < LEN - 14.f && (P.Genre != 3 || i == Ronde[0])) RobotOrdre.Add(i); }
	RobotOrdre.Sort([this](const int32& A, const int32& B) { return Plats[A].U < Plats[B].U; });
	// la ronde vient apres les pierres qui s'enfoncent, avant les pierres de sortie : son u de depart (91) la range bien
	RobotOrdre.Add(iArrivee);
	UE_LOG(LogTemp, Display, TEXT("MozaPilote lave : parcours pose dans %s, lave a %.1f m, %d pieces"), *Zo->Nom, Ly, Pieces.Num());
}

void AMzParcoursLave::AuDepart(AMzMarcheur* M) { M->Teleporter(Monde(-2.f, 0.f, 1.25f) / 100.f, Cap()); }

void AMzParcoursLave::Chute(AMzMarcheur* M, const TCHAR* Quoi)
{
	{ float U, V; Local(M->PiedsM(), U, V); Gerbe(FVector(U, V, 0.3f), 50, FLinearColor(1.f, 0.4f, 0.06f), 6.f, 6.f, 1.3f);   // eclaboussure de la chute dans la lave
	  if (Eclair) { Eclair->SetRelativeLocation(FVector(U, -V, 3.f) * 100.f); Eclair->SetLightColor(FLinearColor(1.f, 0.4f, 0.08f)); EclairE = 0.8f; } }
	Chutes++; Chrono = 0.f; bPorteTour = bPorteRonde = false; bParti = false; AuDepart(M);
	Message = Quoi; TempsMsg = 3.5f;
	if (APlayerController* PC = Cast<APlayerController>(M->GetController())) PC->ClientSetCameraFade(true, FColor(255, 90, 10), FVector2D(0.85f, 0.f), 0.7f, false, false);
	if (bRobot)
	{
		Noter(FString::Printf(TEXT("CHUTE : %s (etape %d)"), Quoi, RobotEtape));
		RobotEtape = 0;
		M->bRobotSaut = false;
		M->RobotAv = 0.f;
	}
}

// Deux soleils de verre sur la face intérieure des montants. Rien dans la voie de saut.
void AMzParcoursLave::AllumerSceau()
{
	for (float V : {-4.f,4.f})
	{
		const FVector Centre(4.48f,V,3.34f);
		for (int32 I=0; I<10; ++I)
		{
			const float A = I*36.f;
			const FVector Pointe = FRotator(0,0,A).RotateVector(FVector(0,0,.32f));
			Forme(Cube,Centre+FVector(0,-Pointe.Y,Pointe.Z),FVector(.06f,.071f,.32f),
				FLinearColor(.94f,.42f,.08f),1.25f,false)->SetRelativeRotation(FRotator(0,0,A));
		}
		Forme(Cube,Centre,FVector(.085f,.23f,.23f),FLinearColor(.08f,.76f,1.f),1.9f,false)
			->SetRelativeRotation(FRotator(0,0,45));
	}
}

void AMzParcoursLave::Arriver(AMzMarcheur* M)
{
	bParti = false; TempsFete = 0.001f; LettresPosees = 0; Lettres->ClearInstances(); M->Feter(11.f);
	const int32 S = FMath::FloorToInt(Chrono);
	const FString Bilan = Chutes ? FString::Printf(TEXT("%d chute%s"), Chutes, Chutes > 1 ? TEXT("s") : TEXT("")) : FString(TEXT("sans une seule chute"));
	Message = FString::Printf(TEXT("Traversée réussie en %d min %02d s, %s !"), S / 60, S % 60, *Bilan); TempsMsg = 9.f;
	// Une capture de fête et le robot ne doivent jamais modifier le record du joueur.
	if (!bRobot && bPorteTour && bPorteRonde && Chrono>0.f && (MeilleurTemps<=0.f || Chrono<MeilleurTemps))
	{
		const bool bPremier = MeilleurTemps<=0.f;
		MeilleurTemps = Chrono;
		if (bPremier) AllumerSceau();
		Message += bPremier ? TEXT("  Sceaux de Zima allumés") : TEXT("  Nouveau record !");
		if (!FFileHelper::SaveStringToFile(FString::SanitizeFloat(Chrono),*(FPaths::ProjectSavedDir() / TEXT("ZimaRecord.txt"))))
			Message += TEXT(" (non enregistré)");
	}
	if (bRobot) Noter(FString::Printf(TEXT("ARRIVEE en %.1f s, %d chute(s)"), Chrono, Chutes));
}

// sauts de joie (dans le marcheur), prenom qui s'ecrit case par case, gerbes d'etincelles
void AMzParcoursLave::Fete(float Dt, AMzMarcheur* M)
{
	TempsFete += Dt; const float F = TempsFete;
	// a l'arrivee, le heros saute en plein soleil couchant devant un sol sombre : l'exposition automatique le surexposait
	// et le rouge virait a l'orange dore. La camera baisse l'exposition pendant la fete.
	M->BiaisExpo = -1.3f * FMath::SmoothStep(0.f, 0.6f, F);
	const int32 Voulu = FMath::Clamp(FMath::FloorToInt((F - 1.5f) / 4.f * CasesLettres.Num()), 0, CasesLettres.Num());
	while (LettresPosees < Voulu)
	{	// la case s'allume et laisse tomber quelques etincelles
		const FTransform& Tc = CasesLettres[LettresPosees++]; Lettres->AddInstance(Tc);
		if (LettresPosees % 2 == 0) Gerbe(FVector(Tc.GetLocation().X, -Tc.GetLocation().Y, Tc.GetLocation().Z) / 100.f, 3, FLinearColor(1.f, 0.7f, 0.3f), 1.5f, -2.f, 2.2f);
	}
	ProchaineGerbe -= Dt;
	if (F < 30.f && ProchaineGerbe <= 0.f)
	{
		const bool bBouquet = F > 25.f;   // bouquet final : les gerbes s'enchainent, plus hautes et plus larges
		ProchaineGerbe = bBouquet ? 0.09f + FMath::FRand() * 0.08f : 0.35f + FMath::FRand() * 0.4f;
		static const FLinearColor Palette[] = { FLinearColor(1.f, 0.75f, 0.25f), FLinearColor(1.f, 0.15f, 0.05f), FLinearColor(1.f, 0.2f, 0.7f), FLinearColor(0.2f, 0.7f, 1.f), FLinearColor(0.35f, 1.f, 0.3f), FLinearColor(1.f, 1.f, 0.9f), FLinearColor(0.7f, 0.3f, 1.f) };
		const FVector C(LEN + 120.f + FMath::FRand() * 50.f, (FMath::FRand() - 0.5f) * 220.f, 25.f + FMath::FRand() * 70.f);
		const FLinearColor Co = Palette[FMath::RandRange(0, 6)];
		Gerbe(C + FVector(0, 0, bBouquet ? 20.f : 0.f), bBouquet ? 44 : 60, Co, (bBouquet ? 14.f : 10.f) + FMath::FRand() * 8.f, 3.f, 2.0f);
		// pas d'eclair de lumiere pour les feux d'artifice : repete pendant le bouquet, il teignait le heros en orange dore
	}
	if (LettresPosees == CasesLettres.Num() && CasesLettres.Num() && FMath::FRand() < Dt * 6.f)
	{	// une fois le nom ecrit, des paillettes d'or scintillent sur les lettres
		const FVector L = CasesLettres[FMath::RandRange(0, CasesLettres.Num() - 1)].GetLocation() / 100.f;
		Gerbe(FVector(L.X, -L.Y, L.Z), 4, FLinearColor(1.f, 0.82f, 0.4f), 2.f, 0.5f, 1.2f);
	}
	if (F > 38.f) { TempsFete = 0; M->BiaisExpo = 0.f; Lettres->ClearInstances(); LettresPosees = 0; Chutes = 0; }
}

void AMzParcoursLave::Tick(float Dt)
{
	Super::Tick(Dt);
	if (!Zone) return;
	AMzMarcheur* M = Cast<AMzMarcheur>(UGameplayStatics::GetPlayerPawn(this, 0));
	APlayerController* PC = M ? Cast<APlayerController>(M->GetController()) : nullptr;
	if (!M || !PC) return;
	Dt = FMath::Min(Dt, 0.05f); T += Dt;
	// la lave suit le relief quand le niveau de la zone change
	{ const float N = NiveauLave(); if (FMath::Abs(N - Ly) > 0.01f) { float U, V; Local(M->PiedsM(), U, V); const bool bIci = U > -10.f && U < LEN + 4.f && FMath::Abs(V) < LARG + 4.f;
		if (bIci) M->Pousser(FVector(0, 0, (N - Ly) * 100.f)); Ly = N; FVector L = GetActorLocation(); L.Z = Ly * 100.f; SetActorLocation(L); MajLaveZ(); } }
	// animation des pieces
	for (FPlat& P : Plats)
	{
		if (P.Genre == 1) Placer(P, P.U, (P.Phase > 0.5f ? -1.f : 1.f) * FMath::Sin(T * 0.8f + P.Phase * 0.6f) * 7.f, P.Top, M);
		else if (P.Genre == 3) { const float A = T * 0.42f + P.Phase; Placer(P, TOUR_U - FMath::Cos(A) * 9.f, FMath::Sin(A) * 9.f, P.Top, M); }
		else if (P.Genre == 2)
		{
			if (M->SolComp == P.C) P.E = FMath::Max(P.E, 0.001f);
			if (P.E > 0.f) { P.E += Dt; if (P.E > 4.2f) P.E = 0.f; }
			const float K = P.E < 1.f ? 0.f : P.E < 2.7f ? (P.E - 1.f) * 2.6f : P.E < 3.4f ? 4.42f : FMath::Max(0.f, 4.42f * (1.f - (P.E - 3.4f) / 0.8f));
			if (P.Phase < 0.5f) { P.Phase = 1.f; P.Rayon = P.Top; }   // P.Rayon garde ici la hauteur de repos (le rayon ne sert plus)
			P.C->SetRelativeLocation(FVector(P.U, -P.V, P.Rayon - K - P.Haut * 0.5f) * 100.f); P.Top = P.Rayon - K; MajHabit(P);
		}
	}
	{ const float Ph = FMath::Fmod(T, 5.f) / 5.f; GeyserH = Ph < 0.55f ? 0.f : FMath::Sin((Ph - 0.55f) / 0.45f * PI) * 13.f;
	  Geyser->SetVisibility(GeyserH > 0.2f); Geyser->SetRelativeScale3D(FVector(3.2f, 3.2f, GeyserH + 5.f)); Geyser->SetRelativeLocation(FVector(TOUR_U, 0.f, -5.f + (GeyserH + 5.f) * 0.5f) * 100.f); }
	for (int32 i = 0; i < Boules.Num(); i++)
	{	// la boule bondit pendant 1,5 s, puis reste 1,3 s sous la lave : c'est le moment de passer
		const float Tb = FMath::Fmod(T + i * 1.4f, 2.8f) / 2.8f, H = Tb < 0.54f ? -2.f + FMath::Sin(Tb / 0.54f * PI) * 9.f : -3.f;
		FVector L = Boules[i]->GetRelativeLocation(); L.Z = H * 100.f; Boules[i]->SetRelativeLocation(L); Boules[i]->SetRelativeRotation(FRotator(T * 170.f, 0, 0));
	}
	for (int32 i = 0; i < Flammes.Num(); i++) Flammes[i]->SetRelativeScale3D(FVector(1.6f * (1.f + 0.2f * FMath::Sin(T * 9.f + i)), 1.6f * (1.f + 0.2f * FMath::Cos(T * 8.f + i)), 2.2f * (1.f + 0.3f * FMath::Sin(T * 7.f + i * 2.f))));
	// etincelles
	for (int32 i = 0; i < Gerbes.Num(); i++)
	{
		FEtincelle& E = Gerbes[i]; if (E.Vie <= -1.f) continue;
		if (E.Vie > 0.f) { E.Vie -= Dt; E.V.Z -= 7.f * Dt; E.P += E.V * Dt; }
		const bool bFin = E.Vie <= 0.f; if (bFin) E.Vie = -2.f;
		Etincelles->UpdateInstanceTransform(i, FTransform(FRotator::ZeroRotator, bFin ? FVector(0, 0, -100000.f) : FVector(E.P.X, E.P.Y, E.P.Z) * 100.f, FVector(bFin ? 0.01f : FMath::Clamp(E.Vie / E.Vie0 * 1.6f, 0.15f, 1.f) * E.Taille)), false, i == Gerbes.Num() - 1, false);
	}

	AnimerDecor(Dt, M);

	// ---- le jeu ----
	const bool bTouche = PC->IsInputKeyDown(EKeys::L) || PC->IsInputKeyDown(EKeys::Gamepad_DPad_Right);
	if (!bDemarre && T > 1.5f) { bDemarre = true; if (bRobot || FParse::Param(FCommandLine::Get(), TEXT("MzLave")))
		{ AuDepart(M); float Uv = 0; if (FParse::Value(FCommandLine::Get(), TEXT("MzLaveVue="), Uv)) { float Hv = 16.f, DecalageVue = 0.f;
			  FParse::Value(FCommandLine::Get(), TEXT("MzLaveHaut="), Hv);
			  FParse::Value(FCommandLine::Get(), TEXT("MzLaveCote="), DecalageVue);
			  float AzVue = 0.f;
			  FParse::Value(FCommandLine::Get(), TEXT("MzTourne="), AzVue);
			  M->Teleporter(Monde(Uv, DecalageVue, Hv) / 100.f, Cap()+AzVue);
			  M->SetActorHiddenInGame(true);
			  float Tg = -35.f; FParse::Value(FCommandLine::Get(), TEXT("MzTangage="), Tg); M->Figer(Tg); }   // vue fixe au-dessus du lac : pas de chute dans la lave
		  float Us = 0; if (FParse::Value(FCommandLine::Get(), TEXT("MzLaveSur="), Us))
		  {	// -MzLaveSur=<u> : poser le heros sur la plateforme la plus proche de u (essais et captures rasantes)
			  int32 b = 0; for (int32 i = 1; i < Plats.Num(); i++) if (FMath::Abs(Plats[i].U - Us) + FMath::Abs(Plats[i].V) < FMath::Abs(Plats[b].U - Us) + FMath::Abs(Plats[b].V)) b = i;
			  M->Teleporter(Monde(Plats[b].U, Plats[b].V, Plats[b].Top + 0.05f) / 100.f, Cap()); float Tg = -8.f; FParse::Value(FCommandLine::Get(), TEXT("MzTangage="), Tg); M->Figer(Tg); M->Liberer();
		  }
		  if (FParse::Param(FCommandLine::Get(), TEXT("MzLaveFete"))) { M->Teleporter(Monde(LEN - 8.f, 0.f, 1.6f) / 100.f, Cap()); Arriver(M); } } }
	if (bTouche && !bL)
	{
		bParti = bPorteTour = bPorteRonde = false; Chrono = TempsMsg = TempsFete = 0.f;
		M->Feter(0.f); M->BiaisExpo = 0.f; Lettres->ClearInstances(); LettresPosees = 0; AuDepart(M);
	}
	bL = bTouche;
	TempsMsg = FMath::Max(0.f, TempsMsg - Dt);
	bProche = false;
	if (M->EnVol() || PC->WasInputKeyJustPressed(EKeys::F2) || PC->WasInputKeyJustPressed(EKeys::F3) || PC->WasInputKeyJustPressed(EKeys::F4))
	{
		bParti = bPorteTour = bPorteRonde = false;
		Chrono = 0.f;
		return;
	}
	const FVector Pied = M->PiedsM(); float U, V; Local(Pied, U, V);
	if (U < -80.f || U > LEN + 80.f || FMath::Abs(V) > 110.f) { if (TempsFete > 0.f) { TempsFete = 0; M->BiaisExpo = 0.f; Lettres->ClearInstances(); LettresPosees = 0; } return; }
	const bool bDedans = U > 5.f && U < LEN - 13.f && FMath::Abs(V) < LARG;
	bSurGue = U < 23.f;
	bProche = U > -12.f && U < LEN + 12.f && FMath::Abs(V) < LARG + 6.f;
	if (!bParti && TempsFete <= 0.f && bDedans && U < 20.f) { bParti = true; Chrono = 0; bPorteTour = bPorteRonde = false; }
	if (bParti) { Chrono += Dt; if (bDedans) { if (U > 47.5f) bPorteTour = true; if (U > TOUR_U) bPorteRonde = true; } }
	if (TempsFete <= 0.f)
	{
		if (bDedans && Pied.Z < Ly + 0.2f) { Chute(M, FMath::Sqrt(FMath::Square(U - TOUR_U) + V * V) < TOUR_R ? TEXT("Avale par le tourbillon !") : TEXT("Dans la lave !")); return; }
		if (GeyserH > 1.f && FMath::Sqrt(FMath::Square(U - TOUR_U) + V * V) < 2.6f && Pied.Z < Ly + GeyserH) { Chute(M, TEXT("Brule par le geyser !")); return; }
		for (UStaticMeshComponent* B : Boules) if (FVector::Dist(B->GetComponentLocation() / 100.f, Pied + FVector(0, 0, 0.9f)) < 1.6f) { Chute(M, TEXT("Brule !")); return; }
	}
	if (bParti && U > LEN - 13.f && M->AuSol() && M->SolComp == Plats[iArrivee].C)
	{
		if (bPorteTour && bPorteRonde) Arriver(M);
		else { bParti = false; Message = TEXT("Traversez le lac sans contourner les épreuves."); TempsMsg = 5.f; }
	}
	if (TempsFete > 0.f) Fete(Dt, M);
	if (bRobot) Robot(Dt, M);
}

// Robot d'essai : traverse le parcours avec les memes regles que le joueur (il vise la plateforme suivante, saute, ressaute au
// sommet de sa courbe s'il est trop bas, attend qu'une boule de feu retombe). Journal dans Saved/MzLave.txt, puis quitte.
void AMzParcoursLave::Robot(float Dt, AMzMarcheur* M)
{
	M->bRobot = true; M->RobotAv = 0.f; RobotTemps += Dt;
	APlayerController* PC = Cast<APlayerController>(M->GetController());
	if (RobotFin >= 0.f)
	{
		RobotFin += Dt;
		FString Cap1; if (RobotFin > 7.f && RobotFin - Dt <= 7.f && FParse::Value(FCommandLine::Get(), TEXT("MzLaveCapture="), Cap1)) FScreenshotRequest::RequestScreenshot(Cap1, false, false);
		if (RobotFin > 9.f) { Noter(TEXT("FIN")); UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false); }
		return;
	}
	if (T < 4.f) return;   // le monde finit de se poser
	if (TempsFete > 0.f) { Noter(FString::Printf(TEXT("REUSSI : parcours traverse en %.1f s de jeu, %d chute(s)"), Chrono, Chutes)); RobotFin = 0.f; return; }
	if (Chutes >= 6 || RobotTemps > 400.f) { Noter(FString::Printf(TEXT("ECHEC : %d chutes, bloque a l'etape %d apres %.0f s"), Chutes, RobotEtape, RobotTemps)); RobotFin = 7.5f; return; }
	if (RobotEtape >= RobotOrdre.Num()) return;
	const int32 iC = RobotOrdre[RobotEtape]; const FVector Pied = M->PiedsM();
	// la ronde : on vise la pierre la plus proche, on y reste jusqu'a ce qu'elle soit passee de l'autre cote
	int32 iV = iC;
	if (Plats[iC].Genre == 3) { float Dm = 1e9f; for (int32 r : Ronde) { const FVector C = Plats[r].C->GetComponentLocation() / 100.f; const float D = FVector2D(C.X - Pied.X, C.Y - Pied.Y).Size(); if (D < Dm) { Dm = D; iV = r; } } }
	const FPlat& P = Plats[iV]; const FVector C = P.C->GetComponentLocation() / 100.f; const float TopM = Ly + P.Top;
	const FVector2D D(C.X - Pied.X, C.Y - Pied.Y); const float Dist = D.Size();
	const bool bSur = M->AuSol() && M->SolComp == P.C;
	if (bSur && P.Genre == 3)
	{	// on se laisse porter jusqu'a l'autre cote du tourbillon, sans bouger
		if (P.U < TOUR_U + 7.5f) return;
		Noter(FString::Printf(TEXT("etape %d : ronde traversee a %.1f s"), RobotEtape, RobotTemps)); RobotEtape++; return;
	}
	if (bSur && (iC == iArrivee || Dist < 1.6f))
	{
		Noter(FString::Printf(TEXT("etape %d atteinte (u %.1f, sommet %.1f m) a %.1f s"), RobotEtape, P.U, P.Top, RobotTemps)); RobotEtape++; return;
	}
	M->RobotLacet = FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X));
	// une boule de feu sur le chemin : on attend qu'elle vienne de retomber
	bool bAttendre = false;
	for (int32 i = 0; i < Boules.Num() && i < 2; i++)
	{
		const FVector B = Boules[i]->GetComponentLocation() / 100.f; const FVector2D Mi((Pied.X + C.X) * 0.5f, (Pied.Y + C.Y) * 0.5f);
		// la boule vient de retomber : elle reste 1,3 s sous la lave, on a 1 s pour passer
		const float H = B.Z - Ly; if (H < -2.5f && BouleAvant[i] > -2.5f) BouleLibre[i] = 1.f; BouleAvant[i] = H; BouleLibre[i] -= Dt;
		if (M->AuSol() && FVector2D(B.X - Mi.X, B.Y - Mi.Y).Size() < 5.f && BouleLibre[i] <= 0.f) bAttendre = true;
	}
	if (bAttendre) return;
	const float Portee = iC == iArrivee ? 17.f : P.Genre == 3 ? 7.f : 13.f;
	if (M->AuSol())
	{
		// d'abord jusqu'au bord de la plateforme ou l'on est (face a la cible), puis le saut quand la cible est a portee
		bool bBord = true;
		for (const FPlat& Q : Plats) if (Q.C == M->SolComp && &Q != &P) { const FVector Cq = Q.C->GetComponentLocation() / 100.f; bBord = FVector2D(Pied.X - Cq.X, Pied.Y - Cq.Y).Size() > Q.Rayon - 0.9f || Q.Genre == 2; }
		if (bSur) M->RobotAv = 1.f;                 // deja dessus : on gagne le milieu
		else if (!bBord) M->RobotAv = 1.f;
		else if (Dist < Portee) { M->bRobotSaut = true; M->RobotAv = 1.f; }
	}
	else
	{
		M->RobotAv = Dist > 0.6f ? 1.f : 0.f;
		if (M->VitesseZ() < 60.f && M->SautsEnReserve() > 0 && (Pied.Z < TopM + 0.4f || (Pied.Z < TopM + 3.f && Dist > P.Rayon + 2.5f))) M->bRobotSaut = true;
	}
}

FString AMzParcoursLave::Consigne() const
{
	if (TempsMsg > 0.f) return Message;
	if (TempsFete > 0.f) return TEXT("Traversée réussie !");
	if (!bParti || bSurGue) return TEXT("Sautez sur les trois îlots, puis gravissez la tour.");
	if (!bPorteTour) return TEXT("Franchissez les marches avec le triple saut.");
	return bPorteRonde ? TEXT("Visez la plateforme entre les deux flammes.") : TEXT("Passez le tourbillon en évitant le geyser.");
}
