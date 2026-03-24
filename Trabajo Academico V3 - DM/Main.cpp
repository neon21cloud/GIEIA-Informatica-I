//---------------------------------------------------------------------------

// RESPECTO A V1, LOS VALORES SIMULADOS CAMBIAN POR LLAMADAS AL PI

//---------------------------------------------------------------------------


#include <vcl.h>
#pragma hdrstop

#include "Main.h"
#include "Unit2.h"
#include "Process.h"

#pragma package(smart_init)
#pragma resource "*.dfm"

// CONSTRUCTOR (FORM)
//---------------------------------------------------------------------------
TForm1 *Form1;

__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	RadioGroup1->ItemIndex = 0;  	// Marca Automático visualmente al arrancar
}



// CAMBIO DE MODO (RADIO GROUP)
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
	// Inicializamos la tarjeta DAQ
	process_init();

	SistemaEnMarcha = true;

	// Cambio imagen bonmbilla
	Image1->Visible = false;
	Image2->Visible = true;

	// Arrancar todo lo demás
	Timer1->Enabled = true;

}


//---------------------------------------------------------------------------
void __fastcall TForm1::Button2Click(TObject *Sender)    	//BOTON PARAR
{
	// Devolver imagen original
	Image2->Visible = false;
	Image1->Visible = true;

	// No reinicia indicadores, solo el estado
	SistemaEnMarcha = false;
	Timer1->Enabled = false;

	// Apagamos salidas de la tarjeta por seguridad al parar
    process_write_clasificador(NINGUNO);
	process_write_AO0(0.0);


	// futuro boton reset:
	// Shape10->Brush->Color = clWhite;
	// Shape11->Brush->Color = clWhite;
	// Shape12->Brush->Color = clWhite;
	// Label19->Caption = "NO";
	// Label22->Caption = "0";

	/*
	Shape9->Brush->Color = clSilver;
    Shape10->Brush->Color = clWhite;
    Shape11->Brush->Color = clWhite;
    Shape12->Brush->Color = clWhite;
    Label19->Caption = "---";
    Label22->Caption = "0 V";
    Label12->Caption = "0 g";
	ProgressBar1->Position = 0;
	*/

}


//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)   // BOTON SALIR
{
   Form2->Show();
}


// Timer: cerebro del sistema
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)    // LOGICA PRINCIPAL
{
	if (!SistemaEnMarcha)
		return;


	// SI EL SISTEMA ESTÁ EN MARCHA:


	// PASO 1: LEER SENSOR DE PRESENCIA DESDE LA TARJETA
	TStatusPresencia estadoPresencia = process_read_presencia_sensor();      // Lectura presencia de la tarjeta
	bool hayProducto = (estadoPresencia == PRESENCIA_SI);

	// SI NO HAY PRODUCTO, todo se pone a 0
	if (!hayProducto)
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

        // Apagar salidas físicas de la tarjeta
        process_write_clasificador(NINGUNO);
        process_write_AO0(0.0);

		return;
	}

	// SI SE DETECTA PRODUCTO
	// PASO 2: LEER PESO DESDE LA TARJETA

	int peso = process_read_peso();                                      // Lectura peso de la tarjeta

	Label19->Caption = "SI";              									// Etiqueta Producto
	Shape9->Brush->Color = static_cast<TColor>(RGB(255,215,0));      		// Color presencia Producto
	Label12->Caption = IntToStr(peso) + " g";                               // Etiqueta Peso



	// Logica segun el modo:

	// ----------------------------------------------------------------------
	// MODO AUTOMÁTICO
	// ----------------------------------------------------------------------
	if (ModoAutomatico)
	{
		// Cálculo lineal de voltaje y representacion
		double voltajeSalida = (peso / 5000.0) * 5.0;
		Label22->Caption = FloatToStrF(voltajeSalida, ffFixed, 6, 2) + " V";        // Hasta 6 digitos fijos con dos decimales
		ProgressBar1->Position = (int)(voltajeSalida * 20);   			// 5V * 20 = 100 (máximo de ProgressBar)

		// Determinar categoria
		TStatusClasificador categoria = NINGUNO; 						// Por defecto, no hay

		// Actualización de categoría: Primero todos los indicadores reinician
		Shape10->Brush->Color = clWhite;
		Shape11->Brush->Color = clWhite;
		Shape12->Brush->Color = clWhite;

		if (peso < 1500) {
			categoria = LIGERO;
			Shape10->Brush->Color = static_cast<TColor>(RGB(255,215,0));      		// Indicador Ligero
		}
		else if (peso < 3500) {
			categoria = MEDIO;
			Shape11->Brush->Color = static_cast<TColor>(RGB(255,215,0));      		// Indicador Medio
		}
		else {
			categoria = PESADO;
			Shape12->Brush->Color = static_cast<TColor>(RGB(255,215,0));      	    // Indicador Pesado
		}


        // Actuar segun clasificacion (pistones y salida de tension)
		process_write_AO0(peso);                                                    // pasar a la salida analogica el valor del peso
        process_write_clasificador(categoria); 										// Activar pistón correspondiente

		return;
	}

	else
	{
	// -----------------------------------------------------
	// MODO MANUAL
	// -----------------------------------------------------

	// Salida analógica y desvios desactivados en manual
	Label22->Caption = "--";
	process_write_AO0(0.0);
	process_write_clasificador(NINGUNO);

	// Obtener rangos definidos por el usuario

	try { // Usamos try/catch por si no se escribe nada o se escriben letras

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

	} catch (...) {
		// Si hay error en los números, no hacemos nada
	}


	}

}

//---------------------------------------------------------------------------
