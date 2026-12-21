#include "MzCathedrale.h"
#include "ProceduralMeshComponent.h"
#include "PhysicsEngine/BodySetup.h"
#include "Misc/Crc.h"

namespace
{
	const FVector HAUT(0, 0, 1);

	struct FSec { TArray<FVector> P, N; TArray<int32> T; TArray<FColor> C; TArray<FVector2D> UV; };
	FVector2D Pol2(float r, float AzDeg) { return FVector2D(r * FMath::Cos(FMath::DegreesToRadians(AzDeg)), r * FMath::Sin(FMath::DegreesToRadians(AzDeg))); }

	// petit bruit deterministe dans [0, 1] : hauteur des murs brises, pans ecroules
	float Brise(float x, float Graine) { return 0.5f + 0.5f * FMath::Sin(x * 1.37f + Graine) * FMath::Sin(x * 0.61f + Graine * 2.3f + 1.1f); }

	// couleurs de sommet (lineaires) lues par le materiau commun
	const FColor C_NEIGE(191, 199, 212), C_OS(140, 128, 102), C_ROCHE(13, 13, 14), C_SOLROC(18, 17, 15), C_NEVE(153, 163, 179), C_CRISTAL(10, 158, 184), C_BRONZE(89, 51, 20);

	struct FBat
	{
		// 4..7 : première manifestation. 8..13 : Glace II à VII. 14..19 : Feu II à VII.
		FSec S[20]; FSec SC; int32 Cur = 0; FTransform Tr = FTransform::Identity; FColor Coul = FColor::White; bool bCol = false, bVis = true;

