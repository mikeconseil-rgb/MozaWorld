#include "LzPartie.h"
#include "Templates/Function.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

const TCHAR* Lz::ROUE[6] = { TEXT("Feu"), TEXT("Pierre"), TEXT("Vent"), TEXT("Glace"), TEXT("Eau"), TEXT("Sève") };

static FLinearColor Hex(const TCHAR* H) { return FLinearColor::FromSRGBColor(FColor::FromHex(H)); }

const TArray<FLzFaction>& Lz::Factions()
{
	static const TArray<FLzFaction> F = {
		{ TEXT("Feu"),    TEXT("Les Braisiers"),          Hex(TEXT("e0643a")) },
		{ TEXT("Pierre"), TEXT("L'Ordre du Socle"),       Hex(TEXT("c4407e")) },
		{ TEXT("Vent"),   TEXT("La Compagnie des Vents"), Hex(TEXT("b9a6f0")) },
		{ TEXT("Glace"),  TEXT("La Veille Blanche"),      Hex(TEXT("8fd0f5")) },
		{ TEXT("Eau"),    TEXT("La Ligue des Marées"),    Hex(TEXT("2f8fd0")) },
		{ TEXT("Sève"),   TEXT("Le Cercle des Racines"),  Hex(TEXT("62b544")) },
		{ TEXT("Ombre"),  TEXT("L'Ombre"),                Hex(TEXT("7a4a9a")) } };
	return F;
}
FLinearColor Lz::Couleur(const FString& K)
{
	for (const FLzFaction& F : Factions()) if (F.K == K) return F.Col;
	return Hex(TEXT("b9ab8c")); // neutre : ivoire terne
}
FString Lz::NomFaction(const FString& K)
{
	for (const FLzFaction& F : Factions()) if (F.K == K) return F.Nom;
	return TEXT("Neutre");
}
FString Lz::NomType(const FString& Ty)
{
	if (Ty == TEXT("CIT")) return TEXT("Citadelle");
	if (Ty == TEXT("DON")) return TEXT("Donjon");
	if (Ty == TEXT("ANT")) return TEXT("Antre");
	if (Ty == TEXT("MAR")) return TEXT("Assemblée");
	return TEXT("Ressource");
}

static const int32 COUT_BETE = 2, BONUS_PRIS = 2, FORCE_BASE = 2;

bool FLzPartie::Charger(const FString& Fichier)
{
	FString Texte; TSharedPtr<FJsonObject> R;
	if (!FFileHelper::LoadFileToString(Texte, *Fichier) || !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texte), R) || !R.IsValid()) return false;
	MondeId = R->GetStringField(TEXT("id"));
	T.Reset(); Aretes.Reset();
	for (const TSharedPtr<FJsonValue>& V : R->GetArrayField(TEXT("tuiles")))
	{
		const TSharedPtr<FJsonObject> O = V->AsObject(); FLzTuile t;
		t.Id = O->GetStringField(TEXT("id")); t.Nom = O->GetStringField(TEXT("nom")); t.Type = O->GetStringField(TEXT("type"));
		t.Biome = O->GetStringField(TEXT("biome")); t.Plus = O->GetStringField(TEXT("plus")); t.Moins = O->GetStringField(TEXT("moins"));
		t.Roy = (int32)O->GetNumberField(TEXT("roy")); t.bMort = O->GetBoolField(TEXT("mort")); t.R = O->GetNumberField(TEXT("r"));
		const TArray<TSharedPtr<FJsonValue>>& C = O->GetArrayField(TEXT("c")); t.C = FVector2D(C[0]->AsNumber(), C[1]->AsNumber());
		for (const TSharedPtr<FJsonValue>& Q : O->GetArrayField(TEXT("p"))) { const TArray<TSharedPtr<FJsonValue>>& A = Q->AsArray(); t.P.Add(FVector2D(A[0]->AsNumber(), A[1]->AsNumber())); }
		for (const TSharedPtr<FJsonValue>& Q : O->GetArrayField(TEXT("v"))) t.V.AddUnique((int32)Q->AsNumber());
		T.Add(MoveTemp(t));
	}
	// Un export ancien ou corrompu ne doit pas permettre un accès hors tableau.
	for (int32 i = 0; i < T.Num(); ++i)
		for (int32 v : T[i].V)
			if (!T.IsValidIndex(v) || v == i || !T[v].V.Contains(i)) { T.Reset(); return false; }
	// arêtes partagées (pour les contours de synergie), retrouvées comme sur le web : sommets arrondis
	TMap<FString, TArray<TPair<int32, int32>>> E;
	auto Cle = [](const FVector2D& q) { return FString::Printf(TEXT("%d,%d"), (int32)FMath::RoundToInt(q.X), (int32)FMath::RoundToInt(q.Y)); };
	for (int32 i = 0; i < T.Num(); i++) for (int32 k = 0; k < T[i].P.Num(); k++)
	{
		const FString A = Cle(T[i].P[k]), B = Cle(T[i].P[(k + 1) % T[i].P.Num()]);
		E.FindOrAdd(A < B ? A + TEXT("|") + B : B + TEXT("|") + A).Add(TPair<int32, int32>(i, k));
	}
	for (const auto& Kv : E) if (Kv.Value.Num() == 2 && Kv.Value[0].Key != Kv.Value[1].Key)
	{
		const FLzTuile& t = T[Kv.Value[0].Key]; const int32 k = Kv.Value[0].Value;
		Aretes.Add({ Kv.Value[0].Key, Kv.Value[1].Key, t.P[k], t.P[(k + 1) % t.P.Num()] });
	}
	return T.Num() > 0;
}

