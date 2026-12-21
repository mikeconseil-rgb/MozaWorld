#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Animation/AnimInstance.h"
#include "MzMarcheur.generated.h"

/** Le pion fournit les temps de lecture. Le proxy évalue et mélange les os en local. */
UCLASS(Transient)
class UMzPoseMarcheur : public UAnimInstance
{
	GENERATED_BODY()
public:
	void Appliquer(const struct FMzLecture& Lecture);
protected:
	virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override;
	virtual void DestroyAnimInstanceProxy(FAnimInstanceProxy* InProxy) override;
};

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
	virtual void CalcCamera(float DeltaTime, FMinimalViewInfo& OutResult) override;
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
	void Figer(float TangageDeg) { bFixe = true; bVol = false; Charge = TirEnAttente = 0.f; EteindreRayon(); Tangage = TangageDeg; SetActorRotation(FRotator(Tangage, Lacet, 0)); } // vue fixe d'essai (captures)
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
	class UInstancedStaticMeshComponent* InstancierEffet(class UStaticMesh* M, const TCHAR* Mat, int32 Nb, int32 NbData);
	void NeigeAuxPieds(float Dt);
	UPROPERTY() class UInstancedStaticMeshComponent* Poudre = nullptr;
	FVector OriginePoudre = FVector::ZeroVector;
	float TaillePoudre = 1.f, AgePoudre = 1.f;
	// La libération du bouton est gardée jusqu'à la première pose prête.
	float TirEnAttente = 0.f;
	float DateOrdre = 0.f;
	bool bImpulsionEnvoyee = false;
	void InstallerMuretEssai();
	FVector ImpactRayon = FVector::ZeroVector, DepartRayon = FVector::ZeroVector;
	bool bSuivreCanon = false;
	void ApresPoseArnaud();
	bool CanonAnime() const;
	FVector BoucheCanon() const;
	FVector PointVise() const;
	void OrienterRayon(const FVector& Debut, const FVector& Fin);
	void EteindreRayon();
	// heros faits dans Blender (defaut depuis le 17 dec.) ; touche M ou -MzHerosFormes : anciens heros en formes simples, en secours
	UPROPERTY() class USceneComponent* PivotM = nullptr;
	UPROPERTY() TArray<class USkeletalMeshComponent*> Maillages;   // 0 = heros d'origine, 1 = Arnaud
	UPROPERTY() class UMaterialInstanceDynamic* ChambreLaser = nullptr;
	UPROPERTY() class UAnimSequence* ViseeMobile = nullptr;
	UPROPERTY() TArray<class UAnimSequence*> PasVisee;
	UPROPERTY() class UAnimSequence* ViseeElan = nullptr;
	UPROPERTY() class UAnimSequence* ViseeReception = nullptr;
	float BalancierG = 0.f;
	bool bAppuisVisee = false;
	UPROPERTY() TArray<class UAnimSequence*> AnimsM;               // 8 par heros : repos, marche, course, saut_elan, saut_air, saut_reception, visee, joie
	bool bMaillage = false, bMk = false, bSolAvant = true; int32 AnimCour = -1, HerosCour = -1; float TempsAirM = 0, TempsSolM = 9;
	float PhaseM = 0.f, PhaseVisee = 0.f, PoidsVisee = 0.f, ImpulsionM = 0.f;
	float VitesseChuteM = 0.f, DureeReception = 0.f, AngleCulbute = 0.f;
	TOptional<double> AltitudeAppuiM;
	float RetardElanM = 0.f;
	FName RessacM, RegardM[2];
	float FlotM = 0.f, InertieM = 0.f;
	FName YeuxM[2], TissuM[2], ExpressionM[2], DoigtsM[2], IndexM[2];
	float SouffleM = 0.f, TensionM = 0.f, PriseM = 0.f, DetenteM = 0.f;
	float Portrait = -999.f;
	int32 VueAtelier = INDEX_NONE;
	bool bPlanche = false;
	bool bEssaiSaute = false;
	struct FTissuPeuple
	{
		TWeakObjectPtr<class UMaterialInstanceDynamic> Matiere;
		FLinearColor Origine;
		bool bBord;
	};
	TArray<FTissuPeuple> TissusPeuple;
	UPROPERTY() class UProceduralMeshComponent* Capelines[2] = {};
	FString PeuplePorte;
	void HabillerPeuple(const FString& Peuple);
	void ConstruireMaillages(); void MajMaillage(float Dt, float VitesseSol, const FVector& DeltaSol);
	UPROPERTY() class USceneComponent* BassinA = nullptr;            // le corps d'Arnaud, a cote de celui du heros (un seul visible)
	UPROPERTY() TArray<class USceneComponent*> MembresA;             // jambe G, jambe D, bras G, bras D (le fusil est au bras droit)
	UPROPERTY() TArray<class USceneComponent*> Plis;                 // genou G, genou D, coude G, coude D du heros
	UPROPERTY() TArray<class USceneComponent*> PlisA;                // idem pour Arnaud
	UPROPERTY() class UStaticMeshComponent* LaserCoeur = nullptr;    // coeur blanc du rayon, dans le halo colore
	UPROPERTY() TArray<class UStaticMeshComponent*> EtoileCanon;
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
	    void SuivreMia(float Delta,class AMzModeDeJeu& Monde);
    UPROPERTY(Transient) TArray<class UProceduralMeshComponent*> Mia;
    FVector MiaPos=FVector::ZeroVector,MiaBut=FVector::ZeroVector;
    double MiaCap=0.,MiaPhase=0.,MiaCoincee=0.,MiaDelai=0.;
    int32 MiaEtat=0,MiaTour=0;
    FString MiaLieu;
    TSet<FString> MiaVus;

    void Noter(const FString& Ligne);
	void Marcher(float Dt, float Av, float Co, float Vitesse, class AMzModeDeJeu* Mode);
};