		static void Ajout(FSec& s, const FVector& a, const FVector& b, const FVector& c, const FColor& Co)
		{
			const FVector n = FVector::CrossProduct(b - a, c - a).GetSafeNormal();
			const int32 i = s.P.Num(); s.P.Add(a * 100.0); s.P.Add(b * 100.0); s.P.Add(c * 100.0);
			s.N.Add(n); s.N.Add(n); s.N.Add(n); s.C.Add(Co); s.C.Add(Co); s.C.Add(Co);
			s.T.Add(i); s.T.Add(i + 2); s.T.Add(i + 1);
		}
		// triangle dont la normale est (B-A) x (C-A) ; copie dans la collision si bCol
		void Tri(const FVector& A, const FVector& B, const FVector& C)
		{
			const FVector a = Tr.TransformPosition(A), b = Tr.TransformPosition(B), c = Tr.TransformPosition(C);
			if (bVis) Ajout(S[Cur], a, b, c, Coul); if (bCol) Ajout(SC, a, b, c, Coul);
		}
		// triangle tourne vers le point Dedans (parois des grottes)
		void TriVers(const FVector& A, const FVector& B, const FVector& C, const FVector& Dedans)
		{
			if (FVector::DotProduct(FVector::CrossProduct(B - A, C - A), Dedans - A) < 0) Tri(A, C, B); else Tri(A, B, C);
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
		// pave donne par ses bornes
		void Pave(float x0, float x1, float y0, float y1, float z0, float z1) { Box(FVector((x0 + x1) * 0.5f, (y0 + y1) * 0.5f, (z0 + z1) * 0.5f), FVector((x1 - x0) * 0.5f, (y1 - y0) * 0.5f, (z1 - z0) * 0.5f)); }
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
			const bool bc = bCol; bCol = false;
			Box(C + FVector(0, 0, w * 1.6f), FVector(w * 0.22f, w * 0.22f, w * 1.6f));
			Box(C + FVector(0, 0, w * 1.5f), FVector(w, w * 0.2f, w * 0.2f)); Box(C + FVector(0, 0, w * 1.5f), FVector(w * 0.2f, w, w * 0.2f));
			Box(C + FVector(0, 0, w * 2.6f), FVector(w * 0.6f, w * 0.16f, w * 0.16f)); Box(C + FVector(0, 0, w * 2.6f), FVector(w * 0.16f, w * 0.6f, w * 0.16f));
			bCol = bc;
		}
		// pinacle : fut carre, quatre petits gables, fleche a quatre pans, fleuron
		void Pinacle(const FVector& C, float w, float hFut, float hFleche)
		{
			const int32 Av = Cur; Cur = 0; const bool bc = bCol; bCol = false;
			Box(C + FVector(0, 0, hFut * 0.5f), FVector(w * 0.5f, w * 0.5f, hFut * 0.5f));
			Box(C + FVector(0, 0, hFut), FVector(w * 0.62f, w * 0.62f, w * 0.12f));
			Tronc(4, C + FVector(0, 0, hFut), w * 0.72f, C.Z + hFut + hFleche, 0, 45);
			Fleuron(C + FVector(0, 0, hFut + hFleche - w * 0.6f), w * 0.3f);
			Cur = Av; bCol = bc;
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
			const bool bc = bCol; bCol = false;
			const FVector U = FVector::CrossProduct(HAUT, Nr); TArray<FVector> C; float zn = 0;
			Contour(O,Nr,w,h,.12f,C,zn);
			// Grisailles d'ambre et de lapis. Le plomb suit les pétales du
			// vitrail plutôt qu'une grille projetée dans le repère du monde.
			const FColor SauveTeinte=Coul;
			if(Sec==1)
			{
				Cur=3; Coul=FColor(4,11,24); Poly(C);
				const int32 Registres=h>12.f ? 3 : 2;
				const float PasVerre=zn/Registres;
				const float Variante=Brise(O.X*.6f,O.Y);
				auto Verre=[&](float Lateral,float Eleve,float Prof)
				{
					return O+U*Lateral+HAUT*Eleve+Nr*Prof;
				};
				for(int32 Bande=0;Bande<Registres;++Bande)
				{
					const float HVerre=PasVerre*(Bande+.5f);
					const float RayonVerre=FMath::Min(w,PasVerre)*.446f;
					auto Rosette=[&](int32 Dent,float Ratio,float Prof)
					{
						const float PhaseVerre=Dent*PI/8.f;
						return Verre(RayonVerre*Ratio*FMath::Sin(PhaseVerre),
							HVerre+RayonVerre*Ratio*FMath::Cos(PhaseVerre),Prof);
					};
					for(int32 Dent=0;Dent<16;Dent+=2)
					{
						const bool BrisVerre=Brise(Dent*.71f+Bande,Variante*4.f)>.87f;
						// Une cassure traverse le registre bas du vitrail au-dessus du bas-côté.
						const bool Fracture=O.X>-16. && O.X<-5. && O.Y>14. && Nr.Y<-.8 && Bande==0;
						if(Fracture && (Dent==6 || Dent==8 || Dent==10)){
							Cur=3; Coul=C_BRONZE;
							Poutre(Rosette(Dent,1.f,.185f),Rosette(Dent+1,.75f,.21f),.055f,.053f);
							Coul=FColor(34,83,111);
							Tri(Rosette(Dent,1.f,.175f),Rosette(Dent+1,.75f,.176f),Rosette(Dent+1,.94f,.18f));
							continue;
						}
						if(BrisVerre) continue;
						Cur=3; Coul=Dent%4==0 ? FColor(15,98,141) : FColor(32,54,106);
						Quad(Rosette(Dent,.17f,.151f),Rosette(Dent+1,.56f,.151f),
							Rosette(Dent,.92f,.151f),Rosette(Dent-1,.56f,.151f));
						Coul=Variante>.48f ? FColor(133,43,14) : FColor(114,124,128);
						Tri(Rosette(Dent+1,.65f,.152f),Rosette(Dent+2,.96f,.152f),Rosette(Dent,.96f,.152f));
						Coul=C_BRONZE;
						Poutre(Rosette(Dent,1.f,.185f),Rosette(Dent+2,1.f,.185f),.074f,.071f);
						Cur=2;
						Tri(Verre(0,HVerre,.179f),Rosette(Dent+2,.129f,.179f),Rosette(Dent,.129f,.179f));
					}
				}
				Cur=3; Coul=C_BRONZE;
				for(float Bord : {-1.f,1.f})
				{
					Poutre(Verre(Bord*w*.435f,0,.19f),Verre(Bord*w*.435f,zn,.19f),.072f,.072f);
					Poutre(Verre(Bord*w*.39f,zn,.19f),Verre(0,zn+.8f*(h-zn),.19f),.09f,.097f);
				}
				Cur=2;
				const float HLosange=zn+(h-zn)*.37f;
				Quad(Verre(0,HLosange-.14f*w,.17f),Verre(.071f*w,HLosange,.17f),
					Verre(0,HLosange+.14f*w,.17f),Verre(-.071f*w,HLosange,.17f));
			}
			else { Cur=Sec; Poly(C); }
			Coul=SauveTeinte;
			Cur = 0; Contour(O, Nr, w + 0.3f, h + 0.2f, 0.2f, C, zn);
			for (int32 i = 1; i + 1 < C.Num(); i++) Poutre(C[i], C[i + 1], 0.5f, 0.34f);
			Poutre(C.Last(), C[0], 0.5f, 0.34f);
			Box(O + Nr * 0.25f, FVector(FMath::Abs(Nr.X) > 0.5f ? 0.3f : w * 0.5f + 0.35f, FMath::Abs(Nr.X) > 0.5f ? w * 0.5f + 0.35f : 0.3f, 0.18f), 0);
			if (bRemplage)
			{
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
			bCol = bc;
		}
		// arc brise entre A et B (meme hauteur) qui monte de Fl : nervure de voute ou arcade. bMoitie = seulement la moitie depuis A (arc rompu)
		void Arc(const FVector& A, const FVector& B, float Fl, float w, float h, bool bMoitie = false)
		{
			const FVector D = B - A; const float L = D.Size(); if (L < 1e-3f) return; const FVector u = D / L;
			auto Pt = [&](float t) // t de 0 a 1 le long de l'arc
			{
				const bool g = t <= 0.5f; const float th = FMath::DegreesToRadians((g ? t : 1.f - t) * 2.f * 60.f);
				const float s = L - L * FMath::Cos(th), z = L * FMath::Sin(th) * Fl / (0.866f * L);
				return A + u * (g ? s : L - s) + HAUT * z;
			};
			const int32 n = bMoitie ? 4 : 8;
			for (int32 i = 0; i < n; i++) Poutre(Pt(i / 8.f), Pt((i + 1) / 8.f), w, h);
		}
		// gable ajoure (wimperg) : triangle de pierre en dentelle, fleuron au sommet
		void Gable(const FVector& O, const FVector& Nr, float DemiL, float zBas, float Haut, float Dec)
		{
			const bool bc = bCol; bCol = false;
			const FVector U = FVector::CrossProduct(HAUT, Nr); Cur = 0;
			const FVector G = O - U * DemiL + HAUT * zBas + Nr * Dec, D = O + U * DemiL + HAUT * zBas + Nr * Dec, Sm = O + HAUT * (zBas + Haut) + Nr * Dec;
			Poutre(G, Sm, 0.5f, 0.55f); Poutre(D, Sm, 0.5f, 0.55f); Poutre(G, D, 0.5f, 0.45f);
			Poutre((G + D) * 0.5, Sm, 0.3f, 0.3f); Poutre((G + Sm) * 0.5, (D + Sm) * 0.5, 0.3f, 0.3f);
			Poutre((G + D) * 0.5, (G + Sm) * 0.5, 0.25f, 0.25f); Poutre((G + D) * 0.5, (D + Sm) * 0.5, 0.25f, 0.25f);
			for (int32 k = 1; k < 6; k++) { Box(FMath::Lerp(G, Sm, k / 6.f) + HAUT * 0.4f, FVector(0.22f, 0.22f, 0.4f)); Box(FMath::Lerp(D, Sm, k / 6.f) + HAUT * 0.4f, FVector(0.22f, 0.22f, 0.4f)); }
			Pinacle(Sm - HAUT * 0.3f, 0.7f, 1.2f, 3.2f);
			bCol = bc;
		}
		// portail : voussures emboitees qui s'enfoncent vers la porte, gable ajoure ; porte eclairee ou ouverte (franchissable)
		void Portail(const FVector& O, const FVector& Nr, float w, float h, bool bOuvert = false)
		{
			const bool bc = bCol; bCol = false;
			const FVector U = FVector::CrossProduct(HAUT, Nr); TArray<FVector> C; float zn = 0;
			for (int32 k = 0; k < 4; k++)
			{
				Cur = 0; const float ww = w + k * 1.3f, hh = h + k * 1.0f, dec = 0.5f + k * 0.55f;
				Contour(O, Nr, ww, hh, dec, C, zn);
				for (int32 i = 1; i + 1 < C.Num(); i++) Poutre(C[i], C[i + 1], 0.7f, 0.62f);
				Poutre(C.Last(), C[0], 0.7f, 0.62f);
			}
			if (!bOuvert)
			{
				Contour(O, Nr, w - 0.3f, h - 0.2f, 0.3f, C, zn); Cur = 2; Poly(C);
				Cur = 0; Poutre(O + Nr * 0.5f, O + HAUT * (h * 0.72f) + Nr * 0.5f, 0.4f, 0.4f); // trumeau
			}
			Gable(O, Nr, w * 0.5f + 2.6f, h + 1.6f, (w + 5.2f) * 0.85f, 2.3f);
			for (int32 c = -1; c <= 1; c += 2) Pinacle(O + U * (c * (w * 0.5f + 2.6f)) + Nr * 1.6f, 1.1f, h + 2.5f, 5.f);
			bCol = bc;
		}
		// une travee d'arcs-boutants : culee exterieure, pile intermediaire (posee sur une colonne du bas-cote), deux volees, pinacles.
		// Etat 1 : effondree, il reste la culee rompue et la volee gisant au pied.
		void Travee(const FVector& O, const FVector& d, int32 Etat = 0, bool bColonne = true)
		{
			Cur = 0; const float Lacet = FMath::RadiansToDegrees(FMath::Atan2(d.Y, d.X)); const bool bc = bCol;
			const FVector Cote = FVector::CrossProduct(d, HAUT);
			if (Etat == 0)
			{
				bCol = true;
				Box(O + d * 17.6f + HAUT * 13.5f, FVector(1.6f, 0.8f, 13.5f), Lacet); Box(O + d * 18.6f + HAUT * 6.f, FVector(1.0f, 0.95f, 6.f), Lacet);
				Box(O + d * 10.5f + HAUT * 20.f, FVector(1.0f, 0.7f, 6.5f), Lacet);
				if (bColonne) Box(O + d * 10.5f + HAUT * 6.75f, FVector(0.6f, 0.6f, 6.75f), Lacet);
				bCol = false;
				Pinacle(O + d * 17.6f + HAUT * 27.f, 1.5f, 3.f, 6.5f); Pinacle(O + d * 18.9f + HAUT * 12.f, 1.0f, 1.5f, 3.5f); Pinacle(O + d * 10.5f + HAUT * 26.5f, 1.25f, 2.5f, 5.5f);
				Poutre(O + d * 16.2f + HAUT * 20.5f, O + d * 11.4f + HAUT * 23.2f, 0.55f, 0.9f); Poutre(O + d * 9.6f + HAUT * 23.2f, O + d * 5.f + HAUT * 26.3f, 0.55f, 0.9f);
				Poutre(O + d * 16.2f + HAUT * 24.6f, O + d * 11.4f + HAUT * 26.4f, 0.5f, 0.8f); Poutre(O + d * 9.6f + HAUT * 26.6f, O + d * 5.f + HAUT * 29.6f, 0.5f, 0.8f);
				Pinacle(O + d * 5.3f + HAUT * 31.f, 0.9f, 1.2f, 3.2f);
			}
			else
			{
				const float h = 7.f + 9.f * Brise(O.X * 0.7f + d.Y * 3.f + d.X, 3.f);
				bCol = true;
				Box(O + d * 17.6f + HAUT * (h * 0.5f), FVector(1.6f, 0.8f, h * 0.5f), Lacet); Box(O + d * 18.6f + HAUT * 4.f, FVector(1.0f, 0.95f, 4.f), Lacet);
				if (bColonne) Box(O + d * 10.5f + HAUT * 2.5f, FVector(0.6f, 0.6f, 2.5f), Lacet);
				// la volee gisant sur la terrasse, des blocs de la pile
				Poutre(O + d * 19.5f + Cote * 2.5f + HAUT * 0.5f, O + d * 25.f + Cote * 0.5f + HAUT * 0.9f, 0.55f, 0.9f);
				Box(O + d * 21.f - Cote * 1.5f + HAUT * 0.7f, FVector(1.f, 0.7f, 0.7f), Lacet + 35.f);
				bCol = false;
				Poutre(O + d * 22.f - Cote * 0.5f + HAUT * 0.4f, O + d * 26.f - Cote * 2.5f + HAUT * 0.6f, 0.5f, 0.8f);
			}
			bCol = bc;
		}
		void Tourelle(const FVector& C, float r, float h, float hFleche)
		{
			Cur = 0; Tronc(8, C, r, C.Z + h, r * 0.94f, 22.5f); Tronc(8, C + FVector(0, 0, h), r * 1.12f, C.Z + h + 0.5f, r * 1.12f, 22.5f);
			Tronc(8, C + FVector(0, 0, h + 0.5f), r * 1.05f, C.Z + h + hFleche, 0, 22.5f); Fleuron(C + FVector(0, 0, h + hFleche - 0.4f), r * 0.3f);
		}

		void Tour(float cx, float cy, bool bBrisee)
		{
			const float hw[3] = { 8.5f, 8.2f, 7.9f }; const float zz[4] = { 0, 19, 38, 55 }; const float sy = cy > 0 ? 1.f : -1.f;
			const FVector Nrm[4] = { FVector(-1, 0, 0), FVector(0, sy, 0), FVector(1, 0, 0), FVector(0, -sy, 0) }; // facade, cote exterieur, arriere, cote interieur
			for (int32 e = 0; e < 3; e++)
			{
				Cur = 0; const float zm = (zz[e] + zz[e + 1]) * 0.5f, hz = (zz[e + 1] - zz[e]) * 0.5f;
				bCol = e == 0; Box(FVector(cx, cy, zm), FVector(hw[e], hw[e], hz)); bCol = false;
				Box(FVector(cx, cy, zz[e + 1]), FVector(hw[e] + 0.5f, hw[e] + 0.5f, 0.35f));
				const float cb = 1.9f - e * 0.35f;
				for (int32 a = -1; a <= 1; a += 2) for (int32 b = -1; b <= 1; b += 2)
				{
					const FVector C(cx + a * hw[0], cy + b * hw[0], 0);
					bCol = e == 0; Box(C + FVector(0, 0, zm), FVector(cb, cb, hz)); bCol = false;
					if (e < 2) Pinacle(C + FVector(a * (cb - 0.55f), b * (cb - 0.55f), zz[e + 1]), 1.0f, 2.2f, 4.5f); else Pinacle(C + FVector(0, 0, zz[3]), 2.3f, 5.f, 10.f);
				}
				for (int32 f = 0; f < 4; f++)
				{
					const FVector& n = Nrm[f]; const FVector U = FVector::CrossProduct(HAUT, n); const FVector Fc = FVector(cx, cy, 0) + n * (hw[e] + 0.02f);
					const bool bCache = (f == 3 && e < 2) || (f == 2 && e < 2);
					Cur = 0; bCol = e == 0; Box(Fc + n * 0.55f + FVector(0, 0, zm), FVector(FMath::Abs(n.X) > 0.5f ? 0.6f : 0.75f, FMath::Abs(n.X) > 0.5f ? 0.75f : 0.6f, hz)); bCol = false; // contrefort median
					if (e == 2) Pinacle(Fc + n * 0.55f + FVector(0, 0, zz[3]), 1.2f, 2.5f, 5.5f);
					if (bCache) continue;
					if (e == 0) { if (f != 0) { Ogive(Fc + U * 3.9f + HAUT * 4.f, n, 2.6f, 11.f); Ogive(Fc - U * 3.9f + HAUT * 4.f, n, 2.6f, 11.f); } }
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
			// fleche octogonale ajouree : nervures, lancettes, ardoises. Brisee : elle s'arrete en dents de scie a mi-hauteur.
			auto V = [&](int32 k, float f) { const float a = FMath::DegreesToRadians(22.5f + k * 45.f), r = 7.4f * (1 - f); return FVector(cx + r * FMath::Cos(a), cy + r * FMath::Sin(a), 68.5f + 40.f * f); };
			// La déchirure descend vers la terrasse sud où repose la pointe.
			constexpr float Rupture[8]={.48f,.59f,.63f,.51f,.35f,.24f,.27f,.39f};
			auto Coupe = [&](int32 k) { return bBrisee ? Rupture[k%8] : 2.f; };
			// Quatre étages de lancettes. Le vent passe encore sous les arcs de la tour rompue.
			const FColor TeinteAvant=Coul;
			for (int32 k=0;k<8;++k)
			{
				const float ck=Coupe(k), Limite=FMath::Min(ck,Coupe((k+1)%8));
				Cur=0;
				Poutre(V(k,0),V(k,FMath::Min(.9f,ck)),.79f,.79f);
				for(int32 j=0;j<4;++j){
					const float Bas=.22f*j, Haut=Bas+.22f;
					if(Bas>=Limite) break;
					auto Face=[&](double U,float H){return FMath::Lerp(V(k,H),V(k+1,H),U);};
					Cur=0;
					Poutre(V(k,Bas),V(k+1,Bas),.54f,.52f);
					if(Haut>Limite){
						// Les départs des arcs restent solidaires des nervures.
						for(int32 CoteBris:{0,1}){
							if(Coupe(k+CoteBris)<=Bas+.133f) continue;
							const FVector Joint=V(k+CoteBris,Bas+.105f);
							const FVector Dent=Face(CoteBris?.82:.18,Bas+.144f);
							Poutre(Joint,Dent,.51f,.51f);
							Cur=3; Coul=C_NEIGE;
							Poutre(Joint+HAUT*.26,Dent+HAUT*.26,.53f,.15f);
							Cur=0; Coul=TeinteAvant;
						}
						break;
					}
					const FVector Pointe=Face(.5,Haut);
					for(int32 Lateral:{-1,1}){
						const double Cote=.5+Lateral*.5;
						const FVector Appui=Face(Cote,Bas+.105f);
						const FVector Coude=Face(.5+Lateral*.38,Bas+.17f);
						Poutre(Appui,Coude,.39f,.42f);
						Poutre(Coude,Pointe,.39f,.42f);
					}
					Cur=3;
					Coul=C_BRONZE;
					Poutre(Face(.5,Bas),Pointe,.18f,.18f);
					// Les ardoises protègent les reins de chaque arc.
					Coul=k%2?FColor(12,25,44):FColor(20,42,57);
					for(int32 Lateral:{-1,1}){
						const double Cote=.5+Lateral*.5;
						const FVector A=Face(Cote,Bas+.105f),B=Face(.5+Lateral*.38,Bas+.17f),D=Face(Cote,Haut);
						if(Lateral>0) Quad(A,D,Pointe,B); else Quad(A,B,Pointe,D);
					}
					Coul=C_NEIGE;
					Poutre(V(k,Haut),V(k+1,Haut),.68f,.18f);
					Coul=TeinteAvant; Cur=0;
				}
				if(bBrisee){
					Cur=3; Coul=C_NEIGE;
					const FVector Sommet=V(k,ck);
					const FVector Devers=(V(k,0)-FVector(cx,cy,68.5)).GetSafeNormal();
					Poutre(V(k,ck-.011f),Sommet+Devers*.19,.94f,1.04f);
					const FVector Glace=Sommet+Devers*.55-HAUT*.18;
					Poutre(Glace,Glace-HAUT*(k%2?1.14:2.06),.17f,.18f);
					Coul=C_BRONZE;
					Poutre(Sommet-HAUT*.64,Sommet+HAUT*.39+Devers*.43,.18f,.19f);
					Coul=TeinteAvant; Cur=0;
				}
			}
			if (!bBrisee) { Tronc(8, FVector(cx, cy, 68.5f + 40.f * 0.88f), 7.4f * 0.12f + 0.3f, 109.f, 0, 22.5f); Fleuron(FVector(cx, cy, 108.2f), 1.1f); }
		}

		// mur droit le long de X (dans le repere courant), en pans de hauteur inegale. Casse = part de la hauteur perdue au pire ;
		// certains pans sont ecroules jusqu'au pied. Les pans dont le milieu tombe dans [Tr0, Tr1] manquent (breche).
		float HautPan(float xm, float z0, float z1, float Casse, float Graine) const
		{
			if (Casse > 0.3f && Brise(xm * 0.31f, Graine + 5.f) > 0.86f) return z0 + (z1 - z0) * 0.12f;
			return z1 - Casse * (z1 - z0) * FMath::Square(Brise(xm, Graine));
		}
		void MurX(float xa, float xb, float y, float z0, float z1, float ep, float Casse, float Graine, float Tr0 = 1.f, float Tr1 = 0.f)
		{
			const int32 n = FMath::Max(1, FMath::RoundToInt((xb - xa) / 1.7f)); const float l = (xb - xa) / n;
			for (int32 i = 0; i < n; i++)
			{
				const float xm = xa + (i + 0.5f) * l; if (xm > Tr0 && xm < Tr1) continue;
				const float zt = HautPan(xm, z0, z1, Casse, Graine);
				Box(FVector(xm, y, (z0 + zt) * 0.5f), FVector(l * 0.5f + 0.02f, ep * 0.5f, (zt - z0) * 0.5f));
			}
		}
		// hauteur la plus basse des pans de MurX qui couvrent [x0, x1]
		float HautMin(float xa, float xb, float x0, float x1, float z0, float z1, float Casse, float Graine, float Tr0 = 1.f, float Tr1 = 0.f) const
		{
			const int32 n = FMath::Max(1, FMath::RoundToInt((xb - xa) / 1.7f)); const float l = (xb - xa) / n; float m = z1;
			for (int32 i = 0; i < n; i++)
			{
				const float a = xa + i * l, b = a + l; if (b < x0 || a > x1) continue; const float xm = (a + b) * 0.5f;
				m = FMath::Min(m, (xm > Tr0 && xm < Tr1) ? z0 : HautPan(xm, z0, z1, Casse, Graine));
			}
			return m;
		}
		// mur entre deux points (plan), pans de hauteur inegale
		void MurSeg(const FVector2D& A, const FVector2D& B, float z0, float z1, float ep, float Casse, float Graine)
		{
			const FVector2D D = B - A; const float L = D.Size(); if (L < 1e-3f) return; const float Lacet = FMath::RadiansToDegrees(FMath::Atan2(D.Y, D.X));
			const int32 n = FMath::Max(1, FMath::RoundToInt(L / 1.7f));
			for (int32 i = 0; i < n; i++)
			{
				const FVector2D M = A + D * ((i + 0.5f) / n); const float zt = HautPan(Graine * 3.f + i * 1.9f, z0, z1, Casse, Graine);
				Box(FVector(M.X, M.Y, (z0 + zt) * 0.5f), FVector(L / n * 0.5f + 0.02f, ep * 0.5f, (zt - z0) * 0.5f), Lacet);
			}
		}
		// bloc de pierre tombe, tourne au hasard, a demi enfonce
		void Bloc(const FVector& C, float t, FRandomStream& Rs)
		{
			const FRotator Ro(Rs.FRandRange(-25.f, 25.f), Rs.FRandRange(0.f, 360.f), Rs.FRandRange(-25.f, 25.f));
			BoxV(C, Ro.RotateVector(FVector(t, 0, 0)), Ro.RotateVector(FVector(0, t * Rs.FRandRange(0.5f, 0.9f), 0)), Ro.RotateVector(FVector(0, 0, t * Rs.FRandRange(0.4f, 0.7f))));
		}
		// gravats : n blocs dans un disque, les gros (t > 0,55) arretent le marcheur
		void Gravats(const FVector& C, float R, int32 n, float tMin, float tMax, FRandomStream& Rs)
		{
			const int32 Av = Cur; const bool bc = bCol; Cur = 0;
			for (int32 i = 0; i < n; i++)
			{
				const float a = Rs.FRandRange(0.f, 6.283f), r = R * FMath::Sqrt(Rs.FRand()), t = FMath::Lerp(tMin, tMax, FMath::Square(Rs.FRand()));
				bCol = t > 0.55f; Bloc(C + FVector(r * FMath::Cos(a), r * FMath::Sin(a), t * 0.25f), t, Rs);
			}
			Cur = Av; bCol = bc;
		}
		// congere : butte de neige en deux gradins, assez douce pour qu'on la franchisse
		void Congere(const FVector& C, float r, float h, bool bC = true)
		{
			const int32 Av = Cur; const FColor Ac = Coul; const bool bc = bCol; Cur = 3; Coul = C_NEIGE; bCol = bC;
			Tronc(10, C + FVector(0, 0, -0.05f), r, C.Z + h * 0.6f, r * 0.55f, 9.f); Tronc(10, C + FVector(0, 0, h * 0.6f), r * 0.55f, C.Z + h, r * 0.15f, 27.f);
			Cur = Av; Coul = Ac; bCol = bc;
		}
		// brasero sur trepied : braises et lumiere s'il est allume
		void Brasero(const FVector& C, bool bAllume, TArray<FVector>* Lum)
		{
			const int32 Av = Cur; const bool bc = bCol; Cur = 0; bCol = false;
			for (int32 k = 0; k < 3; k++) { const float a = FMath::DegreesToRadians(k * 120.f + 30.f); Poutre(C + FVector(0.45f * FMath::Cos(a), 0.45f * FMath::Sin(a), 0), C + FVector(0, 0, 0.75f), 0.07f, 0.07f); }
			Tronc(8, C + FVector(0, 0, 0.7f), 0.18f, C.Z + 0.98f, 0.42f, 0.f, false);
			Cur = bAllume ? 2 : 0; Tronc(8, C + FVector(0, 0, 0.82f), 0.33f, C.Z + 0.9f, 0.26f, 10.f);
			if (bAllume && Lum) Lum->Add(C + FVector(0, 0, 1.4f));
			Cur = Av; bCol = bc;
		}
	};
}

void MzConstruireCathedrale(UProceduralMeshComponent* PM, UProceduralMeshComponent* Col, FMzRuine& Info)
{
	FBat B; FRandomStream Rs(1248);
	// ======================= MASSIF OCCIDENTAL : deux tours, la sud a perdu la moitie de sa fleche
	B.Tour(-41.5f, 13.5f, false); B.Tour(-41.5f, -13.5f, true);
	// travee centrale creuse : mur de facade perce du portail ouvert, voute haute
	B.Cur = 0; B.bCol = true;
	B.Pave(-49.6f, -48.4f, -5.2f, -3.4f, 0.f, 41.f); B.Pave(-49.6f, -48.4f, 3.4f, 5.2f, 0.f, 41.f); B.Pave(-49.6f, -48.4f, -3.4f, 3.4f, 11.f, 41.f);
	B.bCol = false;
	B.Pave(-48.4f, -33.f, -5.2f, 5.2f, 38.f, 41.f);
	B.Portail(FVector(-49.6f, 0, 0), FVector(-1, 0, 0), 6.2f, 12.5f, true);
	B.Ogive(FVector(-49.62f, 0, 22.f), FVector(-1, 0, 0), 7.2f, 17.f); Info.Vitraux.Add(FVector(-49.f, 0, 30.f)); Info.VitrauxN.Add(FVector(1, 0, 0));
	B.Gable(FVector(-49.6f, 0, 0), FVector(-1, 0, 0), 5.2f, 41.f, 8.5f, 0.3f);
	B.Cur = 0; B.Box(FVector(-49.f, 0, 41.f), FVector(0.5f, 5.4f, 0.5f));
	// morceau de la fleche tombe sur la terrasse sud : un troncon de dentelle couche
	{
		B.Tr = FTransform(FRotator(-72.f, 205.f, 8.f), FVector(-36.f, -30.f, 2.2f)); B.Cur = 0;
		auto Vt = [&](int32 k, float f) { const float a = FMath::DegreesToRadians(22.5f + k * 45.f), r = 3.6f * (1 - f * 0.55f); return FVector(r * FMath::Cos(a), r * FMath::Sin(a), 13.f * f); };
		for (int32 k = 0; k < 8; k++)
		{
			if (k == 2 || k == 5) continue; // nervures arrachees
			B.Poutre(Vt(k, 0), Vt(k, 1), 0.7f, 0.7f);
			if(k==1 || k==4) continue;
			for(int32 j=0;j<2;++j){
				const float H=j*.5f;
				if(j==0) B.Poutre(Vt(k,H),Vt(k+1,H),.46f,.46f);
				const FVector Cle=(Vt(k,H+.5f)+Vt(k+1,H+.5f))*.5;
				for(int32 Flanc:{0,1}){
					const FVector Epaule=Vt(k+Flanc,H+.23f);
					const FVector Coude=FMath::Lerp(Epaule,Cle,.35)+FVector(0,0,.63);
					B.Poutre(Epaule,Coude,.35f,.35f);
					B.Poutre(Coude,Cle,.35f,.35f);
				}
				B.Poutre(Vt(k,H+.5f),Vt(k+1,H+.5f),.35f,.35f);
			}
		}
		B.Tr = FTransform::Identity;
		B.Gravats(FVector(-38.f, -27.f, 0.f), 7.f, 26, 0.3f, 1.3f, Rs);
	}

	// ======================= SOL : dalle de 0,6 m (dessus a 0), percee de l'escalier des cryptes, du jour du choeur et du puits de la salle basse
	B.Cur = 0; B.bCol = true;
	auto Dalle = [&](float x0, float x1, float y0, float y1) { B.Pave(x0, x1, y0, y1, -0.6f, 0.f); };
	Dalle(-48.4f, -15.f, -16.f, 16.f); Dalle(-15.f, -13.f, -16.f, -1.f); Dalle(-15.f, -13.f, 1.f, 16.f); Dalle(-13.f, 25.f, -16.f, 16.f);
	Dalle(25.f, 35.f, -16.f, -2.f); Dalle(25.f, 35.f, 2.f, 16.f);
	Dalle(35.f, 45.f, -16.f, 16.f); Dalle(45.f, 48.f, -16.f, -1.5f); Dalle(45.f, 48.f, 1.5f, 16.f); Dalle(48.f, 54.5f, -16.f, 16.f);
	Dalle(5.f, 25.f, 16.f, 31.f); Dalle(5.f, 25.f, -31.f, -16.f);
	// terrasse du socle autour de l'edifice (3 m d'epaisseur), parvis et marches vers la foire
	auto Terrasse = [&](float x0, float x1, float y0, float y1) { B.Pave(x0, x1, y0, y1, -3.f, 0.f); };
	Terrasse(-52.f, 5.f, 16.f, 35.f); Terrasse(-52.f, 5.f, -35.f, -16.f); Terrasse(25.f, 62.f, 16.f, 35.f); Terrasse(25.f, 62.f, -35.f, -16.f);
	Terrasse(5.f, 25.f, 31.f, 35.f); Terrasse(5.f, 25.f, -35.f, -31.f); Terrasse(54.5f, 62.f, -16.f, 16.f); Terrasse(-52.f, -48.4f, -16.f, 16.f);
	B.Box(FVector(-66.f, 0, -4.3f), FVector(14.f, 24.f, 4.f));
	for (int32 m = 0; m < 4; m++) B.Box(FVector(-81.f - m * 1.6f, 0, -4.6f - m * 0.45f), FVector(1.f, 24.f - m * 0.8f, 4.f));
	B.bCol = false;

	// ======================= NEF ET BAS-COTES EN RUINE : arcades sur piles, murs hauts rompus, bas-cotes ouverts
	// cote nord (s = +1) : tient a peu pres, la tribune du bas-cote ouest est la galerie ; cote sud (s = -1) : tres abime, breche
	const float PilesO[] = { -33.f, -27.5f, -22.f, -16.5f, -11.f, -5.5f, 0.f, 5.f }, PilesE[] = { 25.f, 31.5f, 38.f };
	for (int32 s = -1; s <= 1; s += 2)
	{
		const float CasseH = s > 0 ? 0.22f : 0.62f, CasseB = s > 0 ? 0.08f : 0.45f, GH = s > 0 ? 2.f : 7.f, GB = s > 0 ? 11.f : 4.f;
		const float Br0 = s > 0 ? 1.f : -20.5f, Br1 = s > 0 ? 0.f : -12.5f; // breche du bas-cote sud
		B.Cur = 0; B.bCol = true;
		// piles des grandes arcades et piles de la croisee
		// piles fasciculees : noyau octogonal, quatre colonnettes engagees, base moulurée, chapiteau evase (plus de blocs carres)
		auto Pile = [&](float x, float y, float r, float h)
		{
			const bool bc = B.bCol; B.bCol = false; const FVector O(x, y, 0.f);
			B.Tronc(8, O, r + 0.32f, 0.28f, r + 0.28f, 22.5f); B.Tronc(8, O + FVector(0, 0, 0.28f), r + 0.2f, 0.62f, r + 0.08f, 22.5f); // socle, tore
			B.Tronc(8, O + FVector(0, 0, 0.62f), r, 9.f, r, 22.5f);                                                                    // noyau
			for (int32 k = 0; k < 4; k++) { const float a = HALF_PI * k; const FVector C = O + FVector(r * FMath::Cos(a), r * FMath::Sin(a), 0.62f); B.Tronc(8, C, 0.19f, 9.f, 0.19f, 0.f); B.Tronc(8, C + FVector(0, 0, 8.38f), 0.2f, 9.35f, 0.32f, 0.f); } // colonnettes, chapiteaux
			for (int32 k = 0; k < 4; k++) { const float a = HALF_PI * k + PI / 4; const FVector C = O + FVector(r * 0.8f * FMath::Cos(a), r * 0.8f * FMath::Sin(a), 0.62f); B.Tronc(6, C, 0.1f, 9.f, 0.1f, 0.f); } // fines colonnettes dans les angles
			B.Tronc(8, O + FVector(0, 0, 9.f), r + 0.05f, 9.5f, r + 0.42f, 22.5f); B.Box(O + FVector(0, 0, 9.58f), FVector(r + 0.42f, r + 0.42f, 0.08f)); // corbeille, tailloir
			B.Tronc(8, O + FVector(0, 0, 9.66f), r * 0.85f, h, r * 0.85f, 22.5f);                                                       // dosseret jusqu'au mur haut
			B.bCol = true; B.bVis = false; B.Box(FVector(x, y, h * 0.5f), FVector(r + 0.1f, r + 0.1f, h * 0.5f)); B.bVis = true; B.bCol = bc;
		};
		for (float x : PilesO) if (x > -33.f) { if (x == 5.f) B.Box(FVector(x, s * 5.f, 7.f), FVector(1.3f, 1.3f, 7.f)); else Pile(x, s * 5.f, 0.5f, 12.5f); }
		for (float x : PilesE) { if (x == 25.f) B.Box(FVector(x, s * 5.f, 7.f), FVector(1.3f, 1.3f, 7.f)); else Pile(x, s * 5.f, 0.5f, 12.5f); }
		B.Box(FVector(5.f, s * 16.f, 7.f), FVector(1.f, 1.f, 7.f)); B.Box(FVector(25.f, s * 16.f, 7.f), FVector(1.f, 1.f, 7.f));
		// murs hauts (claire-voie) sur les arcades, et murs des bas-cotes
		if (s > 0) { B.MurX(-33.f, -8.5f, s * 5.f, 17.5f, 31.f, 0.8f, CasseH, GH); B.MurX(-8.5f, 5.f, s * 5.f, 12.5f, 31.f, 0.8f, CasseH, GH + 3.f); for (float x : { -27.5f, -22.f, -16.5f, -11.f }) B.Box(FVector(x, s * 5.f, 15.f), FVector(0.9f, 0.5f, 2.5f)); } // triforium ouvert sur la nef au-dessus de la galerie
		else B.MurX(-33.f, 5.f, s * 5.f, 12.5f, 31.f, 0.8f, CasseH, GH); B.MurX(25.f, 38.f, s * 5.f, 12.5f, 31.f, 0.8f, CasseH * 0.7f, GH + 1.f);
		const bool bGal = s > 0; // galerie : parapet a 15 m sur le mur nord ouest
		B.MurX(-33.f, -8.5f, s * 15.4f, 0.f, bGal ? 15.1f : 14.f, 1.2f, bGal ? 0.f : CasseB, GB, Br0, Br1);
		B.MurX(-8.5f, 5.f, s * 15.4f, 0.f, 14.f, 1.2f, CasseB, GB + 2.f, Br0, Br1); B.MurX(25.f, 38.f, s * 15.4f, 0.f, 14.f, 1.2f, CasseB * 0.6f, GB + 3.f);
		B.bCol = false;
		// arcs des grandes arcades
		for (int32 i = 0; i + 1 < UE_ARRAY_COUNT(PilesO); i++) B.Arc(FVector(PilesO[i] + 0.7f, s * 5.f, 9.66f), FVector(PilesO[i + 1] - 0.7f, s * 5.f, 9.66f), 3.2f, 0.55f, 0.45f);
		for (int32 i = 0; i + 1 < UE_ARRAY_COUNT(PilesE); i++) B.Arc(FVector(PilesE[i] + 0.7f, s * 5.f, 9.66f), FVector(PilesE[i + 1] - 0.7f, s * 5.f, 9.66f), 3.2f, 0.55f, 0.45f);
		// vitraux : dehors sur la face exterieure, dedans sur la face interieure, seulement la ou le mur tient
		for (int32 i = 0; i <= 12; i++)
		{
			const float x = -30.25f + 5.5f * i; if (!(x < 4 || x > 26)) continue;
			const bool bOuest = x < 4.f;
			const float hH = bOuest ? B.HautMin(-33.f, 5.f, x - 1.7f, x + 1.7f, 12.5f, 31.f, CasseH, GH) : B.HautMin(25.f, 38.f, x - 1.7f, x + 1.7f, 12.5f, 31.f, CasseH * 0.7f, GH + 1.f);
			if (hH > 30.4f) { B.Ogive(FVector(x, s * 5.42f, 20.5f), FVector(0, s, 0), 3.3f, 9.8f); B.Ogive(FVector(x, s * 4.58f, 20.5f), FVector(0, -s, 0), 3.3f, 9.8f, 1, false); Info.Vitraux.Add(FVector(x, s * 4.5f, 25.f)); Info.VitrauxN.Add(FVector(0, -s, 0)); }
			const float hB = bOuest ? (x < -8.5f ? B.HautMin(-33.f, -8.5f, x - 1.6f, x + 1.6f, 0.f, bGal ? 15.1f : 14.f, bGal ? 0.f : CasseB, GB, Br0, Br1) : B.HautMin(-8.5f, 5.f, x - 1.6f, x + 1.6f, 0.f, 14.f, CasseB, GB + 2.f, Br0, Br1))
				: B.HautMin(25.f, 38.f, x - 1.6f, x + 1.6f, 0.f, 14.f, CasseB * 0.6f, GB + 3.f);
			if (hB > 12.8f) { B.Ogive(FVector(x, s * 16.02f, 3.f), FVector(0, s, 0), 3.1f, 9.5f); B.Ogive(FVector(x, s * 14.78f, 3.f), FVector(0, -s, 0), 3.1f, 9.5f, 1, false); }
		}
		// arcs-boutants : au sud une travee sur deux est tombee ; au nord celles qui portaient la tribune effondree
		for (int32 i = 0; i <= 12; i++)
		{
			const float xp = -30.25f + 5.5f * i + 2.75f; if (!((xp < 3 || xp > 27) && xp < 37)) continue;
			const bool bRampe = s > 0 && xp > -9.f && xp < 3.f; // la ou la tribune s'est effondree en eboulis
			if (s < 0 && FMath::Abs(xp + 16.5f) < 0.1f) { B.Gravats(FVector(xp - 6.f, -20.5f, 0.f), 1.8f, 12, 0.3f, 1.2f, Rs); continue; } // l'arc-boutant de la breche est tombe avec le mur
			const int32 Etat = (s < 0 && (i % 2 == 1 || Brise(xp, 9.f) > 0.7f)) || bRampe ? 1 : 0;
			B.Travee(FVector(xp, 0, 0), FVector(0, s, 0), Etat, !bRampe);
		}
		// toits en appentis des bas-cotes : il en reste quelques travees
		for (int32 i = 0; i < 13; i++)
		{
			const float x0 = -33.f + i * 5.5f, x1 = FMath::Min(x0 + 5.5f, 38.f); if (x1 <= x0 || (x0 >= 5.f && x1 <= 25.f)) continue;
			const bool bReste = s > 0 ? (x0 >= 25.f) : (x1 <= -22.f || x0 >= 31.f);
			if (bReste) B.Poutre(FVector((x0 + x1) * 0.5f, s * 16.3f, 13.8f), FVector((x0 + x1) * 0.5f, s * 5.4f, 19.2f), x1 - x0, 0.5f);
			else if (Brise(x0, 4.f + s) > 0.55f) B.Poutre(FVector(x0 + 1.f, s * 15.5f, 14.f), FVector(x0 + 2.2f, s * 9.f, 16.5f), 0.35f, 0.35f); // chevron qui pend
		}
	}
	// tribune nord (galerie) au-dessus du bas-cote ouest : on y monte par l'eboulis de la partie effondree
	B.Cur = 0; B.bCol = true;
	B.Pave(-33.f, -8.5f, 5.4f, 14.8f, 13.4f, 14.f);
	B.Poutre(FVector(15.f, 10.f, -0.75f), FVector(-8.6f, 10.f, 13.45f), 6.4f, 1.f); // rampe d'eboulis (collision et dalle visible)
	B.bCol = false;
	for (int32 i = 0; i < 46; i++) // blocs de la tribune tombee, poses sur la rampe
	{
		const float t = Rs.FRand(), x = FMath::Lerp(12.f, -8.f, t); const float z = FMath::Lerp(0.2f, 14.f, t) + 0.25f;
		B.Bloc(FVector(x + Rs.FRandRange(-0.6f, 0.6f), 10.f + Rs.FRandRange(-3.4f, 3.4f) * (Rs.FRand() < 0.7f ? 1.f : 0.f) + (Rs.FRand() < 0.3f ? Rs.FRandRange(-3.6f, 3.6f) : 0.f), z), Rs.FRandRange(0.25f, 0.8f), Rs);
	}
	B.Gravats(FVector(16.5f, 13.6f, 0.f), 1.6f, 10, 0.2f, 0.5f, Rs);
	B.Congere(FVector(-20.f, 10.f, 14.f), 2.6f, 0.35f); B.Congere(FVector(-29.f, 12.f, 14.f), 2.f, 0.3f);
	// Deux filets de schiste affleurent sous la neige de part et autre des jours.
	// Les losanges signalent les travées sans tracer de chemin sur le vide.
	B.Tr=FTransform::Identity;
	B.bCol=false; B.Cur=3;
	for(int32 RiveDalle:{-1,1}){
		for(int32 PasDalle=0;PasDalle<60;++PasDalle){
			const float XJoint=-28.875f+PasDalle*1.1f;
			const float Usure=Brise(PasDalle,RiveDalle*4.f);
			// La poutre écroulée va de (19,4) à (22,-2). Chaque rive contourne son extrémité.
			auto Chemin=[&](double Abscisse){
				const bool Nord=RiveDalle>0;
				const double Ecart=Nord?3.14:1.01;
				const double Detour=FMath::SmoothStep(Nord?12.:16.,Nord?18.:21.,Abscisse)
					*(1.-FMath::SmoothStep(Nord?19.5:22.5,Nord?24.:27.,Abscisse));
				// Au nord, regagner le centre avant la dalle inclinée du bas-côté.
				const double DalleNord=Nord?FMath::SmoothStep(-13.,-10.75,Abscisse)*(1.-FMath::SmoothStep(-5.25,-2.25,Abscisse)):0.;
				return FVector(Abscisse,RiveDalle*(2.81+Ecart*Detour-1.54*DalleNord),.012);
			};
			const FVector Joint=Chemin(XJoint);
			B.Coul=Usure>.72f?FColor(99,111,122):FColor(34,43,58);
			for(int32 Moitie:{-1,1}){
				if(XJoint<12.f && PasDalle%5!=1 && Usure>.81f && Moitie<0)continue;
				B.Poutre(Joint,Chemin(XJoint+.533*Moitie),.235f+.06f*Usure,.026f);
			}
			if(Usure<.65f){
				B.Coul=C_NEIGE;
				B.Tronc(7,Joint+FVector(-.21,RiveDalle*.208,-.038),.262f,.046f,.065f,Usure*47.f);
			}
			if(PasDalle%5==1){
				B.Coul=C_BRONZE;
				B.Box(Joint+HAUT*.021,FVector(.275,.275,.019),45.f);
				B.Coul=C_OS;
				B.Box(Joint+HAUT*.043,FVector(.164,.164,.014),45.f);
			}
			else if(Usure<.4f){
				B.Coul=FColor(136,149,168);
				B.Box(Joint+FVector(.12,RiveDalle*.12,.02),FVector(.16,.12,.015),RiveDalle*12.f);
			}
		}
	}
	B.Coul=FColor::White;
	// Les anciens treuils des fondeurs traversent la nef. Ni l'allée de
	// la dalle ni l'accès à la crypte ne reçoivent de nouvelle collision.
	B.Tr=FTransform::Identity;
	B.bCol=false;
	for(int32 TraveeNef=0;TraveeNef<6;++TraveeNef)
	{
		const float AxeNef=-27.5f+5.5f*TraveeNef;
		const float ChuteChaine=TraveeNef==5 ? .09f : TraveeNef%2 ? 1.52f : .53f;
		for(int32 RiveNef : {-1,1})
		{
			const FVector BaseNef(AxeNef,5.f*RiveNef,0);
			B.Cur=3; B.Coul=FColor(22,17,16);
			for(float Collier : {.67f,3.25f,8.64f})
			{
				B.Tronc(12,BaseNef+HAUT*Collier,.744f,Collier+.188f,.744f,15.f);
				B.Coul=C_BRONZE;
				B.Tronc(12,BaseNef+HAUT*(Collier+.055f),.76f,Collier+.112f,.76f,15.f);
				B.Coul=FColor(22,17,16);
			}
			// Neige soufflée sur les bases, éclats indépendants des tirages de la crypte.
			FRandomStream Poussiere(840+TraveeNef*3+RiveNef);
			const FVector SousPile=BaseNef+FVector(.4,-.61*RiveNef,0);
			B.Gravats(SousPile,.77f,5,.053f,.174f,Poussiere);
			B.Congere(SousPile,.57f+Brise(TraveeNef,RiveNef)*.42f,.26f,false);
			const FVector Accroche(AxeNef,4.36f*RiveNef,8.77f);
			const FVector ClefNef(AxeNef,0,12.05f);
			// Au droit de la dalle tombée, une sangle reporte la charge sur la travée voisine.
			if(TraveeNef==3 && RiveNef>0){
				const FVector Rupture=FMath::Lerp(Accroche,ClefNef,.29);
				const FVector Eclisse=FMath::Lerp(Accroche,ClefNef,.74);
				B.Poutre(Accroche,Rupture,.212f,.243f);
				B.Poutre(Eclisse,ClefNef,.19f,.232f);
				B.Poutre(Rupture,Rupture+FVector(.05,-.33,.51),.071f,.113f);
				B.Poutre(Eclisse,Eclisse+FVector(-.06,.28,-.51),.087f,.103f);
				B.Poutre(ClefNef,ClefNef+FVector(5.5,0,0),.205f,.238f);
				B.Coul=C_BRONZE;
				B.Poutre(Accroche,ClefNef+FVector(5.5,0,0),.084f,.084f);
				B.Poutre(Rupture,Rupture+FVector(.13,.12,-1.81),.045f,.045f);
				B.Coul=FColor(22,17,16);
			}else B.Poutre(Accroche,ClefNef,.176f,.219f);
			B.Poutre(Accroche,Accroche+FVector(0,-RiveNef*1.02f,0),.208f,.196f);
			B.Poutre(Accroche-HAUT*1.27f,Accroche+FVector(0,-RiveNef*.91f,0),.118f,.149f);
			// Les câbles cintrés retiennent les couronnes au-dessus du passage.
			auto CableNef=[&](float Tension)
			{
				return FMath::Lerp(Accroche,FVector(AxeNef,0,7.67f-ChuteChaine),Tension)
					-HAUT*(1.83f*Tension*(1.f-Tension));
			};
			for(int32 Maillon=0;Maillon<6;++Maillon)
				B.Poutre(CableNef(Maillon/6.f),CableNef((Maillon+1)/6.f),.06f,.06f);
			B.Coul=C_BRONZE;
			if(RiveNef>0) B.Poutre(ClefNef,CableNef(1.f),.082f,.082f);
			// Les six degrés suivants transforment les piles en orgues de
			// glace ou en cheminées noircies. L'axe de circulation reste libre.
			for(int32 RangNef=0;RangNef<6;++RangNef)
			{
				const float ProfilNef=Brise(TraveeNef+RangNef*.83f,RiveNef);
				const float VersantNef=RangNef%2==0 ? 1.f : -1.f;
				const float LargeNef=VersantNef*(.61f+.48f*(RangNef/2));
				const FVector FutNef=BaseNef+FVector(LargeNef,-RiveNef*.53f,-.09f);
				const float HauteurFut=2.3f+.76f*RangNef+1.81f*ProfilNef;
				B.Cur=8+RangNef;
				B.Coul=FColor(43,119,179);
				B.Tronc(6,FutNef,.42f,HauteurFut*.64f,.26f,23.f);
				B.Coul=FColor(143,219,255);
				B.Tronc(6,FutNef+HAUT*(HauteurFut*.64f+.09f),.26f,HauteurFut,.008f,23.f);
				B.Cur=14+RangNef;
				B.Coul=FColor(24,13,11);
				B.Tronc(8,FutNef,.375f,HauteurFut,.236f,22.5f);
				B.Coul=FColor(212,46,7);
				for(float BagueFut : {.22f,.85f,.95f})
				{
					const float HCollier=HauteurFut*BagueFut;
					B.Tronc(8,FutNef+HAUT*(HCollier+.09f),.396f-.12f*BagueFut,HCollier+.144f,.396f-.12f*BagueFut,22.5f);
				}
				B.Coul=FColor(236,81,10);
				B.Tronc(5,FutNef+HAUT*(HauteurFut+.09f),.186f,HauteurFut+.37f+.64f*ProfilNef,.005f,17.f);
			}
			// La tribune de la Dérive et le carillon des Forges laissent libre
			// la première travée pour que le regard porte vers la dalle soulevée.
			const auto Rive=[&](float Ecart,float H){return FVector(AxeNef,RiveNef*Ecart,H);};
			if(TraveeNef==1||TraveeNef==3||TraveeNef==5)
			{
				B.Cur=9; B.Coul=FColor(169,208,225);
				B.Poutre(Rive(4.79f,1.13f),Rive(3.16f,3.12f),.161f,.174f);
				B.Poutre(Rive(3.16f,3.12f),Rive(4.85f,3.12f),.148f,.147f);
				for(int32 Anche=0;Anche<5;++Anche)
				{
					B.Cur=Anche%2?10:9;
					const float Ecart=3.21f+.334f*Anche;
					const float FinAnche=3.99f+.57f*Anche+.17f*TraveeNef;
					B.Coul=FColor(69,154,193);
					B.Tronc(8,Rive(Ecart,3.12f),.097f,FinAnche,.141f,22.5f);
					B.Coul=FColor(208,243,241);
					B.Tronc(8,Rive(Ecart,FinAnche-.21f),.151f,FinAnche,.155f,22.5f);
					B.Cur=11;
					B.Tronc(6,Rive(Ecart,2.76f-.28f*Anche),.012f,3.1f,.136f,0.f);
				}
				// Une clochette emprisonnée dans la console marque le buffet intact.
				if(TraveeNef==1&&RiveNef==1)
				{
					B.Cur=11; B.Coul=C_BRONZE;
					B.Poutre(Rive(3.21f,3.12f),Rive(3.21f,2.53f),.081f,.091f);
					B.Tronc(12,Rive(3.21f,1.77f),.425f,2.04f,.255f,15.f,false);
					B.Tronc(12,Rive(3.21f,2.04f),.255f,2.61f,.158f,15.f);
					B.Coul=FColor(201,239,252);
					B.Tronc(12,Rive(3.21f,1.75f),.431f,1.89f,.36f,15.f,false);
					B.Tronc(6,Rive(3.21f,1.38f),.014f,2.04f,.127f,0.f);
				}
				B.Cur=12; B.Coul=FColor(175,227,248);
				for(int32 Sens:{-1,1})
				{
					auto ArcBuffet=[&](float U){
						return Rive(3.76f,3.12f+2.67f*(2.f*U-U*U))+FVector(Sens*5.5f*U,0,0);
					};
					if((TraveeNef==1&&Sens<0)||(TraveeNef==5&&Sens>0))continue;
					for(int32 N=0;N<8;++N)B.Poutre(ArcBuffet(N/8.f),ArcBuffet((N+1)/8.f),.131f,.143f);
				}
			}
			if(TraveeNef==2||TraveeNef==4)
			{
				const float H=(TraveeNef==2?.0f:.69f)+(RiveNef>0?.29f:0.f);
				B.Cur=15; B.Coul=FColor(68,33,19);
				B.Poutre(Rive(4.84f,5.4f+H),Rive(2.45f,5.4f+H),.236f,.247f);
				B.Poutre(Rive(4.71f,3.26f+H),Rive(2.87f,5.4f+H),.177f,.193f);
				B.Coul=C_BRONZE;
				B.Poutre(Rive(2.63f,5.51f+H),Rive(2.63f,4.79f+H),.148f,.154f);
				B.Tronc(8,Rive(2.63f,4.72f+H),.312f,4.99f+H,.172f,0.f);
				B.Cur=16; B.Coul=FColor(99,47,24);
				const float Levre=3.31f+H;
				B.Tronc(12,Rive(2.63f,Levre),.69f,Levre+.34f,.432f,15.f,false);
				B.Tronc(12,Rive(2.63f,Levre+.34f),.432f,4.89f+H,.284f,15.f);
				B.Coul=FColor(38,21,18);
				B.Tronc(8,Rive(2.63f,Levre-.29f),.128f,Levre+.37f,.08f,0.f);
				B.Cur=17; B.Coul=FColor(255,96,17);
				for(float Filet:{.02f,.49f,.94f}){
					const float R=Filet<.1f?.697f:Filet<.6f?.447f:.386f;
					B.Tronc(12,Rive(2.63f,Levre+Filet),R,Levre+Filet+.115f,R-.025f,15.f,false);
				}
				B.Cur=18; B.Coul=FColor(186,65,12);
				B.Tronc(8,Rive(2.63f,Levre-.44f),.126f,Levre-.26f,.209f,0.f);
				B.Poutre(Rive(2.63f,5.43f+H),Rive(4.36f,8.77f),.114f,.119f);
			}
			// Glace : des cierges suspendus entre les stalactites bleues.
			for(int32 DentGlace=0;DentGlace<9;++DentGlace)
			{
				const float GivreNef=Brise(DentGlace+.26f*TraveeNef,RiveNef*3.f);
				const bool SurSangle=TraveeNef==3 && RiveNef>0 && DentGlace>=3 && DentGlace<=6;
				const FVector DepartGlace=FMath::Lerp(Accroche,SurSangle?ClefNef+FVector(5.5,0,0):ClefNef,DentGlace/9.f);
				B.Cur=DentGlace%3==0 ? 4 : 8+(DentGlace-1)*2/3;
				B.Coul=FColor(80,153,209);
				B.Tronc(5,DepartGlace-HAUT*(.7f+3.1f*GivreNef),.006f,DepartGlace.Z,.121f+.24f*GivreNef,18.f);
			}
			// Feu : bannières des fondeurs brûlées et éventrées.
			for(int32 Lambeau=0;Lambeau<9;++Lambeau)
			{
				auto DrapNef=[&](int32 Ourlet,float BasDrap)
				{
					const float Effiloche=Brise(Ourlet,TraveeNef+RiveNef*2.31f);
					return FVector(AxeNef+(Ourlet-4.5f)*.244f,
						RiveNef*(3.89f-.22f*BasDrap+.17f*FMath::Sin(Ourlet*1.52f)),
						8.65f-BasDrap*(3.5f+Effiloche*2.8f));
				};
				B.Cur=6; B.Coul=Lambeau==0 || Lambeau==8 ? C_BRONZE : FColor(64,5,3);
				const FVector DrapA=DrapNef(Lambeau,0), DrapB=DrapNef(Lambeau+1,0);
				const FVector DrapC=DrapNef(Lambeau+1,1), DrapD=DrapNef(Lambeau,1);
				B.Quad(DrapA,DrapB,DrapC,DrapD); B.Quad(DrapD,DrapC,DrapB,DrapA);
			}
			B.Cur=6; B.Coul=FColor(22,11,9);
			B.Poutre(FVector(AxeNef-1.38f,3.89f*RiveNef,8.65f),FVector(AxeNef+1.38f,3.89f*RiveNef,8.65f),.14f,.14f);
			// La pierre fracturée perce l'ancien pavement, côté mur seulement.
			for(int32 EclatNef=0;EclatNef<5;++EclatNef)
			{
				const float DentRoche=Brise(TraveeNef*7.f+EclatNef,RiveNef);
				const FVector PiedNef(AxeNef+1.2f+EclatNef*.6f,RiveNef*(4.68f+.8f*DentRoche),-.16f);
				B.Cur=6; B.Coul=FColor(23,18,19);
				B.Tronc(5,PiedNef,.69f,PiedNef.Z+.65f+2.2f*DentRoche,.142f,DentRoche*60.f);
				B.Cur=7;
				B.Tronc(6,PiedNef+HAUT*.176f,.756f,PiedNef.Z+.26f,.68f,45.f);
			}
		}
		const FVector PivotNef(AxeNef,0,7.67f-ChuteChaine);
		for(int32 DentNef=0;DentNef<16;++DentNef)
		{
			auto AnneauNef=[&](int32 Num,float R)
			{
				const float Phase=PI*Num/8.f;
				return PivotNef+FVector(R*FMath::Cos(Phase),R*FMath::Sin(Phase),0);
			};
			B.Cur=3; B.Coul=C_BRONZE;
			const FVector DebutArc=AnneauNef(DentNef,1.3f),FinArc=AnneauNef(DentNef+1,1.3f);
			B.Coul=FColor(38,27,23);
			B.Poutre(DebutArc,FinArc,.135f,.161f);
			B.Coul=C_BRONZE;
			B.Poutre(DebutArc-HAUT*.075,FinArc-HAUT*.075,.151f,.038f);
			if(DentNef==2 || DentNef==10){
				B.Poutre(PivotNef+HAUT*1.16,DebutArc,.034f,.034f);
				B.Tronc(6,DebutArc-HAUT*.121,.089f,DebutArc.Z+.127f,.09f,0);
			}
			if(DentNef%4==0) B.Poutre(PivotNef,AnneauNef(DentNef,1.3f),.104f,.103f);
			// Deux lanternes par treuil, douze places pour le Chapitre.
			if(DentNef==4 || DentNef==12){
				const FVector SocleFeu=AnneauNef(DentNef,1.3f)+HAUT*.087;
				B.Coul=C_BRONZE;
				B.Tronc(6,SocleFeu,.217f,SocleFeu.Z+.096f,.162f,0);
				for(int32 TigeFeu=0;TigeFeu<3;++TigeFeu){
					const double AzFeu=TigeFeu*2.*PI/3.;
					const FVector Tige=SocleFeu+FVector(.165*FMath::Cos(AzFeu),.165*FMath::Sin(AzFeu),.053);
					B.Poutre(Tige,Tige+HAUT*.47,.024f,.023f);
				}
				B.Tronc(6,SocleFeu+HAUT*.49,.214f,SocleFeu.Z+.668f,.049f,0);
				B.Cur=2; B.Coul=FColor(175,88,23);
				B.Tronc(6,SocleFeu+HAUT*.091,.144f,SocleFeu.Z+.492f,.144f,0);
			}
			const FVector DentLustre=AnneauNef(DentNef,1.3f);
			B.Cur=5;
			if(DentNef!=4 && DentNef!=12) B.Tronc(5,DentLustre,.061f,DentLustre.Z+.38f,.029f,0);
			B.Cur=4; B.Coul=FColor(107,178,213);
			B.Tronc(5,DentLustre-HAUT*(.4f+1.42f*Brise(DentNef,TraveeNef)),.005f,DentLustre.Z,.155f,18.f);
		}
		// Au septième degré, les couronnes se referment autour de la
		// nef. Côté Feu, des chaînes retiennent les cuves secondaires.
		for(int32 FlancNef : {-1,1})
		{
			for(int32 DentVoute=0;DentVoute<12;++DentVoute)
			{
				auto NervureNef=[&](int32 NumeroNef)
				{
					const float TArc=NumeroNef/12.f;
					return FVector(AxeNef,FlancNef*3.45f*(1.f-TArc*TArc),2.29f+TArc*5.38f);
				};
				B.Cur=13; B.Coul=FColor(139,208,239);
				B.Poutre(NervureNef(DentVoute),NervureNef(DentVoute+1),.223f,.193f);
			}
			B.Cur=19; B.Coul=FColor(21,12,8);
			B.Poutre(PivotNef+FVector(0,FlancNef,0),FVector(AxeNef,FlancNef*3.47f,3.95f),.114f,.118f);
		}
		{
			B.Cur=TraveeNef%2==0 ? 6 : 19; B.Coul=FColor(11,8,7);
			B.Tronc(10,PivotNef-HAUT*1.48f,.74f,PivotNef.Z,1.2f,18.f);
			B.Cur=TraveeNef%2==0 ? 7 : 19; B.Coul=FColor(255,68,4);
			B.Tronc(10,PivotNef-HAUT*1.39f,.823f,PivotNef.Z-1.24f,.884f,18.f);
		}
	}
	B.Cur=0; B.Coul=FColor::White;
	// voute de la nef : il reste deux travees couvertes a l'ouest, des doubleaux rompus plus loin
	B.Cur = 0;
	for (int32 s = -1; s <= 1; s += 2) B.Poutre(FVector(-27.25f, s * 5.6f, 30.7f), FVector(-27.25f, 0, 42.2f), 11.5f, 0.5f);
	B.Poutre(FVector(-33.f, 0, 42.4f), FVector(-21.5f, 0, 42.4f), 0.4f, 0.8f);
	for (float x : { -32.5f, -27.5f, -22.f }) B.Arc(FVector(x, -4.6f, 24.f), FVector(x, 4.6f, 24.f), 7.f, 0.7f, 0.8f);
	B.Arc(FVector(-16.5f, 4.6f, 24.f), FVector(-16.5f, -4.6f, 24.f), 7.f, 0.7f, 0.8f, true);
	B.Arc(FVector(-11.f, -4.6f, 24.f), FVector(-11.f, 4.6f, 24.f), 7.f, 0.7f, 0.8f, true);
	for (float x : { 27.5f, 31.5f, 36.f }) B.Arc(FVector(x, -4.6f, 24.f), FVector(x, 4.6f, 24.f), 7.f, 0.7f, 0.8f);
	B.Poutre(FVector(33.f, 5.6f, 30.7f), FVector(33.f, 0, 42.2f), 9.f, 0.5f); B.Poutre(FVector(36.5f, -5.6f, 30.7f), FVector(36.5f, 0, 42.2f), 3.f, 0.5f);
	// pans de toit et de voute tombes dans la nef, gravats, congeres sous le ciel ouvert
	B.bCol = true; B.Poutre(FVector(-10.f, 3.4f, 0.25f), FVector(-6.f, 3.4f, 1.4f), 2.6f, 0.5f); B.bCol = false;
	B.Poutre(FVector(19.f, 4.f, 0.4f), FVector(22.f, -2.f, 0.9f), 0.5f, 0.6f);
	// Appuis brisés de la poutre. Le tirage local préserve les autres éboulis.
	{
		FRandomStream Chute(19422);
		for(int32 Bout:{0,1}){
			const FVector Pied=Bout?FVector(22,-2,0):FVector(19,4,0);
			B.Box(Pied+HAUT*(Bout?.32:.09),FVector(.42,.38,Bout?.34:.105),27.f);
			B.Gravats(Pied,.81f,9,.09f,.29f,Chute);
			B.Congere(Pied+FVector(-.5,-.21,0),.68f,.18f,false);
		}
	}
	B.Gravats(FVector(-12.f, 2.6f, 0.f), 2.2f, 22, 0.1f, 0.28f, Rs); B.Gravats(FVector(30.f, -3.f, 0.f), 3.f, 18, 0.1f, 0.28f, Rs);
	B.Gravats(FVector(-16.5f, -14.f, 0.f), 3.5f, 26, 0.08f, 0.26f, Rs); B.Gravats(FVector(-16.5f, -20.f, 0.f), 3.5f, 18, 0.08f, 0.26f, Rs); // la breche : gros blocs sur les cotes, passage libre au milieu
	for (int32 c = -1; c <= 1; c += 2) { B.Gravats(FVector(-16.5f + c * 4.6f, -14.5f, 0.f), 1.6f, 6, 0.6f, 1.3f, Rs); B.Gravats(FVector(-16.5f + c * 6.5f, -21.5f, 0.f), 1.2f, 5, 0.3f, 0.55f, Rs); }
	B.Gravats(FVector(-2.f, -12.f, 0.f), 3.f, 14, 0.3f, 1.f, Rs); B.Gravats(FVector(33.f, -12.f, 0.f), 3.f, 12, 0.3f, 0.9f, Rs);
	B.Congere(FVector(-16.5f, -16.f, 0.f), 4.2f, 0.3f, false); B.Congere(FVector(-27.f, -12.5f, 0.f), 2.5f, 0.6f); B.Congere(FVector(-3.f, -12.f, 0.f), 3.f, 0.7f);
	B.Congere(FVector(-6.f, 2.5f, 0.f), 3.2f, 0.45f); B.Congere(FVector(9.f, -6.f, 0.f), 3.5f, 0.5f); B.Congere(FVector(33.f, -11.f, 0.f), 2.4f, 0.5f);
	B.Congere(FVector(-40.f, 0.f, 0.f), 2.2f, 0.25f);

	// ======================= TRANSEPT (repere tourne d'un quart de tour) : bras nord couvert en partie, bras sud effondre sous la tour de croisee
	B.Tr = FTransform(FRotator(0, 90, 0), FVector(15, 0, 0));
	for (int32 a = -1; a <= 1; a += 2) // a = +1 : bras nord (Y monde > 0)
	{
		const bool bNord = a > 0; const float CH = bNord ? 0.18f : 0.7f, CB = bNord ? 0.06f : 0.4f;
		const float x0 = a > 0 ? 16.f : -30.4f, x1 = a > 0 ? 30.4f : -16.f;
		B.Cur = 0; B.bCol = true;
		for (int32 s = -1; s <= 1; s += 2)
		{
			for (float x : { 20.5f, 26.f }) B.Box(FVector(a * x, s * 5.f, 6.25f), FVector(0.9f, 0.9f, 6.25f));
			B.MurX(x0, x1, s * 5.f, 12.5f, 31.f, 0.8f, CH, 13.f + a + s); B.MurX(x0, x1, s * 9.4f, 0.f, 14.f, 1.2f, CB, 17.f + a + s);
		}
		// pignon : bas sur toute la largeur, haut au milieu (rompu au sud)
		B.Pave(a > 0 ? 30.4f : -31.6f, a > 0 ? 31.6f : -30.4f, -10.f, 10.f, 0.f, 14.f);
		B.bCol = false;
		const float hP = bNord ? 31.f : 21.f;
		B.Pave(a > 0 ? 30.4f : -31.6f, a > 0 ? 31.6f : -30.4f, -5.f, 5.f, 14.f, hP);
		for (int32 s = -1; s <= 1; s += 2)
		{
			const float e[] = { 16.f, 20.5f, 26.f, 30.4f };
			for (int32 i = 0; i < 3; i++) B.Arc(FVector(a * (a > 0 ? e[i] + 0.9f : e[i + 1] - 0.9f), s * 5.f, 9.5f), FVector(a * (a > 0 ? e[i + 1] - 0.9f : e[i] + 0.9f), s * 5.f, 9.5f), 3.f, 0.8f, 0.7f);
			for (int32 i = 0; i < 2; i++) { const float x = a * (21.f + i * 6.f); if (B.HautMin(x0, x1, x - 1.6f, x + 1.6f, 12.5f, 31.f, CH, 13.f + a + s) > 30.4f) B.Ogive(FVector(x, s * 5.42f, 20.5f), FVector(0, s, 0), 3.0f, 9.8f); }
		}
		const FVector n(a, 0, 0);
		B.Portail(FVector(a * 31.4f, 0, 0), n, 3.6f, 7.5f);
		if (bNord)
		{
			B.Ogive(FVector(a * 31.62f, 0, 14.5f), n, 6.6f, 15.f); B.Ogive(FVector(a * 30.38f, 0, 14.5f), -n, 6.6f, 15.f, 1, false);
			B.Gable(FVector(a * 31.3f, 0, 0), n, 5.2f, 31.f, 11.f, 0.35f);
			for (int32 c = -1; c <= 1; c += 2) B.Tourelle(FVector(a * 31.f, c * 5.6f, 0), 1.5f, 34.f, 9.f);
			for (int32 s = -1; s <= 1; s += 2) B.Poutre(FVector(a * 26.5f, s * 5.6f, 30.7f), FVector(a * 26.5f, 0, 42.2f), 9.f, 0.5f);
		}
		for (int32 c = -1; c <= 1; c += 2) B.Tourelle(FVector(a * 31.f, c * 10.3f, 0), 1.2f, 17.f, 6.f);
	}
	// la tour de croisee s'est effondree dans le bras sud : grand cone d'eboulis
	B.Cur = 0; B.bCol = true; B.Tronc(9, FVector(-23.f, 1.f, 0.f), 6.5f, 2.6f, 2.5f, 12.f); B.bCol = false;
	B.Gravats(FVector(-23.f, 1.f, 1.4f), 6.f, 70, 0.3f, 1.6f, Rs);
	B.Tr = FTransform::Identity;
	B.Congere(FVector(15.f, -20.f, 0.f), 3.f, 0.6f); B.Congere(FVector(10.f, 26.f, 0.f), 2.4f, 0.5f);

	// ======================= CHEVET : abside sur piles, deambulatoire a ciel ouvert, chapelles rayonnantes
	const FVector A0(38, 0, 0);
	{
		const float AngA[] = { -90.f, -54.f, -18.f, 18.f, 54.f, 90.f };
		auto PA = [&](float d, float r) { const float a = FMath::DegreesToRadians(d); return FVector(A0.X + r * FMath::Cos(a), A0.Y + r * FMath::Sin(a), 0); };
		B.Cur = 0;
		for (int32 i = 0; i < 6; i++) { B.bCol = true; B.Box(PA(AngA[i], 5.2f) + FVector(0, 0, 6.25f), FVector(0.8f, 0.8f, 6.25f), AngA[i]); B.bCol = false; }
		for (int32 i = 0; i < 5; i++)
		{
			const FVector P0 = PA(AngA[i], 5.2f), P1 = PA(AngA[i + 1], 5.2f), Dd = (P1 - P0).GetSafeNormal();
			B.Arc(P0 + Dd * 0.8f + FVector(0, 0, 9.5f), P1 - Dd * 0.8f + FVector(0, 0, 9.5f), 2.4f, 0.7f, 0.6f);
			B.MurSeg(FVector2D(P0), FVector2D(P1), 12.5f, 31.f, 0.8f, 0.35f, 21.f + i);
			const float am = (AngA[i] + AngA[i + 1]) * 0.5f; const FVector n(FMath::Cos(FMath::DegreesToRadians(am)), FMath::Sin(FMath::DegreesToRadians(am)), 0);
			if (Brise(21.f * 3.f + 0.95f, 21.f + i) < 0.55f) B.Ogive(A0 + n * 5.37f + FVector(0, 0, 20.5f), n, 2.3f, 9.8f);
		}
		// Rose du Chapitre. Douze verres sertis autour du carton intact.
		// Le cadre porte sur les deux piles et laisse libre le jour de la crypte.
		const FVector PivotRose=A0+HAUT*10.15;
		const FVector AxeRose(1,0,0);
		const FColor AvantRose=B.Coul;
		auto RayonRose=[&](double N,double R){
			const double Angle=N*PI/6.;
			return PivotRose+FVector(0,FMath::Sin(Angle)*R,FMath::Cos(Angle)*R);
		};
		B.Cur=3; B.bCol=false;
		for(int32 CoteRose:{-1,1}){
			const FVector Console=PivotRose+FVector(0,CoteRose*5.2,0);
			B.Cur=0;
			B.Box(Console-HAUT*.28,FVector(1.05,1.13,.32));
			B.Box(Console-HAUT*.74,FVector(.96,1.02,.15));
			B.Poutre(Console-HAUT*3.65,RayonRose(CoteRose*4.25,3.85),.48f,.56f);
			B.Poutre(Console,RayonRose(CoteRose*3.,3.85),.72f,.72f);
			B.Cur=3; B.Coul=C_BRONZE;
			B.Poutre(Console-HAUT*3.21,RayonRose(CoteRose*4.25,3.65),.143f,.14f);
			B.Poutre(Console-HAUT*.39,RayonRose(CoteRose*3.18,3.78),.15f,.18f);
			B.Poutre(Console-HAUT*2.85,RayonRose(CoteRose*4.,3.85),.26f,.25f);
			B.Poutre(Console+HAUT*2.19,RayonRose(CoteRose*2.,3.85),.21f,.21f);
		}
		for(int32 Verre=0;Verre<12;++Verre){
			B.Coul=FColor(44,28,23);
			for(int32 Pas=0;Pas<4;++Pas){
				const double Debut=Verre+Pas*.25;
				B.Poutre(RayonRose(Debut,3.85),RayonRose(Debut+.25,3.85),.31f,.21f);
				B.Poutre(RayonRose(Debut,.94),RayonRose(Debut+.25,.94),.22f,.13f);
			}
			const FVector Interieur=RayonRose(Verre,.94),Exterieur=RayonRose(Verre,3.85);
			const FVector CoeurVerre=RayonRose(Verre,2.46);
			for(int32 Sens:{-1,1}){
				const FVector Aile=RayonRose(Verre+Sens*.48,2.53);
				B.Coul=C_BRONZE;
				B.Poutre(Interieur,Aile,.118f,.105f);
				B.Poutre(Aile,Exterieur,.118f,.105f);
				B.Coul=Verre%3==0?FColor(181,76,16):FColor(13,55,129);
				B.Tri(Interieur,Aile,CoeurVerre); B.Tri(Interieur,CoeurVerre,Aile);
				B.Coul=Verre%3==0?FColor(233,148,43):FColor(15,123,155);
				B.Tri(Exterieur,Aile,CoeurVerre); B.Tri(Exterieur,CoeurVerre,Aile);
			}
			B.Cur=2;
			B.Poutre(RayonRose(Verre,2.23),RayonRose(Verre,2.72),.135f,.135f);
			B.Cur=3;
		}
		B.Coul=C_BRONZE;
		B.BoxV(PivotRose,AxeRose*.17,FVector(0,.66,.66),FVector(0,-.66,.66));
		B.Coul=FColor(235,170,51);
		B.BoxV(PivotRose,AxeRose*.193,FVector(0,.48,.48),FVector(0,-.48,.48));
		B.Coul=AvantRose; B.Cur=0;
		// mur exterieur du deambulatoire (demi-polygone a 14 cotes), raccorde aux bas-cotes
		TArray<FVector2D> Pd; Pd.Add(FVector2D(38.f, -15.4f));
		for (int32 k = -3; k <= 3; k++) Pd.Add(FVector2D(PA(k * 360.f / 14.f, 15.6f)));
		Pd.Add(FVector2D(38.f, 15.4f));
		B.bCol = true; for (int32 i = 0; i + 1 < Pd.Num(); i++) B.MurSeg(Pd[i], Pd[i + 1], 0.f, 14.f, 1.2f, 0.32f, 31.f + i); B.bCol = false;
		// chapelles rayonnantes, pleines, posees contre le mur ; arcs-boutants en eventail (deux sont tombes)
		for (int32 k = -3; k <= 3; k++)
		{
			const float a = FMath::DegreesToRadians(k * 30.f); const FVector n(FMath::Cos(a), FMath::Sin(a), 0);
			B.Cur = 0; B.bCol = true; B.Tronc(6, A0 + n * 20.4f, 4.2f, 12, 4.2f, k * 30.f); B.bCol = false;
			if (k != 1) B.Tronc(6, A0 + n * 20.4f + FVector(0, 0, 12), 4.4f, 17.5f, 0, k * 30.f);
			B.Ogive(A0 + n * 24.6f + FVector(0, 0, 2.5f), n, 2.2f, 7.5f);
			if (k < 3) { const float b = FMath::DegreesToRadians(k * 30.f + 15.f); B.Travee(A0, FVector(FMath::Cos(b), FMath::Sin(b), 0), (k == -2 || k == 1) ? 1 : 0); }
		}
		// un pan de la voute du deambulatoire tient encore au nord
		B.Poutre(FVector(41.f, 9.f, 14.2f), FVector(46.f, 12.f, 14.2f), 4.f, 0.5f);
		B.Gravats(FVector(46.f, -8.f, 0.f), 3.5f, 16, 0.25f, 0.9f, Rs); B.Congere(FVector(47.f, -7.f, 0.f), 2.5f, 0.5f);
	}

	// ======================= CRYPTES
	// premier niveau : escalier effondre depuis la croisee (vers l'est), salle voutee sous le choeur, piles, tombeaux, niches
	B.Cur = 0; B.bCol = true;
	for (int32 i = 0; i < 24; i++) { const float zt = -0.25f * (i + 1), xa = 25.f + i * (10.f / 24.f); B.Pave(xa, xa + 10.f / 24.f, -2.f, 2.f, -6.6f, zt); }
	B.Pave(25.f, 33.f, 2.f, 2.6f, -6.6f, -0.6f); B.Pave(25.f, 33.f, -2.6f, -2.f, -6.6f, -0.6f);
	B.Pave(33.f, 53.6f, -9.6f, 9.6f, -6.6f, -6.f);                                  // sol de la salle
	B.Pave(32.4f, 33.f, -9.6f, -2.f, -6.f, -0.6f); B.Pave(32.4f, 33.f, 2.f, 9.6f, -6.f, -0.6f); // mur ouest perce par l'escalier
	B.Pave(53.f, 53.6f, -9.6f, 9.6f, -6.f, -0.6f); B.Pave(33.f, 53.6f, -9.6f, -9.f, -6.f, -0.6f);
	B.Pave(33.f, 34.f, 9.f, 9.6f, -6.f, -0.6f); B.Pave(37.f, 53.6f, 9.f, 9.6f, -6.f, -0.6f); // mur nord, ouvert vers le palier
	for (float x : { 37.f, 41.f, 45.f, 49.f }) for (int32 s = -1; s <= 1; s += 2) B.Box(FVector(x, s * 4.5f, -3.3f), FVector(0.6f, 0.6f, 2.7f));
	// tombeaux le long des murs : cuve, couvercle (deux ont glisse)
	for (int32 t = 0; t < 8; t++)
	{
		const float x = 39.f + (t / 2) * 4.f; const int32 s = (t % 2) ? 1 : -1;
		B.bCol = true; B.Box(FVector(x, s * 7.3f, -5.55f), FVector(1.15f, 0.65f, 0.45f)); B.bCol = false;
		if (t == 3 || t == 6) B.Box(FVector(x + 0.6f, s * 6.1f, -5.75f), FVector(1.25f, 0.75f, 0.1f), 24.f * s);
		else { B.Box(FVector(x, s * 7.3f, -5.02f), FVector(1.25f, 0.75f, 0.09f)); B.Box(FVector(x, s * 7.3f, -4.82f), FVector(0.85f, 0.3f, 0.12f)); } // gisant
	}
	B.bCol = false;
	// nervures des voutes d'aretes entre les piles, niches en ogive dans les murs
	for (float x : { 37.f, 41.f, 45.f, 49.f })
	{
		B.Arc(FVector(x, -4.5f, -2.7f), FVector(x, 4.5f, -2.7f), 1.9f, 0.4f, 0.4f);
		B.Arc(FVector(x, -9.f, -3.f), FVector(x, -4.5f, -3.f), 2.1f, 0.35f, 0.35f); B.Arc(FVector(x, 4.5f, -3.f), FVector(x, 9.f, -3.f), 2.1f, 0.35f, 0.35f);
	}
	for (int32 s = -1; s <= 1; s += 2) for (int32 i = 0; i < 4; i++) B.Arc(FVector(37.f + i * 4.f, s * 4.5f, -2.7f), FVector(41.f + i * 4.f, s * 4.5f, -2.7f), 1.9f, 0.4f, 0.4f);
	for (int32 s = -1; s <= 1; s += 2) for (float x : { 35.f, 43.f, 51.f })
	{
		TArray<FVector> Ct; float zn = 0; B.Contour(FVector(x, s * 8.98f, -6.f), FVector(0, -s, 0), 1.6f, 3.2f, 0.05f, Ct, zn);
		for (int32 i = 1; i + 1 < Ct.Num(); i++) B.Poutre(Ct[i], Ct[i + 1], 0.3f, 0.25f);
		B.Pave(x - 0.7f, x + 0.7f, s > 0 ? 8.7f : -9.f, s > 0 ? 9.f : -8.7f, -5.f, -4.9f); // tablette
		B.Cur = 3; B.Coul = C_OS; for (int32 k = -1; k <= 1; k++) B.Tronc(6, FVector(x + k * 0.42f, s * 8.82f, -4.9f), 0.15f, -4.66f, 0.1f, 15.f * k); B.Cur = 0; B.Coul = FColor::White;
	}
	// le jour tombe par la trappe effondree et par le trou du choeur : gravats et neige dessous
	B.Gravats(FVector(46.5f, 0.f, -6.f), 2.4f, 16, 0.2f, 0.7f, Rs); B.Congere(FVector(46.5f, 0.f, -6.f), 1.8f, 0.5f);
	B.Gravats(FVector(28.f, 2.9f, 0.f), 0.8f, 5, 0.25f, 0.5f, Rs); B.Gravats(FVector(30.f, -2.9f, 0.f), 0.8f, 5, 0.25f, 0.5f, Rs);
	B.Brasero(FVector(35.6f, 6.6f, -6.f), true, &Info.Braseros); B.Brasero(FVector(51.f, -6.6f, -6.f), true, &Info.Braseros);
	B.Brasero(FVector(35.6f, -6.6f, -6.f), false, nullptr); B.Brasero(FVector(51.f, 6.6f, -6.f), false, nullptr);
	// palier et escalier etroit vers le second niveau (vers l'ouest, sous le bas-cote nord)
	B.Cur = 0; B.bCol = true;
	B.Pave(33.f, 37.6f, 9.6f, 13.5f, -6.6f, -6.f); B.Pave(37.f, 37.6f, 9.f, 13.5f, -6.f, -0.6f); B.Pave(33.f, 37.6f, 13.f, 13.5f, -6.f, -0.6f);
	B.Pave(32.4f, 33.f, 9.6f, 10.5f, -6.f, -0.6f);
	for (int32 i = 0; i < 24; i++)
	{
		const float zt = -6.f - 0.25f * (i + 1), x1 = 33.f - i * 0.4f;
		B.Pave(x1 - 0.4f, x1, 10.5f, 13.f, -12.6f, zt);
		B.bCol = false; B.Pave(x1 - 0.42f, x1, 10.5f, 13.f, zt + 3.4f, zt + 3.8f); B.bCol = true; // plafond en gradins
	}
	B.Pave(23.4f, 33.f, 10.f, 10.5f, -12.6f, -0.6f); B.Pave(23.4f, 33.f, 13.f, 13.5f, -12.6f, -0.6f);
	// second niveau : ossuaire, galerie etroite et basse, cranes et os ranges dans les niches
	B.Pave(-8.f, 23.4f, 10.f, 13.5f, -12.6f, -12.f);
	B.Pave(-8.f, 23.4f, 10.f, 10.5f, -12.f, -8.8f); B.Pave(-8.f, 23.4f, 13.f, 13.5f, -12.f, -8.8f);
	B.bCol = false; B.Pave(-8.f, 23.4f, 10.f, 13.5f, -8.8f, -8.4f); B.bCol = true;
	B.bCol = false;
	for (float x = -6.5f; x < 22.5f; x += 1.45f) for (int32 s = 0; s < 2; s++)
	{
		const float y = s ? 12.9f : 10.6f, dy = s ? -0.1f : 0.1f;
		B.Cur = 0; B.Pave(x - 0.62f, x + 0.62f, FMath::Min(y, y + dy * 3.f), FMath::Max(y, y + dy * 3.f), -11.0f, -10.92f);
		B.Pave(x - 0.62f, x + 0.62f, FMath::Min(y, y + dy * 3.f), FMath::Max(y, y + dy * 3.f), -10.05f, -9.97f);
		B.Cur = 3; B.Coul = C_OS;
		// tas d'os en vrac (longs os croises, epiphyses) et cranes poses de travers : plus de rangees de briques
		auto Os = [&](const FVector& C, float L, float Az, float Pente) { const FVector D = FRotator(Pente, Az, 0).RotateVector(FVector(L * 0.5f, 0, 0)); B.Poutre(C - D, C + D, 0.045f, 0.045f); B.Box(C - D, FVector(0.05f, 0.06f, 0.045f), Az + 30.f); B.Box(C + D, FVector(0.05f, 0.06f, 0.045f), Az - 20.f); };
		auto Crane = [&](const FVector& C, float Az, float Pench) { const FVector Av = FRotator(0, Az, 0).RotateVector(FVector(1, 0, 0)); B.Tronc(7, C, 0.1f, C.Z + 0.1f, 0.115f, Az); B.Tronc(7, C + FVector(0, 0, 0.1f), 0.115f, C.Z + 0.17f + Pench, 0.04f, Az); B.Box(C + Av * 0.07f - FVector(0, 0, 0.02f), FVector(0.05f, 0.07f, 0.03f), Az);
			const int32 Cc = B.Cur; const FColor Co = B.Coul; B.Cur = 3; B.Coul = FColor(5, 5, 6); for (int32 e = -1; e <= 1; e += 2) B.Box(C + Av * 0.095f + FRotator(0, Az, 0).RotateVector(FVector(0, e * 0.045f, 0.07f)), FVector(0.02f, 0.028f, 0.025f), Az); B.Cur = Cc; B.Coul = Co; };
		for (int32 r = 0; r < 3; r++)
		{
			const float z = -11.75f + r * 0.95f + (r < 2 ? 0.f : 0.f);
			const int32 nOs = r < 2 ? Rs.RandRange(4, 9) : Rs.RandRange(0, 3);
			for (int32 o = 0; o < nOs; o++) Os(FVector(x + Rs.FRandRange(-0.45f, 0.45f), y + dy * Rs.FRandRange(0.8f, 2.2f), z + 0.06f + Rs.FRandRange(0.f, 0.28f)), Rs.FRandRange(0.32f, 0.55f), Rs.FRandRange(-35.f, 35.f) + (Rs.FRand() < 0.3f ? 90.f : 0.f), Rs.FRandRange(-12.f, 12.f));
			const int32 nCr = Rs.RandRange(0, 3);
			for (int32 c = 0; c < nCr; c++) Crane(FVector(x + Rs.FRandRange(-0.45f, 0.45f), y + dy * Rs.FRandRange(1.f, 1.9f), z + (r < 2 ? Rs.FRandRange(0.15f, 0.35f) : 0.f)), (s ? -90.f : 90.f) + Rs.FRandRange(-50.f, 50.f), Rs.FRandRange(-0.03f, 0.03f));
		}
		if (Rs.FRand() < 0.3f) { const float yy = s ? 12.3f : 11.2f; Crane(FVector(x + Rs.FRandRange(-0.5f, 0.5f), yy, -12.f), Rs.FRandRange(0.f, 360.f), 0.f); Os(FVector(x + Rs.FRandRange(-0.5f, 0.5f), yy, -11.96f), 0.45f, Rs.FRandRange(0.f, 180.f), 0.f); } // tombes au sol
		B.Cur = 0; B.Coul = FColor::White;
		if (Rs.FRand() < 0.12f) { B.Cur = 2; B.Box(FVector(x, y + dy * 2.f, -9.88f), FVector(0.04f, 0.04f, 0.09f)); B.Cur = 0; } // chandelle
	}
	Info.Lueurs.Add(FVector(8.f, 11.75f, -9.6f));
	// salle du fond, sous la nef : piles, sarcophage, brasero, puits de jour qui remonte jusqu'au dallage
	B.Cur = 0; B.bCol = true;
	B.Pave(-20.6f, -7.4f, -2.6f, 15.6f, -12.6f, -12.f);
	B.Pave(-20.6f, -20.f, -2.6f, 15.6f, -12.f, -4.6f); B.Pave(-8.f, -7.4f, -2.6f, 10.5f, -12.f, -4.6f); B.Pave(-8.f, -7.4f, 13.f, 15.6f, -12.f, -4.6f);
	B.Pave(-8.f, -7.4f, 10.5f, 13.f, -8.8f, -4.6f);
	B.Pave(-20.6f, -7.4f, -2.6f, -2.f, -12.f, -4.6f); B.Pave(-20.6f, -7.4f, 15.f, 15.6f, -12.f, -4.6f);
	for (float x : { -17.f, -11.f }) for (float y : { 2.f, 10.f }) B.Box(FVector(x, y, -8.5f), FVector(0.7f, 0.7f, 3.5f));
	B.Box(FVector(-14.f, 7.f, -11.4f), FVector(1.25f, 2.4f, 0.6f));
	B.bCol = false;
	B.Pave(-20.6f, -15.f, -2.6f, 15.6f, -5.f, -4.6f); B.Pave(-13.f, -7.4f, -2.6f, 15.6f, -5.f, -4.6f); B.Pave(-15.f, -13.f, -2.6f, -1.f, -5.f, -4.6f); B.Pave(-15.f, -13.f, 1.f, 15.6f, -5.f, -4.6f);
	B.Pave(-15.4f, -15.f, -1.4f, 1.4f, -4.6f, -0.6f); B.Pave(-13.f, -12.6f, -1.4f, 1.4f, -4.6f, -0.6f); B.Pave(-15.f, -13.f, -1.4f, -1.f, -4.6f, -0.6f); B.Pave(-15.f, -13.f, 1.f, 1.4f, -4.6f, -0.6f);
	B.Box(FVector(-12.4f, 7.5f, -11.7f), FVector(1.35f, 2.5f, 0.12f), 28.f); // couvercle du sarcophage, tombe a cote
	for (float x : { -17.f, -11.f }) B.Arc(FVector(x, 2.7f, -5.5f), FVector(x, 9.3f, -5.5f), 0.4f, 0.4f, 0.4f);
	B.Gravats(FVector(-14.f, 0.f, -12.f), 1.8f, 12, 0.2f, 0.6f, Rs); B.Congere(FVector(-14.f, 0.f, -12.f), 1.6f, 0.6f);
	B.Brasero(FVector(-18.4f, 13.4f, -12.f), true, &Info.Braseros); B.Brasero(FVector(-18.4f, 0.f, -12.f), false, nullptr);

	// ======================= AJOUTS DU LIVRE : pilier de la gargouille, dalle marquee de la nef, pierre blanche du parvis,
	// gardien d'os et coffret au sceau imperial dans la crypte
	{
		B.Tr = FTransform::Identity;
		// la gargouille descend le long d'une pile nord de la nef, tete en bas, ailes repliees, griffes dans la pierre
		B.Cur = 0; B.Coul = FColor::White; B.bCol = false;
		const float gx = -11.f, gy = 4.35f;
		B.Poutre(FVector(gx, gy - 0.35f, 8.6f), FVector(gx, gy - 0.45f, 5.9f), 0.9f, 0.75f);                 // corps
		B.Poutre(FVector(gx, gy - 0.5f, 6.f), FVector(gx, gy - 0.95f, 5.1f), 0.55f, 0.6f);                    // cou tendu vers la nef
		B.Box(FVector(gx, gy - 1.05f, 4.9f), FVector(0.38f, 0.32f, 0.3f), 0.f);                               // tete
		B.Poutre(FVector(gx, gy - 1.3f, 4.85f), FVector(gx, gy - 1.55f, 4.55f), 0.3f, 0.25f);                 // gueule
		for (int32 c = -1; c <= 1; c += 2)
		{
			B.Poutre(FVector(gx + c * 0.1f, gy - 1.f, 5.15f), FVector(gx + c * 0.35f, gy - 0.85f, 5.55f), 0.1f, 0.12f); // cornes
			B.Poutre(FVector(gx + c * 0.4f, gy - 0.4f, 6.4f), FVector(gx + c * 0.95f, gy + 0.05f, 5.6f), 0.22f, 0.22f); // pattes avant agrippees
			B.Poutre(FVector(gx + c * 0.4f, gy - 0.3f, 8.1f), FVector(gx + c * 0.95f, gy + 0.05f, 8.8f), 0.25f, 0.25f); // pattes arriere
			B.Poutre(FVector(gx + c * 0.35f, gy - 0.65f, 8.3f), FVector(gx + c * 0.75f, gy - 0.6f, 6.4f), 0.1f, 1.f);   // ailes repliees
		}
		for (int32 k = 0; k < 5; k++) B.Poutre(FVector(gx + 0.25f * FMath::Sin(k * 1.3f), gy - 0.3f, 8.6f + k * 0.5f), FVector(gx + 0.25f * FMath::Sin((k + 1) * 1.3f), gy - 0.2f, 9.1f + k * 0.5f), 0.22f - k * 0.03f, 0.22f - k * 0.03f); // queue enroulee
		// la dalle centrale marquee : un anneau et une croix incrustes ; un bord souleve laisse voir le noir de la crypte
		const FVector Dc(-2.f, 1.5f, 0.f);
		B.Cur = 3; B.Coul = FColor(6, 6, 7); B.Box(Dc + FVector(0, 0, 0.02f), FVector(1.35f, 0.95f, 0.02f));    // le vide sous la dalle
		B.Cur = 0; B.Coul = FColor::White;
		B.BoxV(Dc + FVector(0.05f, 0, 0.12f), FVector(1.25f, 0, 0.11f), FVector(0, 0.85f, 0), FVector(-0.1f, 0, 0.995f) * 0.08f); // dalle basculee (bord est souleve)
		B.Cur = 3; B.Coul = FColor(40, 34, 30);
		for (int32 k = 0; k < 16; k++) { const float a0 = 2 * PI * k / 16, a1 = 2 * PI * (k + 1) / 16; B.Poutre(Dc + FVector(0.6f * FMath::Cos(a0), 0.6f * FMath::Sin(a0), 0.2f + 0.08f * FMath::Cos(a0)), Dc + FVector(0.6f * FMath::Cos(a1), 0.6f * FMath::Sin(a1), 0.2f + 0.08f * FMath::Cos(a1)), 0.07f, 0.03f); }
		B.Poutre(Dc + FVector(-0.9f, 0, 0.16f), Dc + FVector(0.9f, 0, 0.28f), 0.08f, 0.03f); B.Poutre(Dc + FVector(0, -0.6f, 0.22f), Dc + FVector(0, 0.6f, 0.22f), 0.08f, 0.03f);
		B.Cur = 0; B.Coul = FColor::White; B.bCol = true; B.Box(Dc + FVector(0, 0, 0.08f), FVector(1.25f, 0.85f, 0.08f)); B.bCol = false;
		// dehors, sur le parvis : la pierre blanche, penchee, qui montre la dalle
		B.Cur = 3; B.Coul = FColor(225, 224, 216); B.bCol = true;
		const FVector Pb(-60.f, 5.f, -0.3f); const FVector Vd = (Dc - Pb).GetSafeNormal2D();
		B.BoxV(Pb + FVector(0, 0, 1.f) + Vd * 0.35f, Vd * 0.35f + FVector(0, 0, 0.1f), FVector(-Vd.Y, Vd.X, 0) * 0.3f, (FVector(0, 0, 1.f) + Vd * 0.35f).GetSafeNormal() * 1.1f);
		B.bCol = false; B.Cur = 0; B.Coul = FColor::White;
		// crypte : le gardien d'os, squelette geant assis contre le mur est, et a ses pieds le coffret de fer au sceau imperial
		B.bCol = true; B.Box(FVector(52.2f, 0.f, -5.4f), FVector(0.75f, 1.6f, 0.6f)); B.Box(FVector(52.8f, 0.f, -3.9f), FVector(0.2f, 1.5f, 1.5f)); B.bCol = false; // trone de pierre
		B.Cur = 3; B.Coul = C_OS;
		const float zb = -4.75f;
		B.Tronc(8, FVector(52.1f, 0.f, zb), 0.55f, zb + 0.45f, 0.45f, 0.f);                                   // bassin
		for (int32 v = 0; v < 7; v++) B.Box(FVector(52.25f + v * 0.02f, 0.f, zb + 0.55f + v * 0.27f), FVector(0.14f, 0.16f, 0.1f), 0.f); // colonne
		for (int32 c = 0; c < 6; c++) { const float z = zb + 1.05f + c * 0.24f, rr = 0.55f - 0.04f * FMath::Abs(c - 2.5f); for (int32 sd = -1; sd <= 1; sd += 2) { B.Poutre(FVector(52.3f, sd * 0.12f, z), FVector(51.95f, sd * rr, z - 0.08f), 0.06f, 0.06f); B.Poutre(FVector(51.95f, sd * rr, z - 0.08f), FVector(51.6f, sd * 0.15f, z - 0.12f), 0.06f, 0.06f); } } // cotes
		B.Tronc(8, FVector(52.05f, 0.f, zb + 2.6f), 0.36f, zb + 3.05f, 0.33f, 0.f); B.Box(FVector(51.8f, 0.f, zb + 2.55f), FVector(0.2f, 0.24f, 0.1f), 0.f); // crane, machoire
		B.Cur = 3; B.Coul = FColor(4, 4, 5); for (int32 sd = -1; sd <= 1; sd += 2) B.Box(FVector(51.72f, sd * 0.13f, zb + 2.82f), FVector(0.04f, 0.08f, 0.07f), 0.f); B.Coul = C_OS; // orbites
		for (int32 sd = -1; sd <= 1; sd += 2)
		{
			B.Poutre(FVector(52.1f, sd * 0.3f, zb + 0.2f), FVector(50.9f, sd * 0.45f, zb + 0.3f), 0.16f, 0.16f);     // femurs
			B.Poutre(FVector(50.9f, sd * 0.45f, zb + 0.3f), FVector(50.75f, sd * 0.5f, -6.f), 0.13f, 0.13f);         // tibias
			B.Box(FVector(50.55f, sd * 0.5f, -5.95f), FVector(0.28f, 0.12f, 0.05f), 0.f);                           // pieds
			B.Poutre(FVector(52.2f, sd * 0.6f, zb + 2.25f), FVector(51.6f, sd * 0.62f, zb + 1.05f), 0.11f, 0.11f);  // bras
			B.Poutre(FVector(51.6f, sd * 0.62f, zb + 1.05f), FVector(50.95f, sd * 0.5f, zb + 0.45f), 0.1f, 0.1f);   // avant-bras, mains sur les genoux
		}
		B.Cur = 0; B.Coul = FColor::White;
		// coffret de fer, ferrures, sceau imperial dore sur le couvercle
		const FVector Cf(49.4f, 1.9f, -6.f);
		B.Cur = 3; B.Coul = FColor(14, 14, 16); B.bCol = true; B.Box(Cf + FVector(0, 0, 0.32f), FVector(0.6f, 0.38f, 0.32f), 12.f); B.bCol = false;
		B.Coul = FColor(30, 28, 26); for (float x : { -0.42f, 0.f, 0.42f }) B.Box(Cf + FRotator(0, 12.f, 0).RotateVector(FVector(x, 0, 0.33f)), FVector(0.05f, 0.4f, 0.34f), 12.f);
		B.Coul = FColor(150, 108, 30); B.Tronc(12, Cf + FVector(0, 0, 0.64f), 0.17f, -6.f + 0.68f, 0.17f, 0.f); B.Coul = FColor(90, 60, 15); B.Box(Cf + FVector(0, 0, 0.69f), FVector(0.1f, 0.02f, 0.012f), 12.f); B.Box(Cf + FVector(0, 0, 0.69f), FVector(0.02f, 0.1f, 0.012f), 12.f); // sceau a l'aigle stylise
		B.Cur = 0; B.Coul = FColor::White;
	}
	// ======================= eclats de vitrail tombes devant la facade et le long des bas-cotes ; lueur au pied des fleches
	{
		B.Tr = FTransform::Identity; B.Cur = 1; B.bCol = false; FRandomStream Rv(11);
		for (int32 e = 0; e < 140; e++)
		{
			const bool bFac = e < 60; const float t = Rv.FRandRange(0.25f, 0.9f), an = Rv.FRandRange(0.f, 6.28f);
			const FVector C = bFac ? FVector(Rv.FRandRange(-58.f, -51.f), Rv.FRandRange(-26.f, 26.f), 0.05f) : FVector(Rv.FRandRange(-30.f, 36.f), (e % 2 ? 1.f : -1.f) * Rv.FRandRange(17.f, 22.f), 0.05f);
			B.Tri(C + FVector(FMath::Cos(an), FMath::Sin(an), 0) * t, C + FVector(FMath::Cos(an + 2.3f), FMath::Sin(an + 2.3f), 0.25f) * t * 0.6f, C + FVector(FMath::Cos(an + 4.1f), FMath::Sin(an + 4.1f), 0) * t * 0.8f);
		}
	}
	B.Cur = 2; for (int32 c = -1; c <= 1; c += 2) B.Tronc(8, FVector(-41.5f, c * 13.5f, 70.f), 0.9f, 73.5f, 0.3f, 0.f);
	for (int32 s = 0; s < 20; s++) PM->CreateMeshSection(s, B.S[s].P, B.S[s].T, B.S[s].N, TArray<FVector2D>(), B.S[s].C, TArray<FProcMeshTangent>(), false);
	if (Col) { Col->CreateMeshSection(0, B.SC.P, B.SC.T, B.SC.N, TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), true); MzCollisionFraiche(Col); }
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : ruine de la cathedrale, %d triangles visibles, %d de collision"), (B.S[0].T.Num() + B.S[1].T.Num() + B.S[2].T.Num() + B.S[3].T.Num()) / 3, B.SC.T.Num() / 3);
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

void MzConstruireCloche(UProceduralMeshComponent* PM, float Hauteur, TFunctionRef<float(const FVector&)> Assise)
{
	FBat B; const float E = Hauteur; const int32 NS = 128; const float Sol = 27.f; // hauteur du fond de la brèche dans le repère du bronze
	// de guingois : inclinee, la levre enfouie d'un cote
	B.Tr = FTransform(FRotator(58, 24, 8), FVector(0, 0, 0));
	// profil exterieur (rayon, hauteur) : pince, robe evasee, epaule, cerveau ; puis profil interieur (epaisseur du bronze)
	const FVector2D Ext[] = { {0.50f, 0.0f}, {0.56f, 0.012f}, {0.565f, 0.04f}, {0.52f, 0.09f}, {0.45f, 0.17f}, {0.395f, 0.28f}, {0.35f, 0.42f}, {0.32f, 0.58f}, {0.305f, 0.72f}, {0.30f, 0.80f}, {0.28f, 0.86f}, {0.22f, 0.915f}, {0.12f, 0.955f}, {0.0f, 0.97f} };
	const FVector2D Int[] = { {0.50f, 0.0f}, {0.47f, 0.05f}, {0.41f, 0.15f}, {0.35f, 0.28f}, {0.31f, 0.42f}, {0.28f, 0.58f}, {0.265f, 0.72f}, {0.24f, 0.82f}, {0.14f, 0.89f}, {0.0f, 0.905f} };
	auto Pt = [&](const FVector2D& p, int32 k, float Bosse) { const float a = 2 * PI * k / NS; const float r = p.X * (1 + Bosse); return FVector(r * FMath::Cos(a), r * FMath::Sin(a), p.Y) * E; };
	// ebrechure : un grand eclat manque dans le bord, plus une fissure qui remonte
	auto Manque = [&](int32 k,float z) {
        const double A=360.*(k+.5)/NS;
        const double Faille=FMath::Abs(FMath::UnwindDegrees(A-17.-12.*FMath::Sin(17.*z)));
        return z>.84f || Faille<6.+22.*FMath::Square(1.-z) || (z>.56f&&A>300.-27.*z&&A<349.)
            || (z>.82f&&A>65.&&A<184.) || (z<.45f&&FMath::Abs(A-74.)<29.-52.*z);
    };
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
	// La patine reste fixée au bronze incliné, y compris sous la neige.
    FSec& Robe=B.S[0];
    for(int32 j=0;j<Robe.P.Num();++j){
        const FVector P=B.Tr.InverseTransformPosition(Robe.P[j]*.01);
        const double Angle=FMath::Atan2(P.Y,P.X);
        const double Usure=.5+.27*FMath::Sin(5.*Angle+.16*P.Z)+.15*FMath::Cos(17.*Angle-.24*P.Z)+.08*FMath::Sin(P.Y+.32*P.Z);
        const double Vert=FMath::SmoothStep(.38,.84,Usure);
        const double Depot=FMath::SmoothStep(.62,.94,Robe.N[j].Z)*FMath::SmoothStep(.5,.83,P.Z/E);
        Robe.C[j]=FColor(uint8(FMath::Lerp(66.-46.*Vert,165.,Depot)),uint8(FMath::Lerp(35.+18.*Vert,181.,Depot)),uint8(FMath::Lerp(22.+29.*Vert,196.,Depot)),255);
    }
    B.Coul=FColor(119,71,30);
    // filets en relief sur la robe et l'epaule
	for (float z : { 0.10f, 0.125f, 0.74f, 0.77f })
	{
		float r = 0.3f; for (int32 i = 0; i + 1 < UE_ARRAY_COUNT(Ext); i++) if (z >= Ext[i].Y && z <= Ext[i + 1].Y) r = FMath::Lerp(Ext[i].X, Ext[i + 1].X, (z - Ext[i].Y) / (Ext[i + 1].Y - Ext[i].Y));
		for (int32 k = 0; k < NS; k++) { if (Manque(k, z)) continue; B.Poutre(Pt(FVector2D(r + 0.006f, z), k, 0), Pt(FVector2D(r + 0.006f, z), k + 1, 0), 0.012f * E, 0.014f * E); }
	}
    // La couronne et les anses ont été arrachées.
    // Douze losanges forgés rappellent les marques du cadran. Aucun obstacle ajouté.
    B.Cur=3;
    for(int32 j=0;j<12;++j){
        if(Manque(2+11*j,.42f)||j==11||j==0||j==1)continue;
        const double Az=FMath::DegreesToRadians(7.+30.*j); // fissure à 22°, entre deux marques
        auto PointFrise=[&](double Delta,double Z){
            const double Rayon=Z<.42 ? .395-(Z-.28)*.045/.14 : .35-(Z-.42)*.03/.16;
            return FVector((Rayon+.005)*FMath::Cos(Az+Delta),(Rayon+.005)*FMath::Sin(Az+Delta),Z)*E;
        };
        const FVector Bas=PointFrise(0.,.29),Haut=PointFrise(0.,.57);
        for(double Sens:{-1.,1.}){
            const FVector Pointe=PointFrise(Sens*.176,.42);
            B.Coul=FColor(122,71,30);
            B.Poutre(Bas,Pointe,.011f*E,.015f*E);
            B.Coul=FColor(164,107,49);
            B.Poutre(Pointe,Haut,.012f*E,.016f*E);
        }
        B.Coul=FColor(187,129,58);
        B.Poutre(PointFrise(0.,.39),PointFrise(0.,.45),.023f*E,.025f*E);
    }
    // glacons : pendent a la verticale sous la partie relevee de la levre
	const FTransform Incl = B.Tr; B.Tr = FTransform::Identity; B.Cur = 1; B.Coul=FColor::White;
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
				B.Cur = 2; B.Coul=FColor(155,179,201,128); const float r = Rs.FRandRange(4.f, 9.f);
				const FVector BaseNeve=FVector(X.X,X.Y,Sol-6.f)+Rd*Rs.FRandRange(0.f,6.f);
                const float Decalage=Assise(BaseNeve);
                const float Toit=Sol+Rs.FRandRange(-.5f,3.f), Azimut=Rs.FRandRange(0.f,60.f);
                if(Decalage>-5.f) B.Tronc(6,BaseNeve+HAUT*Decalage,r,Toit+Decalage,r*.5f,Azimut); // bourrelet de neige tassee
				B.Cur = 2;
				for (int32 b = 0; b < 3; b++)
				{
					const float t = Rs.FRandRange(0.f, 1.f) < 0.2f ? Rs.FRandRange(4.f, 8.f) : Rs.FRandRange(0.8f, 3.5f);   // quelques gros blocs, beaucoup de petits
					FVector C = FVector(X.X, X.Y, Sol - 2.f - t * 0.35f) + Rd * Rs.FRandRange(1.f, 13.f) + FVector(Rs.FRandRange(-4.f, 4.f), Rs.FRandRange(-4.f, 4.f), 0); // a demi enfouis
					const FRotator Ro(Rs.FRandRange(0.f, 90.f), Rs.FRandRange(0.f, 360.f), Rs.FRandRange(0.f, 90.f));
					const float Ancrage=Assise(C);
                    if(Ancrage < -5.f) continue;
                    C.Z+=Ancrage;
                    // Schiste fracturé radialement par la chute, arêtes inégales et table enneigée.
                    FVector Bas[7], Haut[7];
                    const FVector Tangente(-Rd.Y,Rd.X,0.);
                    const FVector Pic=C+Rd*t*.21+FVector::UpVector*t*.92;
                    for(int32 j=0;j<7;++j){
                        const double Angle=j*(2.*PI/7.)+Ro.Yaw*.01745;
                        const FVector Bord=t*(Rd*FMath::Cos(Angle)+Tangente*.68*FMath::Sin(Angle));
                        Bas[j]=C+Bord-FVector::UpVector*t*.82;
                        Haut[j]=C+Bord*(.54+.22*FMath::Cos(Angle*3.))+FVector::UpVector*t*(.55+.25*FMath::Sin(Angle+FMath::DegreesToRadians(Ro.Roll)));
                    }
                    for(int32 j=0;j<7;++j){
                        const int32 Suiv=(j+1)%7;
                        B.Coul=FColor(25,30,39,128);
                        B.Quad(Bas[j],Bas[Suiv],Haut[Suiv],Haut[j]);
                        B.Tri(C-FVector::UpVector*t*.82,Bas[Suiv],Bas[j]);
                        B.Coul=FColor(142,162,186,128);
                        B.Tri(Haut[j],Haut[Suiv],Pic);
                    }
				}
			}
			Pr = Cu;
		}
	}
	// Pans de schiste soulevés du socle. Chaque dalle suit le plan de rupture,
    // les couches basses s'enfoncent dans le roc et seules les arêtes retiennent la neige.
    B.Cur=2;
    FRandomStream Cassure(3500);
    for(int32 J=0;J<58;++J){
        const double Signe=(J%2)?1.:-1.,Avance=Cassure.FRandRange(4.f,84.f);
        const double Ecart=(J<18?24.:38.)+Cassure.FRandRange(-7.f,7.f);
        const FVector Site(-Avance,Signe*Ecart-Avance*.12,0.);
        const double NiveauRoc=56.+Assise(Site);
        const double Taille=Cassure.FRandRange(4.f,12.f)*(J<18?.78:1.);
        const double HautRoc=Taille*Cassure.FRandRange(1.05f,2.4f);
        const FVector P(Site.X,Site.Y,NiveauRoc);
        const FVector Inclinaison(-.28*Signe,Signe*.56,0.);
        FVector PiedR[7],Rupture[7],Crete[7];
        for(int32 I=0;I<7;I++){
            const double T=I*(2.*PI/7.);
            const FVector Rayon=FVector(1.2*FMath::Cos(T),.79*FMath::Sin(T),0.)*Taille*Cassure.FRandRange(.82f,1.24f);
            PiedR[I]=P+Rayon-HAUT*(Taille*2.8);
            Rupture[I]=P+Rayon*.81+(HAUT+Inclinaison)*HautRoc*.36;
            Crete[I]=P+Rayon*.41+(HAUT+Inclinaison)*HautRoc+HAUT*(Rayon.X*.37+Rayon.Y*Signe*.38);
        }
        for(int32 I=0;I<7;++I){
            const int32 V=(I+1)%7;
            B.Coul=FColor(29,34,46,128);B.Quad(PiedR[I],PiedR[V],Rupture[V],Rupture[I]);
            B.Coul=FColor(53,63,78,128);B.Quad(Rupture[I],Rupture[V],Crete[V],Crete[I]);
            B.Coul=FColor(181,203,224,128);B.Tri(Crete[I],Crete[V],P+(HAUT+Inclinaison)*HautRoc+HAUT*Taille*.11);
        }
    }
    // Le reste de la robe a été broyé au-dessus de la voûte de la grotte.
    // Les éclats de la salle souterraine ont leur propre géométrie.
    for(int32 Index:{0,3}){
        FSec& Source=B.S[Index];
        FSec Restes;
        for(int32 I=0;I+2<Source.T.Num();I+=3){
            if(FMath::Min3(Source.P[Source.T[I]].Z,Source.P[Source.T[I+1]].Z,Source.P[Source.T[I+2]].Z)<2780.)continue;
            for(int32 Coin=0;Coin<3;++Coin){
                const int32 J=Source.T[I+Coin];
                Restes.T.Add(Restes.P.Num());
                Restes.P.Add(Source.P[J]);Restes.N.Add(Source.N[J]);Restes.C.Add(Source.C[J]);
            }
        }
        Source=MoveTemp(Restes);
    }
    MzLisser(B.S[0],.8f);
    for(int32 s=0;s<4;s++)PM->CreateMeshSection(s,B.S[s].P,B.S[s].T,B.S[s].N,TArray<FVector2D>(),B.S[s].C,TArray<FProcMeshTangent>(),s==0);
    MzCollisionFraiche(PM);
}
void MzConstruireGrotte(UProceduralMeshComponent* PM, UProceduralMeshComponent* Col, const TArray<FMzNoeudGrotte>& Nd, TArray<FVector>& Lumieres, TArray<FVector>& Chaudes)
{
	FBat B; FRandomStream Rs(77); const int32 NN = Nd.Num(); if (NN < 2) return;
	const int32 NA = 15; // points de voute (de la naissance droite a la naissance gauche), puis trois points de sol
	auto Cadre = [&](int32 i, FVector2D& T, FVector2D& Lat) { T = (Nd[FMath::Min(NN - 1, i + 1)].P - Nd[FMath::Max(0, i - 1)].P).GetSafeNormal(); Lat = FVector2D(-T.Y, T.X); };
	TArray<TArray<FVector>> An; TArray<FVector> Ce;
	for (int32 i = 0; i < NN; i++)
	{
		FVector2D T, L; Cadre(i, T, L); const FMzNoeudGrotte& n = Nd[i]; TArray<FVector> R;
		for (int32 a = 0; a < NA; a++)
		{
			const float t = PI * a / (NA - 1); const bool bBout = a == 0 || a == NA - 1;
			const float j = bBout ? 0.f : 0.12f * FMath::Sin(i * 1.7f + a * 2.3f) + 0.07f * FMath::Sin(i * 0.43f + a * 0.9f) + 0.05f * FMath::Sin(i * 3.1f + a * 4.7f);
			const float u = n.Demi * FMath::Cos(t) * (1 + j), z = n.Haut * FMath::Pow(FMath::Max(0.f, FMath::Sin(t)), 0.3f) * (1 + 0.3f * j); // profil plus droit : on tient debout jusqu'aux parois
			R.Add(FVector(n.P.X + L.X * u, n.P.Y + L.Y * u, n.Sol + z));
		}
		for (float f : { -0.5f, 0.f, 0.5f }) R.Add(FVector(n.P.X + L.X * n.Demi * f, n.P.Y + L.Y * n.Demi * f, n.Sol));
		An.Add(R); Ce.Add(FVector(n.P.X, n.P.Y, n.Sol + n.Haut * 0.45f));
	}
	const int32 NR = NA + 3;
	B.bCol = true;
	for (int32 i = 0; i + 1 < NN; i++)
	{
		const bool bGl = Nd[i].Glace && Nd[i + 1].Glace; const FVector C = (Ce[i] + Ce[i + 1]) * 0.5f;
		for (int32 k = 0; k < NR; k++)
		{
			const int32 k2 = (k + 1) % NR; const bool bSol = k >= NA - 1;
			B.Cur = (bGl && !bSol) ? 1 : 0; B.Coul = bSol ? (bGl ? C_NEVE : C_SOLROC) : C_ROCHE;
			B.TriVers(An[i][k], An[i][k2], An[i + 1][k2], C); B.TriVers(An[i][k], An[i + 1][k2], An[i + 1][k], C);
		}
	}
	// bouches : gros blocs de roche qui cadrent l'entree et cachent le raccord avec le versant
	for (int32 e = 0; e < 2; e++)
	{
		const int32 i = e == 0 ? 0 : NN - 1, j = e == 0 ? 1 : NN - 2; const FMzNoeudGrotte& n = Nd[i];
		const FVector2D O = (Nd[i].P - Nd[j].P).GetSafeNormal(), L(-O.Y, O.X);
		B.Cur = 0; B.Coul = C_ROCHE; B.bCol = false; // blocs autour des bouches : decor (la paroi de la galerie arrete deja le marcheur)
		for (int32 c = -1; c <= 1; c += 2) for (int32 k = 0; k < 4; k++)
		{
			const float t = Rs.FRandRange(1.3f, 2.4f); const FVector2D P = n.P + L * (c * (n.Demi + 0.9f + k * 0.35f + Rs.FRandRange(0.f, 0.8f))) + O * Rs.FRandRange(-3.f, 1.f);
			B.Bloc(FVector(P.X, P.Y, n.Sol - 0.4f + k * 1.5f + t * 0.4f), t, Rs);
		}
		B.bCol = false; // linteau de blocs au-dessus de la bouche : decor (il pendait sous le plafond de la galerie)
		for (int32 k = 0; k < 3; k++) { const float t = Rs.FRandRange(1.6f, 2.6f); const FVector2D P = n.P + L * ((k - 1) * n.Demi * 0.75f) + O * Rs.FRandRange(-2.5f, 0.3f); B.Bloc(FVector(P.X, P.Y, n.Sol + n.Haut + 0.4f + t * 0.3f), t, Rs); }
	}
	// decor des salles : stalactites et colonnes de glace, cristaux lumineux ; sous la cloche, eclats de bronze et eboulis
	int32 iGl = -1, iCl = -1;
	for (int32 i = 0; i < NN; i++) { if (Nd[i].Glace && (iGl < 0 || Nd[i].Demi > Nd[iGl].Demi)) iGl = i; if (!Nd[i].Glace && (iCl < 0 || Nd[i].Demi > Nd[iCl].Demi)) iCl = i; }
	for (int32 i = 1; i + 1 < NN; i++)
	{
		const FMzNoeudGrotte& n = Nd[i]; FVector2D T, L; Cadre(i, T, L);
		auto Plafond = [&](float u) { const float c = FMath::Clamp(u / n.Demi, -0.98f, 0.98f); return n.Sol + n.Haut * FMath::Pow(FMath::Sqrt(1 - c * c), 0.7f) * 0.9f; };
		if (n.Glace)
		{
			const int32 ns = n.Demi > 6.f ? 4 : 1;
			B.bCol = false; B.Cur = 1;
			for (int32 k = 0; k < ns; k++)
			{
				const float u = Rs.FRandRange(-0.75f, 0.75f) * n.Demi; const FVector2D P = n.P + L * u + T * Rs.FRandRange(-1.5f, 1.5f); const float zc = Plafond(u);
				B.Tronc(6, FVector(P.X, P.Y, zc + 0.3f), Rs.FRandRange(0.15f, 0.45f) * (n.Demi > 6.f ? 1.5f : 1.f), zc - Rs.FRandRange(0.8f, 2.f) * (n.Haut / 7.f), 0, Rs.FRandRange(0.f, 60.f));
			}
			if (n.Demi > 8.f && i % 3 == 0) { const float u = (Rs.FRand() < 0.5f ? -1.f : 1.f) * Rs.FRandRange(0.45f, 0.7f) * n.Demi; const FVector2D P = n.P + L * u; B.bCol = true; B.Tronc(7, FVector(P.X, P.Y, n.Sol - 0.2f), 0.9f, Plafond(u) + 0.3f, 0.6f, 0.f); B.bCol = false; } // colonne de glace
			// cristaux qui luisent, en touffes contre les parois
			B.Cur = 0; B.Coul = C_CRISTAL;
			const int32 nt = n.Demi > 6.f ? 2 : (i % 3 == 0 ? 1 : 0);
			for (int32 t = 0; t < nt; t++)
			{
				const float c = (t % 2) ? 1.f : -1.f; const FVector2D Bz = n.P + L * (c * (n.Demi - 1.2f)) + T * Rs.FRandRange(-1.5f, 1.5f);
				for (int32 p = 0; p < 5; p++)
				{
					const float Lg = Rs.FRandRange(0.7f, 2.4f); const FVector Dir = FVector(-L.X * c * Rs.FRandRange(0.2f, 0.6f) + Rs.FRandRange(-0.3f, 0.3f), -L.Y * c * Rs.FRandRange(0.2f, 0.6f) + Rs.FRandRange(-0.3f, 0.3f), 1.f).GetSafeNormal();
					FVector Ax = FVector::CrossProduct(Dir, FVector(1, 0, 0)).GetSafeNormal(), Ay = FVector::CrossProduct(Dir, Ax);
					B.BoxV(FVector(Bz.X, Bz.Y, n.Sol) + Dir * (Lg * 0.5f), Ax * 0.22f, Ay * 0.22f, Dir * (Lg * 0.5f));
				}
			}
			if (i % 6 == 3 || i == iGl) Lumieres.Add(FVector(n.P.X, n.P.Y, n.Sol + FMath::Min(3.f, n.Haut * 0.5f)));
		}
		else if (n.Demi > 8.f)
		{
			B.Cur = 0; B.Coul = C_BRONZE; B.bCol = false;
			for (int32 k = 0; k < 2; k++) { const FVector2D P = n.P + L * Rs.FRandRange(-0.6f, 0.6f) * n.Demi + T * Rs.FRandRange(-2.f, 2.f); B.Bloc(FVector(P.X, P.Y, n.Sol + 0.2f), Rs.FRandRange(0.4f, 1.2f), Rs); }
			B.Coul = C_ROCHE;
			for (int32 k = 0; k < 2; k++) { const FVector2D P = n.P + L * (Rs.FRand() < 0.5f ? -1.f : 1.f) * n.Demi * Rs.FRandRange(0.72f, 0.9f); B.bCol = false; B.Bloc(FVector(P.X, P.Y, n.Sol + 0.3f), Rs.FRandRange(0.8f, 1.5f), Rs); B.bCol = false; }
		}
	}
	if (iCl >= 0) // la levre de la cloche enfouie traverse la voute de la salle : un anneau de bronze qui pend au-dessus des tetes
	{
		const FMzNoeudGrotte& n = Nd[iCl]; const float r = FMath::Min(n.Demi * 0.5f, 6.5f), zb = n.Sol + n.Haut * 0.62f, zh = n.Sol + n.Haut + 1.5f;
		B.Cur = 0; B.Coul = C_BRONZE; B.bCol = false;
		B.Tronc(28, FVector(n.P.X, n.P.Y, zb), r, zh, r * 0.86f, 0.f, false);
		B.Tronc(28, FVector(n.P.X, n.P.Y, zb - 0.5f), r + 0.35f, zb + 0.6f, r + 0.35f, 0.f, false); // bourrelet de la levre
		B.Tronc(28, FVector(n.P.X, n.P.Y, zb - 0.5f), r - 0.25f, zb + 0.6f, r - 0.25f, 0.f, false);
		B.Coul = C_ROCHE; B.bCol = false; FRandomStream Rf(77); // blocs coinces autour de la levre : decor, on passe dessous
		for (int32 k = 0; k < 10; k++) { const float a = Rf.FRandRange(0.f, 6.283f), rr = r + Rf.FRandRange(0.4f, 2.f); B.Bloc(FVector(n.P.X + rr * FMath::Cos(a), n.P.Y + rr * FMath::Sin(a), zb + Rf.FRandRange(0.8f, 2.5f)), Rf.FRandRange(0.8f, 1.8f), Rf); } // roche fendue autour
	}
	if (iCl >= 0) { const FMzNoeudGrotte& n = Nd[iCl]; FVector2D T, L; Cadre(iCl, T, L); Chaudes.Add(FVector(n.P.X + L.X * n.Demi * 0.5f, n.P.Y + L.Y * n.Demi * 0.5f, n.Sol + 2.5f)); Chaudes.Add(FVector(n.P.X - L.X * n.Demi * 0.5f, n.P.Y - L.Y * n.Demi * 0.5f, n.Sol + 2.5f)); }
	for (int32 s = 0; s < 2; s++) PM->CreateMeshSection(s, B.S[s].P, B.S[s].T, B.S[s].N, TArray<FVector2D>(), B.S[s].C, TArray<FProcMeshTangent>(), false);
	if (Col) { Col->CreateMeshSection(0, B.SC.P, B.SC.T, B.SC.N, TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), true); MzCollisionFraiche(Col); }
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : grottes, %d noeuds, %d triangles, %d lumieres froides"), NN, (B.S[0].T.Num() + B.S[1].T.Num()) / 3, Lumieres.Num());
}

