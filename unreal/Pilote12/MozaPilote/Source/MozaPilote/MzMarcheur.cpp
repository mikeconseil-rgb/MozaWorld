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
#include "UnrealClient.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"

static const float OEIL = 170.f;      // cm au-dessus des pieds
static const float MARCHE = 45.f;     // plus haute marche franchie sans sauter (cm)
// Sauts, memes valeurs que la version web : pesanteur 24 m/s2, elans 11,5 / 10,5 / 12 m/s, soit environ 2,7 m, 5 m et 8 m de haut.
static const float PESANTEUR = 2400.f, SAUT1 = 1150.f, SAUT2 = 1050.f, SAUT3 = 1200.f;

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
			if (!D) { D = UMaterialInstanceDynamic::Create(Base, this); D->SetVectorParameterValue(TEXT("Couleur"), Co); D->SetScalarParameterValue(TEXT("Rugosite"), Rug); }
			C->SetMaterial(0, D);
		}
		return C;
	};
	auto Pivot = [&](USceneComponent* Parent, const FVector& PosCm) { USceneComponent* S = NewObject<USceneComponent>(this); S->SetupAttachment(Parent); S->RegisterComponent(); S->SetRelativeLocation(PosCm); return S; };
	const FLinearColor Rouge(0.5f, 0.05f, 0.035f), RougeF(0.3f, 0.025f, 0.02f), Peau(0.78f, 0.52f, 0.38f), Brun(0.1f, 0.06f, 0.035f), Cuir(0.18f, 0.1f, 0.05f), Or(0.85f, 0.55f, 0.12f), Noir(0.01f, 0.01f, 0.01f), Echarpe0(0.95f, 0.62f, 0.08f);
	// le Bassin est a 95 cm des pieds ; formes arrondies (spheres et cylindres), devant = +X
	Piece(Bassin, Boule, FVector(0, 0, 4), FVector(28, 36, 26), Cuir);                // bassin
	Piece(Bassin, Boule, FVector(0, 0, 30), FVector(28, 36, 50), Rouge);              // ventre
	Piece(Bassin, Boule, FVector(0, 0, 45), FVector(28, 46, 26), Rouge);              // epaules
	Piece(Bassin, Cyl, FVector(0, 0, 9), FVector(31, 38, 7), Or, 0.3f);               // ceinture
	Piece(Bassin, Boule, FVector(15, 0, 9), FVector(5, 8, 8), Or, 0.3f);              // boucle
	Piece(Bassin, Cyl, FVector(0, 0, 58), FVector(11, 11, 10), Peau);                 // cou
	Piece(Bassin, Boule, FVector(0, 0, 73), FVector(25, 23, 27), Peau);               // tete
	Piece(Bassin, Boule, FVector(-2, 0, 80), FVector(27, 25, 17), Brun);              // cheveux
	Piece(Bassin, Boule, FVector(-7, 0, 73), FVector(16, 24, 22), Brun);
	for (int32 c = -1; c <= 1; c += 2) { Piece(Bassin, Boule, FVector(11.2f, c * 4.6f, 74), FVector(2.6f, 2.6f, 3.4f), Noir, 0.2f); Piece(Bassin, Boule, FVector(0, c * 12.f, 73), FVector(4, 3, 6), Peau); }
	Piece(Bassin, Boule, FVector(12.f, 0, 70), FVector(3.5f, 3.f, 4.f), Peau);        // nez
	// jambes (pivot a la hanche), bras (pivot a l'epaule) : memes indices qu'avant dans Membres
	for (int32 c = -1; c <= 1; c += 2)
	{
		USceneComponent* J = Pivot(Bassin, FVector(0, c * 10.f, 0)); Membres.Add(J);
		Piece(J, Cyl, FVector(0, 0, -24), FVector(15, 15, 44), Brun); Piece(J, Boule, FVector(0, 0, -47), FVector(14, 14, 14), Brun);
		Piece(J, Cyl, FVector(0, 0, -68), FVector(13, 13, 40), Brun); Piece(J, Boule, FVector(5, 0, -89), FVector(27, 15, 13), Cuir, 0.4f);
	}
	for (int32 c = -1; c <= 1; c += 2)
	{
		USceneComponent* B = Pivot(Bassin, FVector(0, c * 26.f, 48)); Membres.Add(B);
		Piece(B, Boule, FVector(0, 0, 0), FVector(15, 15, 15), Rouge); Piece(B, Cyl, FVector(0, 0, -15), FVector(11, 11, 28), Rouge);
		Piece(B, Boule, FVector(0, 0, -30), FVector(10.5f, 10.5f, 10.5f), RougeF); Piece(B, Cyl, FVector(0, 0, -43), FVector(9.5f, 9.5f, 26), Peau);
		Piece(B, Cyl, FVector(0, 0, -39), FVector(11.5f, 11.5f, 6), Or, 0.3f);      // brassard
		Piece(B, Boule, FVector(0, 0, -58), FVector(11, 10, 12), Peau);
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
	Lacet = LacetDeg; Tangage = -12.f; VitZ = 0; bAuSol = true; bVol = false; SautsRestants = 2; Culbute = 0; SolComp = nullptr;
	SetActorLocationAndRotation(PiedM * 100.f + FVector(0, 0, OEIL), FRotator(Tangage, Lacet, 0)); DernierPied = PiedM * 100.f;
}
void AMzMarcheur::Pousser(const FVector& DeltaCm) { SetActorLocation(GetActorLocation() + DeltaCm); DernierPied += DeltaCm; }
void AMzMarcheur::Sauter()
{
	if (bVol || bFixe) return;
	if (bAuSol) { VitZ = SAUT1; bAuSol = false; SautsRestants = 2; SolComp = nullptr; }
	else if (SautsRestants > 0) { const bool bTriple = SautsRestants == 1; VitZ = bTriple ? SAUT3 : SAUT2; SautsRestants--; Culbute = 1.f; CulbuteTours = bTriple ? 2.f : 1.f; }
}

