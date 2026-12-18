#pragma once
#include "CoreMinimal.h"

class AMzZone;
class UProceduralMeshComponent;

namespace MzSilhouettes
{
	FVector2D Site(const AMzZone& Zone);
	void Dessiner(AMzZone& Zone, UProceduralMeshComponent* Sol, bool bPremier);
}
