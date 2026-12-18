#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MzZone.h"
#include "MzModeDeJeu.generated.h"

/** Monte le monde du pilote au lancement : les douze zones, le ciel, le soleil, la brume. */
UCLASS()
class AMzModeDeJeu : public AGameModeBase
{
	GENERATED_BODY()
public:
	AMzModeDeJeu();
	virtual void BeginPlay() override;
	virtual void Tick(float Dt) override;
	AMzZone* ZoneEn(float Xm, float Zm) const;
	float Hauteur(float Xm, float Zm) const;
	bool SousTerre(float Xm, float Zm, float PiedM) const { const AMzZone* Zo = ZoneEn(Xm, Zm); return Zo && Zo->SousTerre(Xm, Zm, PiedM); }
	bool SolIgnore(float Xm, float Zm, float PiedM) const { const AMzZone* Zo = ZoneEn(Xm, Zm); return Zo && Zo->SolIgnore(Xm, Zm, PiedM); }

	UPROPERTY() TArray<AMzZone*> Zones;
	UPROPERTY() class AMzParcoursLave* Parcours = nullptr;
	/** Zone dont on impose l'ambiance (captures automatiques vues de l'exterieur de la zone). */
	UPROPERTY() AMzZone* ZoneAmbiance = nullptr;
private:
	UPROPERTY() class ADirectionalLight* Soleil;
	UPROPERTY() class AExponentialHeightFog* Brume;
	UPROPERTY() class ASkyLight* Ciel;
	UPROPERTY() class UProceduralMeshComponent* Lointain;
	UPROPERTY() class APostProcessVolume* Image = nullptr;
	UPROPERTY() class UMaterialParameterCollection* MPC = nullptr;
	void ConstruireLointain();
	FMzAmbiance Courante;
	bool bAmbiancePrete = false;
};