// Vue a la troisieme personne : la camera recule derriere l'oeil (sans traverser le decor) et le corps s'anime.
void AMzMarcheur::MajVue(float Dt, float VitesseSol)
{
	static const bool bForce3 = FParse::Param(FCommandLine::Get(), TEXT("MzTroisieme"));   // -MzTroisieme : garder la troisieme personne pendant une capture
	const bool bCorps = bTroisieme && !bFixe && !bVol && (Capture.IsEmpty() || bForce3);
	DistVue = FMath::FInterpTo(DistVue, bCorps ? DistCam : 0.f, Dt, 8.f);
	float D = DistVue;
	if (D > 5.f)
	{
		const FVector O = GetActorLocation(), But = O + GetActorRotation().RotateVector(FVector(-D, 0, 45.f));
		FHitResult H; FCollisionQueryParams Q(SCENE_QUERY_STAT(MzCam), false, this);
		if (GetWorld()->SweepSingleByChannel(H, O, But, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(18.f), Q)) D *= FMath::Max(H.Time - 0.02f, 0.05f);
		if (AMzModeDeJeu* Mode = GetWorld()->GetAuthGameMode<AMzModeDeJeu>())
		{	// ni sous le relief
			FVector C = O + GetActorRotation().RotateVector(FVector(-D, 0, 45.f * D / FMath::Max(DistVue, 1.f))); const float T = Mode->Hauteur(C.X / 100.f, C.Y / 100.f) * 100.f + 40.f;
			if (C.Z < T && !Mode->SousTerre(O.X / 100.f, O.Y / 100.f, (O.Z - OEIL) / 100.f)) { Camera->SetWorldLocation(FVector(C.X, C.Y, T)); Camera->SetWorldRotation((O - FVector(C.X, C.Y, T)).Rotation()); goto corps; }
		}
		Camera->SetRelativeLocationAndRotation(FVector(-D, 0, 45.f * D / FMath::Max(DistVue, 1.f)), FRotator::ZeroRotator);
	}
	else Camera->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator);
