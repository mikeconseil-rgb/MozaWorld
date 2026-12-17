#include "LzModeLutrin.h"
#include "LzPlateau.h"
#include "LzTitan.h"
#include "LzHud.h"
#include "LzSon.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/PostProcessVolume.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "UnrealClient.h"

ALzModeLutrin::ALzModeLutrin()
{
	PrimaryActorTick.bCanEverTick = true;
	DefaultPawnClass = ALzTitan::StaticClass();
	HUDClass = ALzHud::StaticClass();
}

ALzTitan* ALzModeLutrin::Titan() const { return Cast<ALzTitan>(UGameplayStatics::GetPlayerPawn(this, 0)); }

void ALzModeLutrin::BeginPlay()
{
	Super::BeginPlay();
	UWorld* W = GetWorld();
	// crépuscule : un soleil bas et chaud, un ciel qui laisse briller les éclats
	Soleil = W->SpawnActor<ADirectionalLight>(FVector(0, 0, 50000), FRotator(-24, 35, 0));
	Soleil->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	if (UDirectionalLightComponent* L = Cast<UDirectionalLightComponent>(Soleil->GetLightComponent())) { L->SetAtmosphereSunLight(true); L->SetIntensity(4.f); L->SetLightColor(FLinearColor(1.f, .78f, .55f)); }
	W->SpawnActor<ASkyAtmosphere>();
	ASkyLight* Ciel = W->SpawnActor<ASkyLight>(FVector(0, 0, 60000), FRotator::ZeroRotator);
	Ciel->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	Ciel->GetLightComponent()->SetRealTimeCapture(true); Ciel->GetLightComponent()->SetIntensity(.7f);
	if (APostProcessVolume* PP = W->SpawnActor<APostProcessVolume>())
	{
		PP->bUnbound = true; FPostProcessSettings& S = PP->Settings;
		S.bOverride_BloomIntensity = true; S.BloomIntensity = 1.1f;
		S.bOverride_VignetteIntensity = true; S.VignetteIntensity = .55f;
		S.bOverride_AutoExposureMinBrightness = true; S.AutoExposureMinBrightness = -1.f;
		S.bOverride_AutoExposureMaxBrightness = true; S.AutoExposureMaxBrightness = 3.f;
		S.bOverride_DepthOfFieldFocalDistance = false;
	}
	// les mondes exportés du web (unreal/Pilote12/Donnees/lutrin, outils/exporter-lutrin.js)
	DossierMondes = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("../Donnees/lutrin"));
	if (!FPaths::DirectoryExists(DossierMondes)) DossierMondes = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("Donnees/lutrin"));
	FString Texte; TSharedPtr<FJsonObject> R;
	if (FFileHelper::LoadFileToString(Texte, *(DossierMondes / TEXT("mondes.json"))) && FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texte), R) && R.IsValid())
		for (const TSharedPtr<FJsonValue>& V : R->GetArrayField(TEXT("mondes"))) Mondes.Add(V->AsString());
	if (!Mondes.Num()) { UE_LOG(LogTemp, Error, TEXT("Lutrin : aucun monde dans %s"), *DossierMondes); return; }
	FString Id; if (FParse::Value(FCommandLine::Get(), TEXT("LzMonde="), Id)) ChoixMonde = FMath::Max(0, Mondes.IndexOfByKey(Id));
	FParse::Value(FCommandLine::Get(), TEXT("LzFaction="), ChoixFaction);
	FParse::Value(FCommandLine::Get(), TEXT("LzRivaux="), ChoixRivaux); FParse::Value(FCommandLine::Get(), TEXT("LzDuree="), ChoixDuree);
	FParse::Value(FCommandLine::Get(), TEXT("LzAuto="), AutoManches);
	FParse::Value(FCommandLine::Get(), TEXT("LzPas="), Partie.PasParTour);
	FParse::Value(FCommandLine::Get(), TEXT("LzOmbre="), Partie.OmbreDistance);
	FParse::Value(FCommandLine::Get(), TEXT("LzCapture="), CaptureFichier); FParse::Value(FCommandLine::Get(), TEXT("LzVue="), CaptureVue);
	bCaptureChoix = FParse::Param(FCommandLine::Get(), TEXT("LzChoix"));
	Plat = W->SpawnActor<ALzPlateau>();
	ChargerMonde(ChoixMonde);
	if (AutoManches >= 0) Commencer();
}

