#include "MzMarcheur.h"
#include "MzModeDeJeu.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

AMzMarcheur::AMzMarcheur()
{
	PrimaryActorTick.bCanEverTick = true;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	RootComponent = Camera;
}

void AMzMarcheur::BeginPlay()
{
	Super::BeginPlay();
	SetActorLocation(FVector(0, 9000, 3000)); // pres du centre de Saint-David-de-Falardeau
	if (APlayerController* PC = Cast<APlayerController>(GetController())) { PC->SetInputMode(FInputModeGameOnly()); PC->bShowMouseCursor = false; }
}

void AMzMarcheur::Tick(float Dt)
{
	Super::Tick(Dt);
	APlayerController* PC = Cast<APlayerController>(GetController());
	AMzModeDeJeu* Mode = GetWorld()->GetAuthGameMode<AMzModeDeJeu>();
	if (!PC || !Mode) return;
	Temps += Dt;
	if (!bPret && Mode->Zones.Num() > 0)
	{
		// Options de ligne de commande pour les captures automatiques :
		//   -MzZone=MAR -MzNiveau=7 -MzVue=haut|sol -MzCap=<degres> -MzCapture=<fichier.png> (capture a 8 s, quitte a 10 s)
		//   -MzRecul=<m> -MzTangage=<deg> -MzAlt=<m> -MzCible=sommet -MzAltCible=<m> : cadrages particuliers
		bPret = true;
		FString IdZ, Vue; int32 Niv = 0; float Cap = 0;
		FParse::Value(FCommandLine::Get(), TEXT("MzVue="), Vue); FParse::Value(FCommandLine::Get(), TEXT("MzCap="), Cap);
		FParse::Value(FCommandLine::Get(), TEXT("MzCapture="), Capture);
		if (FParse::Value(FCommandLine::Get(), TEXT("MzZone="), IdZ))
			for (AMzZone* Zo : Mode->Zones) if (Zo->Id == IdZ)
			{
				if (FParse::Value(FCommandLine::Get(), TEXT("MzNiveau="), Niv)) Zo->FixerNiveau(Niv);
				if (!Capture.IsEmpty()) Mode->ZoneAmbiance = Zo;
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
		if (Temps > 10.f) { UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false); return; }
	}
	float dx = 0, dy = 0; PC->GetInputMouseDelta(dx, dy);
	Lacet += dx * 2.2f; Tangage = FMath::Clamp(Tangage + dy * 2.2f, -85.f, 85.f);
	auto T = [PC](const FKey& K) { return PC->IsInputKeyDown(K); };
	const float Av = (T(EKeys::W) || T(EKeys::Z) || T(EKeys::Up) ? 1.f : 0.f) - (T(EKeys::S) || T(EKeys::Down) ? 1.f : 0.f);
	const float Co = (T(EKeys::D) || T(EKeys::Right) ? 1.f : 0.f) - (T(EKeys::A) || T(EKeys::Q) || T(EKeys::Left) ? 1.f : 0.f);
	const bool f = T(EKeys::F); if (f && !bF) { bVol = !bVol; if (bVol) Altitude = 60; } bF = f;
	const float Vitesse = (bVol ? 60.f : 5.f) * (T(EKeys::LeftShift) ? 3.f : 1.f); // metres par seconde
	const FRotator Cap(0, Lacet, 0);
	FVector L = GetActorLocation() + (Cap.RotateVector(FVector(Av, Co, 0)).GetSafeNormal() * Vitesse * 100.f * Dt);
	if (bVol) Altitude = FMath::Clamp(Altitude + ((T(EKeys::SpaceBar) ? 1.f : 0.f) - (T(EKeys::LeftControl) ? 1.f : 0.f)) * 40.f * Dt, 2.f, 600.f);
	const float Sol = Mode->Hauteur(L.X / 100.f, L.Y / 100.f);
	const float Cible = (Sol + (bVol ? Altitude : 1.7f)) * 100.f;
	L.Z = FMath::FInterpTo(L.Z, Cible, Dt, 10.f);
	SetActorLocationAndRotation(L, FRotator(Tangage, Lacet, 0));
	// niveau de la zone ou l'on se trouve
	const bool h = T(EKeys::PageUp), b = T(EKeys::PageDown);
	if (AMzZone* Z = Mode->ZoneEn(L.X / 100.f, L.Y / 100.f)) { if (h && !bHaut) Z->ChangerNiveau(+1); if (b && !bBas) Z->ChangerNiveau(-1); }
	bHaut = h; bBas = b;
	if (T(EKeys::Escape)) UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false);
}
