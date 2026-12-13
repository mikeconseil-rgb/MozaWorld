#include "MzCathedrale.h"
#include "ProceduralMeshComponent.h"

namespace
{
	const FVector HAUT(0, 0, 1);

	struct FSec { TArray<FVector> P, N; TArray<int32> T; };

	struct FBat
	{
		FSec S[3]; int32 Cur = 0; FTransform Tr = FTransform::Identity;

		// triangle dont la normale est (B-A) x (C-A)
		void Tri(const FVector& A, const FVector& B, const FVector& C)
		{
			FSec& s = S[Cur]; const FVector a = Tr.TransformPosition(A), b = Tr.TransformPosition(B), c = Tr.TransformPosition(C);
			const FVector n = FVector::CrossProduct(b - a, c - a).GetSafeNormal();
			const int32 i = s.P.Num(); s.P.Add(a * 100.0); s.P.Add(b * 100.0); s.P.Add(c * 100.0); s.N.Add(n); s.N.Add(n); s.N.Add(n);
			s.T.Add(i); s.T.Add(i + 2); s.T.Add(i + 1);
		}
		void Quad(const FVector& A, const FVector& B, const FVector& C, const FVector& D) { Tri(A, B, C); Tri(A, C, D); }
		void Poly(const TArray<FVector>& Pts) { for (int32 i = 1; i + 1 < Pts.Num(); i++) Tri(Pts[0], Pts[i], Pts[i + 1]); }
		void Face(const FVector& C, const FVector& a, const FVector& b) { Quad(C - a - b, C + a - b, C + a + b, C - a + b); }
		void BoxV(const FVector& C, const FVector& ux, const FVector& uy, const FVector& uz)
		{
			Face(C + ux, uy, uz); Face(C - ux, uz, uy); Face(C + uy, uz, ux); Face(C - uy, ux, uz); Face(C + uz, ux, uy); Face(C - uz, uy, ux);
		}
		void Box(const FVector& C, const FVector& H, float Lacet = 0)
		{
			const float c = FMath::Cos(FMath::DegreesToRadians(Lacet)), s = FMath::Sin(FMath::DegreesToRadians(Lacet));
			BoxV(C, FVector(c, s, 0) * H.X, FVector(-s, c, 0) * H.Y, FVector(0, 0, H.Z));
		}
		// poutre de section w x h entre deux points
		void Poutre(const FVector& A, const FVector& B, float w, float h)
		{
			const FVector D = B - A; const float L = D.Size(); if (L < 1e-3f) return; const FVector dir = D / L;
			FVector cote = FVector::CrossProduct(dir, HAUT); if (cote.SizeSquared() < 1e-4) cote = FVector(1, 0, 0); cote.Normalize();
			const FVector haut = FVector::CrossProduct(dir, cote).GetSafeNormal();
			BoxV((A + B) * 0.5, dir * (L * 0.5f), cote * (w * 0.5f), haut * (h * 0.5f));
		}
		// tronc de prisme ou pyramide a n cotes, axe vertical
		void Tronc(int32 n, const FVector& C0, float r0, float z1, float r1, float Rot, bool bCouvercle = true)
		{
			auto Pt = [&](int32 k, float r, float z) { const float a = FMath::DegreesToRadians(Rot + k * 360.f / n); return FVector(C0.X + r * FMath::Cos(a), C0.Y + r * FMath::Sin(a), z); };
			for (int32 k = 0; k < n; k++)
			{
				const FVector A = Pt(k, r0, C0.Z), B = Pt(k + 1, r0, C0.Z);
				if (r1 <= 1e-3f) Tri(A, B, FVector(C0.X, C0.Y, z1));
				else { Quad(A, B, Pt(k + 1, r1, z1), Pt(k, r1, z1)); if (bCouvercle) Tri(FVector(C0.X, C0.Y, z1), Pt(k, r1, z1), Pt(k + 1, r1, z1)); }
			}
		}
		// extrusion le long de X d'un profil (y, z) donne dans le sens trigonometrique vu depuis +X
		void ExtruderX(const TArray<FVector2D>& Pr, float x0, float x1)
		{
			const int32 n = Pr.Num(); TArray<FVector> Av, Ar;
			for (int32 i = 0; i < n; i++)
			{
				const FVector2D& p = Pr[i]; const FVector2D& q = Pr[(i + 1) % n];
				Quad(FVector(x1, p.X, p.Y), FVector(x0, p.X, p.Y), FVector(x0, q.X, q.Y), FVector(x1, q.X, q.Y));
				Av.Add(FVector(x1, p.X, p.Y)); Ar.Insert(FVector(x0, p.X, p.Y), 0);
			}
			Poly(Av); Poly(Ar);
		}
		void Fleuron(const FVector& C, float w)
		{
			Box(C + FVector(0, 0, w * 1.6f), FVector(w * 0.22f, w * 0.22f, w * 1.6f));
			Box(C + FVector(0, 0, w * 1.5f), FVector(w, w * 0.2f, w * 0.2f)); Box(C + FVector(0, 0, w * 1.5f), FVector(w * 0.2f, w, w * 0.2f));
			Box(C + FVector(0, 0, w * 2.6f), FVector(w * 0.6f, w * 0.16f, w * 0.16f)); Box(C + FVector(0, 0, w * 2.6f), FVector(w * 0.16f, w * 0.6f, w * 0.16f));
		}
		// pinacle : fut carre, quatre petits gables, fleche a quatre pans, fleuron
		void Pinacle(const FVector& C, float w, float hFut, float hFleche)
		{
			const int32 Av = Cur; Cur = 0;
			Box(C + FVector(0, 0, hFut * 0.5f), FVector(w * 0.5f, w * 0.5f, hFut * 0.5f));
			Box(C + FVector(0, 0, hFut), FVector(w * 0.62f, w * 0.62f, w * 0.12f));
			Tronc(4, C + FVector(0, 0, hFut), w * 0.72f, C.Z + hFut + hFleche, 0, 45);
			Fleuron(C + FVector(0, 0, hFut + hFleche - w * 0.6f), w * 0.3f);
			Cur = Av;
		}
		// contour d'une ogive (arc brise) : largeur w, hauteur h, dans le plan du mur de normale Nr, decale de Dec vers l'exterieur
		void Contour(const FVector& O, const FVector& Nr, float w, float h, float Dec, TArray<FVector>& Out, float& zNaissance)
		{
			const FVector U = FVector::CrossProduct(HAUT, Nr);
			const float fl = FMath::Min(0.866f * w, h * 0.6f); zNaissance = h - fl; const float ech = fl / (0.866f * w);
			auto Pt = [&](float u, float z) { return O + U * u + HAUT * z + Nr * Dec; };
			Out.Reset(); Out.Add(Pt(-w * 0.5f, 0)); Out.Add(Pt(w * 0.5f, 0));
			for (int32 i = 0; i <= 6; i++) { const float t = FMath::DegreesToRadians(i * 10.f); Out.Add(Pt(-w * 0.5f + w * FMath::Cos(t), zNaissance + w * FMath::Sin(t) * ech)); }
			for (int32 i = 5; i >= 0; i--) { const float t = FMath::DegreesToRadians(i * 10.f); Out.Add(Pt(w * 0.5f - w * FMath::Cos(t), zNaissance + w * FMath::Sin(t) * ech)); }
		}
		// fenetre en ogive : vitrail (section Sec), encadrement, meneaux, petite rose de remplage
		void Ogive(const FVector& O, const FVector& Nr, float w, float h, int32 Sec = 1, bool bRemplage = true)
		{
			const FVector U = FVector::CrossProduct(HAUT, Nr); TArray<FVector> C; float zn = 0;
			Contour(O, Nr, w, h, 0.12f, C, zn); Cur = Sec; Poly(C);
			Cur = 0; Contour(O, Nr, w + 0.3f, h + 0.2f, 0.2f, C, zn);
			for (int32 i = 1; i + 1 < C.Num(); i++) Poutre(C[i], C[i + 1], 0.5f, 0.34f);
			Poutre(C.Last(), C[0], 0.5f, 0.34f);
			Box(O + Nr * 0.25f, FVector(Nr.X != 0 ? 0.3f : w * 0.5f + 0.35f, Nr.X != 0 ? w * 0.5f + 0.35f : 0.3f, 0.18f), 0);
			if (!bRemplage) return;
			const int32 nm = w > 5.f ? 3 : (w > 2.3f ? 2 : 1);
			for (int32 m = 1; m <= nm; m++)
			{
				const float u = -w * 0.5f + w * m / (nm + 1);
				Poutre(O + U * u + Nr * 0.2f, O + U * u + HAUT * (zn + w * 0.25f) + Nr * 0.2f, 0.2f, 0.22f);
			}
			Poutre(O - U * (w * 0.5f) + HAUT * zn + Nr * 0.2f, O + U * (w * 0.5f) + HAUT * zn + Nr * 0.2f, 0.22f, 0.2f);
			if (w >= 2.3f)
			{
				const FVector R = O + HAUT * (zn + (h - zn) * 0.42f) + Nr * 0.2f; const float r = w * 0.2f;
				for (int32 k = 0; k < 8; k++)
				{
					const float a = FMath::DegreesToRadians(k * 45.f), b = FMath::DegreesToRadians((k + 1) * 45.f);
					Poutre(R + U * (r * FMath::Cos(a)) + HAUT * (r * FMath::Sin(a)), R + U * (r * FMath::Cos(b)) + HAUT * (r * FMath::Sin(b)), 0.2f, 0.2f);
				}
			}
		}
		// gable ajoure (wimperg) : triangle de pierre en dentelle, fleuron au sommet
		void Gable(const FVector& O, const FVector& Nr, float DemiL, float zBas, float Haut, float Dec)
		{
			const FVector U = FVector::CrossProduct(HAUT, Nr); Cur = 0;
			const FVector G = O - U * DemiL + HAUT * zBas + Nr * Dec, D = O + U * DemiL + HAUT * zBas + Nr * Dec, Sm = O + HAUT * (zBas + Haut) + Nr * Dec;
			Poutre(G, Sm, 0.5f, 0.55f); Poutre(D, Sm, 0.5f, 0.55f); Poutre(G, D, 0.5f, 0.45f);
			Poutre((G + D) * 0.5, Sm, 0.3f, 0.3f); Poutre((G + Sm) * 0.5, (D + Sm) * 0.5, 0.3f, 0.3f);
			Poutre((G + D) * 0.5, (G + Sm) * 0.5, 0.25f, 0.25f); Poutre((G + D) * 0.5, (D + Sm) * 0.5, 0.25f, 0.25f);
			for (int32 k = 1; k < 6; k++) { Box(FMath::Lerp(G, Sm, k / 6.f) + HAUT * 0.4f, FVector(0.22f, 0.22f, 0.4f)); Box(FMath::Lerp(D, Sm, k / 6.f) + HAUT * 0.4f, FVector(0.22f, 0.22f, 0.4f)); }
			Pinacle(Sm - HAUT * 0.3f, 0.7f, 1.2f, 3.2f);
		}
		// portail : voussures emboitees qui s'enfoncent vers la porte, porte eclairee, gable ajoure
		void Portail(const FVector& O, const FVector& Nr, float w, float h)
		{
			const FVector U = FVector::CrossProduct(HAUT, Nr); TArray<FVector> C; float zn = 0;
			for (int32 k = 0; k < 4; k++)
			{
				Cur = 0; const float ww = w + k * 1.3f, hh = h + k * 1.0f, dec = 0.5f + k * 0.55f;
				Contour(O, Nr, ww, hh, dec, C, zn);
				for (int32 i = 1; i + 1 < C.Num(); i++) Poutre(C[i], C[i + 1], 0.7f, 0.62f);
				Poutre(C.Last(), C[0], 0.7f, 0.62f);
			}
			Contour(O, Nr, w - 0.3f, h - 0.2f, 0.3f, C, zn); Cur = 2; Poly(C);
			Cur = 0; Poutre(O + Nr * 0.5f, O + HAUT * (h * 0.72f) + Nr * 0.5f, 0.4f, 0.4f); // trumeau
			Gable(O, Nr, w * 0.5f + 2.6f, h + 1.6f, (w + 5.2f) * 0.85f, 2.3f);
			for (int32 c = -1; c <= 1; c += 2) Pinacle(O + U * (c * (w * 0.5f + 2.6f)) + Nr * 1.6f, 1.1f, h + 2.5f, 5.f);
		}
		// une travee d'arcs-boutants : culee exterieure, pile intermediaire, deux volees sur deux etages, pinacles
		void Travee(const FVector& O, const FVector& d)
		{
			Cur = 0; const float Lacet = FMath::RadiansToDegrees(FMath::Atan2(d.Y, d.X));
			Box(O + d * 17.6f + HAUT * 13.5f, FVector(1.6f, 0.8f, 13.5f), Lacet); Pinacle(O + d * 17.6f + HAUT * 27.f, 1.5f, 3.f, 6.5f);
			Box(O + d * 18.6f + HAUT * 6.f, FVector(1.0f, 0.95f, 6.f), Lacet); Pinacle(O + d * 18.9f + HAUT * 12.f, 1.0f, 1.5f, 3.5f);
			Box(O + d * 10.5f + HAUT * 20.f, FVector(1.0f, 0.7f, 6.5f), Lacet); Pinacle(O + d * 10.5f + HAUT * 26.5f, 1.25f, 2.5f, 5.5f);
			Poutre(O + d * 16.2f + HAUT * 20.5f, O + d * 11.4f + HAUT * 23.2f, 0.55f, 0.9f); Poutre(O + d * 9.6f + HAUT * 23.2f, O + d * 5.f + HAUT * 26.3f, 0.55f, 0.9f);
			Poutre(O + d * 16.2f + HAUT * 24.6f, O + d * 11.4f + HAUT * 26.4f, 0.5f, 0.8f); Poutre(O + d * 9.6f + HAUT * 26.6f, O + d * 5.f + HAUT * 29.6f, 0.5f, 0.8f);
			Pinacle(O + d * 5.3f + HAUT * 31.f, 0.9f, 1.2f, 3.2f);
		}
		void Tourelle(const FVector& C, float r, float h, float hFleche)
		{
			Cur = 0; Tronc(8, C, r, C.Z + h, r * 0.94f, 22.5f); Tronc(8, C + FVector(0, 0, h), r * 1.12f, C.Z + h + 0.5f, r * 1.12f, 22.5f);
			Tronc(8, C + FVector(0, 0, h + 0.5f), r * 1.05f, C.Z + h + hFleche, 0, 22.5f); Fleuron(C + FVector(0, 0, h + hFleche - 0.4f), r * 0.3f);
		}

