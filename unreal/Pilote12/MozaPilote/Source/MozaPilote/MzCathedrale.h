#pragma once
#include "CoreMinimal.h"

class UProceduralMeshComponent;

/** Construit dans PM une cathedrale gothique a deux tours, a la maniere de celle de Cologne (echelle 0,7 environ).
 *  Repere local en metres : nef le long de X, facade ouest en X = -50 tournee vers -X, sol en Z = 0.
 *  Sections : 0 = pierre, 1 = vitraux, 2 = lueur des portails. */
void MzConstruireCathedrale(UProceduralMeshComponent* PM);

/** Cloche titanesque tombee au sommet du pic : bronze (section 0), glacons (section 1). Hauteur en metres, levre en Z = 0, deja inclinee. */
void MzConstruireCloche(UProceduralMeshComponent* PM, float Hauteur);