void ALzModeLutrin::ChargerMonde(int32 k)
{
	if (!Mondes.Num()) return;
	ChoixMonde = (k + Mondes.Num()) % Mondes.Num();
	if (!Partie.Charger(DossierMondes / (Mondes[ChoixMonde] + TEXT(".json")))) { UE_LOG(LogTemp, Error, TEXT("Lutrin : monde illisible %s"), *Mondes[ChoixMonde]); return; }
	Partie.Joueurs.Reset(); Partie.Own.Init(-1, Partie.T.Num()); Partie.Niv.Init(0, Partie.T.Num()); Partie.Liens.Reset(); Partie.Betes.Reset(); Partie.Stock.Reset(); Partie.Prises.Reset(); Partie.Armements.Reset(); Partie.FinChoix(); Partie.Sel = -1; Partie.bFini = true; VuPrises = 0; VuArmements = 0; Message.Reset();
	for (int32 i = 0; i < Partie.T.Num(); i++) if (Partie.T[i].bMort) Partie.Own[i] = -2;
	Plat->Construire(Partie); Plat->Mettre(Partie); VuVersion = Partie.Version;
	if (ALzTitan* Ti = Titan()) { Ti->Bornes(Plat->Rayon()); Ti->Viser(FVector2D::ZeroVector, Ti->DistMax() * .92f, false); }
}

void ALzModeLutrin::Commencer()
{
	FRandomStream H(FMath::Rand());
	if (AutoManches >= 0) H.Initialize(1213); // captures reproductibles
	if (!Partie.Commencer(ChoixFaction, ChoixRivaux, ChoixDuree, H))
	{
		Message = TEXT("Ce monde ne permet pas ce départ. Choisissez une faction présente et 1 à 4 rivaux.");
		AgeMessage = 0.f;
		LzSon::Jouer(this, LzSon::Refus, .6f);
		UE_LOG(LogTemp, Error, TEXT("Lutrin : %s"), *Message);
		return;
	}
	Message.Reset();
	Plat->Construire(Partie); bMenu = false; VuVersion = -1;
	if (AutoManches > 0)
		for (int32 k = 0; k < AutoManches * Partie.Joueurs.Num() && !Partie.bFini; k++) Partie.JouerIA(true);
	VuPrises = Partie.Prises.Num(); VuArmements = Partie.Armements.Num();
	VueDepart();
}

// la vue part de votre fleur
void ALzModeLutrin::VueDepart()
{
	FVector2D C = FVector2D::ZeroVector; int32 Nb = 0;
	for (int32 i = 0; i < Partie.T.Num(); i++) if (Partie.Own[i] == 0) { C += FVector2D(-Partie.T[i].C.Y, Partie.T[i].C.X); Nb++; }
	if (ALzTitan* Ti = Titan()) { Ti->Bornes(Plat->Rayon()); Ti->Viser(Nb ? C / Nb : FVector2D::ZeroVector, FMath::Clamp(Plat->Rayon() * .55f, 3000.f, 6500.f)); }
}

