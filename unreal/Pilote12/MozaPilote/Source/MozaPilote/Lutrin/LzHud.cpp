#include "LzHud.h"
#include "LzModeLutrin.h"
#include "LzPlateau.h"
#include "LzTitan.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"

static const FLinearColor OR(0.93f, 0.78f, 0.48f), ENCRE(0.86f, 0.82f, 0.74f), PALE(0.55f, 0.52f, 0.47f);

FVector2D ALzHud::Souris() const { float x = 0, y = 0; if (PlayerOwner) PlayerOwner->GetMousePosition(x, y); return FVector2D(x, y); }
FString ALzHud::Clic(const FVector2D& E) const { for (int32 k = Boutons.Num() - 1; k >= 0; k--) if (Boutons[k].Zone.IsInside(E)) return Boutons[k].Id; return FString(); }
bool ALzHud::SurInterface(const FVector2D& E) const { for (const FBox2D& B : Panneaux) if (B.IsInside(E)) return true; return !Clic(E).IsEmpty(); }

void ALzHud::Panneau(float X, float Y, float W, float H, float Alpha)
{
	DrawRect(FLinearColor(.018f, .013f, .010f, Alpha), X, Y, W, H);
	const FLinearColor F(OR.R, OR.G, OR.B, .35f);
	DrawLine(X, Y, X + W, Y, F, 1.f); DrawLine(X, Y + H, X + W, Y + H, F, 1.f); DrawLine(X, Y, X, Y + H, F, 1.f); DrawLine(X + W, Y, X + W, Y + H, F, 1.f);
	Panneaux.Add(FBox2D(FVector2D(X, Y), FVector2D(X + W, Y + H)));
}
float ALzHud::Largeur(const FString& S, float Taille, UFont* Police)
{
	float w = 0, h = 0; GetTextSize(S, w, h, Police ? Police : GEngine->GetMediumFont(), Taille * Ech); return w;
}
void ALzHud::Texte(const FString& S, float X, float Y, const FLinearColor& C, float Taille, bool bCentre, UFont* Police)
{
	UFont* F = Police ? Police : GEngine->GetMediumFont();
	if (bCentre) X -= Largeur(S, Taille, F) * .5f;
	DrawText(S, FLinearColor(0, 0, 0, .7f * C.A), X + 1, Y + 1, F, Taille * Ech);
	DrawText(S, C, X, Y, F, Taille * Ech);
}
bool ALzHud::BoutonTexte(const FString& Id, const FString& S, float X, float Y, float W, float H, bool bChoisi, const FLinearColor& Pastille)
{
	const FBox2D Z(FVector2D(X, Y), FVector2D(X + W, Y + H)); const bool bSur = Z.IsInside(Souris());
	DrawRect(bChoisi ? FLinearColor(.16f, .11f, .05f, .95f) : FLinearColor(.04f, .03f, .02f, bSur ? .95f : .75f), X, Y, W, H);
	const FLinearColor Bord = bChoisi ? OR : FLinearColor(OR.R, OR.G, OR.B, bSur ? .7f : .25f);
	DrawLine(X, Y, X + W, Y, Bord); DrawLine(X, Y + H, X + W, Y + H, Bord); DrawLine(X, Y, X, Y + H, Bord); DrawLine(X + W, Y, X + W, Y + H, Bord);
	float Tx = X + W * .5f;
	if (Pastille.A > 0) { const float s = H * .42f; DrawRect(Pastille, X + 10 * Ech, Y + (H - s) * .5f, s, s); Tx += s * .5f; }
	Texte(S, Tx, Y + H * .5f - 11.f * Ech, bChoisi || bSur ? OR : ENCRE, 1.f, true);
	Boutons.Add({ Z, Id }); return bSur;
}

void ALzHud::DrawHUD()
{
	Super::DrawHUD();
	Boutons.Reset(); Panneaux.Reset(); ActionsVisibles.Reset();
	if (!Canvas) return;
	Ech = FMath::Max(.6f, Canvas->ClipY / 1080.f);
	ALzModeLutrin* M = GetWorld() ? GetWorld()->GetAuthGameMode<ALzModeLutrin>() : nullptr;
	if (!M || M->Partie.T.Num() == 0) { Texte(TEXT("Le lutrin : aucun monde chargé (unreal/Pilote12/Donnees/lutrin)."), 40, 40, ENCRE, 1.f); return; }
	if (M->bMenu) { Ech = FMath::Min(Canvas->ClipX / 840.f, Canvas->ClipY / 660.f); Menu(M); return; }
	Jeu(M);
	if (M->Partie.bFini) Fin(M);
}

