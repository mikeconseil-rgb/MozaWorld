#include "MzSilhouettes.h"
#include "MzZone.h"
#include "ProceduralMeshComponent.h"
#include "Components/BoxComponent.h"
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
};

void Dessiner(AMzZone& Zone, UProceduralMeshComponent* Sol, bool bPremier)
{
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

	if (Code==TEXT("DON"))
	{
		// Le Puits des Neuf Édits. Les sanctuaires en encorbellement émergent
		// des flancs du cratère. Le dernier, à revers céladon, domine le défilé.
		const FColor Tuile=Nuance(FColor(63,34,53),FColor(38,114,106));
		const FColor Laque=Nuance(FColor(126,41,40),FColor(203,56,26));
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
			M.Dalle(B+Haut*.98,D*(5.7*L),T*(6.7*L),Haut*.23,Jade);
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
			M.Dalle(B+Haut*(5.7*L),D*.43,T*(2.4*L),Haut*(2.1*L),I==8?Jade:Bronze);
			for (int32 J=-1; J<=1; ++J)
				M.Dalle(B+Haut*(5.7*L)+T*(J*1.1*L)-D*.52,D*.16,T*.18,Haut*(1.4-.36*FMath::Abs(J)),Or);

			const FVector Jet=B-D*8+T*2;
			for (int32 J=0; J<3; ++J)
			{
				const FVector Sommet=Jet-D*(2+J)+T*(J-1)*2+Haut*(1+Eveil*2+Essor*(I%4+1)+Eclat*(16-4*J));
				M.Tige(Jet-Haut*(H+6),Sommet,1.1,.27,J==1?Soufre:Feu,4);
				M.Amande(Sommet+Haut*.71,Sommet+Haut*(1.7+Eclat*J),.4,.34,A,Soufre,4);
			}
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
		// Les plus gros blocs se détachent des crêtes ; les petits dessinent
		// des langues de débris plus larges au pied de la pente.
		for (int32 I=0; I<14; ++I) for (int32 J=0; J<21; ++J)
		{
			const double U=J/20., Phase=I*3.71+J*2.32;
			const double A=-2.76+I*.423+.061*FMath::Cos(Phase*.34)+(.04+.1*U)*FMath::Sin(Phase);
			const double R=95-54*U+3.3*FMath::Sin(Phase*1.94);
			const FVector D=Rayon(A), P=SolLocal(D.X*R,D.Y*R);
			const double Taille=(.61+3.63*(1-U))*(.81+.3*FMath::Cos(Phase))*(J%4==2 ? .51:1.);
			M.Bloc(P,Taille,A+.41*FMath::Sin(Phase),J%6==0?Bronze:J%2?Scorie:Encre);
			if (J%3==0)
			{
				const FVector E=Rayon(A+.051);
				const FVector C=SolLocal(E.X*R,E.Y*R);
				M.Bloc(C,Taille*.48,A+1.89,J%2?TufGris:Scorie);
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
		const FVector Massifs[]={FVector(-23,-22,.52),FVector(12,-29,.88),FVector(-6,-13,1.02),
			FVector(14,4,1.34),FVector(-15,17,.63),FVector(9,31,.85),FVector(-28,5,.32)};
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
		// Gramir : les girouettes de la steppe, à trois longues pales.
		for (int32 I=-1; I<=1; ++I)
		{
			const FVector P=SolLocal(I<0 ? 7. : I>0 ? 19. : -1., I<0 ? -26. : I>0 ? 19. : 0.);
			// Socle de moulin à galeries, couvert d'ardoises.
			M.Tige(P-Haut*2,P+Haut*4,4.4,3.1,Nuance(Bronze,FColor(177,121,69)),9);
			for (int32 J=0;J<3;++J)
				M.Tige(P+Haut*(4.+J),P+Haut*(5.1+J),4.4-.81*J,3.1-.81*J,J==2?Or:Encre,9);
			for (int32 J=0;J<14;++J)
			{
				const FVector D=Rayon(J*PI/7.);
				M.Tige(P+D*3.3+Haut*3.3,P+D*4.8+Haut*4.1,.18,.11,Bronze);
			}
			const FVector Q=P+Haut*(14+4*Eveil+6*Essor-4*FMath::Abs(I)+2.7*I);
			M.Tige(P-2*Haut,Q,1.2,.58,Bronze);
			M.Tige(Q-FVector(2,0,0),Q+FVector(2,0,0),1.1,1.1,Or,8);
			for (int32 J=0; J<3; ++J)
			{
				const double A=I*.6+J*2.*PI/3.+Essor*.9;
				const FVector D(0,FMath::Sin(A),FMath::Cos(A));
				const FVector B=Q-FVector(1.4,0,0);
				const double Longueur=4+3*Eveil+Eclat*3;
				const FVector Cote(0,D.Z,-D.Y);
				M.Tige(B,B+D*Longueur,.28,.18,Encre,6);
				for (int32 K=1;K<=8;++K)
				{
					const FVector L=B+D*(Longueur*(.20+.1*K));
					const FVector R=L+Cote*(.44+K*.21+Eclat*.75)-D*.65;
					M.Tige(L,R,.10,.056,K==8?Or:Bronze,4);
					const FVector V=D*(Longueur*.102);
					const FColor Toile=K==7 ? Or : J==0?Nuance(Bronze,FColor(237,169,88)):Jade;
					M.Face(L,R,R-V,Toile); M.Face(L,R-V,L-V,Toile);
					M.Face(L,R-V,R,Toile); M.Face(L,L-V,R-V,Toile);
				}
			}
		}
	}
	else if (Code==TEXT("ANT120"))
	{
		// La source de Maulu se referme en aiguilles de glace ou s'ouvre en brasier.
		const FColor Cristal=Nuance(FColor(109,199,244),FColor(248,75,19));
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
				M.Tige(Milieu,T,1.56,.035,Nuance(FColor(129,210,255),K%2?Or:Feu),5);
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
		// Balo : voiles de collecte, la toile se déploie entre les mâts.
		const FColor Voile=Nuance(FColor(91,53,49),FColor(227,156,71));
		for (int32 I=-1; I<=1; ++I)
		{
			const FVector P=SolLocal(I<0 ? 6. : I>0 ? 11. : -4., I<0 ? -20. : I>0 ? 17. : 2.);
			// Le sable recouvre les quilles des trois nefs de Balo.
			for (int32 J=0; J<5; ++J)
			{
				const FVector L=P+Haut*(J*.72);
				M.Tige(L-Haut*2,L+Haut*.75,2+J*.58,2.6+J*.58,J==4 ? Or : Encre,8);
			}
			const FVector B=P+Haut*(13+6*Eveil+Essor*7-4*I*I-2*I);
			M.Tige(P-2*Haut,B+Haut*1.3,.66,.3,Encre);
			M.Tige(B,B+Haut*2,.72,.06,Or);
			const FVector Bas=P+Haut*4;
			for (int32 K=0; K<15; ++K)
			{
				const double T=K/15.;
				const auto Bord=[&](double U) {
					return FMath::Lerp(Bas,B,U)+FVector((-4+3*I)*FMath::Sin(PI*U),-2-(10+5*Essor-I*2)*FMath::Sin(PI*.93*U),2*U);
				};
				const FVector A=FMath::Lerp(Bas,B,T), C=FMath::Lerp(Bas,B,T+1./15.);
				const FVector D=Bord(T), E=Bord(T+1./15.);
				const FColor Teinte=(K==2 || K==12) ? Or : Nuance(FColor(74,49,65),FColor(24,95,124));
				M.Face(A,D,E,Teinte); M.Face(A,E,C,Teinte);
				M.Face(A,E,D,Teinte); M.Face(A,C,E,Teinte);
				M.Tige(D,E,.12,.12,Or,4);
				if (K%3==1) M.Tige(A,D,.10,.07,Bronze,4);
			}
			for (int32 Signe : {-1,1})
				M.Tige(B,SolLocal(P.X+8*Signe,P.Y+6*Signe),.10,.085,Bronze,4);
			const FVector Pointe=Bas+FVector(-3,4+9*Essor,1+Eclat*5);
			const FVector Pli=(B+Pointe+Bas)/3.+FVector(-1-2*Eclat,0,0);
			for (const FVector& V : {B,Bas,Pointe})
			{
				const FVector W=V==B?Bas:V==Bas?Pointe:B;
				M.Face(V,W,Pli,Voile); M.Face(W,V,Pli,Voile);
				M.Tige(V,W,.12,.12,Or,4);
			}
		}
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
		const FColor Pointe=bSource?Nuance(FColor(179,229,253),FColor(252,137,49)):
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
			// La piste serpente le long des machines. Des fanions suivent
			// le vent dominant et marquent le chemin vers les hauteurs.
			for (int32 I=0; I<45; ++I)
			{
				const double Y=I*2.-44., X=-9.+5*FMath::Sin(.115*Y+.6);
				const FVector P=SolLocal(X,Y);
				M.Amande(P-Haut*.62,P+Haut*.24,2.4,1.65,.35*FMath::Cos(Y*.08),I%3?Base:Bronze);
				if (I%5==1)
				{
					const FVector A=SolLocal(X+2.8,Y);
					const FVector B=A+Haut*(2.6+Essor*1.4);
					M.Tige(A-Haut,B,.14,.085,Encre);
					M.Tenture(B,B+FVector(.75,2.25,-.65),-Haut*.64,FVector(.25,.12,-.22),I%2?Jade:Or);
					M.Tige(B,B+Haut*.38,.16,.035,Or,5);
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
		UMaterialInterface* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MozaPilote/M_MzCouleur.M_MzCouleur"));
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
