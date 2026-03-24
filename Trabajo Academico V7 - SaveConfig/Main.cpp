//============================================================================
// ----------------       EXPLICACION FLUJO DE DATOS         ----------------

/*
   RESUMEN:

   ** El "Main.cpp" actúa como logica principal.
   Coordina quién recoge los datos, quién los guarda y quién los ejecuta.

   ** Todos los valores que se tienen en cuenta tienen que haber salido de data.cpp
   Es la pieza central.

   ** Process.cpp hace de interfaz con el hardware para recoger datos o darle instrucciones
   a los actuadores

   ** Control.cpp toma decisiones sobre como actuar en funcion del modo:
   manual o automatico


   EXTRA:

   ** En data.cpp tambien se usan datos temporales para guardar configuraciones manuales
   de usuario, pero estas nunca tienen efecto directo con el resto del codigo. Tiene que
   verificarse antes.

*/



// --------------------------------------------------------------------------
// FLUJO A: DATOS DE CONFIGURACIÓN (Inputs de Usuario)(Umbrales)
// --------------------------------------------------------------------------
/*
   1. RECOGIDA (Main.cpp):
	  - El dato nace cuando el usuario escribe en los TEdit
	  - En este punto, el dato no es seguro (texto sin validar)

   2. VALIDACIÓN (Main.cpp):
	  - Al pulsar "Aplicar Cambios", (Min < Max, No solapes)
	  - Si el dato es inválido no pasa al sistema

   3. ALMACENAMIENTO (Data.cpp):
	  - Si el dato es válido, se recoge en Data.cpp
	  - A partir de ahora, cualquier parte del programa que necesite saber
		un umbral, lo preguntará aquí, nunca a la interfaz.
*/


// --------------------------------------------------------------------------
// FLUJO B: DATOS DE CAMPO (Entradas A/D)
// --------------------------------------------------------------------------
/*

	1. ADQUISICIÓN (Inputs -> Data)
	Leemos del Hardware (Process.cpp) y escribimos el valor electrico/numerico en Data.cpp

	2. LÓGICA DE CONTROL (Control.cpp)
	Leemos SOLO de Data -> Se actua en funcion del modo (Auto o Manual) -> Escribimos resultados en Data

	3. ACTUADORES
	Leemos las decisiones de control (almacenadas en data) y las enviamos al Hardware (Process)

	4. VISUALIZACIÓN (GUI)
	La pantalla SOLO lee de Data para actualizarse

*/




//---------------------------------------------------------------------------


#include <vcl.h>
#pragma hdrstop

#include "Main.h"
#include "Salir.h"
#include "Pausa.h"
#include "Process.h"
#include "Data.h"
#include "Control.h"
#include "ConfigManual.h"

#pragma package(smart_init)
#pragma resource "*.dfm"



// CONSTRUCTOR (FORM)
//---------------------------------------------------------------------------
TForm1 *Form1;

__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	RadioGroup1->ItemIndex = 0;  	// Marca Automático visualmente al arrancar
	Button2->Enabled = false;       // Botón de pausa deshabilitado hasta arrancar
	Button5->Enabled = false;       // Botón de configuraciones deshabilitado hasta arrancar
}



// CAMBIO DE MODO (RADIO GROUP)
//---------------------------------------------------------------------------
void __fastcall TForm1::RadioGroup1Click(TObject *Sender)  // INICIAR EN AUTO
{
	if (RadioGroup1->ItemIndex == 0){

		// ModoAutomatico = true;      			//Por defecto empieza aquí (declarado en .h)
		Data_Write_Modo_Automatico(true);       //Escribir estado directamente en modulo de datos

		// Valores automaticos
		Data_Write_Ligero_Min(0);    Data_Write_Ligero_Max(1499);
        Data_Write_Medio_Min(1500);  Data_Write_Medio_Max(3499);
		Data_Write_Pesado_Min(3500); Data_Write_Pesado_Max(5000);

		// Actualizar textos
		Edit1->Text = "0";    Edit2->Text = "1499";
        Edit3->Text = "1500"; Edit4->Text = "3499";
		Edit5->Text = "3500"; Edit6->Text = "5000";

		// Bloquear los Edits para que no se puedan tocar en Auto
		Edit1->Enabled = false; Edit2->Enabled = false;
        Edit3->Enabled = false; Edit4->Enabled = false;
		Edit5->Enabled = false; Edit6->Enabled = false;
   }

	else{
		// ModoAutomatico = false;
		Data_Write_Modo_Automatico(false);       //Escribir estado directamente en modulo de datos

        // Activar Edits en manual
        Edit1->Enabled = true; Edit2->Enabled = true;
        Edit3->Enabled = true; Edit4->Enabled = true;
		Edit5->Enabled = true; Edit6->Enabled = true;
        Button5->Enabled = true;

	}
}