void ALzModeLutrin::Bouton(const FString& Id)
{
	if (Id.StartsWith(TEXT("fac:"))) { ChoixFaction = Id.Mid(4); Message.Reset(); LzSon::Jouer(this, LzSon::Prise, .35f, 1.05f); }
	else if (Id.StartsWith(TEXT("riv:"))) ChoixRivaux = FCString::Atoi(*Id.Mid(4));
	else if (Id.StartsWith(TEXT("duree:"))) ChoixDuree = FCString::Atoi(*Id.Mid(6));
	else if (Id == TEXT("monde+")) ChargerMonde(ChoixMonde + 1);
	else if (Id == TEXT("monde-")) ChargerMonde(ChoixMonde - 1);
	else if (Id == TEXT("go")) Commencer();
	else if (Id == TEXT("menu")) { bMenu = true; ChargerMonde(ChoixMonde); }
	else if (Id == TEXT("quitter")) UKismetSystemLibrary::QuitGame(this, UGameplayStatics::GetPlayerController(this, 0), EQuitPreference::Quit, false);
	else if (Id == TEXT("fin")) { if (!Partie.bFini && !Partie.Joueurs[Partie.Tour].bIA) LzSon::Jouer(this, LzSon::Bois); Partie.FinTour(); }
	else if (Id == TEXT("niv+")) Partie.ChangerNiveau(Partie.Sel, +1);
	else if (Id == TEXT("niv-")) Partie.ChangerNiveau(Partie.Sel, -1);
	else if (Id == TEXT("annuler")) { Partie.FinChoix(); Partie.Version++; }
	else if (Id.StartsWith(TEXT("act:")))
	{
		const FString A = Id.Mid(4);
		if (A == TEXT("voir") && Partie.T.IsValidIndex(Partie.Sel)) { if (ALzTitan* Ti = Titan()) { const FVector2D c = Partie.T[Partie.Sel].C; Ti->Viser(FVector2D(-c.Y, c.X), 1300.f); } }
		else Partie.FaireAction(A);
	}
}

void ALzModeLutrin::Tick(float Dt)
{
	Super::Tick(Dt); Temps += Dt; AgeMessage += Dt;
	if (!Plat || Partie.T.Num() == 0) return;
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	ALzTitan* Ti = Titan(); ALzHud* Hud = PC ? Cast<ALzHud>(PC->GetHUD()) : nullptr;
	if (PC && !PC->bShowMouseCursor) { PC->bShowMouseCursor = true; FInputModeGameAndUI Im; Im.SetHideCursorDuringCapture(false); Im.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock); PC->SetInputMode(Im); }
	if (Ti && !bTitanPret) { bTitanPret = true; Ti->Bornes(Plat->Rayon()); if (bMenu) Ti->Viser(FVector2D::ZeroVector, Ti->DistMax() * .92f, false); else VueDepart(); }
	// la souris : d'abord l'interface, sinon la tuile sous le curseur
	if (PC && Hud)
	{
		float Mx = 0, My = 0; PC->GetMousePosition(Mx, My); const FVector2D S(Mx, My);
		int32 Sous = -1;
		if (!Hud->SurInterface(S)) { FVector O, D; if (PC->DeprojectScreenPositionToWorld(Mx, My, O, D)) Sous = Plat->TuileSous(Partie, O, D); }
		if (Sous != Survol) { Survol = Sous; Plat->Survoler(Partie, Survol); }
		if (PC->WasInputKeyJustPressed(EKeys::LeftMouseButton))
		{
			const FString B = Hud->Clic(S);
			if (!B.IsEmpty()) { if (B != TEXT("fin")) LzSon::Jouer(this, LzSon::Tic, .8f, .9f); Bouton(B); }
			else if (!bMenu && Survol >= 0)
			{
				const FString Avant = Partie.Mode; Partie.Toucher(Survol);
				if (!Partie.Refus.IsEmpty()) { Message = Partie.Refus; AgeMessage = 0.f; LzSon::Jouer(this, LzSon::Refus, .6f); }
				else if (!Avant.IsEmpty() && Partie.Mode.IsEmpty()) { Message = TEXT("Lien posé."); AgeMessage = 0.f; LzSon::Jouer(this, LzSon::Tic, 1.f, 1.35f); }
				else LzSon::Jouer(this, LzSon::Tic, .9f, 1.f + .04f * (Survol % 5));
			}
		}
		if (!bMenu)
		{
			if (PC->WasInputKeyJustPressed(EKeys::SpaceBar) || PC->WasInputKeyJustPressed(EKeys::Enter)) Bouton(TEXT("fin"));
			if (PC->WasInputKeyJustPressed(EKeys::Escape)) { if (!Partie.Mode.IsEmpty()) Bouton(TEXT("annuler")); else { Partie.Sel = -1; Partie.Version++; } }
			const FKey Ch[4] = { EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four };
			for (int32 k = 0; k < 4; k++) if (PC->WasInputKeyJustPressed(Ch[k]) && Hud->ActionsVisibles.IsValidIndex(k)) Bouton(TEXT("act:") + Hud->ActionsVisibles[k]);
			if (Ti && PC->WasInputKeyJustPressed(EKeys::Tab)) Ti->AllerCarte((Ti->Carte() + 2) % 3);
			if (PC->WasInputKeyJustPressed(EKeys::PageUp)) Partie.ChangerNiveau(Partie.Sel, +1);
			if (PC->WasInputKeyJustPressed(EKeys::PageDown)) Partie.ChangerNiveau(Partie.Sel, -1);
		}
		else if (PC->WasInputKeyJustPressed(EKeys::Enter)) Bouton(TEXT("go"));
		if (PC->WasInputKeyJustPressed(EKeys::F10)) Bouton(TEXT("quitter"));
	}
	// les factions de l'ordinateur jouent l'une après l'autre, avec un court temps pour voir
	if (!bMenu && !Partie.bFini && Partie.Joueurs.IsValidIndex(Partie.Tour) && Partie.Joueurs[Partie.Tour].bIA)
	{
		Attente += Dt; if (Attente > .55f) { Attente = 0.f; Partie.JouerIA(); }
	}
	else Attente = 0.f;
	// chaque prise sonne un carillon de cristal, plus haut ou plus bas selon la faction ; plus doux quand c'est un rival
	for (; VuPrises < Partie.Prises.Num(); VuPrises++)
	{
		const int32 n = Partie.Prises[VuPrises].Value; int32 r = 0; for (int32 k = 0; k < 6; k++) if (Partie.Joueurs[n].K == Lz::ROUE[k]) r = k;
		if (CaptureFichier.IsEmpty()) LzSon::Jouer(this, LzSon::Prise, n == Partie.Humain() ? .9f : .35f, FMath::Pow(2.f, r / 12.f * 2.f));
	}
	for (; VuArmements < Partie.Armements.Num(); VuArmements++)
		if (CaptureFichier.IsEmpty()) LzSon::Jouer(this, LzSon::Enclume, Partie.Armements[VuArmements].Value == Partie.Humain() ? .7f : .25f);
	if (Partie.Version != VuVersion) { VuVersion = Partie.Version; Plat->Mettre(Partie); VuSel = Partie.Sel; VuMode = Partie.Mode; }
	if (Ti) { const int32 C = Ti->Carte(); Plat->MontrerDetails(C >= 1, C >= 1); }
	Capturer(Dt);
}

