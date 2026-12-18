#pragma once
#include "CoreMinimal.h"

/* Le lutrin, porté du web (tv/lutrin/lutrin.js) vers Unreal le 13 déc. 2026 (« monte le lutrin sur unreal »).
   Ce fichier ne contient que les règles : aucun dessin. Le texte des règles fait foi dans design/REGLES.md, section 7.
   // Que l'Omnimessie bénisse ces règles : elles ont été dictées, pas inventées. */

struct FLzChronique { FString Nom, Recit; TArray<FString> Paliers; };
struct FLzFaction { FString K, Nom; FLinearColor Col; FString Devise, Ressource, Antre, Donjon, Attaque, Purifier; };

namespace Lz
{
	inline FString Alignement(int32 Niveau, const FString& Moins, const FString& Plus)
	{
		return Niveau < 0 ? Moins : Niveau > 0 ? Plus : FString(TEXT("Neutre"));
	}
	const TArray<FLzFaction>& Factions();          // les six factions de la roue, puis l'Ombre
	FLinearColor Couleur(const FString& K);          // couleur d'une faction (« Neutre » : ivoire terne)
	FString NomFaction(const FString& K);
	FString NomType(const FString& Ty);
	extern const TCHAR* ROUE[6];
}

struct FLzTuile
{
	FString Id, Nom, Type, Biome, Plus, Moins;     // Plus : faction du pôle + ; Moins : faction du pôle −
	int32 Roy = -1;                                 // fleur de départ (-1 : libre au départ)
	bool bMort = false;                             // zone d'Ombre détruite
	FVector2D C; float R = 100.f;                   // centre et rayon intérieur, en unités du web
	TArray<FVector2D> P;                            // polygone, unités du web (y vers le bas)
	TArray<int32> V;                                // voisines (arêtes partagées)
};

struct FLzArete { int32 A, B; FVector2D P1, P2; };
struct FLzJoueur { FString K; bool bIA = true; };
/* 13 déc. (« crée-nous pour l'instant 3 types de créatures », puis « donc créatures : phénix, ours polaire, crabe géant, Ents,
   ogre, fée, un polype volant ») : une créature par faction, visuel seulement. Le type vient de la faction de la zone de l'Antre
   à la naissance (pôle + ou − selon le signe du niveau). Une zone au niveau 0 ne produit rien (« une zone zéro ne produit rien »),
   sauf son Antre qui fait naître un Hobbit (« Un Hobbit », juste après), petit et faible. Le polype volant est la créature de l'Ombre. */
enum class ELzGenre : uint8 { Phenix, Ogre, Fee, Ours, Crabe, Ent, Polype, Hobbit };   // ordre de la roue : Feu, Pierre, Vent, Glace, Eau, Sève, puis l'Ombre
struct FLzBete { ELzGenre Genre = ELzGenre::Polype; int32 Id = 0, N = 0, Pos = 0, Vers = 0, Force = 1; TArray<int32> Ch; bool bArme = false, bNe = true, bMort = false; };
struct FLzAction { FString Id, Titre, Sous; };
struct FLzCible { int32 I; FString Texte; bool bBon; };

class FLzPartie
{
public:
	// monde
	FString MondeId;
	TMap<FString, FLzChronique> Chroniques;
	TArray<FLzTuile> T;
	TArray<FLzArete> Aretes;
	// partie
	TArray<FLzJoueur> Joueurs;
	TArray<int32> Own, Niv;                         // Own : -2 morte, -1 libre, n joueur
	TArray<TMap<int32, int32>> Liens;               // par joueur : de → vers
	TArray<FLzBete> Betes;
	TMap<int32, int32> Stock;
	int32 Tour = 0, TourNum = 1, Duree = 20, IdBete = 0;
	// 13 déc. (« j'aime les voir se déplacer d'une case par tour, bien que je veuille pouvoir augmenter ou diminuer ce nombre
	// avec des règles de gameplay ») : cases parcourues par une bête à chaque fin de tour. 1 pour l'instant ; réglable (-LzPas=).
	int32 PasParTour = 1;
	// 13 déc. (« les zones d'ombre devraient être à X cases des royaumes au départ ») : au départ, une zone d'Ombre plus proche
	// que X cases d'une fleur de départ redevient une zone libre. 3 pour l'instant ; réglable (-LzOmbre=).
	int32 OmbreDistance = 3;
	bool bFini = true;
	// choix en cours (liste d'actions) : "" , "soutiens" (de LienDe vers une tuile) ou "sources" (vers Vers, depuis une de nos tuiles)
	int32 Sel = -1; FString Mode; int32 LienDe = -1, VersSel = -1; FString Refus;
	// ce qui vient de se passer, pour les effets
	TArray<TPair<int32, int32>> Prises;             // (tuile, joueur)
	TArray<TPair<int32, int32>> Armements;          // (Donjon, joueur) : une bête vient d'y arriver et d'y être armée
	int32 Version = 0;                              // augmente à chaque changement du plateau