// BOTON COMENZAR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)    	//BOTON COMENZAR
{
	// Inicializamos la tarjeta DAQ
	process_init();

	// Sincronizar mod. de Datos con la selección actual del GUI
	// para saber si arrancar en manual o automatico.
	bool seleccionUsuarioEsAuto = (RadioGroup1->ItemIndex == 0);
	Data_Write_Modo_Automatico(seleccionUsuarioEsAuto);

	// Valores iniciales según el modo elegido
    if (seleccionUsuarioEsAuto)
	{
		// Si arranca en AUTO, cargamos los valores por defecto del PDF
        Data_Write_Ligero_Min(0);    Data_Write_Ligero_Max(1499);
        Data_Write_Medio_Min(1500);  Data_Write_Medio_Max(3499);
        Data_Write_Pesado_Min(3500); Data_Write_Pesado_Max(5000);

		// Sincronizar Edits visualmente y los bloquearlos
        Edit1->Text = "0";    Edit2->Text = "1499";
        Edit3->Text = "1500"; Edit4->Text = "3499";
        Edit5->Text = "3500"; Edit6->Text = "5000";

        Edit1->Enabled = false; Edit2->Enabled = false;
        Edit3->Enabled = false; Edit4->Enabled = false;
        Edit5->Enabled = false; Edit6->Enabled = false;
	}
	else
	{
		// Si arranca en MANUAL, habilitar los controles
		// NO tocar los valores del Data por si se editaron antes de arrancar

		Edit1->Enabled = true; Edit2->Enabled = true;
		Edit3->Enabled = true; Edit4->Enabled = true;
		Edit5->Enabled = true; Edit6->Enabled = true;
	}


	Button2->Enabled = true; 							//botón de pausa
	SistemaEnMarcha = true;

	// Cambio imagen bombilla
	Image1->Visible = false;
	Image2->Visible = true;

	// Arrancar todo lo demás
	Timer1->Enabled = true;

}


// BOTON PARAR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button2Click(TObject *Sender)    	//BOTON PARAR
{
	// Devolver imagen original
	Image2->Visible = false;
	Image1->Visible = true;

	// No reinicia indicadores, solo el estado
	SistemaEnMarcha = false;
	Timer1->Enabled = false;

	// Apagamos salidas de la tarjeta por seguridad al parar y actualizamos Data
	process_write_clasificador(NINGUNO);
	process_write_AO0(0.0);
	Data_Write_Clasificacion(NINGUNO);
	Data_Write_Voltios_Salida(0.0);

	Form3->ShowModal();                                 //No puedes tocar el main hasta cerrar este form


}


// BOTON SALIR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)   // BOTON SALIR
{
   Form2->ShowModal();
}


// BOTON CARGAR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button5Click(TObject *Sender)
{
   FormConfig->ShowModal();
}
//---------------------------------------------------------------------------



