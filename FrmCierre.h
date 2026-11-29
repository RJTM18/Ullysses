#pragma once

namespace Ullyses {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    public ref class FrmCierre : public Form {
        Label^ lblTitulo;
        Label^ lblRelato;
        Label^ lblPregunta;
        Label^ lblMotivo;
        Label^ lblCambio;
        Label^ lblAviso;
        Label^ lblEpilogo;
        Label^ lblVictoria;
        Button^ btnLeopold;
        Button^ btnStephen;
        Button^ btnMolly;
        Button^ btnFinalizar;
        TextBox^ txtMotivo;
        ComboBox^ cmbCambio;
        String^ eleccion;
        String^ justificacion;
        bool cierreMostrado;
        System::ComponentModel::Container^ components;

    public:
        FrmCierre(void) {
            eleccion = L"";
            justificacion = L"";
            cierreMostrado = false;
            InitializeComponent();
        }

    protected:
        ~FrmCierre() {
            if (components) delete components;
        }

    private:
#pragma region Windows Form Designer generated code
        void InitializeComponent(void) {
            this->components = gcnew System::ComponentModel::Container();
            this->lblTitulo = gcnew Label();
            this->lblRelato = gcnew Label();
            this->lblPregunta = gcnew Label();
            this->lblMotivo = gcnew Label();
            this->lblCambio = gcnew Label();
            this->lblAviso = gcnew Label();
            this->lblEpilogo = gcnew Label();
            this->lblVictoria = gcnew Label();
            this->btnLeopold = gcnew Button();
            this->btnStephen = gcnew Button();
            this->btnMolly = gcnew Button();
            this->btnFinalizar = gcnew Button();
            this->txtMotivo = gcnew TextBox();
            this->cmbCambio = gcnew ComboBox();
            this->SuspendLayout();

            this->ClientSize = System::Drawing::Size(900, 650);
            this->Name = L"FrmCierre";
            this->Text = L"Ullysses - Reflexión final";
            this->BackColor = Color::FromArgb(25, 17, 30);
            this->ForeColor = Color::Wheat;
            this->StartPosition = FormStartPosition::CenterScreen;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

            this->lblTitulo->Bounds = Rectangle(45, 25, 810, 50);
            this->lblTitulo->Font = gcnew System::Drawing::Font(L"Segoe UI", 22, FontStyle::Bold);
            this->lblTitulo->ForeColor = Color::Gold;
            this->lblTitulo->Text = L"Tres miradas, una historia";

            this->lblRelato->Bounds = Rectangle(50, 90, 800, 120);
            this->lblRelato->Font = gcnew System::Drawing::Font(L"Segoe UI", 13);
            this->lblRelato->Text = L"Leopold caminó por Dublín y aprendió a escuchar incluso aquello que le incomodaba. "
                L"Stephen buscó palabras para comprenderse y hallar un lugar. "
                L"Molly recuperó su voz y eligió cómo contar su propia vida. "
                L"Los tres vivieron el mismo día, pero ninguno vio la historia completa.";

            this->lblPregunta->Bounds = Rectangle(50, 220, 800, 35);
            this->lblPregunta->Font = gcnew System::Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            this->lblPregunta->Text = L"¿Con cuál de los tres personajes te identificaste más?";

            this->btnLeopold->Bounds = Rectangle(95, 265, 200, 48);
            this->btnLeopold->Text = L"Leopold";
            this->btnLeopold->Click += gcnew EventHandler(this, &FrmCierre::elegirLeopold);

            this->btnStephen->Bounds = Rectangle(350, 265, 200, 48);
            this->btnStephen->Text = L"Stephen";
            this->btnStephen->Click += gcnew EventHandler(this, &FrmCierre::elegirStephen);

            this->btnMolly->Bounds = Rectangle(605, 265, 200, 48);
            this->btnMolly->Text = L"Molly";
            this->btnMolly->Click += gcnew EventHandler(this, &FrmCierre::elegirMolly);

            this->lblMotivo->Bounds = Rectangle(50, 329, 800, 28);
            this->lblMotivo->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->lblMotivo->Text = L"¿Por qué te identificaste con ese personaje?";
            this->txtMotivo->Bounds = Rectangle(50, 361, 800, 72);
            this->txtMotivo->Multiline = true;
            this->txtMotivo->MaxLength = 400;
            this->txtMotivo->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);

            this->lblCambio->Bounds = Rectangle(50, 448, 800, 28);
            this->lblCambio->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->lblCambio->Text = L"¿Cambió tu manera de entender la historia después de jugar?";
            this->cmbCambio->Bounds = Rectangle(50, 481, 200, 32);
            this->cmbCambio->DropDownStyle = ComboBoxStyle::DropDownList;
            this->cmbCambio->Items->Add(L"Sí");
            this->cmbCambio->Items->Add(L"No");
            this->cmbCambio->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);

