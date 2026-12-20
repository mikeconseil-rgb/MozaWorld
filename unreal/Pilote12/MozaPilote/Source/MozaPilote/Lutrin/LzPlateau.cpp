#include "LzPlateau.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "ProceduralMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/StaticMesh.h"
#include "Misc/PackageName.h"

static UMaterialInterface* LzMateriau(const TCHAR* Nom)
{
	const FString C = FString::Printf(TEXT("/Game/Lutrin/%s"), Nom);
	UMaterialInterface* M = FPackageName::DoesPackageExist(C) ? LoadObject<UMaterialInterface>(nullptr, *(C + TEXT(".") + Nom)) : nullptr;
	if (!M) M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/EngineDebugMaterials/VertexColorViewMode_ColorOnly.VertexColorViewMode_ColorOnly"));
	return M;
}
// couleur de sommet : le matériau la lit telle quelle (linéaire), l'alpha porte l'éclat
static FColor CouleurSommet(const FLinearColor& L, float A) { FLinearColor c = L; c.A = FMath::Clamp(A, 0.f, 1.f); return c.ToFColor(false); }
static float Bruit(uint32 h) { h ^= h >> 16; h *= 0x7feb352d; h ^= h >> 15; h *= 0x846ca68b; h ^= h >> 16; return (h & 0xffff) / 65535.f; }

ALzPlateau::ALzPlateau()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostUpdateWork;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Racine"));
	Bois = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Bois")); Bois->SetupAttachment(RootComponent);
	Eclats = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Eclats")); Eclats->SetupAttachment(RootComponent);
	Lueurs = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Lueurs")); Lueurs->SetupAttachment(RootComponent);
	Alertes = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Alertes")); Alertes->SetupAttachment(RootComponent); Alertes->SetCastShadow(false);
	Ondes = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Ondes")); Ondes->SetupAttachment(RootComponent); Ondes->SetCastShadow(false);
	Trajets = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Trajets"));
	Trajets->SetupAttachment(RootComponent);
	Trajets->SetCastShadow(false);
	for (UProceduralMeshComponent* M : { Bois, Eclats, Lueurs, Alertes, Ondes, Trajets }) { M->SetCollisionEnabled(ECollisionEnabled::NoCollision); M->bUseAsyncCooking = true; }
	Lueurs->SetCastShadow(false);
}

/* Le lutrin de bois : une table ronde à vingt-quatre pans, biseautée, et une alvéole creusée sous chaque tuile. */
void ALzPlateau::Construire(const FLzPartie& P)
{
	// Variantes de référence pour la comparaison visuelle indépendante.
	bAncienArbre = FParse::Param(FCommandLine::Get(), TEXT("LzAncienArbre"));
	bAncienTrajet = FParse::Param(FCommandLine::Get(), TEXT("LzAncienTrajet"));
	MatLueur = LzMateriau(TEXT("M_LzLueur")); MatEtain = LzMateriau(TEXT("M_LzEtain"));
	RayonMonde = 0.f; for (const FLzTuile& t : P.T) for (const FVector2D& q : t.P) RayonMonde = FMath::Max(RayonMonde, (float)q.Size());
	TArray<FVector> V, N; TArray<int32> I; TArray<FColor> C; TArray<FVector2D> UV;
	auto Tri = [&](const FVector& a, const FVector& b, const FVector& c, const FColor& Co)
	{
		// face avant : (b-a)^(c-a) tourné vers l'extérieur ; on remet l'ordre d'aplomb si besoin
		FVector n = FVector::CrossProduct(b - a, c - a).GetSafeNormal(); const int32 k = V.Num();
		V.Add(a); V.Add(b); V.Add(c); for (int32 j = 0; j < 3; j++) { N.Add(n); C.Add(Co); UV.Add(FVector2D(V[k + j].X, V[k + j].Y) * 0.001f); }
		I.Add(k); I.Add(k + 2); I.Add(k + 1);   // Unreal : face avant dans le sens horaire vu de dehors
	};
	auto TriVers = [&](FVector a, FVector b, FVector c, const FVector& Dehors, const FColor& Co)
	{ if (FVector::DotProduct(FVector::CrossProduct(b - a, c - a), Dehors) < 0) Swap(b, c); Tri(a, b, c, Co); };
	const int32 NP = 24; const float R0 = RayonMonde + 420.f, R1 = R0 + 90.f, Ep = 160.f;
	const FColor Dessus = CouleurSommet(FLinearColor(1, 1, 1), 0), Tranche = CouleurSommet(FLinearColor(.55f, .5f, .45f), 0), Sol = CouleurSommet(FLinearColor(.22f, .2f, .19f), 0);
	for (int32 k = 0; k < NP; k++)
	{
		const float a0 = 2 * PI * k / NP, a1 = 2 * PI * (k + 1) / NP;
		const FVector d0(FMath::Cos(a0), FMath::Sin(a0), 0), d1(FMath::Cos(a1), FMath::Sin(a1), 0), Mil = (d0 + d1).GetSafeNormal();
		TriVers(FVector::ZeroVector, d0 * R0, d1 * R0, FVector::UpVector, Dessus);                                  // dessus
		TriVers(d0 * R0, d1 * R0, d1 * R1 + FVector(0, 0, -40), Mil + FVector::UpVector, Tranche);                  // biseau
		TriVers(d0 * R0, d1 * R1 + FVector(0, 0, -40), d0 * R1 + FVector(0, 0, -40), Mil + FVector::UpVector, Tranche);
		TriVers(d0 * R1 + FVector(0, 0, -40), d1 * R1 + FVector(0, 0, -40), d1 * R1 + FVector(0, 0, -Ep), Mil, Tranche); // chant
		TriVers(d0 * R1 + FVector(0, 0, -40), d1 * R1 + FVector(0, 0, -Ep), d0 * R1 + FVector(0, 0, -Ep), Mil, Tranche);
		TriVers(FVector(0, 0, -Ep - 600), d0 * R1 * 3.5f + FVector(0, 0, -Ep - 600), d1 * R1 * 3.5f + FVector(0, 0, -Ep - 600), FVector::UpVector, Sol); // la table du titan
	}
	// alvéoles : un creux sombre sous chaque tuile (le joint entre deux éclats laisse voir le fond)
	const FColor Creux = CouleurSommet(FLinearColor(.07f, .055f, .045f), 0);
	for (const FLzTuile& t : P.T)
		for (int32 k = 0; k < t.P.Num(); k++)
		{
			const FVector2D a = t.C + (t.P[k] - t.C) * .985f, b = t.C + (t.P[(k + 1) % t.P.Num()] - t.C) * .985f;
			TriVers(Monde(t.C, .6f), Monde(a, .6f), Monde(b, .6f), FVector::UpVector, Creux);
		}
	Bois->CreateMeshSection(0, V, I, N, UV, C, TArray<FProcMeshTangent>(), false);
	Bois->SetMaterial(0, LzMateriau(TEXT("M_LzBois")));

	// étain des bâtiments : formes de base du moteur (1 m), une instance par pièce
	static const TCHAR* Formes[4] = { TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("/Engine/BasicShapes/Cone.Cone"), TEXT("/Engine/BasicShapes/Sphere.Sphere") };
	auto Nouvel = [this](const TCHAR* F, UMaterialInterface* M)
	{
		UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(this);
		C->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, F)); if (M) C->SetMaterial(0, M);
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetMobility(EComponentMobility::Movable);
		C->SetupAttachment(RootComponent); C->RegisterComponent(); return C;
	};
	for (UInstancedStaticMeshComponent* E : Etain) if (E) E->DestroyComponent(); Etain.Reset();
	for (const TCHAR* F : Formes) Etain.Add(Nouvel(F, MatEtain));
	// Trois finitions par forme : étain, bronze patiné et laiton.
	for (const FLinearColor& Ton : {FLinearColor(.19f,.32f,.31f), FLinearColor(1.f,.55f,.16f)})
	{
		UMaterialInstanceDynamic* Alliage = UMaterialInstanceDynamic::Create(MatEtain, this);
		if (Alliage) Alliage->SetVectorParameterValue(TEXT("Teinte"), Ton);
		for (const TCHAR* F : Formes) Etain.Add(Nouvel(F, Alliage));
	}
	// Les feuilles et fruits n'utilisent que la sphère aplatie ou ovoïde.
	for (const FLinearColor& Ton : {FLinearColor(.045f,.19f,.085f), FLinearColor(.36f,.65f,.12f), FLinearColor(1.f,.08f,.035f)})
	{
		UMaterialInstanceDynamic* Patine = UMaterialInstanceDynamic::Create(MatEtain, this);
		if (Patine) Patine->SetVectorParameterValue(TEXT("Teinte"), Ton);
		Etain.Add(Nouvel(Formes[3], Patine));
	}
	for (UInstancedStaticMeshComponent* E : Betes) if (E) E->DestroyComponent(); Betes.Reset();
	for (int32 n = 0; n < P.Joueurs.Num(); n++)
	{
		UMaterialInstanceDynamic* MI = UMaterialInstanceDynamic::Create(MatEtain, this);
		if (MI) MI->SetVectorParameterValue(TEXT("Teinte"), Lz::Couleur(P.Joueurs[n].K));
		for (const TCHAR* F : Formes) Betes.Add(Nouvel(F, MI));
	}
	for (int32 k = 0; k < 6; k++)
	{
		if (Eclairs.IsValidIndex(k)) continue;
		UPointLightComponent* L = NewObject<UPointLightComponent>(this); L->SetupAttachment(RootComponent); L->RegisterComponent();
		L->SetIntensity(0.f); L->SetAttenuationRadius(1600.f); L->SetCastShadows(false); Eclairs.Add(L); AgeEclair.Add(99.f);
	}
	VuesBetes.Reset(); DernierePrise = P.Prises.Num(); DernierArmement = P.Armements.Num(); LesOndes.Reset();
}

