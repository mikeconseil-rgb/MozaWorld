#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "LzTitan.generated.h"

/* Le regard du titan penché sur son royaume (6 déc. : « un feeling d'être un titan jouant avec un royaume »).
   Souris et clavier (PC, RTX 2070) : ZQSD/WASD ou flèches pour glisser, molette pour approcher, clic droit glissé pour tourner
   autour du plateau, clic du milieu glissé pour le pousser. Trois cartes selon la distance : monde, gestion, rapprochée. */
UCLASS()
class ALzTitan : public APawn
{
	GENERATED_BODY()
public:
	ALzTitan();
	virtual void Tick(float Dt) override;
	void Viser(const FVector2D& Xy, float Distance = -1.f, bool bDoux = true);
	void Bornes(float Rayon) { RayonPlateau = Rayon; }
	int32 Carte() const;                            // 0 : monde ; 1 : gestion ; 2 : rapprochée
	void AllerCarte(int32 C);
	float DistMin() const { return 700.f; }
	float DistMax() const { return RayonPlateau * 2.4f + 2000.f; }
	FVector2D Cible() const { return Xy; }
	bool bAuClavier = true;                         // faux pendant le menu
private:
	UPROPERTY() class UCameraComponent* Camera;
	FVector2D Xy = FVector2D::ZeroVector, XyBut = FVector2D::ZeroVector;
	float Dist = 9000.f, DistBut = 9000.f, Lacet = 0.f, LacetBut = 0.f, RayonPlateau = 5000.f;
	FVector2D SourisAvant = FVector2D::ZeroVector; bool bTourne = false, bPousse = false;
};
