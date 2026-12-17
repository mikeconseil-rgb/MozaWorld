#include "LzPartie.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonSerializer.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLzDepartsTest, "Moza.Lutrin.Departs",
	EAutomationTestFlags::ClientContext | EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FLzDepartsTest::RunTest(const FString& Parameters)
{
	const FString Dir = FPaths::ProjectDir() / TEXT("../Donnees/lutrin");
	FString Texte;
	TSharedPtr<FJsonObject> Index;
	TArray<FString> Mondes;
	if (!FFileHelper::LoadFileToString(Texte, *(Dir / TEXT("mondes.json"))) ||
		!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Texte), Index) || !Index.IsValid() ||
		!Index->TryGetStringArrayField(TEXT("mondes"), Mondes) || Mondes.IsEmpty())
	{
		AddError(TEXT("Banque du lutrin illisible"));
		return false;
	}
	int32 Cas = 0;
	for (const FString& Id : Mondes)
	{
		FLzPartie Base;
		if (!Base.Charger(Dir / (Id + TEXT(".json")))) { AddError(Id); return false; }
		// Distance 3 du Web : toute tuile dans les deux premiers anneaux est libre d'Ombre.
		TSet<int32> Proches;
		for (const FLzTuile& T : Base.T) if (T.Roy >= 0)
			for (int32 V : T.V) { Proches.Add(V); for (int32 W : Base.T[V].V) Proches.Add(W); }

		for (const TCHAR* K : Lz::ROUE) for (int32 N = 1; N <= 4; ++N)
		{
			FLzPartie P = Base;
			FRandomStream H(1213 + N);
			P.Commencer(K, N, 20, H);
			const FString CasId = FString::Printf(TEXT("%s / %s / %d"), *Id, K, N);
			if (!TestEqual(CasId, P.Joueurs.Num(), N + 1)) return false;
			TArray<int32> Fleurs;
			for (int32 J = 0; J <= N; ++J)
			{
				const int32 R = Base.FactionsFleurs.IndexOfByKey(P.Joueurs[J].K);
				if ((J == 0 && P.Joueurs[J].K != K) || (J > 0 && R < 0) || Fleurs.Contains(FMath::Max(0, R)))
				{ AddError(CasId + TEXT(" : faction invalide")); return false; }
				Fleurs.Add(FMath::Max(0, R));
			}
			bool bCit = false;
			for (int32 I = 0; I < P.T.Num(); ++I)
			{
				const FLzTuile& T = P.T[I];
				const bool bOmbre = Base.T[I].bMort && !Proches.Contains(I);
				if (T.bMort != bOmbre || P.Own[I] != (bOmbre ? -2 : Fleurs.IndexOfByKey(Base.T[I].Roy)))
				{ AddError(CasId + TEXT(" : territoire ") + T.Id); return false; }
				if (T.Roy < 0 || T.Type != TEXT("CIT")) continue;
				if (!TestEqual(CasId, P.Niv[I], 0)) return false;
				if (!bCit && P.Own[I] == 0)
				{
					const FLzTuile& C = Base.Citadelles.FindChecked(K);
					if (T.Nom != C.Nom || T.Plus != K || T.Moins != C.Moins)
					{ AddError(CasId + TEXT(" : citadelle incorrecte")); return false; }
					bCit = true;
				}
			}
			if (!TestTrue(CasId, bCit)) return false;
			++Cas;
		}
	}
	AddInfo(FString::Printf(TEXT("%d departs verifies"), Cas));
	return true;
}
#endif