		void Tour(float cx, float cy)
		{
			const float hw[3] = { 8.5f, 8.2f, 7.9f }; const float zz[4] = { 0, 19, 38, 55 }; const float sy = cy > 0 ? 1.f : -1.f;
			const FVector Nrm[4] = { FVector(-1, 0, 0), FVector(0, sy, 0), FVector(1, 0, 0), FVector(0, -sy, 0) }; // facade, cote exterieur, arriere, cote interieur
			for (int32 e = 0; e < 3; e++)
			{
				Cur = 0; const float zm = (zz[e] + zz[e + 1]) * 0.5f, hz = (zz[e + 1] - zz[e]) * 0.5f;
				Box(FVector(cx, cy, zm), FVector(hw[e], hw[e], hz)); Box(FVector(cx, cy, zz[e + 1]), FVector(hw[e] + 0.5f, hw[e] + 0.5f, 0.35f));
				const float cb = 1.9f - e * 0.35f;
				for (int32 a = -1; a <= 1; a += 2) for (int32 b = -1; b <= 1; b += 2)
				{
					const FVector C(cx + a * hw[0], cy + b * hw[0], 0);
					Box(C + FVector(0, 0, zm), FVector(cb, cb, hz));
					if (e < 2) Pinacle(C + FVector(a * (cb - 0.55f), b * (cb - 0.55f), zz[e + 1]), 1.0f, 2.2f, 4.5f); else Pinacle(C + FVector(0, 0, zz[3]), 2.3f, 5.f, 10.f);
				}
				for (int32 f = 0; f < 4; f++)
				{
					const FVector& n = Nrm[f]; const FVector U = FVector::CrossProduct(HAUT, n); const FVector Fc = FVector(cx, cy, 0) + n * (hw[e] + 0.02f);
					const bool bCache = (f == 3 && e < 2) || (f == 2 && e < 2);
					Cur = 0; Box(Fc + n * 0.55f + FVector(0, 0, zm), FVector(n.X != 0 ? 0.6f : 0.75f, n.X != 0 ? 0.75f : 0.6f, hz)); // contrefort median
					if (e == 2) Pinacle(Fc + n * 0.55f + FVector(0, 0, zz[3]), 1.2f, 2.5f, 5.5f);
					if (bCache) continue;
					if (e == 0) { if (f == 0) { Ogive(Fc + U * 0 + HAUT * 0, n, 0.01f, 0.01f, 1, false); } else Ogive(Fc + U * 3.9f + HAUT * 4.f, n, 2.6f, 11.f), Ogive(Fc - U * 3.9f + HAUT * 4.f, n, 2.6f, 11.f); }
					else if (e == 1) for (int32 c = -1; c <= 1; c += 2) Ogive(Fc + U * (c * 3.9f) + HAUT * 21.f, n, 2.7f, 14.5f);
					else for (int32 c = -1; c <= 1; c += 2) Ogive(Fc + U * (c * 3.7f) + HAUT * 40.f, n, 2.5f, 12.5f);
				}
			}
			// portail de la tour (facade)
			Portail(FVector(cx - hw[0] - 1.9f, cy, 0) + FVector(1.2f, 0, 0), FVector(-1, 0, 0), 4.0f, 8.5f);
			// etage octogonal du beffroi, tourelles d'angle
			Cur = 0; Tronc(8, FVector(cx, cy, 55), 7.7f, 68, 7.4f, 22.5f);
			for (int32 k = 0; k < 8; k++) { const float a = FMath::DegreesToRadians(k * 45.f); const FVector n(FMath::Cos(a), FMath::Sin(a), 0); Ogive(FVector(cx, cy, 56.5f) + n * 7.05f, n, 2.7f, 10.f); }
			for (int32 a = -1; a <= 1; a += 2) for (int32 b = -1; b <= 1; b += 2) Tourelle(FVector(cx + a * 7.0f, cy + b * 7.0f, 55), 1.5f, 14.f, 11.f);
			Cur = 0; Tronc(8, FVector(cx, cy, 67.6f), 8.2f, 68.5f, 8.2f, 22.5f);
			for (int32 k = 0; k < 8; k++) { const float a = FMath::DegreesToRadians(22.5f + k * 45.f); Pinacle(FVector(cx + 8.0f * FMath::Cos(a), cy + 8.0f * FMath::Sin(a), 68.5f), 0.8f, 1.5f, 3.5f); }
			// fleche octogonale ajouree : nervures, anneaux, croisillons, crochets
			auto V = [&](int32 k, float f) { const float a = FMath::DegreesToRadians(22.5f + k * 45.f), r = 7.4f * (1 - f); return FVector(cx + r * FMath::Cos(a), cy + r * FMath::Sin(a), 68.5f + 40.f * f); };
			const float An[9] = { 0, 0.11f, 0.22f, 0.33f, 0.44f, 0.55f, 0.66f, 0.77f, 0.88f };
			for (int32 k = 0; k < 8; k++)
			{
				Poutre(V(k, 0), V(k, 0.9f), 0.8f, 0.8f);
				for (int32 i = 0; i < 9; i++)
				{
					if (i > 0) Poutre(V(k, An[i]), V(k + 1, An[i]), 0.45f, 0.45f);
					if (i < 8) { Poutre(V(k, An[i]), V(k + 1, An[i + 1]), 0.3f, 0.3f); Poutre(V(k + 1, An[i]), V(k, An[i + 1]), 0.3f, 0.3f); }
				}
				const float a = FMath::DegreesToRadians(22.5f + k * 45.f); const FVector Rd(FMath::Cos(a), FMath::Sin(a), 0);
				for (float t = 0.04f; t < 0.87f; t += 0.045f) Box(V(k, t) + Rd * 0.6f + HAUT * 0.25f, FVector(0.3f, 0.3f, 0.42f), FMath::RadiansToDegrees(a));
			}
			Tronc(8, FVector(cx, cy, 68.5f + 40.f * 0.88f), 7.4f * 0.12f + 0.3f, 109.f, 0, 22.5f);
			Fleuron(FVector(cx, cy, 108.2f), 1.1f);
		}
	};
}

