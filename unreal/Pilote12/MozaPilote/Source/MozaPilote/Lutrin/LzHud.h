#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "LzHud.generated.h"

/* L'interface du lutrin, sobre (règle d'interface « Carnet sombre ») : un bandeau fin en haut, la fiche de la tuile visée et sa
   liste d'actions à droite, une ligne d'aide en bas, les chiffres des cibles posés sur le plateau pendant un choix. */
UCLASS()
class ALzHud : public AHUD
{
	GENERATED_BODY()
public:
	virtual void DrawHUD() override;
	FString Clic(const FVector2D& Ecran) const;     // identifiant du bouton sous la souris, ou vide
	bool SurInterface(const FVector2D& Ecran) const;
	TArray<FString> ActionsVisibles;                 // pour les touches 1 à 4
private:
	struct FBouton { FBox2D Zone; FString Id; };
	TArray<FBouton> Boutons; TArray<FBox2D> Panneaux;
	void Panneau(float X, float Y, float W, float H, float Alpha = .82f);
	void Texte(const FString& S, float X, float Y, const FLinearColor& C, float Taille, bool bCentre = false, class UFont* Police = nullptr);
	float Largeur(const FString& S, float Taille, class UFont* Police = nullptr);
	bool BoutonTexte(const FString& Id, const FString& S, float X, float Y, float W, float H, bool bChoisi, const FLinearColor& Pastille = FLinearColor::Transparent);
	void Menu(class ALzModeLutrin* M);
	void Jeu(class ALzModeLutrin* M);
	void Fin(class ALzModeLutrin* M);
	FVector2D Souris() const;
	float Ech = 1.f;
};
