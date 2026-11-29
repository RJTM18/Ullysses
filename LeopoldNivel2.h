#pragma once
#include "Sprite.h"

static const int FILA_ABAJO = 0;  // CONFIRMAR con el spritesheet real de Leopold
static const int FILA_IZQUIERDA = 2;  // CONFIRMAR con el spritesheet real de Leopold
static const int FILA_DERECHA = 3;  // CONFIRMAR con el spritesheet real de Leopold
static const int FILA_ARRIBA = 1;  // CONFIRMAR con el spritesheet real de Leopold

class NewLeopold : public Sprite {
public:
	NewLeopold(int x, int y, int widthSpriteSheet, int heightSpriteSheet, int rows, int columns, int speed, double scale) :
		Sprite(x, y, widthSpriteSheet, heightSpriteSheet, rows, columns, speed, scale), recibioImpactoPrevio(false) {
	};
	~NewLeopold() {};

	virtual void mover(Direccion tecla, int limiteAnchoPantalla, int limiteAltoPantalla) {};

	bool getRecibioImpactoPrevio() { return recibioImpactoPrevio; }

	void seguirAStephen(int casillaObjetivoX, int casilaObjetivoY) {
		animar(casillaObjetivoX, casilaObjetivoY);

		this->x = casillaObjetivoX;
		this->y = casilaObjetivoY;
	};

	void animar(int casillaObjetivoX, int casilaObjetivoY) {
		int deltaX = casillaObjetivoX - x;
		int deltaY = casilaObjetivoY - y;

		if (deltaX == 0 && deltaY == 0) {
			indiceX = 0;
			return; //quieto 
		} else {
			//En caso que el jugador se mueva horizontalmente, delta X varía de valor. Sin embargo delta Y sería una constante: 0. 
			if (abs(deltaX) >= abs(deltaY)) indiceY = (deltaX > 0) ? FILA_DERECHA : FILA_IZQUIERDA;
			else { indiceY = (deltaY > 0) ? FILA_ABAJO : FILA_ARRIBA; }

			indiceX = (indiceX + 1) % columnas; 
		}
	};

private:
	bool recibioImpactoPrevio; //determina si el jugador ha sido impactado previamente 

};
#pragma once
