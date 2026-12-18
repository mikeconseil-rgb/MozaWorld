#include "MzMarcheur.h"
#include "Misc/App.h"
#include "MzCathedrale.h"
#include "ProceduralMeshComponent.h"
#include "MzModeDeJeu.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "UnrealClient.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/PointLightComponent.h"
#include "MzZone.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimSequence.h"

static const float OEIL = 170.f;      // cm au-dessus des pieds
static const float MARCHE = 45.f;     // plus haute marche franchie sans sauter (cm)
// Sauts, memes valeurs que la version web : pesanteur 24 m/s2, elans 11,5 / 10,5 / 12 m/s, soit environ 2,7 m, 5 m et 8 m de haut.
static const float PESANTEUR = 2400.f, SAUT1 = 1150.f, SAUT2 = 1050.f, SAUT3 = 1200.f;
// Arnaud saute plus haut : elan x 1,2, comme sur le web (environ 3,6 m, 6,6 m et 10,5 m).
static const float SAUT_ARNAUD = 1.2f;

AMzMarcheur::AMzMarcheur()
{
	PrimaryActorTick.bCanEverTick = true;
	// La position de l'acteur reste celle de l'oeil (1,70 m au-dessus des pieds), comme avant : la camera recule derriere lui.
	Oeil = CreateDefaultSubobject<USceneComponent>(TEXT("Oeil"));
	RootComponent = Oeil;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Oeil);
	Corps = CreateDefaultSubobject<USceneComponent>(TEXT("Corps"));
	Corps->SetupAttachment(Oeil); Corps->SetUsingAbsoluteRotation(true);
	Bassin = CreateDefaultSubobject<USceneComponent>(TEXT("Bassin"));
	Bassin->SetupAttachment(Corps);
}

// Le heros, en volumes simples (cubes et sphere du moteur) : tunique rouge, comme dans la version web. Sans collision.
void AMzMarcheur::ConstruireCorps()
{
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Boule = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	UStaticMesh* Cyl = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzTeinte.M_MzTeinte"));
	TMap<uint32, UMaterialInstanceDynamic*> Mats;
	auto Piece = [&](USceneComponent* Parent, UStaticMesh* M, const FVector& PosCm, const FVector& TailleCm, const FLinearColor& Co, float Rug = 0.6f)
	{
		UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this); C->SetStaticMesh(M); C->SetupAttachment(Parent); C->RegisterComponent();
		C->SetRelativeLocation(PosCm); C->SetRelativeScale3D(TailleCm / 100.f); C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetCastShadow(true);
		if (Base)
		{
			const uint32 Cle = GetTypeHash(Co) ^ GetTypeHash(Rug); UMaterialInstanceDynamic*& D = Mats.FindOrAdd(Cle);
			if (!D) { D = UMaterialInstanceDynamic::Create(Base, this); D->SetVectorParameterValue(TEXT("Couleur"), Co); D->SetScalarParameterValue(TEXT("Rugosite"), Rug); D->SetScalarParameterValue(TEXT("Contour"), 0.45f); }
			C->SetMaterial(0, D);
		}
		return C;
	};
	auto Pivot = [&](USceneComponent* Parent, const FVector& PosCm) { USceneComponent* S = NewObject<USceneComponent>(this); S->SetupAttachment(Parent); S->RegisterComponent(); S->SetRelativeLocation(PosCm); return S; };
	const FLinearColor Rouge(0.5f, 0.05f, 0.035f), RougeF(0.3f, 0.025f, 0.02f), Peau(0.78f, 0.52f, 0.38f), Brun(0.1f, 0.06f, 0.035f), Cuir(0.18f, 0.1f, 0.05f), Or(0.85f, 0.55f, 0.12f), Noir(0.01f, 0.01f, 0.01f), Echarpe0(0.95f, 0.62f, 0.08f);
	// le Bassin est a 95 cm des pieds ; formes arrondies (spheres et cylindres), devant = +X
	Piece(Bassin, Boule, FVector(0, 0, 4), FVector(28, 36, 26), Cuir);                // bassin
	Piece(Bassin, Boule, FVector(0, 0, 30), FVector(28, 36, 50), Rouge);              // ventre
	Piece(Bassin, Boule, FVector(4, 0, 40), FVector(26, 40, 26), Rouge);              // poitrine modelee
	Piece(Bassin, Boule, FVector(0, 0, 45), FVector(28, 46, 26), Rouge);              // epaules
	Piece(Bassin, Cyl, FVector(0, 0, 9), FVector(31, 38, 7), Or, 0.3f);               // ceinture
	Piece(Bassin, Boule, FVector(15, 0, 9), FVector(5, 8, 8), Or, 0.3f);              // boucle
	Piece(Bassin, Cyl, FVector(0, 0, 58), FVector(11, 11, 10), Peau);                 // cou
	Piece(Bassin, Boule, FVector(0, 0, 73), FVector(25, 23, 27), Peau);               // tete
	Piece(Bassin, Boule, FVector(-2, 0, 80), FVector(27, 25, 17), Brun);              // cheveux
	Piece(Bassin, Boule, FVector(-7, 0, 73), FVector(16, 24, 22), Brun);
	for (int32 c = -1; c <= 1; c += 2) { Piece(Bassin, Boule, FVector(11.2f, c * 4.6f, 74), FVector(2.6f, 2.6f, 3.4f), Noir, 0.2f); Piece(Bassin, Boule, FVector(0, c * 12.f, 73), FVector(4, 3, 6), Peau); }
	Piece(Bassin, Boule, FVector(12.f, 0, 70), FVector(3.5f, 3.f, 4.f), Peau);        // nez
	for (int32 c = -1; c <= 1; c += 2)
	{
		Piece(Bassin, Boule, FVector(10.6f, c * 4.6f, 74.3f), FVector(2.f, 4.6f, 5.f), FLinearColor(0.85f, 0.83f, 0.78f), 0.3f);   // blanc de l'oeil, derriere la pupille
		Piece(Bassin, Cube, FVector(11.6f, c * 5.f, 79.f), FVector(1.2f, 5.f, 1.3f), Brun);                    // sourcils
		Piece(Bassin, Boule, FVector(1, c * 12.8f, 73), FVector(3, 2, 4), FLinearColor(0.75f, 0.45f, 0.35f)); // creux de l'oreille
	}
	Piece(Bassin, Cube, FVector(11.8f, 0, 66.5f), FVector(1.f, 6.f, 1.2f), FLinearColor(0.45f, 0.12f, 0.1f)); // bouche
	for (int32 k = 0; k < 5; k++) Piece(Bassin, Boule, FVector(9.5f - FMath::Abs(k - 2) * 1.2f, (k - 2) * 4.6f, 83.f - (k % 2) * 1.5f), FVector(9, 8, 7), Brun);   // meches de la frange
	Piece(Bassin, Boule, FVector(-4, 0, 86), FVector(24, 24, 14), Brun);              // volume du dessus
	Piece(Bassin, Cyl, FVector(0, 0, 55.5f), FVector(19, 19, 4), RougeF);              // col
	for (int32 c = -1; c <= 1; c += 2) Piece(Bassin, Cube, FVector(11.5f, c * 5.f, 54.f), FVector(3, 8, 6), RougeF);   // pointes du col
	// jambes (pivot a la hanche), bras (pivot a l'epaule) : memes indices qu'avant dans Membres
	for (int32 c = -1; c <= 1; c += 2)
	{
		USceneComponent* J = Pivot(Bassin, FVector(0, c * 10.f, 0)); Membres.Add(J);
		Piece(J, Boule, FVector(0, 0, -2), FVector(19, 19, 19), Brun);                              // hanche arrondie
		Piece(J, Boule, FVector(0, 0, -23), FVector(18, 18, 50), Brun);                             // cuisse effilee
		Piece(J, Cube, FVector(8.6f, 0, -24), FVector(1, 1.6f, 36), Brun * 0.55f);                   // pli du pantalon
		USceneComponent* K = Pivot(J, FVector(0, 0, -47)); Plis.Add(K);                             // genou
		Piece(K, Boule, FVector(0, 0, 0), FVector(14, 14, 14), Brun);
		Piece(K, Boule, FVector(0, 0, -19), FVector(15, 15, 42), Brun);                             // mollet
		Piece(K, Cube, FVector(7.2f, 0, -16), FVector(1, 1.5f, 22), Brun * 0.55f);
		Piece(K, Cyl, FVector(0, 0, -30), FVector(16, 16, 12), Cuir, 0.4f);                         // tige de botte
		Piece(K, Boule, FVector(5, 0, -42), FVector(29, 16, 14), Cuir, 0.4f);                       // botte
		Piece(K, Cube, FVector(5, 0, -47.5f), FVector(28, 14, 3), FLinearColor(0.05f, 0.03f, 0.02f), 0.7f);   // semelle
	}
	for (int32 c = -1; c <= 1; c += 2)
	{
		USceneComponent* B = Pivot(Bassin, FVector(0, c * 26.f, 48)); Membres.Add(B);
		Piece(B, Boule, FVector(0, 0, 0), FVector(17, 17, 17), Rouge); Piece(B, Boule, FVector(0, 0, -15), FVector(13, 13, 32), Rouge);   // epaule ronde, bras effile
		USceneComponent* E = Pivot(B, FVector(0, 0, -30)); Plis.Add(E);                             // coude
		Piece(E, Boule, FVector(0, 0, 0), FVector(10.5f, 10.5f, 10.5f), RougeF); Piece(E, Boule, FVector(0, 0, -13), FVector(11, 11, 28), Peau);
		Piece(E, Cyl, FVector(0, 0, -11), FVector(12, 12, 7), Or, 0.3f);      // brassard
		Piece(E, Boule, FVector(0, 0, -29), FVector(12, 10, 13), Peau);                              // main
		Piece(E, Boule, FVector(4, -c * 4.5f, -25), FVector(5, 5, 8), Peau);                         // pouce
	}
	// echarpe : trois pans en chaine qui flottent derriere
	{
		USceneComponent* P = Pivot(Bassin, FVector(-9.f, 0, 57)); Piece(Bassin, Cyl, FVector(0, 0, 58), FVector(17, 17, 7), Echarpe0, 0.8f);
		for (int32 k = 0; k < 3; k++) { Echarpe.Add(P); Piece(P, Cube, FVector(0, 0, -11), FVector(2.5f, 11.f - k * 1.5f, 22), Echarpe0, 0.8f); P = Pivot(P, FVector(0, 0, -21)); }
	}
}

FVector AMzMarcheur::PiedsM() const { const FVector L = GetActorLocation(); return FVector(L.X, L.Y, L.Z - OEIL) / 100.f; }
void AMzMarcheur::Teleporter(const FVector& PiedM, float LacetDeg)
{
	Elan = FVector::ZeroVector; GraceBord = MemoireSaut = Charge = 0.f;
	LacetCorps = Lacet = LacetDeg; Tangage = -12.f; VitZ = 0; bAuSol = true; bVol = false; SautsRestants = 2; Culbute = 0; SolComp = nullptr;
	SetActorLocationAndRotation(PiedM * 100.f + FVector(0, 0, OEIL), FRotator(Tangage, Lacet, 0)); DernierPied = PiedM * 100.f;
}
void AMzMarcheur::Pousser(const FVector& DeltaCm) { SetActorLocation(GetActorLocation() + DeltaCm); DernierPied += DeltaCm; }
void AMzMarcheur::Sauter()
{
	if (bVol || bFixe) return;
	const float K = bArnaud ? SAUT_ARNAUD : 1.f;
	if (bAuSol || GraceBord > 0.f) { GraceBord = 0.f; VitZ = SAUT1 * K; bAuSol = false; SautsRestants = 2; SolComp = nullptr; }
	else if (SautsRestants > 0) { const bool bTriple = SautsRestants == 1; VitZ = (bTriple ? SAUT3 : SAUT2) * K; SautsRestants--; Culbute = 1.f; CulbuteTours = bTriple ? 2.f : 1.f; }
}

