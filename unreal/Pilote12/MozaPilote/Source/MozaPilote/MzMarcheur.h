#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MzMarcheur.generated.h"

/** Marcheur du pilote : vue a la premiere personne, suit le relief des zones et s'appuie sur les maillages de collision
 *  (ruine, cryptes, grottes) : murs, marches, chutes. Peut voler pour voir de haut. */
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
	float VitZ = 0, Sous = 0; bool bAuSol = false, bFixe = false;
	// parcours d'essai a pied (-MzTrajet=cathedrale|grottes)
	TArray<FVector> Trajet; int32 Etape = 0; float TempsEtape = 0, VitesseEssai = 2.f; FString Journal; int32 Echecs = 0; FVector DernierChoc = FVector::ZeroVector, DernierN = FVector::ZeroVector; FString DernierComp; float DistMin = 1e9f, TempsProgres = 0, Detour = 0, CoteDetour = 1.f;
	void Noter(const FString& Ligne);
	void Marcher(float Dt, float Av, float Co, float Vitesse, class AMzModeDeJeu* Mode);
};