TMap<FString, int32> FLzPartie::FleursDepart() const
{
	TMap<int32, FString> ParFleur;
	for (const FLzTuile& t : T)
	{
		if (t.Roy < 0 || t.bMort) continue;
		const FString* F = ParFleur.Find(t.Roy);
		if (F && *F != t.Plus) return {}; // une fleur ne peut mélanger ses pôles +
		ParFleur.Add(t.Roy, t.Plus);
	}
	TMap<FString, int32> R;
	for (const auto& Kv : ParFleur)
	{
		bool bConnu = false;
		for (const TCHAR* K : Lz::ROUE) if (Kv.Value == K) bConnu = true;
		if (!bConnu || R.Contains(Kv.Value)) return {};
		R.Add(Kv.Value, Kv.Key);
	}
	return R;
}

bool FLzPartie::Commencer(const FString& Fac, int32 NbRivaux, int32 DureeTours, FRandomStream& H)
{
	const TMap<FString, int32> Fleurs = FleursDepart();
	if (!Fleurs.Contains(Fac) || NbRivaux < 0 || NbRivaux >= Fleurs.Num() || DureeTours < 0) return false;
	// Ordre stable, puis tirage des seules fleurs présentes pour les rivaux.
	TArray<FString> Autres;
	for (const TCHAR* K : Lz::ROUE) if (Fac != K && Fleurs.Contains(K)) Autres.Add(K);
	for (int32 i = Autres.Num() - 1; i > 0; i--) Autres.Swap(i, H.RandRange(0, i));
	Joueurs.Reset(); Joueurs.Add({ Fac, false });
	for (int32 k = 0; k < NbRivaux; k++) Joueurs.Add({ Autres[k], true });
	TMap<int32, int32> Proprietaires;
	for (int32 n = 0; n < Joueurs.Num(); ++n) Proprietaires.Add(Fleurs.FindChecked(Joueurs[n].K), n);
	{
		// distance en cases depuis les fleurs des royaumes en jeu ; l'Ombre trop proche se dissipe
		TArray<int32> D; D.Init(MAX_int32, T.Num()); TArray<int32> F;
		for (int32 i = 0; i < T.Num(); i++) if (!T[i].bMort && T[i].Roy >= 0) { D[i] = 0; F.Add(i); }
		for (int32 d = 1; d < OmbreDistance && F.Num(); d++)
		{
			TArray<int32> Nx; for (int32 u : F) for (int32 w : T[u].V) if (D[w] == MAX_int32) { D[w] = d; Nx.Add(w); }
			F = MoveTemp(Nx);
		}
		for (int32 i = 0; i < T.Num(); i++) if (T[i].bMort && D[i] < OmbreDistance) T[i].bMort = false;
	}
	Own.SetNum(T.Num()); Niv.SetNum(T.Num());
	for (int32 i = 0; i < T.Num(); i++)
	{
		const int32* n = Proprietaires.Find(T[i].Roy);
		Own[i] = T[i].bMort ? -2 : (n ? *n : -1);
		// 28 nov. (« pour le test, toutes les zones sont niveau 3, + ou − au hasard », puis « une zone sur 6 » au niveau 0)
		Niv[i] = T[i].bMort ? 0 : (H.FRand() < 1.f / 6.f ? 0 : (H.FRand() < .5f ? 3 : -3));
	}
	// 13 déc. (« première action à faire : monter sa Citadelle ») : les Citadelles des fleurs de départ commencent au niveau 0
	for (int32 i = 0; i < T.Num(); i++) if (T[i].Roy >= 0 && !T[i].bMort && T[i].Type == TEXT("CIT")) Niv[i] = 0;
	Liens.Reset(); Liens.SetNum(Joueurs.Num()); Betes.Reset(); Stock.Reset();
	for (int32 n = 0; n < Joueurs.Num(); n++) LiensAuto(n, true);
	Tour = 0; TourNum = 1; Duree = DureeTours; IdBete = 0; bFini = false; FinChoix(); Refus.Reset(); Prises.Reset(); Armements.Reset();
	Sel = -1; for (int32 i = 0; i < T.Num(); i++) if (Accessible(i, 0)) { Sel = i; break; }
	Version++;
	return true;
}