// Arnaud (16 dec. 2026) : un garcon d'environ huit ans, d'apres les photos fournies (elles restent hors du depot). Frange chatain droite, yeux bruns,
// sourire, chemise grise boutonnee, bretelles rayees noir et blanc, pantalon noir. Meme squelette que le heros, a l'echelle 0,72, la tete un peu plus grosse.
// Dans la main droite : son fusil laser, un jouet turquoise et orange.
void AMzMarcheur::ConstruireArnaud()
{
	UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	UStaticMesh* Sph = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	UStaticMesh* Cyl = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzTeinte.M_MzTeinte"));
	auto Piece = [&](USceneComponent* Parent, UStaticMesh* M, const FVector& PosCm, const FVector& TailleCm, const FLinearColor& Co, float Rug = 0.6f, float Emissif = 0.f)
	{
		UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this); C->SetStaticMesh(M); C->SetupAttachment(Parent); C->RegisterComponent();
		C->SetRelativeLocation(PosCm); C->SetRelativeScale3D(TailleCm / 100.f); C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetCastShadow(true);
		if (Base)
		{
			UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(Base, this);
			D->SetVectorParameterValue(TEXT("Couleur"), Co); D->SetScalarParameterValue(TEXT("Rugosite"), Rug); D->SetScalarParameterValue(TEXT("Emissif"), Emissif); D->SetScalarParameterValue(TEXT("Contour"), Emissif > 0.f ? 0.f : 0.45f);
			C->SetMaterial(0, D);
		}
		return C;
	};
	auto Pivot = [&](USceneComponent* Parent, const FVector& PosCm) { USceneComponent* S = NewObject<USceneComponent>(this); S->SetupAttachment(Parent); S->RegisterComponent(); S->SetRelativeLocation(PosCm); return S; };
	const FLinearColor Gris(0.25f, 0.25f, 0.255f), GrisC(0.36f, 0.36f, 0.37f), Noir(0.012f, 0.012f, 0.015f), Peau(0.82f, 0.56f, 0.42f), Chatain(0.13f, 0.065f, 0.025f), Iris(0.07f, 0.03f, 0.012f),
		Blanc(0.85f, 0.83f, 0.78f), Argent(0.6f, 0.62f, 0.65f), Rose(0.85f, 0.4f, 0.34f), Bouche(0.5f, 0.1f, 0.08f), Soulier(0.03f, 0.03f, 0.04f),
		Turquoise(0.02f, 0.45f, 0.55f), Orange(0.9f, 0.4f, 0.03f), Jaune(1.f, 0.75f, 0.08f), Cyan(0.2f, 0.9f, 1.f);
	// le bassin du heros est a 95 cm des pieds : a l'echelle 0,72 celui d'Arnaud est a 68 cm, donc 27 cm plus bas
	BassinA = Pivot(Corps, FVector(0, 0, -95.f * (1.f - 0.72f))); BassinA->SetRelativeScale3D(FVector(0.72f));
	USceneComponent* B0 = BassinA;
	Piece(B0, Sph, FVector(0, 0, 4), FVector(27, 34, 24), Noir);                    // bassin, pantalon noir porte haut
	Piece(B0, Cyl, FVector(0, 0, 11), FVector(29, 36, 14), Noir);
	Piece(B0, Sph, FVector(0, 0, 31), FVector(27, 35, 46), Gris);                   // chemise grise
	Piece(B0, Sph, FVector(0, 0, 45), FVector(27, 44, 24), Gris);                   // epaules
	Piece(B0, Cube, FVector(13.2f, 0, 31), FVector(1.5f, 4, 32), GrisC);            // patte de boutonnage
	for (int32 k = 0; k < 4; k++) Piece(B0, Sph, FVector(14.2f, 0, 19.f + k * 8.f), FVector(2.2f, 2.2f, 2.2f), Blanc, 0.3f);
	for (int32 c = -1; c <= 1; c += 2) for (int32 f = -1; f <= 1; f += 2)
	{	// bretelles rayees, devant et derriere ; pinces d'argent a la taille
		Piece(B0, Cube, FVector(f * 13.4f, c * 9.f, 33), FVector(1.8f, 5.2f, 38), Blanc, 0.8f);
		for (int32 r = 0; r < 2; r++) Piece(B0, Cube, FVector(f * 13.8f, c * 9.f + (r ? 1.4f : -1.4f), 33), FVector(1.8f, 1.2f, 38), Noir, 0.8f);   // rayures franches, lisibles de loin
		Piece(B0, Cube, FVector(f * 13.8f, c * 9.f, 14), FVector(2, 3.2f, 4.5f), Argent, 0.25f);
	}
	Piece(B0, Cyl, FVector(0, 0, 57), FVector(16, 16, 5), GrisC);                   // col
	for (int32 c = -1; c <= 1; c += 2) Piece(B0, Cube, FVector(9.5f, c * 4.8f, 55.5f), FVector(4, 8, 5), GrisC);   // pointes du col de chemise
	Piece(B0, Cyl, FVector(0, 0, 13.5f), FVector(29.5f, 36.5f, 4.5f), FLinearColor(0.045f, 0.025f, 0.012f), 0.45f);   // ceinture
	Piece(B0, Cube, FVector(14.8f, 0, 13.5f), FVector(1.5f, 6, 4.5f), Argent, 0.25f);                                  // boucle
	Piece(B0, Cyl, FVector(0, 0, 61), FVector(10, 10, 8), Peau);                    // cou
	// tete d'enfant : grosse par rapport au corps (un sixieme de la taille), grands yeux, frange droite
	Piece(B0, Sph, FVector(0, 0, 84), FVector(40, 38, 40), Peau);
	Piece(B0, Sph, FVector(-2, 0, 95), FVector(43, 41, 27), Chatain);               // cheveux
	Piece(B0, Sph, FVector(-10, 0, 85), FVector(26, 38, 32), Chatain);              // nuque
	Piece(B0, Sph, FVector(13, 0, 95), FVector(20, 35, 12), Chatain);               // frange droite sur le front
	for (int32 k = 0; k < 6; k++) Piece(B0, Sph, FVector(16.f - FMath::Abs(k - 2.5f) * 1.3f, (k - 2.5f) * 5.6f, 92.6f - (k % 2) * 1.2f), FVector(8, 7, 9), Chatain);   // meches droites de la frange
	Piece(B0, Sph, FVector(-3, 0, 102), FVector(34, 32, 14), Chatain);              // volume du dessus
	for (int32 c = -1; c <= 1; c += 2) { Piece(B0, Sph, FVector(2, c * 18.f, 92), FVector(14, 8, 16), Chatain); Piece(B0, Sph, FVector(1, c * 20.2f, 84), FVector(2.5f, 1.5f, 4.5f), Rose); }   // tempes, creux des oreilles
	for (int32 c = -1; c <= 1; c += 2)
	{
		Piece(B0, Sph, FVector(18.2f, c * 6.8f, 86), FVector(3.f, 6.5f, 7.f), Blanc, 0.3f);   // blanc de l'oeil
		Piece(B0, Sph, FVector(19.4f, c * 6.6f, 85.6f), FVector(2.4f, 4.f, 4.8f), Iris, 0.15f);
		Piece(B0, Sph, FVector(20.4f, c * 6.0f, 87.f), FVector(1.f, 1.3f, 1.3f), Blanc, 0.1f, 2.f);   // reflet
		Piece(B0, Cube, FVector(18.6f, c * 7.f, 91.2f), FVector(1.2f, 6.f, 1.2f), Chatain);  // sourcils
		Piece(B0, Sph, FVector(16.f, c * 12.f, 78), FVector(3, 6, 4.5f), Rose);     // joues
		Piece(B0, Sph, FVector(0, c * 19.5f, 84), FVector(5, 3.5f, 8), Peau);       // oreilles
	}
	Piece(B0, Sph, FVector(20.f, 0, 81), FVector(4.f, 3.5f, 4.f), Peau);            // nez
	Piece(B0, Cube, FVector(18.6f, 0, 75.5f), FVector(1.f, 8.f, 1.6f), Bouche);     // sourire
	for (int32 c = -1; c <= 1; c += 2) Piece(B0, Cube, FVector(18.2f, c * 4.6f, 76.6f), FVector(1.f, 1.8f, 1.6f), Bouche);
	for (int32 c = -1; c <= 1; c += 2)
	{	// jambes : pantalon noir, souliers sombres a semelle blanche
		USceneComponent* J = Pivot(B0, FVector(0, c * 10.f, 0)); MembresA.Add(J);
		Piece(J, Sph, FVector(0, 0, -2), FVector(23, 23, 22), Noir);                              // hanche
		Piece(J, Sph, FVector(0, 0, -23), FVector(21, 21, 52), Noir);                             // cuisse
		Piece(J, Cube, FVector(10.2f, 0, -24), FVector(1, 1.4f, 38), FLinearColor(0.05f, 0.05f, 0.055f));   // pli du pantalon
		USceneComponent* K = Pivot(J, FVector(0, 0, -47)); PlisA.Add(K);                          // genou
		Piece(K, Sph, FVector(0, 0, 0), FVector(19, 19, 18), Noir);
		Piece(K, Sph, FVector(0, 0, -20), FVector(19, 19, 46), Noir);                             // mollet
		Piece(K, Cube, FVector(9.2f, 0, -17), FVector(1, 1.3f, 26), FLinearColor(0.05f, 0.05f, 0.055f));
		Piece(K, Sph, FVector(6, 0, -41), FVector(33, 20, 15), Soulier, 0.4f);                     // gros soulier
		Piece(K, Sph, FVector(15, 0, -42), FVector(12, 17, 10), Soulier, 0.35f);                   // bout rond
		Piece(K, Cube, FVector(6, 0, -47.f), FVector(33, 19, 3.5f), Blanc, 0.5f);                  // semelle blanche
		Piece(K, Cube, FVector(9, 0, -36.5f), FVector(9, 12, 1.2f), Blanc, 0.5f);                 // lacets
	}
	for (int32 c = -1; c <= 1; c += 2)
	{	// bras : manches longues
		USceneComponent* B = Pivot(B0, FVector(0, c * 25.f, 48)); MembresA.Add(B);
		Piece(B, Sph, FVector(0, 0, 0), FVector(18, 18, 18), Gris); Piece(B, Sph, FVector(0, 0, -15), FVector(15, 15, 34), Gris);
		USceneComponent* E = Pivot(B, FVector(0, 0, -30)); PlisA.Add(E);                          // coude
		Piece(E, Sph, FVector(0, 0, 0), FVector(12.5f, 12.5f, 12.5f), Gris); Piece(E, Sph, FVector(0, 0, -13), FVector(14, 14, 32), Gris); Piece(E, Cyl, FVector(0, 0, -23), FVector(14.5f, 14.5f, 3), GrisC);   // poignet de la manche
		Piece(E, Sph, FVector(0, 0, -29), FVector(14, 11, 15), Peau);                              // main
		Piece(E, Sph, FVector(4, -c * 5.f, -25), FVector(6, 6, 9), Peau);                          // pouce
		if (c > 0)
		{	// le fusil laser de dessin anime, dans le prolongement de l'avant-bras droit (la droite est +Y)
			Piece(E, Cube, FVector(2, 0, -38), FVector(13, 10, 26), Turquoise, 0.35f);
			Piece(E, Cube, FVector(-6, 0, -28), FVector(11, 8, 12), Orange, 0.4f);              // crosse
			Piece(E, Cube, FVector(-7, 0, -44), FVector(4, 4, 16), FLinearColor(0.85f, 0.1f, 0.35f), 0.4f);   // aileron rose
			Piece(E, Cyl, FVector(10, 0, -42), FVector(5, 5, 16), Jaune, 0.3f);                 // viseur
			Piece(E, Cyl, FVector(2, 0, -60), FVector(8, 8, 26), Orange, 0.35f);                // canon
			for (int32 k = 0; k < 3; k++) Piece(E, Cyl, FVector(2, 0, -53.f - k * 6.f), FVector(11.5f, 11.5f, 2.2f), Jaune, 0.35f);
			Piece(E, Sph, FVector(2, 0, -74), FVector(10, 10, 10), Cyan, 0.2f, 30.f);             // la bouche du canon luit
			Piece(E, Sph, FVector(9.5f, 0, -36), FVector(7, 7, 7), Cyan, 0.2f, 20.f);              // la pile
		}
	}
	// le rayon, la boule de l'explosion, les eclats de roche et l'eclair : crees une fois, reemployes a chaque tir
	auto Effet = [&](UStaticMesh* M, const FLinearColor& Co, float Emissif)
	{
		UStaticMeshComponent* C = Piece(RootComponent, M, FVector::ZeroVector, FVector(100), Co, 0.5f, Emissif);
		C->SetUsingAbsoluteLocation(true); C->SetUsingAbsoluteRotation(true); C->SetUsingAbsoluteScale(true); C->SetCastShadow(false); C->SetVisibility(false);
		return C;
	};
	LaserRayon = Effet(Cyl, FLinearColor(0.02f, 0.55f, 1.f), 7.f);   // halo bleu sature
	LaserCoeur = Effet(Cyl, FLinearColor(1.f, 1.f, 1.f), 120.f);
	LaserFlash = Effet(Sph, FLinearColor(0.6f, 1.f, 1.f), 90.f);
	LaserLigne = NewObject<UPointLightComponent>(this); LaserLigne->SetupAttachment(RootComponent); LaserLigne->SetMobility(EComponentMobility::Movable); LaserLigne->RegisterComponent();
	LaserLigne->SetUsingAbsoluteLocation(true); LaserLigne->SetLightColor(FLinearColor(0.25f, 0.9f, 1.f)); LaserLigne->SetAttenuationRadius(1600.f); LaserLigne->SetSourceLength(1500.f); LaserLigne->SetCastShadows(false); LaserLigne->SetIntensity(0.f);
	if (Base)
	{	// fissures rayonnantes qui rougeoient autour du cratere puis refroidissent (matiere opaque emissive)
		FenteMat = UMaterialInstanceDynamic::Create(Base, this); FenteMat->SetVectorParameterValue(TEXT("Couleur"), FLinearColor(1.f, 0.22f, 0.02f)); FenteMat->SetScalarParameterValue(TEXT("Rugosite"), 0.9f);
		for (int32 k = 0; k < 10; k++) { UStaticMeshComponent* F = Effet(Cube, FLinearColor::Black, 0.f); F->SetMaterial(0, FenteMat); Fentes.Add(F); }
	}
	LaserBoule = Effet(Sph, FLinearColor(1.f, 0.55f, 0.1f), 45.f);
	if (UMaterialInterface* Mb = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzBoule.M_MzBoule"))) LaserBoule->SetMaterial(0, Mb);   // boule de feu vivante
	// Couronne de choc découpée en dix secteurs. Un seul matériau et un seul lot.
	if (Base)
	{
		ExploOnde = NewObject<UProceduralMeshComponent>(this);
		ExploOnde->SetupAttachment(RootComponent);
		ExploOnde->SetAbsolute(true,true,true);
		ExploOnde->SetCastShadow(false);
		ExploOnde->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		ExploOnde->RegisterComponent();
		ExploOnde->SetVisibility(false);
		TArray<FVector> Points, Normales;
		TArray<int32> Triangles;
		for (int32 I = 0; I < 100; ++I)
		{
			if (I%10 == 9) continue;
			const float A = 2.f*PI*I/100.f, B = 2.f*PI*(I+1)/100.f;
			const FVector U(FMath::Cos(A),FMath::Sin(A),0), V(FMath::Cos(B),FMath::Sin(B),0);
			const int32 J = Points.Num();
			Points.Append({U*100.f,V*100.f,V*96.f,U*96.f});
			for (int32 K=0; K<4; ++K) Normales.Add(FVector::UpVector);
			Triangles.Append({J,J+1,J+2,J,J+2,J+3,J,J+2,J+1,J,J+3,J+2});
		}
		ExploOnde->CreateMeshSection(0,Points,Triangles,Normales,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
		OndeMat = UMaterialInstanceDynamic::Create(Base,this);
		OndeMat->SetVectorParameterValue(TEXT("Couleur"),FLinearColor(.035f,.52f,.76f));
		ExploOnde->SetMaterial(0,OndeMat);
	}
	auto Ism = [&](UStaticMesh* M, const TCHAR* Mat, int32 Nb, int32 NbData)
	{
		UInstancedStaticMeshComponent* I = NewObject<UInstancedStaticMeshComponent>(this); I->SetStaticMesh(M); I->SetupAttachment(RootComponent); I->SetMobility(EComponentMobility::Movable); I->RegisterComponent();
		I->SetUsingAbsoluteLocation(true); I->SetUsingAbsoluteRotation(true); I->SetUsingAbsoluteScale(true); I->SetWorldTransform(FTransform::Identity);
		I->SetCollisionEnabled(ECollisionEnabled::NoCollision); I->SetCastShadow(false); I->SetNumCustomDataFloats(NbData);
		if (UMaterialInterface* Mi = LoadObject<UMaterialInterface>(nullptr, Mat)) I->SetMaterial(0, Mi);
		for (int32 k = 0; k < Nb; k++) I->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0, 0, -1e6f), FVector(0.01f)), true);
		return I;
	};
	ExploEtin = Ism(Sph, TEXT("/Game/MozaPilote/M_MzEtincelle.M_MzEtincelle"), 72, 4);
	EtP.SetNum(72); EtV.SetNum(72); EtVie.Init(0.f, 72); EtVie0.Init(1.f, 72); EtTaille.Init(0.1f, 72); EtBraise.Init(false, 72);
	ExploFum = Ism(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane")), TEXT("/Game/MozaPilote/M_MzFumeeLave.M_MzFumeeLave"), 22, 2);
	FuP.SetNum(22); FuT0.Init(99.f, 22); FuTaille.Init(1.f, 22);
	for (int32 k = 0; k < 12; k++) { UStaticMeshComponent* E = Effet(Cube, FLinearColor(0.03f, 0.025f, 0.02f), 0.f); E->SetCastShadow(true); LaserEclats.Add(E); EclatsV.Add(FVector::ZeroVector); }
	LaserLueur = NewObject<UPointLightComponent>(this); LaserLueur->SetupAttachment(RootComponent); LaserLueur->SetMobility(EComponentMobility::Movable); LaserLueur->RegisterComponent();
	LaserLueur->SetUsingAbsoluteLocation(true); LaserLueur->SetLightColor(FLinearColor(1.f, 0.6f, 0.2f)); LaserLueur->SetAttenuationRadius(4000.f); LaserLueur->SetCastShadows(false); LaserLueur->SetIntensity(0.f);
	BassinA->SetVisibility(false, true);
}
// ---- heros faits dans Blender (outils/blender, importes par Scripts/mz_heros.py) : maillage a squelette et 8 animations par heros.
// Ils remplacent les heros en formes simples (gardes en secours, touche M) : meme physique, memes collisions, memes hauteurs de saut ; seul l'habillage change.
void AMzMarcheur::ConstruireMaillages()
{
	if (Maillages.Num()) return;
	PivotM = NewObject<USceneComponent>(this); PivotM->SetupAttachment(Corps); PivotM->RegisterComponent();
	static const TCHAR* Noms[2][2] = { { TEXT("Origine"), TEXT("origine") }, { TEXT("Arnaud"), TEXT("arnaud") } };
	ViseeMobile = LoadObject<UAnimSequence>(nullptr,TEXT("/Game/MozaPilote/Tenues/ViseeMobile.ViseeMobile"));
	static const TCHAR* Anims[8] = { TEXT("repos"), TEXT("marche"), TEXT("course"), TEXT("saut_elan"), TEXT("saut_air"), TEXT("saut_reception"), TEXT("visee"), TEXT("joie") };
	for (int32 h = 0; h < 2; h++)
	{
		const FString Dos = FString::Printf(TEXT("/Game/MozaPilote/Heros/%s/"), Noms[h][0]);
		USkeletalMesh* Sm = LoadObject<USkeletalMesh>(nullptr, *(Dos + Noms[h][1] + TEXT(".") + Noms[h][1]));
		USkeletalMeshComponent* S = NewObject<USkeletalMeshComponent>(this); S->SetupAttachment(PivotM); S->RegisterComponent();
		S->SetSkeletalMesh(Sm); S->SetCollisionEnabled(ECollisionEnabled::NoCollision); S->SetCastShadow(true);
		S->SetRelativeLocation(FVector(0, 0, -95.f)); S->SetRelativeRotation(FRotator(0, -90.f, 0));   // Blender : le heros regarde vers -Y
		S->SetAnimationMode(EAnimationMode::AnimationSingleNode); S->SetVisibility(false);
		// Un second maillage lié à la pose existante, sans deuxième lecteur d'animation.
		const FString Habit = FString(TEXT("Tenue")) + Noms[h][0];
		auto* Tenue = NewObject<USkeletalMeshComponent>(this);
		Tenue->SetupAttachment(S);
		Tenue->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Tenue->RegisterComponent();
		Tenue->SetSkeletalMesh(LoadObject<USkeletalMesh>(nullptr, *(FString(TEXT("/Game/MozaPilote/Tenues/")) + Habit + TEXT(".") + Habit)));
		Tenue->SetLeaderPoseComponent(S);
		Tenue->SetVisibility(false);
		static const TMap<FName,FLinearColor> Palette = {
			{TEXT("Indigo"),{0.018f,0.036f,0.089f}}, {TEXT("Petrole"),{0.014f,0.158f,0.18f}},
			{TEXT("Cuir"),{0.095f,0.031f,0.014f}}, {TEXT("Fauve"),{0.35f,0.117f,0.036f}},
			{TEXT("Laiton"),{0.52f,0.25f,0.054f}}, {TEXT("Orfin"),{0.86f,0.54f,0.14f}},
			{TEXT("Grenat"),{0.44f,0.016f,0.026f}}, {TEXT("Safran"),{0.88f,0.28f,0.017f}},
			{TEXT("Verre"),{0.008f,0.104f,0.15f}}, {TEXT("Cristal"),{0.04f,0.83f,1.f}}
		};
		auto* Base = LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/M_MzTeinte.M_MzTeinte"));
		if (Base) for (FName Slot : Tenue->GetMaterialSlotNames())
		{
			auto* D = UMaterialInstanceDynamic::Create(Base,Tenue);
			D->SetVectorParameterValue(TEXT("Couleur"),Palette.FindRef(Slot));
			D->SetScalarParameterValue(TEXT("Rugosite"),Slot == TEXT("Verre") ? 0.1f :
				(Slot == TEXT("Laiton") || Slot == TEXT("Orfin")) ? 0.31f : 0.76f);
			D->SetScalarParameterValue(TEXT("Contour"),0.14f);
			if (Slot == TEXT("Cristal")) D->SetScalarParameterValue(TEXT("Emissif"),1.8f);
			Tenue->SetMaterialByName(Slot,D);
		}
		// Conserver les cartes normales et l'occlusion des tissus d'origine.
		for (FName Slot : S->GetMaterialSlotNames())
		{
			if (Slot == TEXT("EcharpeJaune"))
			{
				if (auto* Foulard = S->CreateDynamicMaterialInstance(S->GetMaterialIndex(Slot))) Foulard->SetVectorParameterValue(TEXT("Couleur"),Palette.FindRef(TEXT("Grenat")));
			}
			if (Slot != TEXT("CombinaisonRouge") && Slot != TEXT("ChemiseGrise")) continue;
			if (auto* Tissu = S->CreateDynamicMaterialInstance(S->GetMaterialIndex(Slot)))
				Tissu->SetVectorParameterValue(TEXT("Couleur"), h ? FLinearColor(.38f,.095f,.018f) : FLinearColor(.081f,.026f,.041f));
		}
		Maillages.Add(S);
		for (int32 a = 0; a < 8; a++)
		{
			const FString N = FString(Noms[h][1]) + TEXT("Squelette_") + Anims[a];
			AnimsM.Add(LoadObject<UAnimSequence>(nullptr, *(Dos + N + TEXT(".") + N)));
		}
	}
}

