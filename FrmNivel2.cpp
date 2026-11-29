#include "pch.h"
#include "FrmNivel2.h"

namespace Ullyses {
	Bitmap^ FrmNivel2::cargarImagen(String^ name) {
		String^ ruta = Path::Combine(Application::StartupPath, name);
		if (!File::Exists(ruta)) ruta = name;
		return gcnew Bitmap(ruta);
	};

	String^ FrmNivel2::cargarMusica(String^ archivoMusica) {
		String^ rutaMusica = Path::Combine(Application::StartupPath, archivoMusica);
		if (!File::Exists(rutaMusica)) rutaMusica = archivoMusica;
		return rutaMusica;
	};
	



	void FrmNivel2::InicializarDialogo() {
		dialogo = L"Cap\u00EDtulo 15: Circo\r\n"
			L"Despu\u00E9s del altercado en el hotel, Stephen sale disparado de este.\r\n"
			L"Leopold lo persigue, temiendo por su seguridad.\r\n"
			L"Stephen, debido a su mal estado mental despu\u00E9s del altercado y su embriagez, no mide la magnitud de sus palabras,\r\n"
			L"Insulta al rey de Inglaterra, por lo que los polic\u00EDas lo tienen en la mira.\r\n"
			L"Leopoldo sigue para protegerlo.";
		indiceDialogo = 0;
		lblDialogo->Text = "";

		AcasoMostrandoDialogo = true;
		lblHP->Visible = false;
		lblContinuar->Visible = false;

		timerDialogo->Interval = 40; // velocidad de escritura del diálogo
		timerDialogo->Start(); 
	};