FString FLzPartie::FacZone(int32 i) const
{
	const int32 n = Niv.IsValidIndex(i) ? Niv[i] : 0;
	if (T[i].bMort) return TEXT("Ombre");
	return n > 0 ? T[i].Plus : n < 0 ? T[i].Moins : FString(TEXT("Neutre"));
}
int32 FLzPartie::Humain() const { for (int32 k = 0; k < Joueurs.Num(); k++) if (!Joueurs[k].bIA) return k; return 0; }

/* Règle 1 : on ne prend qu'une tuile libre qui touche son royaume. */
bool FLzPartie::Accessible(int32 i, int32 n) const
{
	if (Own[i] != -1 || T[i].bMort) return false;
	for (int32 v : T[i].V) if (Own[v] == n) return true;
	return false;
}
/* 29 nov. (« 1 ») : une bête peut aussi prendre une tuile adverse qui touche votre royaume. */
bool FLzPartie::Visable(int32 i, int32 n) const
{
	if (T[i].bMort || Own[i] == n || Own[i] < -1) return false;
	for (int32 v : T[i].V) if (Own[v] == n) return true;
	return false;
}
/* 13 déc. (utilisateur) : la Citadelle « prend un rôle de commandement » : « un bonus à la faction de la Citadelle », « bonus 1 et 2 ».
   Chaque Citadelle tenue donne, à la faction de sa zone : +1 de force à vos bêtes de cette faction, et +1 de défense à vos tuiles
   de cette faction (un rival doit apporter 1 de force de plus pour les prendre). Plusieurs Citadelles s'additionnent. */
int32 FLzPartie::BonusCitadelle(int32 n, const FString& Fac) const
{
	if (n < 0 || Fac == TEXT("Neutre") || Fac == TEXT("Ombre")) return 0;
	int32 b = 0; for (int32 i = 0; i < T.Num(); i++) if (Own[i] == n && T[i].Type == TEXT("CIT") && FacZone(i) == Fac) b++;
	return b;
}
int32 FLzPartie::BesoinDe(int32 i, int32 n) const
{
	int32 m = 0; for (int32 v : T[i].V) if (Own[v] == n && T[v].Type == TEXT("MAR")) m++;
	const int32 Def = (Own[i] >= 0 && Own[i] != n) ? BonusCitadelle(Own[i], FacZone(i)) : 0;
	return FMath::Max(1, ForceTuile(i) - m) + Def;
}
int32 FLzPartie::ForceBete(int32 a, int32 d) const
{
	// 13 déc. (« ce Hobbit est très faible ») : force 1, et un Donjon ne lui ajoute que 1 (provisoire)
	if (Niv[a] == 0) return d < 0 ? 1 : 2;
	const int32 Cit = BonusCitadelle(Own[a], FacZone(a));
	if (d < 0) return FMath::DivideAndRoundUp(ForceTuile(a), 2) + Cit;
	const int32* S = Stock.Find(d);
	return ForceTuile(a) + ForceTuile(d) + FMath::Min(BONUS_PRIS, S ? *S : 0) + Cit;
}
int32 FLzPartie::ForceDon(int32 d, int32 n) const
{
	int32 m = 0;
	for (const auto& Kv : Liens[n]) if (Kv.Value == d && T[Kv.Key].Type == TEXT("ANT") && Own[Kv.Key] == n) m = FMath::Max(m, ForceBete(Kv.Key, d));
	return m;
}
bool FLzPartie::LienOk(int32 De, int32 Vers, int32 n) const
{
	if (!T.IsValidIndex(De) || !T.IsValidIndex(Vers) || !Own.IsValidIndex(De) || !Own.IsValidIndex(Vers) || De == Vers || Own[De] != n || T[De].bMort || T[Vers].bMort) return false;
	const FString& a = T[De].Type; const FString& tv = T[Vers].Type;
	if (a == TEXT("RES")) return Own[Vers] == n && (tv == TEXT("ANT") || tv == TEXT("DON"));
	if (a == TEXT("ANT")) return (Own[Vers] == n && tv == TEXT("DON")) || (Niv[De] != 0 && Visable(Vers, n));
	if (a == TEXT("DON")) return Visable(Vers, n);
	return false;
}
/* 28 nov. soir : « le soutien passe obligatoirement par nos tuiles » : chemin le plus court à travers vos tuiles. */
bool FLzPartie::Chemin(int32 De, int32 Vers, int32 n, TArray<int32>& Ch) const
{
	Ch.Reset();
	if (!T.IsValidIndex(De) || !T.IsValidIndex(Vers) || !Own.IsValidIndex(De) || !Own.IsValidIndex(Vers) || Own[De] != n || T[Vers].bMort) return false;
	if (De == Vers) return true;
	TMap<int32, int32> Par; Par.Add(De, -1); TArray<int32> F = { De };
	while (F.Num())
	{
		TArray<int32> Nx;
		for (int32 u : F) for (int32 w : T[u].V)
		{
			if (Par.Contains(w)) continue;
			if (w == Vers) { Ch.Add(w); int32 x = u; while (x != De) { Ch.Insert(x, 0); x = Par[x]; } return true; }
			if (Own[w] == n) { Par.Add(w, u); Nx.Add(w); }
		}
		F = MoveTemp(Nx);
	}
	return false;
}
int32 FLzPartie::Compte(int32 n) const { int32 c = 0; for (int32 o : Own) if (o == n) c++; return c; }
int32 FLzPartie::PlusGrand(int32 n) const
{
	TSet<int32> Vu; int32 Best = 0;
	for (int32 i = 0; i < T.Num(); i++)
	{
		if (Own[i] != n || Vu.Contains(i)) continue;
		int32 c = 0; TArray<int32> St = { i }; Vu.Add(i);
		while (St.Num()) { const int32 k = St.Pop(); c++; for (int32 v : T[k].V) if (Own[v] == n && !Vu.Contains(v)) { Vu.Add(v); St.Add(v); } }
		Best = FMath::Max(Best, c);
	}
	return Best;
}

