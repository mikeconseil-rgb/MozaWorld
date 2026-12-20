#pragma once
#include "CoreMinimal.h"

class UProceduralMeshComponent;

/** Ce que la ruine laisse savoir a la zone : points de lumiere (repere local de l'edifice, en metres). */
struct FMzRuine
{
	TArray<FVector> Braseros;   // braseros allumes des cryptes
	TArray<FVector> Lueurs;     // lueurs faibles (chandelles de l'ossuaire)
	TArray<FVector> Vitraux;    // centre des grands vitraux de la nef (pour les rais de lumiere)
	TArray<FVector> VitrauxN;   // normale vers l'interieur
};

/** Un noeud du chemin d'une grotte, en metres dans le repere du monde (x, z du web ; Sol = hauteur du sol de la galerie). */
struct FMzNoeudGrotte
{
	FVector2D P = FVector2D::ZeroVector;
	float Sol = 0, Demi = 3, Haut = 5;
	uint8 Glace = 0;   // 1 = grotte de glace (parois de glace, cristaux), 0 = roche
};

/** Construit dans PM une cathedrale gothique a deux tours en ruine, a la maniere de celle de Cologne (echelle 0,7 environ),
 *  et ses cryptes. Repere local en metres : nef le long de X, facade ouest en X = -50 tournee vers -X, sol en Z = 0.
 *  Sections : 0 = pierre, 1 = vitraux, 2 = lueurs (portails, braises), 3 = neige et os (materiau a couleur de sommet).
 *  Col recoit le maillage de collision (sols, murs, piles, marches, eboulis), invisible. */
void MzConstruireCathedrale(UProceduralMeshComponent* PM, UProceduralMeshComponent* Col, FMzRuine& Info);

/** Cloche titanesque tombee au sommet du pic : bronze (section 0, avec collision), glacons (section 1). Hauteur en metres, levre en Z = 0, deja inclinee. */
void MzConstruireCloche(UProceduralMeshComponent* PM, float Hauteur, TFunctionRef<float(const FVector&)> Assise);

/** Grotte creusee le long des noeuds (repere du monde, metres) : le premier et le dernier noeud sont des bouches.
 *  Sections : 0 = roche, cristaux et sol (materiau a couleur de sommet), 1 = glace. Col recoit la collision.
 *  Lumieres : points de lumiere froide (cristaux), Chaudes : lumieres faibles de la salle de la cloche. */
void MzConstruireGrotte(UProceduralMeshComponent* PM, UProceduralMeshComponent* Col, const TArray<FMzNoeudGrotte>& Noeuds, TArray<FVector>& Lumieres, TArray<FVector>& Chaudes);

/** Le sommet (ajouts du livre) : l'abri tiede sous la levre de la cloche (souffle de vapeur) et le col derriere la cloche,
 *  entre deux epaules de roc, avec un banc de pierre. Positions en metres dans le repere du monde ; Sol(x, y) donne le relief.
 *  Sections : 0 roche et pierre (couleurs), 1 vapeur, 2 braises. */
void MzConstruireSommet(UProceduralMeshComponent* PM, UProceduralMeshComponent* Col, int32 Quoi, const FVector2D& Dir, TFunctionRef<float(float, float)> Sol); // Quoi 1 : abri (Dir vers la cloche) ; 2 : col (Dir le long de la crete) ; repere local centre sur le lieu

/** Recuit la collision d'un maillage procedural : son identifiant de cuisson suit la geometrie (sinon le cache derive
 *  peut resservir une ancienne collision, qui ne correspond plus aux murs ni aux eboulis). */
void MzCollisionFraiche(UProceduralMeshComponent* C);
