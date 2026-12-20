#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MzCathedrale.h"
#include "MzZone.generated.h"

class UProceduralMeshComponent;

/** Ambiance d'une zone a un niveau donne (valeurs de la version web). */
struct FMzAmbiance
{
	FLinearColor Soleil = FLinearColor::White, Horizon = FLinearColor::White, Zenith = FLinearColor::Blue;
	float SoleilI = 1, Brume = 0.004f, Azimut = 40, Elevation = 30;
	static FMzAmbiance Melange(const FMzAmbiance& A, const FMzAmbiance& B, float K);
};

/** Une zone de la mosaique : sol construit a partir des reliefs exportes, qui se deforme avec le niveau (-7 a +7). */
UCLASS()
class AMzZone : public AActor
{
	GENERATED_BODY()
public:
	AMzZone();
	virtual void Tick(float Dt) override;

	/** Charge les fichiers de Donnees/<Id>/ et construit le maillage. Dossier = .../Donnees. */
	bool Charger(const FString& Dossier, const TSharedPtr<class FJsonObject>& Fiche, float PasM, float HMinM, float HMaxM);
	void ChangerNiveau(int32 Delta);
	bool Contient(float Xm, float Zm) const;
	/** Hauteur du sol en metres au point (x, z) du repere web, au niveau affiche. */
	float Hauteur(float Xm, float Zm) const;
	double HauteurSurface(double X, double Y) const;
	/** Hauteur du sol a l'un des cinq paliers exportes (0 = -7, 1 = -4, 2 = 0, 3 = +4, 4 = +7). */
	float HauteurPalier(int32 k, float Xm, float Zm) const { return N ? HBil(FMath::Clamp(k, 0, 4), FVector2D(Xm, Zm)) : 0.f; }
	FMzAmbiance Ambiance() const;
	FString TextePalier() const;
	FVector2D Centre() const { return FVector2D(X0 + (N - 1) * Pas * 0.5f, Z0 + (N - 1) * Pas * 0.5f); }
	FVector2D PlusProche(const FVector2D& P, float& Dist) const; // point du bord le plus proche (m)
	void FixerNiveau(int32 L) { NiveauCible = FMath::Clamp(L, -7, 7); Niveau = NiveauCible; }
	/** Fusil laser d'Arnaud (16 dec. 2026) : creuse un cratere dans le sol (rayon et profondeur en metres). Faux s'il n'y a rien a creuser ici
	 *  (hors zone, bord de zone, sous la ruine, fond deja atteint). Seize crateres au plus par zone : le plus ancien se referme. */
	bool Creuser(float Xm, float Zm, float RayonM, float ProfM);
	/** Profondeur creusee par le laser au point (x, z), en metres (6 m au plus). */
	float CreuxLaser(float Xm, float Zm) const;

	FVector2D PlacePeuple = FVector2D::ZeroVector;
 // Distance au milieu de la rue. Les échoppes évitent les maisons
 // de Balo et la palissade du Puits.
 // Horloge de comparaison des captures. Le jeu suit le temps réel.
 double TempsPose=-1.;
 double EcartEtal(bool Negatif) const
 {
  if(Id==TEXT("RES227"))return 2.6;
  if(Id==TEXT("DON")&&Negatif)return 2.96;
  if(Id==TEXT("RES122")||Id==TEXT("RES079"))return 4.1;
  return 3.82;
 }
	UPROPERTY(Transient) TArray<UProceduralMeshComponent*> Edifices;
 UPROPERTY(Transient) UProceduralMeshComponent* LisiereVillage=nullptr;
 int32 DerniereLisiere=0;
 // Le tracé du chemin et les bordures plantées partagent la même courbe.
 double RouteVillage(double Distance) const
 {
  const double T=FMath::Clamp((Distance-26.)/42.,0.,1.);
  const double Virage=6.+double(GetTypeHash(Id)%13);
  return (Niveau<0.f?-1.:1.)*T*T*(Virage+6.*FMath::Sin(T*5.));
 }
	FString Id, Nom, Type, PoleMoins, PolePlus;
	FString FactionMoins, FactionPlus, Recit;
	int32 PalierVisible() const { return FMath::RoundToInt(Niveau); }
	FString FactionActive() const;
	int32 NiveauCible = 0;
	float Niveau = 0;

private:
	void Echantillons(float Lv, int32& A, int32& B, float& K) const;
	void Reconstruire(bool bPremier);

