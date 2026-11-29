#pragma once
#include <deque> //Borrar con facilidad los valores iniciales y finales del array especial.
#include <cmath>

class HistorialCamino {
public:
	HistorialCamino() {};
	~HistorialCamino() {};

	struct Coordenada { int x, y; };

	static const int UMBRAL_REGISTRO = 3; //pix minimos

	void reset(int x, int y) {
		buffer.clear();
		Coordenada c = { x, y };
		buffer.push_back(c);
	};

	//Registro de nuevas coordenadas, 
	//si es que su distancia respecto con la última coordenada registrada supera el umbral.
	void registrarCoordPrevio(int x, int y) {
		if (buffer.empty()) { reset(x, y); return; }
		if (longitudDosCoords(buffer.back().x, buffer.back().y, x, y) >= UMBRAL_REGISTRO) {
			Coordenada c = { x, y };
			buffer.push_back(c);
		}
	};

	//Si Stephen está lo suficientemente lejos de Leopold, entonces retornará una coordenada nueva. 
	//En el otro caso retornará la última coordenada del buffer y Leopold se quedará quieto.
	//La distancia está a mi disposición.
	Coordenada obtenerCoordObjetivo(int distancia) const {
		Coordenada origen = { 0, 0 };

		if (buffer.empty()) return origen;

		double restante = (double)distancia;

		for (int i = (int)buffer.size() - 1; i > 0; i--) {
			const Coordenada& actual = buffer[i];
			const Coordenada& anterior = buffer[i - 1];

			double longitudDosPuntos = longitudDosCoords(actual.x, actual.y, anterior.x, anterior.y);

			if (longitudDosPuntos >= restante) {
				double t = (longitudDosPuntos > 0.0) ? restante / longitudDosPuntos : 0.0;

				Coordenada c;

				c.x = (int)std::lround(actual.x + (anterior.x - actual.x) * t);
				c.y = (int)std::lround(actual.y + (anterior.y - actual.y) * t);

				return c;
			}
			restante -= longitudDosPuntos;
		}
		return buffer.front(); //distancia corta: este retorna a la coordenada de inicio, o sea que no se mueve.
	};

private:
	std::deque<Coordenada> buffer;

	//Coordenada número 1 es inicial o punto de partida. Coordenada número 2 es final o destino.
	//Esta función hallará la distancia entre dos puntos en el espacio.
	//Pero tomando en cuenta que el personaje se desplazará solamente horizontal y verticalmente, entonces siempre retornará dx o dy.
	static double longitudDosCoords(int x1, int y1, int x2, int y2) {
		double dx = (double)(x2 - x1);
		double dy = (double)(y2 - y1);
		return std::sqrt(dx * dx + dy * dy);
	}
};