void AMzMarcheur::MajMaillage(float Dt, float VitesseSol)
{
	if (!bMaillage || Maillages.Num() != 2) return;
	const int32 h = bArnaud ? 1 : 0; USkeletalMeshComponent* S = Maillages[h];
	if (bAuSol && !bSolAvant) TempsSolM = 0.f;
	if (!bAuSol && bSolAvant) TempsAirM = 0.f;
	bSolAvant = bAuSol; TempsSolM += Dt; TempsAirM += Dt;
	int32 A; bool bBoucle = true; float Vit = 1.f;
	if (Fete > 0.f) A = 7;
	else if (!bAuSol) { if (TempsAirM < 0.27f && VitZ > 0.f) { A = 3; bBoucle = false; } else { A = 4; bBoucle = false; } }   // en l'air : groupe puis jambes tendues, la fin est tenue
	else if (TempsSolM < 0.4f) { A = 5; bBoucle = false; }
	else if (bArnaud && Vise > 0.f)
	{
		A = VitesseSol > .3f && ViseeMobile ? 8 : 6;
		if (A == 8) Vit = FMath::Clamp(VitesseSol/1.85f,.65f,1.8f);
	}
	else if (VitesseSol > 4.5f) { A = 2; Vit = FMath::Clamp(VitesseSol / 6.f, 0.7f, 1.8f) * (bArnaud ? 1.25f : 1.f); }
	else if (VitesseSol > 0.3f) { A = 1; Vit = FMath::Clamp(VitesseSol / 1.5f, 0.6f, 1.8f) * (bArnaud ? 1.25f : 1.f); }
	else A = 0;
	UAnimSequence* Sequence = A == 8 ? ViseeMobile : AnimsM[h*8+A];
	if ((A != AnimCour || h != HerosCour) && Sequence)
	{
		S->PlayAnimation(Sequence,bBoucle);
		AnimCour = A; HerosCour = h;
	}
	S->SetPlayRate(Vit);
	PivotM->SetRelativeRotation(FRotator(Culbute > 0.f ? -(1.f - Culbute) * 360.f * CulbuteTours : 0.f, 0, 0));
}