/* Les éclats. Chaque tuile est taillée comme une gemme : un biseau, puis une couronne de facettes qui monte vers une pointe
   légèrement décentrée (chaque tuile a sa propre taille, tirée de son identifiant). Normales par facette : les reflets
   sautent d'une facette à l'autre quand la caméra tourne. */
void ALzPlateau::Mettre(const FLzPartie& P)
{
	Derniere = &P;
	TArray<FVector> V, N; TArray<int32> I; TArray<FColor> C; TArray<FVector2D> UV;
	Sommets.SetNum(P.T.Num()); Biseaux.SetNum(P.T.Num());
	// 13 déc. (« augmente légèrement un effet plus ou moins fort pour le groupe de tuiles de même faction ») : les éclats d'une
	// synergie brillent davantage, d'autant plus que le groupe est grand (de +20 % à 3 tuiles jusqu'à +80 % à 8 et plus)
	TMap<int32, int32> Groupe; for (const TArray<int32>& G : P.Synergies()) for (int32 k : G) Groupe.Add(k, G.Num());
	for (int32 i = 0; i < P.T.Num(); i++)
	{
		const FLzTuile& t = P.T[i]; const int32 o = P.Own.IsValidIndex(i) ? P.Own[i] : -1; const bool bPrise = o >= 0;
		const uint32 h = GetTypeHash(t.Id);
		const int32 Nv = P.Niv.IsValidIndex(i) ? FMath::Abs(P.Niv[i]) : 0;
		// teinte : la faction de la zone ; éclat : le niveau (0 = terne). Une tuile libre luit à peine, une tuile prise s'allume.
		const FString Fz = P.FacZone(i);
		FLinearColor Teinte = Lz::Couleur(Fz); float Eclat = Nv / 7.f;
		if (t.bMort) { Teinte = FLinearColor(.05f, .03f, .07f); Eclat = 0.f; }
		else if (!bPrise) Eclat *= .45f;
		if (const int32* Ng = Groupe.Find(i)) Eclat = FMath::Min(1.f, Eclat * (1.f + .2f + .12f * FMath::Min(*Ng - 3, 5)));
		const float r = t.R;
		const float Z0 = 1.f;
		const float Z1 = t.bMort ? 6.f : bPrise ? 14.f + r * .1f : 6.f + r * .04f;
		const float ZA = t.bMort ? 10.f : Z1 + (bPrise ? r * (.16f + .02f * Nv) : r * .07f) * (.85f + .3f * Bruit(h));
		const float ZM = Z1 + (ZA - Z1) * (.5f + .15f * Bruit(h * 7 + 1));
		Sommets[i] = ZA; Biseaux[i] = Z1;
		const int32 n = t.P.Num();
		TArray<FVector2D> Pb, Pt, Pm; Pb.SetNum(n); Pt.SetNum(n); Pm.SetNum(n);
		const FVector2D Decal = FVector2D(Bruit(h * 3) - .5f, Bruit(h * 5) - .5f) * r * .18f;
		for (int32 k = 0; k < n; k++) { Pb[k] = t.C + (t.P[k] - t.C) * .935f; Pt[k] = t.C + (t.P[k] - t.C) * .8f; }
		for (int32 k = 0; k < n; k++) Pm[k] = t.C + Decal * .5f + ((Pt[k] + Pt[(k + 1) % n]) * .5f - t.C) * .5f;
		const FVector Apex = Monde(t.C + Decal, ZA);
		const float Phase = Bruit(h * 11);
		auto Facette = [&](FVector a, FVector b, FVector c, float Var)
		{
			if (FVector::CrossProduct(b - a, c - a).Z < 0) Swap(b, c);
			const FVector nn = FVector::CrossProduct(b - a, c - a).GetSafeNormal(); const int32 k0 = V.Num();
			const FColor Co = CouleurSommet(Teinte * (.78f + .14f * Var), Eclat * .48f);
			V.Add(a); V.Add(b); V.Add(c); for (int32 j = 0; j < 3; j++) { N.Add(nn); C.Add(Co); UV.Add(FVector2D(Phase, Var)); }
			I.Add(k0); I.Add(k0 + 2); I.Add(k0 + 1);   // sens horaire pour Unreal
		};
		for (int32 k = 0; k < n; k++)
		{
			const int32 k1 = (k + 1) % n; const float Var = Bruit(h + k * 131);
			const FVector b0 = Monde(Pb[k], Z0), b1 = Monde(Pb[k1], Z0), t0 = Monde(Pt[k], Z1), t1 = Monde(Pt[k1], Z1);
			const FVector m0 = Monde(Pm[k], ZM), m1 = Monde(Pm[k1], ZM + (ZA - Z1) * .06f * (Bruit(h + k1 * 17) - .5f));
			Facette(b0, b1, t1, Var); Facette(b0, t1, t0, Var);             // biseau
			Facette(t0, t1, m0, Bruit(h + k * 37));                           // couronne
			Facette(t1, m1, m0, Bruit(h + k * 53));
			Facette(m0, m1, Apex, Bruit(h + k * 71));                         // pointe
		}
	}
	Eclats->CreateMeshSection(0, V, I, N, UV, C, TArray<FProcMeshTangent>(), false);
	Eclats->SetMaterial(0, LzMateriau(TEXT("M_LzEclat")));
	// une prise vient d'avoir lieu : un éclair de la couleur du royaume monte de la tuile
	for (int32 k = DernierePrise; k < P.Prises.Num(); k++)
	{
		const int32 j = k % Eclairs.Num(); const int32 ti = P.Prises[k].Key;
		Eclairs[j]->SetWorldLocation(GetActorTransform().TransformPosition(Monde(P.T[ti].C, Sommets[ti] + 120.f)));
		Eclairs[j]->SetLightColor(Lz::Couleur(P.Joueurs[P.Prises[k].Value].K)); AgeEclair[j] = 0.f;
	}
	DernierePrise = P.Prises.Num();
	// 13 déc. (« je voudrais un effet quand une bête arrive dans un Donjon ») : le Donjon s'embrase d'or bleuté, trois anneaux
	// de lumière s'élargissent depuis sa tour, comme une forge qui frappe
	for (int32 k = DernierArmement; k < P.Armements.Num(); k++)
	{
		const int32 d = P.Armements[k].Key; const FLinearColor Col = Lz::Couleur(P.Joueurs[P.Armements[k].Value].K) * .4f + FLinearColor(.75f, .7f, .45f);
		for (int32 a = 0; a < 3; a++) LesOndes.Add({ Monde(P.T[d].C, Sommets[d] + 20.f + a * 25.f), P.T[d].R, -a * .18f, Col });
		const int32 j = (k + 3) % Eclairs.Num();
		Eclairs[j]->SetWorldLocation(GetActorTransform().TransformPosition(Monde(P.T[d].C, Sommets[d] + 160.f)));
		Eclairs[j]->SetLightColor(FLinearColor(1.f, .82f, .5f)); AgeEclair[j] = .25f;
	}
	DernierArmement = P.Armements.Num();
	Lumieres(P); Batiments(P); PlacerBetes(P, false);
}

void ALzPlateau::Survoler(const FLzPartie& P, int32 i) { if (i == Survol) return; Survol = i; Lumieres(P); }

