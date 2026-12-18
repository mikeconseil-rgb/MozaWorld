// Habillage du parcours de lave (17 dec. 2026) : tout ce qui se voit et ne joue pas. Le trace jouable (positions, tailles et
// collisions des plateformes) reste celui de MzParcoursLave.cpp : ici on cache les volumes simples sous des orgues de basalte,
// on borde la cuve de rochers, on fait eclairer la lave, on ajoute braises, fumees, portique, braseros et l'ambiance locale.
#include "MzParcoursLave.h"
#include "MzEtendard.h"
#include "MzMarcheur.h"
#include "MzZone.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/BoxComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/LocalFogVolumeComponent.h"
#include "ProceduralMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

static const float D_LEN = 146.f, D_LARG = 20.f, D_TOUR_U = 100.f;
static const FLinearColor COUL_BRAISE(1.f, 0.38f, 0.06f);

UMaterialInstanceDynamic* AMzParcoursLave::Roche(const FLinearColor& Coul, float Chaleur, float Rugosite, float Metal, const TCHAR* Texture, float Desature, float Echelle)
{
	if (!MatBasalte) return nullptr;
	UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(MatBasalte, this);
	D->SetVectorParameterValue(TEXT("Teinte"), Coul); D->SetScalarParameterValue(TEXT("Chaleur"), Chaleur);
	D->SetScalarParameterValue(TEXT("Rugosite"), Rugosite); D->SetScalarParameterValue(TEXT("Metal"), Metal);
	D->SetScalarParameterValue(TEXT("Desature"), Desature); D->SetScalarParameterValue(TEXT("Echelle"), Echelle);
	D->SetScalarParameterValue(TEXT("LaveZ"), Ly * 100.f);
	if (Texture)
	{
		UTexture2D* Di = LoadObject<UTexture2D>(nullptr, *FString::Printf(TEXT("/Game/MozaPilote/PolyHaven/%s_Diffuse.%s_Diffuse"), Texture, Texture));
		UTexture2D* No = LoadObject<UTexture2D>(nullptr, *FString::Printf(TEXT("/Game/MozaPilote/PolyHaven/%s_nor_gl.%s_nor_gl"), Texture, Texture));
		if (Di) D->SetTextureParameterValue(TEXT("Diffuse"), Di); if (No) D->SetTextureParameterValue(TEXT("Normale"), No);
	}
	Roches.Add(D); return D;
}

void AMzParcoursLave::MajLaveZ() { for (UMaterialInstanceDynamic* D : Roches) if (D) D->SetScalarParameterValue(TEXT("LaveZ"), Ly * 100.f); }

void AMzParcoursLave::MajHabit(const FPlat& P) const
{	// l'habit suit la collision ; il s'enfonce un peu a l'atterrissage et les pierres qui flottent tanguent a peine (la collision reste plate)
	if (!P.Habit) return;
	const float Enf = P.Choc > 0.f ? -0.09f * FMath::Sin(PI * (1.f - P.Choc)) : 0.f, Tg = (P.Genre == 2 || P.Genre == 3) ? 1.6f : 0.f, t = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	P.Habit->SetRelativeLocation(FVector(P.U, -P.V, P.Top + Enf) * 100.f);
	if (Tg > 0.f) P.Habit->SetRelativeRotation(FRotator(Tg * FMath::Sin(t * 0.9f + P.Phase * 3.f + P.U), 0, Tg * FMath::Sin(t * 0.7f + P.U * 0.3f)));
}

