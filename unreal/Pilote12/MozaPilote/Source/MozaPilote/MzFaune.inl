// Sculptures de la faune du Lutrin. Les volumes et leurs accessoires sont
// exprimés en mètres dans le repère des pieds, avec le regard vers -Y.
static void Faune(FAtelier& Corps, FAtelier (&Membres)[2], const FString& Peuple, FVector Pied)
{
	FAtelier* M=&Corps;
	const FColor Encre(24,19,36), Or(236,161,68), Ivoire(255,230,166), Cuivre(157,73,47);
	const FVector X(1,0,0), Y(0,1,0), Z(0,0,1);
	auto P=[&](double A,double B,double C){return Pied+FVector(A,B,C);};
	// Trois anneaux décalés pour une silhouette bombée et des ombres franches.
	auto Volume=[&](FVector O,double Rx,double Ry,double Rz,FColor Ton)
	{
		auto Bord=[&](int32 I,int32 J){
			const double A=(I+.5*(J!=0))*PI/4.;
			const double K=J==0?1.:.71;
			return O+FVector(K*Rx*FMath::Cos(A),K*Ry*FMath::Sin(A),J*.72*Rz);
		};
		for(int32 I=0;I<8;++I)
		{
			const FVector A=Bord(I,0), B=Bord(I+1,0);
			const FVector C=Bord(I,1), D=Bord(I+1,1);
			const FVector E=Bord(I,-1), F=Bord(I+1,-1);
			M->Face(A,C,B,Ton); M->Face(B,C,D,Ton); M->Face(C,O+Z*Rz,D,Ton);
			M->Face(A,B,E,Ton); M->Face(B,F,E,Ton); M->Face(E,F,O-Z*Rz,Ton);
		}
	};
	auto Oeil=[&](FVector O,double R,FColor Iris){
		Volume(O,R,.62*R,.82*R,Encre);
		Volume(O-Y*(.48*R),.55*R,.28*R,.58*R,Iris);
	};
	if(Peuple==TEXT("Feu"))
	{
		// Phénix de Sainte-Orme, rémiges d'émail et cloche de sauvetage.
		const FColor Sang(128,24,41), Feu(237,65,26);
		Volume(P(0,0,3.2),.73,1.31,.8,Sang);
		M->Tige(P(0,-.65,3.1),P(0,-1.24,3.99),.63,.34,Feu,8);
		Volume(P(0,-1.32,4.1),.43,.58,.44,Feu);
		M->Tige(P(0,-1.69,4.08),P(0,-2.23,3.94),.23,.085,Or);
		M->Tige(P(0,-2.2,3.97),P(0,-2.19,3.71),.095,.012,Or);
		for(int32 I=-2;I<=2;++I)
		{
			M->Feuille(P(.16*I,.59,3.3),P(.61*I,3.95-.23*I*I,.55+.32*I*I),X*.33,Z*.29,I==0?Or:Feu);
			M->Feuille(P(.1*I,-1.34,4.36),P(.28*I,-.59,5.35-.17*I*I),X*.15,-Y*.18,I==0?Or:Sang);
		}
		for(double S:{-1.,1.})
		{
			Oeil(P(.307*S,-1.62,4.19),.13,Ivoire);
			M=&Membres[S>0?1:0];
			const FVector Coude=P(1.46*S,-.61,4.14);
			M->Tige(P(.25*S,0,3.23),Coude,.52,.32,Sang);
			for(int32 J=0;J<10;++J)
			{
				const double T=J/9.;
				const FVector Base=P(S*(.44+1.23*T),.33-.98*T,3.28+.91*T);
				const FVector Bout=P(S*(1.02+3.02*T),2.18-3.16*T,2.87+2.89*T);
				M->Feuille(Base,Bout,FVector(.25*S,.38,-.22),-Y*.31,J%3?Feu:Or);
				M->Feuille(Base-Y*.12,Base+(Bout-Base)*.61-Y*.18,FVector(.18*S,.26,-.14),-Y*.26,J%2?Sang:Cuivre);
			}
			M=&Corps;
			M->Tige(P(.42*S,-.26,2.96),P(.31*S,.14,2.11),.14,.088,Cuivre);
			for(int32 J=-1;J<=1;++J)
				M->Tige(P(.31*S,.14,2.11),P(.31*S+.14*J,-.23,1.94),.062,.012,Or);
		}
		M->Tige(P(0,-1.31,2.62),P(0,-1.27,3.39),.31,.117,Or,8);
		Volume(P(0,-1.31,2.59),.1,.1,.13,Cuivre);
	}
	else if(Peuple==TEXT("Glace"))
	{
		// Ours de convoi, garrot haut, mufle bas, harnais de feutre et fanaux.
		const FColor Neige(236,238,218), Bleu(56,54,110), Ombre(151,183,201);
		Volume(P(0,.53,2.29),1.37,2.16,1.34,Neige);
		Volume(P(0,-.95,2.68),1.36,1.52,1.42,Neige);
		M->Tige(P(0,-1.66,2.84),P(0,-2.39,2.65),1.16,.81,Bleu,10);
		Volume(P(0,-2.61,2.65),.95,1.02,.92,Neige);
		Volume(P(0,-3.32,2.38),.58,.74,.4,Ombre);
		Volume(P(0,-3.93,2.51),.37,.22,.21,Encre);
		for(double S:{-1.,1.})
		{
			Volume(P(.64*S,-2.26,3.34),.28,.22,.32,Neige);
			Volume(P(.64*S,-2.41,3.37),.15,.09,.17,Bleu);
			Oeil(P(.52*S,-3.34,2.83),.121,Or);
			for(double T:{-1.,1.})
			{
				const double D=T*1.42+.22*S*T;
				Volume(P(.89*S,D,1.91),.68,.86,1.31,Neige);
				M->Tige(P(.93*S,D+.17,1.52),P(.97*S,D,.33),.56,.39,Ombre,8);
				Volume(P(.97*S,D-.19,.32),.51,.78,.34,Neige);
				for(int32 J=-2;J<=2;++J)
					M->Tige(P(.97*S+J*.15,D-.74,.31),P(.97*S+J*.16,D-1+.038*J*J,.08),.093,.012,Encre);
			}
			for(int32 I=0;I<5;++I)
				M->Feuille(P(S*.83,-1.66,3.51-.31*I),P(S*1.68,-.44,3.1-.41*I),Z*.31,-Y*.22,I%2?Ombre:Neige);
			M=&Membres[S>0?1:0];
			M->Tige(P(S*.96,-1.88,2.71),P(S*1.52,-1.94,1.83),.089,.064,Bleu);
			Volume(P(S*1.52,-1.94,1.67),.2,.2,.29,Or);
			M->Tige(P(S*1.52,-1.94,1.89),P(S*1.52,-1.94,2.04),.27,.088,Cuivre);
			M=&Corps;
		}
	}
	else if(Peuple==TEXT("Eau"))
	{
		// Crabe aux vannes. Les pinces, l'une massive et l'autre fine,
		// encadrent la roue de cuivre vert sur la carapace.
		const FColor Patine(36,158,146), Mer(28,62,86), Corail(206,75,48);
		Volume(P(0,.12,1.89),2.21,1.61,.98,Patine);
		Volume(P(0,-.16,1.49),1.95,1.58,.51,Mer);
		M->Roue(P(0,.16,2.92),X,Y,1.06,Cuivre,Or);
		M->Tige(P(0,.16,2.49),P(0,.16,3.12),.21,.15,Cuivre);
		for(double S:{-1.,1.})
		{
			M->Tige(P(S*.51,-1.11,2),P(S*.68,-1.44,2.95),.18,.11,Mer);
			Oeil(P(S*.68,-1.44,2.95),.26,Ivoire);
			for(int32 J=-1;J<=1;++J)
			{
				const FVector Genou=P(S*(3.2-.36*J*J),1.62*J+.46,2.25-.26*J*J);
				M->Tige(P(S*1.24,.76*J,1.51),Genou,.35,.24,Mer);
				M->Tige(Genou,P(S*(4.01-.65*J*J),2.36*J+.57,0),.28,.048,Patine);
				Volume(Genou,.3,.32,.29,Cuivre);
			}
			M=&Membres[S>0?1:0];
			const double H=S>0?3.67:3.16;
			M->Tige(P(S*1.33,-.81,1.68),P(S*2.89,-1.35,2.1),.32,.35,Mer);
			M->Tige(P(S*2.89,-1.35,2.1),P(S*2.76,-2.14,H),.36,.52,Corail);
			Volume(P(S*2.76,-2.14,H),S>0?.92:.73,.7,.74,Corail);
			for(double K:{-1.,1.})
			{
				const FVector Art=P(S*(2.42+.74*K),-2.36,H+1.04-.18*K);
				M->Tige(P(S*(2.78+.39*K),-2.22,H+.18),Art,.36,.24,Corail);
				M->Tige(Art,P(S*(1.91+.25*K),-2.63,H+1.54+.13*K),.25,.019,Ivoire);
			}
			M=&Corps;
		}
	}
	else if(Peuple==TEXT("Vent"))
	{
		// Fée des caps, ailes de toile nervurées comme une coque de canot.
		const FColor Nuit(60,41,97), Lilas(177,151,240), Ciel(121,216,213);
		M->Tige(P(0,0,2.16),P(0,0,3.27),.29,.52,Nuit,8);
		Volume(P(0,-.08,3.83),.59,.53,.67,Nuit);
		Volume(P(0,-.32,3.81),.46,.33,.47,Ivoire);
		for(int32 I=0;I<9;++I)
		{
			const double A=I*2.*PI/9.;
			const FVector R(FMath::Cos(A),FMath::Sin(A),0);
			M->Feuille(P(0,0,2.67)+R*.26,P(0,.53,1.21-.36*R.Y)+R*1.2,FVector(-R.Y,R.X,0)*.43,R*.27,I%2?Lilas:Nuit);
		}
		for(double S:{-1.,1.})
		{
			Oeil(P(S*.196,-.59,3.86),.095,Ciel);
			M->Feuille(P(.26*S,0,4.16),P(.68*S,.31,5.17),X*.13,-Y*.11,Or);
			M->Tige(P(.21*S,.1,2.31),P(.25*S,.43,.81+.25*S),.18,.081,Nuit);
			M->Tige(P(.25*S,.43,.81+.25*S),P(.23*S,.21,.5+.25*S),.095,.036,Or);
			M->Tige(P(.38*S,0,3.17),P(.88*S,-.25,2.66),.19,.116,Lilas);
			M->Tige(P(.88*S,-.25,2.66),P(1.31*S,-.64,2.81+.21*S),.117,.069,Ivoire);
			Volume(P(1.35*S,-.68,2.81+.21*S),.13,.14,.12,Or);
			M=&Membres[S>0?1:0];
			for(double H:{-1.,1.})
			{
				const FVector Racine=P(.17*S,.24,3.13);
				const FVector Bout=P((3.55+.48*H)*S,1.18,3.34+2.42*H);
				const FVector Bord(.44*S,0,-.77*H);
				const FVector Milieu=Racine+(Bout-Racine)*.42-Y*.32;
				M->Feuille(Racine,Bout,Bord,-Y*.32,H>0?Lilas:Ciel);
				M->Tige(Racine,Milieu,.072,.053,Or);
				M->Tige(Milieu,Bout,.053,.017,Or);
				for(double K:{-1.,1.})
					M->Tige(Milieu,Milieu+K*Bord+Y*.147,.046,.023,Nuit);
			}
			M=&Corps;
		}
	}
	else if(Peuple==TEXT("Pierre"))
	{
		// Ogre arpenteur. La massue est une borne de schiste rayée au laiton.
		const FColor Roc(135,103,97), Ardoise(65,54,75), Pourpre(131,39,72);
		Volume(P(0,0,2.74),1.51,1.25,1.64,Roc);
		Volume(P(0,.18,3.71),1.94,.94,.93,Ardoise);
		M->Tige(P(0,0,1.43),P(0,0,2.41),1.39,1.52,Pourpre,10);
		M->Tige(P(0,0,2.33),P(0,0,2.57),1.53,1.53,Ardoise,10);
		M->Dalle(P(0,-1.48,2.43),X*.33,Y*.096,Z*.23,Or);
		Volume(P(0,-.57,4.59),.79,.77,.87,Roc);
		Volume(P(0,-1.03,4.26),.69,.48,.41,Roc);
		Volume(P(0,-1.34,4.56),.26,.22,.19,Cuivre);
		for(double S:{-1.,1.})
		{
			Oeil(P(S*.31,-1.23,4.77),.125,Or);
			M->Tige(P(S*.11,-1.31,4.88),P(S*.62,-1,5.05),.109,.136,Ardoise);
			M->Tige(P(S*.46,-1.34,4.12),P(S*.54,-1.55,4.52),.12,.016,Ivoire);
			M->Tige(P(.81*S,0,1.85),P(.99*S,.18*S,.32),.62,.39,Roc);
			Volume(P(S,-.21+.18*S,.32),.57,.86,.35,Ardoise);
			M=&Membres[S>0?1:0];
			const FVector Main=P(S*2.31,-1.22,2.43+.68*S);
			M->Tige(P(S*1.41,0,3.81),P(S*2.28,-.13,2.85),.63,.42,Roc);
			M->Tige(P(S*2.28,-.13,2.85),Main,.45,.34,Ardoise);
			Volume(Main,.49,.46,.51,Roc);
			for(int32 I=-1;I<=1;++I)
				Volume(Main+FVector(.034*I,-.36,.22*I),.31,.16,.14,Roc);
			M=&Corps;
		}
		M=&Membres[1];
		M->Tige(P(2.11,-1.22,2.31),P(2.82,-1.22,5.22),.147,.18,Cuivre);
		M->Dalle(P(2.8,-1.22,5.11),X*.61-Z*.146,Y*.55,Z*.82+X*.2,Ardoise);
		for(int32 I=-2;I<=2;++I)
			M->Dalle(P(2.8+.061*I,-1.79,5.11+.25*I),X*(I%2?.24:.41)-Z*.074,Y*.035,Z*.034,Or);
	}
	else if(Peuple==TEXT("Sève"))
	{
		// Ent fruitier. Greffes ligaturées et fruits de mémoire sous les ramures.
		const FColor Bois(83,52,51), Mousse(49,107,76), Tilleul(167,186,67), Fruit(253,30,26);
		M->Tige(P(0,.11,1.11),P(0,0,3.87),.66,1.01,Bois,9);
		for(double S:{-1.,1.})
		{
			const FVector Talon=P(S*.86,.32*S,.48);
			M->Tige(P(S*.33,.1,1.82),Talon,.46,.31,Bois);
			for(int32 J=-2;J<=2;++J)
			{
				const double A=J*1.16;
				M->Tige(Talon,P(S*.86+FMath::Sin(A),.32*S-FMath::Cos(A),.04),.21,.053,Bois);
			}
			Oeil(P(.39*S,-.94,3.31),.28,FColor(255,160,12));
			M->Tige(P(.12*S,-.93,3.49),P(1.05*S,-.68,3.82),.144,.056,Mousse);
			M=&Membres[S>0?1:0];
			M->Tige(P(.52*S,0,3.48),P(2.38*S,-.29,2.44),.45,.24,Bois);
			M->Tige(P(2.38*S,-.29,2.44),P(3.62*S,-.94,3.22),.26,.19,Bois);
			M->Tige(P(2.95*S,-.59,2.79),P(3.22*S,-.74,2.97),.261,.246,Ivoire);
			for(int32 J=-1;J<=1;++J)
				M->Tige(P(3.62*S,-.94,3.22),P((4.15+.26*J)*S,-.62+.24*J,4.12-.39*J),.113,.023,Bois);
			M=&Corps;
		}
		for(int32 I=-3;I<=3;++I)
		{
			const FVector Bout=P(.82*I,.42*FMath::Sin(2.*I),5.81-.076*I*I);
			M->Tige(P(0,0,3.33),Bout,.34,.146,Bois);
			Volume(Bout,.97,.98,.7,I%2?Mousse:Tilleul);
			for(int32 J=-2;J<=2;++J)
				M->Feuille(Bout,Bout+FVector(.56*J,-1.11,.61-.29*J*J),X*.32,Z*.25,J%2?Mousse:Tilleul);
			M->Tige(Bout-Y*.68,Bout-Y*.83-Z*.83,.034,.022,Bois);
			Volume(Bout-Y*.83-Z*.88,.31,.32,.4,Fruit);
		}
	}
}
