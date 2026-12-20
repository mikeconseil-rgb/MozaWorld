#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MzParcoursLave.generated.h"

class UStaticMeshComponent; class UProceduralMeshComponent; class UInstancedStaticMeshComponent; class AMzZone; class AMzMarcheur; class AMzModeDeJeu;

/** Le parcours de lave (16 dec. 2026), au bord du Canyon de Zima (RES345) : un lac de lave dans une cuve de basalte, a traverser
 *  d'un bout a l'autre. Pierres de gue, trois marches (saut, double saut, triple saut), dalles qui glissent, pierres qui
 *  s'enfoncent, tourbillon de lave avec ses pierres en ronde et son geyser, boules de feu. Toucher la lave ou le feu ramene au
 *  depart. A l'arrivee : le heros saute de joie et le prenom s'ecrit en grand dans le ciel.
 *  Reperes : u le long du lac (0 au depart), v en travers, hauteurs au-dessus de la lave ; tout en metres.
 *  Touches : L = aller au depart du parcours. Ligne de commande : -MzLave (y demarrer), -MzLaveRobot (un robot le traverse,
 *  journal dans Saved/MzLave.txt), -MzLaveVue=<u> (avec -MzLave : se placer a cet endroit du lac), -MzLaveFete (lancer l'arrivee). */
UCLASS()
class AMzParcoursLave : public AActor
{
	GENERATED_BODY()
public:
	AMzParcoursLave();
	virtual void Tick(float Dt) override;
	/** Cree le parcours dans la zone RES345 du mode de jeu (rien si la zone manque). */
	static AMzParcoursLave* Installer(AMzModeDeJeu* Mode);
	bool Proche() const { return bProche; }
	float Record() const { return MeilleurTemps; }
	float TempsCourse() const { return Chrono; }
	int32 NbChutes() const { return Chutes; }
	FString Consigne() const;
private:
	bool bProche = false;
	bool bSurGue = false;
	float MeilleurTemps = 0.f;
	void AllumerSceau();
	FString Message;
	struct FPlat { UStaticMeshComponent* C = nullptr; USceneComponent* Habit = nullptr; float U = 0, V = 0, Top = 0, Haut = 1, Rayon = 2; int32 Genre = 0; float Phase = 0, E = 0, Choc = 0; };
	// Genre : 0 fixe, 1 dalle qui glisse, 2 pierre qui s'enfonce, 3 pierre de la ronde
	void Construire(AMzZone* Zo);
	FPlat& Pave(float U, float V, float DemiU, float DemiV, float Top, float Bas, const FLinearColor& Co, float Emissif = 0.f, bool bCollision = true);
	FPlat& Pierre(float U, float V, float Rayon, float Top, float Bas, const FLinearColor& Co, float Emissif = 0.f);
	UStaticMeshComponent* Forme(class UStaticMesh* M, const FVector& PosM, const FVector& TailleM, const FLinearColor& Co, float Emissif, bool bCollision);
	void Placer(FPlat& P, float U, float V, float Top, AMzMarcheur* M);
	void ConstruireLave();
	// habillage (MzParcoursLaveDecor.cpp) : orgues de basalte, rochers, lumieres, braises, fumees, portique, braseros, ambiance
	void ConstruireDecor();
	void AnimerDecor(float Dt, AMzMarcheur* M);
	void Habiller(FPlat& P, bool bRond, float DemiU, float DemiV, float Taille, class UMaterialInterface* Mat, int32 Graine);
	void MajHabit(const FPlat& P) const;
	class UMaterialInstanceDynamic* Roche(const FLinearColor& Coul, float Chaleur, float Rugosite = 0.85f, float Metal = 0.f, const TCHAR* Texture = nullptr, float Desature = 0.75f, float Echelle = 0.45f);
	void Gerbe(const FVector& PosLocalM, int32 Nombre, const FLinearColor& Couleur, float Vitesse, float Montee, float Vie);
	void MajLaveZ();
	void Chute(AMzMarcheur* M, const TCHAR* Quoi);
	void AuDepart(AMzMarcheur* M);
	void Arriver(AMzMarcheur* M);
	void Fete(float Dt, AMzMarcheur* M);
	void Robot(float Dt, AMzMarcheur* M);
	void Noter(const FString& L);
	float NiveauLave() const;                 // hauteur de la lave (m) pour le niveau actuel de la zone
	FVector Monde(float U, float V, float H) const { return FVector((X0 + U * Sa + V * Ca) * 100.f, (Z0 + U * Ca - V * Sa) * 100.f, (Ly + H) * 100.f); }
	void Local(const FVector& PiedM, float& U, float& V) const { const float dx = PiedM.X - X0, dz = PiedM.Y - Z0; U = dx * Sa + dz * Ca; V = dx * Ca - dz * Sa; }
	float Cap() const { return FMath::RadiansToDegrees(FMath::Atan2(Ca, Sa)); }   // lacet du sens du parcours

