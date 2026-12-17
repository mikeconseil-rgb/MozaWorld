#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MzMarcheur.generated.h"

/** Marcheur du pilote : vue a la troisieme personne comme dans la version web (V : premiere personne), suit le relief des zones et s'appuie sur les maillages de collision
 *  (ruine, cryptes, grottes) : murs, marches, chutes. Peut voler pour voir de haut. */
UCLASS()
class AMzMarcheur : public APawn
{
	GENERATED_BODY()
public:
	AMzMarcheur();
	virtual void BeginPlay() override;
	virtual void Tick(float Dt) override;
	// ---- saut, double saut, triple saut (16 dec. 2026) et aides pour le parcours de lave (MzParcoursLave) ----
	/** Saute s'il est au sol ; en l'air, deuxieme puis troisieme saut (plus haut, avec culbute). */
	void Sauter();
	FVector PiedsM() const;                       // position des pieds, en metres (x, z web, hauteur)
	bool AuSol() const { return bAuSol; }
	float VitesseZ() const { return VitZ; }
	int32 SautsEnReserve() const { return SautsRestants; }
	/** Composant de collision qui porte le marcheur (nul sur le relief ou en l'air). */
	UPROPERTY() class UPrimitiveComponent* SolComp = nullptr;
	void Teleporter(const FVector& PiedM, float LacetDeg);
	void Liberer() { bFixe = false; }
	void Figer(float TangageDeg) { bFixe = true; bVol = false; Tangage = TangageDeg; SetActorRotation(FRotator(Tangage, Lacet, 0)); } // vue fixe d'essai (captures)
	void Pousser(const FVector& DeltaCm);          // entraine par une plateforme mobile
	void Feter(float Duree) { Fete = Duree; }      // sauts de joie
	bool EnVol() const { return bVol || bFixe; }
	// pilotage par le robot d'essai du parcours
	bool bRobot = false, bRobotSaut = false; float RobotLacet = 0, RobotAv = 0;
private:
	UPROPERTY() class UCameraComponent* Camera;
	UPROPERTY() class USceneComponent* Oeil;
	UPROPERTY() class USceneComponent* Corps;
	UPROPERTY() class USceneComponent* Bassin;
	UPROPERTY() TArray<class USceneComponent*> Membres; // jambe G, jambe D, bras G, bras D (pivots)
	UPROPERTY() TArray<class USceneComponent*> Echarpe; // trois pivots en chaine, derriere le cou
	void ConstruireCorps();
	void MajVue(float Dt, float VitesseSol);
	bool bTroisieme = true, bV = false, bEspace = false; float DistCam = 520.f, DistVue = 520.f, Foulee = 0, Culbute = 0, CulbuteTours = 1, LacetCorps = 0, Fete = 0;
	int32 SautsRestants = 0; FVector DernierPied = FVector::ZeroVector;
	float Lacet = 0, Tangage = 0, Altitude = 0;
	float Temps = 0; bool bPret = false, bPris = false; FString Capture;
	bool bVol = false, bF = false, bHaut = false, bBas = false;
	float VitZ = 0, Sous = 0; bool bAuSol = false, bFixe = false;
	// parcours d'essai a pied (-MzTrajet=cathedrale|grottes)
	TArray<FVector> Trajet; int32 Etape = 0; float TempsEtape = 0, VitesseEssai = 2.f; FString Journal; int32 Echecs = 0; FVector DernierChoc = FVector::ZeroVector, DernierN = FVector::ZeroVector; FString DernierComp; float DistMin = 1e9f, TempsProgres = 0, Detour = 0, CoteDetour = 1.f;
	void Noter(const FString& Ligne);
	void Marcher(float Dt, float Av, float Co, float Vitesse, class AMzModeDeJeu* Mode);
};