void ALzPlateau::Ruban(TArray<FVector>& V, TArray<int32>& I, TArray<FVector>& N, TArray<FColor>& C, const FVector& A, const FVector& B, float Larg, const FLinearColor& Col, float Eclat)
{
	const FVector D = (B - A).GetSafeNormal2D(); const FVector Cote = FVector(-D.Y, D.X, 0) * Larg * .5f; const int32 k = V.Num();
	V.Add(A - Cote); V.Add(B - Cote); V.Add(B + Cote); V.Add(A + Cote);
	for (int32 j = 0; j < 4; j++) { N.Add(FVector::UpVector); C.Add(CouleurSommet(Col, Eclat * .52f)); }
	// face tournée vers le haut, quel que soit le sens du segment
	if (FVector::CrossProduct(V[k + 1] - V[k], V[k + 2] - V[k]).Z < 0) { I.Append({ k, k + 1, k + 2, k, k + 2, k + 3 }); }
	else { I.Append({ k, k + 2, k + 1, k, k + 3, k + 2 }); }
}
void ALzPlateau::Contour(TArray<FVector>& V, TArray<int32>& I, TArray<FVector>& N, TArray<FColor>& C, const FLzTuile& t, float Ins, float Z, float Larg, const FLinearColor& Col, float Eclat)
{
	for (int32 k = 0; k < t.P.Num(); k++)
	{
		const FVector2D a = t.C + (t.P[k] - t.C) * Ins, b = t.C + (t.P[(k + 1) % t.P.Num()] - t.C) * Ins;
		const FVector2D e = (b - a).GetSafeNormal() * Larg * .5f; // on prolonge un peu chaque côté pour fermer les coins
		Ruban(V, I, N, C, Monde(a - e, Z), Monde(b + e, Z), Larg, Col, Eclat);
	}
}
void ALzPlateau::Perle(TArray<FVector>& V, TArray<int32>& I, TArray<FVector>& N, TArray<FColor>& C, const FVector& P, float R, const FLinearColor& Col, float Eclat)
{
	// petit octaèdre lumineux
	const FVector S[6] = { P + FVector(R, 0, 0), P + FVector(0, R, 0), P + FVector(-R, 0, 0), P + FVector(0, -R, 0), P + FVector(0, 0, R), P + FVector(0, 0, -R * .6f) };
	for (int32 k = 0; k < 4; k++) for (int32 z = 4; z <= 5; z++)
	{
		FVector a = S[k], b = S[(k + 1) % 4], c = S[z]; const FVector Centre = (a + b + c) / 3 - P;
		if (FVector::DotProduct(FVector::CrossProduct(b - a, c - a), Centre) < 0) Swap(b, c);
		const int32 k0 = V.Num(); V.Add(a); V.Add(b); V.Add(c);
		const FVector nn = Centre.GetSafeNormal(); for (int32 j = 0; j < 3; j++) { N.Add(nn); C.Add(CouleurSommet(Col, Eclat)); }
		I.Append({ k0, k0 + 2, k0 + 1 });
	}
}

/* Les lueurs : liserés des royaumes, tuiles accessibles, synergies (contour et perles sur les joints), liens de soutien du
   joueur, curseur, et pendant un choix les cadres des cibles (vert : attaque gagnée ; bleu : Donjon ; rouge : trop faible). */
