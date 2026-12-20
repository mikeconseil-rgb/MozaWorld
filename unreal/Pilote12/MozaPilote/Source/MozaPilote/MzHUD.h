#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MzHUD.generated.h"

UCLASS()
class AMzHUD : public AHUD
{
	GENERATED_BODY()
public:
	virtual void DrawHUD() override;
private:
	bool bAide = false;
	bool bBouton = false;
};