// Orgue de basalte : colonnes hexagonales serrees (joints sombres), dessus plat a la hauteur de la collision, rangee du bord
// plus basse et inegale ; les colonnes descendent sous la lave. Repere de l'habit : origine au centre du dessus.
void AMzParcoursLave::Habiller(FPlat& P, bool bRond, float DemiU, float DemiV, float Taille, UMaterialInterface* Mat, int32 Graine)
{
	USceneComponent* H = NewObject<USceneComponent>(this); H->SetMobility(EComponentMobility::Movable); H->SetupAttachment(RootComponent); H->RegisterComponent();
	P.Habit = H; MajHabit(P);
	UProceduralMeshComponent* M = NewObject<UProceduralMeshComponent>(this); M->SetMobility(EComponentMobility::Movable); M->SetupAttachment(H); M->RegisterComponent();
	M->SetCollisionEnabled(ECollisionEnabled::NoCollision); M->bAffectDistanceFieldLighting = false;
	FRandomStream R(Graine), Erosion(Graine+345);
	TArray<FVector> V, V1, V3; TArray<int32> Tr, Tr1, Tr3; TArray<FVector> N, N1, N3;
	// trois familles le long du parcours : 0 orgues serrees, 1 grandes dalles, 2 blocs penches (les grandes plateformes restent en orgues)
	const bool bGrandP = Taille > 0.9f, bDansLave = P.U > 5.f && P.U < D_LEN - 13.f && FMath::Abs(P.V) < D_LARG - 1.f; const int32 Fam = bGrandP ? 0 : (Graine / 17) % 3;   // nappe et eboulis seulement dans la cuve (pas sur le sable)
	const bool bGue = bRond && bDansLave && P.U < 30.f;
	const float S = bGue ? P.Rayon / 4.45f : Taille * (Fam == 1 ? 1.55f : Fam == 2 ? 1.2f : 1.f), Jeu = Fam == 1 ? 0.06f : 0.045f, Fond = -(P.Haut + 2.5f);
	const float Rmax = bRond ? P.Rayon : 0.f;
	auto Quad = [&](const FVector& A, const FVector& B, const FVector& C, const FVector& D, bool bDessus = false)
	{	// A B C D dans le sens trigonometrique vu de l'exterieur
		TArray<FVector>& Vv = bDessus ? V1 : V; TArray<FVector>& Nv = bDessus ? N1 : N; TArray<int32>& Tv = bDessus ? Tr1 : Tr;
		const FVector Nn = FVector::CrossProduct(C - A, B - A).GetSafeNormal(); const int32 i = Vv.Num();
		Vv.Append({ A * 100.f, B * 100.f, C * 100.f, D * 100.f }); Nv.Append({ Nn, Nn, Nn, Nn }); Tv.Append({ i, i + 1, i + 2, i, i + 2, i + 3 });
	};
	const int32 Qm = FMath::CeilToInt((FMath::Max(DemiU, DemiV) + S) / (1.5f * S)) + 1;
	for (int32 q = -Qm; q <= Qm; q++) for (int32 r = -2 * Qm; r <= 2 * Qm; r++)
	{
		const float X = 1.5f * S * q, Y = 1.7320508f * S * (r + q * 0.5f);
		float Bord;   // distance du bord de la colonne au bord de la plateforme (negatif : deborde)
		if (bRond) Bord = Rmax - (FMath::Sqrt(X * X + Y * Y) + S * 0.9f);
		else Bord = FMath::Min(DemiU - (FMath::Abs(X) + S), DemiV - (FMath::Abs(Y) + S * 0.87f));
		if (Bord < -0.12f) continue;
		const bool bAuBord = !bGue && Bord < S * 0.9f;
		// bord non praticable : colonnes de 45 cm plus basses a 30 cm plus hautes ; dessus a peine decales (dalles : plats)
		const float Haut = bAuBord ? R.FRandRange(-0.45f, 0.3f) : (Fam == 1 ? -R.FRand() * 0.02f : -R.FRand() * R.FRand() * 0.07f);
		const bool bCasse = bAuBord && R.FRand() < 0.6f; const FVector2D Pc(R.FRandRange(-1.f, 1.f), R.FRandRange(-1.f, 1.f));   // sommet casse en biais (seulement au bord, la ou l'on ne se pose pas)
		const float Pente = bCasse ? 0.32f : (Fam == 2 ? 0.07f : 0.f);   // blocs penches : dessus legerement incline
		auto Incl = [&](const FVector& Q) { return Pente > 0.f ? FVector(Q.X, Q.Y, Q.Z + ((Q.X - X) * Pc.X + (Q.Y - Y) * Pc.Y) * Pente - (bCasse ? S * 0.3f : 0.f)) : Q; };
		const float Rc=S-Jeu;
		// L'érosion attaque surtout les nez d'orgues. Les tables restent
		// au même niveau que la zone d'appui, sans changer les collisions.
		const float Usure=bGue && Bord<S ? .26f : .12f;
		const float Biseau=Erosion.FRandRange(.042f,.079f);
		const int32 Cassure=Erosion.RandRange(0,5);
		FVector Ht[6], Hb[6], Ba[6];
		for (int32 k = 0; k < 6; k++)
		{
			const float A = PI / 3.f * k; const FVector2D C(FMath::Cos(A), FMath::Sin(A));
			const float Perte=Usure*(k==Cassure ? 1.f : Erosion.FRandRange(.09f,.59f));
			const float Flanc=Rc*Erosion.FRandRange(.96f,1.01f), Table=Flanc*(.954f-Perte);
			Ht[k]=FVector(X+C.X*Table,Y+C.Y*Table,Haut);
			Hb[k]=FVector(X+C.X*Flanc,Y+C.Y*Flanc,Haut-Biseau-Perte*.32f);
			Ba[k]=FVector(X+C.X*Rc,Y+C.Y*Rc,Fond);
		}
		for (int32 k = 0; k < 6; k++) { Ht[k] = Incl(Ht[k]); Hb[k] = Incl(Hb[k]); }
		{ const FVector Ctr = Incl(FVector(X, Y, Haut)); const FVector Nt = bCasse ? FVector(-Pc.X * Pente, -Pc.Y * Pente, 1.f).GetSafeNormal() : FVector(0, 0, 1);
		  const int32 i = V1.Num(); V1.Add(Ctr * 100.f); N1.Add(Nt); for (int32 k = 0; k < 6; k++) { V1.Add(Ht[k] * 100.f); N1.Add(Nt); }
		  for (int32 k = 0; k < 6; k++) Tr1.Append({ i, i + 1 + (k + 1) % 6, i + 1 + k }); }
		for (int32 k = 0; k < 6; k++) { const int32 k2 = (k + 1) % 6; Quad(Ht[k], Ht[k2], Hb[k2], Hb[k], true); Quad(Hb[k], Hb[k2], Ba[k2], Ba[k]); }
	}
	M->CreateMeshSection(0, V, Tr, N, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
	M->CreateMeshSection(1, V1, Tr1, N1, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
	if (Mat) M->SetMaterial(0, Mat);
	M->SetMaterial(1, HabitDessus ? HabitDessus : Mat);
	if (bGue)
	{
		// Un schiste bleu usé et mat garde le gué lisible sans blanchir au soleil.
		auto* PierreBleue = Roche(FLinearColor(.042f,.207f,.259f),0.f,.96f,0.f,TEXT("rock_face_03"),.77f,.35f);
		PierreBleue->SetScalarParameterValue(TEXT("Lueur"),0.f);
		PierreBleue->SetScalarParameterValue(TEXT("Gain"),.88f);
		M->SetMaterial(1, PierreBleue);
	}
	else if (!bRond && bDansLave && P.U < 50.f && Teinte)
	{
		// Marquer la lèvre des marches à la hauteur exacte de la collision.
		const FVector Centre(P.U-DemiU+0.11f,P.V,P.Top-0.06f);
		Forme(Cube,Centre,FVector(0.24f,DemiV*1.6f,0.14f),FLinearColor(0.03f,0.39f,0.48f),0.18f,false);
	}
	if (HabitPied && !bGrandP && bDansLave)   // les grandes plateformes reposent sur le sable : pas d eboulis dans la lave
	{	// pied de la plateforme : eboulis de basalte qui plongent dans la lave, croute rougeoyante (la lave est a -Top dans l'habit)
		const int32 Nb = bRond ? FMath::Max(8, int32(Rmax * 5.f)) : FMath::Max(10, int32((DemiU + DemiV) * 3.f));
		for (int32 k = 0; k < Nb; k++)
		{
			// De petits éboulis en grappes, le plus souvent noyés sous la surface.
			const float A=2.f*PI*(k/3*3+R.FRandRange(-.67f,.67f))/Nb+Graine*.61f;
			FVector2D Q(FMath::Cos(A),FMath::Sin(A));
			if (bRond) Q *= Rmax + R.FRandRange(0.f, 0.45f);
			else { const float Sx = FMath::Abs(Q.X) / DemiU, Sy = FMath::Abs(Q.Y) / DemiV; Q /= FMath::Max(Sx, Sy); Q += Q.GetSafeNormal() * R.FRandRange(0.f, 0.45f); }
			const float Rb=R.FRandRange(.105f,.38f), Zh=-P.Top+Rb*R.FRandRange(-.27f,.61f), Zb=-P.Top-.56f;
			const int32 i0 = V3.Num();
			for (int32 j = 0; j < 6; j++) { const float B = PI / 3.f * j + A; const float Rayon=Rb*R.FRandRange(.53f,1.11f); V3.Add(FVector(Q.X + FMath::Cos(B)*Rayon,Q.Y + FMath::Sin(B)*Rayon,Zh+Rb*R.FRandRange(-.22f,.20f)) * 100.f); N3.Add(FVector(0, 0, 1)); }
			for (int32 j = 0; j < 6; j++) { const float B = PI / 3.f * j + A; V3.Add(FVector(Q.X + FMath::Cos(B) * Rb * 1.25f, Q.Y + FMath::Sin(B) * Rb * 1.25f, Zb) * 100.f); N3.Add(FVector(FMath::Cos(B), FMath::Sin(B), 0.3f).GetSafeNormal()); }
			for (int32 j = 1; j < 5; j++) Tr3.Append({ i0, i0 + j + 1, i0 + j });
			for (int32 j = 0; j < 6; j++) { const int32 j2 = (j + 1) % 6; Tr3.Append({ i0 + j, i0 + j2, i0 + 6 + j2, i0 + j, i0 + 6 + j2, i0 + 6 + j }); }
		}
		M->CreateMeshSection(3, V3, Tr3, N3, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
		M->SetMaterial(3, HabitPied);
	}
	if (HabitFente && !bGrandP && bDansLave)   // pas sous les grandes plateformes posees sur le sable : la nappe s'y voyait dans l'ombre
	{	// sous les colonnes, une nappe de lave qui rougeoie dans les joints
		const float Ex = (bRond ? Rmax : FMath::Max(DemiU, DemiV)) * 0.68f, Zf = -0.6f;   // sous les colonnes du bord, invisible de cote
		TArray<FVector> Vf; TArray<int32> Tf; TArray<FVector> Nf; const int32 Nb = 24;
		Vf.Add(FVector(0, 0, Zf) * 100.f); Nf.Add(FVector(0, 0, 1));
		for (int32 k = 0; k < Nb; k++) { const float A = 2.f * PI * k / Nb; Vf.Add(FVector((bRond ? FMath::Cos(A) * Ex : FMath::Clamp(FMath::Cos(A) * 1.5f, -1.f, 1.f) * DemiU * 0.68f), (bRond ? FMath::Sin(A) * Ex : FMath::Clamp(FMath::Sin(A) * 1.5f, -1.f, 1.f) * DemiV * 0.68f), Zf) * 100.f); Nf.Add(FVector(0, 0, 1)); }
		for (int32 k = 0; k < Nb; k++) Tf.Append({ 0, 1 + (k + 1) % Nb, 1 + k });
		M->CreateMeshSection(2, Vf, Tf, Nf, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
		M->SetMaterial(2, HabitFente);
	}
	P.C->SetVisibility(false);   // la collision simple reste, invisible
}

void AMzParcoursLave::Gerbe(const FVector& Pos, int32 Nombre, const FLinearColor& Co, float Vitesse, float Montee, float Vie)
{
	if (!Etincelles) return;
	int32 n = 0;
	for (int32 i = 0; i < Gerbes.Num() && n < Nombre; i++)
	{
		FEtincelle& E = Gerbes[i]; if (E.Vie > 0.f) continue;
		n++; E.P = Pos; E.V = FMath::VRand() * Vitesse * (0.5f + FMath::FRand() * 0.5f) + FVector(0, 0, Montee); E.Vie = E.Vie0 = Vie * (0.7f + FMath::FRand() * 0.6f);
		const bool bArtifice = Vitesse > 8.f; E.Taille = bArtifice ? 1.4f : 0.148f;   // feux d'artifice : plus gros et bien plus lumineux, lisibles en plein jour
		Etincelles->SetCustomDataValue(i, 0, Co.R); Etincelles->SetCustomDataValue(i, 1, Co.G); Etincelles->SetCustomDataValue(i, 2, Co.B); Etincelles->SetCustomDataValue(i, 3, bArtifice ? 160.f : 24.f);
	}
	if (n) Etincelles->MarkRenderStateDirty();
}

void AMzParcoursLave::ConstruireDecor()
{
	MatFeu = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzFeu.M_MzFeu"));
	MatBoule = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzBoule.M_MzBoule"));
	MatEtincelle = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzEtincelle.M_MzEtincelle"));
	MatBasalte = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzBasalte.M_MzBasalte"));
	UMaterialInterface* MatFumee = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzFumeeLave.M_MzFumeeLave"));
	if (!MatBasalte || !MatFeu || !MatBoule || !MatEtincelle) { UE_LOG(LogTemp, Warning, TEXT("MozaPilote lave : materiaux de l'habillage absents (lancer Scripts/mz_lave.py)")); return; }
	auto FeuA = [&](float Intensite, const FLinearColor& Co = FLinearColor::White, float Vitesse = 2.2f) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(MatFeu, this); D->SetScalarParameterValue(TEXT("Intensite"), Intensite); D->SetVectorParameterValue(TEXT("Couleur"), Co); D->SetScalarParameterValue(TEXT("Vitesse"), Vitesse); return D; };
	auto BouleFeu = [&](float Intensite, const FLinearColor& Co = FLinearColor::White) { UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(MatBoule, this); D->SetScalarParameterValue(TEXT("Intensite"), Intensite); D->SetVectorParameterValue(TEXT("Couleur"), Co); return D; };
	auto Lumiere = [&](const FVector& PosM, float Cd, const FLinearColor& Co, float RayonM) {
		UPointLightComponent* L = NewObject<UPointLightComponent>(this); L->SetMobility(EComponentMobility::Movable); L->SetupAttachment(RootComponent); L->RegisterComponent();
		L->SetRelativeLocation(FVector(PosM.X, -PosM.Y, PosM.Z) * 100.f); L->SetIntensityUnits(ELightUnits::Candelas); L->SetIntensity(Cd); L->SetLightColor(Co);
		L->SetAttenuationRadius(RayonM * 100.f); L->SetCastShadows(false); L->SetSourceRadius(60.f); return L; };
	auto SolH = [&](float U, float V) { return Zone->Hauteur(X0 + U * Sa + V * Ca, Z0 + U * Ca - V * Sa) - Ly; };

	UMaterialInstanceDynamic* Basalte = Roche(FLinearColor(0.016f, 0.015f, 0.016f), 0.f, 0.9f, 0.f, TEXT("rock_face_03"));        // flancs : basalte noir, lueur seulement au pied
	UMaterialInstanceDynamic* BasalteChaud = Roche(FLinearColor(0.016f, 0.014f, 0.014f), 1.4f, 0.85f, 0.f, TEXT("rock_face_03"));
	Basalte->SetScalarParameterValue(TEXT("Lueur"), 0.145f); BasalteChaud->SetScalarParameterValue(TEXT("Lueur"), 0.25f);
	// Le noyau chauffe les fragments, dont la surface reste charbonnée.
	// Leur petite taille les rendait blancs au contact des lumières de lave.
	HabitPied=BouleFeu(.079f,FLinearColor(.83f,.39f,.27f));
	HabitDessus = Roche(FLinearColor(0.076f, 0.098f, 0.115f), 0.f, 0.94f, 0.f, TEXT("rock_face_03"), 0.7f, 0.6f); if (UMaterialInstanceDynamic* Dd = Cast<UMaterialInstanceDynamic>(HabitDessus)) Dd->SetScalarParameterValue(TEXT("Lueur"), 0.f);                         // dessus poli par les pas, mat, distinct des flancs
	if (MatFeu) { UMaterialInstanceDynamic* F = UMaterialInstanceDynamic::Create(MatFeu, this); F->SetVectorParameterValue(TEXT("Couleur"), FLinearColor(1.f, 0.28f, 0.03f)); F->SetScalarParameterValue(TEXT("Intensite"), 6.f); HabitFente = F; }
	UMaterialInstanceDynamic* Paroi = Roche(FLinearColor(0.195f, 0.072f, 0.033f), 0.f, 0.9f, 0.f, TEXT("rock_face_03"), 0.8f, 0.135f);
	UMaterialInstanceDynamic* Or = Roche(FLinearColor(0.95f, 0.62f, 0.2f), 0.f, 0.42f, 0.5f, TEXT("rock_face_03"), 1.f, 0.8f);
	UMaterialInstanceDynamic* Laque = Roche(FLinearColor(0.42f, 0.03f, 0.018f), 0.f, 0.38f, 0.f, TEXT("wood_trunk_wall"), 0.9f, 0.6f);
	UMaterialInstanceDynamic* Noir = Roche(FLinearColor(0.05f, 0.045f, 0.045f), 0.f, 0.5f, 0.f, TEXT("roof_planks"), 0.9f, 0.6f);

	// ---- plateformes : orgues de basalte autour de la collision simple
	for (int32 i = 0; i < Plats.Num(); i++)
	{
		FPlat& P = Plats[i]; const FVector Sc = P.C->GetRelativeScale3D(); const bool bRond = P.C->GetStaticMesh() == Cylindre;
		if (FMath::Abs(P.V) > D_LARG) { P.C->SetMaterial(0, Paroi); continue; }                 // parois de la cuve
		if(P.Genre==1)
		{
			// Dalles d'or mobiles. La table dorée indique la prise ; le coffre
			// en retrait et ses ferrures suivent la collision sans la modifier.
			P.C->SetMaterial(0,Or);
			auto Garniture = [&](UMaterialInterface* Matiere)
			{
				auto* LotDalle=NewObject<UInstancedStaticMeshComponent>(this);
				LotDalle->SetMobility(EComponentMobility::Movable);
				LotDalle->SetupAttachment(P.C);
				LotDalle->SetStaticMesh(Cube);
				LotDalle->SetMaterial(0,Matiere);
				LotDalle->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				LotDalle->SetCastShadow(false);
				LotDalle->bAffectDistanceFieldLighting=false;
				LotDalle->RegisterComponent();
				return LotDalle;
			};
			auto* Coffre=Garniture(Noir);
			auto* Agrafes=Garniture(Or);
			auto Pose = [&](UInstancedStaticMeshComponent* LotDalle,FVector Centre,FVector Dimensions)
			{
				// La maille de collision parente est déjà à l'échelle de la dalle.
				LotDalle->AddInstance(FTransform(FQuat::Identity,Centre*100./Sc,Dimensions/Sc));
			};
			Pose(Coffre,FVector(0,0,-.03),FVector(Sc.X+.053,Sc.Y+.053,Sc.Z*.67));
			Pose(Coffre,FVector(0,0,-Sc.Z*.5-.058),FVector(Sc.X-.29,Sc.Y-.29,.137));
			for(int32 Cote : {-1,1})
			{
				for(int32 J=-2;J<=2;++J)
				{
					const float L=J*.97f;
					const float Bande=J==0 ? .32f : .114f;
					Pose(Agrafes,FVector(Cote*(Sc.X*.5+.035),L,-.03),FVector(.048,Bande,Sc.Z*.72));
					Pose(Agrafes,FVector(L,Cote*(Sc.Y*.5+.035),-.03),FVector(Bande,.048,Sc.Z*.72));
				}
				Pose(Agrafes,FVector(0,Cote*1.6,-Sc.Z*.5-.133),FVector(Sc.X-.43,.097,.047));
			}
			continue;
		}
		if (!bRond && P.Haut < 1.f && i != iDepart && i != iArrivee) { P.C->SetMaterial(0, Basalte); continue; } // marches des escaliers
		const bool bGrand = i == iDepart || i == iArrivee;
		Habiller(P, bRond, Sc.X * 0.5f, Sc.Y * 0.5f, bGrand ? 0.95f : 0.55f, P.Genre == 2 ? BasalteChaud : Basalte, 1000 + i * 17);
	}
	// les pastilles de braise des marches et autres pieces simples gardent leur matiere

	// ---- rochers : bord de cuve irregulier, eboulis dans la lave, coulees figees dehors
	if (UStaticMesh* Bloc = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/Modeles/boulder_01/boulder_01/StaticMeshes/boulder_01.boulder_01")))
	{
		const FVector Ext = Bloc->GetBounds().BoxExtent * 2.f; const float K = 100.f / FMath::Max3(Ext.X, Ext.Y, Ext.Z);
		auto Ism = [&](UMaterialInterface* Mat) { UInstancedStaticMeshComponent* C = NewObject<UInstancedStaticMeshComponent>(this); C->SetMobility(EComponentMobility::Movable); C->SetStaticMesh(Bloc); C->SetupAttachment(RootComponent); C->RegisterComponent();
			C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->bAffectDistanceFieldLighting = false; C->SetMaterial(0, Mat); return C; };
		// dehors, le sol est plus bas que la lave : pas de degrade incandescent (LaveZ tres bas), seulement des fissures pour les coulees chaudes
		UMaterialInstanceDynamic* Sec = Roche(FLinearColor(0.29f, 0.074f, 0.031f), 0.f, 0.9f, 0.f, TEXT("rock_wall_08"), 0.8f, 0.25f); Roches.Remove(Sec); Sec->SetScalarParameterValue(TEXT("LaveZ"), -1e7f);
		UMaterialInstanceDynamic* SecChaud = Roche(FLinearColor(0.18f, 0.039f, 0.023f), 0.7f, 0.8f, 0.f, TEXT("rock_face_03")); Roches.Remove(SecChaud); SecChaud->SetScalarParameterValue(TEXT("LaveZ"), -1e7f);
		UInstancedStaticMeshComponent* Rocs = Ism(Paroi), *Chauds = Ism(SecChaud), *Coulees = Ism(Sec), *Dehors = Ism(Sec);
		FRandomStream R(3451);
		auto Poser = [&](UInstancedStaticMeshComponent* C, float U, float V, float Z, const FVector& TailleM) {
			C->AddInstance(FTransform(FRotator(R.FRandRange(-12.f, 12.f), R.FRand() * 360.f, R.FRandRange(-12.f, 12.f)), FVector(U, -V, Z) * 100.f, TailleM * K)); };
		for (float U = -6.f; U < D_LEN - 1.f; U += 1.6f + R.FRand() * 0.8f) for (int32 c = -1; c <= 1; c += 2)
		{
			const float L = 2.2f + R.FRand() * 2.6f, Hh = 1.4f + R.FRand() * 2.4f;
			Poser(Rocs, U, c * (D_LARG + 1.2f + R.FRand() * 1.6f), FMath::Max(0.3f, SolH(U, c * (D_LARG + 2.f))) + Hh * 0.18f, FVector(L, L * (0.7f + R.FRand() * 0.5f), Hh));
			if (U > 5.f && U < D_LEN - 13.f && R.FRand() < 0.55f) { const float l = 0.7f + R.FRand() * 1.3f; Poser(R.FRand() < 0.3f ? Chauds : Rocs, U + R.FRand(), c * (D_LARG - 0.4f - R.FRand() * 0.9f), -0.15f, FVector(l, l, l * 0.7f)); }
			if (R.FRand() < 0.45f) { const float Vv = c * (D_LARG + 4.5f + R.FRand() * 9.f), l = 2.f + R.FRand() * 4.f; Poser(R.FRand() < 0.12f ? Chauds : Coulees, U, Vv, SolH(U, Vv) + 0.1f, FVector(l, l * 0.6f, 0.35f + R.FRand() * 0.3f)); }
			if (R.FRand() < 0.25f) { const float Vv = c * (D_LARG + 3.f + R.FRand() * 5.f), l = 1.f + R.FRand() * 1.8f; Poser(Dehors, U, Vv, SolH(U, Vv) + l * 0.25f, FVector(l, l, l * 0.8f)); }
		}
		// Les deux rives ne culminent pas au même endroit. Réutiliser le lot
		// de roches sèches, en laissant les escaliers et le gué dégagés.
		for (int32 Cote : {-1, 1})
		{
			for (float U = -12.f; U < D_LEN + 15.f; U += R.FRandRange(4.f,8.f))
			{
				const float V = Cote * (D_LARG + R.FRandRange(14.f,24.f));
				const float Crete = 0.5f + 0.5f * FMath::Sin(U * 0.081f + Cote * 1.7f);
				const float H = (8.f + Crete * 26.f) * R.FRandRange(0.7f,1.24f);
				const float Base = SolH(U,V);
				const FVector Echelle = FVector(19.f, 17.f, H * 2.f) * K;
				const FRotator Rot(R.FRandRange(-9.f,9.f),R.FRandRange(-180.f,180.f),Cote*8.f);
				const FVector Centre = FVector(U,-V, Base + H*0.12f) * 100.f;
				Dehors->AddInstance(FTransform(Rot,Centre-Rot.RotateVector(Bloc->GetBounds().Origin*Echelle),Echelle));
			}
		}
	}

	// Ancienne fonderie. Les pièces décoratives sont regroupées par matériau.
	// Le tablier et les arcs laissent libre la trajectoire des trois sauts.
	auto Lot = [&](UStaticMesh* Mesh, UMaterialInterface* Mat)
	{
		auto* Inst = NewObject<UInstancedStaticMeshComponent>(this);
		Inst->SetupAttachment(RootComponent);
		Inst->SetMobility(EComponentMobility::Movable);
		Inst->SetStaticMesh(Mesh);
		Inst->SetMaterial(0,Mat);
		Inst->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Inst->bAffectDistanceFieldLighting = false;
		Inst->RegisterComponent();
		return Inst;
	};
	auto* Mur = Lot(Cube,Paroi);
	// L'argile plus sombre des piles contraste avec les pigments d'os et d'ocre.
	auto* Piles = Lot(Cube,Roche(FLinearColor(.118f,.042f,.024f),0.f,.94f,0.f,TEXT("rock_face_03"),.72f,.151f));
	auto* Fer = Lot(Cube,Noir);
	auto* Cuivre = Lot(Cube,Or);
	// Les rivets et les filets d'or sont plaqués sur les structures.
	// Leur silhouette n'a pas à marquer les pages d'ombre des arcs.
	auto* Incrustations = Lot(Cube,Or);
	Incrustations->SetCastShadow(false);
	auto* Volcan = Lot(Cylindre,Basalte);
	auto* Filon = Lot(Cube,FeuA(0.38f,FLinearColor(1.f,.29f,.07f)));
	Filon->SetCastShadow(false);
	auto BlocForge = [&](UInstancedStaticMeshComponent* C, FVector Centre, FVector Taille, FRotator Ang = FRotator::ZeroRotator)
	{
		if(C==Cuivre && Taille.GetMin()<=.24) C=Incrustations;
		C->AddInstance(FTransform(Ang,Centre*100.f,Taille));
	};
	auto Barre = [&](UInstancedStaticMeshComponent* C, FVector A, FVector B, float Ep, float Prof)
	{
		BlocForge(C,(A+B)*.5,FVector((B-A).Size()+.035f,Ep,Prof),FRotationMatrix::MakeFromX(B-A).Rotator());
	};
	// Trainées de basalte refroidi. La croûte est mate et noircie,
	// ses lèvres minces découvrent seules le rouge de la lave sous la houle.
	{
		auto* Croute = NewObject<UProceduralMeshComponent>(this);
		Croute->SetupAttachment(RootComponent);
		Croute->SetMobility(EComponentMobility::Movable);
		Croute->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Croute->SetCastShadow(false);
		Croute->bAffectDistanceFieldLighting=false;
		Croute->RegisterComponent();
		struct FPeauZima
		{
			TArray<FVector> Sommets, Normales;
			TArray<int32> Indices;
			void Facette(FVector A,FVector B,FVector C)
			{
				const int32 N=Sommets.Num();
				const FVector Normale=FVector::CrossProduct(B-A,C-A).GetSafeNormal();
				Sommets.Append({A*100.f,B*100.f,C*100.f});
				Normales.Append({Normale,Normale,Normale});
				Indices.Append({N,N+2,N+1});
			}
		};
		FPeauZima Bas, Haut, PeauFroide;
		FRandomStream Scorie(345313);
		for(int32 I=0; I<350; ++I)
		{
			const float X=Scorie.FRandRange(7.f,D_LEN-15.f);
			const float Y=Scorie.FRandRange(-17.5f,17.5f);
			if(FMath::Square(X-D_TOUR_U)+Y*Y<18.f*18.f) continue;
			const float Angle=1.6f*FMath::Sin(X*.38f+Y*.16f);
			const FVector Axe(FMath::Cos(Angle),FMath::Sin(Angle),0);
			const FVector Travers(-Axe.Y,Axe.X,0);
			const float Largeur=Scorie.FRandRange(.44f,1.74f);
			const float Aspect=Scorie.FRandRange(.29f,.70f);
			for(int32 J=-1; J<=1; ++J)
			{
				const float Echelle=J==0 ? 1.f : Scorie.FRandRange(.18f,.68f);
				const FVector Pied=FVector(X,Y,0)+Travers*(J*.76f*Largeur*Aspect)+Axe*Scorie.FRandRange(-.24f,.24f);
				// Écailles étirées, déchirées à contre-courant. L'une des
				// lèvres replonge toujours dans la lave, sans cerne complet.
				constexpr int32 Points=17;
				FVector Bord[Points], Crete[Points];
				const float PhaseEcaille=Scorie.FRandRange(-PI,PI);
				for(int32 K=0;K<Points;++K)
				{
					const float A=(K+Scorie.FRandRange(-.19f,.19f))*(2.f*PI/Points);
					const float Rupture=FMath::Max(0.f,FMath::Cos(3.f*A+PhaseEcaille));
					const float Plongee=FMath::Sin(A+PhaseEcaille);
					const float Etendue=Largeur*Echelle*Scorie.FRandRange(.81f,1.24f)*(1.f-.37f*Rupture*Rupture);
					const FVector Rayon=(Axe*FMath::Cos(A)+Travers*(Aspect*FMath::Sin(A)))*Etendue;
					Bord[K]=Pied+Rayon-FVector(0,0,.097);
					Crete[K]=Pied+Rayon*Scorie.FRandRange(.75f,.968f)+FVector(0,0,.008f+.051f*Plongee-.024f*Rupture);
				}
				const FVector Pointe=Pied+FVector(0,0,.019f+Echelle*.042f);
				FPeauZima& Plaque=(I+J)%3==0 ? PeauFroide : Haut;
				for(int32 K=0;K<Points;++K)
				{
					const int32 S=(K+1)%Points;
					Plaque.Facette(Pointe,Crete[K],Crete[S]);
					FPeauZima& Tranche=Crete[K].Z>.032 ? Bas : Haut;
					Tranche.Facette(Crete[K],Bord[K],Bord[S]);
					Tranche.Facette(Crete[K],Bord[S],Crete[S]);
				}
			}
		}
		// Laves cordées du gué. En se refroidissant, la peau se froisse
		// en arcs parallèles. Les extrémités se perdent sous la houle
		// et une lèvre, côté courant, laisse voir le rouge sous la croûte.
		FRandomStream Courant(345017);
		for(int32 I=0; I<125; ++I)
		{
			const float X=Courant.FRandRange(6.3f,56.f), Y=Courant.FRandRange(-14.f,14.f);
			const float Angle=.73f*FMath::Sin(.34f*X+.46f*Y)+Courant.FRandRange(-.14f,.14f);
			const FVector Axe(FMath::Cos(Angle),FMath::Sin(Angle),0);
			const FVector Travers(-Axe.Y,Axe.X,0);
			const float Longueur=Courant.FRandRange(.45f,1.82f);
			const float Courbe=Courant.FRandRange(.16f,.61f);
			const int32 Plis=Courant.RandRange(2,5);
			for(int32 J=0;J<Plis;++J)
			{
				const float Demi=Longueur*Courant.FRandRange(.61f,1.13f);
				const float Phase=Courant.FRandRange(-.22f,.22f);
				const float Relief=Courant.FRandRange(.016f,.068f);
				const float Largeur=Courant.FRandRange(.046f,.139f);
				FVector Precedent[3];
				for(int32 K=0;K<=10;++K)
				{
					const float U=K*.2f-1.f;
					const float Pli=Courbe*U*U+.034f*FMath::Sin(7.f*U+Phase);
					const FVector Milieu=FVector(X,Y,0)+Axe*(Demi*U+Phase)+Travers*(Pli+J*.19f);
					const float Z=Relief-.104f*U*U;
					const FVector Profil[3]={
						Milieu-Travers*Largeur+FVector(0,0,-.052f),
						Milieu+FVector(0,0,Z),
						Milieu+Travers*(Largeur*.33f)+FVector(0,0,-.055f)};
					if(K>0)
					{
						PeauFroide.Facette(Precedent[0],Profil[0],Profil[1]);
						PeauFroide.Facette(Precedent[0],Profil[1],Precedent[1]);
						FPeauZima& Levre=J%3==0 ? Bas : Haut;
						Levre.Facette(Precedent[1],Profil[1],Profil[2]);
						Levre.Facette(Precedent[1],Profil[2],Precedent[2]);
					}
					for(int32 L=0;L<3;++L) Precedent[L]=Profil[L];
				}
			}
		}
		const auto AjouterPeau=[&](int32 Section,const FPeauZima& Peau,UMaterialInterface* Mat)
		{
			Croute->CreateMeshSection(Section,Peau.Sommets,Peau.Indices,Peau.Normales,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
			Croute->SetMaterial(Section,Mat);
		};
		// Émission maîtrisée indépendamment des projecteurs latéraux.
		AjouterPeau(0,Haut,BouleFeu(.035f,FLinearColor(.91f,.74f,.64f)));
		AjouterPeau(1,Bas,BouleFeu(.134f,FLinearColor(.94f,.39f,.108f)));
		AjouterPeau(2,PeauFroide,BouleFeu(.022f,FLinearColor(.89f,.70f,.76f)));
	}

	// Les trois marches portent un, deux, trois boucliers de cuir.
	// L'umbo solaire reste centré sur chaque pastille du parcours.
	auto* Email = Lot(Cube,Roche(FLinearColor(.016f,.14f,.175f),0.f,.62f,.31f,TEXT("rock_face_03"),.95f,1.2f));
	auto* Cuir = Lot(Cylindre,Roche(FLinearColor(.086f,.028f,.009f),0.f,.88f,0.f,TEXT("wood_trunk_wall"),.96f,1.25f));
	Cuir->SetCastShadow(false);
	for (int32 Etage=0; Etage<3; ++Etage)
	{
		const float Avant = Etage==0 ? 28.4f : (Etage==1 ? 36.4f : 44.5f);
		const float Haut = Etage==0 ? 3.1f : (Etage==1 ? 7.2f : 13.7f);
		const float Largeur = Etage==2 ? 4.8f : 4.16f;
		BlocForge(Fer,{Avant-.006f,0,Haut-.19f},{.24f,Largeur+.16f,.19f});
		BlocForge(Cuivre,{Avant-.14f,0,Haut-.16f},{.055f,Largeur+.21f,.075f});
		// Liseré chaud limité à la largeur utile de la prise.
		BlocForge(Filon,{Avant-.174f,0,Haut-.16f},{.021f,Largeur*.71f,.044f});
		// Trois filets en gradins, avec des rivets sur la traverse.
		for(int32 Bord : {-1,1})
		{
			const float Y=Bord*(Largeur*.5f-.16f);
			BlocForge(Email,{Avant-.012f,Y,Haut-.77f},{.24f,.43f,1.45f});
			for(int32 Cle=0;Cle<3;++Cle)
			{
				const float Z=Haut-.34f-.42f*Cle;
				BlocForge(Cuivre,{Avant-.16f,Y,Z},{.062f,.19f,.19f},FRotator(0,0,45));
			}
			Barre(Cuivre,{Avant-.15f,Y-.23f,Haut-.19f},{Avant-.15f,Y-.23f,Haut-1.48f},.045f,.047f);
			Barre(Cuivre,{Avant-.15f,Y+.23f,Haut-.19f},{Avant-.15f,Y+.23f,Haut-1.48f},.045f,.047f);
		}
		for (int32 K=0; K<=Etage; ++K)
		{
			const FVector O(Avant-.068f,(K-Etage*.5f)*1.1f,Haut-.80f);
			BlocForge(Cuir,O,{1.14f,.93f,.095f},FRotator(90,0,0));
			auto Point = [&](int32 I,float R)
			{
				const float A = I*PI/8.f;
				return O + FVector(-.058f,.46f*R*FMath::Cos(A),.56f*R*FMath::Sin(A));
			};
			for (int32 I=0; I<16; ++I)
			{
				Barre(Filon,Point(I,1.f),Point(I+1,1.f),.047f,.047f);
				Barre(Cuivre,Point(I,.47f),Point(I+1,.47f),.033f,.046f);
				Barre(Cuivre,Point(I,I%2==0?.88f:.54f),Point(I+1,I%2==0?.54f:.88f),.044f,.041f);
			}
		}
	}

	// Zima (conteur_D, RES345) : chaque banc de roche rouge marque
	// une génération de troupeaux. Les lits d'ocre reculent par paliers.
	// Les mesas restent hors du lac et de ses deux escaliers.
	{
		auto* Falaise = NewObject<UProceduralMeshComponent>(this);
		Falaise->SetupAttachment(RootComponent);
		Falaise->SetMobility(EComponentMobility::Movable);
		Falaise->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Falaise->bAffectDistanceFieldLighting = false;
		Falaise->RegisterComponent();
		struct FBancZima { TArray<FVector> Points, Normales; TArray<int32> Faces; };
		FBancZima Bancs[3];
		FRandomStream Vent(134504);
		auto Mesa = [&](float X,float Y,float RayonX,float RayonY,float Hauteur)
		{
			// Chaque banc garde sa ligne d'assise. Les chenaux verticaux
			// recreusent les mêmes failles dans les couches plus tendres.
			constexpr int32 N=96;
			const float Azimut=Vent.FRandRange(-.14f,.14f);
			const float Pente=Vent.FRandRange(-.084f,.084f);
			const float Niveaux[]={0.f,.04f,.093f,.14f,.24f,.27f,.35f,.39f,.43f,.47f,.51f,.58f,.67f,.73f,.755f,.78f,.86f,.89f,.94f,.963f,1.f};
			const int32 Couleur[]={0,2,0,1,0,2,0,1,2,0,1,2,0,0,2,1,0,2,0,1,0};
			static_assert(UE_ARRAY_COUNT(Niveaux)==UE_ARRAY_COUNT(Couleur));
			constexpr int32 NbLits=UE_ARRAY_COUNT(Niveaux);
			FVector Contour[N];
			float Stries[N], Fracture[N], Depot[N], Usure[N];
			for(int32 J=0;J<N;++J)
			{
				const float A=Azimut+2.f*PI*J/N;
				const float U=RayonX*FMath::Cos(A), V=RayonY*FMath::Sin(A);
				const FVector2D P(X+U,Y+V);
				const float Relief=FMath::PerlinNoise2D(P*.134);
				const float Sillon=FMath::PerlinNoise2D(P*.31);
				const float Rainure=1.f-FMath::Min(1.f,4.5f*FMath::Abs(Sillon+.12f));
				Usure[J]=FMath::Square(Rainure);
				Contour[J]=FVector(U,V,0)*(1.f+.19f*Relief+.043f*Sillon-.048f*Usure[J]);
				Stries[J]=.58f*FMath::PerlinNoise2D(P*.21)+.16f*FMath::PerlinNoise2D(P*.74);
				Fracture[J]=.48f*FMath::PerlinNoise2D(P*.075)+.14f*Sillon-.59f*Usure[J];
				Depot[J]=.79f*FMath::PerlinNoise2D(P*.095)+V*Pente;
			}

			// Intercaler talon, flanc et lèvre à chaque changement de couche.
			// Les anneaux d'assise sont partagés, sans fissure entre deux tons.
			TArray<FVector> Grille;
			TArray<int32> Nuances;
			Grille.Reserve((NbLits*3+4)*N);
			for(int32 J=0;J<N;++J) Grille.Add(FVector(X,Y,-14.f)+Contour[J]);
			for(int32 Lit=0;Lit<NbLits;++Lit)
			{
				const float Debut=Lit==0 ? -.3f : Niveaux[Lit-1];
				const float Fin=Niveaux[Lit];
				const float Tendre=Couleur[Lit]==2 ? .049f : (Couleur[Lit]==1 ? -.009f : .014f);
				for(float Pas : {.17f,.77f,1.f})
				{
					const float F=FMath::Lerp(Debut,Fin,Pas);
					const float Z=F*Hauteur;
					Nuances.Add(Couleur[Lit]);
					for(int32 J=0;J<N;++J)
					{
						const FVector2D P(X+Contour[J].X,Y+Contour[J].Y);
						const float Grumeau=FMath::PerlinNoise2D(P*.53+FVector2D(.85*Z,-.52*Z));
						const float Veine=FMath::PerlinNoise2D(P*.18+FVector2D(.132*Z,.087*Z));
						const float Joint=Pas==1.f ? .016f+.012f*FMath::Abs(Grumeau) : 0.f;
						const float Profil=1.f-.365f*F-.045f*FMath::Sin(14.f*F+.037f*X)
							-Tendre*(.63f+.84f*Veine+.49f*Usure[J])-Joint
							+.032f*Grumeau+.057f*Veine-.043f*Usure[J];
						const float Patine=Depot[J]+Stries[J]+.82f*Veine+.063f*Grumeau+
							Fracture[J]*(.38f+F*F*1.45f);
						FVector Q=FVector(X,Y,Z+Patine)+Contour[J]*Profil;
						// Les faces peintes des piles et le débouché des becs
						// restent en avant du grès, même aux pieds des saillies.
						if(X<170.f) Q.Y=FMath::Sign(Y)*FMath::Max(25.85,FMath::Abs(Q.Y));
						Grille.Add(Q);
					}
				}
			}
			// Le vent a émoussé le bord du plateau avant de dégager la roche.
			const int32 Crete=Grille.Num()-N;
			const FVector Pivot(X,Y,Hauteur+.58f);
			for(float R : {.94f,.77f,.39f})
			{
				Nuances.Add(R>.9f ? 0 : 1);
				for(int32 J=0;J<N;++J)
				{
					const FVector P=Grille[Crete+J];
					const float Replat=R>.9f ? .28f : .49f;
					Grille.Add(FMath::Lerp(Pivot,P,R)+FVector(0,0,R*(Replat+.18f*Stries[J])));
				}
			}
			const int32 Lignes=Nuances.Num();
			TArray<FVector> Lissage;
			Lissage.SetNumUninitialized(Grille.Num());
			for(int32 Ligne=0;Ligne<=Lignes;++Ligne)
				for(int32 J=0;J<N;++J)
				{
					const FVector Bord=Grille[Ligne*N+(J+1)%N]-Grille[Ligne*N+(J+N-1)%N];
					const FVector Haut=Grille[FMath::Min(Lignes,Ligne+1)*N+J]-Grille[FMath::Max(0,Ligne-1)*N+J];
					Lissage[Ligne*N+J]=FVector::CrossProduct(Bord,Haut).GetSafeNormal();
				}
			for(int32 Ligne=0;Ligne<Lignes;++Ligne)
			{
				FBancZima& Banc=Bancs[Nuances[Ligne]];
				const int32 Offset=Banc.Points.Num();
				for(int32 J=0;J<N;++J)
				{
					const int32 I=Ligne*N+J;
					Banc.Points.Append({Grille[I]*100.f,Grille[I+N]*100.f});
					Banc.Normales.Append({Lissage[I],Lissage[I+N]});
					const int32 A=Offset+2*J, B=Offset+2*((J+1)%N);
					Banc.Faces.Append({A,B+1,B,A,A+1,B+1});
				}
			}
			for(int32 J=0;J<N;++J)
			{
				const int32 I=Bancs[1].Points.Num();
				Bancs[1].Points.Append({Pivot*100.f,Grille[Lignes*N+J]*100.f,Grille[Lignes*N+(J+1)%N]*100.f});
				Bancs[1].Normales.Append({FVector::UpVector,FVector::UpVector,FVector::UpVector});
				Bancs[1].Faces.Append({I,I+2,I+1});
			}
		};
		for (int32 Signe : {-1,1})
		{
			for (int32 I=0; I<7; ++I)
				Mesa(4+I*26.f,Signe*Vent.FRandRange(39.f,49.f),Vent.FRandRange(16.f,24.f),14.f,Vent.FRandRange(21.f,44.f));
			Mesa(185.f,32.f*Signe,18.f,25.f,Signe<0 ? 30.f : 21.f);
		}
		Mesa(209.f,-10.f,16.f,29.f,13.f);
		const FLinearColor Ocres[] = {{.304f,.078f,.035f},{.433f,.141f,.051f},{.201f,.047f,.023f}};
		for (int32 I=0; I<3; ++I)
		{
			const FBancZima& B = Bancs[I];
			Falaise->CreateMeshSection(I,B.Points,B.Faces,B.Normales,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
			auto* Gres = Roche(Ocres[I],0.f,.93f,0.f,TEXT("rock_face_03"),.84f,.133f+.023f*I);
			Gres->SetScalarParameterValue(TEXT("Lueur"),0.f);
			Falaise->SetMaterial(I,Gres);
		}
	}

	// Écume à la rencontre du lac. Les bulles affleurent à différentes
	// hauteurs, les petites gerbes partagent les instances des braises.
	auto* Ecume=Lot(Boule,BouleFeu(.385f,FLinearColor(1.f,.332f,.105f)));
	Ecume->SetCastShadow(false);
	FRandomStream Remous(392305);
	// Deux aqueducs en pierre, un à demi effondré. Rochers aux pieds des piles.
	for (int32 Signe : {-1,1})
	{
		const float Y = Signe*23.9f;
		const float H = Signe<0 ? 10.f : 14.f;
		for (int32 I=0; I<8; ++I)
		{
			const float X = 14.f+I*17.f;
			const bool Ruine = Signe<0 && (I==3 || I==4);
			const float Sommet = Ruine ? 5.f : H+8.f;
			BlocForge(Piles,{X,Y,(Sommet-9.f)/2},{4.6f,4.7f,Sommet+9.f});
			for (float Z : {1.2f,Sommet-1.f,Sommet})
				BlocForge(Fer,{X,Y,Z},{5.3f,5.4f,.56f});
			for (float Z : {1.59f,2.25f})
				BlocForge(Cuivre,{X,Y,Z},{5.15f,5.11f,.107f});
			BlocForge(Email,{X,Y,1.92f},{5.04f,5.03f,.58f});
			for (int32 J=-4; J<=4; ++J)
				BlocForge(Cuivre,{X+J*.53f,Y-Signe*2.54f,1.92f},{.23f,.101f,.23f},FRotator(45,0,0));
			if (Ruine) continue;
			BlocForge(Volcan,{X,Y,Sommet+2.f},{3.1f,3.1f,4.f});
			BlocForge(Cuivre,{X,Y,Sommet+3.7f},{3.1f,3.1f,.22f});
			BlocForge(Fer,{X,Y,Sommet+4.3f},{3.4f,3.4f,.9f});
			// Coulées suspendues à des gargouilles de bronze.
			if ((I+Signe)%3==0 || I==1)
			{
				// Une tête de bétail en bronze au débouché de chaque rigole.
				// Les cornes reprennent le profil de la frise des bouviers.
				auto Tete = [&](float Decalage,float Avance,float Altitude)
				{
					return FVector(X+Decalage,Y-Signe*Avance,H+Altitude);
				};
				BlocForge(Fer,Tete(0,3.74f,0),{2.45f,3.54f,1.31f});
				BlocForge(Cuivre,Tete(0,4.51f,-.49f),{2.58f,2.35f,.13f});
				BlocForge(Email,Tete(0,4.89f,1.04f),{2.32f,1.71f,1.12f});
				BlocForge(Cuivre,Tete(0,5.86f,-.34f),{2.17f,.89f,.38f});
				BlocForge(Volcan,Tete(0,6.04f,.41f),{1.87f,.88f,1.07f});
				BlocForge(Cuivre,Tete(0,6.04f,.79f),{1.93f,.92f,.24f});
				for (int32 Cote : {-1,1})
				{
					const float B=Cote;
					Barre(Cuivre,Tete(.09f*B,5.79f,1.1f),Tete(1.43f*B,5.78f,1.69f),.28f,.25f);
					Barre(Fer,Tete(.64f*B,6.02f,.35f),Tete(1.53f*B,5.13f,1.34f),.66f,.69f);
					Barre(Cuivre,Tete(.59f*B,6.11f,.61f),Tete(1.35f*B,5.53f,1.17f),.15f,.14f);
					BlocForge(Filon,Tete(.94f*B,5.93f,1.23f),{.32f,.19f,.164f},FRotator(18.f*B,0,0));
					Barre(Email,Tete(1.16f*B,4.83f,1.26f),Tete(2.25f*B,4.17f,1.01f),.42f,.33f);
					Barre(Cuivre,Tete(1.08f*B,4.84f,1.38f),Tete(2.24f*B,4.23f,1.17f),.1f,.11f);
					// Consoles en éventail contre la pile.
					Barre(Fer,Tete(.87f*B,2.15f,-2.48f),Tete(.87f*B,4.93f,-.49f),.38f,.38f);
					Barre(Cuivre,Tete(.87f*B,2.15f,-2.87f),Tete(.87f*B,4.93f,-.88f),.085f,.085f);
					for (int32 K=0;K<9;++K)
					{
						auto Corne = [&](float Q)
						{
							return Tete(B*(1.02f+1.89f*FMath::Sin(1.66f*Q)),4.94f-.65f*Q+.82f*Q*Q,
								1.49f+.53f*Q+2.23f*Q*Q);
						};
						const float R=.55f-.059f*K;
						Barre(K==1 ? Email : Cuivre,Corne(K/9.f),Corne((K+1)/9.f),R,R);
					}
					// Fonte refroidie sur les lèvres, retombant en crochets.
					for(int32 K=0;K<4;++K)
					{
						const float Av=5.33f+.21f*K;
						const float Lg=.33f+.41f*FMath::Sin(.7f*I+K*2.28f+.7f*Cote);
						Barre(Fer,Tete(B,Av,-.31f),Tete(B,Av,-.66f-Lg),.141f,.131f);
					}
				}
				// Un mufle percé laisse passer les cinq filets.
				BlocForge(Fer,Tete(0,6.29f,.17f),{1.79f,.29f,.67f});
				for(int32 Cote : {-1,1})
					BlocForge(Cuivre,Tete(.85f*Cote,6.41f,.02f),{.195f,.24f,.87f});
				// Cinq filets de fonte, sans couvercles intermédiaires. Les anneaux
				// successifs partagent leurs sommets. Le rayon se resserre à mesure
				// que le jet accélère. Les deux filets externes se détachent du coeur.
				TArray<FVector> Filets, NormalesJets;
				TArray<int32> FacesJets;
				constexpr int32 SectionsJet=31, FacettesJet=9;
				for (int32 J=-2;J<=2;++J)
				{
					const float Dec=J*.233f;
					const float PhaseJet=1.71f*J+.67f*I+Signe;
					const float Portee=2.17f+.17f*FMath::Cos(PhaseJet);
					auto Jet=[&](float Q)
					{
						const float Turbulence=.055f*FMath::Sin(PhaseJet+Q*18.f)*Q*Q;
						return FVector(X+Dec*(1.f+.74f*Q*Q)+Turbulence,
							Y-Signe*(6.23f+Portee*Q+Turbulence*.6f),H+.27f-(H+.56f)*Q*Q);
					};
					for(int32 K=0;K<=SectionsJet;++K)
					{
						const float Q=float(K)/SectionsJet;
						const FVector CentreJet=Jet(Q);
						const FVector Direction=(Jet(Q+.002f)-Jet(Q-.002f)).GetSafeNormal();
						const FVector Travers=FVector::CrossProduct(Direction,FVector::ForwardVector).GetSafeNormal();
						const FVector Largeur=FVector::CrossProduct(Travers,Direction);
						const float RayonJet=(J==0 ? .244f : .205f)*(1.f-.33f*Q)+.014f*FMath::Sin(Q*32.f+PhaseJet);
						const int32 Debut=Filets.Num();
						for(int32 L=0;L<FacettesJet;++L)
						{
							const float A=2.f*PI*L/FacettesJet;
							const FVector N=Largeur*FMath::Cos(A)+Travers*FMath::Sin(A);
							const float Ondulation=.017f*FMath::Sin(2.f*A+Q*14.f+PhaseJet);
							Filets.Add((CentreJet+N*(RayonJet+Ondulation))*100.);
							NormalesJets.Add(N);
							if(K>0)
							{
								const int32 P=Debut+L, S=Debut+(L+1)%FacettesJet;
								FacesJets.Append({P-FacettesJet,P,S-FacettesJet,S-FacettesJet,P,S});
							}
						}
					}
				}
				auto* Cascade=NewObject<UProceduralMeshComponent>(this);
				Cascade->SetupAttachment(RootComponent);
				Cascade->SetMobility(EComponentMobility::Movable);
				Cascade->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				Cascade->SetCastShadow(false);
				Cascade->bAffectDistanceFieldLighting=false;
				Cascade->RegisterComponent();
				Cascade->CreateMeshSection(0,Filets,FacesJets,NormalesJets,TArray<FVector2D>(),TArray<FColor>(),TArray<FProcMeshTangent>(),false);
				// Le shader de feu remonte par défaut. Ici le bruit suit la chute.
				Cascade->SetMaterial(0,FeuA(.53f,FLinearColor(1.f,.36f,.095f),-3.61f));
				const FVector Impact(X,Y-Signe*8.4f,0);
				for(int32 K=0;K<37;++K)
				{
					const float A=K*2.39996f;
					const float R=FMath::Sqrt(Remous.FRand());
					const float D=Remous.FRandRange(.21f,.67f)*(1.f-.49f*R);
					const FVector P=Impact+FVector(1.48f*R*FMath::Cos(A),.98f*R*FMath::Sin(A),Remous.FRandRange(-.065f,.038f));
					BlocForge(Ecume,P,FVector(D*1.38,D,D*Remous.FRandRange(.51f,1.16f)));
				}
			}
			if (I==7 || (Signe<0 && I==2)) continue;
			BlocForge(Mur,{X+8.5f,Y,H+7.f},{17.f,3.6f,1.8f});
			BlocForge(Cuivre,{X+8.5f,Y,H+8.f},{17.f,3.9f,.16f});
			// Tympans en retrait : obturer les jours entre les voussoirs
			// et le tablier en gardant le plein cintre libre.
			for(int32 Cote : {-1,1})
			{
				BlocForge(Piles,{X+8.5f+Cote*5.83f,Y,H+4.96f},{1.18f,3.43f,2.77f});
				BlocForge(Piles,{X+8.5f+Cote*4.38f,Y,H+5.72f},{1.91f,3.46f,1.34f});
			}
			for (int32 J=0; J<17; ++J)
			{
				const float A = PI*(J+.5f)/17.f;
				const bool Cle=J==8;
				const float Portee=Cle ? 4.41f : (J%3==1 ? 4.21f : 4.15f);
				BlocForge(Cle || J%3==1 ? Piles : Mur,{X+8.5f+6.7f*FMath::Cos(A),Y,H+6.7f*FMath::Sin(A)},
					{1.32f,Portee,Cle ? 1.89f : 1.62f},FRotator(FMath::RadiansToDegrees(A)-90.f,0,0));
			}
		}
	}
	// Roues solaires sur les deux rives. Le centre dégagé cadre la montée.
	// Les rayons en bronze ancien se détachent de la pierre sans la
	// brillance de l'or neuf des boucliers. Seuls les rivets restent polis.
	auto* BronzeUse = Lot(Cube,Roche(FLinearColor(.235f,.101f,.035f),0.f,.74f,.29f,TEXT("rock_face_03"),.66f,1.05f));
	BronzeUse->SetCastShadow(false);
	for (int32 Signe : {-1,1})
	{
		const FVector O(45.4f,13.82f*Signe,11.46f);
		auto R = [&](int32 I,float Rayon)
		{
			const float A=PI*I/20.f;
			return O+FVector(0,Rayon*FMath::Cos(A),Rayon*FMath::Sin(A));
		};
		for (int32 I=0; I<40; ++I)
		{
			Barre(Fer,R(I,7.f),R(I+1,7.f),.73f,.65f);
			Barre(Email,R(I,6.76f)-FVector(.38f,0,0),R(I+1,6.76f)-FVector(.38f,0,0),.32f,.35f);
			if(I%2==0)
				BlocForge(Cuivre,R(I,6.79f)-FVector(.62f,0,0),{.18f,.23f,.23f},FRotator(0,0,45.f+9.f*I));
			Barre(BronzeUse,R(I,6.47f),R(I+1,6.47f),.2f,.24f);
			Barre(Fer,R(I,2.77f),R(I+1,2.77f),.29f,.34f);
			Barre(BronzeUse,R(I,2.55f),R(I+1,2.55f),.19f,.19f);
			if (I%2==0) Barre(BronzeUse,R(I,I%4 ? 3.f : 6.5f),R(I+2,I%4 ? 6.5f : 3.f),.29f,.27f);
		}
		for (int32 C : {-1,1})
		{
			BlocForge(Volcan,O+FVector(0,C*4.3f,-10.5f),{2.2f,2.2f,12.f});
			BlocForge(Cuivre,O+FVector(0,C*4.3f,-5.3f),{2.4f,2.4f,.33f});
		}
	}

	// ---- portique du depart : poteaux ronds sur socles, linteau courbe, lanternes
	for (float V : { -4.f, 4.f })
	{
		Forme(Cube, FVector(5.f, V, 1.55f), FVector(1.7f, 1.7f, 0.7f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Basalte);
		Forme(Cylindre, FVector(5.f, V, 1.9f + 3.f), FVector(0.95f, 0.95f, 6.f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Laque);
		Forme(Cylindre, FVector(5.f, V, 2.05f), FVector(1.15f, 1.15f, 0.3f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Noir);
	}
	Forme(Cube, FVector(5.f, 0.f, 6.55f), FVector(0.65f, 10.6f, 0.55f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Laque);       // nuki
	Forme(Cube, FVector(5.f, 0.f, 7.15f), FVector(0.4f, 1.3f, 0.75f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Or);            // plaque
	{
		const int32 Ns = 15; const float Demi = 6.8f;
		auto Zc = [&](float V) { return 7.75f + 0.95f * FMath::Pow(FMath::Abs(V) / Demi, 2.6f); };
		for (int32 s = 0; s < Ns; s++)
		{
			const float V0 = -Demi + 2.f * Demi * s / Ns, V1 = -Demi + 2.f * Demi * (s + 1) / Ns, Vm = (V0 + V1) * 0.5f;
			const FVector Dir(0.f, -(V1 - V0), Zc(V1) - Zc(V0)); const FRotator Ro = FRotationMatrix::MakeFromY(Dir).Rotator(); const float Lg = Dir.Size() * 1.06f;
			Forme(Cube, FVector(5.f, Vm, (Zc(V0) + Zc(V1)) * 0.5f), FVector(0.9f, Lg, 0.5f), FLinearColor::Black, 0.f, false)->SetRelativeRotation(Ro);
			Pieces.Last()->SetMaterial(0, Laque);
			Forme(Cube, FVector(5.f, Vm, (Zc(V0) + Zc(V1)) * 0.5f + 0.33f), FVector(1.12f, Lg, 0.2f), FLinearColor::Black, 0.f, false)->SetRelativeRotation(Ro);
			Pieces.Last()->SetMaterial(0, Noir);
		}
	}
	{
		UStaticMesh* Lan[3] = { LoadObject<UStaticMesh>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/Modeles/wooden_lantern_01/wooden_lantern_01/StaticMeshes/wooden_lantern_01.wooden_lantern_01")),
			LoadObject<UStaticMesh>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/Modeles/wooden_lantern_01/wooden_lantern_01/StaticMeshes/wooden_lantern_01_door.wooden_lantern_01_door")),
			LoadObject<UStaticMesh>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/Modeles/wooden_lantern_01/wooden_lantern_01/StaticMeshes/wooden_lantern_01_handle.wooden_lantern_01_handle")) };
		const float Kl = Lan[0] ? 70.f / FMath::Max(1.f, Lan[0]->GetBounds().BoxExtent.Z * 2.f) : 1.f;
		for (float V : { -2.4f, 2.4f })
		{
			for (UStaticMesh* Ms : Lan) if (Ms && Lan[0]) { UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this); C->SetMobility(EComponentMobility::Movable); C->SetStaticMesh(Ms); C->SetupAttachment(RootComponent); C->RegisterComponent();
				C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetRelativeLocation(FVector(5.f, -V, 5.55f) * 100.f - FVector(0, 0, Lan[0]->GetBounds().Origin.Z * Kl)); C->SetRelativeScale3D(FVector(Kl)); Pieces.Add(C); }
			UStaticMeshComponent* G = Forme(Boule, FVector(5.f, V, 5.55f), FVector(0.16f, 0.16f, 0.25f), FLinearColor(.86f, 0.32f, 0.06f), .38f, false); G->SetCastShadow(false);
			LumFeux.Add(Lumiere(FVector(5.f, V, 5.0f), 0.85f, FLinearColor(1.f, 0.62f, 0.32f), 14.f));
			Forme(Cylindre, FVector(5.f, V, 6.25f), FVector(0.03f, 0.03f, 0.3f), FLinearColor(0.05f, 0.04f, 0.03f), 0.f, false);
		}
	}

	FMzEtendards Bannieres;
	for (float V : {-4.f,4.f})
	{
		Bannieres.Ajouter(FVector(4.49f,V,6.62f), FVector::RightVector, 1.18f, FColor(10,35,49));
		for (float H : {2.26f,3.95f,6.77f})
			Forme(Cylindre, FVector(5.f,V,H), FVector(1.04f,1.04f,0.13f), FLinearColor::Black, 0.f, false)->SetMaterial(0,Or);
	}
	Bannieres.Poser(this, LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzCouleur.M_MzCouleur")));

	// ---- braseros de l'arrivee
	for (int32 k = 0; k < 2; k++)
	{
		const float V = k ? 5.f : -5.f, Uc = D_LEN - 9.f;
		Forme(Cylindre, FVector(Uc, V, 2.4f), FVector(1.25f, 1.25f, 4.8f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Basalte);
		Forme(Cylindre, FVector(Uc, V, 0.9f), FVector(1.8f, 1.8f, 1.8f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Basalte);
		Forme(Cylindre, FVector(Uc, V, 4.95f), FVector(1.7f, 1.7f, 0.3f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Or);
		Forme(Boule, FVector(Uc, V, 5.45f), FVector(2.5f, 2.5f, 1.1f), FLinearColor::Black, 0.f, false)->SetMaterial(0, Or);
		UStaticMeshComponent* Br = Forme(Boule, FVector(Uc, V, 5.95f), FVector(2.05f, 2.05f, 0.4f), FLinearColor::Black, 0.f, false); Br->SetMaterial(0, BouleFeu(10.f)); Br->SetCastShadow(false);
		if (Flammes.IsValidIndex(k)) { Flammes[k]->SetRelativeLocation(FVector(Uc, -V, 7.f) * 100.f); Flammes[k]->SetMaterial(0, FeuA(5.f)); }
		for (int32 f = 0; f < 3; f++) { UStaticMeshComponent* Fl = Forme(Cone, FVector(Uc + (f - 1) * 0.45f, V + (f == 1 ? 0.4f : -0.3f), 6.7f), FVector(1.1f, 1.1f, 1.6f), FLinearColor::Black, 0.f, false); Fl->SetMaterial(0, FeuA(4.f, FLinearColor(1.f, 0.8f, 0.6f), 2.8f)); Fl->SetCastShadow(false); FlammesFeu.Add(Fl); }
		LumFeux.Add(Lumiere(FVector(Uc, V, 8.5f), 200.f, FLinearColor(1.f, 0.5f, 0.16f), 22.f));
	}

	// ---- feu : geyser, boules, lettres, etincelles
	if (Geyser) { Geyser->SetMaterial(0, FeuA(4.f, FLinearColor(1.f, 0.7f, 0.5f), 4.f)); Geyser->SetCastShadow(false);
		GeyserCoeur = Forme(Cylindre, FVector(D_TOUR_U, 0.f, -4.f), FVector(1.6f, 1.6f, 1.f), FLinearColor::Black, 0.f, false); GeyserCoeur->SetMaterial(0, BouleFeu(9.f)); GeyserCoeur->SetCastShadow(false); }
	for (UStaticMeshComponent* B : Boules) { B->SetMaterial(0, BouleFeu(9.f)); B->SetCastShadow(false); }
	if (Lettres) Lettres->SetMaterial(0, BouleFeu(5.f, FLinearColor(1.f, 0.85f, 0.65f)));
	if (Etincelles) { Etincelles->SetNumCustomDataFloats(4); Etincelles->SetMaterial(0, MatEtincelle); }

	// ---- la lave eclaire : lumieres sans ombres le long du lac, sur les boules, le geyser
	for (int32 i = 0; i < 8; i++)
	{
		const float U=12.f+i*16.5f;
		LumLave.Add(Lumiere(FVector(U,(i%2) ? 9.f : -9.f,1.6f),218.f,FLinearColor(1.f,.267f,.056f),24.f));
	}
	for (int32 i = 0; i < Boules.Num(); i++) LumBoules.Add(Lumiere(FVector(120.f, 0, 0), 0.f, FLinearColor(1.f, 0.42f, 0.1f), 16.f));
	LumGeyser = Lumiere(FVector(D_TOUR_U, 0.f, 3.f), 0.f, FLinearColor(1.f, 0.4f, 0.1f), 30.f);
	Eclair = Lumiere(FVector(D_LEN, 0.f, 30.f), 0.f, FLinearColor::White, 120.f);

	// ---- braises qui montent, fumees et vapeurs
	{
		Braises = NewObject<UInstancedStaticMeshComponent>(this); Braises->SetMobility(EComponentMobility::Movable); Braises->SetStaticMesh(Boule); Braises->SetupAttachment(RootComponent); Braises->RegisterComponent();
		Braises->SetCollisionEnabled(ECollisionEnabled::NoCollision); Braises->SetCastShadow(false); Braises->SetNumCustomDataFloats(4); Braises->SetMaterial(0, MatEtincelle);
		PBraises.SetNum(320);
		for (int32 i = 0; i < PBraises.Num(); i++) { PBraises[i].Age = FMath::FRand(); PBraises[i].Duree = 0.01f; Braises->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0, 0, -100000.f), FVector(0.01f)));
			Braises->SetCustomDataValue(i, 0, 1.f); Braises->SetCustomDataValue(i, 1, 0.3f + FMath::FRand() * 0.35f); Braises->SetCustomDataValue(i, 2, 0.05f); Braises->SetCustomDataValue(i, 3, 12.f + FMath::FRand() * 24.f); }
		Traine = NewObject<UInstancedStaticMeshComponent>(this); Traine->SetMobility(EComponentMobility::Movable); Traine->SetStaticMesh(Boule); Traine->SetupAttachment(RootComponent); Traine->RegisterComponent();
		Traine->SetCollisionEnabled(ECollisionEnabled::NoCollision); Traine->SetCastShadow(false); Traine->SetMaterial(0, BouleFeu(7.f));
		for (int32 i = 0; i < 2 * 14; i++) Traine->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0, 0, -100000.f), FVector(0.01f)));
		if (MatFumee)
		{
			Fumees = NewObject<UInstancedStaticMeshComponent>(this); Fumees->SetMobility(EComponentMobility::Movable); Fumees->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane")));
			Fumees->SetupAttachment(RootComponent); Fumees->RegisterComponent(); Fumees->SetCollisionEnabled(ECollisionEnabled::NoCollision); Fumees->SetCastShadow(false); Fumees->SetNumCustomDataFloats(2);
			Fumees->SetMaterial(0, MatFumee); Fumees->SetUsingAbsoluteLocation(true); Fumees->SetUsingAbsoluteRotation(true); Fumees->SetUsingAbsoluteScale(true);
			Fumees->SetWorldTransform(FTransform::Identity);
			PFumees.SetNum(44);
			for (int32 i = 0; i < PFumees.Num(); i++) { PFumees[i].Age = FMath::FRand(); PFumees[i].Duree = 0.01f; Fumees->AddInstance(FTransform(FRotator::ZeroRotator, FVector(0, 0, -100000.f), FVector(0.01f)), true); }
		}
	}

	// ---- brume de chaleur : une nappe invisible juste au-dessus de la lave, qui ne fait que deformer ce qu'on voit au travers
	if (UMaterialInterface* Mc = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzChaleur.M_MzChaleur")))
	{
		UStaticMeshComponent* C = NewObject<UStaticMeshComponent>(this); C->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"))); C->SetupAttachment(RootComponent); C->RegisterComponent();
		C->SetCollisionEnabled(ECollisionEnabled::NoCollision); C->SetCastShadow(false); C->bAffectDynamicIndirectLighting = false; C->SetMaterial(0, Mc);
		C->SetRelativeLocation(FVector(D_LEN * 0.5f - 2.f, 0.f, 0.7f) * 100.f); C->SetRelativeScale3D(FVector(D_LEN + 4.f, D_LARG * 2.f, 1.f));
	}
	// ---- ambiance du parcours : post-traitement local, brume rougeoyante basse
	{
		UBoxComponent* B = NewObject<UBoxComponent>(this); B->SetupAttachment(RootComponent); B->RegisterComponent(); B->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		B->SetRelativeLocation(FVector(D_LEN * 0.5f, 0.f, 15.f) * 100.f); B->SetBoxExtent(FVector(D_LEN * 0.5f + 25.f, D_LARG + 25.f, 45.f) * 100.f); B->SetHiddenInGame(true);
		UPostProcessComponent* Pp = NewObject<UPostProcessComponent>(this); Pp->SetupAttachment(B); Pp->RegisterComponent();
		Pp->bUnbound = false; Pp->BlendRadius = 2500.f; Pp->Priority = 5.f; Pp->BlendWeight = 1.f;
		FPostProcessSettings& S = Pp->Settings;
		S.bOverride_BloomIntensity = true; S.BloomIntensity = 0.19f;
		S.bOverride_ColorOffsetShadows=true;
		S.ColorOffsetShadows=FVector4(.012f,.0055f,.005f,0.f);
		S.bOverride_ColorGammaShadows=true;
		S.ColorGammaShadows=FVector4(1.11f,1.04f,1.035f,1.f);
		S.bOverride_AutoExposureBias = true; S.AutoExposureBias = -0.92f;
		S.bOverride_ColorGain = true; S.ColorGain = FVector4(0.97f, 1.f, 1.05f, 1.f);
		S.bOverride_ColorSaturation = true; S.ColorSaturation = FVector4(1.f, 1.f, 1.f, 0.96f);
		S.bOverride_VignetteIntensity = true; S.VignetteIntensity = 0.32f;
		S.bOverride_SceneFringeIntensity = true; S.SceneFringeIntensity = 0.f;
		{
		ULocalFogVolumeComponent* F = NewObject<ULocalFogVolumeComponent>(this); F->SetupAttachment(RootComponent); F->RegisterComponent();
		const float Base = ULocalFogVolumeComponent::GetBaseVolumeSize();
		F->SetRelativeLocation(FVector(D_LEN * 0.5f - 4.f, 0.f, 0.f) * 100.f); F->SetRelativeScale3D(FVector((D_LEN * 0.5f + 4.f) * 100.f / Base, (D_LARG + 3.f) * 100.f / Base, 900.f / Base));
		F->SetRadialFogExtinction(0.0f); F->SetHeightFogExtinction(0.35f); F->SetHeightFogFalloff(350.f); F->SetHeightFogOffset(0.f);
		F->SetFogAlbedo(FLinearColor(0.25f, 0.2f, 0.18f)); F->SetFogEmissive(FLinearColor(0.18f, 0.035f, 0.006f)); }
	}
#include "MzFriseZima.inl"
	MajLaveZ();
}

void AMzParcoursLave::AnimerDecor(float Dt, AMzMarcheur* M)
{
	if (!MatBasalte) return;
	const FTransform A = GetActorTransform();
	// lumieres de la lave : scintillement lent
	if (M)
	{	// atterrissage sur une plateforme : elle s'enfonce un peu, gerbe de braises au pied
		UPrimitiveComponent* Sol = M->SolComp;
		if (Sol && Sol != DernierSol && TempsFete <= 0.f) for (int32 i = 0; i < Plats.Num(); i++) if (FPlat& P = Plats[i]; P.C == Sol && P.Habit && i != iDepart && i != iArrivee) { P.Choc = 1.f; const FVector Pd = M->PiedsM(); float U, V; Local(Pd, U, V); Gerbe(FVector(U, V, P.Top + 0.1f), 10, FLinearColor(1.f, 0.45f, 0.08f), 3.f, 2.f, 0.5f); break; }
		DernierSol = Sol;
	}
	for (FPlat& P : Plats) if (P.Habit) { if (P.Choc > 0.f) P.Choc = FMath::Max(0.f, P.Choc - Dt * 2.5f); MajHabit(P); }
	for (int32 i = 0; i < LumLave.Num(); i++) LumLave[i]->SetIntensity(218.f * (0.87f + 0.13f * FMath::Sin(T * (1.3f + i * 0.17f) + i)));
	for (int32 i = 0; i < LumFeux.Num(); i++) LumFeux[i]->SetIntensity((i < 2 ? 0.85f : 200.f) * (0.8f + 0.2f * FMath::Sin(T * 11.f + i * 2.1f) * FMath::Sin(T * 7.3f + i)));
	for (int32 i = 0; i < FlammesFeu.Num(); i++) FlammesFeu[i]->SetRelativeScale3D(FVector(1.1f * (1.f + 0.25f * FMath::Sin(T * 10.f + i * 1.7f)), 1.1f * (1.f + 0.25f * FMath::Cos(T * 9.f + i)), 1.6f * (1.f + 0.35f * FMath::Sin(T * 8.f + i * 2.3f))));
	// geyser : coeur de feu, lumiere, gerbe a la retombee
	if (Geyser && GeyserCoeur)
	{
		GeyserCoeur->SetVisibility(GeyserH > 0.2f); GeyserCoeur->SetRelativeScale3D(FVector(1.7f, 1.7f, GeyserH + 5.f)); GeyserCoeur->SetRelativeLocation(FVector(D_TOUR_U, 0.f, -5.f + (GeyserH + 5.f) * 0.5f) * 100.f);
		LumGeyser->SetIntensity(GeyserH > 0.2f ? 600.f * GeyserH : 0.f); LumGeyser->SetRelativeLocation(FVector(D_TOUR_U, 0.f, GeyserH * 0.6f + 1.f) * 100.f);
		if (GeyserH < GeyserAvant && GeyserAvant > 12.f && GeyserH <= 12.f) Gerbe(FVector(D_TOUR_U, 0.f, GeyserH), 45, COUL_BRAISE, 7.f, 4.f, 1.6f);
		GeyserAvant = GeyserH;
	}
	// boules de feu : lumiere qui suit, trainee
	for (int32 b = 0; b < Boules.Num() && b < 2; b++)
	{
		const FVector Pw = Boules[b]->GetComponentLocation(); const float H = Pw.Z / 100.f - Ly;
		if (LumBoules.IsValidIndex(b)) { LumBoules[b]->SetWorldLocation(Pw); LumBoules[b]->SetIntensity(3000.f * FMath::Clamp((H + 2.f) / 3.f, 0.f, 1.f)); }
		TArray<FVector>& S = Sillage[b]; S.Insert(Pw, 0); if (S.Num() > 14) S.SetNum(14);
		TArray<FTransform> Tf; Tf.Reserve(14);
		for (int32 k = 0; k < 14; k++)
		{
			const FVector P = S.IsValidIndex(k) ? S[k] : Pw; const bool bVis = (P.Z / 100.f - Ly) > -1.5f && k > 0;
			Tf.Add(FTransform(FRotator::ZeroRotator, bVis ? A.InverseTransformPosition(P) : FVector(0, 0, -100000.f), FVector(bVis ? 1.9f * (1.f - k / 15.f) : 0.01f)));
		}
		Traine->BatchUpdateInstancesTransforms(b * 14, Tf, false, true, true);
	}
	// braises qui montent du lac
	if (Braises)
	{
		const APlayerController* PC=M ? Cast<APlayerController>(M->GetController()) : nullptr;
		const FVector Vue=PC && PC->PlayerCameraManager ? A.InverseTransformPosition(PC->PlayerCameraManager->GetCameraLocation())*.01 : FVector(0,0,-100);
		TArray<FTransform> Tf; Tf.Reserve(PBraises.Num());
		for (FParticule& P : PBraises)
		{
			P.Age += Dt / P.Duree;
			if (P.Age >= 1.f)
			{
				const bool bTour = FMath::FRand() < 0.25f;
				const float U = bTour ? D_TOUR_U + FMath::FRandRange(-13.f, 13.f) : FMath::FRandRange(6.f, D_LEN - 14.f), V = bTour ? FMath::FRandRange(-13.f, 13.f) : FMath::FRandRange(-D_LARG + 0.5f, D_LARG - 0.5f);
				P.P = FVector(U, V, 0.1f); P.V = FVector(FMath::FRandRange(-0.4f, 0.6f), FMath::FRandRange(-0.4f, 0.4f), 0.6f + FMath::FRand() * 1.2f);
				P.Age = 0.f; P.Duree = 2.5f + FMath::FRand() * 3.5f; P.Taille = 0.019f + FMath::FRand() * 0.032f; P.Graine = FMath::FRand() * 10.f;
				// Les deux déversoirs au droit de la première marche.
				if(FMath::FRand()<.072f)
				{
					P.P=FVector(31.f+FMath::FRandRange(-1.18f,1.18f),FMath::FRand()<.5f ? -15.5f : 15.5f,.13f);
					P.V.Z=FMath::FRandRange(.78f,2.1f);
					P.Duree=FMath::FRandRange(.45f,1.1f);
				}
			}
			P.P += (P.V + FVector(FMath::Sin(T * 2.3f + P.Graine) * 0.5f, FMath::Cos(T * 1.9f + P.Graine) * 0.5f, 0)) * Dt;
			const float S = P.Taille * (1.f - P.Age * 0.8f) * (P.Age < 0.08f ? P.Age / 0.08f : 1.f);
			// Plafond angulaire pour les braises qui traversent le premier plan.
			const FVector Centre(P.P.X,-P.P.Y,P.P.Z);
			const float TailleVue=FMath::Min(S,.006f*float(FVector::Dist(Centre,Vue)));
			Tf.Add(FTransform(FRotator::ZeroRotator,Centre*100.f,FVector(FMath::Max(TailleVue,.0001f))));
		}
		Braises->BatchUpdateInstancesTransforms(0, Tf, false, true, true);
	}
	// fumees : bouffees tournees vers la camera
	if (Fumees && M)
	{
		APlayerController* PC = Cast<APlayerController>(M->GetController());
		const FVector Cam = PC && PC->PlayerCameraManager ? PC->PlayerCameraManager->GetCameraLocation() : M->GetActorLocation();
		TArray<FTransform> Tf; Tf.Reserve(PFumees.Num());
		for (int32 i = 0; i < PFumees.Num(); i++)
		{
			FParticule& P = PFumees[i];
			P.Age += Dt / P.Duree;
			if (P.Age >= 1.f)
			{
				// panaches localises : quelques events fixes de la lave, la fumee monte en colonne et se dissipe
				static const FVector2D Events[] = { FVector2D(D_TOUR_U,0), FVector2D(31.f,15.66f), FVector2D(31.f,-15.66f), FVector2D(48.f,-15.66f), FVector2D(82.f,15.66f), FVector2D(99.f,-15.66f), FVector2D(133.f,15.66f), FVector2D(23.f,7.8f) };
				const FVector2D E = Events[i%UE_ARRAY_COUNT(Events)];
				P.P = FVector(E.X + FMath::FRandRange(-1.2f, 1.2f), E.Y + FMath::FRandRange(-1.2f, 1.2f), 0.3f); P.V = FVector(FMath::FRandRange(0.1f, 0.4f), FMath::FRandRange(-0.15f, 0.15f), 1.3f + FMath::FRand() * 0.9f);
				P.Age=0.f;
				// Les évents du gué soufflent vers l'extérieur, sous les roues.
				// Le panache du tourbillon peut monter au-dessus du bassin.
				const bool Gue=E.X<49.f;
				if(Gue) P.V.Y+=FMath::Sign(E.Y)*.72f;
				P.Duree=Gue ? FMath::FRandRange(2.6f,3.55f) : FMath::FRandRange(5.f,8.f);
				P.Taille=Gue ? FMath::FRandRange(.74f,1.39f) : FMath::FRandRange(1.8f,3.4f);
				P.Graine=FMath::FRand();
				Fumees->SetCustomDataValue(i, 1, P.Graine);
			}
			P.P += P.V * Dt;
			Fumees->SetCustomDataValue(i, 0, P.Age);
			const FVector Pw = A.TransformPosition(FVector(P.P.X, -P.P.Y, P.P.Z) * 100.f);
			const FQuat Q = FRotationMatrix::MakeFromZ((Cam - Pw).GetSafeNormal()).ToQuat();
			const float TailleNuage=P.Taille*(1.f+P.Age*2.2f);
			// Étirer les évents proches en filets, en ménageant des vides
			// entre les volutes qui passent devant les piles d'aqueduc.
			const float LargeurNuage=P.P.X<51.f ? .73f+.17f*P.Graine : 1.f;
			Tf.Add(FTransform(Q,Pw,FVector(TailleNuage*LargeurNuage,TailleNuage,TailleNuage)));
		}
		Fumees->BatchUpdateInstancesTransforms(0, Tf, true, true, true);
	}
	// eclair des feux d'artifice et des chutes
	if (Eclair) { EclairE = FMath::Max(0.f, EclairE - Dt * 6.f); Eclair->SetIntensity(EclairE * EclairE * 5000.f); }   // eclair bref : le heros garde ses couleurs
}
