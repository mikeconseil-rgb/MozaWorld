#include "LzPartie.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"

namespace
{
FLzPartie PetitePartie()
{
	FLzPartie P;
	P.T.SetNum(4);
	const TCHAR* Types[] = { TEXT("ANT"), TEXT("DON"), TEXT("DON"), TEXT("RES") };
	for (int32 i = 0; i < P.T.Num(); ++i)
	{
		P.T[i].Type = Types[i]; P.T[i].Plus = TEXT("Feu"); P.T[i].Moins = TEXT("Glace");
		P.T[i].C = FVector2D(i * 100.f, 0.f);
	}
	P.T[0].V = { 1, 2, 3 };
	for (int32 i = 1; i < P.T.Num(); ++i) P.T[i].V = { 0 };
	P.Joueurs.Add({ TEXT("Feu"), false }); P.Liens.SetNum(1);
	P.Own = { 0, -1, 0, -1 }; P.Niv = { 0, 0, 3, 0 }; P.bFini = false;
	return P;
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLzDepartFactionTest, "MozaWorld.Lutrin.DepartFaction",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FLzDepartFactionTest::RunTest(const FString& Parameters)
{
	FLzPartie P; P.T.SetNum(5);
	const TCHAR* Factions[] = { TEXT("Eau"), TEXT("Sève"), TEXT("Feu"), TEXT("Vent"), TEXT("Pierre") };
	for (int32 i = 0; i < P.T.Num(); ++i)
	{
		P.T[i].Roy = i; P.T[i].Plus = Factions[i]; P.T[i].Type = TEXT("CIT"); P.T[i].C = FVector2D(i, 0);
	}
	FRandomStream H(1213);
	TestFalse(TEXT("Une faction absente ne peut pas commencer"), P.Commencer(TEXT("Glace"), 4, 20, H));
	TestFalse(TEXT("Pas de sixième royaume dans cinq fleurs"), P.Commencer(TEXT("Feu"), 5, 20, H));
	if (!TestTrue(TEXT("Feu peut commencer"), P.Commencer(TEXT("Feu"), 4, 20, H))) return false;
	TestEqual(TEXT("Feu commence dans la fleur 2"), P.Own[2], 0);
	for (int32 i = 0; i < P.T.Num(); ++i)
	{
		if (!TestTrue(TEXT("Propriétaire valide"), P.Joueurs.IsValidIndex(P.Own[i]))) continue;
		TestEqual(TEXT("Chaque fleur appartient à sa faction"), P.Joueurs[P.Own[i]].K, P.T[i].Plus);
		TestEqual(TEXT("Citadelle initiale neutre"), P.Niv[i], 0);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLzTrajetTest, "MozaWorld.Lutrin.TrajetCreatures",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FLzTrajetTest::RunTest(const FString& Parameters)
{
	FLzPartie P = PetitePartie();
	TestFalse(TEXT("Antre neutre ne vise pas directement un Donjon libre"), P.LienOk(0, 1, 0));
	TestTrue(TEXT("Antre neutre peut viser son propre Donjon"), P.LienOk(0, 2, 0));
	FLzBete B; B.N = 0; B.Pos = 0; B.Vers = 1; B.Ch = { 1 }; B.Genre = ELzGenre::Hobbit;
	B.Force = 1; B.bNe = false; B.bVersDonjon = true;
	P.Betes.Add(B); P.FinTour();
	TestEqual(TEXT("Pas de capture non armée"), P.Own[1], -1);
	if (!TestEqual(TEXT("Hobbit redirigé vers un Donjon à lui"), P.Betes.Num(), 1)) return false;
	TestEqual(TEXT("Arrivée au Donjon allié"), P.Betes[0].Pos, 2);
	TestTrue(TEXT("Hobbit armé"), P.Betes[0].bArme);
	TestEqual(TEXT("Force du Hobbit armé"), P.Betes[0].Force, 2);
	P.FinTour();
	if (!TestEqual(TEXT("Le Hobbit attend vivant"), P.Betes.Num(), 1)) return false;
	TestEqual(TEXT("Attente sans ordre"), P.Betes[0].Pos, 2);

	FLzPartie D = PetitePartie();
	D.Niv[0] = 3; D.Liens[0].Add(0, 1); D.Stock.Add(0, 2);
	D.FinTour();
	if (!TestEqual(TEXT("Une seule naissance"), D.Betes.Num(), 1)) return false;
	TestEqual(TEXT("Attaque directe d'un Donjon : force divisée"), D.Betes[0].Force, 2);
	TestFalse(TEXT("Donjon libre n'est pas une destination d'armement"), D.Betes[0].bVersDonjon);
	D.bFini = true;
	TestTrue(TEXT("Pas de fiche d'état Donjon après la fin"), D.EtatDonjon(2).IsEmpty());
	return true;
}
#endif
