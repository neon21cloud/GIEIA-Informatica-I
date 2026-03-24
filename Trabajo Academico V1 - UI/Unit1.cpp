//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include "Unit2.h"
#include <Vcl.Graphics.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <System.UITypes.hpp>

#pragma package(smart_init)
#pragma resource "*.dfm"
using namespace System::Uitypes;

//---------------------------------------------------------------------------
//TForm1 *Form1;
//__fastcall TForm1::TForm1(TComponent* Owner)
//	: TForm(Owner) {}
//void __fastcall TForm1::Edit1Change(TObject *Sender)
//{}

TForm1 *Form1;

__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	RadioGroup1->ItemIndex = 0;  	// Marca Automático visualmente al arrancar
}

void __fastcall TForm1::Edit1Change(TObject *Sender)
{ 									// vacío
}


//---------------------------------------------------------------------------
void __fastcall TForm1::RadioGroup1Click(TObject *Sender)  // INICIAR EN AUTO
{
	if (RadioGroup1->ItemIndex == 0)
		ModoAutomatico = true;    //Por defecto empieza aquí (declarado en .h)
	else
		ModoAutomatico = false;

}


//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)    	//BOTON COMENZAR
{
SistemaEnMarcha = true;

	// Cambio imagen bonmbilla
	Image1->Visible = false;
	Image2->Visible = true;

	// Arrancar todo lo demás
	SistemaEnMarcha = true;
	Timer1->Enabled = true;

}


//---------------------------------------------------------------------------
void __fastcall TForm1::Button2Click(TObject *Sender)    //BOTON PARAR
{
	// Devolver imagen original
	Image2->Visible = false;
	Image1->Visible = true;

	// No reinicia indicadores, solo el estado
	SistemaEnMarcha = false;
	Timer1->Enabled = false;

	// futuro boton reset:
	// Shape10->Brush->Color = clWhite;
	// Shape11->Brush->Color = clWhite;
	// Shape12->Brush->Color = clWhite;
	// Label19->Caption = "NO";
	// Label22->Caption = "0";

}


//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)   // BOTON SALIR
{
   Form2->Show();
}


//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)    // LOGICA PRINCIPAL
{
	if (!SistemaEnMarcha)
		return;

	int peso;
	float voltaje;   							   // 0-5 V
	bool presente;


	// SI EL SISTEMA ESTÁ EN MARCHA, SE SIMULAN PRODUCTOS
	// VALORES DE PESO ALEATORIOS
	// Generar presencia aleatoria (ej: 60%)
	presente = (random(100) < 60);

	// SI NO HAY PRODUCTO, todo se pone a 0
	if (!presente)
	{
		Label19->Caption = "NO";              		// Etiqueta Producto
		Shape9->Brush->Color = clSilver;      		// Color presencia Producto

		// Categorías de peso apagadas
		Shape10->Brush->Color = clWhite;
		Shape11->Brush->Color = clWhite;
		Shape12->Brush->Color = clWhite;

		Label12->Caption = "0";                     // Etiqueta Peso
		ProgressBar1->Position = 0;                 // Barra de tensión a 0

		if (ModoAutomatico)
			Label22->Caption = "0";     				// Sin producto → voltaje 0 en automático
		else
			Label22->Caption = "--";    				// Sin producto → -- en manual

		return;
	}

	// SI SE DETECTA PRODUCTO
	Label19->Caption = "SI";              									// Etiqueta Producto
	Shape9->Brush->Color = static_cast<TColor>(RGB(255,215,0));      		// Color presencia Producto
	peso = random(5001);                            						// Peso aleatorio entre 0 y 5000 g
	Label12->Caption = IntToStr(peso) + " g";                               // Etiqueta Peso


	// ----------------------------------------------------------------------
	// MODO AUTOMÁTICO
	// ----------------------------------------------------------------------
	if (ModoAutomatico)
	{
		// Cálculo lineal de voltaje
		double v = (peso / 5000.0) * 5.0;
		Label22->Caption = FloatToStrF(v, ffFixed, 6, 2) + " V";        //Hasta 6 digitos fijos con dos decimales
		ProgressBar1->Position = v * 20;   // 5V * 20 = 100 (máximo de ProgressBar)

		// Actualización de categoría: Primero todos los indicadores reinician
		Shape10->Brush->Color = clWhite;
		Shape11->Brush->Color = clWhite;
		Shape12->Brush->Color = clWhite;

        if (peso < 1500)
			Shape10->Brush->Color = static_cast<TColor>(RGB(255,215,0));      		// Indicador Ligero
		else if (peso < 3500)
			Shape11->Brush->Color = static_cast<TColor>(RGB(255,215,0));      		// Indicador Medio
		else
			Shape12->Brush->Color = static_cast<TColor>(RGB(255,215,0));      	    // Indicador Pesado

		return;
    }

	// -----------------------------------------------------
	// MODO MANUAL
	// -----------------------------------------------------

	// Salida analógica desactivada en manual
	Label22->Caption = "--";

	// Obtener rangos definidos por el usuario
	int Lmin = StrToInt(Edit1->Text);
	int Lmax = StrToInt(Edit2->Text);

	int Mmin = StrToInt(Edit3->Text);
	int Mmax = StrToInt(Edit4->Text);

	int Pmin = StrToInt(Edit5->Text);
	int Pmax = StrToInt(Edit6->Text);

	// Actualización de categoría: Primero todos los indicadores reinician
	Shape10->Brush->Color = clWhite; // Ligero
	Shape11->Brush->Color = clWhite; // Medio
	Shape12->Brush->Color = clWhite; // Pesado

	// En manual, si no entra en ninguno, se queda blanco
	if (peso >= Lmin && peso <= Lmax)
	{Shape10->Brush->Color = static_cast<TColor>(RGB(255,215,0));}
	else if (peso >= Mmin && peso <= Mmax)
	{Shape11->Brush->Color = static_cast<TColor>(RGB(255,215,0));}
	else if (peso >= Pmin && peso <= Pmax)
	{Shape12->Brush->Color = static_cast<TColor>(RGB(255,215,0));}

}

//---------------------------------------------------------------------------

// COSAS A MEJORAR:

/*
EN LOS EDITS: Al cambiar entre automatico y manual, que cambien los valores de edit visual y funcionalmente.
Es decir, al estar en automatico se muestren los valores de rango 0-1499, 1500-3499 y 3500-5000 en sus campos TEdit propiedad Text.
Al cambiar a Manual, el primer cambio lo dejará igual, pero cuando se escriban los valores nuevos,
se deben registrar todas las casillas y almacenar los valores. Al cambiar de vuelta a auto, se muestran los valores auto.
Al volver a manual, se devuelven los valores de la ultima configuracion manual.
Ahora mismo, cuando los cambias, se queda lo que has puesto para siempre.
Si vuelves a automatico, se muestran los valores manuales aunque la funcion sea automatica.

Hay que crear cierto control de errores.
Crear pop up message para los umbrales de peso.
Si los valores maximo o minimo de un rango de peso solapa con los de otro, aparece un pop up que dice que no puedes hacer eso y vuelvas a probar,
dejando los valores que habia antes sin alterar.
Si pones algo que no sean numeros, que salte el pop up tambien.
Pero que no se rompa la ejecucion que es lo que está pasando ahora cuando detecta texto en el campo edit:
Project Project1.exe raised exception class EConvertError with message ''' is not a valid integer value'.

Extra: crear menu para guardar valores manuales preestablecidos.
*/

