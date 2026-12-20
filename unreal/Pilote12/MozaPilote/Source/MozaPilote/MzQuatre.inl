// Inclus dans MzSilhouettes::Dessiner. Les quatre ouvrages évoluent par
// translation, déploiement et changement de teinte, jamais par retrait de faces.
{
	const FVector EstQ(1,0,0), NordQ(0,1,0);
	// tv/lutrin/zones.js donne le mana positif puis le négatif.
	// Un premier relief à ±1, sans résidu du camp opposé au niveau zéro.
	const auto ForceQ=[](double NiveauQ)
	{
		const double T=FMath::Clamp(NiveauQ/7.,0.,1.);
		return T*(1.75-.75*T);
	};
	const double MoinsQ=ForceQ(-Zone.Niveau), PlusQ=ForceQ(Zone.Niveau);
	const double VieQ=.5+.5*(PlusQ-MoinsQ);
	const auto TonQ=[&](FColor BaseQ,FColor BasQ,FColor HautQ)
	{
		const FColor CibleQ=Zone.Niveau<0?BasQ:HautQ;
		return FMath::Lerp(FLinearColor::FromSRGBColor(BaseQ),FLinearColor::FromSRGBColor(CibleQ),
			float(PlusQ+MoinsQ)).ToFColor(true);
	};
	const FColor CristalQ(115,183,218), GivreQ(207,238,247);
	const FColor BraiseQ(247,72,21), CoeurQ(255,180,49);
	const FColor SucQ(162,206,52), PalmeQ(28,113,69);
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
		const FColor Verre=TonQ(FColor(65,91,101),FColor(93,68,58),FColor(37,189,211));
		const FColor Brique=TonQ(FColor(161,79,49),FColor(72,52,42),FColor(37,105,144));
		const FColor Marbre=TonQ(FColor(187,161,124),FColor(123,96,74),FColor(202,239,228));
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
		const FColor Bois=TonQ(FColor(155,94,60),FColor(82,41,33),FColor(108,154,174));
		const FColor Neige=TonQ(FColor(132,109,88),BraiseQ,GivreQ);
		const FColor Ardoise=TonQ(FColor(61,68,77),FColor(56,29,27),CristalQ);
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
					M.Tige(P,P-Haut*(.23+(.95+1.14*(J%3))*PlusQ),.22,.018,Neige,4);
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
		const FColor Seve=TonQ(FColor(105,94,62),CristalQ,SucQ);
		const FColor Terre=TonQ(FColor(147,96,68),FColor(62,108,143),PalmeQ);
		const FColor Givre=TonQ(OsQ,GivreQ,OsQ);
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
						T*.69,D*.76,J%2?Seve:Terre);
			}
		}
		for (int32 S : {-1,1})
		{
			const double Ouvre=S<0?1.-VieQ:VieQ;
			// « Feu » nomme le chacal dans la chronique. Le mana reste Sève.
			const FColor Animal=S<0?Givre:Seve;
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
					M.Feuille(Racine+D*1.51,Bout-Haut*1.7+D*1.39,T*1.21,D*.76,Seve);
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
		const FColor Ocre=TonQ(FColor(127,68,46),FColor(56,87,123),FColor(178,65,33));
		const FColor Argile=TonQ(FColor(155,94,60),CristalQ,FColor(207,119,54));
		const FColor Peau=TonQ(FColor(92,57,36),FColor(43,62,90),FColor(146,45,27));
		const FColor Veine=TonQ(Bronze,GivreQ,CoeurQ);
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
				M.Tige(A+Haut*(H*.129),A+Haut*(H*.141),D-.29,D-.26,J%3?Ocre:Veine,9);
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

	// Une même emprise au sol, deux silhouettes indépendantes. Emerger
	// replie la variante inactive sous son point d'ancrage sans changer
	// les indices du maillage. Le sentier de Zima reste au centre.
	if (Code==TEXT("RES122") || Code==TEXT("DON045") || Code==TEXT("ANT120") || Code==TEXT("RES345"))
	{
		const bool CezoQ=Code==TEXT("RES122"), KoborQ=Code==TEXT("DON045"), MauluQ=Code==TEXT("ANT120");
		const bool ZimaQ=Code==TEXT("RES345");
		for (int32 S : {-1,1})
		{
			for (int32 I=0; I<7; ++I)
			{
				const double Ond=FMath::Sin(I*2.14+S*.43);
				const double X=ZimaQ?-18.+I*6.:-23.+I*6.5;
				const double Y=S*((MauluQ?39.:CezoQ?27.:KoborQ?18.:30.)+Ond*2.7);
				const FVector P=SolLocal(X,Y);
				const FVector D=Rayon(-S*(1.55+.22*Ond)), T(-D.Y,D.X,0);
				const double H=13.+5.*Ond+1.36*I;
				const FVector A=P-Haut*2.;
				// Pierre à Cezo. Piliers de grès effondrés, marches de
				// tailles différentes, faille de quartz entre deux strates.
				if (CezoQ)
				{
					const int32 DebutRoche=M.Points.Num();
					const FVector F=P+Haut*(H*.57)+D*1.1;
					M.Tige(A,F,4.75,3.52,FColor(93,63,51),6);
					M.Tige(F,F+Haut*.41,3.58,3.49,FColor(221,185,122),6);
					M.Tige(F+Haut*.41,F+Haut*(H*.31)+D*2.2,3.56,2.74,FColor(138,94,68),6);
					M.Bloc(F+Haut*(H*.31)+D*2.2,2.59,I*1.23,FColor(92,71,62));
					M.Emerger(DebutRoche,P,MoinsQ);

					// Eau. Un rouleau de lagune recourbé et son écume,
					// moins hauts devant la façade que derrière le quai.
					const int32 DebutEau=M.Points.Num();
					auto Vague=[&](double U,double V)
					{
						const double Angle=U*PI*1.18;
						return P+T*(V*3.61)+D*((.61-FMath::Sin(Angle))*.32*H)
							+Haut*((1.-FMath::Cos(Angle))*.315*H-1.5+.81*V);
					};
					for (int32 J=0; J<9; ++J)
					{
						const double U=J/9., V=(J+1)/9.;
						M.Panneau(Vague(U,-1),Vague(U,1),Vague(V,1),Vague(V,-1),
							J<4?FColor(19,69,110):J<8?FColor(28,159,181):GivreQ);
					}
					for (int32 J=-1; J<=1; ++J)
					{
						const FVector Creux=Vague(1,J*.83);
						M.Amande(Creux,Creux+Haut*(1.46+J*.62)+D*1.65,.46,.64,I,GivreQ,5);
					}
					M.Emerger(DebutEau,P,PlusQ);
				}
				// Glace. À Kobor le gel fait rempart. À Zima et Maulu
				// les lames se referment sur le territoire à niveau négatif.
				if (!CezoQ)
				{
					const int32 DebutGel=M.Points.Num();
					const FVector Pic=P+Haut*H+D*(H*(KoborQ?.13:.32));
					const FVector Epaule=A+(Pic-A)*.76;
					M.Tige(A,Epaule,3.66,2.39,FColor(58,113,161),5);
					M.Tige(Epaule,Pic,2.42,.042,GivreQ,5);
					M.Amande(A,Pic-T*3.53-Haut*3.25,2.61,2.18,I,CristalQ,5);
					M.Amande(A+D*1.59,Epaule+T*3.4-D*.68,1.85,1.74,I+.7,GivreQ,4);
					M.Emerger(DebutGel,P,KoborQ?PlusQ:MoinsQ);
				}
				if (KoborQ || ZimaQ)
				{
					const int32 DebutFeu=M.Points.Num();
					const FVector Brasier=P+Haut*(KoborQ?2.4:4.9);
					M.Tige(A,Brasier,3.43,2.6,NuitQ,7);
					M.Tige(Brasier-Haut*.34,Brasier+Haut*.09,2.71,2.78,CoeurQ,7);
					// Langues incurvées en trois plans, avec cœur jaune.
					for (int32 J=-1; J<=1; ++J)
					{
						const FVector Racine=Brasier+T*(1.56*J);
						const FVector Milieu=Racine+Haut*(H*.41)+D*(1.42+J);
						const FVector Pointe=Milieu+Haut*(H*(J?.21:.49))+T*(2.53*Ond)-D*2.21;
						M.Tige(Racine,Milieu,1.43,1.09,BraiseQ,5);
						M.Tige(Milieu,Pointe,1.11,.041,FColor(189,44,24),5);
						M.Feuille(Racine+D*1.36,Milieu+D*1.18+Haut*1.9,T*1.14,D*.72,CoeurQ);
					}
					M.Emerger(DebutFeu,P,KoborQ?MoinsQ:PlusQ);
				}
				if (MauluQ)
				{
					const int32 DebutSeve=M.Points.Num();
					const FVector Coude=P+Haut*(H*.42)-D*1.8;
					const FVector Couronne=Coude+Haut*(H*.38)+D*3.6;
					M.Tige(A,Coude,2.21,1.36,FColor(74,66,38),7);
					M.Tige(Coude,Couronne,1.39,.82,PalmeQ,6);
					for (int32 J=0; J<9; ++J)
					{
						const FVector U=Rayon(I*.79+J*2.4), V(-U.Y,U.X,0);
						const FVector Bout=Couronne+U*(6.7-.41*(J%3))+Haut*(5.-1.06*J);
						M.Feuille(Couronne,Bout,V*(1.9+.3*(J%3)),Haut*2.26,J%3?PalmeQ:SucQ);
						M.Tige(Couronne,Couronne+(Bout-Couronne)*.42+Haut*2.26,.19,.09,SucQ,4);
					}
					M.Amande(Couronne,Couronne+Haut*5.5,1.34,1.78,I,SucQ,7);
					M.Emerger(DebutSeve,P,PlusQ);
				}
			}
		}
	}
}
