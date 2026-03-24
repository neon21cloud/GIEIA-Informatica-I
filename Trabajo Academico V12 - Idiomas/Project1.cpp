//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include <tchar.h>
//---------------------------------------------------------------------------
USEFORM("Salir.cpp", Form2);
USEFORM("torta.cpp", Form5);
USEFORM("SimSeny\ss_visual_signal.cpp", F_signaled);
USEFORM("SimSeny\ss_visual_niusb6008.cpp", F_niusb6008);
USEFORM("ConfigManual.cpp", FormConfig);
USEFORM("barras.cpp", Form4);
USEFORM("ayuda.cpp", Form7);
USEFORM("graf_treal.cpp", Form6);
USEFORM("Pausa.cpp", Form3);
USEFORM("Main.cpp", Form1);
USEFORM("ayuda_modo_manual.cpp", Form8);
//---------------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE, HINSTANCE, LPTSTR, int)
{
	try
	{
		Application->Initialize();
		Application->MainFormOnTaskBar = true;
		Application->CreateForm(__classid(TForm1), &Form1);
		Application->CreateForm(__classid(TForm2), &Form2);
		Application->CreateForm(__classid(TF_niusb6008), &F_niusb6008);
		Application->CreateForm(__classid(TF_signaled), &F_signaled);
		Application->CreateForm(__classid(TForm3), &Form3);
		Application->CreateForm(__classid(TFormConfig), &FormConfig);
		Application->CreateForm(__classid(TForm4), &Form4);
		Application->CreateForm(__classid(TForm5), &Form5);
		Application->CreateForm(__classid(TForm6), &Form6);
		Application->CreateForm(__classid(TForm7), &Form7);
		Application->CreateForm(__classid(TForm8), &Form8);
		Application->Run();
	}
	catch (Exception &exception)
	{
		Application->ShowException(&exception);
	}
	catch (...)
	{
		try
		{
			throw Exception("");
		}
		catch (Exception &exception)
		{
			Application->ShowException(&exception);
		}
	}
	return 0;
}
//---------------------------------------------------------------------------