void AMzMarcheur::ChoisirHeros(bool bA)
{
	if (bA && !BassinA) ConstruireArnaud();
	Charge = 0.f; bPrecision = false;
	bArnaud = bA && BassinA != nullptr; Culbute = 0.f; Vise = 0.f;
	if (Bassin) Bassin->SetVisibility(!bArnaud, true); if (BassinA) BassinA->SetVisibility(bArnaud, true);   // un seul corps, tout de suite
}
// Le réticule choisit la cible. Un second trajet part de l'épaule pour
// arrêter le faisceau sur une paroi même si le canon la traverse.
void AMzMarcheur::Tirer(float Puissance)
{
	if (!bArnaud || !LaserRayon || bVol || bFixe || Recharge > 0.f) return;
	auto* Mode = GetWorld()->GetAuthGameMode<AMzModeDeJeu>();
	if (!Mode) return;
	const float Force = FMath::Clamp(Puissance,0.f,1.f);
	RechargeMax = Recharge = 0.18f + 0.52f*Force;
	Vise = 0.44f;
	LacetCorps = Lacet;
	const FVector Cam = Camera->GetComponentLocation();
	const FVector Dir = Camera->GetForwardVector();
	const FVector Epaule = GetActorLocation() - FVector(0,0,OEIL-83.f)
		+ FRotator(0,Lacet,0).RotateVector(FVector(0,12.f,0));
	FCollisionQueryParams Q(SCENE_QUERY_STAT(MzLaser),false,this);
	FVector NormaleImpact = FVector::UpVector;
	auto Trace = [&](FVector A, FVector B, bool& Sol, bool& Obstacle)
	{
		FHitResult H;
		Obstacle = GetWorld()->LineTraceSingleByChannel(H,A,B,ECC_Visibility,Q);
		if (Obstacle) { B = H.ImpactPoint; NormaleImpact = H.ImpactNormal; }
		Sol = false;
		auto SousSol = [&](const FVector& X)
		{
			const float U = X.X*.01f, V = X.Y*.01f;
			return X.Z <= Mode->Hauteur(U,V)*100.f && !Mode->SolIgnore(U,V,X.Z*.01f);
		};
		const int32 N = FMath::Max(1,FMath::CeilToInt(FVector::Distance(A,B)/40.0));
		FVector Precedent = A;
		for (int32 I=1; I<=N; ++I)
		{
			FVector P = FMath::Lerp(A,B,double(I)/N);
			if (SousSol(P))
			{
				for (int32 J=0; J<7; ++J)
				{
					const FVector Milieu = (Precedent+P)*0.5;
					if (SousSol(Milieu)) P=Milieu; else Precedent=Milieu;
				}
				Sol = true; Obstacle = false; NormaleImpact = FVector::UpVector;
				return P;
			}
			Precedent = P;
		}
		return B;
	};
	bool bSol=false, bObstacle=false;
	const FVector Cible = Trace(Cam,Cam+Dir*10000.f,bSol,bObstacle);
	const FVector Vers = (Cible-Epaule).GetSafeNormal();
	FVector Fin = Trace(Epaule,Cible+Vers*2.f,bSol,bObstacle);
	FVector Dep = Epaule + Vers*FMath::Min(73.0,FVector::Distance(Epaule,Fin)*0.5);
	if (bMaillage && Maillages.IsValidIndex(1) && (AnimCour == 6 || AnimCour == 8) && FVector::Distance(Epaule,Fin)>100.f)
	{
		const FVector Main = Maillages[1]->GetSocketLocation(TEXT("main_d"));
		const FVector Coude = Maillages[1]->GetSocketLocation(TEXT("avantbras_d"));
		const FVector Canon = Main+(Main-Coude).GetSafeNormal()*26.f;
		bool SolAvant = false, MurAvant = false;
		const FVector Arret = Trace(Epaule,Canon,SolAvant,MurAvant);
		if (SolAvant || MurAvant)
		{
			Dep = Epaule;
			Fin = Arret;
			bSol = SolAvant; bObstacle = MurAvant;
		}
		else
		{
			Dep = Canon;
			Fin = Trace(Canon,Cible+(Cible-Canon).GetSafeNormal()*2.f,bSol,bObstacle);
		}
	}
	const float Rayon = 1.35f + 5.65f*Force*Force;
	const float Profondeur = 0.28f + 2.22f*Force*Force;
	bool bTrou = false;
	if (bSol && Force >= 0.35f && FVector::Dist2D(Epaule,Fin) > (Rayon+1.f)*100.f &&
		!GetWorld()->OverlapAnyTestByChannel(Fin+FVector(0,0,100.f), FQuat::Identity,ECC_Visibility,FCollisionShape::MakeSphere((Rayon+1.5f)*100.f),Q))
		if (AMzZone* Zo = Mode->ZoneEn(Fin.X/100.f,Fin.Y/100.f))
			bTrou = Zo->Creuser(Fin.X/100.f,Fin.Y/100.f,Rayon,Profondeur);
	if (FParse::Param(FCommandLine::Get(),TEXT("MzLaserEssai")))
		UE_LOG(LogTemp,Display,TEXT("Essai laser charge %.2f distance %.2f m sol %d obstacle %d cratere %d"),Force,FVector::Dist(Epaule,Fin)*.01,bSol,bObstacle,bTrou);
	// le rayon : un cylindre tendu du canon au point touche
	const FVector Axe = Fin - Dep; const float Lg = FMath::Max(Axe.Size(), 1.f);
	LaserRayon->SetWorldLocation((Dep + Fin) * 0.5f); LaserRayon->SetWorldRotation(FRotationMatrix::MakeFromZ(Axe / Lg).Rotator()); LaserRayon->SetWorldScale3D(FVector(0.065f, 0.065f, Lg / 100.f)); LaserRayon->SetVisibility(true); RayonT = 0.18f;
	LaserCoeur->SetWorldLocation((Dep + Fin) * 0.5f); LaserCoeur->SetWorldRotation(LaserRayon->GetComponentRotation()); LaserCoeur->SetWorldScale3D(FVector(0.019f, 0.019f, Lg / 100.f)); LaserCoeur->SetVisibility(true);
	LaserFlash->SetWorldLocation(Dep); LaserFlash->SetWorldScale3D(FVector(0.15f)); LaserFlash->SetVisibility(true);
	LaserLigne->SetWorldLocation((Dep + Fin) * 0.5f + FVector(0, 0, 60.f)); LaserLigne->SetWorldRotation(LaserRayon->GetComponentRotation() + FRotator(90.f, 0, 0)); LaserLigne->SetSourceLength(Lg); LaserLigne->SetIntensity(940.f);
	Secousse = 0.055f + Force*0.12f;
	ForceImpact = 0.12f + 0.88f*Force;
	if (!bSol && !bObstacle) return;
	if (ExploOnde) ExploOnde->SetWorldLocationAndRotation(Fin+NormaleImpact*4.f,FRotationMatrix::MakeFromZ(NormaleImpact).Rotator());
	// l'explosion
	ExploLieu = Fin - FVector(0, 0, bTrou ? Profondeur * 50.f : 0.f); ExploT = 0.f;
	LaserBoule->SetWorldLocation(ExploLieu + FVector(0, 0, 12.f)); LaserBoule->SetVisibility(bTrou);
	LaserLueur->SetWorldLocation(ExploLieu + NormaleImpact*95.f);
	LaserLueur->SetLightColor(bTrou ? FLinearColor(1.f,.43f,.12f) : FLinearColor(.09f,.58f,1.f));
	bExploTrou = bTrou;
	if (ExploFum) ExploFum->SetVisibility(bTrou);
	if (FenteMat && bTrou)
	{	// dans un cratere : une dizaine de fissures rayonnantes, posees sur le sol, qui rougeoient puis s'eteignent
		for (int32 k = 0; k < Fentes.Num(); k++)
		{
			// du bourrelet vers l'exterieur, sur l'anneau brule ; inclinee comme le sol entre ses deux bouts
			const float a = (k + FMath::FRand() * 0.6f) * 2.f * PI / Fentes.Num(), r0 = Rayon * 100.f * (1.25f + FMath::FRand() * 0.2f), Lf = Rayon * 100.f * (0.5f + FMath::FRand() * 0.7f);
			const FVector D(FMath::Cos(a), FMath::Sin(a), 0.f); const FVector A0 = Fin + D * r0, A1 = Fin + D * (r0 + Lf);
			const float Z0 = Mode->Hauteur(A0.X / 100.f, A0.Y / 100.f) * 100.f + 8.f, Z1 = Mode->Hauteur(A1.X / 100.f, A1.Y / 100.f) * 100.f + 8.f;
			const FVector Pa(A0.X, A0.Y, Z0), Pb(A1.X, A1.Y, Z1);
			Fentes[k]->SetWorldLocation((Pa + Pb) * 0.5f); Fentes[k]->SetWorldRotation(FRotationMatrix::MakeFromX((Pb - Pa).GetSafeNormal()).Rotator()); Fentes[k]->SetWorldScale3D(FVector((Pb - Pa).Size() / 100.f, 0.3f + FMath::FRand() * 0.25f, 0.1f)); Fentes[k]->SetVisibility(true);
		}
		FenteT = 0.f;
	}
	if (ExploEtin)
	{	// etincelles de couleur (jouet de dessin anime) ; dans un cratere, un tiers reste au fond en braises qui s'eteignent
		static const FLinearColor Pal[3] = { FLinearColor(.08f,.65f,1.f),FLinearColor(.23f,.9f,1.f),FLinearColor(1.f,.49f,.08f) };
		for (int32 k = 0; k < EtP.Num(); k++)
		{
			const bool bBr = bTrou && k % 3 == 0; EtBraise[k] = bBr;
			const float a = FMath::FRand() * 2.f * PI, r = FMath::FRand();
			if (bBr) { EtP[k] = ExploLieu + FVector(FMath::Cos(a), FMath::Sin(a), 0) * r * Rayon * 45.f; EtV[k] = FVector::ZeroVector; EtVie0[k] = EtVie[k] = 5.f + FMath::FRand() * 4.f; EtTaille[k] = 0.3f + FMath::FRand() * 0.3f; }
			else { const float v = (430.f + FMath::FRand()*860.f)*ForceImpact; EtP[k] = ExploLieu + FVector(0, 0, 14.f); EtV[k] = FVector(FMath::Cos(a) * v, FMath::Sin(a) * v, (400.f + FMath::FRand()*1150.f)*ForceImpact); EtVie0[k] = EtVie[k] = 0.9f + FMath::FRand() * 1.1f; EtTaille[k] = (0.013f + FMath::FRand() * 0.03f)*ForceImpact; }
			const FLinearColor Co = bBr ? FLinearColor(1.f, 0.28f, 0.04f) : Pal[k % 3];
			ExploEtin->SetCustomDataValue(k, 0, Co.R); ExploEtin->SetCustomDataValue(k, 1, Co.G); ExploEtin->SetCustomDataValue(k, 2, Co.B); ExploEtin->SetCustomDataValue(k, 3, bBr ? 16.f : 7.f);
		}
	}
	for (int32 k = 0; k < FuP.Num(); k++)
	{	// bouffees de fumee qui montent et s'elargissent, un peu decalees dans le temps
		const float a = FMath::FRand() * 2.f * PI; FuP[k] = ExploLieu + FVector(FMath::Cos(a), FMath::Sin(a), 0) * FMath::FRand() * 350.f + FVector(0, 0, 150.f);
		FuT0[k] = 0.1f + FMath::FRand() * 1.6f; FuTaille[k] = bTrou ? ForceImpact * (1.f + FMath::FRand()*2.f) : 0.f;
		if (ExploFum) ExploFum->SetCustomDataValue(k, 1, FMath::FRand());
	}
	for (int32 k = 0; k < LaserEclats.Num(); k++)
	{
		const float a = FMath::FRand() * 2.f * PI, v = 500.f + FMath::FRand() * 900.f, t = 25.f + FMath::FRand() * 45.f;
		LaserEclats[k]->SetWorldLocation(ExploLieu + FVector(0, 0, 60.f)); LaserEclats[k]->SetWorldScale3D(FVector(t / 100.f)); LaserEclats[k]->SetVisibility(bTrou);
		EclatsV[k] = FVector(FMath::Cos(a) * v, FMath::Sin(a) * v, 900.f + FMath::FRand() * 1000.f);
	}
}
void AMzMarcheur::MajLaser(float Dt)
{
	if (Recharge > 0.f) Recharge -= Dt;
	if (Vise > 0.f) Vise -= Dt;
	if (!LaserRayon) return;
	if (RayonT > 0.f)
	{
		RayonT -= Dt; const float k = FMath::Max(RayonT / 0.18f, 0.f); FVector S = LaserRayon->GetComponentScale();
		const float Dc = FVector::Dist(Camera->GetComponentLocation(), LaserRayon->GetComponentLocation()) / 100.f, Lv = FMath::Max(1.f, Dc / 25.f);   // reste epais vu de loin
		S.X = S.Y = (0.025f + 0.05f*ForceImpact) * Lv * k; LaserRayon->SetWorldScale3D(S);
		S.X = S.Y = 0.019f * Lv * FMath::Sqrt(k); LaserCoeur->SetWorldScale3D(S); LaserLigne->SetIntensity(940.f * k);
		LaserFlash->SetWorldScale3D(FVector(0.1f + 0.32f * (1.f - k)) * k); LaserFlash->SetVisibility(k > 0.5f);
		if (RayonT <= 0.f) { LaserRayon->SetVisibility(false); LaserCoeur->SetVisibility(false); LaserFlash->SetVisibility(false); LaserLigne->SetIntensity(0.f); }
	}
	if (FenteMat && FenteT < 50.f) { FenteT += Dt; const float f = FMath::Clamp(1.f - FenteT / 9.f, 0.f, 1.f); FenteMat->SetScalarParameterValue(TEXT("Emissif"), 60.f * f * f * (0.85f + 0.15f * FMath::Sin(FenteT * 7.f))); if (f <= 0.f) { FenteT = 99.f; for (UStaticMeshComponent* F : Fentes) F->SetVisibility(false); } }
	if (ExploT < 10.f)
	{
		ExploT += Dt;
		if (ExploOnde)
		{
			const float Phase = FMath::Min(1.f,ExploT/0.34f);
			ExploOnde->SetVisibility(Phase < 1.f);
			if (Phase < 1.f)
			{
				const float Echelle = (.21f + 1.75f*ForceImpact)*FMath::Sqrt(Phase);
				ExploOnde->SetWorldScale3D(FVector(Echelle));
				OndeMat->SetScalarParameterValue(TEXT("Emissif"), 2.4f*(1.f-Phase));
			}
		}
		if (ExploEtin)
		{
			TArray<FTransform> Tf; Tf.Reserve(EtP.Num());
			for (int32 k = 0; k < EtP.Num(); k++)
			{
				EtVie[k] -= Dt; float S = 0.f;
				if (EtVie[k] > 0.f)
				{
					if (!EtBraise[k]) { EtV[k].Z -= PESANTEUR * 0.6f * Dt; EtV[k] *= FMath::Max(0.f, 1.f - 1.2f * Dt); EtP[k] += EtV[k] * Dt; }
					else if (AMzModeDeJeu* Md = GetWorld()->GetAuthGameMode<AMzModeDeJeu>()) EtP[k].Z = Md->Hauteur(EtP[k].X / 100.f, EtP[k].Y / 100.f) * 100.f + 8.f;   // posee au fond du cratere
					const float f = EtVie[k] / EtVie0[k]; S = EtTaille[k] * (EtBraise[k] ? f * (0.75f + 0.25f * FMath::Sin(ExploT * 9.f + k)) : FMath::Sqrt(f));
				}
				const bool Trait = !EtBraise[k] && S > 0.f;
				const float Ep = FMath::Max(S,0.001f);
				Tf.Add(FTransform(Trait ? EtV[k].Rotation() : FRotator::ZeroRotator,
					S > 0.f ? EtP[k] : FVector(0,0,-1e6f),FVector(Trait ? 5.f*Ep : Ep,Ep,Ep)));
			}
			ExploEtin->BatchUpdateInstancesTransforms(0, Tf, true, true, true);
		}
		if (ExploFum && bExploTrou)
		{
			const FVector Cam = Camera->GetComponentLocation(); TArray<FTransform> Tf; Tf.Reserve(FuP.Num());
			for (int32 k = 0; k < FuP.Num(); k++)
			{
				const float Age = (ExploT - FuT0[k]) / 6.f;   // une colonne de fumee qui reste six secondes
				if (Age < 0.f || Age >= 1.f) { Tf.Add(FTransform(FRotator::ZeroRotator, FVector(0, 0, -1e6f), FVector(0.01f))); continue; }
				const FVector P = FuP[k] * FVector(1, 1, 0) + FVector(0, 0, FuP[k].Z) + (ExploLieu - FuP[k]) * FVector(1, 1, 0) * Age * 0.6f + FVector(0, 0, 300.f * Age * 6.f);
				ExploFum->SetCustomDataValue(k, 0, Age);
				Tf.Add(FTransform(FRotationMatrix::MakeFromZ((Cam - P).GetSafeNormal()).ToQuat(), P, FVector(FuTaille[k] * (0.6f + Age * 1.8f))));
			}
			ExploFum->BatchUpdateInstancesTransforms(0, Tf, true, true, true);
		}
		const float a = FMath::Min(ExploT / 0.6f, 1.f);
		LaserBoule->SetVisibility(bExploTrou && ExploT < 0.6f); LaserBoule->SetWorldScale3D(FVector(0.2f + a * 3.f*ForceImpact) * (1.f - 0.6f * a * a));   // gonfle puis se retracte
		LaserLueur->SetIntensity(ExploT < 0.8f ? 1100.f * ForceImpact * (1.f - ExploT / 0.8f) : 0.f);
		AMzModeDeJeu* Mode = GetWorld()->GetAuthGameMode<AMzModeDeJeu>();
		for (int32 k = 0; k < LaserEclats.Num(); k++)
		{
			if (!LaserEclats[k]->IsVisible()) continue;
			EclatsV[k].Z -= PESANTEUR * Dt; FVector P = LaserEclats[k]->GetComponentLocation() + EclatsV[k] * Dt;
			LaserEclats[k]->SetWorldLocation(P); LaserEclats[k]->AddWorldRotation(FRotator(300.f * Dt, 200.f * Dt, 0));
			if (ExploT > 0.3f && (ExploT > 3.8f || (Mode && P.Z < Mode->Hauteur(P.X / 100.f, P.Y / 100.f) * 100.f - 20.f))) LaserEclats[k]->SetVisibility(false);
		}
	}
}

