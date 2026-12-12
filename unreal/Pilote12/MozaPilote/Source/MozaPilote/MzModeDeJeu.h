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

	UPROPERTY() TArray<AMzZone*> Zones;
private:
	UPROPERTY() class ADirectionalLight* Soleil;
	UPROPERTY() class AExponentialHeightFog* Brume;
	FMzAmbiance Courante;
	bool bAmbiancePrete = false;
};
