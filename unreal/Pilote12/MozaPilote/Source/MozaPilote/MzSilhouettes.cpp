#include "MzSilhouettes.h"
#include "MzZone.h"
#include "Engine/SkeletalMesh.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimSequence.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "MzPisteLoges.h"
#include "ProceduralMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInterface.h"

// Silhouettes des dix zones sans quartier construit. Une section opaque par zone,
// avec ombres et appuis de saut séparés. Le nombre de faces est constant pendant
// la transition : seules les positions, normales et couleurs sont réécrites.
namespace MzSilhouettes
{
FVector2D Site(const AMzZone& Zone)
{
	// Le parcours de lave traverse le centre selon la diagonale nord-est.
	// Le groupe d'évents reste de l'autre côté du rebord du canyon.
	if (Zone.Id==TEXT("RES345")) return Zone.Centre()+FVector2D(165,-65);
	if (Zone.Id==TEXT("RES212")) return Zone.Centre()+FVector2D(85,-65);
	if (Zone.Id==TEXT("RES227")) return Zone.Centre()+FVector2D(-5,40);
	return Zone.Centre();
}

struct FAtelier
{
	TArray<FVector> Points, Normales;
	TArray<int32> Indices;
	TArray<FColor> Couleurs;
	FVector Origine;
	bool bConstruire;

	void Face(FVector A, FVector B, FVector C, FColor Teinte)
	{
		const FVector Normale = FVector::CrossProduct(C-A, B-A).GetSafeNormal();
		const int32 Premier = Points.Num();
		for (const FVector& P : {A,B,C})
		{
			Points.Add((Origine+P)*100.);
			Normales.Add(Normale);
			Couleurs.Add(Teinte);
		}
		if (bConstruire) Indices.Append({Premier,Premier+1,Premier+2});
	}

	// Troncs de pyramides à facettes. Les rayons restent positifs, même à -7.
	void Tige(FVector A, FVector B, double Pied, double Tete, FColor Teinte, int32 Pans=5)
	{
		const FVector Axe = (B-A).GetSafeNormal();
		FVector U,V;
		Axe.FindBestAxisVectors(U,V);
		V = FVector::CrossProduct(Axe,U);
		FVector D = U;
		for (int32 J=1; J<=Pans; ++J)
		{
			const double Angle = 2.*PI*J/Pans;
			const FVector E = U*FMath::Cos(Angle)+V*FMath::Sin(Angle);
			const FVector P=A+D*Pied, Q=A+E*Pied, R=B+E*Tete, S=B+D*Tete;
			Face(P,R,Q,Teinte); Face(P,S,R,Teinte);
			Face(A,P,Q,Teinte); Face(B,R,S,Teinte);
			D=E;
		}
	}

	// Un plan plié à deux faces. La nervure centrale capte la lumière sur les
	// deux versants. Même topologie pour une feuille ouverte ou flétrie.
	void Feuille(FVector A, FVector B, FVector Demi, FVector Pli, FColor Teinte)
	{
		const FVector Coeur=A+(B-A)*.42+Pli;
		const FVector L=Coeur-Demi-Pli*.46, R=Coeur+Demi-Pli*.46;
		Face(A,L,Coeur,Teinte); Face(Coeur,L,B,Teinte);
		Face(A,Coeur,R,Teinte); Face(Coeur,B,R,Teinte);
		Face(A,Coeur,L,Teinte); Face(Coeur,B,L,Teinte);
		Face(A,R,Coeur,Teinte); Face(Coeur,R,B,Teinte);
	}

	// Dalles, poutres et textiles suivent les axes locaux du bâtiment.
	void Dalle(FVector P, FVector X, FVector Y, FVector Z, FColor Teinte)
	{
		const FVector Coins[]={P-X-Y-Z,P+X-Y-Z,P+X+Y-Z,P-X+Y-Z,P-X-Y+Z,P+X-Y+Z,P+X+Y+Z,P-X+Y+Z};
		static constexpr uint8 Faces[][4]={{0,1,2,3},{7,6,5,4},{0,4,5,1},{1,5,6,2},{2,6,7,3},{3,7,4,0}};
		for (const auto& F : Faces)
		{
			Face(Coins[F[0]],Coins[F[1]],Coins[F[2]],Teinte);
			Face(Coins[F[0]],Coins[F[2]],Coins[F[3]],Teinte);
		}
	}

	// Blocs fissurés du cratère. Deux contours de tailles différentes et une
	// coupe oblique évitent les pointes répétées sur la ligne de crête.
	void Bloc(FVector P, double R, double A, FColor Ton)
	{
		const FVector U(FMath::Cos(A),FMath::Sin(A),0), V(-U.Y,U.X,0), Z(0,0,1);
		const double Pente=.32*FMath::Sin(3*A);
		const FVector Centre=P+Z*R*(.64+.17*FMath::Cos(A*1.4))-U*R*.22;
		auto Couronne=[&](int32 J, bool bHaut) {
			const double T=J*PI/3.;
			const double K=1+.24*FMath::Sin(2*T+A)+.08*FMath::Cos(3*T+A);
			const FVector Q=U*(.91*FMath::Cos(T))+V*(1.31*FMath::Sin(T));
			if (!bHaut) return P+R*(Q*K-Z*(.68+.16*FMath::Sin(A+T)));
			return Centre+R*(Q*(K*.73)+Z*(Pente*FMath::Cos(T)+.13*FMath::Sin(A+T*3)));
		};
		const FColor Dessus=FMath::Lerp(FLinearColor::FromSRGBColor(Ton),FLinearColor(.19f,.124f,.104f),.23f).ToFColor(true);
		for (int32 J=0;J<6;++J)
		{
			const FVector L=Couronne(J,false), D=Couronne(J+1,false);
			const FVector B=Couronne(J,true), C=Couronne(J+1,true);
			Face(L,B,C,Ton); Face(L,C,D,Ton);
			Face(Centre,C,B,Dessus); Face(P-Z*R*2,L,D,Ton);
		}
	}

	// Galets, coussins de mousse, polypes et touffes de feuillage. Couronne
	// irrégulière, bombée d'un côté, pointe excentrée de l'autre.
	void Amande(FVector Base, FVector Pointe, double Large, double Profond, double Angle, FColor Teinte, int32 Faces=6)
	{
		const FVector D(FMath::Cos(Angle),FMath::Sin(Angle),0), E(-D.Y,D.X,0);
		auto Bord=[&](int32 I){
			const double A=2.*PI*I/Faces;
			return Base+(Pointe-Base)*(.39+.09*FMath::Sin(A*3+Angle))+D*(Large*FMath::Cos(A))+E*(Profond*FMath::Sin(A));
		};
		FVector P=Bord(0);
		for (int32 I=1; I<=Faces; ++I)
		{
			const FVector Q=Bord(I);
			Face(Base,P,Q,Teinte); Face(Pointe,Q,P,Teinte);
			P=Q;
		}
	}

	void Tenture(FVector A,FVector B,FVector Largeur,FVector Fleche,FColor Teinte,int32 Segments=5)
	{
		FVector P=A;
		for (int32 I=1; I<=Segments; ++I)
		{
			const double U=double(I)/Segments;
			const FVector Q=A+(B-A)*U+Fleche*(4*U*(1-U));
			Face(P,Q,P+Largeur,Teinte); Face(P+Largeur,Q,Q+Largeur,Teinte);
			Face(P,P+Largeur,Q,Teinte); Face(P+Largeur,Q+Largeur,Q,Teinte);
			P=Q;
		}
	}
	// Cerclage ajouré. Les poutres rayonnent dans le plan U,V de la roue.
	void Roue(FVector Centre, FVector U, FVector V, double R, FColor Fer, FColor Bague)
	{
		for (int32 J=0; J<16; ++J)
		{
			const double A=J*PI/8.;
			const FVector D=U*FMath::Cos(A)+V*FMath::Sin(A);
			const FVector T=V*FMath::Cos(A)-U*FMath::Sin(A);
			const FVector P=Centre+D*R;
			Tige(P,Centre+(D*.92387953+T*.38268343)*R,.066*R,.066*R,J%4?Fer:Bague,4);
			if (J%2==0) Tige(Centre,P,.065*R,.033*R,Fer,4);
		}
	}

	// Panneaux de toile cintrés, visibles des deux côtés du mât.
	void Panneau(FVector A,FVector B,FVector C,FVector D,FColor Toile)
	{
		Face(A,B,C,Toile); Face(A,C,D,Toile);
		Face(A,C,B,Toile); Face(A,D,C,Toile);
	}

	// Mise à l'échelle isotrope autour d'un ancrage en mètres. La variante
	// endormie est enfouie sans supprimer de face ni inverser les normales.
	void Emerger(int32 Debut, FVector Ancre, double Progression)
	{
		const double K=.002+.998*Progression;
		const FVector Pivot=(Origine+Ancre)*100.;
		const FVector Descente(0,0,160.*(1.-Progression));
		for (int32 I=Debut;I<Points.Num();++I)
			Points[I]=Pivot+(Points[I]-Pivot)*K-Descente;
	}

	void Ensabler(int32 Debut, double Intensite)
	{
		const double K=1.-.81*Intensite;
		for (int32 I=Debut; I<Points.Num(); ++I)
		{
			FVector& P=Points[I];
			P.Z=Origine.Z*100.+(P.Z-Origine.Z*100.)*K-190.*Intensite;
			FVector& N=Normales[I];
			N.Z/=K;
			N.Normalize();
		}
	}

