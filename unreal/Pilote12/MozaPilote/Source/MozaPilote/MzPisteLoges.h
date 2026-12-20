#pragma once
#include "CoreMinimal.h"

// En mètres depuis le premier étal. Tracé commun au sol et aux empreintes.
inline FVector MzPisteLoges(int S,double Fin,double J)
{
    const double Cible=Fin+5.9+S*.85;

     if(J<6.)return FVector(S*(.78+.47*J),Fin+.18+.22*J,0.);
     if(J<20.)return FVector(S*(3.6+.49*(J-6.)),Fin+1.5+.032*(J-6.),0.);
     const double Angle=FMath::Clamp((J-20.)/10.,0.,1.)*PI*.5;
     return FVector(S*(10.46+1.54*FMath::Sin(2.*Angle)+.57*FMath::Sin(Angle)),Cible-(Cible-Fin-1.948)*FMath::Cos(Angle),0.);
}