            this->lblAviso->Bounds = Rectangle(280, 482, 570, 36);
            this->lblAviso->ForeColor = Color::Gold;
            this->lblAviso->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);

            this->lblEpilogo->Bounds = Rectangle(65, 237, 770, 175);
            this->lblEpilogo->Font = gcnew System::Drawing::Font(L"Segoe UI", 16);
            this->lblEpilogo->ForeColor = Color::Wheat;
            this->lblEpilogo->Visible = false;

            this->lblVictoria->Bounds = Rectangle(65, 435, 770, 70);
            this->lblVictoria->TextAlign = ContentAlignment::MiddleCenter;
            this->lblVictoria->Font = gcnew System::Drawing::Font(L"Segoe UI", 30, FontStyle::Bold);
            this->lblVictoria->ForeColor = Color::Gold;
            this->lblVictoria->Text = L"YOU WIN";
            this->lblVictoria->Visible = false;

            this->btnFinalizar->Bounds = Rectangle(335, 555, 230, 54);
            this->btnFinalizar->Text = L"Ver cierre";
            this->btnFinalizar->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            this->btnFinalizar->Click += gcnew EventHandler(this, &FrmCierre::finalizar);

            this->Controls->Add(this->lblTitulo);
            this->Controls->Add(this->lblRelato);
            this->Controls->Add(this->lblPregunta);
            this->Controls->Add(this->btnLeopold);
            this->Controls->Add(this->btnStephen);
            this->Controls->Add(this->btnMolly);
            this->Controls->Add(this->lblMotivo);
            this->Controls->Add(this->txtMotivo);
            this->Controls->Add(this->lblCambio);
            this->Controls->Add(this->cmbCambio);
            this->Controls->Add(this->lblAviso);
            this->Controls->Add(this->lblEpilogo);
            this->Controls->Add(this->lblVictoria);
            this->Controls->Add(this->btnFinalizar);
            this->ResumeLayout(false);
        }
#pragma endregion
        void seleccionar(String^ personaje) {
            eleccion = personaje;
            lblAviso->Text = L"Elegiste a " + personaje + L".";
        }

        void elegirLeopold(Object^ sender, EventArgs^ e) {
            seleccionar(L"Leopold");
        }
        void elegirStephen(Object^ sender, EventArgs^ e) {
            seleccionar(L"Stephen");
        }
        void elegirMolly(Object^ sender, EventArgs^ e) {
            seleccionar(L"Molly");
        }

        void finalizar(Object^ sender, EventArgs^ e) {
            if (cierreMostrado) {
                this->DialogResult = System::Windows::Forms::DialogResult::OK;
                this->Close();
                return;
            }
            if (eleccion == L"") {
                lblAviso->Text = L"Elige primero un personaje.";
                return;
            }
            if (txtMotivo->Text->Trim()->Length == 0) {
                lblAviso->Text = L"Escribe por qué lo elegiste.";
                return;
            }
            if (cmbCambio->SelectedIndex < 0) {
                lblAviso->Text = L"Indica si cambió tu mirada de la historia.";
                return;
            }
            justificacion = txtMotivo->Text->Trim();
            String^ epilogo;
            if (eleccion == L"Leopold")
                epilogo = L"Elegiste a Leopold. Escuchar otras versiones no borra las propias: "
                    L"permite descubrir cuánto faltaba por comprender.";
            else if (eleccion == L"Stephen")
                epilogo = L"Elegiste a Stephen. Buscar una voz y un lugar no se resuelve en un día, "
                    L"pero sus preguntas también forman parte de la historia.";
            else
                epilogo = L"Elegiste a Molly. Al recuperar su voz, Molly puede contar el mismo día "
                    L"desde sí misma y decidir qué hará después.";

            lblEpilogo->Text = epilogo + L"\n\n"
                L"Tu respuesta importa: una historia cambia según quién la cuenta y quién la escucha.";
            lblPregunta->Visible = false;
            btnLeopold->Visible = false;
            btnStephen->Visible = false;
            btnMolly->Visible = false;
            lblMotivo->Visible = false;
            txtMotivo->Visible = false;
            lblCambio->Visible = false;
            cmbCambio->Visible = false;
            lblAviso->Visible = false;
            lblEpilogo->Visible = true;
            lblVictoria->Visible = true;
            btnFinalizar->Text = L"Terminar juego";
            cierreMostrado = true;
        }
    };
}

