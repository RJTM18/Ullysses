#pragma once
#include <fstream>
#include <string>
using namespace std;

class GestorParametros {
private:
    int confianza;
    int velocidad;
    int cantidadCarros;
    int cantidadAntisemitas;
    int metrosObjetivo;

public:
    GestorParametros() {
        confianza = 100;
        velocidad = 20;
        cantidadCarros = 3;
        cantidadAntisemitas = 3;
        metrosObjetivo = 600;
    }

    ~GestorParametros() {}

    bool leer() {
        ifstream archivo("FILES/PARAMETERS.txt");

        if (!archivo.is_open())
            return false;

        string nombre;

        if (!(archivo >> nombre >> confianza) ||
            nombre != "ConfianzaInicial")
            return false;

        if (!(archivo >> nombre >> velocidad) ||
            nombre != "VelocidadLeopold")
            return false;

        if (!(archivo >> nombre >> cantidadCarros) ||
            nombre != "CantidadCarros")
            return false;

        if (!(archivo >> nombre >> cantidadAntisemitas) ||
            nombre != "CantidadAntisemitas")
            return false;

        if (!(archivo >> nombre >> metrosObjetivo) ||
            nombre != "MetrosObjetivo")
            return false;

        archivo.close();

        return validar();
    }

    bool escribir() {
        if (!validar())
            return false;

        ofstream archivo("FILES/PARAMETERS.txt");

        if (!archivo.is_open())
            return false;

        archivo << "ConfianzaInicial " << confianza << endl;
        archivo << "VelocidadLeopold " << velocidad << endl;
        archivo << "CantidadCarros " << cantidadCarros << endl;
        archivo << "CantidadAntisemitas " << cantidadAntisemitas << endl;
        archivo << "MetrosObjetivo " << metrosObjetivo << endl;

        archivo.close();

        return !archivo.fail();
    }

    bool validar() {
        return confianza > 0 && confianza <= 100 &&
            velocidad > 0 &&
            cantidadCarros >= 0 &&
            cantidadAntisemitas >= 0 &&
            metrosObjetivo > 0;
    }

    int getConfianza() { return confianza; }
    int getVelocidad() { return velocidad; }
    int getCantidadCarros() { return cantidadCarros; }
    int getCantidadAntisemitas() { return cantidadAntisemitas; }
    int getMetrosObjetivo() { return metrosObjetivo; }
};