// BOTON APLICAR CAMBIOS
//---------------------------------------------------------------------------
void __fastcall TForm1::Button4Click(TObject *Sender)   // BOTON APLICAR CAMBIOS
{

	bool seleccionUsuarioEsAuto = (RadioGroup1->ItemIndex == 0);


   // Solo permitimos aplicar cambios si estamos en Manual
	if (seleccionUsuarioEsAuto) {
        ShowMessage("Solo puedes modificar umbrales en Modo Manual.");
        return;
    }

	try {
		// 1. LEER VARIABLES TEMPORALES (No guardamos en Data todavía)
		// A prueba de letras y espacios blancos
        int L_Min = StrToInt(Edit1->Text);
		int L_Max = StrToInt(Edit2->Text);
		int M_Min = StrToInt(Edit3->Text);
		int M_Max = StrToInt(Edit4->Text);
        int P_Min = StrToInt(Edit5->Text);
        int P_Max = StrToInt(Edit6->Text);

		// 2. VALIDACIÓN DE SOLAPES Y COHERENCIA
		bool incoherencia = (L_Min > L_Max) || (M_Min > M_Max) || (P_Min > P_Max);
		bool solape = (L_Max >= M_Min) || (M_Max >= P_Min);

		if (incoherencia || solape) {

			// 2.1: Animacion de warning

			RadioGroup1->Visible = false;
			Button1->Visible = false;
			Button2->Visible = false;
			Button3->Visible = false;
			ProgressBar1->Visible = false;
			Image1->Visible = false;
			Image2->Visible = false;
			Label20->Visible = false;
			Label21->Visible = false;
			Label22->Visible = false;
			Shape23->Visible = false;
			Shape6->BringToFront();

			Image3->Left = (Form1->ClientWidth - Image3->Width) / 2;
			Image3->Top  = (Form1->ClientHeight - Image3->Height) / 2;
			Image3->Visible = true;
			Image3->BringToFront();

			contador_animacion = 10;      // Que parpadee 10 veces
			TimerWarning->Enabled = true;

			//-------------------------


			ShowMessage("Configuración NO válida. Revise que no haya solapes y que Min < Max.");

			// Restauramos valores aquí directamente y salimos
			Edit1->Text = IntToStr((int)Data_Read_Ligero_Min());
			Edit2->Text = IntToStr((int)Data_Read_Ligero_Max());
			Edit3->Text = IntToStr((int)Data_Read_Medio_Min());
			Edit4->Text = IntToStr((int)Data_Read_Medio_Max());
			Edit5->Text = IntToStr((int)Data_Read_Pesado_Min());
			Edit6->Text = IntToStr((int)Data_Read_Pesado_Max());

			return;
		}


		// EN CASO DE EXITO guarda en data.cpp

		Data_Write_Ligero_Min(L_Min); Data_Write_Ligero_Max(L_Max);
		Data_Write_Medio_Min(M_Min);  Data_Write_Medio_Max(M_Max);
		Data_Write_Pesado_Min(P_Min); Data_Write_Pesado_Max(P_Max);

		ShowMessage("Cambios aplicados correctamente.");


	}	catch (...) {

        // Si el usuario escribe letras en vez de números
		ShowMessage("Error: Por favor, introduce solo números válidos.");

        // También revertimos en este caso
        Edit1->Text = FloatToStr(Data_Read_Ligero_Min());
        Edit2->Text = FloatToStr(Data_Read_Ligero_Max());
        Edit3->Text = FloatToStr(Data_Read_Medio_Min());
        Edit4->Text = FloatToStr(Data_Read_Medio_Max());
        Edit5->Text = FloatToStr(Data_Read_Pesado_Min());
        Edit6->Text = FloatToStr(Data_Read_Pesado_Max());

		}
}


// ANIMACION WARNING
//---------------------------------------------------------------------------
void __fastcall TForm1::TimerWarningTimer(TObject *Sender)
{
	// Hacemos que la visibilidad cambie entre on y off cambiando su estado segun como esté en el momento
	Image3->Visible = !Image3->Visible;


	contador_animacion--;


	if (contador_animacion <= 0) {
		TimerWarning->Enabled = false;

		//Reestablecer componentes visuales
		Image3->Visible = false;
		RadioGroup1->Visible = true;
		Button1->Visible = true;
		Button2->Visible = true;
		Button3->Visible = true;
		ProgressBar1->Visible = true;
		Label20->Visible = true;
        Label21->Visible = true;
		Label22->Visible = true;
		Shape23->Visible = true;
		Image3->SendToBack();
		Image1->BringToFront();
		Image2->BringToFront();
	}

	// Caso especial de restaurar bombillas
	if (SistemaEnMarcha) {
            Image2->Visible = true;  // Encendida
			Image1->Visible = false; // Apagada
        } else {
			Image1->Visible = true;  // Apagada
			Image2->Visible = false; // Encendida
		}
}
//---------------------------------------------------------------------------






