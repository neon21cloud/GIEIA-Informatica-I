//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Pausa.h"
#include "Main.h"
#include "Data.h"
#include "Process.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm3 *Form3;
//---------------------------------------------------------------------------
__fastcall TForm3::TForm3(TComponent* Owner)
	: TForm(Owner)
{
}


//---------------------------------------------------------------------------
// BOTÓN REINICIAR: Todo apagado y valores por defecto
//---------------------------------------------------------------------------

void __fastcall TForm3::Panel2Click(TObject *Sender)
{

    // Mensaje de reinicio según idioma
    String mensaje = "";
    TIdioma idioma = Data_Read_Idioma();

    if (idioma == ID_VALENCIANO)
		mensaje = "El sistema es reiniciarà als valors de fàbrica i romandrà detingut fins que es polse COMENÇAR.";
    else if (idioma == ID_INGLES)
        mensaje = "System will reset to factory settings and remain stopped until START is pressed.";
    else
		mensaje = "El sistema se reiniciará a los valores de fábrica y permanecerá detenido hasta que se pulse COMENZAR.";

	if (MessageDlg(mensaje, mtConfirmation, TMsgDlgButtons() << mbOK << mbCancel, 0) == mrOk) 		//tipo de mensaje, crear botones, parametro de ayuda (no hay)
	{
	// Solo si das OK reinicia:

	// Vuelta a Automático
	Data_Write_Modo_Automatico(true);

	Data_Write_Ligero_Min(0);    Data_Write_Ligero_Max(1499);
	Data_Write_Medio_Min(1500);  Data_Write_Medio_Max(3499);
	Data_Write_Pesado_Min(3500); Data_Write_Pesado_Max(5000);

	Form1->Edit1->Text = "0";    Form1->Edit2->Text = "1499";
	Form1->Edit3->Text = "1500"; Form1->Edit4->Text = "3499";
	Form1->Edit5->Text = "3500"; Form1->Edit6->Text = "5000";

	// Limpiamos estados actuales
	Data_Write_Clasificacion(NINGUNO);
	Data_Write_Voltios_Salida(0.0);

	// Resetear GUI del Main (Form1)
	Form1->RadioGroup1->ItemIndex = 0; // Visualmente a Auto

	Form1->Edit1->Enabled = false; Form1->Edit2->Enabled = false;
	Form1->Edit3->Enabled = false; Form1->Edit4->Enabled = false;
	Form1->Edit5->Enabled = false; Form1->Edit6->Enabled = false;

	// Limpiamos barras y etiquetas
	Form1->ProgressBar1->Position = 0;
	Form1->Label22->Caption = "0";
	Form1->Shape10->Brush->Color = clWhite;
	Form1->Shape11->Brush->Color = clWhite;
	Form1->Shape12->Brush->Color = clWhite;
	Form1->Label19->Caption = "NO";
	Form1->Shape9->Brush->Color = clSilver;
	Form1->Label12->Caption = "0";

	// Asegurar estado DETENIDO
	Form1->SistemaEnMarcha = false;
	Form1->Timer1->Enabled = false;       // Timer apagado
	Form1->Button2->Enabled = false;      // Volvemos a bloquear el botón de Pausa
	Form1->Image1->Visible = true;        // Bombilla apagada
	Form1->Image2->Visible = false;
	Form1->LblAvisoExceso->Visible = false;

	// Apagar salidas físicas por seguridad
	process_write_AO0(0.0);
	process_write_clasificador(NINGUNO);


	Form3->Close();

	}
}

//---------------------------------------------------------------------------
// BOTÓN REANUDAR: Continua tal cual
//---------------------------------------------------------------------------

void __fastcall TForm3::Panel1Click(TObject *Sender)
{

	//Recolocar los botones
	Form1->Button1->Enabled = false;      // bloquear comenzar
	Form1->Button2->Enabled = true;      // habilitar pausa

	//Reactivamos el sistema donde se quedó
	Form1->SistemaEnMarcha = true;
	Form1->Timer1->Enabled = true;

	//Bombilla Encendida
	Form1->Image1->Visible = false;
	Form1->Image2->Visible = true;


	Form3->Close();
}