// Vue a la troisieme personne : la camera recule derriere l'oeil (sans traverser le decor) et le corps s'anime.
void AMzMarcheur::MajVue(float Dt, float VitesseSol)
{
	static const bool bForce3 = FParse::Param(FCommandLine::Get(), TEXT("MzTroisieme"));   // -MzTroisieme : garder la troisieme personne pendant une capture
	const bool bCorps = bTroisieme && !bFixe && !bVol && (Capture.IsEmpty() || bForce3);
	Zoom = FMath::FInterpTo(Zoom,bPrecision && !bVol ? 1.f : 0.f,Dt,13.f);
	Camera->SetFieldOfView(85.f - Zoom*24.f);
	const float Decalage = 58.f * Zoom;
	const float HauteurVue = (bArnaud ? 4.f : 28.f) - Zoom*51.f;
	DistVue = FMath::FInterpTo(DistVue, bCorps ? FMath::Lerp(DistCam,275.f,Zoom) : 0.f, Dt, 8.f);
	float D = DistVue;
	if (D > 5.f)
	{
		const FVector O = GetActorLocation(), But = O + GetActorRotation().RotateVector(FVector(-D, Decalage, HauteurVue));
		FHitResult H; FCollisionQueryParams Q(SCENE_QUERY_STAT(MzCam), false, this);
		if (GetWorld()->SweepSingleByChannel(H, O, But, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(18.f), Q)) D *= FMath::Max(H.Time - 0.02f, 0.f);
		// Rentrer immédiatement contre un obstacle, reculer progressivement en le quittant.
		D = FMath::Min(D, FMath::FInterpTo(ReculReel, D, Dt, 12.f));
		if (AMzModeDeJeu* Mode = GetWorld()->GetAuthGameMode<AMzModeDeJeu>())
		{	// ni sous le relief
			FVector C = O + GetActorRotation().RotateVector(FVector(-D, Decalage * D / FMath::Max(DistVue,1.f), HauteurVue * D / FMath::Max(DistVue, 1.f))); const float T = Mode->Hauteur(C.X / 100.f, C.Y / 100.f) * 100.f + 40.f;
			if (C.Z < T && !Mode->SousTerre(O.X / 100.f, O.Y / 100.f, (O.Z - OEIL) / 100.f)) { Camera->SetWorldLocation(FVector(C.X, C.Y, T)); Camera->SetWorldRotation((O - FVector(C.X, C.Y, T)).Rotation()); goto corps; }
		}
		Camera->SetRelativeLocationAndRotation(FVector(-D, Decalage * D / FMath::Max(DistVue,1.f), HauteurVue * D / FMath::Max(DistVue, 1.f)), FRotator::ZeroRotator);
	}
	else Camera->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator);
corps:
	ReculReel = D;
	if (Secousse > 0.f) { Secousse = FMath::Max(0.f, Secousse - Dt); const float A = Secousse * Secousse * 5.f; Camera->AddRelativeRotation(FRotator(FMath::Sin(Temps * 61.f) * A, FMath::Sin(Temps * 47.f + 1.f) * A, 0)); }   // leger tremblement au tir
	Corps->SetVisibility(bCorps && D > 120.f, true);
	if (BassinA) { const bool bVu = bCorps && D > 120.f; Bassin->SetVisibility(bVu && !bArnaud, true); BassinA->SetVisibility(bVu && bArnaud, true); }   // un seul des deux heros
	if (Maillages.Num() == 2)
	{	// heros faits dans Blender : ils remplacent l'habillage quand l'option est active
		const bool bVu = bCorps && D > 120.f;
		if (bMaillage) { Bassin->SetVisibility(false, true); if (BassinA) BassinA->SetVisibility(false, true); }
		for (int32 i = 0; i < 2; i++) Maillages[i]->SetVisibility(bMaillage && bVu && i == (bArnaud ? 1 : 0), true);
	}
	if (!bCorps) return;
	// le corps regarde ou il va ; foulee, bras, culbute des sauts
	const FVector Pied = GetActorLocation() - FVector(0, 0, OEIL); const FVector Dp = Pied - DernierPied; DernierPied = Pied;
	if (bArnaud && Vise > 0.f) LacetCorps = Lacet;
	else if (FVector2D(Dp.X, Dp.Y).Size() > 60.f * Dt) LacetCorps = FMath::RadiansToDegrees(FMath::Atan2(Dp.Y, Dp.X));
	{	// -MzOrbite=<deg> : portrait, la camera tourne autour du heros (0 = de face, 180 = de dos) a -MzDistCam du corps, a hauteur de poitrine
		// -MzGrosPlan=<cm> : camera a cette distance, visee sur le visage (le corps reste affiche : DistCam garde sa valeur)
		static float Orb = -999.f, GP = -1.f; static bool bLu = false; if (!bLu) { bLu = true; FParse::Value(FCommandLine::Get(), TEXT("MzOrbite="), Orb); FParse::Value(FCommandLine::Get(), TEXT("MzGrosPlan="), GP); }
		if (Orb > -900.f)
		{
			LacetCorps = Lacet; const float Ht = GP > 0.f ? (bArnaud ? 112.f : 167.f) : (bArnaud ? 62.f : 95.f), Dc = (GP > 0.f ? GP : DistCam) * (bArnaud ? 0.8f : 1.f);
			const FVector Pd = GetActorLocation() - FVector(0, 0, OEIL), Vise3 = Pd + FVector(0, 0, Ht), Cp = Vise3 + FRotator(0, Lacet + Orb, 0).Vector() * Dc + FVector(0, 0, GP > 0.f ? 0.f : Dc * 0.12f);
			Camera->SetWorldLocationAndRotation(Cp, (Vise3 - Cp).Rotation());
		}
	}
	{	// -MzVueTir : camera de cote et en hauteur, cadree entre Arnaud et le point d'impact (captures du tir et du cratere)
		static const bool bVT = FParse::Param(FCommandLine::Get(), TEXT("MzVueTir"));
		if (bVT && ExploT < 10.f)
		{
			const FVector Pd = GetActorLocation() - FVector(0, 0, OEIL), Mid = FMath::Lerp(Pd, ExploLieu, 0.62f) + FVector(0, 0, 150.f);
			const float L = FMath::Max(FVector::Dist2D(Pd, ExploLieu), 800.f);
			const FVector Cp = Mid + FRotator(0, Lacet + 115.f, 0).Vector() * L * 0.62f + FVector(0, 0, L * 0.3f);
			Camera->SetWorldLocationAndRotation(Cp, (Mid - Cp).Rotation());
		}
	}
	FRotator R = Corps->GetComponentRotation(); R = FMath::RInterpTo(R, FRotator(0, LacetCorps, 0), Dt, 12.f);
	Corps->SetWorldRotation(FRotator(0, R.Yaw, 0)); Corps->SetRelativeLocation(FVector(0, 0, -OEIL + 95.f));
	MajMaillage(Dt, VitesseSol);
	Foulee += Dt * (VitesseSol > 0.3f ? 5.f + VitesseSol * 0.9f : 0.f);
	const float Am = bAuSol ? FMath::Clamp(VitesseSol / 5.f, 0.f, 1.f) * 38.f : 0.f, S = FMath::Sin(Foulee);
	if (Culbute > 0.f) { Culbute = FMath::Max(0.f, Culbute - Dt / 0.45f); if (bAuSol) Culbute = 0.f; }
	USceneComponent* Ba = (bArnaud && BassinA) ? BassinA : Bassin; const TArray<USceneComponent*>& Me = (bArnaud && BassinA) ? MembresA : Membres;
	Ba->SetRelativeRotation(FRotator(Culbute > 0.f ? -(1.f - Culbute) * 360.f * CulbuteTours : 0.f, 0, 0));
	if (Me.Num() == 4)
	{
		const float Air = bAuSol ? 0.f : 1.f;
		Me[0]->SetRelativeRotation(FRotator(S * Am + Air * 25.f, 0, 0)); Me[1]->SetRelativeRotation(FRotator(-S * Am - Air * 35.f, 0, 0));
		Me[2]->SetRelativeRotation(FRotator(-S * Am * 0.8f, 0, Air * 140.f)); Me[3]->SetRelativeRotation(FRotator(S * Am * 0.8f, 0, Air * -140.f));   // en l'air : bras en V sur les cotes
		const TArray<USceneComponent*>& Pl = (bArnaud && BassinA) ? PlisA : Plis;
		if (Pl.Num() == 4)
		{	// genoux et coudes : la jambe qui revient vers l'avant plie, les coudes plient en courant ; en l'air, elan, sommet, reception
			const float C = FMath::Cos(Foulee), Ac = Am / 38.f;
			float G0 = Ac * (10.f + 55.f * FMath::Max(0.f, C)), G1 = Ac * (10.f + 55.f * FMath::Max(0.f, -C)), Co = 12.f + Ac * 48.f;
			if (!bAuSol)
			{
				const float Mont = FMath::Clamp(VitZ / 700.f, -1.f, 1.f);   // 1 : on monte (jambes repliees), -1 : on retombe (jambes tendues pour la reception)
				G0 = 25.f + 45.f * FMath::Max(0.f, Mont) + 8.f; G1 = 35.f + 50.f * FMath::Max(0.f, Mont); Co = 25.f;
			}
			Pl[0]->SetRelativeRotation(FRotator(-G0, 0, 0)); Pl[1]->SetRelativeRotation(FRotator(-G1, 0, 0));
			Pl[2]->SetRelativeRotation(FRotator(Co, 0, 0)); Pl[3]->SetRelativeRotation(FRotator(Co, 0, 0));
			if (Fete > 0.f && !bAuSol) { Pl[2]->SetRelativeRotation(FRotator(-10.f, 0, 0)); Pl[3]->SetRelativeRotation(FRotator(-10.f, 0, 0)); }   // saut de joie : bras tendus
		}
		if (bArnaud && Vise > 0.f)
		{	// il vise : le fusil a deux mains, bras droit tendu vers l'avant, la main gauche vient soutenir le canon
			Me[3]->SetRelativeRotation(FRotator(86.f, 0, 0)); Me[2]->SetRelativeRotation(FRotator(78.f, 34.f, 0));
			if (Pl.Num() == 4) { Pl[3]->SetRelativeRotation(FRotator(0.f, 0, 0)); Pl[2]->SetRelativeRotation(FRotator(18.f, 0, 0)); }
		}
	}
	if (Echarpe.Num() == 3)
	{	// l'echarpe flotte vers l'arriere selon la vitesse, ondule, se souleve quand on tombe
		const float Vent = FMath::Clamp(VitesseSol / 6.f, 0.f, 1.5f) * 45.f + (bAuSol ? 0.f : FMath::Clamp(-VitZ / 900.f, -0.5f, 1.f) * 50.f) + 12.f;
		for (int32 k = 0; k < 3; k++) Echarpe[k]->SetRelativeRotation(FRotator(-(Vent * (k == 0 ? 1.f : 0.35f)) - 8.f * FMath::Sin(Temps * 7.f - k * 1.3f), 0, 6.f * FMath::Sin(Temps * 5.f - k)));
	}
}