/* Captures automatiques pour les juges et pour l'utilisateur : quelques manches jouées par l'ordinateur, une vue, une image. */
void ALzModeLutrin::Capturer(float Dt)
{
	if (CaptureFichier.IsEmpty()) return;
	TempsCapture += Dt; ALzTitan* Ti = Titan(); if (!Ti) return;
	if (!bVuePosee && TempsCapture > 1.f)
	{
		bVuePosee = true;
		const int32 C = CaptureVue == TEXT("monde") ? 0 : CaptureVue == TEXT("proche") ? 2 : 1;
		if (bCaptureChoix)
		{
			// une Antre à nous, avec ses cibles en cadres de couleur
			for (int32 i = 0; i < Partie.T.Num(); i++) if (Partie.Own[i] == 0 && Partie.T[i].Type == TEXT("ANT")) { Partie.Sel = i; Partie.FaireAction(TEXT("envoi")); break; }
		}
		if (Partie.T.IsValidIndex(Partie.Sel) && C > 0) { const FVector2D c = Partie.T[Partie.Sel].C; Ti->Viser(FVector2D(-c.Y, c.X)); }
		Ti->AllerCarte(C); Partie.Version++;
	}
	if (!bCapturePrise && TempsCapture > 9.f) { bCapturePrise = true; FScreenshotRequest::RequestScreenshot(CaptureFichier, true, false); }
	if (TempsCapture > 11.f) UKismetSystemLibrary::QuitGame(this, UGameplayStatics::GetPlayerController(this, 0), EQuitPreference::Quit, false);
}
