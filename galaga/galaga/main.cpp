#define IMM2D_IMPLEMENTATION
#define IMM2D_SCALE 3
#define IMM2D_WIDTH 300
#define IMM2D_HEIGHT 200

#include "immediate2d.h"


void navicella(int xNav, int yNav, int LarghezzaNavicella, int AltezzaNavicella, Color ColoreNavicella, Color ColoreNavicellaDettagli);
void nemico(int xNem, int yNem, int LarghezzaNemico, int AltezzaNemico);
void nemicoForte(int xNem, int yNem, int LarghezzaNemico, int AltezzaNemico);
void nemicoForteV2(int xNem, int yNem, int LarghezzaNemico, int AltezzaNemico);


static const Color BelVerde = MakeColor(40, 200, 40);
static const Color NeroVisibile = MakeColor(30, 30, 30);
static const Color NeroVisibileDettagli = MakeColor(50, 50, 50);

void run() {
	int xNav = (IMM2D_WIDTH / 2) - 7;
	int yNav = (IMM2D_HEIGHT / 100) * 90;

	int LarghezzaNavicella = 8;
	int AltezzaNavicella = 6;

	//SceltaColore
	bool SelezioneColore = true;
	int SceltaColore = 0;
	Color ColoreNavicella = MakeColor(255, 255, 255);
	Color ColoreNavicellaDettagli = MakeColor(200, 200, 200);
	while (SelezioneColore) {
		DrawString(0, 0, "SELEZIONE COLORE", "Arial", 11, White);
		DrawString(0, 20, "(clicca invio per iniziare)", "Arial", 10, White);
		DrawString(0, 40, "- ROSSO", "Arial", 10, Red);
		DrawString(0, 60, "- VERDE", "Arial", 10, BelVerde);
		DrawString(0, 80, "- BLU", "Arial", 10, Blue);
		DrawString(0, 100, "- BIANCO", "Arial", 10, White);
		DrawString(0, 120, "- GIALLO", "Arial", 10, Yellow);
		DrawString(0, 140, "- NERO", "Arial", 10, NeroVisibile);

		//rosso
		if (MouseY() >= 40 && MouseY() < 60) {
			ColoreNavicella = MakeColor(170, 0, 0);
			ColoreNavicellaDettagli = MakeColor(255, 85, 85);

			DrawLine(10, 55, 55, 55, 1, Red);
		}
		//verde
		if (MouseY() >= 60 && MouseY() < 80) {
			ColoreNavicella = BelVerde; //MakeColor(0, 170, 0);
			ColoreNavicellaDettagli = MakeColor(85, 255, 85);

			DrawLine(10, 75, 54, 75, 1, BelVerde);
		}
		//blu
		if (MouseY() >= 80 && MouseY() < 100) {
			ColoreNavicella = MakeColor(0, 0, 170);
			ColoreNavicellaDettagli = MakeColor(85, 85, 170);

			DrawLine(10, 95, 34, 95, 1, Blue);
		}
		//bianco
		if (MouseY() >= 100 && MouseY() < 120) {
			ColoreNavicella = MakeColor(255, 255, 255);
			ColoreNavicellaDettagli = MakeColor(200, 200, 200);

			DrawLine(10, 115, 58, 115, 1, White);
		}
		//giallo
		if (MouseY() >= 120 && MouseY() < 140) {
			ColoreNavicella = MakeColor(255, 255, 85);
			ColoreNavicellaDettagli = MakeColor(205, 205, 60);

			DrawLine(10, 135, 55, 135, 1, Yellow);
		}
		//nero
		if (MouseY() >= 140 && MouseY() < 160) {
			ColoreNavicella = NeroVisibile;
			ColoreNavicellaDettagli = NeroVisibileDettagli;

			DrawLine(10, 155, 45, 155, 1, NeroVisibile);
		}


		navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);

		char SELEZIONE = LastKey();

		if (SELEZIONE == Enter) {
			goto fine_selezione;
		}


		Wait(30);
		Clear();
	}

