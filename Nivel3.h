#pragma once
#include "Molly.h"
#include "Boylan.h"
#include "PistaNivel3.h"
#include "Leopold.h"

struct DialogoConfianza {
    const wchar_t* pregunta;
    const wchar_t* opciones[3];
    int ganancia[3];
};

class LogicaNivel3 {
    Molly* molly;
    Boylan* boylan;
    Leopold* leopold;
    PistaNivel3* pistas[3];
    int ordenPistas[3];
    int recuerdos, tiempoMs, calma, confianza, dialogoActual, florTicks;
    int proteccion, boylanQuieto, usosVoz;
    unsigned int vozInicioMs, tiempoAnteriorMs;
    int retoActivo, paso;
    bool victoria, derrota, usoVoz, avisoPuerta, cercaLeopold, golpe, vozEnEspera;

public:
    LogicaNivel3(int anchoMolly, int altoMolly, int anchoBoylan, int altoBoylan,
                 int anchoLeopold = 512, int altoLeopold = 512) {
        molly = new Molly(100, 490, anchoMolly, altoMolly);
        boylan = new Boylan(760, 320, anchoBoylan, altoBoylan);
        leopold = new Leopold(455, 440, anchoLeopold, altoLeopold, 4, 4, 0, 0.36);
        leopold->setHitbox(0.2, 0.1, 0.6, 0.8);
        pistas[0] = new PistaNivel3(0, 245, 355);
        pistas[1] = new PistaNivel3(1, 535, 385);
        pistas[2] = new PistaNivel3(2, 845, 455);
        recuerdos = 0;
        tiempoMs = 120000; // 120 segundos reales de juego.
        tiempoAnteriorMs = static_cast<unsigned int>(System::Environment::TickCount);
        calma = 3;
        confianza = dialogoActual = florTicks = 0;
        proteccion = boylanQuieto = 0;
        vozInicioMs = 0;
        vozEnEspera = false;
        usosVoz = 2;
        retoActivo = -1;
        paso = 0;
        victoria = derrota = usoVoz = avisoPuerta = cercaLeopold = golpe = false;
    }
    ~LogicaNivel3() {
        delete molly; delete boylan; delete leopold;
        for (int i = 0; i < 3; i++) delete pistas[i];
    }
    void reanudarTiempo() {
        tiempoAnteriorMs = static_cast<unsigned int>(System::Environment::TickCount);
    }
    void actualizar(Direccion tecla) {
        unsigned int ahora = static_cast<unsigned int>(System::Environment::TickCount);
        unsigned int transcurrido = ahora - tiempoAnteriorMs;
        tiempoAnteriorMs = ahora;
        if (victoria || derrota || retoActivo >= 0) return;
        if (transcurrido >= static_cast<unsigned int>(tiempoMs)) {
            tiempoMs = 0;
            derrota = true;
            return;
        }
        tiempoMs -= static_cast<int>(transcurrido);
        molly->mover(tecla, 1000, 640);
        if (proteccion > 0) proteccion--;
        if (boylanQuieto > 0) boylanQuieto--;
        if (florTicks > 0) florTicks--;
        if (boylanQuieto == 0) {
            if (recuerdos == 0) boylan->mover(Ninguno, 1000, 640);
            else if (recuerdos == 1) boylan->perseguir(molly->getX(), molly->getY(), 3);
            else if (recuerdos == 2) boylan->perseguir(molly->getX(), molly->getY(), 4);
            else if (recuerdos == 3 && confianza >= 100) boylan->guardarPuerta();
            else boylan->perseguir(molly->getX(), molly->getY(), 3);
        }
        if (recuerdos > 0 && proteccion == 0 &&
            molly->getRectangle().IntersectsWith(boylan->getRectangle())) {
            perderCalma();
            golpe = true;
            if (derrota) return;
            proteccion = 75;
            boylan->alejarse();
        }
        Rectangle puerta(45, 320, 95, 250);
        bool tocaPuerta = molly->getRectangle().IntersectsWith(puerta);
        avisoPuerta = tocaPuerta && recuerdos == 3 && confianza < 100;
        if (recuerdos == 3 && confianza >= 100) {
            if (tocaPuerta) {
                victoria = true;
                return;
            }
        }
        Rectangle zona = leopold->getRectangle();
        zona.Inflate(65, 35);
        cercaLeopold = molly->getRectangle().IntersectsWith(zona);
        if (retoActivo < 0) {
            for (int i = 0; i < 3; i++) {
                if (pistas[i]->estaRecogida()) continue;
                Rectangle zonaPista = pistas[i]->getRectangle();
                zonaPista.Inflate(10, 10);
                if (molly->getRectangle().IntersectsWith(zonaPista)) {
                    retoActivo = i;
                    paso = 0;
                    return;
                }
            }
        }
    }
    void perderCalma() {
        if (calma > 0) calma--;
        if (calma <= 0) derrota = true;
    }
    // Una secuencia distinta para cada recuerdo.
    Direccion teclaEsperada(int numero) {
        if (retoActivo < 0 || retoActivo > 2 || numero < 0 || numero > 3) return Ninguno;
        const Direccion secuencias[3][4] = {
            { Arriba, Derecha, Abajo, Izquierda },
            { Izquierda, Arriba, Derecha, Abajo },
            { Derecha, Abajo, Izquierda, Arriba }
        };
        return secuencias[retoActivo][numero];
    }
    // 1: acierto parcial, 2: recuerdo completo, -1: error, -2: derrota.
    int probarTecla(Direccion tecla) {
        if (retoActivo < 0 || tecla == Ninguno) return 0;
        if (tecla != teclaEsperada(paso)) {
            perderCalma();
            paso = 0;
            return derrota ? -2 : -1;
        }
        paso++;
        if (paso < 4) return 1;
        pistas[retoActivo]->recoger();
        ordenPistas[recuerdos] = retoActivo;
        recuerdos++;
        if (retoActivo == 2) { florTicks = 67; boylanQuieto = 67; }
        retoActivo = -1;
        paso = 0;
        return 2;
    }
    bool usarVoz() {
        if (recuerdos == 0 || retoActivo >= 0 || getVozEspera() > 0 ||
            usosVoz == 0 || victoria || derrota)
            return false;
        boylan->alejarse();
        boylanQuieto = 65;
        vozInicioMs = static_cast<unsigned int>(System::Environment::TickCount);
        vozEnEspera = true; // Siete segundos reales, independientes del Timer.
        usosVoz--;
        usoVoz = true;
        return true;
    }
    DialogoConfianza getDialogo() {
        const DialogoConfianza dialogos[4] = {
            { L"Molly, llevas toda la noche dando vueltas. ¿Qué estás buscando en realidad?",
              { L"Busco mi voz. La que tenía antes de que todos decidieran quién debía ser.",
                L"Solo quiero que amanezca y que todo vuelva a la normalidad.",
                L"Busco respuestas en las cartas y en las canciones." }, {40, 0, 20} },
            { L"Si encuentras tu voz... ¿qué pasará con Boylan? ¿Y conmigo?",
              { L"No me importa lo que ustedes crean. Yo decido qué hacer con mi historia.",
                L"Supongo que tendré que pedirles permiso.",
                L"Espero que algún día puedan entenderlo." }, {40, 0, 20} },
            { L"¿Y si la voz que buscas es solo la que yo quiero escuchar? ¿Y si Boylan tiene razón en algo?",
              { L"Puede que tengan razón en algo, pero mi voz no les pertenece.",
                L"Quizás debería dejar que ustedes decidan por mí, como siempre.",
                L"No lo sé. A veces siento que me estoy inventando a mí misma." }, {40, 0, 20} },
            { L"Mañana el sol volverá a salir. ¿Qué versión de Molly despertará?",
              { L"Una que escribe su propia historia, aunque duela.",
                L"La misma de siempre, supongo. No sé cómo cambiar.",
                L"Alguien que al menos lo intentará." }, {40, 0, 20} }
        };
        if (dialogoActual < 4) return dialogos[dialogoActual];
        DialogoConfianza reparacion = {
            L"Podemos volver a hablar. ¿Qué quieres decir con tu propia voz?",
            { L"Voy a intentarlo otra vez.", L"Necesito tiempo para decirlo.",
              L"Esta vez hablaré por mí." }, {40, 40, 40}
        };
        return reparacion; // Repetible hasta alcanzar 100: nunca deja al jugador bloqueado.
    }
    void resolverDialogo(int opcion) {
        if (opcion < 0 || opcion > 2 || derrota || victoria) return;
        DialogoConfianza d = getDialogo();
        confianza += d.ganancia[opcion];
        if (confianza > 100) confianza = 100;
        if (dialogoActual < 4 && opcion == 1) { perderCalma(); golpe = true; }
        dialogoActual++;
        if (confianza < 100 && !derrota) {
            // Leopold espera a Molly en otra parte del dormitorio.
            int lugar = dialogoActual % 4;
            if (lugar == 1) { leopold->setX(755); leopold->setY(510); }
            if (lugar == 2) { leopold->setX(290); leopold->setY(520); }
            if (lugar == 3) { leopold->setX(665); leopold->setY(480); }
            if (lugar == 0) { leopold->setX(430); leopold->setY(320); }
            cercaLeopold = false;
        }
    }
    void dibujar(Graphics^ g, Bitmap^ imagenMolly, Bitmap^ imagenBoylan,
                 Bitmap^ imagenPistas, Bitmap^ imagenLeopold) {
        for (int i = 0; i < 3; i++) pistas[i]->dibujar(g, imagenPistas);
        leopold->dibujar(g, imagenLeopold);
        boylan->dibujar(g, imagenBoylan);
        molly->dibujar(g, imagenMolly);
    }
    int getRecuerdos() { return recuerdos; }
    int getPistaObtenida(int posicion) {
        if (posicion < 0 || posicion >= recuerdos) return -1;
        return ordenPistas[posicion];
    }
    int getConfianza() { return confianza; }
    int getDialogoActual() { return dialogoActual; }
    int getFlorTicks() { return florTicks; }
    bool usoLaVoz() { return usoVoz; }
    bool cercaDeLeopold() { return cercaLeopold; }
    int getLeopoldX() { return leopold->getX(); }
    int getLeopoldY() { return leopold->getY(); }
    bool getAvisoPuerta() { return avisoPuerta; }
    bool consumirGolpe() { bool v = golpe; golpe = false; return v; }
    int getTiempo() { return (tiempoMs + 999) / 1000; }
    int getCalma() { return calma; }
    int getVozEspera() {
        if (!vozEnEspera) return 0;
        unsigned int ahora = static_cast<unsigned int>(System::Environment::TickCount);
        unsigned int transcurrido = ahora - vozInicioMs;
        if (transcurrido >= 7000) return 0;
        return (7000 - transcurrido + 999) / 1000;
    }
    int getUsosVoz() { return usosVoz; }
    int getRetoActivo() { return retoActivo; }
    int getPaso() { return paso; }
    bool gano() { return victoria; }
    bool perdio() { return derrota; }
};