void MzConstruireSommet(UProceduralMeshComponent* PM, UProceduralMeshComponent* Col, int32 Quoi, const FVector2D& Dir, TFunctionRef<float(float, float)> Sol)
{
	FBat B; FRandomStream Rs(2026); const FVector Abri(0, 0, Sol(0, 0)), ColP(0, 0, Sol(0, 0));
	const FVector2D F = Dir.GetSafeNormal(), Lt(-F.Y, F.X), Crete = Dir;
	if (Quoi == 1) {
	// --- l'abri tiede : dallage, muret de pierres seches en arc (ouvert vers la cloche), pierres du foyer, fissure qui fume
	B.Cur = 0; B.bCol = true; B.Coul = C_SOLROC;
	for (int32 k = 0; k < 14; k++) { const FVector2D Q = FVector2D(Abri) + Pol2(Rs.FRandRange(0.f, 3.2f), Rs.FRandRange(0.f, 360.f)); const float h = Sol(Q.X, Q.Y); B.Box(FVector(Q, h - 0.05f), FVector(Rs.FRandRange(0.5f, 0.9f), Rs.FRandRange(0.4f, 0.7f), 0.12f), Rs.FRandRange(0.f, 90.f)); }
	B.Coul = FColor(40, 38, 36);
	for (int32 k = 0; k < 11; k++)
	{
		const float a = FMath::DegreesToRadians(110.f + 140.f * k / 10.f); const FVector2D D = F * FMath::Cos(a) + Lt * FMath::Sin(a);
		const FVector2D Q = FVector2D(Abri) + D * 4.2f; const float h = Sol(Q.X, Q.Y);
		for (int32 r = 0; r < 3; r++) B.Bloc(FVector(Q.X, Q.Y, h + 0.25f + r * 0.42f), Rs.FRandRange(0.45f, 0.6f), Rs);
	}
	B.bCol = false; B.Coul = FColor(20, 19, 18);
	for (int32 k = 0; k < 7; k++) { const float a = 2 * PI * k / 7; B.Bloc(FVector(Abri.X + 0.8f * FMath::Cos(a), Abri.Y + 0.8f * FMath::Sin(a), Abri.Z + 0.12f), 0.22f, Rs); }
	B.Cur = 2; for (int32 k = 0; k < 5; k++) B.Bloc(FVector(Abri.X + Rs.FRandRange(-0.4f, 0.4f), Abri.Y + Rs.FRandRange(-0.4f, 0.4f), Abri.Z + 0.1f), 0.16f, Rs); // braises
	// souffle de vapeur : une fissure au pied de la cloche, des voiles croises qui montent
	B.Cur = 1; const FVector2D Fi = FVector2D(Abri) + F * 2.2f + Lt * 1.2f; const float hf = Sol(Fi.X, Fi.Y);
	for (int32 k = 0; k < 4; k++)
	{
		const float a = FMath::DegreesToRadians(45.f * k); const FVector Dv(FMath::Cos(a) * 1.1f, FMath::Sin(a) * 1.1f, 0.f); const FVector Ba(Fi.X, Fi.Y, hf), Ha = Ba + FVector(0.3f, 0.2f, 4.5f);
		const FVector P0 = Ba - Dv, P1 = Ba + Dv, P2 = Ha + Dv * 1.8f, P3 = Ha - Dv * 1.8f;
		const int32 i0 = B.S[1].P.Num();
		for (const FVector& V : { P0, P1, P2, P3 }) { B.S[1].P.Add(V * 100.0); B.S[1].N.Add(FVector(-Dv.Y, Dv.X, 0).GetSafeNormal()); B.S[1].C.Add(FColor::White); }
		B.S[1].UV.Add(FVector2D(0, 0)); B.S[1].UV.Add(FVector2D(1, 0)); B.S[1].UV.Add(FVector2D(1, 1)); B.S[1].UV.Add(FVector2D(0, 1));
		B.S[1].T.Append({ i0, i0 + 2, i0 + 1, i0, i0 + 3, i0 + 2 });
	}
	}
	if (Quoi == 2) {
	// --- le col : deux epaules de roc de part et d'autre du passage, un banc de pierre tourne vers le versant de la cathedrale
	const FVector2D Cr = Crete.GetSafeNormal(), Tr(-Cr.Y, Cr.X);
	B.Cur = 0; B.Coul = C_ROCHE; B.bCol = true;
	for (int32 c = -1; c <= 1; c += 2)
	{
		const FVector2D E = FVector2D(ColP) + Cr * (c * 7.5f);
		for (int32 k = 0; k < 9; k++)
		{
			const FVector2D Q = E + Cr * (c * Rs.FRandRange(0.f, 5.f)) + Tr * Rs.FRandRange(-5.f, 5.f); const float h = Sol(Q.X, Q.Y);
			B.Bloc(FVector(Q.X, Q.Y, h + Rs.FRandRange(0.5f, 5.f)), Rs.FRandRange(2.2f, 3.6f), Rs);
		}
	}
	B.Coul = FColor(58, 56, 54);
	const FVector2D Bc = FVector2D(ColP) + Tr * 1.5f; const float hb = Sol(Bc.X, Bc.Y); const float AzB = FMath::RadiansToDegrees(FMath::Atan2(Cr.Y, Cr.X));
	B.Box(FVector(Bc, hb + 0.5f), FVector(1.3f, 0.32f, 0.08f), AzB);
	for (int32 c = -1; c <= 1; c += 2) { const FVector2D Q = Bc + Cr * (c * 1.f); B.Box(FVector(Q, Sol(Q.X, Q.Y) + 0.1f), FVector(0.2f, 0.28f, 0.35f), AzB); }
	}
	for (int32 s = 0; s < 3; s++) PM->CreateMeshSection(s, B.S[s].P, B.S[s].T, B.S[s].N, B.S[s].UV, B.S[s].C, TArray<FProcMeshTangent>(), false);
	if (Col) { Col->CreateMeshSection(0, B.SC.P, B.SC.T, B.SC.N, TArray<FVector2D>(), TArray<FColor>(), TArray<FProcMeshTangent>(), true); MzCollisionFraiche(Col); }
}