void AMzMarcheur::BeginPlay()
{
	Super::BeginPlay();
	Teleporter(FVector(0, 90, 30), 0.f); // pres du centre de Saint-David-de-Falardeau
	ConstruireCorps(); if (!FParse::Param(FCommandLine::Get(), TEXT("MzHerosFormes"))) { ConstruireMaillages(); bMaillage = Maillages.Num() == 2 && Maillages[0]->GetSkeletalMeshAsset() != nullptr; }
	// heros faits dans Blender par defaut ; -MzHerosFormes : les anciens en formes simples
	if (FParse::Param(FCommandLine::Get(), TEXT("MzArnaud"))) ChoisirHeros(true); FParse::Value(FCommandLine::Get(), TEXT("MzDistCam="), DistCam); Corps->SetVisibility(false, true); Tangage = -12.f;
}

void AMzMarcheur::Noter(const FString& Ligne)
{
	UE_LOG(LogTemp, Display, TEXT("MozaPilote trajet : %s"), *Ligne);
	Journal += Ligne + TEXT("\n");
	FFileHelper::SaveStringToFile(Journal, *(FPaths::ProjectSavedDir() / TEXT("MzTrajet.txt")));
}

// Marche a pied : deplacement horizontal par balayage d'une capsule (glisse le long des murs), puis sol = le plus haut
// entre le maillage de collision sous les pieds et le relief (sauf la ou le relief est ignore : sous la ruine, dans les grottes).
void AMzMarcheur::Marcher(float Dt, float Av, float Co, float Vitesse, AMzModeDeJeu* Mode)
{
	UWorld* W = GetWorld(); const FVector Cam = GetActorLocation(); float Pied = Cam.Z - OEIL;
	FVector Dep = FRotator(0, Lacet, 0).RotateVector(FVector(Av, Co, 0)).GetClampedToMaxSize(1.f) * Vitesse * 100.f * Dt;
	FCollisionQueryParams Q(SCENE_QUERY_STAT(MzMarche), false, this);
	const FCollisionShape Caps = FCollisionShape::MakeCapsule(35.f, 60.f); const float Dz = MARCHE + 60.f + 1.f; // bas de la capsule au-dessus de la marche
	FVector2D P(Cam.X, Cam.Y);
	for (int32 it = 0; it < 3 && !Dep.IsNearlyZero(0.01f); it++)
	{
		FHitResult H; const FVector A(P.X, P.Y, Pied + Dz);
		if (!W->SweepSingleByChannel(H, A, A + Dep, FQuat::Identity, ECC_Visibility, Caps, Q)) { P += FVector2D(Dep.X, Dep.Y); break; }
		FVector N2(H.Normal.X, H.Normal.Y, 0); DernierChoc = H.ImpactPoint; DernierN = H.ImpactNormal; DernierComp = H.GetComponent() ? FString::Printf(TEXT("%s.%s face %d"), H.GetActor() ? *H.GetActor()->GetName() : TEXT("?"), *H.GetComponent()->GetName(), H.FaceIndex) : FString();
		if (H.ImpactNormal.Z > 0.55f || H.Normal.Z > 0.55f) { P += FVector2D(Dep.X, Dep.Y); break; } // rampe, eboulis, congere : c'est un sol, pas un mur
		if (H.bStartPenetrating) { if (N2.Normalize()) P += FVector2D(N2.X, N2.Y) * (H.PenetrationDepth + 1.f); else P += FVector2D(Dep.X, Dep.Y); break; }
		if (!N2.Normalize()) { P += FVector2D(Dep.X, Dep.Y); break; }
		P = FVector2D(H.Location.X, H.Location.Y) + FVector2D(N2.X, N2.Y) * 0.5f;
		const FVector Reste = Dep * (1.f - H.Time); Dep = Reste - N2 * FVector::DotProduct(Reste, N2);
	}
	// sol sous les pieds
	float Sol = -1e9f; FHitResult Hs; float SolMaille = -1e9f;
	// une petite boule plutot qu'un rayon : on tient sur le bord d'un mur ou d'une marche comme un vrai pied
	if (W->SweepSingleByChannel(Hs, FVector(P.X, P.Y, Pied + MARCHE + 5.f + 20.f), FVector(P.X, P.Y, Pied - 200000.f), FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(20.f), Q) && !Hs.bStartPenetrating) Sol = Hs.Location.Z - 20.f;
	SolMaille = Sol;
	if (Sol < -1e8f && W->LineTraceSingleByChannel(Hs, FVector(P.X, P.Y, Pied + MARCHE + 5.f), FVector(P.X, P.Y, Pied - 200000.f), ECC_Visibility, Q)) SolMaille = Sol = Hs.Location.Z;
	bool bForce = false;
	if (!Mode->SolIgnore(P.X / 100.f, P.Y / 100.f, Pied / 100.f))
	{
		const float T = Mode->Hauteur(P.X / 100.f, P.Y / 100.f) * 100.f;
		// sous terre (grotte, crypte) le relief est au-dessus : on l'ignore. Aussi des qu'une voute (collision) nous couvre et que le relief passe au-dessus d'elle.
		FHitResult Hp; const bool bVoute = W->LineTraceSingleByChannel(Hp, FVector(P.X, P.Y, Pied + 100.f), FVector(P.X, P.Y, Pied + 6000.f), ECC_Visibility, Q) && T > Hp.Location.Z - 50.f;
		if (T < Pied + 160.f && !bVoute && !Mode->SousTerre(P.X / 100.f, P.Y / 100.f, Pied / 100.f))
		{
			if (T > Pied + MARCHE + 5.f) bForce = true; // pente du relief : on la gravit comme avant
			Sol = FMath::Max(Sol, T);
		}
	}
	// filet : rien sous les pieds sur 30 m alors que le relief est au-dessus (on est passe sous une bouche ou un bord) : on remonte sur le relief
	if (Sol < Pied - 3000.f) { const float T = Mode->Hauteur(P.X / 100.f, P.Y / 100.f) * 100.f; if (T > Pied - 3000.f) { Sol = T; bForce = T > Pied + MARCHE + 5.f; } }
	if (VitZ <= 0.f && Sol >= Pied - 2.f) { Pied = bForce ? FMath::Max(FMath::FInterpTo(Pied, Sol, Dt, 10.f), Sol - 40.f) : FMath::Max(FMath::FInterpTo(Pied, Sol, Dt, 22.f), Sol - 15.f); VitZ = 0; bAuSol = true; }
	else if (VitZ <= 0.f && bAuSol && Pied - Sol < MARCHE) { Pied = Sol; VitZ = 0; }   // on descend la marche sans rebond
	else { if (bAuSol && Etape > 0 && Pied - Sol > 250.f) Noter(FString::Printf(TEXT("  chute a (%.1f %.1f) depuis %.2f m vers %.2f m (sol sous les pieds : %s)"), P.X / 100.f, P.Y / 100.f, Pied / 100.f, Sol / 100.f, Hs.GetComponent() ? *Hs.GetComponent()->GetName() : TEXT("-")));
	       VitZ -= PESANTEUR * Dt; Pied += VitZ * Dt; bAuSol = false; if (Pied <= Sol && VitZ <= 0.f) { Pied = Sol; VitZ = 0; bAuSol = true; } }
	if (bAuSol) SautsRestants = 2;   // tomber d'un bord sans avoir saute laisse deux sauts en l'air
	SolComp = (bAuSol && SolMaille >= Sol - 3.f && Hs.GetComponent()) ? Hs.GetComponent() : nullptr;
	if (Pied - (Cam.Z - OEIL) > 150.f && Etape > 0) Noter(FString::Printf(TEXT("  saut de %.1f m : relief %.1f, sol touche %.1f (%s), force %d"), (Pied - (Cam.Z - OEIL)) / 100.f, Mode->Hauteur(P.X / 100.f, P.Y / 100.f), Sol / 100.f, Hs.GetComponent() ? *Hs.GetComponent()->GetName() : TEXT("-"), bForce ? 1 : 0));
	SetActorLocationAndRotation(FVector(P.X, P.Y, Pied + OEIL), FRotator(Tangage, Lacet, 0));
}

