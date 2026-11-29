#pragma once

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Runtime::InteropServices;

public ref class Musica {
private:
	[DllImport("winmm.dll", CharSet = CharSet::Unicode)]
		static int mciSendString(String^ comando, StringBuilder^ retorno, int largo, IntPtr callback);

	bool AcasoMusicaEstaSonando;

public:
	Musica() { AcasoMusicaEstaSonando = false; }

	void reproducir(String^ archivo) {
		detener();
		String^ ruta = archivo;
		if (!File::Exists(ruta))
			return;

		mciSendString("open \"" + ruta + "\" type mpegvideo alias musicafondo", nullptr, 0, IntPtr::Zero);
		mciSendString("setaudio musicafondo volume to 350", nullptr, 0, IntPtr::Zero);
		mciSendString("play musicafondo repeat", nullptr, 0, IntPtr::Zero);
		AcasoMusicaEstaSonando = true;
	};

	void pausar() {
		if (AcasoMusicaEstaSonando) mciSendString("pause musicafondo", nullptr, 0, IntPtr::Zero);
	};

	void continuar() {
		if (AcasoMusicaEstaSonando) mciSendString("resume musicafondo", nullptr, 0, IntPtr::Zero);
	};

	void detener() {
		if (!AcasoMusicaEstaSonando) return;
		mciSendString("stop musicafondo", nullptr, 0, IntPtr::Zero);
		mciSendString("close musicafondo", nullptr, 0, IntPtr::Zero);
		AcasoMusicaEstaSonando = false;
	};
};
