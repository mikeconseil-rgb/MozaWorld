#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MzMarcheur.generated.h"

/** Marcheur du pilote : vue a la premiere personne, suit le relief des zones, peut voler pour voir de haut. */
UCLASS()
class AMzMarcheur : public APawn
{
	GENERATED_BODY()
public:
	AMzMarcheur();
	virtual void BeginPlay() override;
	virtual void Tick(float Dt) override;
private:
	UPROPERTY() class UCameraComponent* Camera;
	float Lacet = 0, Tangage = 0, Altitude = 0;
	float Temps = 0; bool bPret = false, bPris = false; FString Capture;
	bool bVol = false, bF = false, bHaut = false, bBas = false;
};
