//CREAZIONE GIOCO BLOCK BLAST
#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 360
#define IMM2D_HEIGHT 600
#define IMM2D_SCALE 1
#define IMM2D_WINDOW_TITLE "Block Blast"
#include "immediate2d.h"

// R = ricomincia  ESC = esci.

const int CELLA = 40, GX = 20, GY = 120;   // griglia 8x8
int griglia[8][8];              // 0 = vuota, 1..6 = colore

//-------------------
void nuovaPartita();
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
}

// (riga, col) = dove andrebbe il pezzo in mano
void disegnaGriglia(int riga, int col) {

	DrawRectangle(GX, GY, 321, 321, DarkGray);


	for (int r = 0; r < 8; r++) {

		for (int c = 0; c < 8; c++) {

			int x = GX + c * CELLA, y = GY + r * CELLA;

			DrawRectangle(x + 1, y + 1, CELLA - 1, CELLA - 1, MakeColor(15, 16, 22));

		}
	}

}

void disegnaTutto(int x, int y) {

	Clear(Black);

	int col = (x - GX + CELLA / 2 + 400) / CELLA - 10;
	int riga = (y - GY + CELLA / 2 + 400) / CELLA - 10;

	disegnaGriglia(riga, col);

}