TArray<TArray<int32>> FLzPartie::Synergies() const
{
	TArray<TArray<int32>> L; TSet<int32> Vu;
	auto Cle = [this](int32 i) -> FString { const int32 o = Own[i]; if (o < 0 || T[i].bMort) return FString(); const FString f = FacZone(i); return f == TEXT("Neutre") ? FString() : FString::FromInt(o) + f; };
	for (int32 i = 0; i < T.Num(); i++)
	{
		const FString K = Cle(i); if (K.IsEmpty() || Vu.Contains(i)) continue;
		TArray<int32> M, St = { i }; Vu.Add(i);
		while (St.Num()) { const int32 k = St.Pop(); M.Add(k); for (int32 v : T[k].V) if (!Vu.Contains(v) && Cle(v) == K) { Vu.Add(v); St.Add(v); } }
		if (M.Num() >= 3) L.Add(MoveTemp(M));
	}
	return L;
}

/* 13 déc. (« si une Antre n'a pas déployé son attaque, elle doit nous l'indiquer, en clignotant peut-être ») */
TArray<int32> FLzPartie::AntresAuRepos() const
{
	TArray<int32> L; if (!Joueurs.Num() || bFini) return L; const int32 n = Humain();
	for (int32 i = 0; i < T.Num(); i++)
	{
		if (Own[i] != n || T[i].Type != TEXT("ANT") || Niv[i] == 0) continue;   // au niveau 0 : à développer, pas « au repos »
		const int32* v = Liens[n].Find(i);
		if (!v || !LienOk(i, *v, n) || !Relie(i, *v, n)) L.Add(i);
	}
	return L;
}

/* 13 déc. (« on préfère les laisser là à rien faire. Donc signaler une Antre à développer ») : nos Antres au niveau 0 */
TArray<int32> FLzPartie::AntresADevelopper() const
{
	TArray<int32> L; if (!Joueurs.Num() || bFini) return L; const int32 n = Humain();
	for (int32 i = 0; i < T.Num(); i++) if (Own[i] == n && T[i].Type == TEXT("ANT") && Niv[i] == 0) L.Add(i);
	return L;
}

/* 13 déc. (« affiche également un état pour les Donjons ») : comme les Antres, nos Donjons disent où ils en sont.
   Sans ordre : aucune cible, ou la ligne est coupée (les bêtes armées attendent). Sans bête : aucune de nos Antres ne l'envoie. */