void ALzPlateau::Lumieres(const FLzPartie& P)
{
	TArray<FVector> V, N; TArray<int32> I; TArray<FColor> C;
	TArray<FVector> VF, NF; TArray<int32> IFleche; TArray<FColor> CF;
	const int32 Hu = P.Humain(); const bool bJeu = !P.bFini && P.Joueurs.Num() > 0;
	for (int32 i = 0; i < P.T.Num(); i++)
	{
		const FLzTuile& t = P.T[i]; const int32 o = P.Own[i];
		if (o >= 0) Contour(V, I, N, C, t, .955f, 2.5f, FMath::Clamp(t.R * .05f, 6.f, 14.f), Lz::Couleur(P.Joueurs[o].K), .55f);
		else if (bJeu && P.Accessible(i, Hu) && P.Mode.IsEmpty()) Contour(V, I, N, C, t, .9f, Sommets[i] * .3f + 2.f, 5.f, Lz::Couleur(P.Joueurs[Hu].K), .22f);
	}
	// 13 déc. (« il faut aussi voir quelle est l'autre faction ; ça permet de jouer à retourner les tuiles ») : le biseau de chaque
	// éclat porte un filet à la couleur du pôle opposé, celui vers lequel la tuile basculera si son niveau passe de l'autre côté
	// de 0. Une zone neutre montre ses deux pôles, moitié + et moitié −. Ainsi soit gravé le double visage de chaque tuile.
	for (int32 i = 0; i < P.T.Num(); i++)
	{
		const FLzTuile& t = P.T[i]; if (t.bMort || t.P.Num() < 3) continue;
		const int32 Nv = P.Niv.IsValidIndex(i) ? P.Niv[i] : 0; const int32 n = t.P.Num();
		const float Z = (Biseaux.IsValidIndex(i) ? Biseaux[i] : 6.f) + 1.5f;
		const float Larg = FMath::Clamp(t.R * .035f, 4.f, 9.f);
		for (int32 k = 0; k < n; k++)
		{
			const FString& Pole = Nv > 0 ? t.Moins : Nv < 0 ? t.Plus : (k < n / 2 ? t.Plus : t.Moins);
			if (Pole.IsEmpty()) continue;
			const FVector2D a = t.C + (t.P[k] - t.C) * .87f, b = t.C + (t.P[(k + 1) % n] - t.C) * .87f;
			const FVector2D e = (b - a).GetSafeNormal() * Larg * .5f;
			Ruban(V, I, N, C, Monde(a - e, Z), Monde(b + e, Z), Larg, Lz::Couleur(Pole), Nv == 0 ? .3f : .45f);
		}
	}
	// synergies : 3 tuiles et plus d'un même royaume et d'une même faction qui se touchent
	for (const TArray<int32>& G : P.Synergies())
	{
		const FLinearColor Col = Lz::Couleur(P.FacZone(G[0])) * .6f + FLinearColor(.4f, .4f, .4f); TSet<int32> Dans; Dans.Append(G);
		for (const FLzArete& a : P.Aretes)
		{
			const bool bA = Dans.Contains(a.A), bB = Dans.Contains(a.B);
			// 13 déc. (« les petits points lumineux pour identifier les zones de même faction : enlève-les ») : plus de perles sur les joints
			if (bA != bB)
			{
				const int32 Ti = bA ? a.A : a.B; const FVector2D Ce = P.T[Ti].C;
				Ruban(V, I, N, C, Monde(Ce + (a.P1 - Ce) * .93f, 4.f), Monde(Ce + (a.P2 - Ce) * .93f, 4.f), 9.f, Col, .9f);
			}
		}
	}
	if (bJeu)
	{
		// 13 déc. (« c'est important de voir les Antres, et si elles ont déployé leurs bêtes vers une autre tuile, un ennemi ou un
		// Donjon ; un peu comme une ligne de MOBA ») : chaque Antre porte un fanal à la couleur de son royaume, et chaque Antre ou
		// Donjon qui envoie ses bêtes trace sa ligne en perles, case par case, jusqu'à la cible (cadre rouge : ennemi ; bleu : Donjon).
		for (int32 i = 0; i < P.T.Num(); i++)
			if (P.Own[i] >= 0 && P.T[i].Type == TEXT("ANT"))
			{
				const FLinearColor Col = Lz::Couleur(P.Joueurs[P.Own[i]].K);
				Perle(V, I, N, C, Monde(P.T[i].C, Sommets[i] + FMath::Clamp(P.T[i].R * .55f, 60.f, 170.f) * 1.9f), 26.f, Col * .6f + FLinearColor(.4f, .4f, .4f), 1.f);
				Contour(V, I, N, C, P.T[i], .7f, Sommets[i] * .55f + 4.f, 10.f, Col, .8f);
			}
		for (int32 n = 0; n < P.Joueurs.Num(); n++)
			for (const auto& Kv : P.Liens[n])
			{
				const FString& Ty = P.T[Kv.Key].Type; if (Ty != TEXT("ANT") && Ty != TEXT("DON")) continue;
				TArray<int32> Ch; if (!P.Chemin(Kv.Key, Kv.Value, n, Ch)) continue;
				const bool bEnnemi = P.Own[Kv.Value] != n; const FLinearColor Col = Lz::Couleur(P.Joueurs[n].K);
				TArray<int32> Pas = { Kv.Key }; Pas.Append(Ch);
				for (int32 k = 0; k + 1 < Pas.Num(); k++)
				{
					const float Z = FMath::Max(Sommets[Pas[k]], Sommets[Pas[k + 1]]) + 18.f;
					const FVector A = Monde(P.T[Pas[k]].C, Z), B = Monde(P.T[Pas[k + 1]].C, Z);
					const int32 Nb = FMath::Max(2, FMath::RoundToInt((B - A).Size() / 70.f));
					for (int32 j = 0; j < Nb; j++) Perle(V, I, N, C, FMath::Lerp(A, B, (j + .5f) / Nb), j == 0 ? 13.f : 8.f, Col, n == Hu ? .75f : .45f);
				}
				const FLinearColor Fin = bEnnemi ? FLinearColor(1.f, .25f, .1f) : FLinearColor(.2f, .5f, 1.f);
				Contour(V, I, N, C, P.T[Kv.Value], .82f, Sommets[Kv.Value] * .5f + 6.f, 9.f, Fin * .7f + Col * .3f, .85f);
			}
		// liens de soutien du joueur : ils suivent le chemin à travers nos tuiles ; coupés, ils rougissent
		// Un même soutien garde sa couleur entre les coudes. Les liens coupés restent rouges.
  const FLinearColor Encres[]={{.015f,.8f,1.f},{1.f,.56f,.014f},{.8f,.07f,.86f},{.07f,1.f,.27f},{.42f,.23f,1.f},{1.f,.96f,.75f}};
  TMap<int32,int32> TonsParCase;
  for (const auto& Kv : P.Liens[Hu])
		{
			TArray<int32> Ch; const bool bOk = P.Chemin(Kv.Key, Kv.Value, Hu, Ch);
			const FLinearColor Col = bOk ? Lz::Couleur(P.Joueurs[Hu].K) * .7f + FLinearColor(.3f, .3f, .3f) : FLinearColor(.8f, .1f, .05f);
			TArray<int32> Pas = { Kv.Key }; if (bOk) Pas.Append(Ch); else Pas.Add(Kv.Value);
			int32 Pris=0;
   for(int32 CaseId:Pas)Pris|=TonsParCase.FindRef(CaseId);
   int32 Ton=Kv.Key%UE_ARRAY_COUNT(Encres);
   for(int32 J=0;J<UE_ARRAY_COUNT(Encres)&&(Pris&(1<<Ton));++J)Ton=(Ton+1)%UE_ARRAY_COUNT(Encres);
   for(int32 CaseId:Pas)TonsParCase.FindOrAdd(CaseId)|=1<<Ton;
   const FLinearColor Encre=bOk?Encres[Ton]:FLinearColor(1.f,.025f,.008f);
   auto PointLien=[&](int32 Etape){return Monde(P.T[Pas[Etape]].C,Sommets[Pas[Etape]]+18.f);};
   auto RayonCoude=[&](int32 Etape){
    const FVector Q=PointLien(Etape);
    return FMath::Min(.48*P.T[Pas[Etape]].R,.29*FMath::Min(FVector::Dist2D(PointLien(Etape-1),Q),FVector::Dist2D(PointLien(Etape+1),Q)));
   };
   for (int32 k = 0; k + 1 < Pas.Num(); k++)
			{
				if (bAncienTrajet)
				{
					const FVector A = Monde(P.T[Pas[k]].C, Sommets[Pas[k]] + 25.f), B = Monde(P.T[Pas[k + 1]].C, Sommets[Pas[k + 1]] + 25.f);
					const bool bDernier = k + 2 == Pas.Num(); const FVector Fin = bDernier ? B + (A - B).GetSafeNormal() * P.T[Pas[k + 1]].R * .4f : B;
					Ruban(V, I, N, C, A, Fin, 9.f, Col, bOk ? .75f : .4f);
					if (bDernier)
					{
						// pointe de flèche
						const FVector D = (Fin - A).GetSafeNormal2D(), Co(-D.Y, D.X, 0); const int32 k0 = V.Num();
						V.Add(Fin + D * 40.f); V.Add(Fin + Co * 26.f); V.Add(Fin - Co * 26.f);
						for (int32 j = 0; j < 3; j++) { N.Add(FVector::UpVector); C.Add(CouleurSommet(Col, .8f)); }
						if (FVector::CrossProduct(V[k0 + 1] - V[k0], V[k0 + 2] - V[k0]).Z < 0) I.Append({ k0, k0 + 1, k0 + 2 }); else I.Append({ k0, k0 + 2, k0 + 1 });
					}
					continue;
				}
				const FVector A=PointLien(k),B=PointLien(k+1);
				const double Longueur=FVector::Dist2D(A,B);
				if(Longueur<1.)continue;
				const bool Dernier=k+2==Pas.Num();
				const FVector D=(B-A).GetSafeNormal2D(),Co(-D.Y,D.X,0);
				const double R0=k==0?FMath::Min(P.T[Pas[k]].R*.42,Longueur*.21):RayonCoude(k);
				const double R1=Dernier?FMath::Min(P.T[Pas[k+1]].R*.72,Longueur*.34):RayonCoude(k+1);
				const double Pointe=FMath::Min(34.,Longueur*.15);
				const float Largeur=float(Pointe*.26);
				const FVector Depart=FMath::Lerp(A,B,R0/Longueur);
				const FVector Bout=FMath::Lerp(B,A,R1/Longueur);
				const FVector Fin=Dernier?Bout-D*Pointe:Bout;
				const FVector Sous(0,0,2.);
				const FLinearColor Filet(.009f,.012f,.022f);
				auto Trait=[&](FVector U,FVector V){
					Ruban(VF,IFleche,NF,CF,U-Sous,V-Sous,Largeur*1.92f,Filet,.04f);
					Ruban(VF,IFleche,NF,CF,U,V,Largeur,Encre,.52f);
				};
				Trait(Depart,Fin);
				if(k==0)Perle(VF,IFleche,NF,CF,Depart,Largeur*1.04f,Encre,.42f);
				if(!Dernier){
					const FVector Sortie=PointLien(k+2);
					const FVector Q=FMath::Lerp(B,Sortie,R1/FMath::Max(1.,FVector::Dist2D(B,Sortie)));
					FVector Precedent=Bout;
					for(int J=1;J<=8;++J){
						const double T=J/8.;
						const FVector Courant=FMath::Lerp(FMath::Lerp(Bout,B,T),FMath::Lerp(B,Q,T),T);
						Trait(Precedent,Courant);
						Precedent=Courant;
					}
				}else{
					for(int Bord:{1,0}){
						const int32 Base=VF.Num();
						const FVector Offset=Sous*Bord;
						const double Marge=Bord*Largeur*.62;
						VF.Add(Bout+D*Marge*1.5-Offset);
						for(int S:{-1,1})VF.Add(Fin-D*Marge+Co*S*(Pointe*.55+Marge)-Offset);
						for(int Ite=0;Ite<3;++Ite){NF.Add(FVector::UpVector);CF.Add(CouleurSommet(Bord?Filet:Encre,Bord?.04f:.59f));}
						IFleche.Append({Base,Base+1,Base+2});
					}
				}
			}
		}
		// pendant un choix : cadre à la couleur du résultat
		for (const FLzCible& Ci : P.Cibles())
		{
			const bool bDonjon = P.Own[Ci.I] == Hu; const FLinearColor Col = bDonjon ? FLinearColor(.15f, .45f, 1.f) : Ci.bBon ? FLinearColor(.2f, 1.f, .35f) : FLinearColor(1.f, .12f, .08f);
			Contour(V, I, N, C, P.T[Ci.I], .9f, Sommets[Ci.I] * .45f + 4.f, 12.f, Col, .9f);
		}
	}
	// nos Citadelles au niveau 0 : chevrons dorés (« première action : monter sa Citadelle »)
	for (int32 a : P.CitadellesAMonter())
	{
		const float Z0 = Sommets[a] + FMath::Clamp(P.T[a].R * .55f, 60.f, 170.f) * 1.6f;
		for (int32 k = 0; k < 3; k++)
		{
			const FVector C0 = Monde(P.T[a].C, Z0 + k * 22.f) + FVector(k * 26.f, 0, 0);
			Ruban(V, I, N, C, C0 + FVector(-18, -30, 0), C0 + FVector(12, 0, 0), 11.f, FLinearColor(1.f, .8f, .35f), 1.f - k * .2f);
			Ruban(V, I, N, C, C0 + FVector(12, 0, 0), C0 + FVector(-18, 30, 0), 11.f, FLinearColor(1.f, .8f, .35f), 1.f - k * .2f);
		}
	}
	for (int32 a : P.AntresADevelopper())
	{
		const float Z0 = Sommets[a] + FMath::Clamp(P.T[a].R * .55f, 60.f, 170.f) * 1.35f * 2.4f;
		for (int32 k = 0; k < 3; k++)
		{
			// chevron « monter de niveau », posé à plat et tourné vers le haut de l'écran (axe X du monde)
			const FVector C0 = Monde(P.T[a].C, Z0 + k * 22.f) + FVector(k * 26.f, 0, 0);
			Ruban(V, I, N, C, C0 + FVector(-18, -30, 0), C0 + FVector(12, 0, 0), 10.f, FLinearColor(.55f, 1.f, .6f), .9f - k * .2f);
			Ruban(V, I, N, C, C0 + FVector(12, 0, 0), C0 + FVector(-18, 30, 0), 10.f, FLinearColor(.55f, 1.f, .6f), .9f - k * .2f);
		}
	}
	// nos Donjons qu'aucune Antre n'envoie : trois tirets bleu pâle, fixes, autour de la tour (« en attente de bêtes »)
	for (int32 d : P.DonjonsSansBete())
	{
		const FLzTuile& t = P.T[d]; const float Z = Sommets[d] + 12.f, R = FMath::Clamp(t.R * .55f, 60.f, 170.f) * .9f;
		for (int32 k = 0; k < 6; k++)
		{
			const float a0 = k * PI / 3.f, a1 = a0 + PI / 6.f;
			Ruban(V, I, N, C, Monde(t.C, Z) + FVector(FMath::Cos(a0), FMath::Sin(a0), 0) * R, Monde(t.C, Z) + FVector(FMath::Cos(a1), FMath::Sin(a1), 0) * R, 7.f, FLinearColor(.55f, .75f, 1.f), .55f);
		}
	}
	// Les ombres à portée ont un filet lilas, même sans sélection.
	for (int32 q = 0; q < P.T.Num(); ++q)
		if (P.T[q].bMort && P.PeutPurifier(q))
			Contour(V, I, N, C, P.T[q], .85f, 13.f, 7.f, FLinearColor(.76f, .39f, 1.f), .86f);
	if (P.T.IsValidIndex(Survol) && Survol != P.Sel) Contour(V, I, N, C, P.T[Survol], .97f, P.T[Survol].bMort ? 14.f : 3.f, 6.f, FLinearColor(1.f, .92f, .75f), .35f);
	if (P.T.IsValidIndex(P.Sel)) Contour(V, I, N, C, P.T[P.Sel], 1.0f, Sommets[P.Sel] * .5f + 6.f, 14.f, FLinearColor(1.f, .85f, .5f), 1.f);
	// nos Antres sans ordre : un double anneau ambré qui clignote (Tick) au-dessus de la tuile ;
	// nos Antres au niveau 0 (à développer) : trois chevrons vert pâle, fixes, qui montent au-dessus du fanal
	{
		TArray<FVector> V2, N2; TArray<int32> I2; TArray<FColor> C2;
		for (int32 a : P.AntresAuRepos())
		{
			Contour(V2, I2, N2, C2, P.T[a], 1.02f, Sommets[a] + 30.f, 16.f, FLinearColor(1.f, .62f, .1f), 1.f);
			Contour(V2, I2, N2, C2, P.T[a], .78f, Sommets[a] + 30.f, 8.f, FLinearColor(1.f, .85f, .4f), .8f);
		}
		// 13 déc. (« affiche également un état pour les Donjons ») : nos Donjons sans ordre clignotent d'un double anneau bleu acier
		for (int32 d : P.DonjonsSansOrdre())
		{
			Contour(V2, I2, N2, C2, P.T[d], 1.02f, Sommets[d] + 30.f, 16.f, FLinearColor(.25f, .55f, 1.f), 1.f);
			Contour(V2, I2, N2, C2, P.T[d], .78f, Sommets[d] + 30.f, 8.f, FLinearColor(.6f, .8f, 1.f), .8f);
		}
		if (V2.Num()) { Alertes->CreateMeshSection(0, V2, I2, N2, TArray<FVector2D>(), C2, TArray<FProcMeshTangent>(), false); Alertes->SetMaterial(0, MatLueur); }
		else Alertes->ClearAllMeshSections();
	}
	if (VF.Num())
	{
		Trajets->CreateMeshSection(0, VF, IFleche, NF, TArray<FVector2D>(), CF, TArray<FProcMeshTangent>(), false);
		Trajets->SetMaterial(0, MatLueur);
	}
	else Trajets->ClearAllMeshSections();
	if (V.Num()) { Lueurs->CreateMeshSection(0, V, I, N, TArray<FVector2D>(), C, TArray<FProcMeshTangent>(), false); Lueurs->SetMaterial(0, MatLueur); }
	else Lueurs->ClearAllMeshSections();
}

