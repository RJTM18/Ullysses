#pragma once
#include "Sprite.h"

class Boylan : public Sprite {
    int sentido;
    int pasos;
public:
    Boylan(int x, int y, int ancho, int alto)
        : Sprite(x, y, ancho, alto, 4, 4, 1, 0.28), sentido(1), pasos(0) {
        setHitbox(0.20, 0.15, 0.60, 0.70);
    }
    void mover(Direccion tecla, int limiteAncho, int limiteAlto) override {
        x += sentido * velocidad;
        indiceY = sentido > 0 ? 2 : 1;
        animarPaso();
        if (x >= 835) sentido = -1;
        if (x <= 730) sentido = 1;
    }

    void perseguir(int objetivoX, int objetivoY, int rapidez = 3) {
        int xAnterior = x;
        int yAnterior = y;
        if (x < objetivoX - 10) x += rapidez;
        if (x > objetivoX + 10) x -= rapidez;
        if (y < objetivoY - 10) y += rapidez;
        if (y > objetivoY + 10) y -= rapidez;
        if (x < xAnterior) indiceY = 1;
        else if (x > xAnterior) indiceY = 2;
        else if (y < yAnterior) indiceY = 3;
        else if (y > yAnterior) indiceY = 0;
        if (x != xAnterior || y != yAnterior) animarPaso();
        else { indiceX = 0; pasos = 0; }
    }
    void guardarPuerta() { perseguir(135, 420, 4); }

    void alejarse() {
        x = 850;
        y = 300;
        indiceX = 0;
        pasos = 0;
    }
private:
    void animarPaso() {
        pasos++;
        if (pasos % 4 == 0) indiceX = (indiceX + 1) % columnas;
    }
};