	// Motifs indépendants des identifiants, du signe et de la faction.
	// L'appelant choisit le site et fournit une intensité continue de 0 à 1.
	void VouteVivante(const AMzZone& Zone, double Deploiement)
	{
		const FVector Haut(0,0,1);
		const auto SolLocal=[&](double XSol,double YSol) {
			return FVector(XSol,YSol,Zone.Hauteur(Origine.X+XSol,Origine.Y+YSol)-Origine.Z);
		};
		const FVector X(1,0,0);
		const auto Rayon=[](double A) {return FVector(FMath::Cos(A),FMath::Sin(A),0);};
		const FColor BoisNoir(54,36,45), Ecorce(98,64,49), Mousse(74,119,52), Fougere(131,159,65);
		const FVector Souches[]={FVector(-2,-31,24),FVector(18,-13,41),FVector(35,12,29),
			FVector(5,22,33),FVector(-13,36,17),FVector(54,-35,30),FVector(58,33,28)};
		for (int32 I=0; I<7; ++I)
		{
			const int32 Debut=Points.Num();
			const FVector P=SolLocal(Souches[I].X,Souches[I].Y);
			const double HTronc=Souches[I].Z;
			const FVector D=Rayon(1.65*I+.4);
			const FVector Coude=P+Haut*HTronc*.41+D*5;
			const FVector Cime=P+Haut*HTronc*.76-D*2.7;
			Tige(P-Haut*4,Coude,6.1,3.67,BoisNoir,8);
			Tige(Coude,Cime,3.93,2.51,Ecorce,7);
			for (int32 J=0; J<6; ++J)
			{
				const FVector F=Rayon(I*.71+J*PI/3.), T(-F.Y,F.X,0);
				const FVector B=Coude+F*(6+J%3*2.1)-Haut*(4+J%2);
				const FVector Racine=SolLocal(P.X+F.X*12,P.Y+F.Y*12);
				Tige(Coude,B,2.4,1.57,Ecorce,5);
				Tige(B,Racine-Haut*3,1.66,.84,BoisNoir,5);
				const FVector G=Cime+F*(7+J%3*2.3)+Haut*(1.5+J);
				Tige(Cime-Haut*3.6,G,1.8,.53,Ecorce,5);
				Amande(G-Haut*2,G+F*2+Haut*(6+J%2),6.8,5.5,J,J%2?Mousse:FColor(32,76,58),7);
				for (int32 K=-1; K<=1; ++K)
				{
					const FVector Bout=G+F*(6+K)+T*(K*3.3)-Haut*(1+K);
					Feuille(G+Haut*2,Bout,T*1.61,Haut*3.3,K?Mousse:Fougere);
				}
				if (J%2==0) Tenture(G,G-Haut*(7+I%3*3.2)+T*2,T*.32,F*1.7,Mousse);
			}
			const FVector Nid=Coude-X*6+Haut*2;
			Amande(Nid-Haut*6,Nid+Haut*4,4.3,4.1,I,Ecorce,10);
			Tige(Nid-Haut,Nid+Haut*.49,4.24,4.16,FColor(232,153,47),10);
			Tige(Nid+Haut*.6,Nid+Haut*5.4,5.43,.61,Mousse,9);
			Tige(Nid+Haut*4.9,Cime,.37,.37,BoisNoir,4);
			Emerger(Debut,P,Deploiement);
		}
	}
	void PortAerien(const AMzZone& Zone, double Deploiement)
	{
		const FVector Haut(0,0,1);
		const auto SolLocal=[&](double XSol,double YSol) {
			return FVector(XSol,YSol,Zone.Hauteur(Origine.X+XSol,Origine.Y+YSol)-Origine.Z);
		};
		const FVector X(1,0,0), Y(0,1,0);
		const FColor Vert(44,119,113), Fonte(51,62,71), Oxyde(167,70,33), Toile(225,178,104), Or(255,196,74);
		const auto Rayon=[](double A) {return FVector(FMath::Cos(A),FMath::Sin(A),0);};
		const FVector Amarrages[]={FVector(-1,-36,26),FVector(47,-8,41),FVector(14,38,24)};
		for (int32 I=0; I<3; ++I)
		{
			const int32 Debut=Points.Num();
			const FVector P=SolLocal(Amarrages[I].X,Amarrages[I].Y);
			const FVector A=P+Haut*Amarrages[I].Z+X*(8+4*I);
			const FVector D=Rayon(.74+I*.39), T(-D.Y,D.X,0);
			const double R=I==1 ? 8.7 : 5.48;
			const auto Enveloppe=[&](double U,double Angle){
				const double RayonLocal=R*FMath::Sqrt(1.-.989*U*U)*(1.+U*.18);
				return A+D*(R*2.24*U)+(T*FMath::Cos(Angle)+Haut*FMath::Sin(Angle))*RayonLocal;
			};
			for (int32 J=0; J<10; ++J) for (int32 K=0; K<9; ++K)
			{
				const double A0=J*PI*.2, A1=(J+1)*PI*.2;
				const double U=2.*K/9.-1., V=2.*(K+1)/9.-1.;
				const FVector P0=Enveloppe(U,A0), P1=Enveloppe(U,A1);
				Panneau(P0,P1,Enveloppe(V,A1),Enveloppe(V,A0),K==6?Vert:K==2?Oxyde:J%3?Toile:FColor(245,217,167));
				if (K==2||K==6) Tige(P0,P1,.18,.18,Fonte,3);
			}
			const FVector Nacelle=A-Haut*(R+4.);
			Dalle(Nacelle,D*(R*.7),T*1.7,Haut*1.26,Fonte);
			Dalle(Nacelle+Haut*.64,D*(R*.72),T*1.79,Haut*.31,Or);
			for (int32 J : {-1,1})
			{
				Tige(Nacelle+D*(J*R*.6),A+D*(J*R*1.18),.19,.13,Fonte,4);
				Feuille(A-D*R,A-D*R*2.9+T*(J*R),D*(R*.28)+T*(J*R*.71),Haut*.67,Oxyde);
				Tenture(Nacelle+D*(J*R*.57),P+Y*(J*3),Y*.19,-Haut*4,Fonte,7);
			}
			Feuille(A-D*R*1.47,A-D*R*2.6+Haut*R,Haut*(R*.63),T*.37,Vert);
			Emerger(Debut,P,Deploiement);
		}
	}
	void ArchesGlace(const AMzZone& Zone, double Deploiement)
	{
		const FVector Haut(0,0,1);
		const auto SolLocal=[&](double XSol,double YSol) {
			return FVector(XSol,YSol,Zone.Hauteur(Origine.X+XSol,Origine.Y+YSol)-Origine.Z);
		};
		const auto Rayon=[](double A) {return FVector(FMath::Cos(A),FMath::Sin(A),0);};
		const FColor Glacier(74,146,189), Lait(198,229,235), Abysse(25,63,103);
		const FVector Y(0,1,0);
		const FVector Tours[]={FVector(0,-25,23),FVector(13,-12,34),FVector(12,12,43),FVector(1,25,26),FVector(27,31,17)};
		for (int32 I=0; I<5; ++I)
		{
			const int32 Debut=Points.Num();
			const FVector P=SolLocal(Tours[I].X,Tours[I].Y);
			const double Hauteur= Tours[I].Z;
			const FVector C=P+Haut*Hauteur*.56;
			Tige(P-Haut*6,C,6.7,4.26,Abysse,6);
			Tige(C,C+Haut*1.64,6.1,6.73,Lait,6);
			Tige(C+Haut*1.62,P+Haut*Hauteur,6.8,.36,Glacier,6);
			for (int32 J=0; J<7; ++J)
			{
				const FVector D=Rayon(I+.8976*J);
				const FVector B=SolLocal(P.X+D.X*6,P.Y+D.Y*6);
				const FVector Pointe=C+D*4.6+Haut*(J%3*2.2);
				Tige(B-Haut*4,Pointe,1.7,.6,Glacier,4);
				Tige(Pointe,Pointe+Haut*5,1.05,.05,Lait,4);
				const FVector F=SolLocal(P.X+D.X*11,P.Y+D.Y*11);
				Amande(F-Haut*4,F+D*(2.5+J%3)+Haut*(4+J%4*2.),3.4,2.55,J,J%3?Glacier:Lait,5);
			}
			Emerger(Debut,P,Deploiement);
		}
		for (int32 I=0; I<3; ++I)
		{
			const int32 Debut=Points.Num();
			const FVector P=SolLocal(10.-I*11.,0);
			const double R=11.-I;
			for (int32 J=0; J<16; ++J)
			{
				const double A=J*PI/16., B=(J+1)*PI/16.;
				const FVector L=P+Y*(R*FMath::Cos(A))+Haut*(R*FMath::Sin(A)*1.74);
				const FVector D=P+Y*(R*FMath::Cos(B))+Haut*(R*FMath::Sin(B)*1.74);
				Tige(L,D,1.64,1.64,J%4?Glacier:Lait,5);
				Tige(L,L-Haut*(1+J%4*.74),.74,.04,Lait,4);
			}
			for (int32 S : {-1,1}) Tige(P+Y*(R*S)-Haut*5,P+Y*(R*S)+Haut*4,2.5,1.68,Abysse,6);
			Emerger(Debut,P,Deploiement);
		}
	}
	void FonderieSolaire(const AMzZone& Zone, double Deploiement)
	{
		const FVector Haut(0,0,1);
		const auto SolLocal=[&](double XSol,double YSol) {
			return FVector(XSol,YSol,Zone.Hauteur(Origine.X+XSol,Origine.Y+YSol)-Origine.Z);
		};
		const FColor Coque(156,75,42);
		const FVector X(1,0,0), Y(0,1,0);
		const auto Rayon=[](double A) {return FVector(FMath::Cos(A),FMath::Sin(A),0);};
		const FColor Cendre(55,34,40), Lave(245,55,12), Four(255,171,42);
		const FVector Forges[]={FVector(16,-27,21),FVector(29,-16,28),FVector(34,32,19)};
		for (int32 I=0; I<3; ++I)
		{
			const int32 Debut=Points.Num();
			const FVector P=SolLocal(Forges[I].X,Forges[I].Y);
			const FVector Bouche=P+Haut*Forges[I].Z;
			Tige(P-Haut*6,Bouche,6.2,3.35,Cendre,9);
			for (int32 K=0; K<4; ++K)
			{
				const FVector C=Bouche-Haut*(K*3.76);
				Tige(C,C+Haut*1.33,4.04+.49*K,4.23+.51*K,K%2?Coque:Lave,9);
			}
			for (int32 J=0; J<9; ++J)
			{
				const FVector D=Rayon(.69813*J);
				const FVector A=Bouche+D*(1+.6*(J%3));
				const FVector B=A+Haut*(3+J%4)+X*1.7;
				Tige(A,B,1.38,.65,J%2?Four:Lave,5);
				Tige(B,B-D*1.35+X*1.6+Haut*(1.7+J%5),.67,.06,J%2?Lave:Four,4);
				Amande(B+Haut*5,B+Haut*6.14,.32,.29,J,Four,4);
			}
			Emerger(Debut,P,Deploiement);
		}
		const int32 DebutSoleil=Points.Num();
		const FVector Foyer=SolLocal(32,3), Soleil=Foyer+Haut*29;
		for (int32 J : {-1,1})
		{
			const FVector P=SolLocal(32,3+J*16);
			Tige(P-5*Haut,Soleil+Y*(J*13),4.84,2.71,Cendre,6);
			Tige(Soleil+Y*(J*13),Soleil+Y*(J*14)+Haut*10,3,.18,Coque,5);
		}
		for (int32 K=0; K<24; ++K)
		{
			const double A=K*PI/12., B=(K+1)*PI/12.;
			const FVector D=Y*FMath::Cos(A)+Haut*FMath::Sin(A), T=Y*FMath::Cos(B)+Haut*FMath::Sin(B);
			Tige(Soleil+D*10,Soleil+T*10,1.7,1.7,K%3?Four:Lave,5);
			Tige(Soleil+D*7.91,Soleil+T*7.91,.5,.5,Cendre,4);
			Tige(Soleil+D*11,Soleil+D*(K%2?14.:17.5),1.25,.08,K%2?Coque:Four,4);
		}
		Emerger(DebutSoleil,Foyer,Deploiement);
	}
};

#include "MzFaune.inl"
void InstallerArtisans(AMzZone& Zone,UProceduralMeshComponent* Piece,const FString& Cle,int Rang);
#include "MzQuartier.inl"
#include "MzArtisans.inl"

void Dessiner(AMzZone& Zone, UProceduralMeshComponent* Sol, bool bPremier)
{
	Peupler(Zone,Sol,bPremier);
	const FString& Code=Zone.Id;
	if (Code==TEXT("CIT") || Code==TEXT("MAR")) return;

	const FVector2D Centre=Site(Zone);
	FAtelier M;
	M.Origine=FVector(Centre,Zone.Hauteur(Centre.X,Centre.Y));
	M.bConstruire=bPremier;
	const auto SolLocal=[&](double X,double Y) {
		return FVector(X,Y,Zone.Hauteur(Centre.X+X,Centre.Y+Y)-M.Origine.Z);
	};
	// Les trois mouvements se chevauchent aux échantillons -4, 0, +4.
	const double Eveil=FMath::SmoothStep(-7.f,-1.f,Zone.Niveau);
	const double Essor=FMath::SmoothStep(-4.f,4.f,Zone.Niveau);
	const double Eclat=FMath::SmoothStep(1.f,7.f,Zone.Niveau);
	const auto Nuance=[&](FColor Nuit,FColor Jour) {
		return FMath::Lerp(FLinearColor::FromSRGBColor(Nuit),FLinearColor::FromSRGBColor(Jour),
			float((Eveil+Essor+Eclat)/3.)).ToFColor(true);
	};
	const FColor Encre(34,31,47), Bronze(119,64,42), Or=Nuance(FColor(112,62,41),FColor(255,196,74));
	const FColor Jade=Nuance(FColor(34,65,78),FColor(64,208,172));
	const FColor Feu=Nuance(FColor(93,38,60),FColor(250,79,30));
	const FVector Haut(0,0,1);
	const auto Rayon=[](double A) {return FVector(FMath::Cos(A),FMath::Sin(A),0);};

	#include "MzQuatre.inl"
	#include "MzPoles.inl"

	if (Code==TEXT("DON"))
	{
		// Le Puits des Neuf Édits. Les sanctuaires en encorbellement émergent
		// des flancs du cratère. Le dernier, à revers céladon, domine le défilé.
		const FColor Tuile=Nuance(FColor(59,90,126),FColor(177,40,22));
		const FColor Email=Nuance(FColor(125,188,231),FColor(244,105,16));
		const FColor Laque=Nuance(FColor(40,65,115),FColor(203,56,26));
		const FColor Soufre=Nuance(Bronze,FColor(255,211,58));
		FVector Seuils[9];
		for (int32 I=0; I<9; ++I)
		{
			const double A=(I-8)*2.*PI/9.+.14;
			const FVector D=Rayon(A), T(-D.Y,D.X,0);
			const double R=41+3*FMath::Sin(2.1*I);
			const FVector P=SolLocal(R*D.X,R*D.Y);
			const double H=7+I%3*2+Eveil*6+Essor*10+Eclat*7+(I==8?10:0);
			const FVector B=P+Haut*H-D*(5+5*Essor);
			const double L=I==8?1.36:.83+.13*(I%3);
			Seuils[I]=B-D*(5*L);
			M.Dalle(B,D*(5.4*L),T*(6.4*L),Haut*.82,Encre);
			M.Dalle(B+Haut*.98,D*(5.7*L),T*(6.7*L),Haut*.23,Email);
			for (int32 J : {-1,1})
			{
				const FVector Bas=P+T*(J*3.2*L)-Haut*6, Q=B+T*(J*4.5*L);
				M.Tige(Bas,Q,3.4,2.1,Encre,5);
				M.Tige(Bas+(Q-Bas)*.45,Q-D*(4.7*L),1.35,.82,Bronze,3);
				M.Tige(Q,Q+Haut*(9*L),.92,.6,Laque,5);
				M.Tige(Q+Haut*(6.8*L),Q+Haut*(7.5*L),1.02,1.05,Or,5);
				// Corniches courbes relevées en deux volées.
				const FVector Bord=B+Haut*(9*L)+T*(J*6*L);
				M.Dalle(Bord+T*(J*1.7*L)+Haut*.76,D*(4.2*L),T*(1.8*L)+Haut*(.81*J),Haut*.42,Tuile);
				M.Tige(Bord+T*(J*2.6*L),Bord+T*(J*2.6*L)-Haut*(2.2+Eclat),.13,.13,Or,4);
				M.Amande(Bord+T*(J*2.6*L)-Haut*(4+Eclat),Bord+T*(J*2.6*L)-Haut*(2.2+Eclat),.69,.69,A,Feu);
			}
			M.Dalle(B+Haut*(8.6*L),D*(4.3*L),T*(6.4*L),Haut*.75,Tuile);
			M.Dalle(B+Haut*(9.8*L),D*(2.9*L),T*(5.8*L),Haut*.6,Tuile);
			M.Dalle(B+Haut*(10.7*L),D*.59,T*(6.9*L),Haut*.4,Or);
			M.Dalle(B+Haut*(5.7*L),D*.43,T*(2.4*L),Haut*(2.1*L),I==8?Email:Bronze);
			for (int32 J=-1; J<=1; ++J)
				M.Dalle(B+Haut*(5.7*L)+T*(J*1.1*L)-D*.52,D*.16,T*.18,Haut*(1.4-.36*FMath::Abs(J)),Or);

			const FVector Jet=B-D*8+T*2;
			const int32 DebutJets=M.Points.Num();
			for (int32 J=0; J<3; ++J)
			{
				const FVector Sommet=Jet-D*(2+J)+T*(J-1)*2+Haut*(1+Eveil*2+Essor*(I%4+1)+Eclat*(30+I%3*4-8*J));
				M.Tige(Jet-Haut*(H+6),Sommet,1.15+Eclat,.27+.31*Eclat,J==1?Soufre:Feu,4);
				M.Amande(Sommet+Haut*.71,Sommet+Haut*(1.7+Eclat*J),.4,.34,A,Soufre,4);
			}
			M.Emerger(DebutJets,P,FMath::Clamp(double(Zone.Niveau)/7.,0.,1.));
		}
		for (int32 I=0; I<9; ++I)
		{
			const FVector A=Seuils[I], B=Seuils[(I+1)%9];
			const FVector X=(B-A).GetSafeNormal2D(), Y(-X.Y,X.X,0);
			M.Tenture(A,B,Y*1.2,-Haut*2.5,Encre);
			for (int32 J=0; J<4; ++J)
			{
				const double U=(J+.5)/4.;
				const FVector P=A+(B-A)*U-Haut*(10*U*(1-U));
				M.Dalle(P,(B-A)*.103,Y*1.9,Haut*.28,J%2?Tuile:Bronze);
			}
		}
		// Les trois coulées anciennes affleurent par bancs discontinus, laissant
		// l'approche ouest libre. Chaque flanc épouse la pente du palier courant.
		const FColor Scorie=Nuance(FColor(59,34,43),FColor(83,57,55));
		const FColor TufGris=Nuance(FColor(83,60,68),FColor(131,91,69));
		for (int32 K=0; K<3; ++K) for (int32 I=0; I<7; ++I)
		{
			const double Debut=-2.84+I*.798+.09*FMath::Sin(2.*I+K);
			const double Longueur=.53+.16*FMath::Cos(3.*I-2*K);
			FVector Interieur=FVector::ZeroVector, Dos=FVector::ZeroVector, Exterieur=FVector::ZeroVector;
			for (int32 J=0; J<=12; ++J)
			{
				const double U=J/12., A=Debut+Longueur*U;
				const FVector D=Rayon(A);
				const double R=46+18.6*K+3.5*FMath::Sin(5*A+K)+1.7*FMath::Cos(13*A);
				const double HauteurBanc=(1.2+.48*K+.77*FMath::Sin(A*11))*(.22+FMath::Sin(PI*U));
				const FVector P=SolLocal(D.X*(R-1.8),D.Y*(R-1.8))-Haut*.36;
				const FVector Q=SolLocal(D.X*R,D.Y*R)+Haut*HauteurBanc;
				const FVector S=SolLocal(D.X*(R+4.8),D.Y*(R+4.8))-Haut*.54;
				if (J>0)
				{
					M.Face(Interieur,P,Dos,Scorie); M.Face(P,Q,Dos,Scorie);
					M.Face(Dos,Q,Exterieur,TufGris); M.Face(Q,S,Exterieur,TufGris);
				}
				Interieur=P; Dos=Q; Exterieur=S;
			}
		}
		// Le champ de débris s'amenuise à l'approche du bourg. Une
  // réserve pour le rayon du bloc évite que son flanc déborde sur la rue.
  // Garder le même nombre de sommets à chaque palier.
  const auto TailleParvis=[&](FVector Pied,double RayonBloc){
   const double Distance=(Centre+FVector2D(Pied)-Zone.PlacePeuple).Size();
   const double Place=FMath::SmoothStep(27.,38.,Distance-1.55*RayonBloc);
   return FMath::Lerp(FMath::Min(.19,RayonBloc),RayonBloc,Place);
  };
  // Les plus gros blocs se détachent des crêtes ; les petits dessinent
		// des langues de débris plus larges au pied de la pente.
		for (int32 I=0; I<14; ++I) for (int32 J=0; J<21; ++J)
		{
			const double U=J/20., Phase=I*3.71+J*2.32;
			const double A=-2.76+I*.423+.061*FMath::Cos(Phase*.34)+(.04+.1*U)*FMath::Sin(Phase);
			const double R=95-54*U+3.3*FMath::Sin(Phase*1.94);
			const FVector D=Rayon(A), P=SolLocal(D.X*R,D.Y*R);
			const double Taille=(.61+3.63*(1-U))*(.81+.3*FMath::Cos(Phase))*(J%4==2 ? .51:1.);
			M.Bloc(P,TailleParvis(P,Taille),A+.41*FMath::Sin(Phase),J%6==0?Bronze:J%2?Scorie:Encre);
			if (J%3==0)
			{
				const FVector E=Rayon(A+.051);
				const FVector C=SolLocal(E.X*R,E.Y*R);
				M.Bloc(C,TailleParvis(C,Taille*.48),A+1.89,J%2?TufGris:Scorie);
			}
		}
		// Trace minérale vers le rebord. Les dalles sont posées sur quatre
		// échantillons indépendants, sans marches verticales devant le marcheur.
		for (int32 I=0; I<28; ++I)
		{
			const double R=99-I*1.9, Y=3.4*FMath::Sin(I*.18);
			for (int32 J=-1; J<=1; ++J)
			{
				const double L=Y+J*1.44;
				const FVector A=SolLocal(-R,L-.66)+Haut*.12, B=SolLocal(-R,L+.66)+Haut*.12;
				const FVector C=SolLocal(-R+1.76,L-.66)+Haut*.12, D=SolLocal(-R+1.76,L+.66)+Haut*.12;
				const FColor Teinte=(I%6==1 && J!=0)?Jade:J==0?TufGris:Scorie;
				M.Face(A,B,C,Teinte); M.Face(C,B,D,Teinte);
			}
			if (I%5==2) for (int32 Signe : {-1,1})
			{
				const FVector B=SolLocal(-R,Y+Signe*3.3);
				M.Tige(B-Haut*.63,B+Haut*1.48,.66,.51,Encre,5);
				M.Tige(B+Haut*1.48,B+Haut*1.81,.55,.45,Jade,5);
			}
		}
	}
	else if (Code==TEXT("RES"))
	{
		// Chinampas de Tezcamixtli. Les îlots naissent par grappes de tuf.
		// Les ponts se retendent et les paniers de maïs montent vers le temple.
		const FColor Tuf=Nuance(FColor(88,52,57),FColor(207,121,91));
		const FColor Mais=Nuance(FColor(74,73,32),FColor(163,201,48));
		const FColor Herbe=Nuance(FColor(36,54,35),FColor(49,132,65));
		const FColor Amarante=Nuance(FColor(94,39,40),FColor(217,34,79));
		const FVector X(1,0,0), Y(0,1,0);
		const FVector Iles[]={FVector(-14,-26,10),FVector(16,-16,18),FVector(9,1,15),FVector(-11,19,9),FVector(23,32,14)};
		const double Rayons[]={5.6,4.5,9.7,6.5,4.9};
		FVector Jardins[5];
		for (int32 I=0; I<5; ++I)
		{
			const double R=Rayons[I];
			const FVector P=Iles[I]+Haut*(Eveil*2+Essor*(I%2?2:4)+Eclat*(I==2?4:1));
			Jardins[I]=P;
			for (int32 J=0; J<7; ++J)
			{
				const FVector D=Rayon(J*2.*PI/7.+I);
				const FVector B=P+D*(R*.61)-Haut*1.1;
				M.Amande(B-Haut*(R*(.58+.2*(J%3)))-D*1.3,B+Haut*1.4,.47*R,.39*R,J*.9,J%2?Tuf:Bronze);
				M.Tige(B+D*1.5,B+D*2-Haut*(R*.7+J%4),.26,.045,Herbe,3);
			}
			M.Tige(P-Haut*1.55,P,R*.93,R,Tuf,9);
			M.Tige(P,P+Haut*.47,R*1.02,R,Herbe,9);
			for (int32 J=0; J<6; ++J)
			{
				const double A=J*2.4+I;
				const FVector D=Rayon(A), Q=P+D*(R*(.8-.17*(J%3)))+Haut*.36;
				const double H=(1.6+Eveil+2*Essor+2*Eclat)*(.72+.15*(J%4));
				const FVector T=Q+Haut*H+D*.56;
				M.Tige(Q,T,.17,.09,Herbe,3);
				M.Amande(T-Haut*(H*.26),T+Haut*(H*.19),.36,.35,A,J%3?Or:Amarante,5);
				for (int32 K=0; K<4; ++K)
				{
					const FVector F=Rayon(A+K*2.43);
					const FVector O=Q+(T-Q)*(.17+.14*K);
					M.Feuille(O,O+F*(H*.45)+Haut*(H*(.12*K-.14+.17*Eclat)),FVector(-F.Y,F.X,0)*.42,Haut*(H*.35),K%2?Mais:Herbe);
				}
			}
		}
		const FVector P=Jardins[2];
		for (int32 J=0; J<5; ++J)
			M.Dalle(P+Haut*(1+J*1.15),X*(5.4-.61*J),Y*(5.4-.61*J),Haut*.6,J==3?Or:Tuf);
		M.Dalle(P+Haut*8,X*2.45,Y*2.8,Haut*2,Bronze);
		M.Dalle(P+Haut*8-X*2.49,X*.1,Y*1.18,Haut*1.92,Encre);
		M.Dalle(P+Haut*10.35,X*3.4,Y*3.54,Haut*.49,Jade);
		for (int32 I=0; I<4; ++I)
		{
			const FVector D=(Jardins[I+1]-Jardins[I]).GetSafeNormal2D();
			const FVector T(-D.Y,D.X,0);
			const FVector A=Jardins[I]+D*(Rayons[I]*.86)+Haut*.58;
			const FVector B=Jardins[I+1]-D*(Rayons[I+1]*.86)+Haut*.58;
			const FVector Creux=-Haut*(1.3+(1-Eveil)*4);
			M.Tenture(A-T,B-T,2*T,Creux,Bronze);
			for (int32 J : {-1,1}) M.Tenture(A+T*J+Haut,B+T*J+Haut,Haut*.17,Creux,Or);
			for (int32 K=0; K<=4; ++K)
			{
				const double U=K*.25;
				const FVector O=A+(B-A)*U+Creux*(4*U*(1-U));
				M.Tige(O+T,O+T+Haut*1.3,.1,.1,Bronze,3);
			}
		}
		// Le canal de la terrasse se sépare au surplomb. Chaque filet décrit
		// une chute parabolique et se divise en embruns au contact du sol.
		const FColor EauClaire=Nuance(FColor(94,140,127),FColor(166,227,210));
		const FColor EauBleue=Nuance(FColor(34,80,78),FColor(39,136,157));
		for (int32 J=0; J<5; ++J)
		{
			const FVector A=P-X*9.43+Y*(J-2)*.79+Haut*.28;
			const double Portee=2.3+Essor*1.6+J*.52;
			const FVector B=SolLocal(A.X-Portee,A.Y+(J-2)*.66);
			FVector Gauche=A, Droite=A;
			for (int32 K=0; K<=11; ++K)
			{
				const double U=K/11., Courbe=U*(1-U);
				const FVector Milieu=A-X*(Portee*U)+Haut*((B.Z-A.Z)*U*U+.85*Courbe)
					+Y*((B.Y-A.Y)*U+Courbe*.6*FMath::Sin(U*9+J));
				const FVector Largeur=(Y+X*(.32*FMath::Sin(5.*U+J)))*(.35+.14*Eclat+.29*U*U-.14*FMath::Sin(PI*U));
				const FVector L=Milieu-Largeur, R=Milieu+Largeur;
				if (K>0)
				{
					const FColor CouleurEau=K>9?EauClaire:J%2?EauBleue:Jade;
					M.Face(Gauche,Droite,L,CouleurEau); M.Face(L,Droite,R,CouleurEau);
					M.Face(Gauche,L,Droite,CouleurEau); M.Face(L,R,Droite,CouleurEau);
				}
				Gauche=L; Droite=R;
			}
			for (int32 K=0; K<9; ++K)
			{
				const double L=.6+.17*K;
				const FVector Ecume=B+Rayon(2.43*K+J)*L;
				const FVector Q=SolLocal(Ecume.X,Ecume.Y);
				M.Amande(Q-Haut*.35,Q+Haut*(.38+.26*(K%3)+Eclat*.32),.52,.33,J+K,K%2?EauClaire:EauBleue,4);
			}
		}
		// Les cultures des berges épousent les deux lobes du plateau. Des épis
		// à panicules alternent avec les rosettes d'agave et l'amarante en fleurs.
		for (int32 I=0; I<10; ++I)
		{
			const double A=-2.59+I*.57;
			const FVector D=Rayon(A), T(-D.Y,D.X,0);
			const double RayonChamp=29+7*FMath::Sin(2.3*I)+4*Eclat;
			for (int32 J=0; J<8; ++J)
			{
				const FVector L=D*(RayonChamp+FMath::Cos(J*1.4+I)*2.2)+T*((J-3.5)*1.72);
				const FVector Q=SolLocal(L.X,L.Y);
				const double H=(1.65+.42*FMath::Sin(I*2.4+J*3.7))*(.68+.4*Eveil+.53*Essor+.64*Eclat);
				if (I%3==0)
				{
					for (int32 K=0; K<6; ++K)
					{
						const FVector F=Rayon(J+K*2.4);
						M.Feuille(Q-Haut*.32,Q+F*H*(.43+.14*(K%3))+Haut*H*(.42+.16*(K%4)),
							FVector(-F.Y,F.X,0)*.42,Haut*H*.34,K%2?Herbe:Jade);
					}
				}
				else
				{
					const FVector Bout=Q+Haut*H+T*.36;
					M.Tige(Q-Haut*.4,Bout,.14,.08,Herbe,3);
					M.Amande(Bout-Haut*H*.2,Bout+Haut*H*.33,.34,.27,J,I%3==1?Amarante:Or,4);
					for (int32 K=0; K<3; ++K)
					{
						const FVector F=Rayon(J*2.93+K*2.4);
						M.Feuille(Q+Haut*H*(.1+.16*K),Q+F*H*.6+Haut*H*(.28+.14*K),
							FVector(-F.Y,F.X,0)*.29,Haut*H*.28,K%2?Mais:Herbe);
					}
				}
			}
		}
		// Enrochement des rives, terre sombre et touffes claires à la rupture de pente.
		for (int32 I=0; I<14; ++I) for (int32 J=0; J<8; ++J)
		{
			const double A=I*.4488+J*.044;
			const double R=48+6*FMath::Sin(A*4)+3*FMath::Sin(I*2.3+J);
			const FVector D=Rayon(A), B=SolLocal(D.X*R,D.Y*R);
			const double H=1.2+.73*FMath::Sin(J*3.7+I);
			M.Amande(B-Haut*H*1.34,B+Haut*H*1.55-D*.48,H*1.6,H*1.2,A,J%3?Bronze:Tuf,5);
			if (J%3==0) M.Feuille(B,B+D*H*2+Haut*(H+Essor),FVector(-D.Y,D.X,0)*.68,Haut*1.7,Mais);
		}
		for (int32 I=0; I<14; ++I)
		{
			const double A=I*2.4;
			const FVector Pousse=SolLocal(-14+6*FMath::Cos(A),4.4*(I-7));
			for (int32 J=0; J<5; ++J)
			{
				const FVector D=Rayon(A+J*1.257);
				M.Feuille(Pousse-Haut*.26,Pousse+D*(2.5+.51*(J%3))+Haut*(1+J*.35+Eclat),
					FVector(-D.Y,D.X,0)*.58,Haut*2.1,J%3?Herbe:Mais);
			}
		}
	}
	else if (Code==TEXT("ANT"))
	{
		// Les palétuviers plient sous les nasses. Les teinturiers tendent
		// progressivement la pourpre et le safran au-dessus du chenal.
		const FColor Ecorce=Nuance(FColor(42,26,38),FColor(112,56,36));
		const FColor Cime=Nuance(FColor(20,29,38),FColor(43,110,76));
		const FColor Pourpre=Nuance(FColor(51,28,67),FColor(194,36,103));
		const FVector Nid(4,1,12+3*Eveil+4*Essor);
		FVector Attaches[6];
		for (int32 I=0; I<6; ++I)
		{
			const double A=(I+.5)*PI/3.+.09*FMath::Sin(I*5.);
			const FVector D=Rayon(A), T(-D.Y,D.X,0);
			const double R=16+4*(I%3);
			const double Decalage=I==2?6.:I==3?-8.:0.;
			const FVector P=SolLocal(4+D.X*R,1+D.Y*R+Decalage);
			const FVector Coude=P+Haut*(6+2*Eveil)+T*2;
			const FVector Fourche=Coude+Haut*(7+I%3*3+Essor*3)-D*3;
			Attaches[I]=Fourche;
			M.Tige(Coude,Fourche,1.7,1.1,Ecorce,6);
			for (int32 J=0; J<5; ++J)
			{
				const double Phase=I*3.74+J*2.31;
				const FVector F=Rayon(A+J*1.257+.39*FMath::Sin(Phase));
				const FVector Laterale(-F.Y,F.X,0);
				const double Portee=5.8+2.6*FMath::Cos(Phase)+.81*Essor;
				const FVector Epaule=Coude+F*(Portee*.49)+Laterale*FMath::Sin(Phase)-Haut*(.32+J*.65);
				const FVector Talon=Epaule+F*(Portee*.38)-Haut*(1.3+.42*(J%3));
				const FVector Pied=SolLocal(P.X+F.X*Portee,P.Y+F.Y*Portee);
				const double Diametre=.73+.18*FMath::Cos(J*2.2+I);
				M.Tige(Coude+Haut*(J%3),Epaule,Diametre*1.48,Diametre,Ecorce,5);
				M.Tige(Epaule,Talon,Diametre*1.06,Diametre*.73,Ecorce,5);
				M.Tige(Talon,Pied-Haut*1.18,Diametre*.84,Diametre*.41,Ecorce,5);
				M.Amande(Pied-Haut,Pied+F*1.1+Haut*1.3,1.35,1.4,A,Cime,5);
				for (int32 K : {-1,1})
				{
					const FVector Bifurque=Pied+Laterale*(K*(1.84+.67*FMath::Sin(Phase)))+F*(1.8+K*.8);
					const FVector Ancre=SolLocal(Bifurque.X,Bifurque.Y);
					const FVector Pli=Ancre+Haut*(1.14+.6*FMath::Cos(Phase+K))-F*1.33;
					M.Tige(Talon,Pli,.39,.24,Ecorce,4);
					M.Tige(Pli,Ancre-Haut*.65,.25,.17,Ecorce,3);
				}
			}
			for (int32 J=0; J<4; ++J)
			{
				const FVector F=Rayon(A+J*1.61);
				const FVector C=Fourche+F*(3.8+Eveil*1.5)+Haut*(2+J+Eclat*2);
				M.Tige(Fourche-Haut,C,.84,.24,Ecorce,4);
				M.Amande(C-Haut,C+Haut*(2.7+Eveil*2)+F,3.4+Essor,3.2,A+J,Cime,7);
				for (int32 K=0; K<3; ++K)
				{
					const FVector G=Rayon(A+J*1.61+K-.9);
					M.Feuille(C+Haut,C+G*(4.5+Essor)-Haut*(K+1),FVector(-G.Y,G.X,0)*1.2,Haut*2,K==1?Jade:Cime);
				}
			}
			const FVector Ancrage=Nid+Haut*5;
			M.Tenture(Fourche,Ancrage,Haut*.36,-Haut*1.1,Bronze);
			const FVector Nasse=(Fourche+Ancrage)*.5-Haut*1.1;
			const FVector Panier=Nasse-Haut*(4+I%3);
			M.Tige(Nasse,Panier,.105,.105,Bronze,3);
			M.Amande(Panier-3*Haut,Panier,1.4,1.28,A,Or);
			M.Tige(Panier-Haut*2.1,Panier-Haut*1.6,1.43,1.43,Jade,6);
		}
		for (int32 I=0; I<6; ++I)
		{
			if (I==2) continue; // pas de voile devant la ruche
			const FVector A=Attaches[I]-Haut*1.3, B=Attaches[(I+1)%6]-Haut*1.3;
			const FVector Bas=-Haut*(.4+Essor*2.6+Eclat*(2+I%2));
			const FVector Fleche=-Haut*(1.3+I%2)+Rayon(I*PI/3.)*2;
			M.Tenture(A,B,Bas,Fleche,I%3==0?Or:I%3==1?Pourpre:FColor(44,47,99),7);
			M.Tenture(A+Bas,B+Bas,-Haut*.27,Fleche,Or,7);
		}
		// L'entrée ouest demeure dégagée. Le platelage est inscrit dans le sol,
		// les petits fanaux et les herbiers occupent uniquement les deux berges.
		for (int32 I=0; I<41; ++I)
		{
			const double X=-59+1.42*I, Y=1+1.35*FMath::Sin(I*.21), L=2.16+.19*FMath::Sin(I*3.3);
			const FVector A=SolLocal(X,Y-L)+Haut*.11, B=SolLocal(X,Y+L)+Haut*.11;
			const FVector C=SolLocal(X+1.33,Y-L)+Haut*.11, D=SolLocal(X+1.33,Y+L)+Haut*.11;
			const FColor Bois=I%4?Bronze:Ecorce;
			M.Face(A,B,C,Bois); M.Face(C,B,D,Bois);
			if (I%8==5) for (int32 J : {-1,1})
			{
				const FVector O=SolLocal(X,Y+J*3.21);
				M.Tige(O-Haut*.7,O+Haut*1.73,.33,.25,Ecorce,5);
				M.Amande(O+Haut*1.52,O+Haut*2.57,.46,.46,I,Or);
				M.Tige(O+Haut*2.44,O+Haut*2.81,.64,.19,Encre,5);
			}
		}
		for (int32 I=0; I<13; ++I)
		{
			const double A=-2.81+I*.46;
			const FVector D=Rayon(A), T(-D.Y,D.X,0);
			for (int32 J=0; J<7; ++J)
			{
				const double V=I*2.37+J;
				const FVector R=D*(34+8*FMath::Cos(V*.61)+5*FMath::Sin(V*2.4))+T*((J-3)*1.72);
				const FVector P=SolLocal(R.X,R.Y);
				const double H=1.14+.46*Eveil+.93*Essor+.53*FMath::Sin(V);
				M.Amande(P-Haut,P+Haut*.86,1.47,1.36,A,J%2?Encre:Ecorce,4);
				for (int32 K=0; K<3; ++K)
				{
					const FVector G=Rayon(V+K*2.42);
					M.Feuille(P-Haut*.3,P+G*(1+K*.49)+Haut*H*(.7+.3*K),
						FVector(-G.Y,G.X,0)*.49,Haut*H*.83,K?Cime:Jade);
				}
			}
		}
		for (int32 J=-4; J<=4; ++J)
		{
			const FVector P=Nid+Haut*(J*1.16);
			const double R=5.6-J*J*.21;
			M.Tige(P,P+Haut*1.1,R,R-.4,J%2?Or:Jade,9);
		}
		for (int32 J=0; J<21; ++J)
		{
			const FVector P=Nid+Rayon(J*2.4)*(8+J%6)+Haut*(J%9-8);
			M.Amande(P,P+Haut*(.44+.43*Eclat),.29,.29,J,J%3?Jade:Or,4);
		}
	}
	else if (Code==TEXT("RES122"))
	{
		// Cezo, bouquets de gorgones, bourgeons de corail et herbiers.
		// Branches dissymétriques sur plusieurs plans de la faille.
		const FColor Corail=Nuance(FColor(70,45,79),FColor(244,103,75));
		const FColor Chair=Nuance(FColor(116,82,107),FColor(255,187,112));
		const FColor Eau=Nuance(FColor(29,44,61),FColor(35,133,159));
		const FVector Massifs[]={FVector(-23,-22,.52),FVector(12,-29,.88),FVector(-11,-23,1.02),
			FVector(15,17,1.34),FVector(-15,17,.63),FVector(9,31,.85),FVector(-28,5,.32)};
		for (int32 I=0; I<7; ++I)
		{
			const FVector SiteCorail=Massifs[I];
			const FVector P=SolLocal(SiteCorail.X,SiteCorail.Y);
			const double K=SiteCorail.Z*(.62+.21*Eveil+.2*Essor+.24*Eclat);
			const FVector D=Rayon(1.04+.13*I), T(-D.Y,D.X,0);
			const FVector Coude=P+(Haut*3.7+D*1.36)*K;
			const FVector Cime=Coude+(Haut*3.3-D*1.82)*K;
			M.Tige(P-Haut*2,Coude,1.64*K,.99*K,Corail,6);
			M.Tige(Coude,Cime,1.01*K,.71*K,Corail,5);
			for (int32 J=0; J<4; ++J)
			{
				const FVector A=J<2?Coude:Cime;
				const FVector Dir=J%2?D:-D;
				const FVector B=A+(Dir*(5.2-.68*J)+T*(J-1.6)+Haut*(.8+J*.4))*K;
				const FVector C=B+(Dir*.64+Haut*(2.3+.5*(J%3)+Eclat))*K;
				M.Tige(A,B,.82*K,.57*K,Corail,4);
				M.Tige(B,C,.58*K,.38*K,J%2?Corail:Chair,4);
				for (int32 L=-1; L<=1; ++L)
				{
					const FVector Bout=C+(D*L*1.7+T*FMath::Sin(double(I+L+J))+Haut*(1.6+.5*L+Eclat))*K;
					M.Tige(C,Bout,.38*K,.21*K,Chair,3);
					M.Amande(Bout-.3*K*Haut,Bout+Haut*(.61+Eclat*.82)*K,.54*K,.49*K,J+L,L?Chair:Jade,4);
				}
			}
			for (int32 J=0; J<5; ++J)
			{
				const FVector F=Rayon(J*2.4+I);
				const FVector S=SolLocal(P.X+F.X*3.2,P.Y+F.Y*3.2);
				M.Amande(S-Haut,S+Haut*(1.5+K*(J%3)),2.2,1.64,J,J%2?Eau:Encre,5);
				for (int32 L=0; L<2; ++L)
				{
					const FVector G=Rayon(J*2.4+I+L*.87);
					M.Feuille(S,S+G*(1.8+L)+Haut*(2+K*3-L),FVector(-G.Y,G.X,0)*.72,-F*2.1,L?Eau:Jade);
				}
			}
		}
	}
	else if (Code==TEXT("DON045"))
	{
		// Kobor. Les silhouettes des sapins s'effilochent autour du cercle de
		// pierres. La clairière à l'ouest laisse voir le Coffre du recensement.
		const FColor Sapin=Nuance(FColor(22,28,43),FColor(27,88,83));
		const FColor Givre=Nuance(FColor(61,66,99),FColor(183,216,219));
		const FColor Bois=Nuance(FColor(70,41,47),FColor(144,80,43));
		const FVector Arbres[]={FVector(-26,-23,18),FVector(-14,-27,25),FVector(7,-19,15),
			FVector(20,-32,23),FVector(31,-11,30),FVector(24,1,19),FVector(39,10,24),
			FVector(12,25,26),FVector(-4,28,16),FVector(-27,22,23),FVector(-21,14,12)};
		for (int32 I=0; I<11; ++I)
		{
			const FVector SiteArbre=Arbres[I];
			const FVector P=SolLocal(SiteArbre.X,SiteArbre.Y);
			const double H=SiteArbre.Z*(.7+.18*Eveil+.15*Essor);
			const FVector Axe=Haut*H+Rayon(I*2.42)*(2.1-1.6*Essor);
			M.Tige(P-Haut*1.6,P+Axe,.038*H,.18,Bois,5);
			for (int32 J=0; J<4; ++J)
			{
				const FVector C=P+Axe*(.39+.163*J);
				const double L=H*(.28-.046*J);
				for (int32 K=0; K<6; ++K)
				{
					const FVector D=Rayon(I*2.3+J*1.46+K*PI/3.);
					const FVector T(-D.Y,D.X,0);
					const FVector Bout=C+(D*(1+.17*FMath::Sin(double(K+I)))-Haut*(.58-.23*Eclat))*L;
					M.Feuille(C+Haut*L*.67,Bout,T*L*.64,D*L*.37,(K+J+I)%4==0?Givre:Sapin);
					if (K%2==0 && J<3)
						M.Feuille(C,Bout-T*L*.4-Haut*L*.34,T*L*.47,D*L*.31,Sapin);
				}
			}
			M.Amande(P+Axe*.86,P+Axe+Haut*1.54,1.13,1.32,I,Givre,5);
			for (int32 K=0; K<3; ++K)
			{
				const FVector R=Rayon(I+K*2.09)*2.4;
				const FVector S=SolLocal(P.X+R.X,P.Y+R.Y);
				M.Amande(S-Haut*.73,S+Haut*(.67+K*.5),1.8,1.36,I+K,K==0?Givre:Encre,5);
			}
		}
		for (int32 I=-3; I<=3; ++I)
		{
			const FVector D=Rayon(I*.72), T(-D.Y,D.X,0);
			const FVector S=SolLocal(D.X*13,D.Y*13);
			const FVector B=S+Haut*(3.8+Eveil+Essor*2+I%3)+D*(1.8-1.6*Essor);
			M.Tige(S-Haut,B,1.65,1.14,Encre,5);
			M.Tige(B,B+Haut*.47,1.3,1.21,Givre,5);
			M.Dalle(B-D*1.05-Haut*1.3,D*.11,T*.13,Haut*(.25+.86*Eclat),Or);
		}
		const FVector X(1,0,0), Y(0,1,0);
		const FVector Socle=SolLocal(-1,0);
		const FVector Coffre=Socle+Haut*(2+Essor*1.8);
		M.Tige(Socle-2*Haut,Coffre-Haut*1.3,4.4,3.7,Encre,8);
		M.Dalle(Coffre,X*1.55,Y*2.86,Haut*1.36,Bois);
		M.Dalle(Coffre+Haut*1.64,X*1.73,Y*3.08,Haut*.42,Or);
		for (int32 I=-1; I<=1; ++I)
			M.Dalle(Coffre+Y*(I*2.21),X*1.64,Y*.21,Haut*1.43,Encre);
		M.Amande(Coffre-X*1.74,Coffre-X*1.74+Haut*1.35,.46,.66,0,Or);
	}
	else if (Code==TEXT("RES345"))
	{
		// Les flancs de la forge s'ouvrent sur deux arcs de cuivre massifs.
		for (int32 I : {-1,1})
		{
			const FVector Pied=SolLocal(-7,18*I);
			const FVector CentreRoue=Pied+Haut*(7+6*Essor+4*Eclat);
			M.Tige(Pied-Haut*4,CentreRoue,2.4,1.15,Encre,8);
			const auto Cercle=[&](double A) {return FVector(.22*I*FMath::Sin(A),FMath::Sin(A),FMath::Cos(A));};
			for (int32 J=0; J<20; ++J)
			{
				const double A=J*PI/10.+Essor;
				const FVector D=Cercle(A), E=Cercle(A+PI/10.);
				const double R=4+Eveil*2+Eclat*2;
				M.Tige(CentreRoue+D*R,CentreRoue+E*R,.50,.50,J%2 ? Bronze:Or,5);
				if (J%2==0) M.Tige(CentreRoue,CentreRoue+D*R,.29,.13,Feu,4);
			}
			M.Tige(CentreRoue-FVector(1.8,0,0),CentreRoue+FVector(1.8,0,0),1.45,1.45,Or,10);
		}
		for (int32 I=0; I<46; ++I)
		{
			const double X=FMath::Sin(I*5.72)*11+I%4, Y=FMath::Cos(I*2.53)*24;
			const FVector P=SolLocal(X,Y);
			const double Taille=1.6+(I%7)*.26;
			M.Tige(P-3*Haut,P+Haut*(1+I%5+Eveil*3),Taille,Taille*.78,I%3 ? Encre:Bronze,6);
		}
		// Orgues de basalte et filons de cuivre, hors du couloir des sauts.
		for (int32 I=-4; I<=4; ++I)
		{
			const FVector P=SolLocal(3.6*I,-3.6*I);
			const FVector Q=P+Haut*(6+(5-FMath::Abs(I))*(1+Eveil+Essor*2)+3*(I%2));
			M.Tige(P-3*Haut,Q,2.6,2.2,Encre,6);
			M.Tige(Q,Q+Haut*(.3+Eclat*1.8),2.22,2.18,Or,6);
			M.Tige(Q+Haut*(.3+Eclat*1.8),Q+Haut*(3+Eclat*(4+I%3)),2.16,1.9,Bronze,6);
		}
	}
	else if (Code==TEXT("RES212"))
	{
		const int32 DebutUsine=M.Points.Num();
		// Gramir : la roue tombée, le moulin des contremaîtres et le beffroi
		// du vent. Le chantier s'étend à l'est du passage des sept sauts.
		const FVector X(1,0,0), Y(0,1,0);
		const FColor Fonte=Nuance(FColor(43,35,47),FColor(51,62,71));
		const FColor Oxyde=Nuance(FColor(84,39,35),FColor(167,70,33));
		const FColor Toile=Nuance(FColor(96,67,62),FColor(225,178,104));
		const FColor Pierre=Nuance(FColor(77,61,66),FColor(163,135,100));
		const FColor Vert=Nuance(FColor(48,51,58),FColor(44,119,113));

		// Les pales sont des châssis en bois. À la panne les lattes de toile
		// se ramassent sur la nervure, les deux dernières pendent.
		const auto Rotor=[&](FVector Moyeu,FVector Avant,double R,int32 Bras,double Phase,bool bRompue) {
			const FVector Travers(-Avant.Y,Avant.X,0);
			M.Tige(Moyeu-Avant*2,Moyeu+Avant*.84,1.16,.88,Fonte,8);
			M.Tige(Moyeu+Avant*.8,Moyeu+Avant*1.44,.99,.44,Or,8);
			for (int32 J=0; J<Bras; ++J)
			{
				const double A=Phase+J*2.*PI/Bras;
				const FVector D=Haut*FMath::Cos(A)+Travers*FMath::Sin(A);
				const FVector T=Travers*FMath::Cos(A)-Haut*FMath::Sin(A);
				const double L=R*(bRompue && J%2==0 ? .27+.12*J : 1.);
				const double W=(.072+.091*Eveil+.061*Essor+.034*Eclat)*L;
				M.Tige(Moyeu,Moyeu+D*L,.35,.15,Fonte,5);
				const auto Lisiere=[&](int32 K){
					const double U=K/7.;
					const double Chute=(1.-Eveil*.84)*(K>5?K-5:0)*.31;
					const double Largeur=W*(.46+.57*U)*(bRompue && K==6 ? .23 : 1.);
					return Moyeu+D*(L*(.24+.74*U))+T*Largeur+Avant*(.26+.32*U)-Haut*Chute;
				};
				for (int32 K=0; K<7; ++K)
				{
					const FVector A0=Moyeu+D*(L*(.24+.74*K/7.)), B0=A0+D*(L*.74/7.);
					const FVector A1=Lisiere(K), B1=Lisiere(K+1);
					M.Panneau(A0,A1,B1,B0,K==5?Or:J%3==0?Oxyde:Toile);
					M.Tige(A0,A1,.078,.054,Bronze,3);
					if (K%2==0) M.Tige(A1,B1,.081,.07,Fonte,3);
				}
			}
		};

		// À gauche, le fût s'est ouvert. Le train d'engrenages est couché
		// sur le ballast, à côté des éclats de sa couronne maçonnée.
		const FVector Ruine=SolLocal(-3,-26);
		M.Tige(Ruine-Haut*2,Ruine+Haut*2.8,5.9,4.88,Pierre,10);
		for (int32 J=0; J<13; ++J)
		{
			const double A=-2.41+J*.414;
			const FVector D=Rayon(A), T(-D.Y,D.X,0);
			const double H=1.8+4.2*(1.+FMath::Cos(A))+.83*FMath::Sin(A*7)+Essor*2;
			const FVector P=Ruine+D*4.1+Haut*2.44;
			M.Dalle(P+Haut*(H*.5),D*.73,T*.89,Haut*(H*.5),J%4?Pierre:Bronze);
			M.Dalle(P+Haut*H,D*.91,T*.94,Haut*.24,Fonte);
		}
		const FVector Epave=SolLocal(-9,-31)+Haut*2.41;
		const FVector U(.38,0,.925), V(0,1,0);
		M.Roue(Epave,U,V,4.37,Oxyde,Or);
		M.Tige(Epave,Epave+FVector(-3,0,1.23),.88,.52,Fonte,8);
		const FVector Brisure=Ruine+Haut*(8+Eveil*3.4)+Y*2;
		M.Tige(Ruine,Brisure,1.39,.57,Bronze,7);
		Rotor(Brisure-X*1.4,-X,6.3,4,.84,true);

		// La halle basse et ses chaudières protègent le pied du moulin actif.
		const FVector Halle=SolLocal(6,-6);
		const double H=5.8+Eveil*1.9;
		M.Dalle(Halle+Haut*(H*.5-1),X*5.5,Y*7.2,Haut*(H*.5+1),Pierre);
		for (int32 J=-2; J<=2; ++J)
		{
			const FVector P=Halle-X*5.57+Y*(J*2.69);
			M.Dalle(P+Haut*(H*.53),X*.14,Y*.89,Haut*(J==0?H*.5:H*.28),Encre);
			if (J!=0) for (int32 K : {-1,1})
				M.Dalle(P-X*.17+Y*(K*.31)+Haut*(H*.53),X*.09,Y*.2,Haut*(H*.25),K>0?Or:Vert);
			M.Dalle(P+Y*1.19+Haut*(H*.5),X*.39,Y*.15,Haut*(H*.5),Bronze);
		}
		for (int32 Signe : {-1,1})
			M.Dalle(Halle+Haut*(H+1.2)+X*(Signe*3.1),X*3.3-Haut*(1.33*Signe),Y*7.8,Haut*.31,Fonte);
		for (int32 J=0; J<2; ++J)
		{
			const FVector P=Halle+FVector(1+J*3,-7.6,0);
			const FVector Q=P+Haut*(10+4*J+2*Essor);
			M.Tige(P-Haut,Q,1.84,1.02,Oxyde,8);
			for (int32 K=0; K<3; ++K)
				M.Tige(Q-Haut*(1.24*K),Q-Haut*(1.24*K-.38),1.32,1.32,Fonte,8);
		}
		const FVector Pied=SolLocal(10,2);
		const double Sommet=13.+5*Eveil+4*Essor+4*Eclat;
		const FVector Axe=Pied+Haut*Sommet;
		M.Tige(Pied-Haut*1.67,Axe,5.2,2.65,Pierre,12);
		M.Tige(Axe,Axe+Haut*3.42,4.2,.82,Vert,12);
		M.Tige(Axe+Haut*3.4,Axe+Haut*6.17,.56,.11,Or,6);
		for (int32 K=0; K<3; ++K)
		{
			const FVector P=Pied+Haut*(Sommet*(.43+.23*K));
			const double R=4.9-.55*K;
			M.Tige(P,P+Haut*.57,R,R+.08,Fonte,12);
			for (int32 J=0; J<9; ++J)
			{
				const FVector D=Rayon(J*2.*PI/9.);
				M.Tige(P+D*(R-.97)-Haut*2,P+D*R,.23,.142,Bronze,4);
			}
		}
		const FVector Vent=Rayon(PI-.21);
		M.Tige(Axe-Vent*3,Axe+Vent*6,1.46,.8,Fonte,8);
		M.Roue(Axe+Vent*4.54,FVector(-Vent.Y,Vent.X,0),Haut,3.12,Oxyde,Or);
		Rotor(Axe+Vent*5.86,Vent,8.6+2.6*Eveil+3.9*Eclat,4,.62+.12*Essor,false);

		// À l'est, la tour de pompage se redresse sur quatre fermes en croix.
		const FVector BaseTour=SolLocal(19,29);
		const double HauteurTour=10+6*Eveil+6*Essor+9*Eclat;
		const FVector Tete=BaseTour+Haut*HauteurTour+Y*(4-3*Essor);
		for (int32 J=0; J<4; ++J)
		{
			const FVector D=Rayon(.49+J*PI*.5), T(-D.Y,D.X,0);
			const FVector P=SolLocal(BaseTour.X+D.X*5.4,BaseTour.Y+D.Y*5.4);
			const FVector Q=Tete+D*1.76;
			M.Tige(P-Haut*1.2,Q,.66,.31,Fonte,5);
			M.Tige(P-Haut*2,P+Haut*2.7,1.67,1.24,Pierre,6);
			for (int32 K=0; K<4; ++K)
			{
				const double A=K*.25, B=(K+1)*.25;
				const FVector L=BaseTour+T*5.4, R=Tete+T*1.76;
				M.Tige(P+(Q-P)*A,L+(R-L)*B,.17,.13,Oxyde,4);
				M.Tige(P+(Q-P)*B,L+(R-L)*A,.17,.13,Oxyde,4);
			}
		}
		M.Tige(Tete-Haut*1.4,Tete,3.33,3.57,Fonte,8);
		M.Tige(Tete,Tete+3*Haut,2.45,2.21,Oxyde,8);
		M.Tige(Tete+3*Haut,Tete+5*Haut,3.1,.74,Vert,8);
		const FVector Direction=Rayon(PI+.57);
		const FVector Arbre=Tete+Haut*1.68;
		M.Tige(Arbre-Direction*5,Arbre+Direction*4.6,.48,.49,Fonte);
		Rotor(Arbre+Direction*4.5,Direction,4.8+Eveil+Eclat*3.1,7,.1,false);
		M.Tenture(Tete-Haut*1.3,Axe-Haut*3.4,Haut*.14,-Haut*3.4,Encre,9);
		const double Retrait=FMath::Clamp(-double(Zone.Niveau)/7.,0.,1.);
		M.Ensabler(DebutUsine,Retrait);
		M.VouteVivante(Zone,Retrait);
		M.PortAerien(Zone,FMath::Clamp(double(Zone.Niveau)/7.,0.,1.));
	}
	else if (Code==TEXT("ANT120"))
	{
		// La source de Maulu se referme en aiguilles de glace ou éclot sous la garde du Cercle des Racines.
		const FColor Cristal=Nuance(FColor(109,199,244),FColor(69,160,65));
		for (int32 I=0; I<10; ++I)
		{
			const FVector D=Rayon(I*PI/5.);
			const FVector P=SolLocal(D.X*15,D.Y*15);
			// Corolle de quartz. Chaque pétale se dédouble autour de son arête.
			const FVector Cote(-D.Y,D.X,0);
			for (int32 K=0;K<5;++K)
			{
				const double Longueur=3.1+(I*7+K*3)%9;
				const FVector A=P+D*(2+K)+Cote*(K-2);
				const FVector T=A+D*(Longueur*(.31+.83*Essor))+Haut*(Longueur+3*Eclat);
				const FVector Milieu=(A+T)*.5;
				M.Tige(A-4*Haut,Milieu,1.34,1.56,K%2 ? Cristal:Jade,5);
				M.Tige(Milieu,T,1.56,.035,Nuance(FColor(129,210,255),K%2?Or:FColor(149,209,72)),5);
			}
			const FVector B=P+Haut*(10+Eveil*4+I%2*4)+D*(Essor*14-7);
			M.Tige(P-3*Haut,B,2.7,1.3,Cristal,4);
			M.Tige(B,B+Haut*(5+Eclat*8)+D*(Essor*10-5),1.34,.05,Nuance(FColor(211,235,248),Or),4);
		}
	}
	else if (Code==TEXT("RES079"))
	{
		// Teoco : les deux moitiés d'une porte à degrés retrouvent leur clef.
		for (int32 I : {-1,1})
		{
			const FVector P=SolLocal(0,I*12);
			const FVector B=P+Haut*(9+5*Eveil+6*Essor);
			for (int32 J=0;J<6;++J)
			{
				const FVector L=P+Haut*J*.89;
				M.Tige(L-Haut*1.5,L+Haut*.91,7.2-J*.63,7.1-J*.63,J==4 ? Jade:Bronze,4);
				const FVector Milieu=FMath::Lerp(P,B,.33+J*.115);
				M.Tige(Milieu,Milieu+Haut*.34,3.95,3.95,J%2 ? Bronze:Or,4);
			}
			for (int32 K=0;K<6;++K)
			{
				const FVector A=SolLocal(7*K-16,I*(19+5*K));
				const FVector T=A+Haut*(5+13*Essor+I*3+K%3*2);
				M.Tige(A-Haut*4,T,2.9,2.13,Encre,4);
				M.Tige(T,T+Haut*1.7,3.2,2.52,Bronze,4);
				M.Tige(T+Haut*1.7,T+Haut*2.1,2.6,2.6,Jade,4);
				M.Tige(T+Haut*2.1,T+Haut*(2.35+4*Eclat),2.55,.15,Or,4);
			}
			M.Tige(P-3*Haut,B,3.9,2.5,Encre,4);
			for (int32 J=0; J<4; ++J)
			{
				const FVector A=B+FVector(0,-I*J*(1+2*Eclat),J*2);
				M.Tige(A,A+Haut*2,3.4,3.6,J==2?Or:Bronze,4);
			}
			M.Tige(B,B+Haut*(10+Essor*6),1.5,.06,Jade,4);
		}
	}
	else if (Code==TEXT("RES227"))
	{
		const int32 DebutFlotte=M.Points.Num();
		// Balo. Le vent a vidé le bassin. Les couples de la première nef
		// restent à nu, la seconde est sur tins, la troisième porte les filets.
		const FColor Poix=Nuance(FColor(34,27,40),FColor(49,42,52));
		const FColor Coque=Nuance(FColor(89,44,35),FColor(156,75,42));
		const FColor Chanvre=Nuance(FColor(128,91,65),FColor(235,190,109));
		const FColor Indigo=Nuance(FColor(49,46,69),FColor(24,82,115));
		const FColor Safran=Nuance(FColor(124,56,42),FColor(231,120,40));
		const FVector Sites[]={FVector(-5,-24,-.55),FVector(-6,1,.53),FVector(15,17,-.28)};
		for (int32 I=0; I<3; ++I)
		{
			const bool bEpave=I==0, bNavire=I==2;
			const FVector P=SolLocal(Sites[I].X,Sites[I].Y);
			const FVector Long=Rayon(PI*.5+Sites[I].Z), Bord(-Long.Y,Long.X,0);
			const double L=bNavire?14.:bEpave?10.3:9.;
			const double Large=bNavire?4.72:bEpave?3.8:3.37;
			const double H=bNavire?6.1:bEpave?3.6:4.45;
			const double Gite=bEpave? .61:bNavire?-.13*(1.-Essor):.053;
			const FVector Z=Haut*FMath::Cos(Gite)+Bord*FMath::Sin(Gite);
			const FVector Y=Bord*FMath::Cos(Gite)-Haut*FMath::Sin(Gite);
			const FVector Quille=P-Haut*(bEpave?2.4:1.41-.64*Eveil);
			const auto Couple=[&](double U,double V,double Signe){
				const double Evasement=.065+.96*FMath::Pow(FMath::Max(0.,1.-U*U),.68);
				return Quille+Long*(L*U*(.78+.22*V))+Y*(Signe*Large*Evasement*(.18+.82*FMath::Sin(V*PI*.49)))
					+Z*(H*(V+.36*U*U+.095*U*U*U));
			};
			for (int32 K=0; K<12; ++K)
			{
				const double U=K/6.-1., V=(K+1)/6.-1.;
				for (int32 Signe : {-1,1})
				{
					const FVector A=Couple(U,1,Signe), B=Couple(V,1,Signe);
					const FVector Talon=Couple(U,.53,Signe);
					M.Tige(Couple(U,0,Signe),Talon,.26,.21,Poix,4);
					M.Tige(Talon,A+Z*(bEpave? .44+.44*(K%4):.32),.24,.15,Bronze,4);
					if (!bEpave || K%3==0 || K>9) M.Tige(A,B,.19,.19,bNavire?Or:Bronze,4);
					for (int32 J=0; J<4; ++J)
					{
						if (bEpave && J>0 && (K*3+J+Signe)%5<3) continue;
						const double Bas=J*.25, HautBord=Bas+.245;
						const FColor Ton=J==3?Indigo:J==0?Poix:(J+K)%4?Coque:Bronze;
						M.Panneau(Couple(U,Bas,Signe),Couple(V,Bas,Signe),Couple(V,HautBord,Signe),Couple(U,HautBord,Signe),Ton);
					}
					if (K%3==1)
					{
						const FVector Ber=Talon+Bord*(Signe*1.7);
						M.Tige(SolLocal(Ber.X,Ber.Y)-Haut,Talon,.46,.28,Poix,4);
					}
				}
				if (!bEpave) M.Panneau(Couple(U,.96,-1),Couple(V,.96,-1),Couple(V,.96,1),Couple(U,.96,1),K%3?Bronze:Coque);
			}
			const FVector Pont=Quille+Z*H;
			const FVector Proue=Couple(1,1,1);
			M.Tige(Proue-Long*2.21-Z,Proue+Long*4.5+Z*1.35,.5,.14,Bronze,5);
			if (bEpave)
			{
				// Mât arraché, cordage noyé et haillon pris sur la dernière vergue.
				const FVector Bris=Pont+Z*(5+Eveil)+Long*2.6;
				const FVector Chute=SolLocal(Proue.X+5,Proue.Y+2)+Haut*.76;
				M.Tige(Quille,Bris,.75,.46,Poix,7);
				M.Tige(Bris,Chute,.48,.26,Bronze);
				M.Tenture(Bris,Chute,-Z*1.6,Y*1.36,Safran,7);
				for (int32 J=0; J<7; ++J)
				{
					const FVector R=Bris+(Chute-Bris)*(J/7.)-Z*1.6+Y*(1.36*4.*J*(7-J)/49.);
					M.Feuille(R,R+Y*.69-Haut*(1.2+.65*(J%3)),Long*.64,Y*.21,Chanvre);
				}
				continue;
			}
			const FVector Abri=Pont-Long*(.56*L);
			M.Dalle(Abri+Z*1.31,Long*2.34,Y*2.38,Z*1.61,Poix);
			M.Dalle(Abri+Z*3.05,Long*3.17,Y*2.74,Z*.24,Coque);
			for (int32 J=-2; J<=2; ++J)
				M.Dalle(Abri+Z*1.64+Y*2.418+Long*(J*.83),Long*.28,Y*.11,Z*.58,J%2?Or:Indigo);
			if (!bNavire)
			{
				// La grue de radoub : flèche en porte-à-faux et palan à rayons.
				const FVector Pivot=Pont+Long*1.8, Tete=Pivot+Haut*(7+Eveil*2+Essor*3.9);
				const FVector Fleche=Tete+Long*6.72+Haut*(1.6+Eclat*3.)+Y*2.;
				M.Tige(Quille+Long*1.8,Tete+Haut*1.15,.75,.53,Poix,7);
				M.Tige(Tete-Long*3,Fleche,.56,.21,Coque,5);
				M.Tige(Tete-Haut*4.21,Fleche-Long*2,.32,.23,Bronze,4);
				M.Roue(Pivot+Haut*2.91+Y*.87,Long,Z,2.4,Poix,Or);
				M.Tenture(Tete+Haut,Fleche,Haut*.16,-Haut*.38,Chanvre);
				M.Tenture(Tete,Abri+Haut*3.36,Y*2.8,-Haut*1.51,Safran,7);
				const FVector Charge=Fleche-Haut*(4.32+Essor*2.6);
				M.Tige(Fleche,Charge,.12,.12,Poix,4);
				M.Dalle(Charge-Haut*1.02,Long*1.18,Bord*.85,Haut,Coque);
				for (int32 S : {-1,1}) M.Dalle(Charge-Haut+Long*(S*.88),Long*.09,Bord*.91,Haut*1.08,Poix);
				continue;
			}
			// Grande nef : deux mâts de hauteurs différentes. Les lés se gonflent
			// entre les vergues et se replient contre le mât aux niveaux bas.
			for (int32 J=0; J<2; ++J)
			{
				const double Taille=(J==0?1.:.65);
				const FVector Pied=Pont+Long*(J==0?-2.3:6.9);
				const double HMat=(13+5*Eveil+5*Essor+5*Eclat)*Taille;
				const FVector Tete=Pied+Z*HMat;
				M.Tige(Pied-Z*H,Tete+Z*1.8,.59,.19,Poix,7);
				M.Tige(Tete-Z*1.66,Tete-Z*.64,.77,1.4,Or,8);
				M.Tenture(Tete+Z*1.44,Tete-Long*(6*Taille)+Z*.35,-Z*1.12,Y*1.23,J?Or:Safran,7);
				for (int32 K : {-1,1}) M.Tige(Tete,Couple(J? .61:-.38,1,K),.1,.076,Chanvre,3);
				const FVector Vergue=(Long*.83+Y*(J? .94:-.42)).GetSafeNormal();
				for (int32 K=0; K<(J?2:3); ++K)
				{
					const double Pas=HMat/(J?2.66:3.6);
					const FVector CentreVoile=Pied+Z*(HMat-2.1-K*Pas);
					const double Largeur=(4.6+1.53*K)*Taille;
					M.Tige(CentreVoile-Vergue*Largeur,CentreVoile+Vergue*Largeur,.18,.18,Bronze,4);
					const auto Toile=[&](double U,double V){
						const double Gonfle=(.23+.35*Eveil+.31*Essor+.11*Eclat);
						return CentreVoile+Vergue*(U*Largeur*(.96-.14*V))
							-Z*(V*Pas*Gonfle*(.91-.16*U*U))
							+Y*(Gonfle*Pas*.37*FMath::Sin(V*PI)*(1-.63*U*U));
					};
					for (int32 Fuseau=0; Fuseau<6; ++Fuseau) for (int32 N=0; N<4; ++N)
					{
						const double A=Fuseau/3.-1., B=(Fuseau+1)/3.-1., C=N*.25, D=C+.25;
						const FColor Ton=N==3?Or:(Fuseau==2||Fuseau==3)&&K==1?Safran:Indigo;
						M.Panneau(Toile(A,C),Toile(B,C),Toile(B,D),Toile(A,D),Ton);
					}
				}
			}
		}
		const double Retrait=FMath::Clamp(-double(Zone.Niveau)/7.,0.,1.);
		M.Ensabler(DebutFlotte,Retrait);
		M.ArchesGlace(Zone,Retrait);
		M.FonderieSolaire(Zone,FMath::Clamp(double(Zone.Niveau)/7.,0.,1.));
	}
	else return;

	// Les touffes et le ballast suivent les lignes de niveau. Générateur
	// réinitialisé à chaque reconstruction pour ne pas faire sauter le semis.
	if (Code==TEXT("RES212") || Code==TEXT("RES227") || Code==TEXT("ANT120") || Code==TEXT("RES079"))
	{
		const bool bSteppe=Code==TEXT("RES212"), bDunes=Code==TEXT("RES227"), bSource=Code==TEXT("ANT120");
		FRandomStream Semis(bSteppe?212:bDunes?227:bSource?120:79);
		const FColor Base=bSteppe ? Nuance(FColor(71,33,37),FColor(54,97,73)) :
			bSource ? Nuance(FColor(72,110,152),FColor(129,63,49)) :
			bDunes ? Nuance(FColor(100,49,46),FColor(188,94,43)) : Nuance(Encre,FColor(75,93,110));
		const FColor Pointe=bSource?Nuance(FColor(179,229,253),FColor(167,205,46)):
			Nuance(FColor(126,77,57),FColor(242,193,78));
		for (int32 I=0;I<34;++I)
		{
			const double Angle=I*2.39996;
			const double R=Semis.FRandRange(17,68);
			const FVector CentreIlot=Rayon(Angle)*R;
			const double Taille=Semis.FRandRange(.5,1.8);
			for (int32 J=0;J<6;++J)
			{
				const FVector F=CentreIlot+Rayon(J*2.39+Angle)*(J*Taille);
				const FVector P=SolLocal(F.X,F.Y);
				const double K=Taille*(1.-.12*J);
				const FVector Vent=Rayon(Angle+.3*J);
				if (!bSteppe || J==0)
				{
					const double Ht=K*(bDunes?2.25:1.6);
					M.Amande(P-Haut*Ht,P+Haut*Ht+Vent*K,K*1.85,K*.86,Angle,J%3?Base:Encre);
				}
				if (bSteppe || J%2==0)
				{
					for (int32 L=0; L<3; ++L)
					{
						const FVector D=Rayon(Angle+L*2.09);
						const FVector Bout=P+Haut*K*(.8+Essor+L*.25)+D*K*.62+FVector(.52*K,0,0);
						M.Feuille(P-Haut*.25,Bout,FVector(-D.Y,D.X,0)*K*.27,Haut*K*.4,L==0 ? Pointe:Base);
					}
				}
			}
		}
		if (bSteppe || bDunes)
		{
			// Piste commune aux trois chantiers : bandes continues, deux ornières,
			// accotements en déblai et signalisation visible depuis l'entrée.
			const FColor Sillon=bSteppe?FColor(62,44,39):FColor(111,54,36);
			const FColor SolClair=bSteppe?Nuance(FColor(153,126,86),FColor(182,132,74)):
				Nuance(FColor(132,195,213),FColor(136,62,29));
			const auto Trace=[&](double Y){
				return bSteppe ? -9.8+1.71*FMath::Sin(.14*Y)+.84*FMath::Cos(.26*Y)
					: -18.1+2.4*FMath::Sin(.141*Y)+.96*FMath::Cos(.21*Y);
			};
			const auto Piste=[&](double Y,double L) {
				return SolLocal(Trace(Y)+L,Y)+Haut*.129;
			};
			for (int32 I=0; I<89; ++I)
			{
				const double Y=I-44.;
				const double Bandes[]={-2.45,-1.26,-.93,.93,1.26,2.45};
				for (int32 J=0; J<5; ++J)
				{
					const FColor Ton=(J%2)?Sillon:SolClair;
					const FVector A=Piste(Y,Bandes[J]), B=Piste(Y+1,Bandes[J]);
					const FVector C=Piste(Y,Bandes[J+1]), D=Piste(Y+1,Bandes[J+1]);
					M.Face(A,B,C,Ton); M.Face(B,D,C,Ton);
				}
				if (I%3==1)
				{
					const double Cote=I%2?1.:-1.;
					const FVector P=Piste(Y,Cote*(2.84+1.33*FMath::Sin(.37*I)*FMath::Sin(.37*I)));
					M.Bloc(P-Haut*.17,.39+.29*FMath::Cos(I*2.4),I*.8,I%2?Base:Bronze);
				}
				if (I%13==3)
				{
					const FVector P=Piste(Y,-3.08), B=P+Haut*(2.9+Essor*1.14);
					M.Tige(P-Haut,B,.21,.12,Encre,5);
					M.Tenture(B,B+FVector(.42,2.48,-.78),-Haut*.85,FVector(-.65,.16,-.34),I%2?Jade:Or);
					M.Amande(B,B+Haut*.71,.28,.28,I,Pointe,5);
				}
			}
			// Éclats de charpente, tôles et courroies, groupés autour des
			// assises. On garde toute la largeur de la voie et les appuis.
			for (int32 I=0; I<6; ++I)
			{
				const double Y=-33.+I*12.7;
				const double X=Trace(Y)+6.4+1.9*FMath::Sin(I*2.4);
				for (int32 J=0; J<9; ++J)
				{
					const FVector D=Rayon(J*2.4+I*.64), T(-D.Y,D.X,0);
					const double L=.71+J*.31;
					const FVector P=SolLocal(X+D.X*L,Y+D.Y*L);
					if (J%3==0) M.Bloc(P,.68+.36*FMath::Cos(J*3.+I),I*.53+J,Base);
					else M.Dalle(P+Haut*.2,D*(.51+.13*J)+Haut*(.1+.27*(J%2)),T*.21,Haut*.16,J%2?Bronze:Encre);
				}
			}
		}
	}

	// Trois itinéraires de sept sauts. Les appuis suivent le relief animé.
	// Les parois ornementales restent traversables pour préserver la circulation.
	if (Code==TEXT("RES212") || Code==TEXT("RES079") || Code==TEXT("RES345"))
	{
		const bool bMoulin=Code==TEXT("RES212"), bTemple=Code==TEXT("RES079");
		double DernierSol=0.;
		for (int32 I=0; I<7; ++I)
		{
			const double X=bTemple ? -11.5+I*3.9 : bMoulin ? -19.+4.*FMath::Sin(I*.74) : 26.-I*1.6;
			const double Y=bTemple ? 2.*FMath::Sin(I*.81) : -13.+I*4.25;
			const FVector Pied=SolLocal(X,Y);
			const double Z=I==0 ? Pied.Z+1.22 : FMath::Max(Pied.Z+.48,DernierSol+1.62);
			DernierSol=Z;
			const FVector P(X,Y,Z);
			const double RayonPlateau=I==6?1.85:1.47;
			const FVector L(RayonPlateau,0,0), V(0,RayonPlateau,0);
			const FColor Pierre=bTemple ? FColor(109,93,77) : bMoulin ? FColor(121,71,39) : FColor(51,61,84);
			const FColor Etain=Nuance(FColor(149,81,45),FColor(236,183,84));
			if (bMoulin)
			{
				// Planches sciées à la main et boulons aux quatre angles.
				for (int32 J=-3;J<=3;++J)
				{
					const FVector A=P+V*(J*2./7.)-Haut*.195;
					M.Dalle(A,L*(1.+.026*FMath::Sin(I+3.0*J)),V*.14,Haut*.195,J%2?Pierre:Bronze);
					if (FMath::Abs(J)==3) for (int32 K : {-1,1})
					{
						const FVector Coin=A+L*(K*.87);
						M.Tige(Coin,Coin+Haut*.217,.055,.072,Etain,6);
					}
				}
			}
			else M.Dalle(P-Haut*.195,L,V,Haut*.195,Pierre);
			M.Dalle(P-Haut*.26,L*1.015,V*1.015,Haut*.034,Etain);
			M.Tige(Pied-Haut*1.6,P-Haut*.36,bMoulin?.33:1.17,bMoulin?.3:1.44,Encre,bTemple?4:6);
			if (bMoulin) for (double S : {-1.,1.})
				M.Tige(P-Haut*1.69,P-Haut*.39+V*S,.145,.123,Bronze,4);
			// Un palier de plus allume une nouvelle étoile, dans l'ordre de la montée.
			const double Ouverture=FMath::SmoothStep(double(I),double(I+1),double(FMath::Abs(Zone.Niveau)));
			const FColor Filet=FMath::Lerp(FLinearColor::FromSRGBColor(Etain),
				FLinearColor::FromSRGBColor(Zone.Niveau<0 ? Feu:Jade),float(Ouverture)).ToFColor(true);
			for (int32 J=0; J<10; ++J)
			{
				const double A=J*PI/5.;
				const FVector R=Rayon(A);
				const FVector Bout=P+R*(.61+.59*Ouverture);
				M.Tige(P+R*.34,Bout,.062,.027,Filet,4);
				M.Tige(Bout,P+Rayon(A+PI/5.)*(.61+.59*Ouverture),.026,.026,Etain,4);
			}
			const FName Cle(*FString::Printf(TEXT("MzMarche_%d"),I));
			UBoxComponent* Appui=nullptr;
			if (bPremier)
			{
				Appui=NewObject<UBoxComponent>(&Zone);
				Appui->ComponentTags.Add(Cle);
				Appui->SetMobility(EComponentMobility::Movable);
				Appui->SetupAttachment(Sol);
				Appui->SetCanEverAffectNavigation(false);
				Appui->InitBoxExtent(FVector(RayonPlateau*100.,RayonPlateau*100.,19.5));
				Appui->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
				Appui->SetCollisionResponseToAllChannels(ECR_Ignore);
				Appui->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
				Appui->RegisterComponent();
			}
			else for (USceneComponent* C : Sol->GetAttachChildren())
				if (C && C->ComponentHasTag(Cle)) { Appui=CastChecked<UBoxComponent>(C); break; }
			if (Appui) Appui->SetRelativeLocation((M.Origine+P-Haut*.195)*100.);
		}
	}

	// Un composant séparé évite de recréer la section de terrain et permet
	// la disparition à distance sans couper le sol de la zone.
	static const FName Marque(TEXT("MzSilhouette"));
	UProceduralMeshComponent* Decor=nullptr;
	if (bPremier)
	{
		Decor=NewObject<UProceduralMeshComponent>(&Zone);
		Decor->ComponentTags.Add(Marque);
		Decor->SetupAttachment(Sol);
		Decor->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Decor->SetCanEverAffectNavigation(false);
		Decor->SetCastShadow(true);
		Decor->SetCullDistance(65000.f);
		UMaterialInterface* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/M_Gravure.M_Gravure"));
		if (!Mat) Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/M_MzCouleur.M_MzCouleur"));
		Decor->SetMaterial(0,Mat ? Mat : Sol->GetMaterial(0));
		Decor->CreateMeshSection(0,M.Points,M.Indices,M.Normales,TArray<FVector2D>(),M.Couleurs,TArray<FProcMeshTangent>(),false);
		Decor->RegisterComponent();
	}
	else for (USceneComponent* Enfant : Sol->GetAttachChildren())
	{
		if (!Enfant || !Enfant->ComponentHasTag(Marque)) continue;
		Decor=CastChecked<UProceduralMeshComponent>(Enfant);
		Decor->UpdateMeshSection(0,M.Points,M.Normales,TArray<FVector2D>(),M.Couleurs,TArray<FProcMeshTangent>());
		break;
	}
}
}