TArray<int32> FLzPartie::DonjonsSansOrdre() const
{
	TArray<int32> L; if (!Joueurs.Num() || bFini) return L; const int32 n = Humain();
	for (int32 i = 0; i < T.Num(); i++)
	{
		if (Own[i] != n || T[i].Type != TEXT("DON")) continue;
		const int32* v = Liens[n].Find(i);
		if (!v || !LienOk(i, *v, n) || !Relie(i, *v, n)) L.Add(i);
	}
	return L;
}
TArray<int32> FLzPartie::DonjonsSansBete() const
{
	TArray<int32> L; if (!Joueurs.Num() || bFini) return L; const int32 n = Humain();
	for (int32 i = 0; i < T.Num(); i++)
	{
		if (Own[i] != n || T[i].Type != TEXT("DON")) continue;
		bool bNourri = false;
		for (const auto& Kv : Liens[n]) if (Kv.Value == i && T[Kv.Key].Type == TEXT("ANT") && LienOk(Kv.Key, i, n) && Relie(Kv.Key, i, n)) { bNourri = true; break; }
		if (!bNourri) for (const FLzBete& b : Betes) if (b.N == n && !b.bMort && (b.Pos == i || b.Vers == i)) { bNourri = true; break; }
		if (!bNourri) L.Add(i);
	}
	return L;
}
FString FLzPartie::EtatDonjon(int32 i) const
{
	if (!T.IsValidIndex(i) || T[i].Type != TEXT("DON") || !Joueurs.Num() || bFini || Own[i] != Humain()) return FString();
	const int32 n = Humain(); int32 Armees = 0; for (const FLzBete& b : Betes) if (b.N == n && !b.bMort && b.Pos == i && b.bArme) Armees++;
	const bool bSansOrdre = DonjonsSansOrdre().Contains(i), bSansBete = DonjonsSansBete().Contains(i);
	FString E = bSansOrdre ? (Armees ? FString::Printf(TEXT("Sans ordre : %d bête%s armée%s attend%s"), Armees, Armees > 1 ? TEXT("s") : TEXT(""), Armees > 1 ? TEXT("s") : TEXT(""), Armees > 1 ? TEXT("ent") : TEXT("")) : FString(TEXT("Sans ordre d'attaque")))
		: FString(TEXT("En marche vers ")) + T[Liens[n][i]].Nom;
	if (bSansBete) E += TEXT("  ·  aucune Antre ne l'envoie");
	return E;
}

TArray<int32> FLzPartie::CitadellesAMonter() const
{
	TArray<int32> L; if (!Joueurs.Num() || bFini) return L; const int32 n = Humain();
	for (int32 i = 0; i < T.Num(); i++) if (Own[i] == n && T[i].Type == TEXT("CIT") && Niv[i] == 0) L.Add(i);
	return L;
}

TArray<FLzAction> FLzPartie::ActionsDe(int32 i) const
{
	TArray<FLzAction> A; if (!T.IsValidIndex(i) || T[i].bMort || Joueurs.Num() == 0 || bFini) return A;
	const int32 n = Humain(), o = Own[i]; const FString& ty = T[i].Type; const TMap<int32, int32>& L = Liens[n];
	const int32* Cur = L.Find(i);
	const FString Etat = Cur ? (LienOk(i, *Cur, n) && Relie(i, *Cur, n) ? TEXT("à présent : ") + T[*Cur].Nom : TEXT("ligne coupée vers ") + T[*Cur].Nom) : FString(TEXT("rien pour l'instant"));
	int32 Ici = 0, EnRoute = 0; for (const FLzBete& b : Betes) { if (b.Pos == i && b.N == n) Ici++; if (b.N == n && b.Vers == i) EnRoute++; }
	const int32* S = Stock.Find(i); const int32 St = S ? *S : 0;
	if (o == n && ty == TEXT("ANT")) { A.Add({ TEXT("envoi"), TEXT("Envoyer les créatures vers…"), Etat }); A.Add({ TEXT("voir"), TEXT("Voir les créatures"), FString::Printf(TEXT("réserve %d sur %d · %d ici"), St, COUT_BETE, Ici) }); }
	else if (o == n && ty == TEXT("DON")) { A.Add({ TEXT("envoi"), TEXT("Attaquer avec les bêtes armées…"), Etat }); A.Add({ TEXT("voir"), TEXT("Voir les créatures"), FString::Printf(TEXT("%d arme%s · %d ici"), St, St > 1 ? TEXT("s") : TEXT(""), Ici) }); }
	else if (o == n && ty == TEXT("RES")) A.Add({ TEXT("envoi"), TEXT("Nourrir un Antre ou un Donjon…"), Etat });
	else if (o != n && Visable(i, n)) A.Add({ TEXT("attaque"), TEXT("Attaquer cette tuile…"), FString::Printf(TEXT("force demandée %d%s"), BesoinDe(i, n), EnRoute ? *FString::Printf(TEXT(" · %d en route"), EnRoute) : TEXT("")) });
	return A;
}