fine_selezione:

	//SPARO
	const int NumSpariMassimi = 2;

	float xSparo[NumSpariMassimi];
	//xSparo[NumSpariMassimi] = (floor)(xNav + (((float)LarghezzaNavicella + 1 + 2) / 2)) - 1;

	int ySparo[NumSpariMassimi];
	//ySparo[NumSpariMassimi] = yNav - 2;

	bool sparoAttivo[NumSpariMassimi] = { false, false };
	int attesaSparo = 0;
	//int Spari = 0;

	navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);

	//NEMICI
	const int NumNemici = 10;
	int CondizioneVittoria = NumNemici;
	int LarghezzaNemico = 10;
	int AltezzaNemico = 8;

	int xNemici[NumNemici];
	int yNemici[NumNemici];
	bool nemicoVivo[NumNemici];
	int ViteNemiciForti[NumNemici];

	// Posizionamento x nemici su x file da 5
	for (int i = 0; i < NumNemici; i++) {
		int colonna = i % 5;
		int riga = i / 5;

		xNemici[i] = 40 + (colonna * 45);
		yNemici[i] = 20 + (riga * 22);
		nemicoVivo[i] = true;
	}

	int direzioneNemici = 1; // 1 = destra, -1 = sinistra
	int timerNemici = 0;

	Clear();
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "STARTING", "Arial", 14, White);
	Wait(1500);
	Clear();



	DrawLine(0, (IMM2D_HEIGHT / 100) * 80, 300, (IMM2D_HEIGHT / 100) * 80, 1, Cyan);
	navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);
	Wait(1000);


	//---------------INIZIO CICLO LIVELLO 1----------------------
	while (true) {
		srand(time(NULL));

		//NAVICELA
		navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);

		char comando = LastKey();

		if ((comando == Left || comando == 'a') && xNav > 5) {
			xNav -= 3;
		}

		if ((comando == Right || comando == 'd') && xNav < IMM2D_WIDTH - 5 - LarghezzaNavicella) {
			xNav += 3;
		}


		//SPARO
		if (attesaSparo > 0) {
			attesaSparo--;
		}

		if (LeftMousePressed() && attesaSparo == 0) {
			for (int j = 0; j < NumSpariMassimi; j++) {
				if (!sparoAttivo[j]) {
					ySparo[j] = yNav - 2;
					xSparo[j] = (xNav + (((float)LarghezzaNavicella + 1 + 2) / 2)) - RandomInt(1, 3);
					sparoAttivo[j] = true;
					attesaSparo = 8; // Aspetta 8 giri prima di poter sparare il secondo colpo
					break; // Esce dal ciclo for così spara un colpo alla volta
				}
			}
		}
		for (int j = 0;j < NumSpariMassimi;j++) {
			if (sparoAttivo[j]) {
				ySparo[j]--;
				DrawRectangle(xSparo[j], ySparo[j], 1, 2, Yellow);
			}
		}

		for (int j = 0; j < NumSpariMassimi; j++) {
			if (ySparo[j] <= 0) {
				sparoAttivo[j] = false;
			}
		}



		//NEMICO
		timerNemici++;
		if (timerNemici >= 4) {																			// Si muovono ogni 4 giri del ciclo
			timerNemici = 0;																			//
			bool toccaBordo = false;																	//
			//disegno
			for (int i = 0; i < NumNemici; i++) {														//
				if (nemicoVivo[i]) {																	//
					xNemici[i] += 2 * direzioneNemici;													//
					//
					// Controllo se toccano il bordo destro o sinistro
					if (xNemici[i] + LarghezzaNemico >= IMM2D_WIDTH - 5 || xNemici[i] <= 5) {			//
						toccaBordo = true;																//
					}																					//
				}																						//
			}																							//

			// Se almeno un nemico tocca il bordo, tutti scendono e cambiano direzione
			if (toccaBordo) {
				direzioneNemici = -direzioneNemici;
				for (int i = 0; i < NumNemici; i++) {
					yNemici[i] += 6;
				}
			}
		}

		//RAPPORTO: SPARO - NEMICO
		for (int i = 0; i < NumNemici; i++) {															//incremento di i con il ciclo for
			if (nemicoVivo[i]) {

				for (int j = 0; j < NumSpariMassimi; j++) {
					// Controlla se il colpo attivo tocca il rettangolo del nemico
					if (sparoAttivo[j] &&																//
						xSparo[j] >= xNemici[i] && xSparo[j] <= xNemici[i] + LarghezzaNemico &&			//se xSparo coincide con nemico numero i
						ySparo[j] >= yNemici[i] && ySparo[j] <= yNemici[i] + AltezzaNemico) {			//se ySparo coincide con nemico numero i

						nemicoVivo[i] = false;															// Il nemico viene eliminato e non piu disegnato	
						sparoAttivo[j] = false;															// Il colpo sparisce e puoi risparare subito
						CondizioneVittoria--;		//CONDIZIONE VITTORIA/////////////////////////////////
					}
				}
				// Disegna il nemico solo se è ancora vivo
				if (nemicoVivo[i]) {
					nemico(xNemici[i], yNemici[i], LarghezzaNemico, AltezzaNemico);
				}
			}
		}

		for (int i = 0;i < NumNemici;i++) {
			if (yNemici[i] >= ((IMM2D_HEIGHT / 100) * 80)) {
				goto HaiPerso;
			}
		}

		if (CondizioneVittoria == 0) {
			goto LVL2;

		}
		Wait(30);
		Clear();
	}
