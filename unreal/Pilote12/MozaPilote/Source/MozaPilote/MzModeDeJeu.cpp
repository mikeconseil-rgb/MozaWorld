#include "MzModeDeJeu.h"
#include "MzHUD.h"
#include "MzMarcheur.h"
#include "MzParcoursLave.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "ProceduralMeshComponent.h"
#include "Engine/TextureCube.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/PackageName.h"
#include "Engine/PostProcessVolume.h"
#include "HAL/IConsoleManager.h"
#include "Components/VolumetricCloudComponent.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Materials/MaterialParameterCollection.h"

AMzModeDeJeu::AMzModeDeJeu()
{
	PrimaryActorTick.bCanEverTick = true;
	HUDClass = AMzHUD::StaticClass();
	DefaultPawnClass = AMzMarcheur::StaticClass();
}

void AMzModeDeJeu::BeginPlay()
{
	Super::BeginPlay();
	UWorld* W = GetWorld();
	Soleil = W->SpawnActor<ADirectionalLight>(FVector(0, 0, 50000), FRotator(-35, 40, 0));
	Soleil->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	if (UDirectionalLightComponent* L = Cast<UDirectionalLightComponent>(Soleil->GetLightComponent())) { L->SetAtmosphereSunLight(true); L->SetVolumetricScatteringIntensity(1.35f); L->SetIntensity(6.f); }
	W->SpawnActor<ASkyAtmosphere>();
	Ciel = W->SpawnActor<ASkyLight>(FVector(0, 0, 60000), FRotator::ZeroRotator);
	Ciel->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	Ciel->GetLightComponent()->SetRealTimeCapture(true);
	Ciel->GetLightComponent()->SetIntensity(0.6f); Ciel->GetLightComponent()->SetLightColor(FLinearColor(1.f, 0.8f, 0.62f)); // ombres moins bleues
	// lumiere d'ambiance : ciel d'hiver Poly Haven (horn-koppe_snow, CC0) a la place de la capture du ciel calcule
	if (UTextureCube* Hdri = LoadObject<UTextureCube>(nullptr, TEXT("/Game/MozaPilote/PolyHaven/horn_koppe_snow.horn_koppe_snow")))
	{
		USkyLightComponent* SL = Ciel->GetLightComponent();
		SL->SetRealTimeCapture(false); SL->SourceType = ESkyLightSourceType::SLS_SpecifiedCubemap; SL->SetCubemap(Hdri);
		SL->SetIntensity(1.38f); SL->SetLightColor(FLinearColor::White); SL->RecaptureSky();
	}
	Brume = W->SpawnActor<AExponentialHeightFog>();
	Brume->GetComponent()->SetVolumetricFog(true);
	// image : nuages volumetriques, post-traitement (exposition, etalonnage selon le niveau, grain, vignette, bloom doux)
	W->SpawnActor<AVolumetricCloud>();
	Image = W->SpawnActor<APostProcessVolume>(); Image->bUnbound = true; Image->Priority = 1.f;
	{
		FPostProcessSettings& S = Image->Settings;
		S.bOverride_BloomIntensity = true; S.BloomIntensity = 0.28f;
		S.bOverride_ColorOffsetShadows = true; S.ColorOffsetShadows = FVector4(0.003f,0.004f,0.006f,0.f);
		S.bOverride_ColorGainShadows = true; S.ColorGainShadows = FVector4(1.08f,1.1f,1.13f,1.f);
		S.bOverride_ColorGainHighlights = true; S.ColorGainHighlights = FVector4(0.97f,0.97f,0.98f,1.f);
		S.bOverride_VignetteIntensity = true; S.VignetteIntensity = 0.28f;
		S.bOverride_FilmGrainIntensity = true; S.FilmGrainIntensity = 0.025f;
		S.bOverride_DynamicGlobalIlluminationMethod = true; S.DynamicGlobalIlluminationMethod = EDynamicGlobalIlluminationMethod::Lumen;
		S.bOverride_ReflectionMethod = true; S.ReflectionMethod = EReflectionMethod::Lumen;
		S.bOverride_AutoExposureMethod = true; S.AutoExposureMethod = EAutoExposureMethod::AEM_Histogram;
		S.bOverride_LensFlareIntensity = true; S.LensFlareIntensity = 0.04f;
	}
	// Encrage après le tone mapping, en amont du HUD. À zéro, le GPU
	// ne lance pas la passe. Le matériau est généré par Scripts/mz_encre.py.
	float ForceEncre = .8f;
	FParse::Value(FCommandLine::Get(), TEXT("-MzEncre="), ForceEncre);
	ForceEncre = FMath::Clamp(ForceEncre, 0.f, 1.f);
	if (ForceEncre > 0.f && !FParse::Param(FCommandLine::Get(), TEXT("MzSansEncre")))
	{
		const TCHAR* PaquetEncre = TEXT("/Game/MozaPilote/Tenues/M_Encre");
		UMaterialInterface* Encre = FPackageName::DoesPackageExist(PaquetEncre)
			? LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/Tenues/M_Encre.M_Encre")) : nullptr;
		if (Encre)
		{
			UMaterialInstanceDynamic* Trait = UMaterialInstanceDynamic::Create(Encre, Image);
			Trait->SetScalarParameterValue(TEXT("ForceEncre"), ForceEncre);
			Image->AddOrUpdateBlendable(Trait, 1.f);
			UE_LOG(LogTemp, Display, TEXT("MozaPilote : encre %.2f"), ForceEncre);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("MozaPilote : M_Encre absent, lancer Scripts/mz_encre.py"));
		}
	}
	// brume volumetrique a grille plus grossiere : meme rendu dans la neige, ~2 ms de moins sur la RTX 2070
	if (IConsoleVariable* Cv = IConsoleManager::Get().FindConsoleVariable(TEXT("r.VolumetricFog.GridPixelSize"))) Cv->Set(16, ECVF_SetByCode);
	MPC = LoadObject<UMaterialParameterCollection>(nullptr, TEXT("/Game/MozaPilote/MPC_MzNiveau.MPC_MzNiveau"));
	// neige qui tombe (cendres et braises a -7) : 9000 flocons, quads degeneres ouverts et animes par M_MzFlocons (WPO)
	if (UMaterialInterface* Mf = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzFlocons.M_MzFlocons")))
	{
		AActor* Hf = W->SpawnActor<AActor>(); UProceduralMeshComponent* Fl = NewObject<UProceduralMeshComponent>(Hf); Hf->SetRootComponent(Fl);
		TArray<FVector> P; TArray<int32> T; TArray<FVector> Nn; TArray<FVector2D> U0, U1; FRandomStream R(77);
		const int32 NF = 9000;
		for (int32 i = 0; i < NF; i++)
		{
			const FVector Q(R.FRand() * 4000.f, R.FRand() * 4000.f, R.FRand() * 4000.f); const float G = (i + 0.5f) / NF; const int32 b = P.Num();
			for (int32 c = 0; c < 4; c++) { P.Add(Q); Nn.Add(FVector(0, 0, 1)); U0.Add(FVector2D(c & 1, c >> 1)); U1.Add(FVector2D(G, 0)); }
			T.Append({ b, b + 1, b + 3, b, b + 3, b + 2 });
		}
		Fl->CreateMeshSection(0, P, T, Nn, U0, U1, TArray<FVector2D>(), TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
		Fl->SetMaterial(0, Mf); Fl->SetCastShadow(false); Fl->SetCollisionEnabled(ECollisionEnabled::NoCollision); Fl->SetBoundsScale(2000.f);
		Fl->RegisterComponent(); Fl->SetWorldLocation(FVector::ZeroVector);
	}

	// Donnees/ est a cote du projet (unreal/Pilote12/Donnees) ou dedans
	FString Dossier = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("../Donnees"));
	if (!FPaths::DirectoryExists(Dossier)) Dossier = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("Donnees"));
	FString Texte; TSharedPtr<FJsonObject> Racine;
	if (!FFileHelper::LoadFileToString(Texte, *(Dossier / TEXT("zones.json"))) || !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texte), Racine) || !Racine.IsValid())
	{ UE_LOG(LogTemp, Error, TEXT("MozaPilote : zones.json introuvable ou illisible dans %s"), *Dossier); return; }
	const float Pas = Racine->GetNumberField(TEXT("pas_m")), HMin = Racine->GetNumberField(TEXT("h_min_m")), HMax = Racine->GetNumberField(TEXT("h_max_m"));
	// Repérage de Givrecloche sur les machines à mémoire limitée.
	// Cette option exige une destination de capture et le plan de tournage.
	FString DestinationFilm;
	const bool bPlateauMAR=FParse::Param(FCommandLine::Get(),TEXT("MzPlateauMAR"))
		&& FParse::Param(FCommandLine::Get(),TEXT("MzFilmGivre"))
		&& FParse::Value(FCommandLine::Get(),TEXT("MzCapture="),DestinationFilm)
		&& !DestinationFilm.IsEmpty();
	for (const TSharedPtr<FJsonValue>& V : Racine->GetArrayField(TEXT("zones")))
	{
		if(bPlateauMAR && V->AsObject()->GetStringField(TEXT("id"))!=TEXT("MAR")) continue;
		AMzZone* Z = W->SpawnActor<AMzZone>();
		if (Z->Charger(Dossier, V->AsObject(), Pas, HMin, HMax)) Zones.Add(Z); else Z->Destroy();
	}
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : %d zones chargees depuis %s"), Zones.Num(), *Dossier);
	if(!bPlateauMAR) Parcours = AMzParcoursLave::Installer(this);   // le parcours de lave du Canyon de Zima (16 dec.)
	ConstruireLointain();
}