/* Les bâtiments d'étain, par type de tuile, sur les tuiles prises (6 déc. : « voir les Antres, puis les petits monstres en route »). */
void ALzPlateau::Batiments(const FLzPartie& P)
{
	if (Etain.Num() != 15 || P.Own.Num() != P.T.Num() || P.Niv.Num() != P.T.Num()) return;
	TArray<FTransform> X[15];
	auto Piece = [&](int32 F, const FVector& Base, float s, const FVector& Pos, const FVector& Taille, const FRotator& R = FRotator::ZeroRotator)
	{ X[F].Add(FTransform(R, Base + Pos * s, Taille * s / 100.f)); };
	for (int32 i = 0; i < P.T.Num(); i++)
	{
		if (P.Own[i] < 0 || P.T[i].bMort) continue;
		const FLzTuile& t = P.T[i]; const float s = t.R * (t.Type == TEXT("ANT") ? .50f : .38f);
		const FVector B = Monde(t.C, Sommets[i] * .82f);
		const FString& Ty = t.Type;
		if (Ty == TEXT("ANT"))      // l'Antre : un tertre et trois crocs de pierre
		{
			Piece(3, B, s, FVector(0, 0, .1f), FVector(.9f, .9f, .35f));
			for (int32 k = 0; k < 3; k++) { const float a = k * 2.1f + .4f; Piece(2, B, s, FVector(FMath::Cos(a) * .32f, FMath::Sin(a) * .32f, .42f), FVector(.18f, .18f, .7f), FRotator(FMath::Sin(a) * 18.f, 0, FMath::Cos(a) * 18.f)); }
		}
		else if (Ty == TEXT("DON")) // le Donjon : une tour coiffée, une porte
		{
			Piece(1, B, s, FVector(0, 0, .55f), FVector(.42f, .42f, 1.1f)); Piece(2, B, s, FVector(0, 0, 1.3f), FVector(.56f, .56f, .45f));
			Piece(0, B, s, FVector(.25f, 0, .2f), FVector(.18f, .3f, .4f));
		}
		else if (Ty == TEXT("CIT")) // la Citadelle : un donjon carré et quatre tours
		{
			Piece(0, B, s, FVector(0, 0, .35f), FVector(.6f, .6f, .7f));
			for (int32 a = -1; a <= 1; a += 2) for (int32 b = -1; b <= 1; b += 2) { Piece(1, B, s, FVector(a * .38f, b * .38f, .45f), FVector(.22f, .22f, .9f)); Piece(2, B, s, FVector(a * .38f, b * .38f, 1.02f), FVector(.28f, .28f, .26f)); }
		}
		else if (Ty == TEXT("MAR")) // l'Assemblée : un fronton sur quatre colonnes
		{
			Piece(0, B, s, FVector(0, 0, .05f), FVector(.8f, .55f, .1f));
			for (int32 a = -1; a <= 1; a += 2) for (int32 b = -1; b <= 1; b += 2) Piece(1, B, s, FVector(a * .3f, b * .18f, .32f), FVector(.09f, .09f, .5f));
			Piece(0, B, s, FVector(0, 0, .62f), FVector(.62f, .42f, .42f), FRotator(0, 0, 45));
		}
		else                        // la Ressource : une grappe de cristaux
		{
			for (int32 k = 0; k < 4; k++) { const float a = k * 1.7f; Piece(2, B, s, FVector(FMath::Cos(a) * .18f * (k > 0), FMath::Sin(a) * .18f * (k > 0), .3f), FVector(.16f, .16f, k ? .45f : .75f), FRotator(k ? 20.f : 0.f, a * 57.f, 0)); }
		}
		// Le type reste au centre en étain. La cité se construit derrière lui dans
		// le rayon inscrit, côté amont (+X). Liserés et fanaux restent dégagés.
		const int32 Niveau = FMath::Abs(P.Niv[i]);
		if (!Niveau) continue;
		const FString& Peuple = P.Niv[i] < 0 ? t.Moins : t.Plus;
		const float Unite = t.R;
		const FVector Origine = Monde(t.C, Sommets[i] + .01f * Unite);
		auto Forme = [&](int32 Modele, FVector Centre, FVector Dimensions, FRotator Rotation = FRotator::ZeroRotator)
		{
			Piece(Modele, Origine, Unite, Centre * 1.075, Dimensions * 1.075, Rotation);
		};
		// La longueur de la poutre est son axe X local, y compris sur les rampes.
		auto Poutre = [&](FVector Debut, FVector Fin, float Section, bool bOr = false)
		{
			const FVector Delta = Fin - Debut;
			Forme(bOr ? 8 : 4, (Debut + Fin) * .5, FVector(Delta.Size(), Section, Section), Delta.Rotation());
		};
		auto Mat = [&](float Xp, float Yp, float Hauteur)
		{
			Forme(5, {Xp,Yp,Hauteur*.5f}, {.058,.058,Hauteur});
		};
		auto Fanal = [&](float Xp, float Yp, float Hauteur)
		{
			Forme(11, {Xp,Yp,Hauteur}, {.13,.13,.16});
		};
		if (Peuple == TEXT("Glace")) // Dérive : patins, maison de feutre, mât de sonde et fanaux
		{
			for (int32 Cote : {-1,1})
			{
				const float A = .48f + Cote*.105f;
				Forme(4, {A,0,.095}, {.065,.84,.19});
				Poutre({A,.4,.12}, {A,.53,.26}, .065f, true);
			}
			if (Niveau >= 2) Forme(0, {.48,0,.3}, {.3,.68,.25});
			if (Niveau >= 3) Forme(7, {.48,0,.43}, {.37,.8,.22});
			if (Niveau >= 4) Forme(8, {.33,-.15,.29}, {.16,.19,.24});
			if (Niveau >= 5) Forme(4, {.12,.46,.19}, {.76,.15,.075});
			if (Niveau >= 6) { Mat(.45f,-.42f,.92f); Fanal(.45f,-.42f,.92f); }
			if (Niveau >= 7)
			{
				Mat(.45f,.42f,1.18f);
				Poutre({.45,.42,1.13},{.45,.13,1.13},.052f,true);
				Fanal(.45f,.13f,1.04f);
				Poutre({.45,-.42,.87},{.45,.42,1.13},.026f);
			}
		}
		else if (Peuple == TEXT("Feu")) // Forges : four, gueule, cheminée et pont roulant
		{
			Forme(7, {.47,-.19,.24}, {.45,.48,.52});
			if (Niveau >= 2) Forme(9, {.47,-.19,.4}, {.4,.4,.085});
			if (Niveau >= 3) Forme(5, {.47,-.19,.62}, {.21,.21,.39});
			if (Niveau >= 4) Forme(8, {.1,-.46,.16}, {.66,.13,.12}, FRotator(11,25,0));
			if (Niveau >= 5) { Forme(1, {.49,.28,.16}, {.35,.35,.3}); Forme(5, {.49,.28,.32}, {.24,.24,.05}); }
			if (Niveau >= 6)
			{
				for (int32 Cote : {-1,1}) Forme(4, {.39,Cote*.52,.54}, {.1,.1,1.08});
				Forme(8, {.39,0,1.08}, {.16,1.21,.11});
			}
			if (Niveau >= 7)
			{
				Poutre({.39,.28,1.08},{.39,.28,.73},.055f);
				Forme(10, {.39,.28,.64}, {.32,.32,.27});
			}
		}
		else if (Peuple == TEXT("Pierre")) // Arpenteurs : col en gradins, pesée puis balance
		{
			for (int32 Marche=0; Marche<4; ++Marche)
			{
				const float H = .13f + .082f * Marche;
				Forme(4, {.46,-.44+.15*Marche,H*.5}, {.34,.155,H});
			}
			if (Niveau >= 2) Forme(0, {.46,.23,.21}, {.36,.4,.42});
			if (Niveau >= 3) Forme(4, {.46,.23,.51}, {.42,.49,.18});
			if (Niveau >= 4) Forme(8, {.46,.23,.76}, {.09,.09,.36});
			if (Niveau >= 5) Forme(4, {.44,-.47,.48}, {.14,.15,.76});
			if (Niveau >= 6) Poutre({.44,-.54,.85},{.46,.52,.98},.055f,true);
			if (Niveau >= 7)
			{
				for (int32 Cote : {-1,1})
				{
					const float A = .28f*Cote;
					Poutre({.45,A,.92+.035*Cote},{.45,A,.69},.028f,true);
					Forme(9, {.45,A,.67}, {.26,.26,.056});
				}
			}
		}
		else if (Peuple == TEXT("Vent")) // Rames : rampe, hangar ouvert, coque et cordage
		{
			Forme(4, {.43,0,.24}, {.38,1.08,.09}, FRotator(0,0,-16));
			if (Niveau >= 2) for (int32 Cote : {-1,1}) Mat(.46f+Cote*.14f,.44f,.41f);
			if (Niveau >= 3) for (int32 Cote : {-1,1}) Mat(.46f+Cote*.14f,-.34f,.59f);
			if (Niveau >= 4) Forme(7, {.46,-.06,.62}, {.43,.88,.34}, FRotator(0,0,9));
			if (Niveau >= 5) Poutre({.46,-.53,.87},{.46,.45,.66},.077f,true);
			if (Niveau >= 6) { Mat(.45f,-.16f,1.14f); Poutre({.45,-.16,1.14},{.42,.55,.4},.034f,true); }
			if (Niveau >= 7)
			{
				Poutre({.1,-.16,1.02},{.68,-.16,1.02},.065f);
				Forme(8, {.25,-.16,1.16}, {.34,.055,.24}, FRotator(15,0,0));
			}
		}
		else if (Peuple == TEXT("Eau")) // Éclusiers : estacade puis roue de vanne ajourée
		{
			for (int32 Cote : {-1,1})
			{
				Mat(.35f,.39f*Cote,.35f);
				Mat(.56f,.39f*Cote,.35f);
			}
			if (Niveau >= 2) Forme(4, {.45,0,.35}, {.36,1.02,.09});
			if (Niveau >= 3) Forme(0, {.45,-.28,.54}, {.32,.36,.34});
			if (Niveau >= 4) Forme(4, {.45,-.28,.75}, {.42,.48,.1}, FRotator(-19,0,0));
			if (Niveau >= 5) { Mat(.48f,.22f,.7f); Poutre({.28,.22,.66},{.58,.22,.66},.09f,true); }
			if (Niveau >= 6)
			{
				const FVector Axe(.31,.22,.66);
				for (int32 K=0; K<8; ++K)
				{
					const float A = K * PI / 4.f;
					const FVector Bord = Axe + FVector(0,.27*FMath::Cos(A),.27*FMath::Sin(A));
					const FVector Suivant = Axe + FVector(0,.27*FMath::Cos(A+PI/4),.27*FMath::Sin(A+PI/4));
					Poutre(Bord,Suivant,.053f,true);
					if (!(K%2)) Poutre(Axe,Bord,.042f);
				}
			}
			if (Niveau >= 7) Forme(8, {.11,-.49,.25}, {.73,.19,.09}, FRotator(22,0,0));
		}
		else if (bAncienArbre && Peuple == TEXT("Sève")) // Héritiers : greffe sur souche, serre, pont et graines
		{
			// Vue plongeante : la ramure se lit en éventail dès le premier rang.
			Forme(5,{.41,0,.26},{.14,.14,.52});
			for(int S:{-1,1}){
				Poutre({.41,0,.25},{.4,.28*S,.58},.083f,true);
				Forme(7,{.4,.32*S,.65},{.23,.43,.16},FRotator(0,S*27.,S*29.));
				Poutre({.41,0,.1},{.22,.23*S,.025},.068f);
			}
			Forme(11,{.41,0,.65},{.24,.31,.29});
			if(Niveau>=2)for(int S:{-1,1}){
				Poutre({.4,.22*S,.54},{.21,.39*S,.35},.047f);
				Fanal(.21f,.39f*S,.31f);
			}
			if(Niveau>=3){
				Poutre({.41,0,.5},{.62,0,.91},.1f);
				Forme(7,{.62,0,.96},{.29,.42,.22});
			}
			if(Niveau>=4)for(int S:{-1,1}){
				Poutre({.43,.17*S,.46},{.57,.37*S,.85},.082f);
				Forme(7,{.57,.37*S,.85},{.22,.36,.16},FRotator(0,S*48.,0));
			}
			if(Niveau>=5){
				Poutre({.39,.27,.51},{.12,.48,.46},.092f);
				Poutre({.12,.48,.46},{-.24,.44,.24},.092f);
				Forme(5,{-.24,.44,.15},{.12,.12,.3});
			}
			if(Niveau>=6)for(int S:{-1,1}){
				Poutre({.55,0,.79},{.37,S*.21,1.08},.075f,true);
				Fanal(.37f,S*.21f,1.08f);
			}
			if(Niveau>=7){
				Poutre({.62,0,.9},{.45,0,1.32},.12f);
				Forme(11,{.45,0,1.33},{.34,.37,.22});
			}
		}
		else if (Peuple == TEXT("Sève"))
		{
			// Tronc incliné, fourche décentrée et houppier en grappes.
			// Axe long des limbes orienté vers l'extérieur de chaque pousse.
			auto Bouquet = [&](FVector Noeud, float Cap, float Taille)
			{
				for (int32 Feuille = 0; Feuille < 5; ++Feuille)
				{
					const float Angle = Cap + 72.f * Feuille;
					const FVector Direction = FRotator(0, Angle, 0).Vector();
					const double Longueur = Taille * (Feuille % 2 ? .28 : .36);
					const FVector Decalage = Direction * (Longueur * .34) + FVector(0,0,Feuille*.012);
					Forme(Feuille % 2 ? 12 : 13, Noeud + Decalage, {Longueur,.16*Taille,.09*Taille}, FRotator(18,Angle,0));
				}
			};
			auto Fruit = [&](FVector Depart)
			{
				const FVector Bout = Depart - FVector(0,0,.13);
				Poutre(Depart,Bout,.023f);
				Forme(14,Bout,{.12,.12,.15});
			};
			Forme(5,{.28,-.09,.09},{.24,.24,.21});
			Poutre({.28,-.09,.08},{.34,-.18,.38},.137f);
			Poutre({.34,-.18,.38},{.31,.06,.64},.109f);
			Poutre({.31,.06,.64},{.24,.29,.68},.071f);
			Bouquet({.24,.29,.68},24.f,.93f);
			if (Niveau >= 2)
			{
				Poutre({.34,-.18,.38},{.14,-.33,.46},.084f);
				Bouquet({.14,-.33,.46},54.f,.85f);
				Fruit({.02,-.4,.48});
			}
			if (Niveau >= 3)
			{
				Poutre({.31,.06,.64},{.41,-.04,.78},.097f);
				Bouquet({.41,-.04,.78},-13.f,1.02f);
				Fruit({.12,.22,.7});
				Fruit({.23,.45,.68});
			}
			if (Niveau >= 4)
			{
				Poutre({.34,-.18,.38},{.39,-.31,.64},.072f);
				Bouquet({.39,-.31,.64},12.f,.76f);
			}
			if (Niveau >= 5)
			{
				// Serre en berceau sur la souche, sous la couronne.
				Forme(7,{-.12,.365,.145},{.47,.24,.28}, FRotator(0,18,0));
				Poutre({.03,.4,.2},{.32,.01,.28},.085f,true);
			}
			if (Niveau >= 6)
			{
				Poutre({.31,.06,.64},{.025,.05,.76},.064f);
				Bouquet({.025,.05,.76},7.f,.81f);
				Fruit({-.14,.05,.78});
			}
			if (Niveau >= 7)
			{
				Poutre({.41,-.04,.78},{.27,.12,1.02},.092f);
				Bouquet({.27,.12,1.02},21.f,1.13f);
				Fruit({.06,.11,1.04});
				Fruit({.24,-.06,1.06});
			}
		}
	}
	for (int32 F = 0; F < Etain.Num(); F++) { Etain[F]->ClearInstances(); if (X[F].Num()) Etain[F]->AddInstances(X[F], false); }
}

