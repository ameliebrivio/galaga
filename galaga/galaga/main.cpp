#define IMM2D_IMPLEMENTATION
#define IMM2D_SCALE 3
#define IMM2D_WIDTH 300
#define IMM2D_HEIGHT 200

#include "immediate2d.h"


void navicella(int xNav, int yNav, int LarghezzaNavicella, int AltezzaNavicella, Color ColoreNavicella, Color ColoreNavicellaDettagli);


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
		DrawString(0, 20, "(clicca enter per iniziare)", "Arial", 10, White);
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

			DrawLine (155, 45, 155, 1, NeroVisibile);
		}
	

		navicella(xNav, yNav, LarghezzaNavicella, AltezzaNavicella, ColoreNavicella, ColoreNavicellaDettagli);

		char SELEZIONE = LastKey();

		if (SELEZIONE == Enter) {
			goto fine_selezione;
		}


		Wait(30);
		Clear();
	}