TArray<FLzCible> FLzPartie::Cibles() const
{
	TArray<FLzCible> R; if (Joueurs.Num() == 0) return R; const int32 n = Humain();
	if (Mode == TEXT("soutiens") && LienDe >= 0)
	{
		const int32 de = LienDe; const FString& a = T[de].Type;
		for (int32 q = 0; q < T.Num(); q++)
		{
			if (T[q].bMort || q == de || !LienOk(de, q, n) || !Relie(de, q, n)) continue;
			if (a == TEXT("RES")) R.Add({ q, TEXT("+1"), true });
			else if (Own[q] == n) { const int32* S = Stock.Find(q); R.Add({ q, FString::Printf(TEXT("+%d"), ForceTuile(q) + FMath::Min(BONUS_PRIS, S ? *S : 0)), true }); }
			else { const int32 f = a == TEXT("ANT") ? ForceBete(de, -1) : ForceDon(de, n), b = BesoinDe(q, n); R.Add({ q, FString::Printf(TEXT("%d/%d"), f, b), f >= b }); }
		}
	}
	else if (Mode == TEXT("sources") && VersSel >= 0)
	{
		const int32 v = VersSel, b = BesoinDe(v, n);
		for (int32 q = 0; q < T.Num(); q++)
		{
			if (Own[q] != n || T[q].bMort || !LienOk(q, v, n) || !Relie(q, v, n)) continue;
			const int32 f = T[q].Type == TEXT("ANT") ? ForceBete(q, -1) : ForceDon(q, n);
			R.Add({ q, FString::Printf(TEXT("%d/%d"), f, b), f >= b });
		}
	}
	return R;
}

void FLzPartie::FaireAction(const FString& Id)
{
	if (!T.IsValidIndex(Sel) || bFini || !Joueurs.IsValidIndex(Tour) || Joueurs[Tour].bIA) return;
	if (!ActionsDe(Sel).ContainsByPredicate([&](const FLzAction& Action) { return Action.Id == Id; })) return;
	if (Id == TEXT("envoi")) { Mode = TEXT("soutiens"); LienDe = Sel; }
	else if (Id == TEXT("attaque")) { Mode = TEXT("sources"); VersSel = Sel; }
	Version++;
}

void FLzPartie::Toucher(int32 i)
{
	if (bFini || !T.IsValidIndex(i)) return; Refus.Reset();
	const bool bMoi = Joueurs.IsValidIndex(Tour) && !Joueurs[Tour].bIA; const int32 n = Humain();
	if (Mode == TEXT("sources") && bMoi)
	{
		const int32 v = VersSel;
		if (i != v && Own[i] == n && LienOk(i, v, n) && Relie(i, v, n)) { Liens[n].Add(i, v); FinChoix(); Sel = i; }
		else if (i == v) FinChoix(); else Refus = TEXT("Pas possible depuis cette tuile.");
		Version++; return;
	}
	if (Mode == TEXT("soutiens") && bMoi && LienDe >= 0)
	{
		const int32 de = LienDe;
		if (i != de && LienOk(de, i, n) && Relie(de, i, n)) { Liens[n].Add(de, i); FinChoix(); Sel = de; }
		else if (i == de) FinChoix(); else Refus = TEXT("Pas possible ici.");
		Version++; return;
	}
	Sel = i; Version++;
}

void FLzPartie::ChangerNiveau(int32 i, int32 D)
{
	if (!T.IsValidIndex(i) || T[i].bMort) return;
	Niv[i] = FMath::Clamp(Niv[i] + D, -7, 7); Version++;
}