	void FrmNivel2::InicializarJuego() {
		lblContinuar->Visible = false;
		lblHP->Visible = true;
		AcasoNivelTerminado = false;

		stephen = cargarImagen("Sprites\\StephenDedalus.png");
		leopold = cargarImagen("Sprites\\LeopoldNew.png");
		policia = cargarImagen("Sprites\\NewPolice.png");
		fondoNivel2 = cargarImagen("Sprites\\NivelDosFondo.png");
		fondoStats = cargarImagen("Sprites\\foto-removebg-preview.png");

		int altoPantalla = pnlSpriteNivel2->Height;

		//proporcion de diferencia (tamaño de ventana / tamaño de fondo)
		double escalaFondo = (double)pnlSpriteNivel2->Width / (double)fondoNivel2->Width;

		//ajustado con la proporcion de las anchuras
		alturaFondoNivel2 = (int)(fondoNivel2->Height * escalaFondo);

		if (alturaFondoNivel2 < altoPantalla) alturaFondoNivel2 = altoPantalla; //un reajuste en caso el fondo sea tamaño menor

		logicaNivel2->setAltoNivel(alturaFondoNivel2); //desde abajo

		int altoStephen = (int)((stephen->Height / 4) * 0.75);
		int altoPolicia = (int)((policia->Height / 4) * 0.75);
		int altoLeopold = (int)((leopold->Height / 4));

		int nuevaUbicacionY = alturaFondoNivel2 - altoPantalla;

		logicaNivel2->crearStephen(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 - 80,
			/* Posicion y: */			alturaFondoNivel2 - altoStephen,
			/* Anchura de Imagen: */	stephen->Width,
			/* Altura de Imagen: */		stephen->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			40,
			/* Escala: */				0.75
		);

		logicaNivel2->crearLeopold(
			pnlSpriteNivel2->Width / 2,
			alturaFondoNivel2 - altoLeopold,
			leopold->Width,
			leopold->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			40,
			/* Escala: */				0.9
		);

		logicaNivel2->iniciarSeguimiento();

		//jugador DERECHA, IZQUIERDA, ARRIBA, ABAJO
		//Policía 1
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 - 80,
			/* Posicion y: */			10 + nuevaUbicacionY,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,	
			/* Velocidad: */			75,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Izquierda, Derecha, Abajo, Arriba)
		);

		//Policía 2
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 - 80,
			/* Posicion y: */			pnlSpriteNivel2->Height / 2 + nuevaUbicacionY,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			8,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Derecha, Izquierda, Abajo, Arriba)
		);

		//Policía número 3
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 + 120,
			/* Posicion y: */			pnlSpriteNivel2->Height,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			23,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Derecha, Izquierda, Arriba, Abajo)
		);

		//	IA cambiame el número de columna de todos los policías a 8. 
		// 

		//Policía número 4
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width - 200,
			/* Posicion y: */			alturaFondoNivel2 / 2,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			30,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Abajo, Arriba, Izquierda, Derecha)
		);

		//Policía número 3
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 - 120,
			/* Posicion y: */			alturaFondoNivel2 * 0.1,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			54,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Abajo, Derecha, Arriba, Izquierda)
		);

		//Policía número 3
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 + 30,
			/* Posicion y: */			pnlSpriteNivel2->Height,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			99,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Izquierda, Derecha, Abajo, Arriba)
		);


		//jugador DERECHA, IZQUIERDA, ARRIBA, ABAJO
		//Policía 1
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 - 80,
			/* Posicion y: */			10 + nuevaUbicacionY,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			75,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Izquierda, Derecha, Abajo, Arriba)
		);

		//Policía 2
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 - 80,
			/* Posicion y: */			pnlSpriteNivel2->Height / 2 + nuevaUbicacionY,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			10,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Derecha, Izquierda, Abajo, Arriba)
		);

		//Policía número 3
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2 + 120,
			/* Posicion y: */			pnlSpriteNivel2->Height / 0.75 + nuevaUbicacionY,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			29,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Derecha, Izquierda, Arriba, Abajo)
		);

		//Policía número 4
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width / 2,
			/* Posicion y: */			alturaFondoNivel2 / 2,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			50,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Abajo, Arriba, Izquierda, Derecha)
		);

		// Policía número 1
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width * 0.25,
			/* Posicion y: */			alturaFondoNivel2 * 0.25,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			77,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Abajo, Derecha, Arriba, Izquierda)
		);

		// Policía número 2
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width * 0.75,
			/* Posicion y: */			alturaFondoNivel2 * 0.25,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			66,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Izquierda, Derecha, Abajo, Arriba)
		);

		// Policía número 3
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width * 0.75,
			/* Posicion y: */			alturaFondoNivel2 * 0.75,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			49,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Derecha, Izquierda, Arriba, Abajo)
		);

		// Policía número 4
		logicaNivel2->crearNuevoPolicia(
			/* Posicion x: */			pnlSpriteNivel2->Width * 0.25,
			/* Posicion y: */			alturaFondoNivel2 * 0.75,
			/* Anchura de Imagen: */	policia->Width,
			/* Altura de Imagen: */		policia->Height,
			/* Nº Filas: */             4,
			/* Nº Columnas: */			8,
			/* Velocidad: */			57,
			/* Escala: */				0.75,
			/* Direcciones: */			ReaccionPolicia(Abajo, Arriba, Izquierda, Derecha)
		);


		// Distribución equilibrada: 2 policías en cada zona vertical.
		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 - 80, alturaFondoNivel2 * 0.12,
			policia->Width, policia->Height, 4, 8, 50, 0.75,
			ReaccionPolicia(Izquierda, Derecha, Abajo, Arriba));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 - 80, alturaFondoNivel2 * 0.45,
			policia->Width, policia->Height, 4, 8, 44, 0.75,
			ReaccionPolicia(Derecha, Izquierda, Abajo, Arriba));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 + 120, alturaFondoNivel2 * 0.75,
			policia->Width, policia->Height, 4, 8, 29, 0.75,
			ReaccionPolicia(Derecha, Izquierda, Arriba, Abajo));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width - 200, alturaFondoNivel2 * 0.18,
			policia->Width, policia->Height, 4, 8, 12, 0.75,
			ReaccionPolicia(Abajo, Arriba, Abajo, Derecha));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 - 120, alturaFondoNivel2 * 0.50,
			policia->Width, policia->Height, 4, 8, 42, 0.75,
			ReaccionPolicia(Abajo, Derecha, Arriba, Izquierda));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 + 30, alturaFondoNivel2 * 0.82,
			policia->Width, policia->Height, 4, 8, 100, 0.75,
			ReaccionPolicia(Izquierda, Derecha, Abajo, Arriba));


		// Distribución equilibrada: 3 policías en cada zona vertical.
		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width * 0.25, alturaFondoNivel2 * 0.12,
			policia->Width, policia->Height, 4, 8, 80, 0.75,
			ReaccionPolicia(Abajo, Derecha, Arriba, Izquierda));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width * 0.75, alturaFondoNivel2 * 0.12,
			policia->Width, policia->Height, 4, 8, 82, 0.75,
			ReaccionPolicia(Izquierda, Derecha, Abajo, Arriba));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 - 80, alturaFondoNivel2 * 0.18,
			policia->Width, policia->Height, 4, 8, 12, 0.75,
			ReaccionPolicia(Derecha, Izquierda, Abajo, Arriba));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 - 80, alturaFondoNivel2 * 0.45,
			policia->Width, policia->Height, 4, 8, 87, 0.75,
			ReaccionPolicia(Izquierda, Derecha, Abajo, Arriba));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2, alturaFondoNivel2 * 0.50,
			policia->Width, policia->Height, 4, 8, 13, 0.75,
			ReaccionPolicia(Abajo, Arriba, Abajo, Derecha));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 + 120, alturaFondoNivel2 * 0.50,
			policia->Width, policia->Height, 4, 8, 92, 0.75,
			ReaccionPolicia(Abajo, Derecha, Arriba, Izquierda));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width * 0.75, alturaFondoNivel2 * 0.75,
			policia->Width, policia->Height, 4, 8, 95, 0.75,
			ReaccionPolicia(Derecha, Izquierda, Arriba, Abajo));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width * 0.25, alturaFondoNivel2 * 0.75,
			policia->Width, policia->Height, 4, 8, 99, 0.75,
			ReaccionPolicia(Abajo, Arriba, Abajo, Derecha));

		logicaNivel2->crearNuevoPolicia(
			pnlSpriteNivel2->Width / 2 + 30, alturaFondoNivel2 * 0.82,
			policia->Width, policia->Height, 4, 8, 21, 0.75,
			ReaccionPolicia(Izquierda, Derecha, Arriba, Abajo));


		logicaNivel2->setMetaY(0);
		logicaNivel2->setStephenPuntosVida(5);
		logicaNivel2->actualizarCamara();

		teclaPresionada = Ninguno;

		// Música de fondo
		archivoMusica = cargarMusica("Musica\\Run!.mp3");

		musicaNivel2->reproducir(archivoMusica);

		timerGame->Enabled = true; // Habilitar el temporizador del juego
		lblDialogo->Visible = false; // Ocultar el diálogo
	};

	void FrmNivel2::InicializarPostScene() {
		indiceDialogo = 0;
		lblHP->Visible = false;
		lblDialogo->Visible = true;
		lblDialogo->Text = L"";

		timerPostScene->Interval = 40;
		timerPostScene->Start();

		//El label usado en la escena pre-nivel, este, estoy modificando sus propiedades
		lblDialogo->Height = 130;

		dialogo = L"Cap\u00EDtulo 15: Circo\r\n"
			L"Stephen, en estado de ebriedad, se encuentra con dos soldados brit\u00E1nicos.\r\n"
			L"Sus comentarios pol\u00EDticos acerca del gobierno brit\u00E1nico aumentan la tensi\u00F3n entre \u00E9l y los ingleses.\r\n"
			L"Leopold intenta sacarlo de ah\u00ED, pero no consigue salvarlo del pu\u00F1etazo que le dio uno de los soldados brit\u00E1nicos.\r\n"
			L"Esto provoca la reacci\u00F3n del p\u00FAblico alrededor, que se aglomera para ver lo sucedido.\r\n"
			L"Lupin se arrodilla en ese momento para ayudar a Steven, quien est\u00E1 tendido en el suelo.";
	};
};