void ALzPlateau::PlacerBetes(const FLzPartie& P, bool)
{
	// les bêtes d'une même tuile se rangent en cercle, du côté de leur prochaine tuile
	TMap<int32, int32> ParTuile; TArray<FVueBete> Nv;
	for (const FLzBete& b : P.Betes)
	{
		const int32 k = ParTuile.FindOrAdd(b.Pos)++; const FLzTuile& t = P.T[b.Pos];
		FVector2D Dir = b.Ch.Num() ? (P.T[b.Ch[0]].C - t.C).GetSafeNormal() : FVector2D(1, 0);
		const float a = FMath::Atan2(Dir.Y, Dir.X) + (k - 1) * .55f; const float d = t.R * (.45f + .08f * (k / 5));
		const FVector But = Monde(t.C + FVector2D(FMath::Cos(a), FMath::Sin(a)) * d, Sommets[b.Pos] * .5f + 10.f);
		FVueBete V{ b.Id, b.N, b.Genre, But, But, FMath::RadiansToDegrees(FMath::Atan2((float)Dir.X, (float)-Dir.Y)) };
		for (const FVueBete& A : VuesBetes) if (A.Id == b.Id) { V.Pos = A.Pos; V.Lacet = A.Lacet; break; }
		Nv.Add(V);
	}
	VuesBetes = MoveTemp(Nv);
}

