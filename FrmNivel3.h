#pragma once
#include "LogicaNivel3.h"
#include "Musica.h"
#include "FrmCierre.h"

namespace Ullyses {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using namespace System::IO;

    public ref class FrmNivel3 : public System::Windows::Forms::Form {
        LogicaNivel3* logica;
        Bitmap^ fondo;
        Bitmap^ imagenMolly;
        Bitmap^ imagenBoylan;
        Bitmap^ imagenPistas;
        Bitmap^ imagenLeopold;
        Musica^ musicaNivel3;
        bool* teclasActivas; // Flechas; un ref class no permite bool[5] como campo.
        bool* teclasAlternas; // WASD.
        bool pausado, dialogoActivo, ePresionada, espacioPresionado, finalPendiente;
        String^ textoPantalla;
        int shakeTicks, vueloTicks, vueloX, vueloY, vueloIndice, cantidadHUD;
        bool esperandoSoltar;
        String^ avisoReto;
        System::Windows::Forms::PictureBox^ pnlSpriteNivel3;
        System::Windows::Forms::Panel^ pnlEstadoNivel3;
        System::Windows::Forms::Label^ lblEstadoNivel3;
        System::Windows::Forms::Label^ lblAccionNivel3;
        System::Windows::Forms::Timer^ timer1;
        System::ComponentModel::IContainer^ components;

    public:
        FrmNivel3(void) {
            logica = nullptr;
            musicaNivel3 = gcnew Musica();
            fondo = imagenMolly = imagenBoylan = imagenPistas = imagenLeopold = nullptr;
            teclasActivas = new bool[5];
            teclasAlternas = new bool[5];
            for (int i = 0; i < 5; i++) {
                teclasActivas[i] = false;
                teclasAlternas[i] = false;
            }
            pausado = dialogoActivo = ePresionada = espacioPresionado = finalPendiente = false;
            textoPantalla = L"";
            shakeTicks = vueloTicks = vueloX = vueloY = vueloIndice = 0;
            cantidadHUD = 0;
            esperandoSoltar = false;
            avisoReto = L"";
            InitializeComponent();
            this->FormClosed += gcnew FormClosedEventHandler(this, &FrmNivel3::cerrarMusica);
        }
    protected:
        ~FrmNivel3() {
            timer1->Stop();
            musicaNivel3->detener();
            delete[] teclasActivas;
            delete[] teclasAlternas;
            delete logica;
            delete fondo; delete imagenMolly; delete imagenBoylan; delete imagenPistas;
            delete imagenLeopold;
            if (components) delete components;
        }
    private:
#pragma region Windows Form Designer generated code
        /// <summary>
        /// Controles visibles en el disenador de Windows Forms.
        /// </summary>
        void InitializeComponent(void) {
            this->components = (gcnew System::ComponentModel::Container());
            this->pnlSpriteNivel3 = (gcnew System::Windows::Forms::PictureBox());
            this->pnlEstadoNivel3 = (gcnew System::Windows::Forms::Panel());
            this->lblAccionNivel3 = (gcnew System::Windows::Forms::Label());
            this->lblEstadoNivel3 = (gcnew System::Windows::Forms::Label());
            this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pnlSpriteNivel3))->BeginInit();
            this->pnlSpriteNivel3->SuspendLayout();
            this->pnlEstadoNivel3->SuspendLayout();
            this->SuspendLayout();
            // 
            // pnlSpriteNivel3
            // 
            this->pnlSpriteNivel3->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(39)), static_cast<System::Int32>(static_cast<System::Byte>(37)),
                static_cast<System::Int32>(static_cast<System::Byte>(53)));
            this->pnlSpriteNivel3->Controls->Add(this->pnlEstadoNivel3);
            this->pnlSpriteNivel3->Dock = System::Windows::Forms::DockStyle::Fill;
            this->pnlSpriteNivel3->Location = System::Drawing::Point(0, 0);
            this->pnlSpriteNivel3->Name = L"pnlSpriteNivel3";
            this->pnlSpriteNivel3->Size = System::Drawing::Size(1000, 640);
            this->pnlSpriteNivel3->TabIndex = 0;
            this->pnlSpriteNivel3->TabStop = false;
            this->pnlSpriteNivel3->Click += gcnew System::EventHandler(this, &FrmNivel3::pnlSpriteNivel3_Click);
            this->pnlSpriteNivel3->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &FrmNivel3::dibujarNivel);
            // 
            // pnlEstadoNivel3
            // 
            this->pnlEstadoNivel3->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(25)), static_cast<System::Int32>(static_cast<System::Byte>(17)),
                static_cast<System::Int32>(static_cast<System::Byte>(30)));
            this->pnlEstadoNivel3->Controls->Add(this->lblAccionNivel3);
            this->pnlEstadoNivel3->Controls->Add(this->lblEstadoNivel3);
            this->pnlEstadoNivel3->Dock = System::Windows::Forms::DockStyle::Top;
            this->pnlEstadoNivel3->Location = System::Drawing::Point(0, 0);
            this->pnlEstadoNivel3->Name = L"pnlEstadoNivel3";
            this->pnlEstadoNivel3->Size = System::Drawing::Size(1000, 80);
            this->pnlEstadoNivel3->TabIndex = 0;
            this->pnlEstadoNivel3->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &FrmNivel3::dibujarBarra);
            // 
            // lblAccionNivel3
            // 
            this->lblAccionNivel3->AutoSize = true;
            this->lblAccionNivel3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
            this->lblAccionNivel3->ForeColor = System::Drawing::Color::Wheat;
            this->lblAccionNivel3->Location = System::Drawing::Point(18, 43);
            this->lblAccionNivel3->Name = L"lblAccionNivel3";
            this->lblAccionNivel3->Size = System::Drawing::Size(497, 28);
            this->lblAccionNivel3->TabIndex = 0;
            this->lblAccionNivel3->Text = L"Flechas/WASD: mover    Espacio: alejar a Boylan (2 usos)";
            // 
            // lblEstadoNivel3
            // 
            this->lblEstadoNivel3->AutoSize = true;
            this->lblEstadoNivel3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 15, System::Drawing::FontStyle::Bold));
            this->lblEstadoNivel3->ForeColor = System::Drawing::Color::White;
            this->lblEstadoNivel3->Location = System::Drawing::Point(18, 8);
            this->lblEstadoNivel3->Name = L"lblEstadoNivel3";
            this->lblEstadoNivel3->Size = System::Drawing::Size(685, 35);
            this->lblEstadoNivel3->TabIndex = 1;
            this->lblEstadoNivel3->Text = L"PENELOPE  |  Recuerdos 0/3  |  Tiempo 120 s  |  Calma 3/3";
            // 
            // timer1
            // 
            this->timer1->Interval = 30;
            this->timer1->Tick += gcnew System::EventHandler(this, &FrmNivel3::actualizarNivel);
            // 
            // FrmNivel3
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(1000, 640);
            this->Controls->Add(this->pnlSpriteNivel3);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->KeyPreview = true;
            this->Name = L"FrmNivel3";
            this->Text = L"Nivel 3 - Penelope";
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
            this->Load += gcnew System::EventHandler(this, &FrmNivel3::cargarNivel);
            this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &FrmNivel3::teclaAbajo);
            this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &FrmNivel3::teclaArriba);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pnlSpriteNivel3))->EndInit();
            this->pnlSpriteNivel3->ResumeLayout(false);
            this->pnlEstadoNivel3->ResumeLayout(false);
            this->pnlEstadoNivel3->PerformLayout();
            this->ResumeLayout(false);

        }
