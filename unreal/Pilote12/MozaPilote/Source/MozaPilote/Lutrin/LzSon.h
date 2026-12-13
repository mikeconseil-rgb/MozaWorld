#pragma once
#include "CoreMinimal.h"
#include "Sound/SoundWaveProcedural.h"
#include "LzSon.generated.h"

/* Les sons du lutrin, synthétisés au vol (aucun fichier) : 13 déc. 2026, utilisateur : « ajouter à chaque mise à jour une
   amélioration graphique. Comme un reflet. Un bruit de clic… ».
   Tic : un ongle sur du verre. Prise : un carillon de cristal, à la hauteur de la faction. Fin du tour : un coup sourd dans le bois. Bête armée au Donjon : un coup d'enclume. */
namespace LzSon
{
	enum EGenre { Tic, Prise, Bois, Refus, Enclume };
	void Jouer(UObject* Contexte, EGenre Genre, float Volume = 1.f, float Hauteur = 1.f);
}

/** Une onde synthétisée qui s'arrête d'elle-même (la durée est protégée dans la classe de base). */
UCLASS()
class ULzOnde : public USoundWaveProcedural
{
	GENERATED_BODY()
public:
	void Regler(float Secondes) { Duration = Secondes; bLooping = false; }
};
