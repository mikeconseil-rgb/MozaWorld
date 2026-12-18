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
	// ---- Arnaud, deuxieme heros (16 dec. 2026) : touche H ; il saute plus haut et tire au fusil laser (clic gauche, E, ou Y de la manette) ----
	bool EstArnaud() const { return bArnaud; }
	void ChoisirHeros(bool bA);
	/** Fusil laser d'Arnaud : rayon, explosion, cratere dans le sol libre. */
	void Tirer(float Puissance);
	float ChargeLaser() const { return Charge; }
	float Refroidissement() const { return RechargeMax > 0 ? FMath::Max(0.f,Recharge/RechargeMax) : 0.f; }
	bool Visee() const { return bPrecision; }
	int32 SautsDisponibles() const { return (bAuSol || GraceBord > 0.f) ? 3 : SautsRestants; }
	// pilotage par le robot d'essai du parcours
	bool bRobot = false, bRobotSaut = false; float RobotLacet = 0, RobotAv = 0;
	float BiaisExpo = 0.f;   // correction d'exposition imposee par le decor (fete du parcours de lave)
private:
	float ReculReel = 0.f;
	FVector Elan = FVector::ZeroVector;
	float GraceBord = 0.f, MemoireSaut = 0.f, Charge = 0.f, RechargeMax = 0.f, ForceImpact = 0.f;
	bool bPrecision = false;
	float Zoom = 0.f;
	UPROPERTY() class UCameraComponent* Camera;
	UPROPERTY() class USceneComponent* Oeil;
	UPROPERTY() class USceneComponent* Corps;
	UPROPERTY() class USceneComponent* Bassin;
	UPROPERTY() TArray<class USceneComponent*> Membres; // jambe G, jambe D, bras G, bras D (pivots)
	UPROPERTY() TArray<class USceneComponent*> Echarpe; // trois pivots en chaine, derriere le cou
	void ConstruireCorps();
	void ConstruireArnaud();
	void MajLaser(float Dt);
	// heros faits dans Blender (defaut depuis le 17 dec.) ; touche M ou -MzHerosFormes : anciens heros en formes simples, en secours
	UPROPERTY() class USceneComponent* PivotM = nullptr;
	UPROPERTY() TArray<class USkeletalMeshComponent*> Maillages;   // 0 = heros d'origine, 1 = Arnaud
	UPROPERTY() class UAnimSequence* ViseeMobile = nullptr;
	UPROPERTY() TArray<class UAnimSequence*> AnimsM;               // 8 par heros : repos, marche, course, saut_elan, saut_air, saut_reception, visee, joie
	bool bMaillage = false, bMk = false, bSolAvant = true; int32 AnimCour = -1, HerosCour = -1; float TempsAirM = 0, TempsSolM = 9;
	void ConstruireMaillages(); void MajMaillage(float Dt, float VitesseSol);
	UPROPERTY() class USceneComponent* BassinA = nullptr;            // le corps d'Arnaud, a cote de celui du heros (un seul visible)
	UPROPERTY() TArray<class USceneComponent*> MembresA;             // jambe G, jambe D, bras G, bras D (le fusil est au bras droit)
	UPROPERTY() TArray<class USceneComponent*> Plis;                 // genou G, genou D, coude G, coude D du heros
	UPROPERTY() TArray<class USceneComponent*> PlisA;                // idem pour Arnaud
	UPROPERTY() class UStaticMeshComponent* LaserCoeur = nullptr;    // coeur blanc du rayon, dans le halo colore
	UPROPERTY() class UStaticMeshComponent* LaserFlash = nullptr;    // eclair a la bouche du fusil
	UPROPERTY() class UPointLightComponent* LaserLigne = nullptr;    // lumiere du rayon sur le sol
	UPROPERTY() TArray<class UStaticMeshComponent*> Fentes;          // fissures rougeoyantes autour du cratere
	UPROPERTY() class UMaterialInstanceDynamic* FenteMat = nullptr;
	float Secousse = 0, FenteT = 99;
	UPROPERTY() class UStaticMeshComponent* LaserRayon = nullptr;
	UPROPERTY() class UStaticMeshComponent* LaserBoule = nullptr;
	UPROPERTY() TArray<class UStaticMeshComponent*> LaserEclats;
	UPROPERTY() class UPointLightComponent* LaserLueur = nullptr;
	TArray<FVector> EclatsV; FVector ExploLieu = FVector::ZeroVector;
	// explosion plus riche : etincelles de couleur et braises (instances), fumee (panneaux tournes vers la camera), onde de feu au sol
	UPROPERTY() class UInstancedStaticMeshComponent* ExploEtin = nullptr;
	UPROPERTY() class UInstancedStaticMeshComponent* ExploFum = nullptr;
	UPROPERTY() class UProceduralMeshComponent* ExploOnde = nullptr;
	UPROPERTY() class UMaterialInstanceDynamic* OndeMat = nullptr;
	TArray<FVector> EtP, EtV; TArray<float> EtVie, EtVie0, EtTaille; TArray<bool> EtBraise;
	TArray<FVector> FuP; TArray<float> FuT0, FuTaille; bool bExploTrou = false;
	bool bArnaud = false, bH = false; float Recharge = 0, Vise = 0, RayonT = 0, ExploT = 9, EssaiT = 0;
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