#pragma endregion
        Bitmap^ cargarImagen(String^ nombre) {
            String^ ruta = Path::Combine(Application::StartupPath, L"Sprites", nombre);
            if (!File::Exists(ruta)) throw gcnew FileNotFoundException(L"Falta el sprite: " + nombre);
            return gcnew Bitmap(ruta);
        }
        System::Void cargarNivel(Object^ sender, EventArgs^ e) {
            try {
                fondo = cargarImagen(L"DormitorioNivel3.png");
                imagenMolly = cargarImagen(L"MollyNivel3.png");
                imagenBoylan = cargarImagen(L"BoylanAnimado.png");
                imagenPistas = cargarImagen(L"PistasNivel3.png");
                imagenLeopold = cargarImagen(L"LeopoldBloom.png");
                logica = new LogicaNivel3(imagenMolly->Width, imagenMolly->Height,
                                          imagenBoylan->Width, imagenBoylan->Height,
                                          imagenLeopold->Width, imagenLeopold->Height);
                String^ rutaMusica = Path::Combine(Application::StartupPath,
                                                   L"Musica\\musica_nivel3.mp3");
                musicaNivel3->reproducir(rutaMusica);
                pnlEstadoNivel3->Invalidate();
            } catch (Exception^ ex) {
                textoPantalla = ex->Message;
                finalPendiente = true;
                pausado = true;
                pnlSpriteNivel3->Invalidate();
                return;
            }
            mostrarTexto(L"16 de junio de 1904. Molly esta en su dormitorio.\n"
                L"Busca la partitura, la carta y la flor. Ordena cada recuerdo con "
                L"cuatro flechas. Boylan te persigue; Espacio lo aleja dos veces. "
                L"Habla con Leopold (E) y gana 100 de confianza.\n\n"
                L"Presiona Enter para comenzar.");
        }
        void cerrarMusica(Object^ sender, FormClosedEventArgs^ e) {
            musicaNivel3->detener();
        }
        Direccion direccionActual() {
            if (teclasActivas[Arriba] || teclasAlternas[Arriba]) return Arriba;
            if (teclasActivas[Abajo] || teclasAlternas[Abajo]) return Abajo;
            if (teclasActivas[Izquierda] || teclasAlternas[Izquierda]) return Izquierda;
            if (teclasActivas[Derecha] || teclasAlternas[Derecha]) return Derecha;
            return Ninguno;
        }
        Direccion direccionDeTecla(Keys key) {
            if (key == Keys::Up || key == Keys::W) return Arriba;
            if (key == Keys::Down || key == Keys::S) return Abajo;
            if (key == Keys::Left || key == Keys::A) return Izquierda;
            if (key == Keys::Right || key == Keys::D) return Derecha;
            return Ninguno;
        }
        void mostrarTexto(String^ texto) {
            pausado = true; timer1->Stop();
            textoPantalla = texto; pnlSpriteNivel3->Invalidate();
        }
        void cerrarTexto() {
            textoPantalla = L"";
            for (int i = 0; i < 5; i++) {
                teclasActivas[i] = false;
                teclasAlternas[i] = false;
            }
            esperandoSoltar = false; pausado = false;
            if (finalPendiente) {
                if (logica != nullptr && logica->gano()) {
                    timer1->Stop();
                    musicaNivel3->detener();
                    this->Hide();
                    FrmCierre^ cierre = gcnew FrmCierre();
                    System::Windows::Forms::DialogResult resultado = cierre->ShowDialog();
                    delete cierre;
                    this->DialogResult = resultado == System::Windows::Forms::DialogResult::OK
                        ? System::Windows::Forms::DialogResult::OK
                        : System::Windows::Forms::DialogResult::Cancel;
                    this->Close();
                } else {
                    this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
                    this->Close();
                }
                return;
            }
            logica->reanudarTiempo();
            timer1->Start(); pnlSpriteNivel3->Invalidate();
        }
        void mostrarDialogo() {
            if (logica == nullptr || !logica->cercaDeLeopold() ||
                logica->getRetoActivo() >= 0 || logica->getFlorTicks() > 0)
                return;
            dialogoActivo = true;
            DialogoConfianza d = logica->getDialogo();
            String^ reaccion = logica->usoLaVoz()
                ? L"Leopold ha oido a Molly alzar su voz.\n"
                : logica->getRecuerdos() > 0
                    ? L"Leopold observa los recuerdos de Molly.\n"
                    : L"Leopold espera a Molly.\n";
            mostrarTexto(reaccion + gcnew String(d.pregunta) + L"\n\n"
                L"1. " + gcnew String(d.opciones[0]) + L"\n"
                L"2. " + gcnew String(d.opciones[1]) + L"\n"
                L"3. " + gcnew String(d.opciones[2]) + L"\n\nPulsa 1, 2 o 3.");
        }
        System::Void actualizarNivel(Object^ sender, EventArgs^ e) {
            if (pausado || logica == nullptr) return;
            int retoAnterior = logica->getRetoActivo();
            logica->actualizar(direccionActual());
            if (retoAnterior < 0 && logica->getRetoActivo() >= 0) {
                for (int i = 0; i < 5; i++) {
                    teclasActivas[i] = false;
                    teclasAlternas[i] = false;
                }
                esperandoSoltar = true;
                avisoReto = L"";
            }
            if (logica->consumirGolpe()) shakeTicks = 10;
            if (shakeTicks > 0) shakeTicks--;
            if (vueloTicks > 0 && logica->getFlorTicks() == 0) {
                vueloTicks--;
                if (vueloTicks == 0 && cantidadHUD < logica->getRecuerdos()) {
                    cantidadHUD++;
                    pnlEstadoNivel3->Invalidate();
                }
            }
            lblEstadoNivel3->Text = L"PENELOPE  |  Recuerdos " +
                logica->getRecuerdos().ToString() + L"/3  |  Tiempo " +
                logica->getTiempo().ToString() + L" s   Calma " +
                gcnew String(L'\u2665', logica->getCalma());
            if (logica->getUsosVoz() == 0)
                lblAccionNivel3->Text = L"Flechas/WASD: mover    Voz agotada";
            else if (logica->getVozEspera() == 0)
                lblAccionNivel3->Text = L"Flechas/WASD: mover    Espacio: alejar a Boylan (" +
                    logica->getUsosVoz().ToString() + L" usos)";
            else
                lblAccionNivel3->Text = L"Flechas/WASD: mover    Voz: " +
                    logica->getUsosVoz().ToString() + L" usos, espera " +
                    logica->getVozEspera().ToString() + L" s";
            pnlSpriteNivel3->Invalidate();
            if (logica->perdio()) {
                finalPendiente = true;
                mostrarTexto(L"Molly pierde la calma o se acaba la noche.\nYOU LOST\nEnter: volver al menu.");
                return;
            }
            if (logica->gano()) {
                finalPendiente = true;
                mostrarTexto(L"Molly recupera su voz. Boylan deja de ser solo un enemigo, "
                    L"y Leopold escucha una historia que no puede contar por ella.\n"
                    L"Enter: continuar a la reflexion final.");
                return;
            }
        }
        System::Void dibujarNivel(Object^ sender, PaintEventArgs^ e) {
            if (pnlSpriteNivel3->Width <= 0 ||
                pnlSpriteNivel3->Height <= 0) return;
            Graphics^ g = e->Graphics;
            g->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
            g->ScaleTransform(pnlSpriteNivel3->Width / 1000.0f,
                              pnlSpriteNivel3->Height / 640.0f);
            if (shakeTicks > 0) g->TranslateTransform(shakeTicks % 2 == 0 ? 3.0f : -3.0f, 0.0f);
            if (fondo != nullptr) g->DrawImage(fondo, Rectangle(0, 0, 1000, 640));
            if (logica != nullptr) logica->dibujar(g, imagenMolly, imagenBoylan, imagenPistas, imagenLeopold);
            if (shakeTicks > 0) g->TranslateTransform(shakeTicks % 2 == 0 ? -3.0f : 3.0f, 0.0f);
            SolidBrush^ sombra = gcnew SolidBrush(Color::FromArgb(200, 25, 17, 30));
            System::Drawing::Font^ titulo = gcnew System::Drawing::Font(L"Segoe UI", 15, FontStyle::Bold);
            System::Drawing::Font^ ayuda = gcnew System::Drawing::Font(L"Segoe UI", 12);
            bool hayTexto = textoPantalla != L"";
            bool revelacion = !hayTexto && logica != nullptr && logica->getFlorTicks() > 0;
            if (revelacion) {
                SolidBrush^ dorado = gcnew SolidBrush(Color::FromArgb(75, 255, 196, 40));
                g->FillRectangle(dorado, 0, 80, 1000, 560); delete dorado;
                g->FillRectangle(sombra, 155, 260, 690, 105);
                g->DrawString(L"MI VOZ TAMBIEN CUENTA ESTA HISTORIA", titulo,
                    Brushes::Gold, 235.0f, 276.0f);
                g->DrawString(L"El pasado vuelve, pero Molly puede elegir su camino.",
                    ayuda, Brushes::White, 245.0f, 320.0f);
            }
            if (vueloTicks > 0 && !pausado && !revelacion) {
                int destinoX = (pnlEstadoNivel3->Width - 385 + cantidadHUD * 42 + 18)
                    * 1000 / pnlSpriteNivel3->Width;
                int destinoY = 36 * 640 / pnlSpriteNivel3->Height;
                int x = vueloX + (24 - vueloTicks) * (destinoX - vueloX) / 24;
                int y = vueloY + (24 - vueloTicks) * (destinoY - vueloY) / 24;
                int anchoPista = imagenPistas->Width / 3;
                g->DrawImage(imagenPistas, Rectangle(x, y, 27, 27),
                    Rectangle(vueloIndice * anchoPista, 0, anchoPista, imagenPistas->Height),
                    GraphicsUnit::Pixel);
            }
            if (logica != nullptr && logica->getRetoActivo() >= 0 && !pausado &&
                !hayTexto && !revelacion) {
                g->FillRectangle(sombra, 150, 210, 700, 230);
                g->DrawString(L"ORDENA EL RECUERDO", titulo, Brushes::White, 320.0f, 230.0f);
                String^ secuencia = L"";
                for (int i = 0; i < 4; i++) {
                    Direccion d = logica->teclaEsperada(i);
                    if (d == Arriba) secuencia += L"ARRIBA";
                    if (d == Abajo) secuencia += L"ABAJO";
                    if (d == Izquierda) secuencia += L"IZQUIERDA";
                    if (d == Derecha) secuencia += L"DERECHA";
                    if (i < 3) secuencia += L" - ";
                }
                g->DrawString(secuencia, ayuda, Brushes::Wheat, 180.0f, 300.0f);
                String^ avance = L"Flechas correctas: " +
                    logica->getPaso().ToString() + L"/4. Un error resta calma.";
                g->DrawString(avance, ayuda, Brushes::White, 260.0f, 365.0f);
                g->DrawString(avisoReto, ayuda, Brushes::OrangeRed, 260.0f, 398.0f);
            } else if (revelacion) {
                // Durante la revelacion no mostramos indicaciones encima del texto.
            } else if (logica != nullptr && logica->getAvisoPuerta() && !pausado && !hayTexto) {
                g->FillRectangle(sombra, 170, 545, 660, 55);
                g->DrawString(L"La puerta necesita 100 de confianza con Leopold",
                    ayuda, Brushes::Gold, 245.0f, 560.0f);
            } else if (logica != nullptr && logica->getRecuerdos() == 3 && !pausado && !hayTexto) {
                g->FillRectangle(sombra, 245, 550, 510, 52);
                g->DrawString(L"Vuelve a la puerta izquierda", titulo,
                              Brushes::White, 320.0f, 560.0f);
            }
            if (logica != nullptr && logica->getRecuerdos() == 3 &&
                logica->getConfianza() >= 100 && !revelacion && !hayTexto && !pausado)
                g->DrawString(L"Yo tambi\u00e9n escrib\u00ed cartas que nadie ley\u00f3.", ayuda,
                    Brushes::White, 490.0f, 520.0f);
            if (logica != nullptr && logica->cercaDeLeopold() &&
                logica->getRetoActivo() < 0 && !pausado && !revelacion && !hayTexto) {
                int x = logica->getLeopoldX() - 65;
                int y = logica->getLeopoldY() - 30;
                if (x < 120) x = 120;
                if (x > 760) x = 760;
                if (y < 115) y = 115;
                g->DrawString(L"E: hablar con Leopold", ayuda, Brushes::Gold,
                    (float)x, (float)y);
            }
            if (hayTexto) {
                bool textoLargo = dialogoActivo || textoPantalla->Length > 170;
                int y = textoLargo ? 165 : 240;
                int alto = textoLargo ? 330 : 160;
                g->FillRectangle(sombra, 90, y, 820, alto);
                g->DrawRectangle(Pens::Gold, 90, y, 820, alto);
                g->DrawString(textoPantalla, ayuda, Brushes::White,
                    RectangleF(112, (float)(y + 24), 775, (float)(alto - 40)));
            }
            delete ayuda; delete titulo; delete sombra;
        }
        System::Void dibujarBarra(Object^ sender, PaintEventArgs^ e) {
            if (logica == nullptr) return;
            if (imagenPistas != nullptr) {
                e->Graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
                int anchoPista = imagenPistas->Width / 3;
                int inicio = pnlEstadoNivel3->Width - 385;
                for (int i = 0; i < cantidadHUD; i++) {
                    int indice = logica->getPistaObtenida(i);
                    e->Graphics->DrawImage(imagenPistas,
                        Rectangle(inicio + i * 42, 17, 36, 36),
                        Rectangle(indice * anchoPista, 0, anchoPista, imagenPistas->Height),
                        GraphicsUnit::Pixel);
                }
            }
            int x = pnlEstadoNivel3->Width - 215;
            e->Graphics->DrawRectangle(Pens::Gold, x, 20, 190, 22);
            e->Graphics->FillRectangle(Brushes::Goldenrod, x + 2, 22,
                186 * logica->getConfianza() / 100, 18);
            e->Graphics->DrawString(L"Confianza " + logica->getConfianza().ToString() + L"/100",
                this->Font, Brushes::White, (float)x, 48.0f);
        }
        System::Void recuerdoCompleto(int indice) {
            String^ recuerdo;
            if (indice == 0) {
                recuerdo = L"La musica tambien cuenta la historia de Molly.";
            } else if (indice == 1) {
                recuerdo = L"Boylan tiene su version; Molly conserva la suya.";
            } else {
                recuerdo = L"El pasado vuelve, pero Molly puede elegir su camino.";
            }
            vueloTicks = 24;
            vueloIndice = indice;
            vueloX = indice == 0 ? 245 : indice == 1 ? 535 : 845;
            vueloY = indice == 0 ? 355 : indice == 1 ? 385 : 455;
            lblEstadoNivel3->Text = L"PENELOPE  |  Recuerdos " +
                logica->getRecuerdos().ToString() + L"/3  |  Tiempo " +
                logica->getTiempo().ToString() + L" s   Calma " +
                gcnew String(L'\u2665', logica->getCalma());
            if (indice != 2) mostrarTexto(recuerdo + L"\n\nEnter: continuar");
            else pnlSpriteNivel3->Invalidate();
        }
        System::Void teclaAbajo(Object^ sender, KeyEventArgs^ e) {
            if (pausado) {
                if (dialogoActivo) {
                    int opcion = -1;
                    if (e->KeyCode == Keys::D1 || e->KeyCode == Keys::NumPad1)
                        opcion = 0;
                    else if (e->KeyCode == Keys::D2 || e->KeyCode == Keys::NumPad2)
                        opcion = 1;
                    else if (e->KeyCode == Keys::D3 || e->KeyCode == Keys::NumPad3)
                        opcion = 2;
                    if (opcion >= 0) {
                        logica->resolverDialogo(opcion);
                        pnlEstadoNivel3->Invalidate();
                        dialogoActivo = false;
                        if (logica->perdio()) {
                            finalPendiente = true;
                            mostrarTexto(L"Molly pierde la calma.\nYOU LOST\nEnter: volver al menu.");
                            return;
                        }
                        cerrarTexto();
                    }
                } else if (e->KeyCode == Keys::Enter) cerrarTexto();
                return;
            }
            if (logica == nullptr || logica->gano() || logica->perdio()) return;
            if (e->KeyCode == Keys::E) {
                if (!ePresionada) {
                    ePresionada = true;
                    mostrarDialogo();
                }
                return;
            }
            if (e->KeyCode == Keys::Space) {
                if (!espacioPresionado) {
                    espacioPresionado = true;
                    if (logica->usarVoz()) pnlSpriteNivel3->Invalidate();
                }
                return;
            }
            Direccion tecla = direccionDeTecla(e->KeyCode);
            if (logica->getRetoActivo() >= 0) {
                if (esperandoSoltar || tecla == Ninguno) return;
                esperandoSoltar = true;
                int indice = logica->getRetoActivo();
                int resultado = logica->probarTecla(tecla);
                if (resultado == -1) {
                    avisoReto = L"Orden incorrecto. Intenta de nuevo.";
                    shakeTicks = 10;
                }
                else avisoReto = L"";
                if (resultado == 2) recuerdoCompleto(indice);
                if (resultado == -2) {
                    finalPendiente = true;
                    mostrarTexto(L"Molly pierde la calma.\nYOU LOST\nEnter: volver al menu.");
                    return;
                }
                pnlSpriteNivel3->Invalidate();
                return;
            }
            if (tecla != Ninguno) {
                bool alternativa = e->KeyCode == Keys::W || e->KeyCode == Keys::A ||
                    e->KeyCode == Keys::S || e->KeyCode == Keys::D;
                if (alternativa) teclasAlternas[tecla] = true;
                else teclasActivas[tecla] = true;
            }
        }
        System::Void teclaArriba(Object^ sender, KeyEventArgs^ e) {
            if (e->KeyCode == Keys::E) ePresionada = false;
            if (e->KeyCode == Keys::Space) espacioPresionado = false;
            Direccion tecla = direccionDeTecla(e->KeyCode);
            if (tecla != Ninguno) {
                esperandoSoltar = false;
                bool alternativa = e->KeyCode == Keys::W || e->KeyCode == Keys::A ||
                    e->KeyCode == Keys::S || e->KeyCode == Keys::D;
                if (alternativa) teclasAlternas[tecla] = false;
                else teclasActivas[tecla] = false;
            }
        }
    private: System::Void pnlSpriteNivel3_Click(System::Object^ sender, System::EventArgs^ e) {
    }
};
}