void FLzPartie::LiensAuto(int32 n, bool bTous)
{
	TMap<int32, int32>& L = Liens[n];
	TArray<int32> Mes; for (int32 i = 0; i < T.Num(); i++) if (Own[i] == n) Mes.Add(i);
	auto D2 = [this](int32 a, int32 b) { return FVector2D::DistSquared(T[a].C, T[b].C); };
	auto Proche = [&](int32 i, TFunctionRef<bool(int32)> F) { int32 b = -1; double bd = 1e18; for (int32 u : Mes) if (F(u)) { const double d = D2(i, u); if (d < bd && Relie(i, u, n)) { bd = d; b = u; } } return b; };
	for (int32 i : Mes)
	{
		const FString& ty = T[i].Type; const int32* Cur = L.Find(i);
		if (!bTous && Cur && LienOk(i, *Cur, n) && Relie(i, *Cur, n)) continue;
		if (ty == TEXT("RES")) { const int32 v = Proche(i, [this](int32 u) { return T[u].Type == TEXT("ANT") || T[u].Type == TEXT("DON"); }); if (v >= 0) L.Add(i, v); }
		else if (ty == TEXT("ANT") && Niv[i] == 0 && n == Humain()) continue;   // nos Hobbits restent à l'Antre, sauf ordre du joueur
		else if (ty == TEXT("ANT"))
		{
			const int32 v = Proche(i, [this](int32 u) { return T[u].Type == TEXT("DON"); });
			if (v >= 0) L.Add(i, v); else if (Niv[i] != 0) { const int32 c = MeilleureCible(i, n); if (c >= 0) L.Add(i, c); else L.Remove(i); } else L.Remove(i);
		}
		else if (ty == TEXT("DON")) { const int32 c = MeilleureCible(i, n); if (c >= 0) L.Add(i, c); else L.Remove(i); }
	}
}
int32 FLzPartie::MeilleureVoisine(int32 De, int32 n) const
{
	int32 b = -1, bs = 1 << 30;
	for (int32 v : T[De].V) if (Visable(v, n) && BesoinDe(v, n) < bs) { bs = BesoinDe(v, n); b = v; }
	return b;
}
int32 FLzPartie::MeilleureCible(int32 De, int32 n) const
{
	int32 b = -1; double bs = 1e30;
	for (int32 i = 0; i < T.Num(); i++) { if (!Visable(i, n)) continue; const double s = BesoinDe(i, n) * 1e12 + FVector2D::DistSquared(T[De].C, T[i].C); if (s < bs && Relie(De, i, n)) { bs = s; b = i; } }
	return b;
}

/* Règle 3 (29 nov.) : à la fin du tour, les Ressources produisent, les Antres font naître, toutes les bêtes avancent d'une tuile.
   À l'arrivée, une bête prend la tuile si sa force atteint la force demandée ; sinon elle tombe. */
