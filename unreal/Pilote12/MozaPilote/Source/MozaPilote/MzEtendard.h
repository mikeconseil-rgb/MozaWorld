#pragma once

#include "CoreMinimal.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"

// Tissu à deux pointes et rosace décagonale. Les coordonnées sont en mètres,
// dans le repère du parent. Un seul lot de triangles pour tous les étendards.
struct FMzEtendards
{
	TArray<FVector> Points, Normales;
	TArray<FColor> Couleurs;
	TArray<int32> Indices;

	void Ajouter(FVector Haut, FVector Droite, float Largeur, FColor Fond)
	{
		const FVector Bas(0, 0, -1);
		const FVector Face = FVector::CrossProduct(Droite, Bas);
		const FColor Or(232, 151, 48), Clair(255, 224, 143);
		auto Point = [&](float X, float Y, float Prof)
		{
			return 100.f * (Haut + Largeur * (X * Droite + Y * Bas + Prof * Face));
		};
		auto Triangle = [&](FVector A, FVector B, FVector C, FColor Couleur)
		{
			if (FVector::DotProduct(FVector::CrossProduct(B-A,C-A), Face) < 0) Swap(B,C);
			const int32 I = Points.Num();
			Points.Append({A,B,C,A,B,C});
			Normales.Append({Face,Face,Face,-Face,-Face,-Face});
			Couleurs.Append({Couleur,Couleur,Couleur,Couleur,Couleur,Couleur});
			Indices.Append({I,I+2,I+1,I+3,I+4,I+5});
		};
		auto Rectangle = [&](float X, float Y, float L, float H, float Z, FColor Couleur)
		{
			const FVector A = Point(X,Y,Z), B = Point(X+L,Y,Z), C = Point(X+L,Y+H,Z), D = Point(X,Y+H,Z);
			Triangle(A,B,C,Couleur);
			Triangle(A,C,D,Couleur);
		};
		Rectangle(-0.5f,0,1,1.58f,0,Fond);
		for (float S : {-1.f,1.f})
		{
			Triangle(Point(0,1.58f,0), Point(S*0.5f,1.58f,0), Point(S*0.5f,1.99f,0), Fond);
			Rectangle(S*0.445f-0.013f,0.04f,0.026f,1.52f,0.006f,Or);
		}
		Rectangle(-0.46f,0.08f,0.92f,0.035f,0.006f,Or);
		Rectangle(-0.46f,1.46f,0.92f,0.035f,0.006f,Or);
		auto Rayon = [&](int32 I, float R)
		{
			const float A = I * PI / 10.f;
			return Point(FMath::Sin(A)*R,0.78f-FMath::Cos(A)*R,0.009f);
		};
		for (int32 I = 0; I < 20; ++I)
		{
			const bool Pair = I % 2 == 0;
			const FVector A = Rayon(I, Pair ? 0.4f : 0.23f), B = Rayon(I+1, Pair ? 0.23f : 0.4f);
			Triangle(A,B,Rayon(I,0.12f), Pair ? Or : Clair);
			Triangle(B,Rayon(I+1,0.12f),Rayon(I,0.12f), Pair ? Or : Clair);
		}
	}

	void Poser(AActor* Hote, UMaterialInterface* Matiere)
	{
		if (!Matiere || Points.IsEmpty()) return;
		auto* Toile = NewObject<UProceduralMeshComponent>(Hote);
		Toile->SetupAttachment(Hote->GetRootComponent());
		Toile->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Toile->SetCastShadow(false);
		Toile->CreateMeshSection(0, Points, Indices, Normales, TArray<FVector2D>(), Couleurs, TArray<FProcMeshTangent>(), false);
		Toile->SetMaterial(0, Matiere);
		Toile->RegisterComponent();
	}
};
