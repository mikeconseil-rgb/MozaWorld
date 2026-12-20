#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LzPartie.h"
#include "LzPlateau.generated.h"

class UProceduralMeshComponent; class UInstancedStaticMeshComponent; class UPointLightComponent; class UMaterialInterface;

/* Le plateau du lutrin : un lutrin de bois sombre où chaque tuile est un éclat magique (13 déc. 2026, utilisateur :
   « les tuiles sont des éclats magiques », « les factions donnent la teinte », « les zones 0 sont ternes »).
   Teinte de l'éclat = faction de la zone (pôle + si niveau > 0, pôle − si < 0) ; éclat = niveau sans signe ; niveau 0 : terne.
   Le royaume qui tient la tuile se lit au liseré lumineux du pied, et l'éclat se dresse plus haut dans son alvéole. */
UCLASS()
class ALzPlateau : public AActor
{
	GENERATED_BODY()
public:
	ALzPlateau();
	virtual void Tick(float Dt) override;

	void Construire(const FLzPartie& P);           // bois, alvéoles : une fois par monde
	void Mettre(const FLzPartie& P);               // éclats, liserés, liens, bâtiments, bêtes : à chaque changement
	void Survoler(const FLzPartie& P, int32 i);    // tuile sous la souris
	int32 TuileSous(const FLzPartie& P, const FVector& Origine, const FVector& Dir) const;
	FVector Monde(const FVector2D& W, float Z = 0.f) const { return FVector(-W.Y, W.X, Z); }
	float Sommet(int32 i) const { return Sommets.IsValidIndex(i) ? Sommets[i] : 0.f; }
	float Rayon() const { return RayonMonde; }
	void MontrerDetails(bool bBatiments, bool bBetes);

private:
	void Lumieres(const FLzPartie& P);
	void Batiments(const FLzPartie& P);
	void PlacerBetes(const FLzPartie& P, bool bSaut);
	void Ruban(TArray<FVector>& V, TArray<int32>& I, TArray<FVector>& N, TArray<FColor>& C, const FVector& A, const FVector& B, float Larg, const FLinearColor& Col, float Eclat);
	void Contour(TArray<FVector>& V, TArray<int32>& I, TArray<FVector>& N, TArray<FColor>& C, const FLzTuile& t, float Ins, float Z, float Larg, const FLinearColor& Col, float Eclat);
	void Perle(TArray<FVector>& V, TArray<int32>& I, TArray<FVector>& N, TArray<FColor>& C, const FVector& P, float R, const FLinearColor& Col, float Eclat);

	UPROPERTY() UProceduralMeshComponent* Bois;
	UPROPERTY() UProceduralMeshComponent* Eclats;
	UPROPERTY() UProceduralMeshComponent* Lueurs;
	UPROPERTY() UProceduralMeshComponent* Trajets;
	bool bAncienTrajet = false;
	bool bAncienArbre = false;
	UPROPERTY() UProceduralMeshComponent* Alertes;
	UPROPERTY() UProceduralMeshComponent* Ondes;     // anneaux qui s'élargissent (bête armée au Donjon)   // ce qui clignote : nos Antres au repos
	UPROPERTY() TArray<UInstancedStaticMeshComponent*> Etain;      // cube, cylindre, cône, sphère
	UPROPERTY() TArray<UInstancedStaticMeshComponent*> Betes;      // par joueur : cube, cylindre, cône, sphère
	UPROPERTY() TArray<UPointLightComponent*> Eclairs;             // éclat d'une prise
	UPROPERTY() UMaterialInterface* MatLueur = nullptr;
	UPROPERTY() UMaterialInterface* MatEtain = nullptr;

	TArray<float> Sommets;
	TArray<float> Biseaux;   // hauteur du biseau de chaque éclat (là où l'on grave l'autre pôle)
	TArray<float> AgeEclair;
	float RayonMonde = 5000.f, Temps = 0.f;
	int32 Survol = -1, DernierePrise = 0, DernierArmement = 0;
	struct FOnde { FVector Pos; float R, Age; FLinearColor Col; };
	TArray<FOnde> LesOndes;
	bool bVoirBetes = true;
	struct FVueBete { int32 Id, N; ELzGenre Genre; FVector Pos, But; float Lacet; };
	TArray<FVueBete> VuesBetes;
	const FLzPartie* Derniere = nullptr;
};
