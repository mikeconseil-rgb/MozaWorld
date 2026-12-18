#pragma once
#include "CoreMinimal.h"

class AMzZone;
class UProceduralMeshComponent;

namespace MzSilhouettes
{
	FVector2D Site(const AMzZone& Zone);
	FVector2D Clairiere(const AMzZone& Zone);
	FVector2D Implantation(const FString& Cle,int Rang,const FString& Lieu);
	void AnimerFaune(AMzZone& Zone,double Temps);
	void Dessiner(AMzZone& Zone, UProceduralMeshComponent* Sol, bool bPremier);
}