void MzConstruireCathedrale(UProceduralMeshComponent* PM)
{
	FBat B;
	// --- massif occidental : deux tours et la travee centrale
	B.Tour(-41.5f, 13.5f); B.Tour(-41.5f, -13.5f);
	B.Cur = 0; B.Box(FVector(-41, 0, 20.5f), FVector(8, 5.2f, 20.5f));
	B.Portail(FVector(-49.5f, 0, 0), FVector(-1, 0, 0), 6.2f, 12.5f);
	B.Ogive(FVector(-49.02f, 0, 22.f), FVector(-1, 0, 0), 7.2f, 17.f);
	B.Gable(FVector(-49.f, 0, 0), FVector(-1, 0, 0), 5.2f, 41.f, 8.5f, 0.3f);
	B.Cur = 0; B.Box(FVector(-49.f, 0, 41.f), FVector(0.5f, 5.4f, 0.5f));
	// --- nef, bas-cotes, choeur
	const TArray<FVector2D> Vaisseau = { FVector2D(-5, 0), FVector2D(5, 0), FVector2D(5, 31), FVector2D(0, 42), FVector2D(-5, 31) };
	const TArray<FVector2D> BasCotes = { FVector2D(-16, 0), FVector2D(16, 0), FVector2D(16, 14), FVector2D(5, 19), FVector2D(-5, 19), FVector2D(-16, 14) };
	B.Cur = 0; B.ExtruderX(Vaisseau, -33, 38); B.ExtruderX(BasCotes, -33, 38);
	B.Poutre(FVector(-33, 0, 42.4f), FVector(38, 0, 42.4f), 0.4f, 0.8f); // crete du faitage
	for (int32 i = 0; i <= 12; i++)
	{
		const float x = -30.25f + 5.5f * i;
		for (int32 s = -1; s <= 1; s += 2)
		{
			if (x < 4 || x > 26) { B.Ogive(FVector(x, s * 5.02f, 20.5f), FVector(0, s, 0), 3.3f, 9.8f); B.Ogive(FVector(x, s * 16.02f, 3.f), FVector(0, s, 0), 3.1f, 9.5f); }
			const float xp = x + 2.75f; if ((xp < 3 || xp > 27) && xp < 37) B.Travee(FVector(xp, 0, 0), FVector(0, s, 0));
		}
	}
	// --- chevet : abside, deambulatoire, chapelles rayonnantes, arcs-boutants en eventail
	const FVector A0(38, 0, 0);
	B.Cur = 0; B.Tronc(12, A0, 5.2f, 31, 5.2f, 15); B.Tronc(12, A0 + FVector(0, 0, 31), 5.4f, 42, 0, 15);
	B.Tronc(14, A0, 16.2f, 14, 16.2f, 0); B.Tronc(14, A0 + FVector(0, 0, 14), 16.4f, 19, 5.2f, 0, false);
	for (int32 k = -3; k <= 3; k++)
	{
		const float a = FMath::DegreesToRadians(k * 30.f); const FVector n(FMath::Cos(a), FMath::Sin(a), 0);
		B.Cur = 0; B.Tronc(6, A0 + n * 16.5f, 4.4f, 12, 4.4f, k * 30.f); B.Tronc(6, A0 + n * 16.5f + FVector(0, 0, 12), 4.6f, 17.5f, 0, k * 30.f);
		B.Ogive(A0 + n * 20.9f + FVector(0, 0, 2.5f), n, 2.2f, 7.5f);
		if (FMath::Abs(k) < 3) B.Ogive(A0 + n * 5.25f + FVector(0, 0, 20.5f), n, 2.3f, 9.8f);
		if (k < 3) { const float b = FMath::DegreesToRadians(k * 30.f + 15.f); B.Travee(A0, FVector(FMath::Cos(b), FMath::Sin(b), 0)); }
	}
	// --- transept (meme coupe, tourne d'un quart de tour), pignons a grande verriere, tourelles d'angle
	B.Tr = FTransform(FRotator(0, 90, 0), FVector(15, 0, 0));
	const TArray<FVector2D> BasTransept = { FVector2D(-10, 0), FVector2D(10, 0), FVector2D(10, 14), FVector2D(5, 19), FVector2D(-5, 19), FVector2D(-10, 14) };
	B.Cur = 0; B.ExtruderX(Vaisseau, -31, 31); B.ExtruderX(BasTransept, -31, 31);
	for (int32 s = -1; s <= 1; s += 2)
	{
		const FVector n(s, 0, 0);
		B.Ogive(FVector(s * 31.03f, 0, 13.f), n, 6.6f, 16.f); B.Portail(FVector(s * 30.6f, 0, 0), n, 3.6f, 7.5f);
		B.Gable(FVector(s * 31.f, 0, 0), n, 5.2f, 31.f, 11.f, 0.35f);
		for (int32 c = -1; c <= 1; c += 2) { B.Tourelle(FVector(s * 31.f, c * 5.6f, 0), 1.5f, 34.f, 9.f); B.Tourelle(FVector(s * 31.f, c * 10.3f, 0), 1.2f, 17.f, 6.f); }
		for (int32 c = -1; c <= 1; c += 2) for (int32 i = 0; i < 2; i++) B.Ogive(FVector(s * (21.f + i * 6.f), c * 5.02f, 20.5f), FVector(0, c, 0), 3.0f, 9.8f);
	}
	B.Tr = FTransform::Identity;
	// --- socle de pierre sous tout l'edifice, parvis et marches devant le portail : le pied des tours ne se perd plus dans la neige
	B.Cur = 0; B.Box(FVector(5.f, 0, -3.6f), FVector(57.f, 35.f, 4.f));
	B.Box(FVector(-66.f, 0, -4.3f), FVector(14.f, 24.f, 4.f));                      // parvis, 0,3 m sous le socle
	for (int32 m = 0; m < 4; m++) B.Box(FVector(-81.f - m * 1.6f, 0, -4.6f - m * 0.45f), FVector(1.f, 24.f - m * 0.8f, 4.f));   // marches qui descendent vers la foire
	// --- fleche de la croisee
	B.Tourelle(FVector(15, 0, 40), 1.9f, 12.f, 22.f);
	// eclats de vitrail tombes au pied des fenetres : devant la facade et le long des bas-cotes
	{
		B.Tr = FTransform::Identity; B.Cur = 1; FRandomStream Rs(11);
		for (int32 e = 0; e < 140; e++)
		{
			const bool bFac = e < 60; const float t = Rs.FRandRange(0.25f, 0.9f), an = Rs.FRandRange(0.f, 6.28f);
			const FVector C = bFac ? FVector(Rs.FRandRange(-58.f, -51.f), Rs.FRandRange(-26.f, 26.f), 0.75f) : FVector(Rs.FRandRange(-30.f, 36.f), (e % 2 ? 1.f : -1.f) * Rs.FRandRange(17.f, 22.f), 0.75f);
			B.Tri(C + FVector(FMath::Cos(an), FMath::Sin(an), 0) * t, C + FVector(FMath::Cos(an + 2.3f), FMath::Sin(an + 2.3f), 0.25f) * t * 0.6f, C + FVector(FMath::Cos(an + 4.1f), FMath::Sin(an + 4.1f), 0) * t * 0.8f);
		}
	}
	// lueur au pied de chaque fleche : on la voit a travers la dentelle, seule lumiere a -7
	B.Tr = FTransform::Identity; B.Cur = 2; for (int32 c = -1; c <= 1; c += 2) B.Tronc(8, FVector(-41.5f, c * 13.5f, 70.f), 0.9f, 73.5f, 0.3f, 0.f);
	for (int32 s = 0; s < 3; s++) PM->CreateMeshSection(s, B.S[s].P, B.S[s].T, B.S[s].N, TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
}

// normales lissees : moyenne des faces voisines qui font moins de ~37 degres entre elles (les aretes vives restent vives)
static void MzLisser(FSec& s, float CosSeuil)
{
	TMap<FIntVector, TArray<int32>> G;
	for (int32 i = 0; i < s.P.Num(); i++) G.FindOrAdd(FIntVector((int32)FMath::RoundToInt(s.P[i].X), (int32)FMath::RoundToInt(s.P[i].Y), (int32)FMath::RoundToInt(s.P[i].Z))).Add(i);
	TArray<FVector> Nv = s.N;
	for (const auto& kv : G) for (int32 i : kv.Value) { FVector n = FVector::ZeroVector; for (int32 j : kv.Value) if (FVector::DotProduct(s.N[i], s.N[j]) > CosSeuil) n += s.N[j]; Nv[i] = n.GetSafeNormal(); }
	s.N = Nv;
}

void MzConstruireCloche(UProceduralMeshComponent* PM, float Hauteur)
{
	FBat B; const float E = Hauteur; const int32 NS = 128; const float Sol = 0.28f * E; // hauteur du sol dans ce repere : la cloche est enterree jusque-la
	// de guingois : inclinee, la levre enfouie d'un cote
	B.Tr = FTransform(FRotator(40, 80, 6), FVector(0, 0, 0));
	// profil exterieur (rayon, hauteur) : pince, robe evasee, epaule, cerveau ; puis profil interieur (epaisseur du bronze)
	const FVector2D Ext[] = { {0.50f, 0.0f}, {0.56f, 0.012f}, {0.565f, 0.04f}, {0.52f, 0.09f}, {0.45f, 0.17f}, {0.395f, 0.28f}, {0.35f, 0.42f}, {0.32f, 0.58f}, {0.305f, 0.72f}, {0.30f, 0.80f}, {0.28f, 0.86f}, {0.22f, 0.915f}, {0.12f, 0.955f}, {0.0f, 0.97f} };
	const FVector2D Int[] = { {0.50f, 0.0f}, {0.47f, 0.05f}, {0.41f, 0.15f}, {0.35f, 0.28f}, {0.31f, 0.42f}, {0.28f, 0.58f}, {0.265f, 0.72f}, {0.24f, 0.82f}, {0.14f, 0.89f}, {0.0f, 0.905f} };
	auto Pt = [&](const FVector2D& p, int32 k, float Bosse) { const float a = 2 * PI * k / NS; const float r = p.X * (1 + Bosse); return FVector(r * FMath::Cos(a), r * FMath::Sin(a), p.Y) * E; };
	// ebrechure : un grand eclat manque dans le bord, plus une fissure qui remonte
	auto Manque = [&](int32 k, float z) { const float a = 360.f * (k + 0.5f) / NS; const float da = FMath::Abs(a - 22.f); return (da < 17.f - z * 70.f) || (da < 1.6f && z < 0.5f) || (FMath::Abs(a - 62.f) < 6.f - z * 60.f); };
	B.Cur = 0;
	for (int32 k = 0; k < NS; k++)
	{
		const float bo = 0.012f * FMath::Sin(k * 1.7f) + 0.008f * FMath::Sin(k * 0.6f + 1.f); const float bo2 = 0.012f * FMath::Sin((k + 1) * 1.7f) + 0.008f * FMath::Sin((k + 1) * 0.6f + 1.f);
		for (int32 i = 0; i + 1 < UE_ARRAY_COUNT(Ext); i++)
		{
			if (Manque(k, (Ext[i].Y + Ext[i + 1].Y) * 0.5f)) continue;
			const FVector A = Pt(Ext[i], k, bo), Bq = Pt(Ext[i], k + 1, bo2), C = Pt(Ext[i + 1], k + 1, bo2), D = Pt(Ext[i + 1], k, bo);
			if (Ext[i + 1].X <= 0) B.Tri(A, Bq, C); else B.Quad(A, Bq, C, D);
		}
		for (int32 i = 0; i + 1 < UE_ARRAY_COUNT(Int); i++)
		{
			if (Manque(k, (Int[i].Y + Int[i + 1].Y) * 0.5f)) continue;
			const FVector A = Pt(Int[i], k, bo), Bq = Pt(Int[i], k + 1, bo2), C = Pt(Int[i + 1], k + 1, bo2), D = Pt(Int[i + 1], k, bo);
			if (Int[i + 1].X <= 0) B.Tri(A, C, Bq); else B.Quad(A, D, C, Bq);
		}
	}
	// filets en relief sur la robe et l'epaule
	for (float z : { 0.10f, 0.125f, 0.74f, 0.77f })
	{
		float r = 0.3f; for (int32 i = 0; i + 1 < UE_ARRAY_COUNT(Ext); i++) if (z >= Ext[i].Y && z <= Ext[i + 1].Y) r = FMath::Lerp(Ext[i].X, Ext[i + 1].X, (z - Ext[i].Y) / (Ext[i + 1].Y - Ext[i].Y));
		for (int32 k = 0; k < NS; k++) { if (Manque(k, z)) continue; B.Poutre(Pt(FVector2D(r + 0.006f, z), k, 0), Pt(FVector2D(r + 0.006f, z), k + 1, 0), 0.012f * E, 0.014f * E); }
	}
	// anses de suspension brisees sur le cerveau
	for (int32 s = 0; s < 3; s++)
	{
		const float a = FMath::DegreesToRadians(s * 120.f + 20.f); const FVector Rd(FMath::Cos(a), FMath::Sin(a), 0); const int32 nb = s == 0 ? 6 : (s == 1 ? 3 : 2); // deux anses cassees
		for (int32 i = 0; i < nb; i++)
		{
			const float t0 = PI * i / 6.f, t1 = PI * (i + 1) / 6.f;
			B.Poutre((Rd * (0.11f - 0.055f * FMath::Cos(t0)) + HAUT * (0.955f + 0.075f * FMath::Sin(t0))) * E, (Rd * (0.11f - 0.055f * FMath::Cos(t1)) + HAUT * (0.955f + 0.075f * FMath::Sin(t1))) * E, 0.03f * E, 0.03f * E);
		}
	}
	// glacons : pendent a la verticale sous la partie relevee de la levre
	const FTransform Incl = B.Tr; B.Tr = FTransform::Identity; B.Cur = 1;
	for (int32 k = 0; k < NS; k++)
	{
		const FVector L = Incl.TransformPosition(Pt(FVector2D(0.53f, 0.0f), k, 0));
		if (L.Z < Sol + 2.f || Manque(k, 0)) continue;
		const float Lg = FMath::Min((L.Z - Sol) * 0.75f, (0.05f + 0.09f * FMath::Abs(FMath::Sin(k * 2.3f))) * E);
		B.Tronc(5, L, 0.012f * E + 0.004f * E * FMath::Abs(FMath::Sin(k * 1.3f)), L.Z - Lg, 0, k * 17.f);
	}
	// point d'impact : la ou la robe sort du sol (z = Sol), bourrelet de glace et eboulis souleves tout autour
	FRandomStream Rs(7); const FVector Axe = Incl.TransformPosition(FVector(0, 0, 0.5f * E));
	for (int32 k = 0; k < NS; k += 2)
	{
		FVector Pr = Incl.TransformPosition(Pt(Ext[0], k, 0));
		for (int32 i = 1; i < UE_ARRAY_COUNT(Ext); i++)
		{
			const FVector Cu = Incl.TransformPosition(Pt(Ext[i], k, 0));
			if ((Pr.Z - Sol) * (Cu.Z - Sol) < 0)
			{
				const FVector X = FMath::Lerp(Pr, Cu, (Sol - Pr.Z) / (Cu.Z - Pr.Z)); const FVector Rd = FVector(X.X - Axe.X, X.Y - Axe.Y, 0).GetSafeNormal();
				B.Cur = 1; const float r = Rs.FRandRange(4.f, 9.f);
				B.Tronc(6, FVector(X.X, X.Y, Sol - 6.f) + Rd * Rs.FRandRange(0.f, 6.f), r, Sol + Rs.FRandRange(-0.5f, 3.f), r * 0.5f, Rs.FRandRange(0.f, 60.f)); // bourrelet de neige tassee
				B.Cur = 2;
				for (int32 b = 0; b < 3; b++)
				{
					const float t = Rs.FRandRange(0.f, 1.f) < 0.2f ? Rs.FRandRange(4.f, 8.f) : Rs.FRandRange(0.8f, 3.5f);   // quelques gros blocs, beaucoup de petits
					const FVector C = FVector(X.X, X.Y, Sol - 2.f - t * 0.35f) + Rd * Rs.FRandRange(1.f, 13.f) + FVector(Rs.FRandRange(-4.f, 4.f), Rs.FRandRange(-4.f, 4.f), 0); // a demi enfouis
					const FRotator Ro(Rs.FRandRange(0.f, 90.f), Rs.FRandRange(0.f, 360.f), Rs.FRandRange(0.f, 90.f));
					B.BoxV(C, Ro.RotateVector(FVector(t, 0, 0)), Ro.RotateVector(FVector(0, t * 0.7f, 0)), Ro.RotateVector(FVector(0, 0, t * 0.55f)));
				}
			}
			Pr = Cu;
		}
	}
	MzLisser(B.S[0], 0.8f);
	for (int32 s = 0; s < 3; s++) PM->CreateMeshSection(s, B.S[s].P, B.S[s].T, B.S[s].N, TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), false);
}
