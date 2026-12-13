#include "Lutrin/LzTitan.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"

ALzTitan::ALzTitan()
{
	PrimaryActorTick.bCanEverTick = true;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	RootComponent = Camera;
	Camera->SetFieldOfView(42.f);   // focale longue : le plateau se lit comme une maquette
}

void ALzTitan::Viser(const FVector2D& P, float D, bool bDoux)
{
	XyBut = P; if (D > 0) DistBut = FMath::Clamp(D, DistMin(), DistMax());
	if (!bDoux) { Xy = XyBut; Dist = DistBut; }
}
int32 ALzTitan::Carte() const { return Dist > RayonPlateau * 1.15f ? 0 : Dist > 2600.f ? 1 : 2; }
void ALzTitan::AllerCarte(int32 C)
{
	if (C == 0) { XyBut = FVector2D::ZeroVector; DistBut = DistMax() * .92f; }
	else if (C == 1) DistBut = FMath::Clamp(RayonPlateau * .55f, 3000.f, 6500.f);
	else DistBut = 1500.f;
}

void ALzTitan::Tick(float Dt)
{
	Super::Tick(Dt);
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC && bAuClavier)
	{
		auto Bas = [PC](const FKey& K) { return PC->IsInputKeyDown(K); };
		const float Av = (Bas(EKeys::W) || Bas(EKeys::Z) || Bas(EKeys::Up) ? 1.f : 0.f) - (Bas(EKeys::S) || Bas(EKeys::Down) ? 1.f : 0.f);
		const float Co = (Bas(EKeys::D) || Bas(EKeys::Right) ? 1.f : 0.f) - (Bas(EKeys::A) || Bas(EKeys::Q) || Bas(EKeys::Left) ? 1.f : 0.f);
		const FVector2D Fw(FMath::Cos(FMath::DegreesToRadians(LacetBut)), FMath::Sin(FMath::DegreesToRadians(LacetBut))), Rt(-Fw.Y, Fw.X);
		XyBut += (Fw * Av + Rt * Co) * Dist * .9f * Dt;
		if (PC->WasInputKeyJustPressed(EKeys::MouseScrollUp)) DistBut = FMath::Max(DistMin(), DistBut * .82f);
		if (PC->WasInputKeyJustPressed(EKeys::MouseScrollDown)) DistBut = FMath::Min(DistMax(), DistBut / .82f);
		if (Bas(EKeys::Add) || Bas(EKeys::Equals)) DistBut = FMath::Max(DistMin(), DistBut * (1.f - Dt * 1.5f));
		if (Bas(EKeys::Subtract) || Bas(EKeys::Hyphen)) DistBut = FMath::Min(DistMax(), DistBut * (1.f + Dt * 1.5f));
		float Mx = 0, My = 0; PC->GetMousePosition(Mx, My); const FVector2D Souris(Mx, My);
		const bool bDroit = Bas(EKeys::RightMouseButton), bMilieu = Bas(EKeys::MiddleMouseButton);
		if (bDroit && bTourne) LacetBut += (Souris.X - SourisAvant.X) * .25f;
		if (bMilieu && bPousse) { const FVector2D d = Souris - SourisAvant; XyBut += (-Fw * d.Y * -1.f - Rt * d.X) * Dist * .0011f; }
		bTourne = bDroit; bPousse = bMilieu; SourisAvant = Souris;
	}
	const float Lim = RayonPlateau * 1.05f; if (XyBut.Size() > Lim) XyBut = XyBut.GetSafeNormal() * Lim;
	Xy = FMath::Vector2DInterpTo(Xy, XyBut, Dt, 7.f);
	Dist = FMath::FInterpTo(Dist, DistBut, Dt, 6.f);
	Lacet = FMath::FInterpTo(Lacet, LacetBut, Dt, 8.f);
	// de loin on regarde presque à plomb (carte du monde) ; de près on se penche (vue rapprochée)
	const float t = FMath::Clamp(FMath::Loge(Dist / DistMin()) / FMath::Loge(DistMax() / DistMin()), 0.f, 1.f);
	const FRotator R(-FMath::Lerp(42.f, 80.f, t), Lacet, 0);
	SetActorLocationAndRotation(FVector(Xy.X, Xy.Y, 40.f) - R.Vector() * Dist, R);
}