// SECUENCIADOR - Timer1Timer
// Logica principal que se ejecuta cada 500ms.
// Ejecuta cíclicamente: Sensores -> Control -> Actuadores -> GUI

//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)    // LOGICA PRINCIPAL
{
	if (!SistemaEnMarcha)
		return;

	// ======================================================================
	// 1. ADQUISICIÓN (Inputs -> Data)
	// Leemos del Hardware (Process) y escribimos en Data
	// ======================================================================

	// 1.1 Leer Presencia y peso
	Data_Write_Presencia(process_read_presencia_sensor());                    // Guarda en Data (Lo que lees en hardware)
	Data_Write_Peso_Real(process_read_peso());                                // Guarda en Data (Lo que lees en hardware)

	// 1.2 Leer Configuración Usuario
	// Solo si estamos en manual intentamos leer los edits para actualizar Data
	if (!ModoAutomatico) {
		try {
			Data_Write_Ligero_Min(StrToInt(Edit1->Text));
			Data_Write_Ligero_Max(StrToInt(Edit2->Text));
			Data_Write_Medio_Min(StrToInt(Edit3->Text));
			Data_Write_Medio_Max(StrToInt(Edit4->Text));
			Data_Write_Pesado_Min(StrToInt(Edit5->Text));
			Data_Write_Pesado_Max(StrToInt(Edit6->Text));
		} catch (...) {
			// Si el usuario deja algo vacío, mantenemos el valor anterior del Data
		}
	}


	// ======================================================================
	// 2. LÓGICA DE CONTROL (DECISIÓN)
	// Leemos SOLO de Data -> Calculamos -> Escribimos resultados en Data
	// (Esta parte ahora va en Control.cpp)
	// ======================================================================

		Control_Execute();


	// ======================================================================
	// ETAPA 3: ACTUADORES
	// Leemos las decisiones de control (almacenadas en data) y las enviamos al Hardware (Process)
	// ======================================================================

	// Solo actuamos físicamente si estamos en automático

	if (Data_Read_Modo_Automatico()) {
		process_write_AO0(Data_Read_Voltios_Salida());
		process_write_clasificador(Data_Read_Clasificacion());
	}
	else {
		// En manual apagamos salidas físicas
		process_write_AO0(0.0);
		process_write_clasificador(NINGUNO);
	}


	// ======================================================================
	// ETAPA 4: VISUALIZACIÓN (GUI)
	// La pantalla SOLO lee de Data para actualizarse
	// ======================================================================


	// Se crean variables locales con los datos para facilitar el codigo

    bool hay_presencia = (Data_Read_Presencia() == PRESENCIA_SI);
    double peso_actual = Data_Read_Peso_Real();
    double voltaje_out = Data_Read_Voltios_Salida();
    TStatusClasificador categoria = Data_Read_Clasificacion();
	bool es_auto = Data_Read_Modo_Automatico();


	// 4.1 Presencia
	if (hay_presencia) {
        Label19->Caption = "SI";
        Shape9->Brush->Color = static_cast<TColor>(RGB(255,215,0));
    } else {
        Label19->Caption = "NO";
        Shape9->Brush->Color = clSilver;
	}

	// 4.2 Peso
	Label12->Caption = FloatToStrF(peso_actual, ffFixed, 7, 0) + " g";

	// 4.3 Voltaje
	if (es_auto && hay_presencia) {
        Label22->Caption = FloatToStrF(voltaje_out, ffFixed, 6, 2) + " V";
        ProgressBar1->Position = (int)(voltaje_out * 20);
    } else {
        Label22->Caption = "--";
        ProgressBar1->Position = 0;
	}

	// 4.4 Categoría (Semáforo)
	// Reset de colores
	Shape10->Brush->Color = clWhite;
	Shape11->Brush->Color = clWhite;
	Shape12->Brush->Color = clWhite;

	// Si hay presencia, iluminamos la categoría correspondiente
	if (hay_presencia) {
		if (categoria == LIGERO) Shape10->Brush->Color = static_cast<TColor>(RGB(255,215,0));
        if (categoria == MEDIO)  Shape11->Brush->Color = static_cast<TColor>(RGB(255,215,0));
		if (categoria == PESADO) Shape12->Brush->Color = static_cast<TColor>(RGB(255,215,0));
	}

}





