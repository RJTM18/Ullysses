#pragma once

namespace Ullyses {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for FrmInstrucciones
	/// </summary>
	public ref class FrmInstrucciones : public System::Windows::Forms::Form
	{
	private:

	public:
		FrmInstrucciones(void)
		{
			InitializeComponent();
			this->WindowState = FormWindowState::Maximized;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;

			pictureBox1->SizeMode = PictureBoxSizeMode::StretchImage;

			// Configurar imagenes y textos
			configurar(picBotones, 170, 170);
			configurar(picMouse, 750, 170);
			configurar(label1, 380, 70);
			configurar(label2, 50, 420);
			configurar(label3, 630, 420);

			label2->Size = Drawing::Size(500, 400);
			label3->Size = Drawing::Size(500, 400);

			label2->TextAlign = ContentAlignment::TopCenter;
			label3->TextAlign = ContentAlignment::TopCenter;
		}

		void configurar(Control^ control, int x, int y)
		{
			control->Parent = pictureBox1;
			control->BackColor = Color::Transparent;
			control->Location = Point(x, y);
		}
	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~FrmInstrucciones()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	protected:
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::PictureBox^ picBotones;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::PictureBox^ picMouse;





	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(FrmInstrucciones::typeid));
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->picMouse = (gcnew System::Windows::Forms::PictureBox());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->picBotones = (gcnew System::Windows::Forms::PictureBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picMouse))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picBotones))->BeginInit();
			this->SuspendLayout();
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->Location = System::Drawing::Point(181, 12);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(1571, 1083);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			this->pictureBox1->Click += gcnew System::EventHandler(this, &FrmInstrucciones::pictureBox1_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Garamond", 22.2F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(591, 123);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(395, 42);
			this->label1->TabIndex = 1;
			this->label1->Text = L"Instrucciones de Ullyses";
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->label3);
			this->panel1->Controls->Add(this->picMouse);
			this->panel1->Controls->Add(this->label2);
			this->panel1->Controls->Add(this->picBotones);
			this->panel1->Controls->Add(this->label1);
			this->panel1->Controls->Add(this->pictureBox1);
			this->panel1->Location = System::Drawing::Point(-3, -5);
			this->panel1->Margin = System::Windows::Forms::Padding(4);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1822, 1098);
			this->panel1->TabIndex = 0;
			this->panel1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &FrmInstrucciones::panel1_Paint);
			// 
			// label3
			// 
			this->label3->Font = (gcnew System::Drawing::Font(L"Garamond", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->Location = System::Drawing::Point(864, 413);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(310, 425);
			this->label3->TabIndex = 5;
			this->label3->Text = resources->GetString(L"label3.Text");
			// 
			// picMouse
			// 
			this->picMouse->BackColor = System::Drawing::Color::Transparent;
			this->picMouse->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"picMouse.Image")));
			this->picMouse->Location = System::Drawing::Point(888, 183);
			this->picMouse->Name = L"picMouse";
			this->picMouse->Size = System::Drawing::Size(237, 213);
			this->picMouse->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->picMouse->TabIndex = 4;
			this->picMouse->TabStop = false;
			// 
			// label2
			// 
			this->label2->Font = (gcnew System::Drawing::Font(L"Garamond", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(400, 413);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(310, 456);
			this->label2->TabIndex = 3;
			this->label2->Text = resources->GetString(L"label2.Text");
			// 
			// picBotones
			// 
			this->picBotones->BackColor = System::Drawing::Color::Transparent;
			this->picBotones->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"picBotones.Image")));
			this->picBotones->Location = System::Drawing::Point(406, 183);
			this->picBotones->Name = L"picBotones";
			this->picBotones->Size = System::Drawing::Size(237, 213);
			this->picBotones->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->picBotones->TabIndex = 2;
			this->picBotones->TabStop = false;
			// 
			// FrmInstrucciones
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1870, 1093);
			this->Controls->Add(this->panel1);
			this->Margin = System::Windows::Forms::Padding(4);
			this->Name = L"FrmInstrucciones";
			this->Text = L"FrmInstrucciones";
			this->Load += gcnew System::EventHandler(this, &FrmInstrucciones::FrmInstrucciones_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picMouse))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picBotones))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void FrmInstrucciones_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void panel1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
	}
	private: System::Void pictureBox1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
};
}
