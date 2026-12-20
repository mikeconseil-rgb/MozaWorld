#include "MzHUD.h"
#include "Lutrin/LzPartie.h"
#include "MzModeDeJeu.h"
#include "MzMarcheur.h"
#include "MzParcoursLave.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

void AMzHUD::DrawHUD()
{
	Super::DrawHUD();
	static const bool bMuet = FParse::Param(FCommandLine::Get(), TEXT("MzSansTexte"));
	if (bMuet || !Canvas || !PlayerOwner || !GEngine) return;
	auto* Mode = GetWorld()->GetAuthGameMode<AMzModeDeJeu>();
	auto* M = Cast<AMzMarcheur>(PlayerOwner->GetPawn());
	if (!Mode || !M) return;

	const bool bAppui = PlayerOwner->IsInputKeyDown(EKeys::F1) || PlayerOwner->IsInputKeyDown(EKeys::Gamepad_Special_Right);
	if (FParse::Param(FCommandLine::Get(),TEXT("MzAide"))) bAide=true;
	if (bAppui && !bBouton) bAide = !bAide;
	bBouton = bAppui;

	const FVector P = M->GetActorLocation();
	auto* Zone = Mode->ZoneAmbiance ? Mode->ZoneAmbiance : Mode->ZoneEn(P.X / 100.f, P.Y / 100.f);
	auto* Lave = Mode->Parcours;
	const bool bLac = IsValid(Lave) && Lave->Proche();
	const float K = FMath::Min(Canvas->ClipX / 1280.f, Canvas->ClipY / 720.f);
	if (K <= 0.f) return;
	const float W = Canvas->ClipX / K, H = Canvas->ClipY / K;
	const FLinearColor Nuit(0.007f, 0.016f, 0.025f, 0.86f), Ivoire(1.f, 0.94f, 0.79f);
	const FLinearColor Or = bLac ? FLinearColor(1.f, 0.38f, 0.09f) : FLinearColor(0.93f, 0.64f, 0.23f);
	auto Bloc = [&](float X, float Y, float L, float Haut)
	{
		DrawRect(Nuit, X*K, Y*K, L*K, Haut*K);
		DrawRect(Or, X*K, Y*K, 3*K, Haut*K);
	};
	UFont* Police = GEngine->GetLargeFont();
	auto Texte = [&](const FString& Ligne, float X, float Y, float Taille, float Max, FLinearColor Couleur)
	{
		float L = 0.f, Haut = 0.f;
		GetTextSize(Ligne, L, Haut, Police, 1.f);
		if (L <= 0.f || Haut <= 0.f) return;
		DrawText(Ligne, Couleur, X*K, Y*K, Police, K * FMath::Min(Taille/Haut, Max/L));
	};

	Bloc(32, 30, 468, 86);
	if (bLac)
	{
		const int32 Sec = FMath::FloorToInt(Lave->TempsCourse());
		Texte(TEXT("CANYON DE ZIMA     /     PARCOURS DE LAVE"), 50, 43, 17, 430, Or);
		Texte(FString::Printf(TEXT("%02d:%02d     /     Chutes  %d"), Sec/60, Sec%60, Lave->NbChutes()), 50, 68, 28, 430, Ivoire);
		if (Lave->Record()>0.f)
			Texte(FString::Printf(TEXT("Record  %.2f s"),Lave->Record()),326,72,17,155,Or);
		Bloc(W/2-264, H-74, 540, 44);
		Texte(Lave->Consigne(), W/2-248, H-63, 21, 508, Ivoire);
	}
	else if (Zone)
	{
		const int32 Actuel=Zone->PalierVisible();
		const FString Active=Zone->FactionActive();
		FString Statut = Actuel==0 ?
			FString::Printf(TEXT("− %s    ·    0 Neutre    ·    + %s"),*Lz::NomFaction(Zone->FactionMoins),*Lz::NomFaction(Zone->FactionPlus)) :
			FString::Printf(TEXT("%+d   %s"),Actuel,*Lz::NomFaction(Active));
		if (Actuel!=Zone->NiveauCible)
			Statut += Zone->NiveauCible ? FString::Printf(TEXT("   →   %+d"),Zone->NiveauCible) : TEXT("   →   0");
		Texte(Statut,50,43,18,430,Ivoire);
		Texte(Zone->Nom, 50, 69, 26, 430, Ivoire);
		// Les quinze paliers suivent la transformation réelle de la zone.
		for (int32 I = -7; I <= 7; ++I)
			DrawRect(I == Actuel ? Ivoire : I == 0 ? Or : Lz::Couleur(I<0 ? Zone->FactionMoins : Zone->FactionPlus)*.66f, (50+29*(I+7))*K, 106*K, 23*K, 3*K);
	}
	else
	{
		Texte(TEXT("EXPLORATION"), 50, 43, 17, 430, Or);
		Texte(TEXT("Hors des douze territoires"), 50, 69, 26, 430, Ivoire);
	}

	Bloc(32, H-74, 292, 44);
	Texte(M->EstArnaud() ? TEXT("ARNAUD") : TEXT("MICHAËL"), 48, H-62, 18, 110, Or);
	if (M->EnVol()) Texte(TEXT("VOL"), 174, H-62, 18, 125, Ivoire);
	else
	{
		Texte(TEXT("SAUTS"), 174, H-62, 17, 64, Ivoire);
		const int32 Reserve = M->SautsDisponibles();
		for (int32 I = 0; I < 3; ++I)
			DrawRect(I < Reserve ? Or : FLinearColor(1,1,1,0.23f), (246+21*I)*K, (H-58)*K, 14*K, 12*K);
	}
	Bloc(W-266, H-74, 234, 44);
	Texte(bAide ? TEXT("F1  /  Menu     Fermer") : TEXT("F1  /  Menu     Commandes"), W-250, H-62, 18, 204, Ivoire);
	if (M->EstArnaud() && !M->EnVol())
	{
		const float Xc = W*0.5f, Yc = H*0.5f;
		const float Charge = M->ChargeLaser(), Repos = M->Refroidissement();
		const float R = (M->Visee() ? 8.f : 13.f) - 4.f*Charge;
		const FLinearColor Cyan(0.07f,0.92f,1.f);
		const FLinearColor Teinte = Repos > 0 ? Or : Charge > 0.f ? Cyan : Ivoire;
		for (int32 I=0; I<4; ++I)
		{
			const float Dx = FMath::Cos(I*HALF_PI), Dy = FMath::Sin(I*HALF_PI);
			for (int32 J=0; J<2; ++J)
				DrawLine((Xc+Dx*R)*K,(Yc+Dy*R)*K,(Xc+Dx*(R+7))*K,(Yc+Dy*(R+7))*K,
					J ? Teinte : Nuit,(J ? 2.f : 4.f)*K);
		}
		DrawRect(Nuit,(Xc-2)*K,(Yc-2)*K,4*K,4*K);
		DrawRect(Teinte,(Xc-1)*K,(Yc-1)*K,2*K,2*K);
		if (Charge > 0.f || Repos > 0.f)
		{
			DrawRect(Nuit,(Xc-42)*K,(Yc+28)*K,84*K,8*K);
			DrawRect(Teinte,(Xc-40)*K,(Yc+30)*K,80*K*(Repos>0.f ? 1.f-Repos : Charge),4*K);
			if (Charge>0.f) DrawRect(Ivoire,(Xc-13)*K,(Yc+27)*K,2*K,10*K);
		}
	}
	if (!bAide) return;

	const float X = W-500;
	Bloc(X, 30, 468, 534);
	Texte(TEXT("F5   Quartier local    /    F6   Quartier suivant"), X+20, 524, 18, 428, Or);
	Texte(TEXT("Ascensions   F2  Gramir   /   F3  Teoco   /   F4  Zima"), X+20, 495, 18, 428, Or);
	Texte(TEXT("COMMANDES     /     CLAVIER ET MANETTE"), X+20, 50, 19, 428, Or);
	const TCHAR* Actions[] = { TEXT("Marcher"), TEXT("Courir"), TEXT("Sauter   ×3"), TEXT("Changer de vue"), TEXT("Changer de héros"), TEXT("Viser"), TEXT("Charger, lâcher"), TEXT("Vol"), TEXT("Monter / descendre"), TEXT("Niveau de zone"), TEXT("Départ du lac"), TEXT("Quitter") };
	const TCHAR* Touches[] = { TEXT("ZQSD ou WASD  /  stick G"), TEXT("Maj  /  RT"), TEXT("Espace  /  A"), TEXT("V  /  clic stick D"), TEXT("H  /  LB"), TEXT("Clic droit  /  LT"), TEXT("Clic ou E  /  RB ou Y"), TEXT("F  /  croix gauche"), TEXT("Espace et Ctrl  /  A et B"), TEXT("Page haut, bas  /  croix haut, bas"), TEXT("L  /  croix droite"), TEXT("Échap") };
	static_assert(UE_ARRAY_COUNT(Actions) == UE_ARRAY_COUNT(Touches));
	for (int32 I = 0; I < UE_ARRAY_COUNT(Actions); ++I)
	{
		Texte(Actions[I], X+20, 88+I*27, 18, 158, Ivoire);
		Texte(Touches[I], X+190, 88+I*27, 18, 260, Or);
	}
	if (Zone)
	{
		Texte(FString::Printf(TEXT("− %s  (%s)     /     + %s  (%s)"),*Lz::NomFaction(Zone->FactionMoins),*Zone->PoleMoins,*Lz::NomFaction(Zone->FactionPlus),*Zone->PolePlus), X+20,430,18,428,Or);
		Bloc(32,142,560,466);
		Texte(Zone->Type.ToUpper()+TEXT("    /    CHRONIQUE"),50,158,18,522,Or);
		TArray<FString> Paragraphes;
		Zone->Recit.ParseIntoArrayLines(Paragraphes,true);
		float Y=193;
		for (const FString& Paragraphe : Paragraphes)
		{
			TArray<FString> Mots;
			Paragraphe.ParseIntoArrayWS(Mots);
			FString Ligne;
			for (const FString& Mot : Mots)
			{
				const FString Suite=Ligne.IsEmpty()?Mot:Ligne+TEXT(" ")+Mot;
				float Large=0,Hauteur=0;
				GetTextSize(Suite,Large,Hauteur,Police,1.f);
				if (!Ligne.IsEmpty() && Large*16.f>522.f*Hauteur)
				{
					Texte(Ligne,50,Y,16,522,Ivoire);
					Y+=19;
					Ligne=Mot;
				}
				else Ligne=Suite;
			}
			Texte(Ligne,50,Y,16,522,Ivoire);
			Y+=27;
		}
		Texte(Zone->TextePalier(), X+20, 458, 18, 428, Ivoire);
	}
}