void FLzPartie::Resoudre(int32 n)
{
	TMap<int32, int32>& L = Liens[n]; TArray<int32> Perdus;
	for (auto It = L.CreateIterator(); It; ++It)
	{
		const int32 de = It.Key(), v = It.Value();
		if (Own[de] != n || !LienOk(de, v, n)) { Perdus.Add(de); It.RemoveCurrent(); continue; }
		// 13 déc. (« une zone zéro ne produit rien ») : une Ressource au niveau 0 n'apporte rien
		if (T[de].Type == TEXT("RES") && Niv[de] != 0 && Relie(de, v, n)) Stock.FindOrAdd(v)++;
	}
	bool bDonjon = false; for (int32 i = 0; i < T.Num(); i++) if (Own[i] == n && T[i].Type == TEXT("DON")) { bDonjon = true; break; }
	for (int32 de : Perdus) if (Own[de] == n && (T[de].Type == TEXT("DON") || T[de].Type == TEXT("ANT")))
	{
		const int32 c = (T[de].Type == TEXT("ANT") && (bDonjon || Niv[de] == 0)) ? -1 : MeilleureCible(de, n);
		if (c >= 0) L.Add(de, c);
	}
	for (const auto& Kv : L)
	{
		const int32 a = Kv.Key, v = Kv.Value; int32* S = Stock.Find(a);
		if (T[a].Type != TEXT("ANT") || !S || *S < COUT_BETE) continue;
		TArray<int32> Ch; if (!Chemin(a, v, n, Ch)) continue;
		if (Niv[a] == 0 && !(Own[v] == n && T[v].Type == TEXT("DON"))) continue;   // 13 déc. : le Hobbit doit se rendre dans un Donjon
		*S -= COUT_BETE; const bool bDirect = Own[v] != n || T[v].Type != TEXT("DON");
		FLzBete B; B.Id = ++IdBete; B.N = n; B.Pos = a; B.Ch = Ch; B.Vers = v; B.bVersDonjon = !bDirect;
		// zone 0 : un Hobbit ; le polype reste à l'Ombre
		{ const FString Fz = FacZone(a); B.Genre = Niv[a] == 0 ? ELzGenre::Hobbit : ELzGenre::Polype; for (int32 r = 0; r < 6; r++) if (Fz == Lz::ROUE[r]) B.Genre = (ELzGenre)r; }
		B.Force = bDirect ? FMath::DivideAndRoundUp(ForceTuile(a), 2) : ForceTuile(a);
		if (Niv[a] == 0) B.Force = 1;
		Betes.Add(B);
	}
	// Que l'Omnimessie guide chaque bête d'une tuile à l'autre ; celles qui tombent retournent au scrapcode.
	// une étape d'une tuile ; faux quand la bête s'arrête (arrivée, armée au Donjon, tombée)
	auto Etape = [this, n](FLzBete& b) -> bool
	{
		if (Own[b.Pos] != n) { b.bMort = true; return false; }
		if (!b.Ch.Num()) { if (Own[b.Pos] == n && T[b.Pos].Type == TEXT("DON")) Armer(b); else if (!Rediriger(b)) b.bMort = true; return false; }
		const bool bDoitArmer = !b.bArme && (b.bVersDonjon || b.Genre == ELzGenre::Hobbit);
		const bool bCibleValide = bDoitArmer ? (Own[b.Vers] == n && T[b.Vers].Type == TEXT("DON")) : Visable(b.Vers, n);
		if (!bCibleValide && !Rediriger(b)) { b.bMort = true; return false; }
		const int32 nx = b.Ch[0];
		if (Own[nx] != n && nx != b.Vers) { b.bMort = true; return false; } // le chemin est coupé
		b.Ch.RemoveAt(0); b.Pos = nx;
		if (!b.Ch.Num())
		{
			if (!bDoitArmer && nx == b.Vers && Visable(nx, n)) { if (b.Force + ((int32)b.Genre < 6 ? BonusCitadelle(n, Lz::ROUE[(int32)b.Genre]) : 0) >= BesoinDe(nx, n)) { if (Own[nx] >= 0) Stock.Remove(nx); Capturer(nx, n); } b.bMort = true; }
			else if (Own[nx] == n && T[nx].Type == TEXT("DON")) Armer(b);
			else if (Own[nx] != n) b.bMort = true;
			return false;
		}
		return true;
	};
	for (FLzBete& b : Betes)
	{
		if (b.N != n) continue;
		if (b.bNe) { b.bNe = false; continue; }   // une bête née ce tour attend le suivant pour partir
		for (int32 s = 0; s < FMath::Max(1, PasParTour) && !b.bMort; s++) if (!Etape(b)) break;
	}
	Betes.RemoveAll([](const FLzBete& b) { return b.bMort; });
}
bool FLzPartie::Rediriger(FLzBete& B)
{
	int32 c = -1;
	if (!B.bArme && (B.bVersDonjon || B.Genre == ELzGenre::Hobbit))
	{
		int32 Best = MAX_int32;
		for (int32 i = 0; i < T.Num(); ++i)
		{
			if (Own[i] != B.N || T[i].Type != TEXT("DON") || i == B.Pos) continue;
			TArray<int32> Route;
			if (Chemin(B.Pos, i, B.N, Route) && Route.Num() < Best) { c = i; Best = Route.Num(); }
		}
	}
	else c = MeilleureCible(B.Pos, B.N);
	if (c < 0) return false;
	TArray<int32> Ch; if (!Chemin(B.Pos, c, B.N, Ch) || !Ch.Num()) return false;
	B.Ch = Ch; B.Vers = c; return true;
}
void FLzPartie::Armer(FLzBete& B)
{
	const int32 i = B.Pos, n = B.N;
	B.Ch.Reset(); B.Vers = i; B.bVersDonjon = false;
	if (!B.bArme && B.Genre == ELzGenre::Hobbit) { B.Force = 2; B.bArme = true; Armements.Add(TPair<int32, int32>(i, n)); }
	if (!B.bArme) { int32& S = Stock.FindOrAdd(i); const int32 p = FMath::Min(BONUS_PRIS, S); S -= p; B.Force += ForceTuile(i) + p; B.bArme = true; Armements.Add(TPair<int32, int32>(i, n)); }
	if (const int32* v = Liens[n].Find(i)) if (Visable(*v, n)) { TArray<int32> Ch; if (Chemin(i, *v, n, Ch)) { B.Ch = Ch; B.Vers = *v; } }
}
void FLzPartie::Capturer(int32 i, int32 n) { Own[i] = n; Prises.Add(TPair<int32, int32>(i, n)); Version++; }

void FLzPartie::TourSuivant()
{
	Tour = (Tour + 1) % Joueurs.Num(); if (Tour == 0) TourNum++;
	bool bLibre = false; for (int32 o : Own) if (o == -1) { bLibre = true; break; }
	if (!bLibre || (Duree && TourNum > Duree)) bFini = true;
	Version++;
}
void FLzPartie::FinTour()
{
	if (bFini || !Joueurs.IsValidIndex(Tour) || Joueurs[Tour].bIA) return;
	FinChoix(); Resoudre(Tour); TourSuivant();
}
bool FLzPartie::JouerIA(bool bAussiHumain)
{
	if (bFini || !Joueurs.IsValidIndex(Tour) || (!Joueurs[Tour].bIA && !bAussiHumain)) return false;
	const int32 n = Tour; LiensAuto(n, false); Resoudre(n); TourSuivant(); return true;
}