/* Le menu de départ : votre faction, le nombre de rivaux, la durée, le monde (rosaces de la banque). */
void ALzHud::Menu(ALzModeLutrin* M)
{
	const float W = 780 * Ech, H = 560 * Ech, X = (Canvas->ClipX - W) * .5f, Y = (Canvas->ClipY - H) * .5f, E = Ech;
	Panneau(X, Y, W, H, .86f);
	Texte(TEXT("Les Royaumes Mosaïque"), X + W * .5f, Y + 26 * E, OR, 1.5f, true, GEngine->GetLargeFont());
	Texte(TEXT("Le lutrin"), X + W * .5f, Y + 74 * E, PALE, 1.f, true);
	float y = Y + 120 * E;
	Texte(TEXT("Votre faction"), X + 40 * E, y, PALE, .9f); y += 30 * E;
	const TArray<FLzFaction>& F = Lz::Factions();
	for (int32 k = 0; k < 6; k++)
	{
		const float bx = X + 40 * E + (k % 3) * 236 * E, by = y + (k / 3) * 50 * E;
		BoutonTexte(TEXT("fac:") + F[k].K, F[k].Nom, bx, by, 228 * E, 42 * E, M->ChoixFaction == F[k].K, F[k].Col);
	}
	for (const FLzFaction& Peuple : F)
		if (Peuple.K == M->ChoixFaction) Texte(Peuple.Devise, X + 40 * E, y + 103 * E, OR, 1.f);
	y += 144 * E;
	Texte(TEXT("Rivaux"), X + 40 * E, y, PALE, .9f);
	for (int32 n = 1; n <= 5; n++) BoutonTexte(FString::Printf(TEXT("riv:%d"), n), FString::FromInt(n), X + 200 * E + (n - 1) * 62 * E, y - 8 * E, 54 * E, 38 * E, M->ChoixRivaux == n);
	y += 56 * E;
	Texte(TEXT("Durée"), X + 40 * E, y, PALE, .9f);
	const int32 D[3] = { 10, 20, 0 }; const TCHAR* DN[3] = { TEXT("10 manches"), TEXT("20 manches"), TEXT("Sans fin") };
	for (int32 k = 0; k < 3; k++) BoutonTexte(FString::Printf(TEXT("duree:%d"), D[k]), DN[k], X + 200 * E + k * 150 * E, y - 8 * E, 142 * E, 38 * E, M->ChoixDuree == D[k]);
	y += 56 * E;
	Texte(TEXT("Monde"), X + 40 * E, y, PALE, .9f);
	BoutonTexte(TEXT("monde-"), TEXT("‹"), X + 200 * E, y - 8 * E, 44 * E, 38 * E, false);
	Texte(FString::Printf(TEXT("%s  (%d / %d)"), *M->Partie.MondeId, M->ChoixMonde + 1, M->Mondes.Num()), X + 200 * E + 190 * E, y, ENCRE, 1.f, true);
	BoutonTexte(TEXT("monde+"), TEXT("›"), X + 536 * E, y - 8 * E, 44 * E, 38 * E, false);
	BoutonTexte(TEXT("go"), TEXT("Commencer"), X + W * .5f - 130 * E, Y + H - 78 * E, 260 * E, 50 * E, true);
	Texte(TEXT("Entrée : commencer · F10 : quitter"), X + W * .5f, Y + H - 22 * E, PALE, .8f, true);
}

