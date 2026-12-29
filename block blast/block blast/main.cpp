//CREAZIONE GIOCO BLOCK BLAST
#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 360
#define IMM2D_HEIGHT 600
#define IMM2D_SCALE 1
#define IMM2D_WINDOW_TITLE "Block Blast"
#include "immediate2d.h"

// R = ricomincia  ESC = esci.

const int CELLA = 40, GX = 20, GY = 120;   // griglia 8x8
int griglia[8][8];              // matrice vuota


// colori
int colori[7][3] = { 
	{ 0, 0, 0 },
	{ 255, 45, 100 },
	{ 255, 135, 20 },
	{ 255, 210, 0 },
	{ 0, 215, 120 },
	{ 0, 180, 255 },
	{ 165, 80, 255 } };




//-------------------
void nuovaPartita();

Color colore(int c, int luce);
void blocco(int x, int y, int lato, int c);

void disegnaGriglia(int riga, int col);
void disegnaTutto(int x, int y);

//------------------
void run() {

	UseDoubleBuffering(true);

	nuovaPartita();

	while (true) {

		disegnaTutto(0, 0);
		Present();
		Wait(10);
	}
}

// ---------------
void nuovaPartita() {

	for (int r = 0; r < 8; r++) {

		for (int c = 0; c < 8; c++) { 
			
			griglia[r][c] = 0;
		
		}

	}

	// cubi di prova
	griglia[3][3] = 1;
	griglia[3][4] = 2;
	griglia[4][4] = 5;
}

// colore piu' chiaro (luce > 0) o piu' scuro (luce < 0)
Color colore(int c, int luce) {

	int v[3];

	for (int k = 0; k < 3; k++) {

		v[k] = colori[c][k] + luce;

		if (v[k] > 255) {

			v[k] = 255;
		}

		if (v[k] < 0) {

			v[k] = 0;
		}

	}

	return MakeColor(v[0], v[1], v[2]);
}

// blocco in rilievo con 4 bordi
void blocco(int x, int y, int lato, int c) {

	DrawRectangle(x, y, lato, lato, colore(c, 0));

	int b = lato / 6;

	for (int k = 0; k < b; k++) {

		int l = lato - 2 * k;
		DrawRectangle(x + k, y + k, 1, l, colore(c, 35));			  // sinistra
		DrawRectangle(x + lato - 1 - k, y + k, 1, l, colore(c, -35)); // destra
		DrawRectangle(x + k, y + k, l, 1, colore(c, 90));			  // sopra
		DrawRectangle(x + k, y + lato - 1 - k, l, 1, colore(c, -75)); // sotto

	}
}
// (riga, col) = dove andrebbe il pezzo in mano
void disegnaGriglia(int riga, int col) {

	DrawRectangle(GX, GY, 321, 321, DarkGray);


	for (int r = 0; r < 8; r++) {

		for (int c = 0; c < 8; c++) {

			int x = GX + c * CELLA, y = GY + r * CELLA;

			DrawRectangle(x + 1, y + 1, CELLA - 1, CELLA - 1, MakeColor(15, 16, 22));


			if (griglia[r][c] != 0) {

				blocco(x, y, CELLA, griglia[r][c]);
			}
		}
	}

}

void disegnaTutto(int x, int y) {

	Clear(Black);

	int col = (x - GX + CELLA / 2 + 400) / CELLA - 10;
	int riga = (y - GY + CELLA / 2 + 400) / CELLA - 10;

	disegnaGriglia(riga, col);

}
