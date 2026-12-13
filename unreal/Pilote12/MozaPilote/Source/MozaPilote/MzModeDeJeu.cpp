#include "MzModeDeJeu.h"
#include "MzMarcheur.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

AMzModeDeJeu::AMzModeDeJeu()
{
	PrimaryActorTick.bCanEverTick = true;
	DefaultPawnClass = AMzMarcheur::StaticClass();
}

void AMzModeDeJeu::BeginPlay()
{
	Super::BeginPlay();
	UWorld* W = GetWorld();
	Soleil = W->SpawnActor<ADirectionalLight>(FVector(0, 0, 50000), FRotator(-35, 40, 0));
	Soleil->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	if (UDirectionalLightComponent* L = Cast<UDirectionalLightComponent>(Soleil->GetLightComponent())) { L->SetAtmosphereSunLight(true); L->SetIntensity(6.f); }
	W->SpawnActor<ASkyAtmosphere>();
	ASkyLight* Ciel = W->SpawnActor<ASkyLight>(FVector(0, 0, 60000), FRotator::ZeroRotator);
	Ciel->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	Ciel->GetLightComponent()->SetRealTimeCapture(true);
	Ciel->GetLightComponent()->SetIntensity(0.6f); Ciel->GetLightComponent()->SetLightColor(FLinearColor(1.f, 0.8f, 0.62f)); // ombres moins bleues
	Brume = W->SpawnActor<AExponentialHeightFog>();
	Brume->GetComponent()->SetVolumetricFog(true);

	// Donnees/ est a cote du projet (unreal/Pilote12/Donnees) ou dedans
	FString Dossier = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("../Donnees"));
	if (!FPaths::DirectoryExists(Dossier)) Dossier = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("Donnees"));
	FString Texte; TSharedPtr<FJsonObject> Racine;
	if (!FFileHelper::LoadFileToString(Texte, *(Dossier / TEXT("zones.json"))) || !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texte), Racine) || !Racine.IsValid())
	{ UE_LOG(LogTemp, Error, TEXT("MozaPilote : zones.json introuvable ou illisible dans %s"), *Dossier); return; }
	const float Pas = Racine->GetNumberField(TEXT("pas_m")), HMin = Racine->GetNumberField(TEXT("h_min_m")), HMax = Racine->GetNumberField(TEXT("h_max_m"));
	for (const TSharedPtr<FJsonValue>& V : Racine->GetArrayField(TEXT("zones")))
	{
		AMzZone* Z = W->SpawnActor<AMzZone>();
		if (Z->Charger(Dossier, V->AsObject(), Pas, HMin, HMax)) Zones.Add(Z); else Z->Destroy();
	}
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : %d zones chargees depuis %s"), Zones.Num(), *Dossier);
}

AMzZone* AMzModeDeJeu::ZoneEn(float X, float Z) const
{
	for (AMzZone* Zo : Zones) if (Zo && Zo->Contient(X, Z)) return Zo;
	return nullptr;
}

float AMzModeDeJeu::Hauteur(float X, float Z) const { const AMzZone* Zo = ZoneEn(X, Z); return Zo ? Zo->Hauteur(X, Z) : 0.f; }

void AMzModeDeJeu::Tick(float Dt)
{
	Super::Tick(Dt);
	APawn* P = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!P || !Soleil) return;
	const FVector L = P->GetActorLocation();
	AMzZone* Z = ZoneAmbiance ? ZoneAmbiance : ZoneEn(L.X / 100.f, L.Y / 100.f);
	if (!Z) return;
	const FMzAmbiance Cible = Z->Ambiance();
	Courante = bAmbiancePrete ? FMzAmbiance::Melange(Courante, Cible, FMath::Clamp(Dt * 1.5f, 0.f, 1.f)) : Cible;
	bAmbiancePrete = true;
	// premier reglage : valeurs de la version web converties a l'oeil, a ajuster sur le PC
	float Az = Courante.Azimut, El = Courante.Elevation;
	// Givrecloche : soleil de trois quarts sur la facade (azimut 175) et sur la cloche, bas et rasant quand la zone monte vers +7
	if (Z->Id == TEXT("MAR") && Z->Niveau > -1.5f) { Az = 315.f; El = FMath::Lerp(El, 22.f, FMath::Clamp(Z->Niveau / 7.f, 0.f, 1.f)); } // en dessous, la brume garde son soleil d'origine
	Soleil->SetActorRotation(FRotator(-FMath::Clamp(El, 4.f, 85.f), Az, 0));
	const float Max = FMath::Max3(Courante.Soleil.R, Courante.Soleil.G, Courante.Soleil.B);
	Soleil->GetLightComponent()->SetLightColor(Max > 0 ? Courante.Soleil * (1.f / Max) : FLinearColor::White);
	Soleil->GetLightComponent()->SetIntensity(FMath::Clamp(Courante.SoleilI * FMath::Max(Max, 0.2f) * 5.f, 0.3f, 14.f));
	Brume->GetComponent()->SetFogDensity(FMath::Clamp(Courante.Brume * 1.2f, 0.0005f, 0.05f));
	Brume->GetComponent()->SetFogInscatteringColor(Courante.Horizon * 0.6f);
	if (GEngine && !FParse::Param(FCommandLine::Get(), TEXT("MzSansTexte")))
	{
		GEngine->AddOnScreenDebugMessage(1, 0.f, FColor::White, FString::Printf(TEXT("%s   (%s)   niveau %+d   %s / %s"), *Z->Nom, *Z->Type, Z->NiveauCible, *Z->PoleMoins, *Z->PolePlus));
		GEngine->AddOnScreenDebugMessage(2, 0.f, FColor(220, 210, 180), Z->TextePalier());
		GEngine->AddOnScreenDebugMessage(3, 0.f, FColor(150, 150, 150), TEXT("ZQSD ou WASD : marcher   Maj : courir   F : voler   Page precedente / suivante : niveau de la zone   Echap : quitter"));
	}
}