LVL2:
	//---------------INIZIO CICLO LIVELLO 2----------------------
	Wait(500);
	Clear();
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "LIVELLO2", "Arial", 14, BelVerde);
	Wait(750);
	Clear();
	Wait(750);
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "LIVELLO2", "Arial", 14, BelVerde);
	Wait(750);
	Clear();
	Wait(750);
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "LIVELLO2", "Arial", 14, BelVerde);
	Wait(750);
	Clear();

	for (int i = 0; i < NumNemici; i++) {
		ViteNemiciForti[i] = 2; // Imposta 2 vite per ogni nemico forte
	}

	//reset spari
	for (int j = 0; j < NumSpariMassimi; j++) {
		sparoAttivo[j] = false;
	}
	attesaSparo = 0;

	CondizioneVittoria = NumNemici;

	xNav = (IMM2D_WIDTH / 2) - 7;
	yNav = (IMM2D_HEIGHT / 100) * 90;

	for (int i = 0; i < NumNemici; i++) {
		nemicoVivo[i] = true;
	}


	// Posizionamento x nemici su x file da 5
	for (int i = 0; i < NumNemici; i++) {
		int colonna = i % 5;
		int riga = i / 5;

		xNemici[i] = 40 + (colonna * 45);
		yNemici[i] = 20 + (riga * 22);
		nemicoVivo[i] = true;
	}

	direzioneNemici = 1; // 1 = destra, -1 = sinistra
	timerNemici = 0;

	Clear();
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "STARTING", "Arial", 14, White);
	Wait(1500);
	Clear();



	DrawLine(0, (IMM2D_HEIGHT / 100) * 80, 300, (IMM2D_HEIGHT / 100) * 80, 1, Cyan);
	navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);
	Wait(1000);



	while (true) {
		srand(time(NULL));

		//NAVICELA
		navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);

		char comando = LastKey();

		if ((comando == Left || comando == 'a') && xNav > 5) {
			xNav -= 3;
		}

		if ((comando == Right || comando == 'd') && xNav < IMM2D_WIDTH - 5 - LarghezzaNavicella) {
			xNav += 3;
		}


		//SPARO
		if (attesaSparo > 0) {
			attesaSparo--;
		}

		if (LeftMousePressed() && attesaSparo == 0) {
			for (int j = 0; j < NumSpariMassimi; j++) {
				if (!sparoAttivo[j]) {
					ySparo[j] = yNav - 2;
					xSparo[j] = (xNav + (((float)LarghezzaNavicella + 1 + 2) / 2)) - RandomInt(1, 3);
					sparoAttivo[j] = true;
					attesaSparo = 8; // Aspetta 8 giri prima di poter sparare il secondo colpo
					break; // Esce dal ciclo for così spara un colpo alla volta
				}
			}
		}
		for (int j = 0;j < NumSpariMassimi;j++) {
			if (sparoAttivo[j]) {
				ySparo[j]--;
				DrawRectangle(xSparo[j], ySparo[j], 1, 2, Yellow);
			}
		}

		for (int j = 0; j < NumSpariMassimi; j++) {
			if (ySparo[j] <= 0) {
				sparoAttivo[j] = false;
			}
		}



		//NEMICO
		timerNemici++;
		if (timerNemici >= 4) {																			// Si muovono ogni 4 giri del ciclo
			timerNemici = 0;																			//
			bool toccaBordo = false;																	//
			//disegno
			for (int i = 0; i < NumNemici; i++) {														//
				if (nemicoVivo[i]) {																	//
					xNemici[i] += 2 * direzioneNemici;													//
					//
					// Controllo se toccano il bordo destro o sinistro
					if (xNemici[i] + LarghezzaNemico >= IMM2D_WIDTH - 5 || xNemici[i] <= 5) {			//
						toccaBordo = true;																//
					}																					//
				}																						//
			}																							//

			// Se almeno un nemico tocca il bordo, tutti scendono e cambiano direzione
			if (toccaBordo) {
				direzioneNemici = -direzioneNemici;
				for (int i = 0; i < NumNemici; i++) {
					yNemici[i] += 6;
				}
			}
		}

		//RAPPORTO: SPARO - NEMICO
		for (int i = 0; i < NumNemici; i++) {															//incremento di i con il ciclo for
			if (nemicoVivo[i]) {

				for (int j = 0; j < NumSpariMassimi; j++) {
					// Controlla se il colpo attivo tocca il rettangolo del nemico
					if (sparoAttivo[j] &&																//
						xSparo[j] >= xNemici[i] && xSparo[j] <= xNemici[i] + LarghezzaNemico &&			//se xSparo coincide con nemico numero i
						ySparo[j] >= yNemici[i] && ySparo[j] <= yNemici[i] + AltezzaNemico) {			//se ySparo coincide con nemico numero i

						sparoAttivo[j] = false;															// Il colpo sparisce subito
						ViteNemiciForti[i]--;																// Toglie 1 vita al nemico

						if (ViteNemiciForti[i] == 0) {
							nemicoVivo[i] = false;														// Muore solo quando arriva a 0 vite
							CondizioneVittoria--;
						}							//CONDIZIONE VITTORIA/////////////////////////////////
					}
				}
				// Disegna il nemico solo se è ancora vivo
				if (nemicoVivo[i]) {
					if (ViteNemiciForti[i] == 2) {
						nemicoForte(xNemici[i], yNemici[i], LarghezzaNemico, AltezzaNemico);
					}
					else if (ViteNemiciForti[i] == 1) {
						nemicoForteV2(xNemici[i], yNemici[i], LarghezzaNemico, AltezzaNemico);
					}
				}
			}
		}

		for (int i = 0;i < NumNemici;i++) {
			if (yNemici[i] >= ((IMM2D_HEIGHT / 100) * 80)) {
				goto HaiPerso;
			}
		}

		if (CondizioneVittoria == 0) {
			goto LVL3;
		}
		Wait(30);
		Clear();
	}