	UPROPERTY() UProceduralMeshComponent* Sol;
	int32 N = 0;
	float X0 = 0, Z0 = 0, Pas = 2.5f;
	TArray<FVector2D> Poly;
	TArray<FVector4> Crateres;   // x, z, rayon, profondeur (m)
	TArray<FString> Paliers;
	TArray<float> H[5];
	TArray<FColor> C[5];
	FMzAmbiance Amb[5];
	TArray<int32> Grille;   // indice de sommet par pixel, -1 hors zone
	TArray<int32> Pixels;   // pixel par sommet
	float NiveauConstruit = 1000;
	// maillage fin : Sub points par pixel de relief, bord projete sur le polygone
	int32 Sub = 1, NF = 0;
	float PasF = 2.5f;
	TArray<FVector2D> PosXY;   // position (m) par sommet
	TArray<uint8> Anneau;      // 1 = sommet de bord, pose sur le polygone a hauteur 0
	TArray<float> BordFin, MicroA, MicroB, HB, HF;
	float LargeurBord() const;
	// habillage de la Foire de Givrecloche : cathedrale fixe au fond du cirque, etals poses sur la glace
	void Habiller();
	UPROPERTY() TArray<USceneComponent*> Etals;
	TArray<FVector2D> EtalsXY;
	UPROPERTY() class UMaterialInstanceDynamic* VitrailDyn = nullptr; // vitraux : le taux de casse suit le niveau
	TArray<float> EtalsDz;       // decalage vertical par rapport au sol
	TArray<uint8> EtalsToujours;  // 1 = visible a tous les niveaux (la cloche)
public:
	FVector2D Coeur = FVector2D::ZeroVector;  // point d'interet principal de la zone (m) : le centre, sauf decalage (cathedrale de Givrecloche)
	FVector2D AbriMAR = FVector2D::ZeroVector, ColMAR = FVector2D::ZeroVector; float AbriAxe = -30.f, AbriLat = 0.f; // ajouts du livre au sommet
	FVector2D Sommet = FVector2D::ZeroVector; // point le plus haut de la zone (m)
	/** Vrai si le sol du relief ne porte pas le marcheur ici : sous la ruine (cryptes) ou au-dessus d'une grotte ou il se trouve. */
	bool SolIgnore(float Xm, float Zm, float PiedM) const;
	/** Vrai sous terre (cryptes, grottes) : le marcheur y coupe la lumiere du ciel qui fuit a travers les maillages proceduraux. */
	bool SousTerre(float Xm, float Zm, float PiedM) const;
	/** Lieux nommes pour les captures (position de l'oeil en metres, cap et tangage en degres). */
	bool Lieu(const FString& Nom, FVector& PosM, float& Cap, float& Tangage) const;
	/** Parcours d'essai a pied (points en metres, z = hauteur attendue du sol). */
	TArray<FVector> Trajet(const FString& Nom) const;
	FVector2D MondeVersLocal(const FVector2D& P) const; // repere de la ruine (metres locaux)
private:
	// Givrecloche : repere de la cathedrale (local en metres, echelle 1,5), creux sous la ruine, grottes
	FVector LocalVersMonde(const FVector& L) const;
	bool DansCreux(float Xm, float Zm) const;
	bool DansGrotte(float Xm, float Zm, float PiedM) const;
	bool EstTrou(const FVector2D& P) const;
	float HBil(int32 k, const FVector2D& P) const;
	void PreparerGrottes(const TArray<float>& Bord);
	void AjouterLumiere(const FVector& PosM, const FLinearColor& Co, float Cd, float RayonM, uint8 Genre); // 0 commune, 1 grotte, 2 feu (fort a -7), 3 givre (fort a +7)
	// Saint-David-de-Falardeau : enceinte, tours, porte, village, foret, cairns (MzCitadelle.cpp, d'apres Donnees/CIT/plan.json)
	void HabillerCIT();
	bool LieuCIT(const FString& NomL, FVector& PosM, float& Cap, float& Tangage) const;
	TArray<FVector> TrajetCIT(const FString& NomL) const;
	FString DossierZone;
	struct FTourCIT { FVector2D P; float Az = 0; bool bEscalier = false; };
	TArray<FTourCIT> ToursCIT; TArray<FVector2D> SommetsCIT; TArray<TArray<FVector2D>> CheminsCIT;
	FVector2D VillageCIT = FVector2D::ZeroVector; float PorteCIT = 0, RayonCIT = 84.f, SolCIT = 0;
	TArray<int32> MonteesCIT;
	// ajouts du livre (Saint-David) : pont du troll, chemin creux des bucherons et son feu follet, marais, cote aux loups
	FVector PontCIT[2] = { FVector::ZeroVector, FVector::ZeroVector }; FVector2D TrollCIT = FVector2D::ZeroVector;
	TArray<FVector2D> CreuxCIT; FVector2D MaraisCIT = FVector2D::ZeroVector; float MaraisR = 0; FVector2D LoupsCIT = FVector2D::ZeroVector;
	UPROPERTY() class UPointLightComponent* FeuFollet = nullptr;
	float TempsFeu = 0;
	void AnimerFeuFollet(float Dt);
	UPROPERTY() UProceduralMeshComponent* ParementsCIT = nullptr;
	bool bTracesMia = true;
	int32 VeilleCIT = -8;
	UPROPERTY() class UMaterialInstanceDynamic* BoisDyn = nullptr;
	UPROPERTY() class UMaterialInstanceDynamic* AuroreDyn = nullptr;
	UPROPERTY() class UProceduralMeshComponent* AuroreComp = nullptr; // cendre a -7, givre a +7
	float SolCath = -19.f;
	struct FBouche { FVector2D P, O; float Sol = 0, Demi = 4, Haut = 5; };
	TArray<FBouche> Bouches;
public:
	TArray<struct FMzNoeudGrotte> Grotte;
private:
	int32 iGlace = -1, iCloche = -1;
	TArray<uint8> Creux; // par sommet du maillage : sous la ruine
	UPROPERTY() TArray<class UPointLightComponent*> Lumieres;
	UPROPERTY() TArray<class USpotLightComponent*> Rais;   // rais de lumiere des vitraux de Givrecloche (forts a +7)
	TArray<FLinearColor> RaisCoul;
	TArray<float> LumBase; TArray<uint8> LumGrotte;
};
