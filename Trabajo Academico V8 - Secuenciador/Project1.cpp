//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
#include <tchar.h>
//---------------------------------------------------------------------------
USEFORM("SimSeny\ss_visual_signal.cpp", F_signaled);
USEFORM("SimSeny\ss_visual_niusb6008.cpp", F_niusb6008);
USEFORM("Salir.cpp", Form2);
USEFORM("Main.cpp", Form1);
USEFORM("ConfigManual.cpp", FormConfig);
USEFORM("Pausa.cpp", Form3);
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