LVL3:
	//----------------INIZIO CICLO LIVELLO 3-------------------
	Wait(500);
	Clear();
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "LIVELLO3", "Arial", 14, BelVerde);
	Wait(750);
	Clear();
	Wait(750);
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "LIVELLO3", "Arial", 14, BelVerde);
	Wait(750);
	Clear();
	Wait(750);
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "LIVELLO3", "Arial", 14, BelVerde);
	Wait(750);
	Clear();

	for (int i = 0; i < NumNemici; i++) {
		ViteNemiciForti[i] = 3; // Imposta 3 vite per ogni nemico forte
	}

	//reset spari
	for (int j = 0; j < NumSpariMassimi; j++) {
		sparoAttivo[j] = false;
	}
	attesaSparo = 0;

	CondizioneVittoria = NumNemici;

	xNav = (IMM2D_WIDTH / 2) - 7;
	yNav = (IMM2D_HEIGHT / 100) * 90;

	for (int i = 0; i < NumNemici; i++) {
		nemicoVivo[i] = true;
	}

	// Posizionamento x nemici su x file da 5
	for (int i = 0; i < NumNemici; i++) {
		int colonna = i % 5;
		int riga = i / 5;

		xNemici[i] = 40 + (colonna * 45);
		yNemici[i] = 20 + (riga * 22);
		nemicoVivo[i] = true;
	}

	direzioneNemici = 1; // 1 = destra, -1 = sinistra
	timerNemici = 0;

	Clear();
	DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 * IMM2D_SCALE), "STARTING", "Arial", 18, White);
	Wait(1500);
	Clear();

	DrawLine(0, (IMM2D_HEIGHT / 100) * 80, 300, (IMM2D_HEIGHT / 100) * 80, 1, Cyan);
	navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);
	Wait(1000);
	
	while (true) {
		srand(time(NULL));

		//NAVICELA
		navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);

		char comando = LastKey();

		if ((comando == Left || comando == 'a') && xNav > 5) {
			xNav -= 3;
		}

		if ((comando == Right || comando == 'd') && xNav < IMM2D_WIDTH - 5 - LarghezzaNavicella) {
			xNav += 3;
		}

		//SPARO
		if (attesaSparo > 0) {
			attesaSparo--;
		}

		if (LeftMousePressed() && attesaSparo == 0) {
			for (int j = 0; j < NumSpariMassimi; j++) {
				if (!sparoAttivo[j]) {
					ySparo[j] = yNav - 2;
					xSparo[j] = (xNav + (((float)LarghezzaNavicella + 1 + 2) / 2)) - RandomInt(1, 3);
					sparoAttivo[j] = true;
					attesaSparo = 8; // Aspetta 8 giri prima di poter sparare il secondo colpo
					break; // Esce dal ciclo for cosi spara un colpo alla volta
				}
			}
		}
		for (int j = 0; j < NumSpariMassimi; j++) {
			if (sparoAttivo[j]) {
				ySparo[j]--;
				DrawRectangle(xSparo[j], ySparo[j], 1, 2, Yellow);
			}
		}

		for (int j = 0; j < NumSpariMassimi; j++) {
			if (ySparo[j] <= 0) {
				sparoAttivo[j] = false;
			}
		}

		//NEMICO
		timerNemici++;
		if (timerNemici >= 4) { // Si muovono ogni 4 giri del ciclo
			timerNemici = 0;
			bool toccaBordo = false;
			//disegno
			for (int i = 0; i < NumNemici; i++) {
				if (nemicoVivo[i]) {
					xNemici[i] += 2 * direzioneNemici;

					// Controllo se toccano il bordo destro o sinistro
					if (xNemici[i] + LarghezzaNemico >= IMM2D_WIDTH - 5 || xNemici[i] <= 5) {
						toccaBordo = true;
					}
				}
			}

			// Se almeno un nemico tocca il bordo, tutti scendono e cambiano direzione
			if (toccaBordo) {
				direzioneNemici = -direzioneNemici;
				for (int i = 0; i < NumNemici; i++) {
					yNemici[i] += 6;
				}
			}
		}

		//RAPPORTO: SPARO - NEMICO
		for (int i = 0; i < NumNemici; i++) {
			if (nemicoVivo[i]) {
				for (int j = 0; j < NumSpariMassimi; j++) {
					if (sparoAttivo[j]) {
						// Controllo se il colpo attivo sia nel rettangolo del nemico
						if (xSparo[j] >= xNemici[i] && xSparo[j] <= xNemici[i] + LarghezzaNemico && ySparo[j] >= yNemici[i] && ySparo[j] <= yNemici[i] + AltezzaNemico) {
							ViteNemiciForti[i]--;
							sparoAttivo[j] = false;

							// Muore solo quando arriva a 0 vite
							if (ViteNemiciForti[i] == 0) {
								nemicoVivo[i] = false;
								CondizioneVittoria--;
							}
						}
					}
				}
			}

			// Disegno il nemico solo se e ancora vivo
			if (nemicoVivo[i]) {
				if (ViteNemiciForti[i] >= 2) {
					nemicoForteV2(xNemici[i], yNemici[i], LarghezzaNemico, AltezzaNemico);
				}
				else {
					nemicoForte(xNemici[i], yNemici[i], LarghezzaNemico, AltezzaNemico);
				}
			}
		}

		for (int i = 0; i < NumNemici; i++) {
			if (yNemici[i] + AltezzaNemico >= (IMM2D_HEIGHT / 100) * 90) {
				goto HaiPerso;
			}
		}

		if (CondizioneVittoria == 0) {
			goto HaiVinto;
		}

		Wait(30);
		Clear();
	}
		//MESSAGGI FINALI 
		HaiPerso :;
			Clear();
			DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 + IMM2D_SCALE), "YOU LOST", "ARIAL", 14, Red);
			Wait(750);
			Clear();
			Wait(750);
			DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 + IMM2D_SCALE), "YOU LOST", "ARIAL", 14, Red);                       //3 volte cosi lampeggia
			Wait(750);
			Clear();
			Wait(750);
			DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 + IMM2D_SCALE), "YOU LOST", "ARIAL", 14, Red);
			Wait(750);
			Clear();
			Wait(750);
			CloseWindow();

		HaiVinto:
			Wait(500);
			Clear();
			DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 + IMM2D_SCALE), "YOU WON", "ARIAL", 14, BelVerde);
			Wait(750);
			Clear();
			DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 + IMM2D_SCALE), "YOU WON", "ARIAL", 14, BelVerde);
			Wait(750);
			Clear();
			DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 + IMM2D_SCALE), "YOU WON", "ARIAL", 14, BelVerde);
			Wait(750);
			Clear();
			DrawString(IMM2D_WIDTH / 2 - (17 * IMM2D_SCALE), IMM2D_HEIGHT / 2 - (7 + IMM2D_SCALE), "YOU WON", "ARIAL", 14, BelVerde);
			Wait(750);
			Clear();
			CloseWindow();
		}


	void navicella(int xNav, int yNav, int LarghezzaNavicella, int AltezzaNavicella, Color ColoreNavicella, Color ColoreNavicellaDettagli) {

		//Centro
		DrawRectangle(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella);

		//Ali
		DrawRectangle(xNav - 2, yNav + 1, 2, 6, ColoreNavicella);
		DrawRectangle(xNav + LarghezzaNavicella, yNav + 1, 2, 6, ColoreNavicella);

		DrawRectangle(xNav - 3, yNav + 3, 1, 6, ColoreNavicella);
		DrawRectangle(xNav + LarghezzaNavicella + 2, yNav + 3, 1, 6, ColoreNavicella);

		//Muso
		int larghezzaMuso = (floor)(((float)LarghezzaNavicella / 100) * 60);
		int altezzaMuso = (((float)AltezzaNavicella / 100) * 40);
		DrawRectangle(xNav + (ceil)(((float)LarghezzaNavicella / 100) * 20), yNav - (floor)(((float)AltezzaNavicella / 100) * 40), larghezzaMuso, altezzaMuso, ColoreNavicella);

		//Vetro
		DrawRectangle(xNav + (ceil)(((float)LarghezzaNavicella / 100) * 30), yNav - (floor)(((float)AltezzaNavicella / 100) * 30), larghezzaMuso / 2, altezzaMuso, Cyan);

		//Dettagli
		DrawRectangle(xNav + 2, yNav + AltezzaNavicella, 1, 1, ColoreNavicella);
		DrawRectangle(xNav + LarghezzaNavicella - 3, yNav + AltezzaNavicella, 1, 1, ColoreNavicella);

		DrawRectangle(xNav + (ceil)(((float)LarghezzaNavicella / 100) * 30), (yNav - altezzaMuso) - (altezzaMuso / 2), larghezzaMuso / 2, altezzaMuso / 2, ColoreNavicella);

		DrawRectangle(xNav + (ceil)(((float)LarghezzaNavicella / 100) * 30), yNav - (floor)(((float)AltezzaNavicella / 100) * (-10)), larghezzaMuso / 2, AltezzaNavicella - altezzaMuso, ColoreNavicellaDettagli);


	}

	void nemico(int xNem, int yNem, int LarghezzaNemico, int AltezzaNemico) {
		//corpo
		DrawRectangle(xNem, yNem + 2, LarghezzaNemico, AltezzaNemico - 4, Green);
		DrawRectangle(xNem + 2, yNem, LarghezzaNemico - 4, AltezzaNemico, Green);

		//occhi
		DrawRectangle(xNem + 2, yNem + 3, 2, 2, Yellow);
		DrawRectangle(xNem + LarghezzaNemico - 4, yNem + 3, 2, 2, Yellow);

		//zampette
		DrawRectangle(xNem + 1, yNem + AltezzaNemico - 2, 2, 2, LightGreen);
		DrawRectangle(xNem + LarghezzaNemico - 3, yNem + AltezzaNemico - 2, 2, 2, LightGreen);
	}

	void nemicoForte(int xNem, int yNem, int LarghezzaNemico, int AltezzaNemico) {
		//Corpo principale
		DrawRectangle(xNem, yNem + 2, LarghezzaNemico, AltezzaNemico - 4, Red);
		DrawRectangle(xNem + 2, yNem, LarghezzaNemico - 4, AltezzaNemico, Red);

		//Occhi
		DrawRectangle(xNem + 2, yNem + 3, 2, 2, Yellow);
		DrawRectangle(xNem + LarghezzaNemico - 4, yNem + 3, 2, 2, Yellow);

		//Zampette
		DrawRectangle(xNem + 1, yNem + AltezzaNemico - 2, 2, 2, LightRed);
		DrawRectangle(xNem + LarghezzaNemico - 3, yNem + AltezzaNemico - 2, 2, 2, LightRed);
	}

	void nemicoForteV2(int xNem, int yNem, int LarghezzaNemico, int AltezzaNemico) {
		//Corpo principale
		DrawRectangle(xNem, yNem + 2, LarghezzaNemico, AltezzaNemico - 4, Red);
		DrawRectangle(xNem + 2, yNem, LarghezzaNemico - 4, AltezzaNemico, Red);

		//Occhi
		DrawRectangle(xNem + 2, yNem + 3, 2, 2, Black);
		DrawRectangle(xNem + LarghezzaNemico - 4, yNem + 3, 2, 2, Black);

		//Zampette
		DrawRectangle(xNem + 1, yNem + AltezzaNemico - 2, 2, 2, LightRed);
		DrawRectangle(xNem + LarghezzaNemico - 3, yNem + AltezzaNemico - 2, 2, 2, LightRed);
	}