corps:
	Corps->SetVisibility(bCorps && DistVue > 120.f, true);
	if (!bCorps) return;
	// le corps regarde ou il va ; foulee, bras, culbute des sauts
	const FVector Pied = GetActorLocation() - FVector(0, 0, OEIL); const FVector Dp = Pied - DernierPied; DernierPied = Pied;
	if (FVector2D(Dp.X, Dp.Y).Size() > 60.f * Dt) LacetCorps = FMath::RadiansToDegrees(FMath::Atan2(Dp.Y, Dp.X));
	FRotator R = Corps->GetComponentRotation(); R = FMath::RInterpTo(R, FRotator(0, LacetCorps, 0), Dt, 12.f);
	Corps->SetWorldRotation(FRotator(0, R.Yaw, 0)); Corps->SetRelativeLocation(FVector(0, 0, -OEIL + 95.f));
	Foulee += Dt * (VitesseSol > 0.3f ? 5.f + VitesseSol * 0.9f : 0.f);
	const float Am = bAuSol ? FMath::Clamp(VitesseSol / 5.f, 0.f, 1.f) * 38.f : 0.f, S = FMath::Sin(Foulee);
	if (Culbute > 0.f) { Culbute = FMath::Max(0.f, Culbute - Dt / 0.45f); if (bAuSol) Culbute = 0.f; }
	Bassin->SetRelativeRotation(FRotator(Culbute > 0.f ? -(1.f - Culbute) * 360.f * CulbuteTours : 0.f, 0, 0));
	if (Membres.Num() == 4)
	{
		const float Air = bAuSol ? 0.f : 1.f;
		Membres[0]->SetRelativeRotation(FRotator(S * Am + Air * 25.f, 0, 0)); Membres[1]->SetRelativeRotation(FRotator(-S * Am - Air * 35.f, 0, 0));
		Membres[2]->SetRelativeRotation(FRotator(-S * Am * 0.8f, 0, Air * 140.f)); Membres[3]->SetRelativeRotation(FRotator(S * Am * 0.8f, 0, Air * -140.f));   // en l'air : bras en V sur les cotes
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
	SetActorLocation(FVector(0, 9000, 3000)); // pres du centre de Saint-David-de-Falardeau
	ConstruireCorps(); Corps->SetVisibility(false, true); Tangage = -12.f;
	if (APlayerController* PC = Cast<APlayerController>(GetController())) { PC->SetInputMode(FInputModeGameOnly()); PC->bShowMouseCursor = false; }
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
	FVector Dep = FRotator(0, Lacet, 0).RotateVector(FVector(Av, Co, 0)).GetSafeNormal() * Vitesse * 100.f * Dt;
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
		bPret = true;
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
		if (!bPris && Temps > 8.f) { bPris = true; FScreenshotRequest::RequestScreenshot(Capture, false, false); }
		// -MzMesure : moyenne des images de 9 a 17 s (apres chargement et capture), pire image, dans Saved/MzFps.txt
		static const bool bMesure = FParse::Param(FCommandLine::Get(), TEXT("MzMesure")); static double SommeDt = 0; static int32 NbImg = 0; static float PireDt = 0;
		if (bMesure && Temps > 9.f && Temps < 17.f) { SommeDt += FApp::GetDeltaTime(); NbImg++; PireDt = FMath::Max(PireDt, float(FApp::GetDeltaTime())); }
		if (bMesure && Temps > 17.f && NbImg > 0)
		{
			FFileHelper::SaveStringToFile(FString::Printf(TEXT("%.1f i/s en moyenne, pire image %.1f ms, %d images\n"), NbImg / SommeDt, PireDt * 1000.f, NbImg), *(FPaths::ProjectSavedDir() / TEXT("MzFps.txt")));
			UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false); return;
		}
		if (Temps > 10.f && !bMesure) { UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false); return; }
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
	auto Axe = [PC](const FKey& K) { const float v = PC->GetInputAnalogKeyState(K); return FMath::Abs(v) < 0.18f ? 0.f : v; };
	dx += Axe(EKeys::Gamepad_RightX) * 70.f * Dt; dy += Axe(EKeys::Gamepad_RightY) * 45.f * Dt;
	Lacet += dx * 2.2f; Tangage = FMath::Clamp(Tangage + dy * 2.2f, -85.f, 85.f);
	Av = (T(EKeys::W) || T(EKeys::Z) || T(EKeys::Up) ? 1.f : 0.f) - (T(EKeys::S) || T(EKeys::Down) ? 1.f : 0.f) + Axe(EKeys::Gamepad_LeftY);
	Co = (T(EKeys::D) || T(EKeys::Right) ? 1.f : 0.f) - (T(EKeys::A) || T(EKeys::Q) || T(EKeys::Left) ? 1.f : 0.f) + Axe(EKeys::Gamepad_LeftX);
	bVite = bVite || PC->GetInputAnalogKeyState(EKeys::Gamepad_RightTriggerAxis) > 0.3f;
	{ const bool v = T(EKeys::V); if (v && !bV) bTroisieme = !bTroisieme; bV = v; }
	bool bSaut = T(EKeys::SpaceBar) || T(EKeys::Gamepad_FaceButton_Bottom);
	if (bRobot) { Lacet = RobotLacet; Av = RobotAv; Co = 0; bVite = false; bSaut = bRobotSaut; bRobotSaut = false; bEspace = false; }
	if (Fete > 0.f) { Fete -= Dt; if (bAuSol && !bVol) { VitZ = 900.f + FMath::FRand() * 250.f; bAuSol = false; SautsRestants = 0; SolComp = nullptr; Culbute = 1.f; CulbuteTours = FMath::FRand() < 0.35f ? 2.f : 1.f; } }
	else if (bSaut && !bEspace && !bVol) Sauter();
	bEspace = bSaut;
	const bool f = T(EKeys::F); if (f && !bF) { bVol = !bVol; if (bVol) Altitude = 60; else VitZ = 0; } bF = f;
	const float Vitesse = (bVol ? 60.f : 5.f) * (bVite ? 3.f : 1.f); // metres par seconde
	FVector L = GetActorLocation();
	if (bVol)
	{
		L += FRotator(0, Lacet, 0).RotateVector(FVector(Av, Co, 0)).GetSafeNormal() * Vitesse * 100.f * Dt;
		Altitude = FMath::Clamp(Altitude + ((T(EKeys::SpaceBar) ? 1.f : 0.f) - (T(EKeys::LeftControl) ? 1.f : 0.f)) * 40.f * Dt, 2.f, 600.f);
		const float Sol = Mode->Hauteur(L.X / 100.f, L.Y / 100.f);
		L.Z = FMath::FInterpTo(L.Z, (Sol + Altitude) * 100.f, Dt, 10.f);
		SetActorLocationAndRotation(L, FRotator(Tangage, Lacet, 0));
	}
	else Marcher(Dt, Av, Co, Vitesse, Mode);
	MajVue(Dt, (Av != 0.f || Co != 0.f) ? Vitesse : 0.f);
	L = GetActorLocation();
	// niveau de la zone ou l'on se trouve
	const bool h = T(EKeys::PageUp), b = T(EKeys::PageDown);
	if (AMzZone* Z = Mode->ZoneEn(L.X / 100.f, L.Y / 100.f)) { if (h && !bHaut) Z->ChangerNiveau(+1); if (b && !bBas) Z->ChangerNiveau(-1); }
	bHaut = h; bBas = b;
	if (T(EKeys::Escape)) UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false);
}