void MzCollisionFraiche(UProceduralMeshComponent* C)
{
	UBodySetup* Bs = C ? C->GetBodySetup() : nullptr; if (!Bs) return;
	uint32 h1 = 0, h2 = 0; int32 nV = 0, nT = 0;
	for (int32 s = 0; s < C->GetNumSections(); s++) if (const FProcMeshSection* Se = C->GetProcMeshSection(s))
	{
		for (const FProcMeshVertex& V : Se->ProcVertexBuffer) h1 = FCrc::MemCrc32(&V.Position, sizeof(FVector), h1);
		h2 = FCrc::MemCrc32(Se->ProcIndexBuffer.GetData(), Se->ProcIndexBuffer.Num() * sizeof(uint32), h2); nV += Se->ProcVertexBuffer.Num(); nT += Se->ProcIndexBuffer.Num();
	}
	const FGuid G(h1, h2, uint32(nV), uint32(nT) ^ 0x4D7A4331u);
	// InvalidatePhysicsData() recalcule l'identifiant a partir des seules formes simples (pas des triangles) : on le remplace apres
	Bs->InvalidatePhysicsData(); Bs->BodySetupGuid = G; Bs->CreatePhysicsMeshes(); C->RecreatePhysicsState();
	UE_LOG(LogTemp, Display, TEXT("MozaPilote : collision recuite pour %s (%d sommets)"), *C->GetName(), nV);
}