void ALzPlateau::MontrerDetails(bool bBatiments, bool bLesBetes)
{
	for (UInstancedStaticMeshComponent* E : Etain) if (E) E->SetVisibility(bBatiments);
	bVoirBetes = bLesBetes;
	for (UInstancedStaticMeshComponent* E : Betes) if (E) E->SetVisibility(bLesBetes);
}

void ALzPlateau::Tick(float Dt)
{
	Super::Tick(Dt); Temps += Dt;
	// Réduction centrée sur la caméra en perspective. Le tracé conserve ses
	// coordonnées écran à tout zoom, mais passe devant le relief et les pièces.
	if (Trajets->GetNumSections() > 0)
	{
		if (APlayerController* Controleur = GetWorld()->GetFirstPlayerController())
		{
			FVector Oeil;
			FRotator Vue;
			Controleur->GetPlayerViewPoint(Oeil, Vue);
			constexpr double Rapport = .15;
			Trajets->SetRelativeTransform(FTransform(FQuat::Identity,
				GetActorTransform().InverseTransformPosition(Oeil) * (1. - Rapport), FVector(Rapport)));
		}
	}
	Alertes->SetVisibility(FMath::Fmod(Temps, 1.1f) < .65f);
	if (LesOndes.Num())
	{
		TArray<FVector> V, N; TArray<int32> I; TArray<FColor> C;
		for (FOnde& O : LesOndes)
		{
			O.Age += Dt; if (O.Age < 0) continue;
			const float t = O.Age / 1.1f, R = O.R * (.3f + 1.6f * t), Larg = 18.f * (1.f - t) + 4.f;
			for (int32 k = 0; k < 28; k++)
			{
				const float a0 = 2 * PI * k / 28, a1 = 2 * PI * (k + 1) / 28;
				Ruban(V, I, N, C, O.Pos + FVector(FMath::Cos(a0), FMath::Sin(a0), 0) * R, O.Pos + FVector(FMath::Cos(a1), FMath::Sin(a1), 0) * R, Larg, O.Col, FMath::Clamp(1.f - t, 0.f, 1.f));
			}
		}
		LesOndes.RemoveAll([](const FOnde& O) { return O.Age > 1.1f; });
		if (V.Num()) { Ondes->CreateMeshSection(0, V, I, N, TArray<FVector2D>(), C, TArray<FProcMeshTangent>(), false); Ondes->SetMaterial(0, MatLueur); }
		else Ondes->ClearAllMeshSections();
	}
	for (int32 j = 0; j < Eclairs.Num(); j++) { AgeEclair[j] += Dt; const float a = AgeEclair[j]; Eclairs[j]->SetIntensity(a < 1.4f ? 2500.f * FMath::Exp(-a * 3.f) : 0.f); }
	if (!bVoirBetes || Betes.Num() == 0) return;
	// les petites figurines marchent vers leur place (un pas de tuile à chaque fin de tour)
	TArray<TArray<FTransform>> X; X.SetNum(Betes.Num());
	for (FVueBete& B : VuesBetes)
	{
		const FVector D = B.But - B.Pos;
		if (D.SizeSquared2D() > 25.f) B.Lacet = FMath::RInterpTo(FRotator(0, B.Lacet, 0), FRotator(0, FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X)), 0), Dt, 6.f).Yaw;
		B.Pos = FMath::VInterpTo(B.Pos, B.But, Dt, 2.5f);
		const float Marche = FMath::Min(1.f, D.Size() / 40.f);
		if (!X.IsValidIndex(B.N * 4 + 3)) continue;
		const FTransform Corps(FRotator(0, B.Lacet, 0), B.Pos);
		const float ph = Temps * 9.f + B.Id;
		// pièce : forme (0 cube, 1 cylindre, 2 cône, 3 sphère), position et taille en unités du plateau, dans le repère de la bête
		auto Piece = [&](int32 F, const FVector& Pos, const FVector& Taille, const FRotator& R = FRotator::ZeroRotator)
		{ X[B.N * 4 + F].Add(FTransform(R, Pos, Taille / 100.f) * Corps); };
		const float Vol = 70.f + 10.f * FMath::Sin(Temps * 2.4f + B.Id), Bat = FMath::Sin(Temps * 14.f + B.Id);
		switch (B.Genre)
		{
		case ELzGenre::Phenix: // phénix : oiseau de feu en vol, grandes ailes, longue queue
			Piece(3, FVector(0, 0, Vol), FVector(34, 18, 18));
			Piece(3, FVector(20, 0, Vol + 10), FVector(14, 13, 13)); Piece(2, FVector(30, 0, Vol + 9), FVector(6, 6, 12), FRotator(-90, 0, 0));
			Piece(2, FVector(10, 0, Vol + 20), FVector(5, 5, 12), FRotator(-30, 0, 0));
			for (int32 c = -1; c <= 1; c += 2) Piece(0, FVector(0, c * 26, Vol + 4 + Bat * 6), FVector(20, 46, 3), FRotator(0, c * -12.f, c * 30.f * Bat));
			Piece(2, FVector(-30, 0, Vol - 2), FVector(10, 22, 34), FRotator(90, 0, 0));
			break;
		case ELzGenre::Ogre:   // ogre : très grand, ventru, petite tête, massue
		{
			const float Pas = FMath::Abs(FMath::Sin(ph * .6f)) * 9.f * Marche;
			for (int32 c = -1; c <= 1; c += 2) Piece(1, FVector(0, c * 13, 16 + (c > 0 ? Pas : 0)), FVector(16, 16, 32));
			Piece(3, FVector(4, 0, 50), FVector(44, 46, 42)); Piece(0, FVector(0, 0, 74), FVector(30, 48, 18));
			Piece(3, FVector(8, 0, 92), FVector(18, 18, 18));
			Piece(1, FVector(0, -28, 60), FVector(11, 11, 36), FRotator(0, 0, -15));
			Piece(1, FVector(14, 30, 64), FVector(10, 10, 40), FRotator(-60.f + 35.f * FMath::Sin(ph * .4f) * Marche, 0, 0));
			Piece(3, FVector(34, 30, 76), FVector(20, 20, 20));
			break;
		}
		case ELzGenre::Fee:    // fée : petit corps qui flotte, robe en cône, quatre ailes qui battent
		{
			const float Aile = 25.f * FMath::Sin(Temps * 22.f + B.Id);
			Piece(2, FVector(0, 0, Vol - 10), FVector(22, 22, 30), FRotator(180, 0, 0));
			Piece(3, FVector(0, 0, Vol + 14), FVector(16, 16, 16));
			for (int32 c = -1; c <= 1; c += 2) for (int32 h2 = 0; h2 < 2; h2++)
				Piece(0, FVector(-4, c * 16, Vol + 4 - h2 * 12), FVector(14, 30, 2), FRotator(0, c * (20.f + h2 * 25.f), c * (Aile + 15.f)));
			break;
		}
		case ELzGenre::Ours:   // ours polaire : long corps massif, tête basse, quatre pattes
		{
			const float Pas = FMath::Sin(ph * .7f) * 7.f * Marche;
			for (int32 a = -1; a <= 1; a += 2) for (int32 c = -1; c <= 1; c += 2) Piece(1, FVector(a * 14 + (a * c > 0 ? Pas : -Pas), c * 10, 12), FVector(11, 11, 24));
			Piece(3, FVector(0, 0, 32), FVector(56, 32, 30));
			Piece(3, FVector(30, 0, 34), FVector(22, 20, 19)); Piece(3, FVector(40, 0, 31), FVector(11, 10, 9));
			for (int32 c = -1; c <= 1; c += 2) Piece(3, FVector(26, c * 7, 44), FVector(6, 6, 6));
			break;
		}
		case ELzGenre::Crabe:  // crabe géant : carapace plate, six pattes, deux pinces levées
		{
			Piece(3, FVector(0, 0, 22), FVector(40, 50, 16));
			for (int32 c = -1; c <= 1; c += 2) for (int32 k2 = 0; k2 < 3; k2++)
				Piece(1, FVector(-10 + k2 * 10, c * 28, 12 + (k2 % 2 ? 1.f : -1.f) * FMath::Sin(ph) * 3 * Marche), FVector(4, 4, 26), FRotator(0, 0, c * 55.f));
			for (int32 c = -1; c <= 1; c += 2)
			{
				Piece(1, FVector(22, c * 18, 28), FVector(6, 6, 22), FRotator(-50, c * 20.f, 0));
				Piece(3, FVector(32, c * 22, 40 + c * 3 * Bat), FVector(16, 12, 12)); Piece(2, FVector(42, c * 22, 44), FVector(7, 7, 14), FRotator(-70, 0, 0));
			}
			for (int32 c = -1; c <= 1; c += 2) Piece(1, FVector(16, c * 6, 34), FVector(3, 3, 12));
			break;
		}
		case ELzGenre::Ent:    // ent : arbre qui marche, tronc, branches et feuillage
		{
			const float Bal = 5.f * FMath::Sin(ph * .35f) * Marche;
			for (int32 c = -1; c <= 1; c += 2) Piece(1, FVector(c * 3, c * 9, 14), FVector(10, 10, 28), FRotator(c * Bal, 0, 0));
			Piece(1, FVector(0, 0, 58), FVector(20, 20, 64), FRotator(0, 0, Bal));
			for (int32 c = -1; c <= 1; c += 2) Piece(1, FVector(0, c * 20, 70), FVector(7, 7, 34), FRotator(0, 0, c * 55.f + Bal));
			Piece(3, FVector(0, 0, 98), FVector(42, 42, 30)); Piece(3, FVector(4, 18, 88), FVector(24, 24, 20)); Piece(3, FVector(-4, -18, 90), FVector(24, 24, 20));
			break;
		}
		case ELzGenre::Hobbit: // hobbit (zones au niveau 0) : petit, cheveux bouclés, grands pieds, cape
		{
			const float Pas = FMath::Abs(FMath::Sin(ph * 1.3f)) * 6.f * Marche;
			for (int32 c = -1; c <= 1; c += 2) { Piece(1, FVector(0, c * 5, 7 + (c > 0 ? Pas : 0)), FVector(6, 6, 12)); Piece(0, FVector(4, c * 5, 1.5f + (c > 0 ? Pas : 0)), FVector(14, 8, 4)); }
			Piece(2, FVector(-2, 0, 22), FVector(22, 22, 22));
			Piece(3, FVector(1, 0, 38), FVector(14, 14, 14));
			for (int32 k2 = 0; k2 < 5; k2++) { const float a = k2 * 1.26f; Piece(3, FVector(-1 + FMath::Cos(a) * 5, FMath::Sin(a) * 5, 44), FVector(7, 7, 7)); }
			break;
		}
		default:               // polype volant (l'Ombre, zones ternes) : une cloche qui flotte et des tentacules qui ondulent
		{
			const float Pul = 1.f + .1f * FMath::Sin(Temps * 3.f + B.Id);
			Piece(3, FVector(0, 0, Vol + 8), FVector(34 * Pul, 34 * Pul, 26 / Pul));
			for (int32 k2 = 0; k2 < 6; k2++)
			{
				const float a = k2 * PI / 3; const float Ond = 15.f * FMath::Sin(Temps * 4.f + k2 + B.Id);
				Piece(1, FVector(FMath::Cos(a) * 11, FMath::Sin(a) * 11, Vol - 14), FVector(4, 4, 32), FRotator(Ond * FMath::Sin(a), 0, Ond * FMath::Cos(a)));
			}
			break;
		}
		}
	}
	for (int32 k = 0; k < Betes.Num(); k++) { Betes[k]->ClearInstances(); if (X[k].Num()) Betes[k]->AddInstances(X[k], false); }
}

int32 ALzPlateau::TuileSous(const FLzPartie& P, const FVector& O, const FVector& D) const
{
	const FTransform& Tr = GetActorTransform(); const FVector Ol = Tr.InverseTransformPosition(O), Dl = Tr.InverseTransformVector(D);
	if (FMath::Abs(Dl.Z) < 1e-4f) return -1;
	const float k = (20.f - Ol.Z) / Dl.Z; if (k < 0) return -1;
	const FVector H = Ol + Dl * k; const FVector2D W(H.Y, -H.X); // retour aux unités du web
	for (int32 i = 0; i < P.T.Num(); i++)
	{
		const FLzTuile& t = P.T[i]; if (FVector2D::DistSquared(W, t.C) > FMath::Square(t.R * 2.2f)) continue;
		bool bDans = false;
		for (int32 a = 0, b = t.P.Num() - 1; a < t.P.Num(); b = a++)
			if (((t.P[a].Y > W.Y) != (t.P[b].Y > W.Y)) && (W.X < (t.P[b].X - t.P[a].X) * (W.Y - t.P[a].Y) / (t.P[b].Y - t.P[a].Y) + t.P[a].X)) bDans = !bDans;
		if (bDans) return i;
	}
	return -1;
}
