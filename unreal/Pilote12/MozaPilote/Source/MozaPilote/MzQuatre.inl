// Inclus dans MzSilhouettes::Dessiner. Les quatre ouvrages évoluent par
// translation, déploiement et changement de teinte, jamais par retrait de faces.
{
	const FVector EstQ(1,0,0), NordQ(0,1,0);
	const double VieQ=(Eveil+Essor+Eclat)/3.;
	const FColor OsQ=Nuance(FColor(108,95,91),FColor(249,219,157));
	const FColor NuitQ(23,29,38);
	const auto PierreQ=[&](FVector P,double X,double Y,double Z,FColor Ton)
	{
		M.Dalle(P,EstQ*X,NordQ*Y,Haut*Z,Ton);
	};
	// Nervure de section carrée dressée sur la façade, dans le plan YZ.
	const auto TraverseQ=[&](FVector A,FVector B,double Profondeur,double Ep,FColor Ton)
	{
		const FVector U=(B-A).GetSafeNormal();
		M.Dalle((A+B)*.5,EstQ*Profondeur,(B-A)*.51,FVector::CrossProduct(EstQ,U)*Ep,Ton);
	};

	if (Code==TEXT("RES122"))
	{
		// Récif de Cezo, conteur B. La loggia de la pesée est prise entre
		// deux bancs de corail. À marée basse la balance se remet d'aplomb.
		const FColor Verre=Nuance(FColor(27,43,62),FColor(29,131,172));
		const FColor Brique=Nuance(FColor(73,46,51),FColor(193,80,52));
		const FColor Marbre=Nuance(FColor(69,66,82),FColor(232,196,160));
		// Le récif est fendu. Deux sondes centrales peuvent tomber dans la même faille.
		double Crete=0.;
		for(int X=-2;X<=10;X+=2) for(int Y=-24;Y<=24;Y+=2)
			Crete=FMath::Max(Crete,SolLocal(X,Y).Z);
		const FVector Quai(5,0,Crete+1.5);
		const double H=4.3+3.7*Eveil+4*Essor+2*Eclat;
		// Deux rangées de piliers scellés séparément jusque dans la faille.
		for (int32 I=-3; I<=3; ++I)
		{
			const FVector P=Quai+NordQ*(I*8.);
			for (int32 J : {-1,1})
			{
				const FVector A=P+EstQ*(J*3.4);
				const FVector SolA=SolLocal(A.X,A.Y);
				M.Tige(SolA-Haut*6,A+Haut*.36,1.46,.96,Encre,7);
				M.Tige(A,A+Haut*H,.74,.49,Marbre,8);
				for (double T : {.08,.82,.94})
					PierreQ(A+Haut*(T*H),.88,.88,.21,T>.9?Or:Brique);
			}
			if (I==3) continue;
			const FVector B=P+NordQ*4;
			PierreQ(B,4.38,4.01,.51,Brique);
			PierreQ(B+Haut*.53,4.64,4.01,.12,Marbre);
			// Arc brisé bicolore, double moulure et clef en verre de lagune.
			const FVector Front=B-EstQ*3.4+Haut*H;
			for (int32 S : {-1,1})
			{
				auto Arc=[&](double T) {
					return Front+NordQ*(S*4.*(1.-T*T))+Haut*(T*(2.6+VieQ*2.3));
				};
				for (int32 J=0; J<6; ++J)
				{
					const FVector L=Arc(J/6.), R=Arc((J+1)/6.);
					TraverseQ(L,R,.66,.52,J%2?Marbre:Brique);
					TraverseQ(L-EstQ*.69,R-EstQ*.69,.10,.086,Or);
				}
			}
			const FVector Cle=Front+Haut*(2.6+VieQ*2.3);
			M.Amande(Cle-Haut*1.16,Cle+Haut*1.21,.96,.77,0,Verre);
			PierreQ(Cle+Haut*.78,1.03,4.04,.43,Marbre);
			// Voiles affaissées puis tendues le long des portiques.
			M.Tenture(Cle-NordQ*4+Haut*1.24,B-NordQ*4+EstQ*4+Haut*(H+1.84+VieQ*2),
				NordQ*8,Haut*(-2.8+VieQ*2.2),I%2?Verre:OsQ,6);
			for (int32 J=-1; J<=1; ++J)
			{
				const FVector F=Cle+NordQ*(2.26*J)-EstQ*1.09;
				M.Tige(F+Haut*.81,F-Haut*(.58+.5*(J==0)),.065,.063,Bronze,4);
				M.Amande(F-Haut*(1.21+.5*(J==0)),F-Haut*(.42+.5*(J==0)),.29,.36,0,J?Jade:Feu);
			}
		}
		// Portique de levage en avant de la halle. Les deux plateaux restent
		// horizontaux, même lorsque le fléau penche sous la charge.
		const FVector Mat=Quai-EstQ*6.6;
		const FVector Pivot=Mat+Haut*(9+VieQ*19);
		M.Tige(SolLocal(Mat.X,0)-Haut*4,Pivot+Haut*2.4,1.42,.65,NuitQ,8);
		M.Tige(Pivot+Haut*2,Pivot+Haut*5,.9,.07,Or,8);
		const FVector O=Pivot-EstQ*1.38;
		M.Tige(O-EstQ,Pivot+EstQ,1.58,1.58,Or,12);
		const FVector Bras=NordQ*(8+VieQ*6)+Haut*(4.3*(1.-Essor));
		TraverseQ(O-Bras,O+Bras,.48,.36,Or);
		for (int32 S : {-1,1})
		{
			const FVector A=O+Bras*S, B=A-Haut*(3.2+VieQ*3.6);
			for (int32 J=0; J<4; ++J)
				M.Tige(A,B+Rayon(PI*.5*J)*2.6,.079,.079,OsQ,4);
			M.Tige(B-Haut*1.24,B,.73,2.82,Bronze,10);
			M.Tige(B,B+Haut*.23,2.84,2.88,Or,10);
			for (int32 J=-2; J<=2; ++J)
				M.Amande(B+NordQ*(.72*J),B+NordQ*J+Haut*(1.54-.36*FMath::Abs(J)),.77,.58,J,S<0?Feu:Verre);
		}
	}

	if (Code==TEXT("DON045"))
	{
		// Kobor, conteur A. La loge du recensement est bâtie derrière le
		// Coffre. Deux pans de peaux noircies se séparent sur le registre.
		const FColor Bois=Nuance(FColor(50,32,34),FColor(197,117,62));
		const FColor Neige=Nuance(FColor(78,93,110),FColor(213,236,244));
		const FColor Ardoise=Nuance(FColor(29,29,43),FColor(69,126,158));
		const FVector Loge=SolLocal(15,0);
		for (int32 I=-1; I<=1; ++I)
		{
			const double R=I==0?7.9:4.55;
			const double H=I==0?8.8+VieQ*13.:5.8+VieQ*(8.+I*3.);
			const FVector Base=Loge+NordQ*(12.5*I)+EstQ*(I?3.:0.);
			const FVector Front=Base-EstQ*4.7;
			const FVector Pignon=Front+Haut*H;
			const FVector Sommet=Pignon+Haut*(R*(.56+1.08*Essor)+1.5*Eclat);
			PierreQ(Base+Haut*(H*.5-3.),4.5,R,H*.5+3.,Bois);
			// Madriers imbriqués et pans chargés de neige.
			for (int32 J=0; J<12; ++J)
			{
				const FVector A=Front+Haut*((J+.5)*H/12.);
				M.Tige(A-NordQ*(R+.45),A+NordQ*(R+.45),H*.046,H*.046,J%3?Bois:Bronze,6);
			}
			for (int32 S : {-1,1})
			{
				const FVector Pied=Front+NordQ*(S*(R-.48));
				M.Tige(SolLocal(Pied.X,Pied.Y)-Haut*4,Pied+Haut*(H+.78),.79,.58,NuitQ,6);
				const FVector Bord=Pignon+NordQ*(S*(R+1.34))-Haut*.7;
				TraverseQ(Bord+EstQ*4,Sommet+EstQ*4,6.2,.56,Ardoise);
				TraverseQ(Bord+EstQ*4+Haut*.62,Sommet+EstQ*4+Haut*.62,6.28,.21,Neige);
				TraverseQ(Bord-EstQ*2.27,Sommet-EstQ*2.27,.16,.19,Bois);
				for (int32 J=0; J<8; ++J)
				{
					const double T=(J+.5)/8.;
					const FVector P=Bord+(Sommet-Bord)*T-EstQ*2.22;
					M.Tige(P,P-Haut*(.49+.93*(J%3)+1.1*(1.-Eveil)),.22,.018,Neige,4);
					// Tympan de planches sous les chevrons.
					const FVector Q=P+EstQ*1.28;
					M.Tige(Q,Q-Haut*((Sommet.Z-Bord.Z)*T+.6),.081*R,.081*R,Bois,4);
				}
				const FVector F=Front+NordQ*(S*.57*R)-EstQ*1.18;
				PierreQ(F+Haut*(H*.65),.25,R*.18,H*.16,NuitQ);
				for (int32 J=-1; J<=1; ++J)
					PierreQ(F-EstQ*.27+NordQ*(R*.128*J)+Haut*(H*.65),.093,.22,H*.14,OsQ);
			}
			// Épis croisés au faîte des trois pignons.
			for (int32 S : {-1,1})
				TraverseQ(Sommet-EstQ*2.31-NordQ*S-Haut,Sommet-EstQ*2.31+NordQ*S*2.4+Haut*2.7,.24,.24,OsQ);
		}
		const FVector Seuil=Loge-EstQ*6.34;
		const double H=6.+10*VieQ;
		PierreQ(Seuil+Haut*(.5*H),.49,3.92,.5*H,Encre);
		for (int32 S : {-1,1})
		{
			const FVector A=Seuil+NordQ*(3.76*S)-EstQ*.71;
			const FVector B=A+NordQ*(S*(8.1*Essor-3.76))-EstQ*(.4+4.*FMath::Sin(PI*Essor));
			M.Tenture(A+Haut*H,B+Haut*(H-.7),-Haut*(H-.63),NordQ*(S*.27),NuitQ);
			// Les lignes du registre se découvrent quand les volets s'écartent.
			for (int32 I=0; I<7; ++I)
			{
				const FVector Ligne=Seuil-EstQ*.61+NordQ*(1.85*S)+Haut*(H*(.19+.10*I));
				PierreQ(Ligne,.07,1.48-.21*(I%3),.225,OsQ);
			}
		}
	}

	if (Code==TEXT("ANT120"))
	{
		// Maulu, conteur C. Les portes de l'enclos de pierres sèches
		// changent de garde. Un seul linteau se dresse entièrement à la fois.
		const FColor Seve=Nuance(FColor(31,68,65),FColor(105,167,68));
		const FColor Terre=Nuance(FColor(48,51,70),FColor(150,76,46));
		const FColor Givre(140,206,231);
		const double R=35.;
		for (int32 I=0; I<64; ++I)
		{
			// Les deux passages sont réservés dès la construction du maillage.
			if ((I>=19 && I<=23) || (I>=41 && I<=45)) continue;
			const double A=I*PI/32.;
			const FVector D=Rayon(A), T(-D.Y,D.X,0);
			const FVector P=SolLocal(R*D.X,R*D.Y);
			const double H=1.36+.51*FMath::Cos(A*9)+1.54*Eveil;
			for (int32 J=0; J<3; ++J)
			{
				const FVector Q=P+T*((J%2)*.56)+Haut*(H*(J+.42)/3.);
				M.Dalle(Q-(J==0?Haut*1.6:FVector::ZeroVector),D*(1.69-.21*J),T*1.69,
					Haut*(H*.16+(J==0?1.6:0.)),J%2?Terre:Encre);
			}
			if (I%3==0)
			{
				const FVector Noeud=P+Haut*H;
				M.Tige(P-Haut*2,Noeud+Haut*2,.51,.31,Bronze,5);
				for (int32 J=-2; J<=2; ++J)
					M.Feuille(Noeud,Noeud+(D*(2.+J*.51)+T*(J*1.7)+Haut*(4.6-.61*J*J))*(.39+VieQ),
						T*.69,D*.76,J%2?Seve:Jade);
			}
		}
		for (int32 S : {-1,1})
		{
			const double Ouvre=S<0?1.-VieQ:VieQ;
			const FColor Animal=S<0?Givre:Feu;
			const FVector D=Rayon(21.*PI*S/32.), T(-D.Y,D.X,0);
			const FVector P=SolLocal(D.X*R,D.Y*R);
			const FVector B=P+Haut*(5.6+14.8*Ouvre);
			// Deux jambes trapues, incrustées de trois losanges de sève.
			for (int32 J : {-1,1})
			{
				const FVector C=P+T*(J*7.8);
				M.Tige(SolLocal(C.X,C.Y)-Haut*4,B+T*(J*7.8),2.67,1.96,Terre,7);
				for (int32 K=0; K<3; ++K)
				{
					const FVector Q=C+T*.01+D*(2.45-.23*K)+Haut*((B.Z-P.Z)*(.19+.276*K));
					M.Amande(Q-Haut*.93,Q+Haut*.93,.61,.78,0,K==1?Animal:Seve,4);
				}
			}
			M.Dalle(B,D*2.16,T*10.76,Haut*1.18,Encre);
			M.Dalle(B+Haut*1.18,D*2.3,T*10.92,Haut*.17,Animal);
			// Masques de bois, museau, yeux et oreilles. Cornes en lyre
			// à l'aube, oreilles dressées et museau effilé à midi.
			const FVector N=B+Haut*3.39;
			M.Amande(N-Haut*3.96,N+Haut*4.61,3.5,4.84,21.*PI*S/32.,Terre,9);
			M.Tige(N+D*2.2,N+D*(S<0?5.:7.)-Haut*2.23,2.41,S<0?2.12:.79,NuitQ,7);
			for (int32 J : {-1,1})
			{
				const FVector Oeil=N+D*2.74+T*(2.25*J)+Haut*.19;
				M.Amande(Oeil-T*.88,Oeil+T*.88+Haut*(J*.44),.39,.38,0,Animal,6);
				const FVector Racine=N+T*(J*2.41)+Haut*1.41;
				if (S<0)
				{
					const FVector Coude=Racine+T*(J*5.31)+Haut*.64;
					const FVector Arc=Coude+T*(J*2.4)+Haut*3.56;
					M.Tige(Racine,Coude,1.22,.92,OsQ,7);
					M.Tige(Coude,Arc,.93,.64,Givre,7);
					M.Tige(Arc,Arc-T*(J*1.21)+Haut*(2.8+Ouvre*1.6),.65,.052,Givre,7);
				}
				else
				{
					const FVector Bout=Racine+T*(J*3.22)+Haut*(5.61+Ouvre*2.);
					M.Feuille(Racine-Haut*1.53,Bout,T*2.49,D*2.25,NuitQ);
					M.Feuille(Racine+D*1.51,Bout-Haut*1.7+D*1.39,T*1.21,D*.76,Feu);
				}
			}
			// La herse de racines se retire dans le linteau actif.
			for (int32 I=-3; I<=3; ++I)
			{
				const FVector F=B+T*(1.61*I);
				M.Tige(F,F-Haut*((B.Z-P.Z)*(.89-.76*Ouvre)+.32*(I%2)),.55,.086,Seve,5);
			}
		}
	}

	if (Code==TEXT("RES345"))
	{
		// Zima, conteur D. La procession regarde vers l'est, en retrait du
		// sentier des orgues. Un rang d'argile cuite par génération de bêtes.
		const FColor Ocre=Nuance(FColor(70,38,51),FColor(178,65,33));
		const FColor Argile=Nuance(FColor(61,36,43),FColor(207,119,54));
		const FColor Peau=Nuance(FColor(49,27,36),FColor(146,45,27));
		for (int32 I=-2; I<=2; ++I)
		{
			const double Y=I*14., X=-23.+I*I*2.7;
			const FVector P=SolLocal(X,Y);
			const double Largeur=I==0?7.2:5.44;
			const double H=5.3+(22.-4.2*FMath::Abs(I))*VieQ+1.58*(I+2);
			const FVector Tete=P+Haut*H;
			M.Tige(P-Haut*6,Tete,Largeur*1.38,Largeur,Encre,9);
			for (int32 J=0; J<7; ++J)
			{
				const double D=Largeur*(1.42-.046*J);
				const FVector A=P+Haut*(H*J/7.);
				M.Tige(A,A+Haut*(H*.128),D,D-.29,J%2?Ocre:Argile,9);
				M.Tige(A+Haut*(H*.129),A+Haut*(H*.141),D-.29,D-.26,J%3?Bronze:Feu,9);
			}
			// Peau bombée sur une armature en bois. Les deux rangées
			// de lacets sont attachées au même profil que le cuir.
			const FVector Bouclier=Tete+EstQ*(Largeur+1.32)-Haut*1.7;
			const double L=Largeur*.82, V=4.+6.*VieQ;
			auto CuirQ=[&](double U,double T)
			{
				const double Demi=L*FMath::Sqrt(1.-.975*T*T);
				return Bouclier+NordQ*(Demi*U)+Haut*(T*V)+EstQ*(1.74*(1.-U*U)*(1.-T*T));
			};
			for (int32 J=-8; J<8; ++J)
			{
				const double T=J/8., U=(J+1)/8.;
				for (int32 K=-4; K<4; ++K)
				{
					const FVector A=CuirQ(K/4.,T), B=CuirQ((K+1)/4.,T);
					const FVector C=CuirQ((K+1)/4.,U), D=CuirQ(K/4.,U);
					const FColor Ton=(K==-4 || K==3)?NuitQ:((J+I+9)%7==0?Argile:Peau);
					M.Face(A,C,B,Ton); M.Face(A,D,C,Ton);
					M.Face(A,B,C,Ton); M.Face(A,C,D,Ton);
				}
				for (int32 S : {-1,1})
				{
					M.Tige(CuirQ(S,T),CuirQ(S,U),.137,.137,OsQ,4);
					if (J>-7 && J<6 && J%2==0)
						M.Tige(CuirQ(S*.17,T)+EstQ*.19,CuirQ(S*.56,T+.041)+EstQ*.19,.18,.16,OsQ,4);
				}
			}
			M.Tige(Bouclier-Haut*(V+2.6),Bouclier+Haut*(V+2.8),.34,.22,Bronze,6);
			M.Tige(Bouclier-EstQ*3.,Bouclier+EstQ*2.18,1.03,.74,Or,8);
			// Cornes de bétail, aux attaches de cuivre.
			for (int32 S : {-1,1})
			{
				const FVector A=Bouclier+Haut*V, B=A+NordQ*(S*3.8)+Haut*1.7;
				M.Tige(A,B,.83,.55,Or,6);
				M.Tige(B,B+NordQ*(S*1.85)+Haut*(1.6+VieQ*3.),.56,.064,OsQ,6);
			}
		}
	}

	// Le territoire reprend les abords à -7. Les bases ne bougent pas :
	// à +7 les arêtes se résorbent en affleurements au pied des ouvrages.
	if (Code==TEXT("RES122") || Code==TEXT("DON045") || Code==TEXT("ANT120") || Code==TEXT("RES345"))
	{
		const bool Mer=Code==TEXT("RES122"), Gel=Code==TEXT("DON045"), Source=Code==TEXT("ANT120");
		const double Emprise=1.-.69*Eveil-.31*Essor;
		const FColor Lame=Mer?FColor(29,78,105):Gel?FColor(90,141,192):Source?FColor(34,62,53):NuitQ;
		const FColor Arete=Mer?FColor(144,210,210):Gel?FColor(178,220,242):Source?Jade:Feu;
		for (int32 S : {-1,1})
		{
			for (int32 I=0; I<9; ++I)
			{
				const double Ond=FMath::Sin(I*2.14+S*.43);
				const double X=(Mer || Gel || Source)?-29.+I*6.:-19.+I*5.;
				const double Y=S*((Source?41.:Mer?29.:Gel?21.:33.)+Ond*2.7);
				const FVector Ancrage=SolLocal(X,Y);
				const FVector Dir=Rayon(-S*(1.55+.22*Ond)), Large(-Dir.Y,Dir.X,0);
				const double H=(16.+6.*Ond+.69*I)*(Emprise+.034);
				const FVector A=Ancrage-Haut*2.;
				const FVector B=Ancrage+Haut*(.53*H)+Dir*(H*(Gel?.24:-.13));
				const FVector C=B+Haut*(.36*H)+Dir*(H*(Gel?.14:.19));
				const FVector D=C+Haut*(.15*H)+Dir*(H*(Gel?.07:.39));
				const double Ep=1.16+Emprise*(1.45+.36*Ond);
				M.Tige(A,B,Ep*1.41,Ep,Lame,6);
				M.Tige(B,C,Ep*1.03,Ep*.66,Lame,6);
				M.Tige(C,D,Ep*.68,.056,Arete,5);
				if (Mer)
				{
					// Écume retombant entre les doigts de la vague.
					M.Feuille(C,D+Large*2.91,Large*1.36,Haut*(.48+Emprise),Arete);
					M.Tenture(B,C,Large*3.96,Dir*(.21+.66*Emprise),Lame,3);
				}
				else if (Source)
				{
					M.Feuille(B,B+Large*3.53+Haut*(.51*H),Dir*1.49,-Large*1.22,Arete);
					M.Feuille(C,C-Large*2.18+Haut*(.31*H),Dir*1.09,Large*.77,Lame);
				}
				else if (Gel)
				{
					M.Amande(A,Ancrage-Large*2.4+Haut*(H*.75),Ep*.79,Ep*.66,I,Arete,5);
				}
				else
				{
					M.Tige(A+Dir*Ep,B+Dir*(Ep*.99),.36,.18,Feu,4);
					M.Amande(B,C+Large*(Ep*.81),Ep*.92,Ep*.75,I,Bronze,5);
				}
			}
		}
	}
}