void ALzHud::Jeu(ALzModeLutrin* M)
{
	FLzPartie& P = M->Partie; const float E = Ech; const int32 Hu = P.Humain();
	ALzTitan* Ti = Cast<ALzTitan>(GetOwningPawn()); ALzPlateau* Pl = M->Plateau();
	const int32 Carte = Ti ? Ti->Carte() : 1;
	// étiquettes posées sur le plateau
	if (Pl)
	{
		auto Ecran = [&](int32 i, float Dz, FVector2D& S) { const FVector W = Pl->GetActorTransform().TransformPosition(Pl->Monde(P.T[i].C, Pl->Sommet(i) + Dz)); const FVector Pr = Project(W); S = FVector2D(Pr.X, Pr.Y); return Pr.Z > 0 && S.X > 0 && S.Y > 0 && S.X < Canvas->ClipX && S.Y < Canvas->ClipY; };
		TArray<FLzCible> Ci = P.Cibles();
		if (Ci.Num())
		{
			for (const FLzCible& c : Ci)
			{
				FVector2D S; if (!Ecran(c.I, 60.f, S)) continue;
				const FLinearColor Col = P.Own[c.I] == Hu ? FLinearColor(.4f, .65f, 1.f) : c.bBon ? FLinearColor(.45f, 1.f, .55f) : FLinearColor(1.f, .4f, .32f);
				const float w = Largeur(c.Texte, 1.1f) + 16 * E; DrawRect(FLinearColor(0, 0, 0, .7f), S.X - w * .5f, S.Y - 14 * E, w, 28 * E);
				Texte(c.Texte, S.X, S.Y - 12 * E, Col, 1.1f, true);
			}
		}
		else if (Carte == 2)
		{
			// vue rapprochée : le nom des zones, et la réserve de nos Antres et Donjons
			for (int32 i = 0; i < P.T.Num(); i++)
			{
				FVector2D S; if (!Ecran(i, 30.f, S)) continue;
				if (P.T[i].bMort)
				{
					if (P.PeutPurifier(i)) Texte(TEXT("Purifier"), S.X, S.Y + 20 * E, FLinearColor(.91f,.7f,1.f), .87f, true);
					continue;
				}
				Texte(P.T[i].Nom, S.X, S.Y + 20 * E, FLinearColor(ENCRE.R, ENCRE.G, ENCRE.B, .9f), .75f, true);
				if (P.Own[i] == Hu && (P.T[i].Type == TEXT("ANT") || P.T[i].Type == TEXT("DON"))) { const int32* St = P.Stock.Find(i); Texte(FString::Printf(TEXT("réserve %d"), St ? *St : 0), S.X, S.Y + 40 * E, OR, .7f, true); }
			}
		}
		else if (Carte == 0)
		{
			// vue du monde : le nom de chaque royaume sur sa fleur
			for (int32 n = 0; n < P.Joueurs.Num(); n++)
			{
				FVector2D C = FVector2D::ZeroVector; int32 Nb = 0; for (int32 i = 0; i < P.T.Num(); i++) if (P.Own[i] == n) { C += P.T[i].C; Nb++; }
				if (!Nb) continue;
				const FVector Pr = Project(Pl->GetActorTransform().TransformPosition(Pl->Monde(C / Nb, 300.f)));
				Texte(Lz::NomFaction(P.Joueurs[n].K), Pr.X, Pr.Y, Lz::Couleur(P.Joueurs[n].K) * .5f + FLinearColor(.5f, .5f, .5f, .5f), 1.1f, true, GEngine->GetLargeFont());
			}
		}
	}
	// bandeau du haut
	Panneau(0, 0, Canvas->ClipX, 46 * E, .7f);
	const FString Qui = P.bFini ? FString(TEXT("Partie terminée")) : P.Joueurs[P.Tour].bIA ? Lz::NomFaction(P.Joueurs[P.Tour].K) + TEXT(" jouent…") : FString(TEXT("À vous de jouer"));
	Texte(FString::Printf(TEXT("Le lutrin   ·   Manche %d%s   ·   %s"), FMath::Min(P.TourNum, P.Duree ? P.Duree : P.TourNum), P.Duree ? *FString::Printf(TEXT(" / %d"), P.Duree) : TEXT(""), *Qui), 20 * E, 12 * E, ENCRE, 1.f);
	float x = Canvas->ClipX - 230 * E;
	BoutonTexte(TEXT("menu"), TEXT("Menu"), x, 6 * E, 100 * E, 34 * E, false); BoutonTexte(TEXT("quitter"), TEXT("Quitter"), x + 110 * E, 6 * E, 100 * E, 34 * E, false);
	x -= 20 * E;
	for (int32 n = P.Joueurs.Num() - 1; n >= 0; n--)
	{
		const FString S = FString::Printf(TEXT("%d"), P.Compte(n)); const float w = Largeur(S, 1.f) + 34 * E; x -= w;
		DrawRect(Lz::Couleur(P.Joueurs[n].K), x, 15 * E, 16 * E, 16 * E);
		if (n == P.Tour && !P.bFini) DrawLine(x, 36 * E, x + w - 10 * E, 36 * E, OR, 2.f);
		Texte(S, x + 22 * E, 12 * E, n == Hu ? OR : ENCRE, 1.f);
	}
	// fiche de la tuile visée et sa liste d'actions
	if (P.T.IsValidIndex(P.Sel))
	{
		const FLzTuile& t = P.T[P.Sel]; const int32 o = P.Own[P.Sel]; const int32 Nv = P.Niv[P.Sel];
		const TArray<FLzAction> A = P.ActionsDe(P.Sel);
		const float W = 400 * E, X = Canvas->ClipX - W - 18 * E, Y = 64 * E, H = (296 + A.Num() * 64 + (P.Mode.IsEmpty() ? 0 : 70)) * E;
		Panneau(X, Y, W, H);
		float y = Y + 16 * E;
		Texte(t.Nom, X + 20 * E, y, OR, 1.15f, false, GEngine->GetLargeFont()); y += 44 * E;
		Texte(Lz::NomType(t.Type) + (t.Biome.IsEmpty() ? FString() : TEXT("  ·  ") + t.Biome), X + 20 * E, y, PALE, .85f); y += 30 * E;
		const FString Fz = P.FacZone(P.Sel);
		FString Zone = t.bMort ? FString(TEXT("L'Ombre · faction sauvage")) : Fz == TEXT("Neutre")
			? FString::Printf(TEXT("0 Neutre    ·    − %s"), *Lz::NomFaction(t.Moins))
			: FString::Printf(TEXT("%s, niveau %+d"), *Lz::NomFaction(Fz), Nv);
		DrawRect(Lz::Couleur(Fz), X + 20 * E, y + 5 * E, 12 * E, 12 * E); Texte(Zone, X + 40 * E, y, ENCRE, .85f); y += 28 * E;
		// l'autre pôle : la faction vers laquelle la tuile se retourne si son niveau passe de l'autre côté de 0
		if (!t.bMort && Nv == 0)
		{
			Texte(TEXT("+ ") + Lz::NomFaction(t.Plus), X + 40 * E, y, PALE, .85f);
			y += 26 * E;
		}
		else if (!t.bMort)
		{
			const FString Autre = Nv > 0 ? t.Moins : t.Plus;
			DrawRect(Lz::Couleur(Autre), X + 22 * E, y + 7 * E, 8 * E, 8 * E);
			Texte(FString::Printf(TEXT("Autre face %s %s"), Nv > 0 ? TEXT("−") : TEXT("+"), *Lz::NomFaction(Autre)), X + 40 * E, y, PALE, .78f);
			y += 26 * E;
		}
		// 13 déc. (« pour la démo, je veux un contrôle pour changer le niveau ») : − et + (ou Page bas / Page haut)
		if (!t.bMort)
		{
			BoutonTexte(TEXT("niv-"), TEXT("−"), X + 20 * E, y, 40 * E, 30 * E, false);
			Texte(FString::Printf(TEXT("niveau %+d"), Nv), X + 112 * E, y + 4 * E, ENCRE, .9f, true);
			BoutonTexte(TEXT("niv+"), TEXT("+"), X + 164 * E, y, 40 * E, 30 * E, false);
			Texte(TEXT("démo · Page bas / Page haut"), X + 216 * E, y + 6 * E, PALE, .7f);
			y += 40 * E;
		}
		const FString Tenue = o >= 0 ? TEXT("Tenue par ") + Lz::NomFaction(P.Joueurs[o].K) : o == -1 ? (P.Accessible(P.Sel, Hu) ? FString(TEXT("Libre, à portée de votre royaume")) : FString(TEXT("Libre, hors de portée"))) : FString(TEXT("Morte"));
		if (o >= 0) DrawRect(Lz::Couleur(P.Joueurs[o].K), X + 20 * E, y + 5 * E, 12 * E, 12 * E);
		if (t.bMort)
		{
			const bool bVoisine = t.V.ContainsByPredicate([&P, Hu](int32 Voisine) { return P.Own.IsValidIndex(Voisine) && P.Own[Voisine] == Hu; });
			Texte(bVoisine ? TEXT("À la frontière de votre royaume") : TEXT("Hors de portée de votre royaume"), X + 20 * E, y, ENCRE, .85f);
		}
		else Texte(Tenue, X + 40 * E, y, ENCRE, .85f);
		y += 30 * E;
		{
			const FString Ed = P.EtatDonjon(P.Sel);
			if (!Ed.IsEmpty()) { Texte(TEXT("État : ") + Ed, X + 20 * E, y, FLinearColor(.6f, .8f, 1.f), .78f); y += 26 * E; }
		}
		if (t.bMort) Texte(TEXT("Purification à la place des prises du tour"), X + 20 * E, y, PALE, .8f);
		else Texte(FString::Printf(TEXT("Force de la tuile %d"), P.ForceTuile(P.Sel)), X + 20 * E, y, PALE, .8f);
		if (t.Type == TEXT("CIT") && Fz != TEXT("Neutre") && !t.bMort) Texte(FString::Printf(TEXT("Commandement : %s, +1 force aux bêtes, +1 défense"), *Lz::NomFaction(Fz)), X + 20 * E, y + 22 * E, OR, .75f);
		y += 48 * E;
		for (int32 k = 0; k < A.Num(); k++)
		{
			ActionsVisibles.Add(A[k].Id);
			BoutonTexte(TEXT("act:") + A[k].Id, FString::Printf(TEXT("%d   %s"), k + 1, *A[k].Titre), X + 20 * E, y, W - 40 * E, 36 * E, false);
			Texte(A[k].Sous, X + 34 * E, y + 38 * E, PALE, .75f); y += 64 * E;
		}
		if (!P.Mode.IsEmpty())
		{
			Texte(P.Mode == TEXT("soutiens") ? TEXT("Touchez la tuile à soutenir ou à attaquer") : TEXT("Touchez la tuile qui attaque"), X + 20 * E, y, OR, .85f); y += 30 * E;
			BoutonTexte(TEXT("annuler"), TEXT("Annuler (Échap)"), X + 20 * E, y, 200 * E, 32 * E, false);
		}
		if (const FLzChronique* Fiche = t.bMort ? nullptr : P.Chroniques.Find(t.Id))
		{
			Texte(TEXT("Maintenir C pour lire la chronique"), X+18*E, Y+H+5*E, OR, .87f);
			if (PlayerOwner && PlayerOwner->IsInputKeyDown(EKeys::C))
			{
				const float Large = FMath::Min(840.f * E, Canvas->ClipX - 60.f * E);
				const float Gauche = (Canvas->ClipX - Large) * .5f;
				const float Haut = 108.f * E;
				Panneau(Gauche, Haut, Large, Canvas->ClipY - 220.f * E, .99f);
				const float Marge = 28.f * E;
				const float Colonne = Large - 2.f * Marge;
				float LigneY = Haut + Marge;
				auto Paragraphe = [&](const FString& Corps, const FLinearColor& Couleur)
				{
					TArray<FString> Mots;
					Corps.ParseIntoArrayWS(Mots);
					FString Ligne;
					auto Ecrire = [&]() {
						Texte(Ligne, Gauche + Marge, LigneY, Couleur, .97f);
						LigneY += 27.f * E;
					};
					for (const FString& Mot : Mots)
					{
						if (!Ligne.IsEmpty() && Largeur(Ligne + TEXT(" ") + Mot, .97f) > Colonne)
						{
							Ecrire();
							Ligne.Reset();
						}
						if (!Ligne.IsEmpty()) Ligne += TEXT(" ");
						Ligne += Mot;
					}
					if (!Ligne.IsEmpty()) Ecrire();
					LigneY += 10.f * E;
				};
				Paragraphe(Fiche->Nom, OR);
				if (Fiche->Paliers.Num()==5)
					Paragraphe(Fiche->Paliers[Nv<=-6?0:Nv<0?1:Nv==0?2:Nv<6?3:4], OR);
				TArray<FString> Paragraphes;
				Fiche->Recit.ParseIntoArrayLines(Paragraphes, true);
				for (const FString& Corps : Paragraphes) Paragraphe(Corps, ENCRE);
			}
		}
	}
	// fin du tour et aide
	if (!P.bFini && !P.Joueurs[P.Tour].bIA) BoutonTexte(TEXT("fin"), TEXT("Fin du tour   (Espace)"), Canvas->ClipX - 300 * E, Canvas->ClipY - 70 * E, 280 * E, 50 * E, true);
	Texte(TEXT("Clic : viser   ·   ZQSD : glisser   ·   Molette : approcher   ·   Clic droit glissé : tourner   ·   Tab : carte suivante   ·   1 à 4 : actions"), 20 * E, Canvas->ClipY - 34 * E, PALE, .75f);
	if (M->AgeMessage < 2.5f) Texte(M->Message, Canvas->ClipX * .5f, Canvas->ClipY - 110 * E, FLinearColor(OR.R, OR.G, OR.B, FMath::Clamp(2.5f - M->AgeMessage, 0.f, 1.f)), 1.f, true);
	const int32 Repos = P.AntresAuRepos().Num();
	if (Repos && FMath::Fmod(GetWorld()->GetTimeSeconds(), 1.1f) < .8f) Texte(FString::Printf(TEXT("%d Antre%s sans ordre d'attaque"), Repos, Repos > 1 ? TEXT("s") : TEXT("")), 20 * E, 84 * E, FLinearColor(1.f, .65f, .2f), .9f);
	const int32 DonSo = P.DonjonsSansOrdre().Num();
	if (DonSo && FMath::Fmod(GetWorld()->GetTimeSeconds(), 1.1f) < .8f) Texte(FString::Printf(TEXT("%d Donjon%s sans ordre d'attaque"), DonSo, DonSo > 1 ? TEXT("s") : TEXT("")), 20 * E, 156 * E, FLinearColor(.45f, .7f, 1.f), .9f);
	const int32 DonSb = P.DonjonsSansBete().Num();
	if (DonSb) Texte(FString::Printf(TEXT("%d Donjon%s qu'aucune Antre n'envoie"), DonSb, DonSb > 1 ? TEXT("s") : TEXT("")), 20 * E, 180 * E, FLinearColor(.6f, .78f, 1.f), .85f);
	const int32 Cm = P.CitadellesAMonter().Num();
	if (Cm) Texte(FString::Printf(TEXT("Première action : monter votre Citadelle (%d au niveau 0, sans commandement)"), Cm), 20 * E, 132 * E, OR, .9f);
	const int32 Dev = P.AntresADevelopper().Num();
	if (Dev) Texte(FString::Printf(TEXT("%d Antre%s à développer (niveau 0 : Hobbits)"), Dev, Dev > 1 ? TEXT("s") : TEXT("")), 20 * E, 108 * E, FLinearColor(.6f, 1.f, .65f), .9f);
	const TCHAR* NomCarte[3] = { TEXT("Carte du monde"), TEXT("Carte de gestion"), TEXT("Vue rapprochée") };
	Texte(NomCarte[FMath::Clamp(Carte, 0, 2)], 20 * E, 58 * E, PALE, .8f);
}