	bool Charger(const FString& Fichier);
	void Commencer(const FString& Fac, int32 NbRivaux, int32 DureeTours, FRandomStream& Hasard);

	// lecture
	FString FacZone(int32 i) const;                 // faction qui teinte la zone : pôle + si niveau > 0, pôle − si < 0, sinon « Neutre »
	int32 Humain() const;
	bool Accessible(int32 i, int32 n) const;
	bool PeutPurifier(int32 i) const;
	bool Visable(int32 i, int32 n) const;
	int32 ForceTuile(int32 i) const { return 1 + FMath::Abs(Niv.IsValidIndex(i) ? Niv[i] : 0); }
	int32 BesoinDe(int32 i, int32 n) const;
	int32 BonusCitadelle(int32 n, const FString& Fac) const;   // nombre de Citadelles de n dont la zone est de la faction Fac
	int32 ForceBete(int32 a, int32 d) const;
	int32 ForceDon(int32 d, int32 n) const;
	bool LienOk(int32 De, int32 Vers, int32 n) const;
	bool Chemin(int32 De, int32 Vers, int32 n, TArray<int32>& Ch) const;
	bool Relie(int32 De, int32 Vers, int32 n) const { TArray<int32> Ch; return Chemin(De, Vers, n, Ch); }
	int32 Compte(int32 n) const;
	int32 PlusGrand(int32 n) const;
	TArray<FLzAction> ActionsDe(int32 i) const;
	TArray<FLzCible> Cibles() const;
	TArray<TArray<int32>> Synergies() const;
	TArray<int32> AntresAuRepos() const;
	TArray<int32> AntresADevelopper() const;
	TArray<int32> DonjonsSansOrdre() const;       // nos Donjons sans cible (ou ligne coupée) : clignotent en bleu
	TArray<int32> DonjonsSansBete() const;        // nos Donjons qu'aucune de nos Antres ne nourrit : anneau bleu pâle fixe
	FString EtatDonjon(int32 i) const;            // l'état d'un Donjon, en clair, pour la fiche
	TArray<int32> CitadellesAMonter() const;       // nos Citadelles au niveau 0 : sans commandement, à monter en premier       // nos Antres au niveau 0 (Hobbits) : à faire monter de niveau          // nos Antres sans ordre d'attaque (aucun lien, ou ligne coupée)       // groupes de 3 tuiles et plus : même royaume, même faction de zone, qui se touchent

	// actions
	void Viser(int32 i) { Sel = i; }
	void FaireAction(const FString& Id);
	void Toucher(int32 i);
	void FinChoix() { Mode.Reset(); LienDe = -1; VersSel = -1; }
	void FinTour();                                 // le joueur humain finit son tour
	bool JouerIA(bool bAussiHumain = false);        // fait jouer une faction de l'ordinateur ; faux si ce n'est pas son tour
	void ChangerNiveau(int32 i, int32 D);           // essai : PageHaut / PageBas sur la tuile visée

private:
	void LiensAuto(int32 n, bool bTous);
	int32 MeilleureCible(int32 De, int32 n) const;
	int32 MeilleureVoisine(int32 De, int32 n) const;   // la tuile visable la plus facile qui touche De
	void Resoudre(int32 n, bool bPurification = false);
	bool Rediriger(FLzBete& B);
	void Armer(FLzBete& B);
	void Capturer(int32 i, int32 n);
	void TourSuivant();
};