	UPROPERTY() AMzZone* Zone = nullptr;
	UPROPERTY() TArray<UStaticMeshComponent*> Pieces;
	UPROPERTY() UProceduralMeshComponent* Lave = nullptr;
	UPROPERTY() UStaticMeshComponent* Geyser = nullptr;
	UPROPERTY() TArray<UStaticMeshComponent*> Boules;
	UPROPERTY() TArray<UStaticMeshComponent*> Flammes;
	UPROPERTY() UInstancedStaticMeshComponent* Lettres = nullptr;
	UPROPERTY() UInstancedStaticMeshComponent* Etincelles = nullptr;
	UPROPERTY() class UStaticMesh* Cube = nullptr;
	UPROPERTY() class UStaticMesh* Cylindre = nullptr;
	UPROPERTY() class UStaticMesh* Boule = nullptr;
	UPROPERTY() class UStaticMesh* Cone = nullptr;
	UPROPERTY() class UMaterialInterface* Teinte = nullptr;
	UPROPERTY() class UMaterialInterface* Secours = nullptr;
	UPROPERTY() class UMaterialInterface* Feu = nullptr;
	UPROPERTY() class UMaterialInterface* MatFeu = nullptr;
	UPROPERTY() class UMaterialInterface* MatBoule = nullptr;
	UPROPERTY() class UMaterialInterface* MatEtincelle = nullptr;
	UPROPERTY() class UMaterialInterface* MatBasalte = nullptr;
	UPROPERTY() TArray<class UMaterialInstanceDynamic*> Roches;
	UPROPERTY() class UMaterialInterface* HabitDessus = nullptr;   // dessus des orgues (plus clair : on voit ou se poser)
	UPROPERTY() class UMaterialInterface* HabitFente = nullptr;
	UPROPERTY() class UMaterialInterface* HabitPied = nullptr;     // eboulis du pied, croute rougeoyante    // lave qui rougeoie dans les joints des orgues
	UPrimitiveComponent* DernierSol = nullptr;
	UPROPERTY() TArray<class UPointLightComponent*> LumLave;
	UPROPERTY() TArray<class UPointLightComponent*> LumBoules;
	UPROPERTY() TArray<class UPointLightComponent*> LumFeux;
	UPROPERTY() class UPointLightComponent* LumGeyser = nullptr;
	UPROPERTY() class UPointLightComponent* Eclair = nullptr;
	UPROPERTY() class UInstancedStaticMeshComponent* Braises = nullptr;
	UPROPERTY() class UInstancedStaticMeshComponent* Fumees = nullptr;
	UPROPERTY() class UInstancedStaticMeshComponent* Traine = nullptr;
	UPROPERTY() class UStaticMeshComponent* GeyserCoeur = nullptr;
	UPROPERTY() TArray<UStaticMeshComponent*> FlammesFeu;
	TArray<FPlat> Plats; int32 iTour = -1, iArrivee = -1, iDepart = -1; TArray<int32> Ronde;
	float X0 = 0, Z0 = 0, Sa = 0, Ca = 1, Ly = 0, T = 0, GeyserH = 0;
	// partie
	bool bParti = false, bPorteTour = false, bPorteRonde = false, bL = false, bDemarre = false;
	float Chrono = 0, TempsFete = 0, TempsMsg = 0; int32 Chutes = 0, LettresPosees = 0;
	TArray<FTransform> CasesLettres;
	struct FEtincelle { FVector P, V; float Vie = 0, Vie0 = 1, Taille = 1; };
	struct FParticule { FVector P, V; float Age = 1, Duree = 1, Taille = 1, Graine = 0; };
	TArray<FParticule> PBraises, PFumees; TArray<FVector> Sillage[2]; float EclairE = 0, GeyserAvant = 0;
	TArray<FEtincelle> Gerbes; float ProchaineGerbe = 0;
	// robot d'essai
	bool bRobot = false; int32 RobotEtape = 0; float RobotTemps = 0, RobotFin = -1; FString Journal; TArray<int32> RobotOrdre; float BouleAvant[2] = { 0, 0 }, BouleLibre[2] = { 0, 0 };
};