void ALzHud::Fin(ALzModeLutrin* M)
{
	FLzPartie& P = M->Partie; const float E = Ech;
	TArray<int32> Cl; for (int32 n = 0; n < P.Joueurs.Num(); n++) Cl.Add(n);
	Cl.Sort([&P](int32 a, int32 b) { const int32 ga = P.PlusGrand(a), gb = P.PlusGrand(b); return ga != gb ? ga > gb : P.Compte(a) > P.Compte(b); });
	const float W = 520 * E, H = (170 + Cl.Num() * 40) * E, X = (Canvas->ClipX - W) * .5f, Y = (Canvas->ClipY - H) * .5f;
	Panneau(X, Y, W, H, .9f);
	Texte(Cl[0] == P.Humain() ? TEXT("Votre royaume l'emporte") : Lz::NomFaction(P.Joueurs[Cl[0]].K) + TEXT(" l'emportent"), X + W * .5f, Y + 22 * E, OR, 1.2f, true, GEngine->GetLargeFont());
	float y = Y + 80 * E;
	for (int32 n : Cl)
	{
		DrawRect(Lz::Couleur(P.Joueurs[n].K), X + 40 * E, y + 5 * E, 14 * E, 14 * E);
		Texte(FString::Printf(TEXT("%s   ·   %d tuiles   ·   plus grand royaume d'un tenant : %d"), *Lz::NomFaction(P.Joueurs[n].K), P.Compte(n), P.PlusGrand(n)), X + 64 * E, y, ENCRE, .85f); y += 40 * E;
	}
	BoutonTexte(TEXT("menu"), TEXT("Nouvelle partie"), X + W * .5f - 120 * E, Y + H - 64 * E, 240 * E, 44 * E, true);
}