// Sol continu sous tout le pilote et terrain lointain jusqu'a l'horizon : plateau enneige qui part de la hauteur 0 au bord
// des zones (raccord sans marche), collines basses puis montagnes au loin, perdues dans la brume. Sous les zones il descend
// a -80 m, cache par leur sol.
void AMzModeDeJeu::ConstruireLointain()
{
	if (Zones.Num() == 0) return;
	FBox2D Bo(ForceInit); for (AMzZone* Z : Zones) { Bo += Z->Centre(); }
	const FVector2D C0 = Bo.GetCenter();
	const int32 NG = 401; const float R0 = 2600.f, R1 = 42000.f;
	auto Coord = [&](int32 i) { const float u = 2.f * i / (NG - 1) - 1.f; return FMath::Sign(u) * (R0 * FMath::Abs(u) + R1 * FMath::Pow(FMath::Abs(u), 4.f)); };
	auto Bruit = [](float x, float y) { return 0.5f * FMath::Sin(x * 0.0021f + 1.3f) * FMath::Cos(y * 0.0017f) + 0.3f * FMath::Sin(x * 0.0063f - y * 0.0049f + 0.7f) + 0.2f * FMath::Sin((x + y) * 0.013f); };
	TArray<FVector> P; TArray<FVector> Nn; TArray<FColor> Co; TArray<int32> T; TArray<float> Hh;
	P.SetNumUninitialized(NG * NG); Hh.SetNumUninitialized(NG * NG); Co.SetNumUninitialized(NG * NG);
	for (int32 j = 0; j < NG; j++) for (int32 i = 0; i < NG; i++)
	{
		const FVector2D Q(C0.X + Coord(i), C0.Y + Coord(j)); float H;
		if (ZoneEn(Q.X, Q.Y)) H = -80.f;
		else
		{
			float Dm = TNumericLimits<float>::Max(); for (AMzZone* Z : Zones) { float D = 0; Z->PlusProche(Q, D); Dm = FMath::Min(Dm, D); }
			const float r = (Q - C0).Size();
			H = -0.6f + FMath::SmoothStep(0.f, 300.f, Dm) * (12.f + 10.f * Bruit(Q.X, Q.Y))      // plateau ondule pres des zones
				+ FMath::SmoothStep(600.f, 5000.f, Dm) * (60.f + 50.f * Bruit(Q.X * 0.4f, Q.Y * 0.4f))   // collines basses
				+ FMath::SmoothStep(2300.f, 8500.f, Dm) * (480.f + 390.f * Bruit(Q.X * 0.53f, Q.Y * 0.53f) + 170.f * Bruit(Q.X, Q.Y))
				+ FMath::SmoothStep(8000.f, 17500.f, r) * (1050.f + 800.f * Bruit(Q.X * 0.28f + 40.f, Q.Y * 0.28f)); // montagnes a l'horizon
		}
		Hh[j * NG + i] = H; P[j * NG + i] = FVector(Q.X * 100.f, Q.Y * 100.f, H * 100.f);
		{ const float Ro = FMath::SmoothStep(0.22f, 0.5f, (float)Bruit(Q.X * 1.9f + 7.f, Q.Y * 1.9f) + 0.25f * FMath::SmoothStep(9000.f, 20000.f, float((Q - C0).Size()))); // affleurements de roche, plus nombreux sur les montagnes
		  const float Dz = ZoneEn(Q.X, Q.Y) ? 0.f : 1.f; const float Rq = float((Q - C0).Size());
		  // forets de coniferes en grandes taches sur le plateau et les collines, plus rares vers les montagnes
		  const float Fo = Dz * FMath::SmoothStep(0.05f, 0.35f, (float)Bruit(Q.X * 0.8f + 91.f, Q.Y * 0.8f - 13.f) + 0.15f * (float)Bruit(Q.X * 3.1f, Q.Y * 3.1f)) * (1.f - FMath::SmoothStep(8000.f, 16000.f, Rq));
		  FLinearColor K = FMath::Lerp(FLinearColor(0.5f, 0.55f, 0.62f), FLinearColor(0.035f, 0.035f, 0.04f), Ro);   // neige bleutee, roche
		  K = FMath::Lerp(K, FLinearColor(0.022f, 0.045f, 0.03f), Fo * 0.9f);                                          // sapins
		  const float Crete = FMath::SmoothStep(2700.f,6500.f,Rq);
		  K = FMath::Lerp(K, FLinearColor(0.072f,0.11f,0.16f), Crete * (1.f - 0.36f * FMath::SmoothStep(1150.f,1800.f,H)));
		  Co[j * NG + i] = K.ToFColor(false); Co[j * NG + i].A = 255; } // materiau commun du sol : il lit la teinte (lineaire)
	}
	Nn.SetNumUninitialized(NG * NG);
	for (int32 j = 0; j < NG; j++) for (int32 i = 0; i < NG; i++)
	{
		const int32 a = FMath::Max(i - 1, 0), b = FMath::Min(i + 1, NG - 1), c = FMath::Max(j - 1, 0), d = FMath::Min(j + 1, NG - 1);
		const FVector Dx = P[j * NG + b] - P[j * NG + a], Dy = P[d * NG + i] - P[c * NG + i];
		Nn[j * NG + i] = FVector::CrossProduct(Dx, Dy).GetSafeNormal();
		if (Nn[j * NG + i].Z < 0) Nn[j * NG + i] *= -1.f;
	}
	for (int32 j = 0; j + 1 < NG; j++) for (int32 i = 0; i + 1 < NG; i++)
	{
		const int32 a = j * NG + i, b = a + 1, c = a + NG, d = c + 1;
		if (Hh[a] < -50.f && Hh[b] < -50.f && Hh[c] < -50.f && Hh[d] < -50.f) continue; // entierement sous une zone
		T.Append({ a, c, b, b, c, d });
	}
	AActor* Hote = GetWorld()->SpawnActor<AActor>(); // le mode de jeu est un acteur cache : le terrain a son propre acteur
	Lointain = NewObject<UProceduralMeshComponent>(Hote); Hote->SetRootComponent(Lointain); Lointain->RegisterComponent(); Lointain->SetWorldLocation(FVector::ZeroVector);
	Lointain->CreateMeshSection(0, P, T, Nn, TArray<FVector2D>(), Co, TArray<FProcMeshTangent>(), false);
	if (UMaterialInterface* M = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/MozaPilote/M_MzSol.M_MzSol"))) Lointain->SetMaterial(0, M);
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : terrain lointain %d sommets, %d triangles, jusqu'a %.0f km"), P.Num(), T.Num() / 3, (R0 + R1) / 1000.f);
}

AMzZone* AMzModeDeJeu::ZoneEn(float X, float Z) const
{
	for (AMzZone* Zo : Zones) if (Zo && Zo->Contient(X, Z)) return Zo;
	return nullptr;
}

float AMzModeDeJeu::Hauteur(float X, float Z) const { const AMzZone* Zo = ZoneEn(X, Z); return Zo ? Zo->Hauteur(X, Z) : 0.f; }

void AMzModeDeJeu::Tick(float Dt)
{
	Super::Tick(Dt);
	APawn* P = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!P || !Soleil) return;
	const FVector L = P->GetActorLocation();
	AMzZone* Z = ZoneAmbiance ? ZoneAmbiance : ZoneEn(L.X / 100.f, L.Y / 100.f);
	if (!Z) return;
	const FMzAmbiance Cible = Z->Ambiance();
	Courante = bAmbiancePrete ? FMzAmbiance::Melange(Courante, Cible, FMath::Clamp(Dt * 1.5f, 0.f, 1.f)) : Cible;
	bAmbiancePrete = true;
	// premier reglage : valeurs de la version web converties a l'oeil, a ajuster sur le PC
	float Az = Courante.Azimut, El = Courante.Elevation;
	// Givrecloche : soleil de trois quarts sur la facade (azimut 175) et sur la cloche, bas et rasant quand la zone monte vers +7
	if (Z->Id == TEXT("MAR") && Z->Niveau > -1.5f) { Az = 315.f; El = FMath::Lerp(El, 22.f, FMath::Clamp(Z->Niveau / 7.f, 0.f, 1.f)); } // en dessous, la brume garde son soleil d'origine
	// Saint-David : -7 Oubli, lumiere rouge des cendres ; +7 Memoire, nuit bleue de givre sous les aurores
	const bool bCIT = Z->Id == TEXT("CIT"); const float kP = bCIT ? FMath::Clamp(Z->Niveau / 7.f, 0.f, 1.f) : 0.f, kM = bCIT ? FMath::Clamp(-Z->Niveau / 7.f, 0.f, 1.f) : 0.f;
	if (bCIT) El = FMath::Lerp(FMath::Lerp(El, 8.f, kP), 6.f, kM);
	Soleil->SetActorRotation(FRotator(-FMath::Clamp(El, 4.f, 85.f), Az, 0));
	const float Max = FMath::Max3(Courante.Soleil.R, Courante.Soleil.G, Courante.Soleil.B);
	FLinearColor CoulS = Max > 0 ? Courante.Soleil * (1.f / Max) : FLinearColor::White;
	if (bCIT) CoulS = FLinearColor(1.f, 0.93f, 0.86f); // Saint-David a 0 : soleil d'hiver pale et dore, ciel bleu (plus de ciel brun)
	CoulS = FMath::Lerp(FMath::Lerp(CoulS, FLinearColor(0.42f, 0.6f, 1.f), kP), FLinearColor(1.f, 0.3f, 0.14f), kM);
	Soleil->GetLightComponent()->SetLightColor(CoulS);
	Soleil->GetLightComponent()->SetIntensity(FMath::Clamp(Courante.SoleilI * FMath::Max(Max, 0.2f) * (bCIT ? 2.85f : 4.3f), 0.3f, 14.f) * FMath::Lerp(1.f, 0.4f, kP));
	Brume->GetComponent()->SetFogDensity(FMath::Clamp(Courante.Brume * 1.32f, 0.0025f, 0.05f));
	FLinearColor Teinte = Courante.Horizon * 0.6f;
	// Givrecloche : brume froide et laiteuse aux niveaux bas (plus de voile sepia), ciel dur et bleu vers +7
	if (Z->Id == TEXT("MAR")) Teinte = FMath::Lerp(FLinearColor(0.5f, 0.58f, 0.68f), FLinearColor(0.32f, 0.42f, 0.6f), FMath::Clamp((Z->Niveau + 7.f) / 14.f, 0.f, 1.f));
	if (bCIT) Teinte = FMath::Lerp(FMath::Lerp(FLinearColor(0.3f, 0.4f, 0.56f), FLinearColor(0.1f, 0.2f, 0.45f), kP), FLinearColor(0.42f, 0.12f, 0.05f), kM);
	Brume->GetComponent()->SetFogInscatteringColor(Teinte);
	// niveau de la zone partage par les materiaux textures (neige accumulee, cendre, givre, braises) et etalonnage de l'image
	{
		const float k = FMath::Clamp(Z->Niveau / 7.f, -1.f, 1.f), kp = FMath::Max(k, 0.f), km = FMath::Max(-k, 0.f);
		if (MPC)
		{
			UKismetMaterialLibrary::SetScalarParameterValue(this, MPC, TEXT("Neige"), FMath::Lerp(FMath::Lerp(0.7f, 1.05f, kp), 0.12f, km));
			UKismetMaterialLibrary::SetScalarParameterValue(this, MPC, TEXT("Cendre"), km);
			UKismetMaterialLibrary::SetScalarParameterValue(this, MPC, TEXT("Givre"), kp);
			UKismetMaterialLibrary::SetScalarParameterValue(this, MPC, TEXT("Braise"), km);
			// part des flocons qui tombent : neige legere a 0, tempete fine a +7, cendres a -7 ; zones sans neige : rien
			const float Chute = Z->Id == TEXT("CIT") ? FMath::Lerp(FMath::Lerp(0.3f, 1.f, kp), 0.85f, km) : Z->Id == TEXT("MAR") ? FMath::Lerp(0.12f, 0.8f, kp) : 0.f;
			UKismetMaterialLibrary::SetScalarParameterValue(this, MPC, TEXT("Chute"), Chute);
		}
		if (Image)
		{
			FPostProcessSettings& S = Image->Settings;
			S.bOverride_WhiteTemp = true; S.WhiteTemp = 6500.f; // froid vers +7, braise vers -7
			S.bOverride_ColorSaturation = true; S.ColorSaturation = FVector4(1.f, 1.f, 1.f, FMath::Lerp(FMath::Lerp(1.02f, 0.9f, kp), 0.85f, km));
			S.bOverride_ColorContrast = true; S.ColorContrast = FVector4(1.f, 1.f, 1.f, FMath::Lerp(0.99f, 1.07f, FMath::Max(kp, km)));
			S.bOverride_ColorGain = true; S.ColorGain = FVector4(FMath::Lerp(FMath::Lerp(1.f, 0.9f, kp), 1.12f, km), FMath::Lerp(1.f, 0.88f, km), FMath::Lerp(FMath::Lerp(1.f, 1.1f, kp), 0.8f, km), 1.f);
			S.bOverride_AutoExposureBias = true; S.AutoExposureBias = FMath::Lerp(FMath::Lerp(-0.32f, -0.52f, kp), -0.45f, km);
		}
	}
}
