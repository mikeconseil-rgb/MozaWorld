#include "Lutrin/LzSon.h"
#include "Kismet/GameplayStatics.h"

void LzSon::Jouer(UObject* Ctx, EGenre G, float Volume, float Hauteur)
{
	if (!Ctx) return;
	const int32 Freq = 44100; const float Duree = G == Prise ? 1.4f : G == Bois ? .25f : G == Refus ? .18f : G == Enclume ? .9f : .07f;
	const int32 N = FMath::CeilToInt(Duree * Freq);
	TArray<int16> Pcm; Pcm.SetNumZeroed(N);
	FRandomStream H(77);
	for (int32 k = 0; k < N; k++)
	{
		const float t = k / float(Freq); float s = 0.f;
		switch (G)
		{
		case Tic:    // attaque bruitée très brève, puis une note claire qui s'éteint vite
			s = (k < 160 ? H.FRandRange(-1.f, 1.f) * (1.f - k / 160.f) * .5f : 0.f) + FMath::Sin(2 * PI * 2350.f * Hauteur * t) * FMath::Exp(-t * 70.f) * .55f;
			break;
		case Prise: { // partiels inharmoniques d'une coupe de cristal
			const float f = 880.f * Hauteur; const float P[4] = { 1.f, 2.76f, 5.4f, 8.93f }; const float A[4] = { .5f, .28f, .14f, .07f };
			for (int32 j = 0; j < 4; j++) s += FMath::Sin(2 * PI * f * P[j] * t) * A[j] * FMath::Exp(-t * (2.2f + j * 2.5f));
			s *= FMath::Min(1.f, t * 400.f);
			break; }
		case Bois:   // coup de jointure dans le bois du lutrin
			s = (FMath::Sin(2 * PI * 170.f * Hauteur * t) * .7f + FMath::Sin(2 * PI * 410.f * Hauteur * t) * .25f) * FMath::Exp(-t * 28.f) + (k < 300 ? H.FRandRange(-1.f, 1.f) * .25f * (1.f - k / 300.f) : 0.f);
			break;
		case Enclume: { // frappe métallique : partiels serrés, attaque bruitée
			const float P[4] = { 1.f, 1.58f, 2.33f, 3.41f };
			for (int32 j = 0; j < 4; j++) s += FMath::Sin(2 * PI * 620.f * Hauteur * P[j] * t) * (.4f / (j + 1)) * FMath::Exp(-t * (5.f + j * 3.f));
			if (k < 220) s += H.FRandRange(-1.f, 1.f) * .5f * (1.f - k / 220.f);
			break; }
		case Refus:  // deux notes basses, brèves
			s = FMath::Sin(2 * PI * (t < .08f ? 330.f : 247.f) * t) * .4f * FMath::Exp(-FMath::Fmod(t, .09f) * 30.f);
			break;
		}
		Pcm[k] = (int16)FMath::Clamp(s * Volume * 26000.f, -32767.f, 32767.f);
	}
	ULzOnde* W = NewObject<ULzOnde>();
	W->SetSampleRate(Freq); W->NumChannels = 1; W->Regler(Duree);
	W->QueueAudio(reinterpret_cast<const uint8*>(Pcm.GetData()), Pcm.Num() * sizeof(int16));
	UGameplayStatics::PlaySound2D(Ctx, W);
}