void AMzMarcheur::Tick(float Dt)
{
	Super::Tick(Dt);
	APlayerController* PC = Cast<APlayerController>(GetController());
	AMzModeDeJeu* Mode = GetWorld()->GetAuthGameMode<AMzModeDeJeu>();
	if (!PC || !Mode) return;
	Temps += Dt; Dt = FMath::Min(Dt, 0.05f);
	if (!bPret && Mode->Zones.Num() > 0)
	{
		// Options de ligne de commande pour les captures automatiques :
		//   -MzZone=MAR -MzNiveau=7 -MzVue=haut|sol -MzCap=<degres> -MzCapture=<fichier.png> (capture a 8 s, quitte a 10 s)
		//   -MzRecul=<m> -MzTangage=<deg> -MzAlt=<m> -MzCible=sommet -MzAltCible=<m> : cadrages particuliers
		//   -MzLieu=<nom> : lieu nomme de la zone (nef, galerie, crypte, grotte_glace...), camera fixe
		//   -MzTrajet=<nom> -MzVitesse=<x> : parcours d'essai a pied, journal dans Saved/MzTrajet.txt
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
		bPret = true;
		{ float CapD = 0; FString SansZ; if (!FParse::Value(FCommandLine::Get(), TEXT("MzZone="), SansZ) && FParse::Value(FCommandLine::Get(), TEXT("MzCapDepart="), CapD)) Lacet = CapD; }   // -MzCapDepart=<deg> : direction du regard au depart (essais du laser)
		FString IdZ, Vue, NomLieu, NomTrajet; int32 Niv = 0; float Cap = 0;
		FParse::Value(FCommandLine::Get(), TEXT("MzVue="), Vue); FParse::Value(FCommandLine::Get(), TEXT("MzCap="), Cap);
		FParse::Value(FCommandLine::Get(), TEXT("MzCapture="), Capture); FParse::Value(FCommandLine::Get(), TEXT("MzLieu="), NomLieu);
		FParse::Value(FCommandLine::Get(), TEXT("MzTrajet="), NomTrajet); FParse::Value(FCommandLine::Get(), TEXT("MzVitesse="), VitesseEssai);
		if (FParse::Value(FCommandLine::Get(), TEXT("MzZone="), IdZ))
			for (AMzZone* Zo : Mode->Zones) if (Zo->Id == IdZ)
			{
				if (FParse::Value(FCommandLine::Get(), TEXT("MzNiveau="), Niv)) Zo->FixerNiveau(Niv);
				if (!Capture.IsEmpty() || !NomTrajet.IsEmpty()) Mode->ZoneAmbiance = Zo;
				FVector PL; float CapL = 0, TgL = 0;
				if (!NomLieu.IsEmpty() && Zo->Lieu(NomLieu, PL, CapL, TgL))
				{
					Lacet = CapL; Tangage = TgL; FParse::Value(FCommandLine::Get(), TEXT("MzTangage="), Tangage); bFixe = true; bVol = false;
					SetActorLocationAndRotation(PL * 100.f, FRotator(Tangage, Lacet, 0));
					continue;
				}
				if (!NomTrajet.IsEmpty())
				{
					Trajet = Zo->Trajet(NomTrajet);
					if (Trajet.Num() > 1)
					{
						const FVector& D = Trajet[0]; SetActorLocation(FVector(D.X, D.Y, FMath::Max(D.Z, Mode->Hauteur(D.X, D.Y)) + 2.f) * 100.f + FVector(0, 0, OEIL));
						Noter(FString::Printf(TEXT("debut du parcours %s, niveau %d, %d etapes"), *NomTrajet, Niv, Trajet.Num())); Etape = 1;
					}
					continue;
				}
				const bool bVueHaute = Vue != TEXT("sol"); float Recul = bVueHaute ? 330.f : 70.f; FParse::Value(FCommandLine::Get(), TEXT("MzRecul="), Recul);
				FString Cible; FParse::Value(FCommandLine::Get(), TEXT("MzCible="), Cible); const FVector2D Ce = Cible == TEXT("sommet") ? Zo->Sommet : Zo->Coeur; const FVector Dir = FRotator(0, Cap, 0).Vector();
				const float Xm = Ce.X - Dir.X * Recul, Zm = Ce.Y - Dir.Y * Recul;
				Lacet = Cap; Tangage = bVueHaute ? -22.f : 4.f; FParse::Value(FCommandLine::Get(), TEXT("MzTangage="), Tangage); bVol = bVueHaute; Altitude = 150; FParse::Value(FCommandLine::Get(), TEXT("MzAlt="), Altitude);
				float AltCible = 0; // -MzAltCible : hauteur de la camera par rapport au sol de la cible (vue haute)
				const float Zc = FParse::Value(FCommandLine::Get(), TEXT("MzAltCible="), AltCible) ? Mode->Hauteur(Ce.X, Ce.Y) + AltCible : Mode->Hauteur(Xm, Zm) + (bVueHaute ? Altitude : 1.7f);
				if (bVueHaute) Altitude = FMath::Max(2.f, Zc - Mode->Hauteur(Xm, Zm)); // le vol garde cette hauteur au-dessus du sol
				SetActorLocation(FVector(Xm * 100.f, Zm * 100.f, Zc * 100.f));
			}
	}
	if (!Capture.IsEmpty())
	{
		static float Duree = 10.f; static bool bDu = false; if (!bDu) { bDu = true; FParse::Value(FCommandLine::Get(), TEXT("MzDuree="), Duree); }   // -MzDuree=<s> : capture 2 s avant la fin
		if (!bPris && Temps > Duree - 2.f) { bPris = true; FScreenshotRequest::RequestScreenshot(Capture, false, false); }
		// -MzMesure : moyenne des images de 9 a 17 s (apres chargement et capture), pire image, dans Saved/MzFps.txt
		static const bool bMesure = FParse::Param(FCommandLine::Get(), TEXT("MzMesure")); static double SommeDt = 0; static int32 NbImg = 0; static float PireDt = 0;
		if (bMesure && Temps > 9.f && Temps < 17.f) { SommeDt += FApp::GetDeltaTime(); NbImg++; PireDt = FMath::Max(PireDt, float(FApp::GetDeltaTime())); }
		if (bMesure && Temps > 17.f && NbImg > 0)
		{
			FFileHelper::SaveStringToFile(FString::Printf(TEXT("%.1f i/s en moyenne, pire image %.1f ms, %d images\n"), NbImg / SommeDt, PireDt * 1000.f, NbImg), *(FPaths::ProjectSavedDir() / TEXT("MzFps.txt")));
			UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false); return;
		}
		if (Temps > Duree && !bMesure) { UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false); return; }
	}
	// sous terre (cryptes, grottes) : la lumiere du ciel fuit a travers les maillages proceduraux (pas de champ de distance) ;
	// on coupe l'eclairage indirect et on borne l'exposition : sombre, mais les braseros, les lueurs et la glace restent lisibles
	{
		const FVector Oe = GetActorLocation() / 100.f; const float Cible = Mode->SousTerre(Oe.X, Oe.Y, Oe.Z - OEIL / 100.f) ? 1.f : 0.f;
		Sous = (bFixe || Temps < 1.f) ? Cible : FMath::FInterpTo(Sous, Cible, Dt, 3.f);
		FPostProcessSettings& PP = Camera->PostProcessSettings;
		PP.bOverride_IndirectLightingIntensity = true; PP.IndirectLightingIntensity = FMath::Lerp(1.f, 0.06f, Sous);
		PP.bOverride_AutoExposureMaxBrightness = Sous > 0.01f; PP.AutoExposureMaxBrightness = FMath::Lerp(20.f, 1.2f, Sous);
		PP.bOverride_AutoExposureMinBrightness = Sous > 0.01f; PP.AutoExposureMinBrightness = FMath::Lerp(0.03f, 0.6f, Sous);
		PP.bOverride_AutoExposureBias = BiaisExpo != 0.f; PP.AutoExposureBias = BiaisExpo;   // fete du parcours de lave
		Camera->PostProcessBlendWeight = 1.f;
	}
	if (bFixe) return;
	auto T = [PC](const FKey& K) { return PC->IsInputKeyDown(K); };
	float Av = 0, Co = 0; bool bVite = T(EKeys::LeftShift);
	if (Etape > 0 && Etape < Trajet.Num())
	{
		// parcours d'essai : on marche droit vers l'etape, avec les memes regles que le joueur
		if (Temps < 3.f) { Marcher(Dt, 0, 0, 0, Mode); return; } // le monde finit de se poser
		const FVector Ici = GetActorLocation() / 100.f; const FVector& But = Trajet[Etape];
		const FVector2D D(But.X - Ici.X, But.Y - Ici.Y); TempsEtape += FMath::Min(Dt, 0.1f); // une saccade d'image ne compte pas comme un arret
		if (D.Size() < 1.3f)
		{
			Noter(FString::Printf(TEXT("etape %d atteinte en %.1f s : pieds a %.2f m (attendu %.2f)"), Etape, TempsEtape, Ici.Z - OEIL / 100.f, But.Z));
			Etape++; TempsEtape = 0; DistMin = 1e9f; TempsProgres = 0; Detour = 0;
			if (Etape < Trajet.Num()) { Marcher(Dt, 0, 0, 0, Mode); return; } // sinon la distance a l'ancienne etape servirait de reference de progres : faux detours
		}
		else if (TempsEtape > 90.f)
		{
			FVector2D Lo = FVector2D::ZeroVector; for (AMzZone* Zo : Mode->Zones) if (Zo->Id == TEXT("MAR")) { Lo = Zo->MondeVersLocal(FVector2D(Ici.X, Ici.Y)); const FVector2D Lc = Zo->MondeVersLocal(FVector2D(DernierChoc.X / 100.f, DernierChoc.Y / 100.f)); Noter(FString::Printf(TEXT("  dernier choc %s local (%.2f, %.2f) z %.2f m, normale (%.2f %.2f %.2f)"), *DernierComp, Lc.X, Lc.Y, DernierChoc.Z / 100.f, DernierN.X, DernierN.Y, DernierN.Z)); }
			Noter(FString::Printf(TEXT("ECHEC etape %d : bloque a %.1f m du but, pieds a %.2f m (attendu %.2f), local ruine (%.1f, %.1f)"), Etape, D.Size(), Ici.Z - OEIL / 100.f, But.Z, Lo.X, Lo.Y));
			for (AMzZone* Zo : Mode->Zones) if (Zo->Grotte.Num()) { int32 b = 0; for (int32 g = 1; g < Zo->Grotte.Num(); g++) if (FVector2D::Distance(Zo->Grotte[g].P, FVector2D(Ici)) < FVector2D::Distance(Zo->Grotte[b].P, FVector2D(Ici))) b = g; const FMzNoeudGrotte& n = Zo->Grotte[b]; if (FVector2D::Distance(n.P, FVector2D(Ici)) < 30.f) Noter(FString::Printf(TEXT("  grotte : noeud %d/%d a %.1f m, sol %.2f, haut %.2f, demi %.2f, glace %d"), b, Zo->Grotte.Num(), FVector2D::Distance(n.P, FVector2D(Ici)), n.Sol, n.Haut, n.Demi, n.Glace)); }
			Noter(FString::Printf(TEXT("  relief ici %.2f m, ignore %d, sous terre %d"), Mode->Hauteur(Ici.X, Ici.Y), Mode->SolIgnore(Ici.X, Ici.Y, Ici.Z - OEIL / 100.f) ? 1 : 0, Mode->SousTerre(Ici.X, Ici.Y, Ici.Z - OEIL / 100.f) ? 1 : 0));
			{ FHitResult Hd; FCollisionQueryParams Qd(SCENE_QUERY_STAT(MzDiag), true, this); Qd.bReturnFaceIndex = true; const FVector Pc = GetActorLocation() - FVector(0, 0, OEIL - 60.f);
			  if (GetWorld()->LineTraceSingleByChannel(Hd, Pc, Pc - FVector(0, 0, 500.f), ECC_Visibility, Qd)) Noter(FString::Printf(TEXT("  sous les pieds : %s a %.2f m, normale (%.2f %.2f %.2f), face %d"), Hd.GetComponent() ? *Hd.GetComponent()->GetName() : TEXT("?"), Hd.ImpactPoint.Z / 100.f, Hd.ImpactNormal.X, Hd.ImpactNormal.Y, Hd.ImpactNormal.Z, Hd.FaceIndex));
			  const FVector Dv = (FVector(But.X, But.Y, 0) * 100.f - FVector(Pc.X, Pc.Y, 0)).GetSafeNormal();
			  if (UProceduralMeshComponent* Pm = Hd.GetComponent() ? Cast<UProceduralMeshComponent>(Hd.GetComponent()) : nullptr) { const FVector Lp = Pm->GetComponentTransform().InverseTransformPosition(Pc) / 100.f; int32 nT = 0; Noter(FString::Printf(TEXT("  dans %s local (%.2f %.2f %.2f), %d sections"), *Pm->GetName(), Lp.X, Lp.Y, Lp.Z, Pm->GetNumSections()));
			    for (int32 si = 0; si < Pm->GetNumSections(); si++) if (const FProcMeshSection* Se = Pm->GetProcMeshSection(si)) for (int32 t = 0; t + 2 < Se->ProcIndexBuffer.Num() && nT < 40; t += 3) { FBox Bx(ForceInit); FVector Vt[3]; for (int32 v = 0; v < 3; v++) { Vt[v] = Se->ProcVertexBuffer[Se->ProcIndexBuffer[t + v]].Position / 100.f; Bx += Vt[v]; }
			      if (Bx.Max.X > Lp.X - 0.7f && Bx.Min.X < Lp.X + 0.7f && Bx.Max.Y > Lp.Y - 0.7f && Bx.Min.Y < Lp.Y + 0.7f && Bx.Max.Z > Lp.Z - 0.3f && Bx.Min.Z < Lp.Z + 1.5f) { nT++; Noter(FString::Printf(TEXT("    tri %d : (%.2f %.2f %.2f) (%.2f %.2f %.2f) (%.2f %.2f %.2f)"), t / 3, Vt[0].X, Vt[0].Y, Vt[0].Z, Vt[1].X, Vt[1].Y, Vt[1].Z, Vt[2].X, Vt[2].Y, Vt[2].Z)); } } }
			  for (float z : { 10.f, 60.f, 120.f }) if (GetWorld()->LineTraceSingleByChannel(Hd, Pc + FVector(0, 0, z - 60.f), Pc + FVector(0, 0, z - 60.f) + Dv * 200.f, ECC_Visibility, Qd)) { if (UProceduralMeshComponent* Pm = Cast<UProceduralMeshComponent>(Hd.GetComponent())) { int32 Ns = Pm->GetNumSections(), Fi = Hd.FaceIndex; for (int32 si = 0; si < Ns && Fi >= 0; si++) { const FProcMeshSection* Se = Pm->GetProcMeshSection(si); const int32 nt = Se ? Se->ProcIndexBuffer.Num() / 3 : 0; if (Fi < nt) { FString Tx; for (int32 v = 0; v < 3; v++) { const FVector P = Se->ProcVertexBuffer[Se->ProcIndexBuffer[Fi * 3 + v]].Position / 100.f; Tx += FString::Printf(TEXT(" (%.2f %.2f %.2f)"), P.X, P.Y, P.Z); } Noter(FString::Printf(TEXT("  triangle touche : section %d/%d, n %d :%s"), si, Ns, Fi, *Tx)); break; } Fi -= nt; } } Noter(FString::Printf(TEXT("  devant a +%.0f cm : %s a %.2f m, point (%.1f %.1f %.2f), normale (%.2f %.2f %.2f), face %d"), z, Hd.GetComponent() ? *Hd.GetComponent()->GetName() : TEXT("?"), Hd.Distance / 100.f, Hd.ImpactPoint.X / 100.f, Hd.ImpactPoint.Y / 100.f, Hd.ImpactPoint.Z / 100.f, Hd.ImpactNormal.X, Hd.ImpactNormal.Y, Hd.ImpactNormal.Z, Hd.FaceIndex)); } }
			Echecs++; Etape++; TempsEtape = 0; DistMin = 1e9f; TempsProgres = 0; Detour = 0;
			if (Etape < Trajet.Num()) { const FVector& N = Trajet[Etape - 1]; SetActorLocation(FVector(N.X, N.Y, N.Z + 1.f) * 100.f + FVector(0, 0, OEIL)); VitZ = 0; return; } // on repart de l'etape manquee (et pas de reference de progres prise sur l'ancienne etape)
		}
		if (Etape >= Trajet.Num())
		{
			Noter(FString::Printf(TEXT("FIN du parcours en %.0f s, %d echec(s)"), Temps, Echecs));
			UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false); return;
		}
		// comme un joueur : s'il n'avance plus, il contourne l'obstacle (un pas de cote, a gauche puis a droite)
		if (D.Size() < DistMin - 0.25f) { DistMin = D.Size(); TempsProgres = TempsEtape; }
		if (TempsEtape - TempsProgres > 1.2f && Detour <= 0.f) { Detour = 1.3f; CoteDetour = -CoteDetour; Noter(FString::Printf(TEXT("  detour a (%.1f %.1f %.2f), dernier choc %s en (%.1f %.1f %.2f) normale (%.2f %.2f %.2f)"), Ici.X, Ici.Y, Ici.Z - OEIL / 100.f, *DernierComp, DernierChoc.X / 100.f, DernierChoc.Y / 100.f, DernierChoc.Z / 100.f, DernierN.X, DernierN.Y, DernierN.Z)); }
		Lacet = FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X)); Tangage = 0; Av = 1.f;
		if (Detour > 0.f) { Detour -= Dt; Lacet += CoteDetour * 75.f; if (Detour <= 0.f) TempsProgres = TempsEtape; }
		{ int32 Suivi = -1; if (FParse::Value(FCommandLine::Get(), TEXT("MzSuivi="), Suivi) && Etape == Suivi) Noter(FString::Printf(TEXT("    pos (%.2f %.2f %.2f) but (%.2f %.2f) lacet %.0f dt %.3f"), Ici.X, Ici.Y, Ici.Z - OEIL / 100.f, But.X, But.Y, Lacet, Dt)); } // debogage : la trace d'une etape
		Marcher(Dt, Av, 0, 5.f * VitesseEssai, Mode);
		return;
	}
	float dx = 0, dy = 0; PC->GetInputMouseDelta(dx, dy);
	// manette : stick droit = camera, stick gauche = marcher, A = sauter, gachette droite = courir
	auto Stick = [PC](const FKey& X, const FKey& Y)
	{
		const FVector2D V(PC->GetInputAnalogKeyState(X), PC->GetInputAnalogKeyState(Y));
		const double Rayon = V.Size();
		// Zone morte circulaire, puis toute la course utile de 0 à 1.
		return Rayon <= 0.18 ? FVector2D::ZeroVector : V * (FMath::Min(1.0, (Rayon - 0.18) / 0.82) / Rayon);
	};
	const FVector2D VueStick = Stick(EKeys::Gamepad_RightX, EKeys::Gamepad_RightY);
	const FVector2D MarcheStick = Stick(EKeys::Gamepad_LeftX, EKeys::Gamepad_LeftY);
	dx += VueStick.X * 70.f * Dt; dy += VueStick.Y * 45.f * Dt;
	Lacet += dx * 2.2f; Tangage = FMath::Clamp(Tangage + dy * 2.2f, -85.f, 85.f);
	Av = (T(EKeys::W) || T(EKeys::Z) || T(EKeys::Up) ? 1.f : 0.f) - (T(EKeys::S) || T(EKeys::Down) ? 1.f : 0.f) + MarcheStick.Y;
	Co = (T(EKeys::D) || T(EKeys::Right) ? 1.f : 0.f) - (T(EKeys::A) || T(EKeys::Q) || T(EKeys::Left) ? 1.f : 0.f) + MarcheStick.X;
	bVite = bVite || PC->GetInputAnalogKeyState(EKeys::Gamepad_RightTriggerAxis) > 0.3f;
	{ const bool v = T(EKeys::V) || T(EKeys::Gamepad_RightThumbstick); if (v && !bV) bTroisieme = !bTroisieme; bV = v; }
	// H (ou LB) : changer de heros ; clic gauche, E ou Y : le fusil laser d'Arnaud. -MzArnaud : commencer avec lui ; -MzLaserEssai : il tire tout seul (captures)
	{ const bool hk = T(EKeys::H) || T(EKeys::Gamepad_LeftShoulder); if (hk && !bH) ChoisirHeros(!bArnaud); bH = hk; }
	// M : heros faits dans Blender (defaut) ou anciens heros en formes simples (secours)
	{ const bool mk = T(EKeys::M); if (mk && !bMk) { ConstruireMaillages(); bMaillage = !bMaillage; AnimCour = -1; } bMk = mk; }
	// L'essai emprunte le chemin de charge et de relâchement du joueur.
	static const bool Essai = FParse::Param(FCommandLine::Get(),TEXT("MzLaserEssai"));
	static const bool EssaiMobile = FParse::Param(FCommandLine::Get(),TEXT("MzMarcheVisee"));
	if (EssaiMobile && Temps > 5.f && Temps < 7.6f) Co = 0.55f;
	const bool EssaiAppui = Essai && Temps >= 6.f && FMath::Fmod(Temps-6.f,2.f)<1.f;
	const bool ClicBref = PC->WasInputKeyJustPressed(EKeys::LeftMouseButton) || PC->WasInputKeyJustPressed(EKeys::E)
		|| PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Top) || PC->WasInputKeyJustPressed(EKeys::Gamepad_RightShoulder)
		|| (Essai && Temps >= 5.f && Temps-Dt < 5.f);
	const bool bGachette = EssaiAppui || T(EKeys::LeftMouseButton) || T(EKeys::E) || T(EKeys::Gamepad_FaceButton_Top) || T(EKeys::Gamepad_RightShoulder);
	const bool bArme = bArnaud && !bVol && !bFixe && Fete <= 0.f;
	bPrecision = bArme && (T(EKeys::RightMouseButton) || FParse::Param(FCommandLine::Get(),TEXT("MzVisee")) || PC->GetInputAnalogKeyState(EKeys::Gamepad_LeftTriggerAxis) > 0.3f);
	if (!bArme) Charge = 0.f;
	if (bArme && bGachette && Recharge <= 0.f) Charge = FMath::Min(1.f, Charge + Dt/0.85f);
	const bool bDeclencher = bArme && !bGachette && (Charge > 0.f || ClicBref) && Recharge <= 0.f;
	const float Puissance = FMath::Max(Charge,0.055f);
	if (!bGachette) Charge = 0.f;
	if (bPrecision || Charge > 0.f || bDeclencher) Vise = 0.2f;
	{ static float Tourne = 0.f; static bool bT = false; if (!bT && Temps > 3.5f) { bT = true; if (FParse::Value(FCommandLine::Get(), TEXT("MzTourne="), Tourne)) Lacet += Tourne; } }   // -MzTourne=<deg> : pivoter une fois place (essais)
	{ static const bool bBasc = FParse::Param(FCommandLine::Get(), TEXT("MzBascule")); static int32 NbB = 0, Et = 0;   // -MzBascule : changements de heros (comme H) melanges a V et F
	  if (bBasc && NbB < 3 && Temps > 4.f + NbB) { NbB++; ChoisirHeros(!bArnaud); }
	  if (bBasc && Et == 0 && Temps > 4.5f) { Et = 1; bTroisieme = !bTroisieme; } if (bBasc && Et == 1 && Temps > 5.5f) { Et = 2; bVol = true; Altitude = 60; }
	  if (bBasc && Et == 2 && Temps > 6.5f) { Et = 3; bVol = false; VitZ = 0; } if (bBasc && Et == 3 && Temps > 6.8f) { Et = 4; bTroisieme = !bTroisieme; } }
	MajLaser(Dt);
	bool bSaut = T(EKeys::SpaceBar) || T(EKeys::Gamepad_FaceButton_Bottom);
	if (bRobot) { Lacet = RobotLacet; Av = RobotAv; Co = 0; bVite = false; bSaut = bRobotSaut; bRobotSaut = false; bEspace = false; }
	if (Fete > 0.f) { Fete -= Dt; if (bAuSol && !bVol) { VitZ = 900.f + FMath::FRand() * 250.f; bAuSol = false; SautsRestants = 0; SolComp = nullptr; Culbute = 1.f; CulbuteTours = FMath::FRand() < 0.35f ? 2.f : 1.f; } }
	else if (!bVol)
	{
		GraceBord = FMath::Max(0.f,GraceBord-Dt);
		MemoireSaut = FMath::Max(0.f,MemoireSaut-Dt);
		if ((bSaut && !bEspace) || PC->WasInputKeyJustPressed(EKeys::SpaceBar) || PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Bottom)) MemoireSaut = 0.12f;
		if (MemoireSaut > 0.f && SautsDisponibles() > 0)
		{
			Sauter();
			MemoireSaut = 0.f;
		}
	}
	bEspace = bSaut;
	{	// -MzSautEssai=<1..3> : sauts automatiques (le suivant au sommet du precedent), hauteur atteinte notee dans Saved/MzTrajet.txt
		static int32 NbS = -1; static bool bActif = false; static float Pause = 0, Z0 = 0, ZMax = 0; static int32 Fait = 0;
		if (NbS < 0) { NbS = 0; FParse::Value(FCommandLine::Get(), TEXT("MzSautEssai="), NbS); }
		if (NbS > 0 && !bVol && !bFixe && Temps > 4.f)
		{
			const float Pz = GetActorLocation().Z - OEIL;
			if (bAuSol)
			{
				if (bActif) { bActif = false; Pause = 0; Noter(FString::Printf(TEXT("%s, %d saut(s) : sommet a %.2f m au-dessus du depart"), bArnaud ? TEXT("Arnaud") : TEXT("heros"), Fait, (ZMax - Z0) / 100.f)); }
				Pause += Dt; if (Pause > 1.5f) { Z0 = ZMax = Pz; Fait = 1; bActif = true; Sauter(); }
			}
			else if (bActif) { ZMax = FMath::Max(ZMax, Pz); if (VitZ <= 0.f && Fait < NbS && SautsRestants > 0) { Sauter(); Fait++; } }
		}
	}
	const bool f = T(EKeys::F) || T(EKeys::Gamepad_DPad_Left); if (f && !bF) { bVol = !bVol; Elan = FVector::ZeroVector; GraceBord = MemoireSaut = Charge = 0.f; bAuSol = false; VitZ = 0.f; if (bVol) Altitude = 60; } bF = f;
	// Vitesses en m/s, accélération en m/s² dans le repère du monde.
	// Tourner la caméra ne réoriente pas instantanément la vitesse en l'air.
	const float Vitesse = bVol ? (bVite ? 125.f : 38.f) : (bPrecision || Charge > 0.f) ? 2.6f : bVite ? 8.8f : 5.f;
	const FVector L = GetActorLocation();
	const FRotator CapMouvement(0,Lacet,0);
	const FVector Cible = CapMouvement.RotateVector(FVector(Av,Co,0)).GetClampedToMaxSize(1.f) * Vitesse;
	const float Accel = bVol ? 175.f : bAuSol ? (Cible.IsNearlyZero() ? 54.f : 37.f) : 23.f;
	Elan += (Cible-Elan).GetClampedToMaxSize(Accel*Dt);
	if (bVol)
	{
		FVector Position = L + Elan * 100.f * Dt;
		const float Vertical = (bSaut ? 1.f : 0.f) - ((T(EKeys::LeftControl) || T(EKeys::Gamepad_FaceButton_Right)) ? 1.f : 0.f);
		Altitude = FMath::Clamp(Altitude + Vertical * 40.f * Dt, 2.f, 600.f);
		const float Sol = Mode->Hauteur(Position.X / 100.f, Position.Y / 100.f);
		Position.Z = FMath::FInterpTo(Position.Z, (Sol + Altitude) * 100.f, Dt, 10.f);
		SetActorLocationAndRotation(Position, FRotator(Tangage, Lacet, 0));
	}
	else
	{
		const FVector Local = CapMouvement.UnrotateVector(Elan);
		const float Module = Elan.Size();
		const bool bAvant = bAuSol;
		if (Module > KINDA_SMALL_NUMBER) Marcher(Dt,Local.X/Module,Local.Y/Module,Module,Mode);
		else Marcher(Dt,0,0,0,Mode);
		if (bAvant && !bAuSol && VitZ <= 0.f) GraceBord = 0.095f;
		if (Dt > SMALL_NUMBER)
		{
			// Supprimer la composante bloquée par un mur pour éviter le départ en trombe.
			const FVector Delta = GetActorLocation()-L;
			Elan = FVector(Delta.X,Delta.Y,0).GetClampedToMaxSize(Module*100.f*Dt)/(100.f*Dt);
		}
	}
	const float VitesseReelle = Dt > SMALL_NUMBER ? FVector::Dist2D(L,GetActorLocation())/(100.f*Dt) : 0.f;
	MajVue(Dt,FMath::Min(VitesseReelle,9.f));
	if (bDeclencher) Tirer(Puissance);
	const FVector Ici = GetActorLocation();
	// niveau de la zone ou l'on se trouve
	const bool h = T(EKeys::PageUp) || T(EKeys::Gamepad_DPad_Up), b = T(EKeys::PageDown) || T(EKeys::Gamepad_DPad_Down);
	if (AMzZone* Z = Mode->ZoneEn(Ici.X / 100.f, Ici.Y / 100.f)) { if (h && !bHaut) Z->ChangerNiveau(+1); if (b && !bBas) Z->ChangerNiveau(-1); }
	bHaut = h; bBas = b;
	if (T(EKeys::Escape)) UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false);
}
