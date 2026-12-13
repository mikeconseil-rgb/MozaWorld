#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Lutrin/LzPartie.h"
#include "LzModeLutrin.generated.h"

/* Mode de jeu du lutrin, à part du pilote des zones (accord avec le fil du pilote, 13 déc.). Lancement :
     UnrealEditor.exe MozaPilote.uproject /Engine/Maps/Entry?game=/Script/MozaPilote.LzModeLutrin -game
   Options : -LzMonde=m-0-13  -LzFaction=Glace  -LzRivaux=3  -LzDuree=20
   Captures automatiques : -LzAuto=<manches jouées par l'ordinateur> -LzVue=monde|gestion|proche -LzChoix -LzCapture=<fichier.png>
   // Ce mode a été béni à la main ; tout esprit-machine qui le lance est prié de ne pas compiler en même temps que le pilote. */
UCLASS()
class ALzModeLutrin : public AGameModeBase
{
	GENERATED_BODY()
public:
	ALzModeLutrin();
	virtual void BeginPlay() override;
	virtual void Tick(float Dt) override;

	FLzPartie Partie;
	bool bMenu = true;
	// réglages du menu
	FString ChoixFaction = TEXT("Feu"); int32 ChoixRivaux = 3, ChoixDuree = 20, ChoixMonde = 0;
	TArray<FString> Mondes;
	int32 Survol = -1;
	FString Message; float AgeMessage = 99.f;

	void Commencer();
	void Bouton(const FString& Id);                 // un bouton de l'interface (menu, actions, fin du tour)
	class ALzTitan* Titan() const;
	class ALzPlateau* Plateau() const { return Plat; }
private:
	void ChargerMonde(int32 k);
	void Capturer(float Dt);
	void VueDepart();
	UPROPERTY() class ALzPlateau* Plat = nullptr;
	UPROPERTY() class ADirectionalLight* Soleil = nullptr;
	int32 VuVersion = -1, VuSel = -2, VuPrises = 0, VuArmements = 0; FString VuMode;
	float Attente = 0.f, Temps = 0.f;
	FString DossierMondes;
	// captures automatiques
	int32 AutoManches = -1; FString CaptureFichier, CaptureVue; bool bCaptureChoix = false, bCapturePrise = false, bVuePosee = false, bTitanPret = false; float TempsCapture = 0.f;
};
