//============================================================================
// ----------------       EXPLICACION FLUJO DE DATOS         ----------------

/*
   RESUMEN:

   ** El "Main.cpp" coordina el resto de modulos:
   quién recoge los datos, quién los guarda y quién los ejecuta.

	  Tambien contiene funciones privadas que evitan que secuenciador tenga
	  que interactuar con GUI (para obtener datos de configuracion)
	  para evitar que uno dependa del otro

   ** El "Secuenciador.cpp" contiene la logica principal
   (Adquirir datos de campo y el efecto que tiene en la tarjeta)
   (Coordina process.cpp y control.cpp)

   ** Process.cpp hace de interfaz con el hardware para recoger datos o darle instrucciones
   a los actuadores

   ** Control.cpp toma decisiones sobre como actuar en funcion del modo:
   manual o automatico (El cambio de modo se comanda desde Main.cpp)

   ** Todos los valores que se tienen en cuenta tienen que haber salido de data.cpp


   EXTRA:

   ** En data.cpp tambien se usan datos temporales para guardar configuraciones manuales
   de usuario, pero estas nunca tienen efecto directo con el resto del codigo. Tiene que
   verificarse antes.

*/



// --------------------------------------------------------------------------
// FLUJO A: DATOS DE CONFIGURACIÓN (Inputs de Usuario)(Umbrales)
// --------------------------------------------------------------------------
/*
   1. RECOGIDA: lo hace Main.cpp y no Secuenciador.cpp para evitar dependencias de este con el GUI
	  - El dato lo mete el usuario escribe en los TEdit
	  - En este punto, el dato solo es texto sin validar

   2. VALIDACIÓN (Main.cpp):
	  - Al pulsar "Aplicar Cambios", (Min < Max, No solapes)
	  - Si el dato es inválido no pasa al sistema

   3. ALMACENAMIENTO (Data.cpp):
	  - Si el dato es válido, se recoge en Data.cpp
	  - A partir de ahora, cualquier parte del programa que necesite saber
		un umbral, lo pregunta a Data.cpp, nunca a la interfaz.
*/


// --------------------------------------------------------------------------
// FLUJO B: DATOS DE CAMPO (Entradas A/D)
// --------------------------------------------------------------------------
/*
	1. ADQUISICIÓN Lógica en el (Secuenciador.cpp)
	Leemos del Hardware (Process.cpp) y escribimos el valor electrico/numerico en Data.cpp

	2. LÓGICA: Y CONTROL (Control.cpp)
	Leemos SOLO de Data -> Se actua en funcion del modo (Auto o Manual) -> Escribimos resultados en Data

	3. ACTUADORES Lógica en el (Secuenciador.cpp)
	Leemos las decisiones de control (almacenadas en data) y las enviamos al Hardware (Process)

	4. VISUALIZACIÓN (GUI) Especificado en Main.cpp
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
#include "Secuenciador.h"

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
	Button4->Enabled = false;       // Botón de cargar/salvar deshabilitado porque arranque es automatico, no manual
	HardwareListo = false; 			// Al arrancar, SimSeny no está conectada

	// Asegurar semaforo apagado en arranque
    Shape10->Brush->Color = clWhite; // Ligero
    Shape11->Brush->Color = clWhite; // Medio
	Shape12->Brush->Color = clWhite; // Pesado
}



//============================================================================

// --------------------------------------------------------------------------
// FUNCIÓN AUXILIAR: Configura Datos y GUI según el modo: AUTO O MANUAL
// --------------------------------------------------------------------------
void TForm1::AplicarModoFuncionamiento(void)
{
	bool es_auto = (RadioGroup1->ItemIndex == 0);
	Data_Write_Modo_Automatico(es_auto);           // Guardar en data

	if (es_auto)
	{
		// === MODO AUTOMÁTICO ===

		// A. Escribir valores por defecto en Data
		Data_Write_Ligero_Min(0);    Data_Write_Ligero_Max(1499);
		Data_Write_Medio_Min(1500);  Data_Write_Medio_Max(3499);
		Data_Write_Pesado_Min(3500); Data_Write_Pesado_Max(5000);

		// B. Escribir valores en GUI
		Edit1->Text = "0";    Edit2->Text = "1499";
		Edit3->Text = "1500"; Edit4->Text = "3499";
		Edit5->Text = "3500"; Edit6->Text = "5000";

		// C. Bloquear controles
		Edit1->Enabled = false; Edit2->Enabled = false;
		Edit3->Enabled = false; Edit4->Enabled = false;
		Edit5->Enabled = false; Edit6->Enabled = false;
		Button4->Enabled = false; // Deshabilitar cargar/salvar
		Button5->Enabled = false; // Deshabilitar config manual
	}
	else
	{
		// === MODO MANUAL ===

		// A. Desbloquear controles
		Edit1->Enabled = true; Edit2->Enabled = true;
		Edit3->Enabled = true; Edit4->Enabled = true;
		Edit5->Enabled = true; Edit6->Enabled = true;
		Button4->Enabled = true; // Habilitar cargar/salvar
		Button5->Enabled = true; // Habilitar config manual
	}
}



// --------------------------------------------------------------------------
// FUNCIONES AUXILIARES PARA LIBERAR EL BUCLE PRINCIPAL
// Permanecen en Main y no va al secuenciador porque necesitan acceso a TEdit/Labels
// y no queremos crear dependencias entre GUI y la logica de secuenciación
// --------------------------------------------------------------------------


// LEER INPUTS DEL GUI (Solo modo Manual)
// --------------------------------------------------------------------------
void TForm1::GUI_Leer_Inputs(void)
{
	// Leer edits y guardarlos en la memoria (Data.cpp)
	if (!ModoAutomatico) {
		try {
			Data_Write_Ligero_Min(StrToInt(Edit1->Text));
			Data_Write_Ligero_Max(StrToInt(Edit2->Text));
			Data_Write_Medio_Min(StrToInt(Edit3->Text));
			Data_Write_Medio_Max(StrToInt(Edit4->Text));
			Data_Write_Pesado_Min(StrToInt(Edit5->Text));
			Data_Write_Pesado_Max(StrToInt(Edit6->Text));
		} catch (...) {
			// Ignorar errores de escritura y mantener valor de Data
		}
	}
}


// ACTUALIZAR INDICADORES VISUALES DEL GUI
// --------------------------------------------------------------------------
void TForm1::GUI_Actualizar_Salidas(void)
{
	// Variables locales con info de Data
	bool hay_presencia = (Data_Read_Presencia() == PRESENCIA_SI);
	bool es_auto = Data_Read_Modo_Automatico();
	double peso_actual = Data_Read_Peso_Real();
	double voltaje_out = Data_Read_Voltios_Salida();
	TStatusClasificador categoria = Data_Read_Clasificacion();

	// Variables de control y de proceso
 	double peso_raw = process_read_peso_raw();
	bool mostrar_aviso = false;


	// 0. Mostrar ERRORES en GUI

	//--- CASO 1: TENSION NEGATIVA (Manual y Automatico)
    if (peso_raw < 0.0) {
		LblAvisoExceso->Caption = "ERROR: ENTRADA DE TENSION NEGATIVA";
        mostrar_aviso = true;
    }
	//--- CASO 2: SOBREPESO O FUERA DE RANGO (Solo si hay pieza)
    else if (hay_presencia)
    {
        if (es_auto) {
            // -- MODO AUTOMÁTICO --
            if (peso_raw > 5000.0) {
				LblAvisoExceso->Caption = "CUIDADO: EXCESO DE PESO (>5kg)";
				mostrar_aviso = true;
            }
        }
        else {
			// -- MODO MANUAL -- Si hay pieza pero no cumple ningún rango
			if (categoria == NINGUNO) {
				LblAvisoExceso->Caption = "CUIDADO: PESO FUERA DE RANGO";
				mostrar_aviso = true;
            }
        }
	}
	// Visibilidad de la etiqueta de aviso
	LblAvisoExceso->Visible = mostrar_aviso;


	// 1. Indicador Presencia
	if (hay_presencia) {
		Label19->Caption = "SI";
		Shape9->Brush->Color = cOro;
	} else {
		Label19->Caption = "NO";
		Shape9->Brush->Color = clSilver;
	}

	// 2. Indicador Peso
	Label12->Caption = FloatToStrF(peso_actual, ffFixed, 7, 0) + " g";

	// 3. Indicador Voltaje y Barra
	if (es_auto && hay_presencia) {
		Label22->Caption = FloatToStrF(voltaje_out, ffFixed, 6, 2) + " V";
		ProgressBar1->Position = (int)(voltaje_out * 20);
	} else {
		Label22->Caption = "--";
		ProgressBar1->Position = 0;
	}

	// 4. Semáforo Categoría
		//-- Reset de colores
	Shape10->Brush->Color = clWhite;
	Shape11->Brush->Color = clWhite;
	Shape12->Brush->Color = clWhite;
		//-- Si hay presencia, iluminamos la categoría correspondiente
	if (hay_presencia) {
		if (categoria == LIGERO) Shape10->Brush->Color = cOro;
		if (categoria == MEDIO)  Shape11->Brush->Color = cOro;
		if (categoria == PESADO) Shape12->Brush->Color = cOro;
	}
}



//============================================================================

// CAMBIO DE MODO (RADIO GROUP)
//---------------------------------------------------------------------------
void __fastcall TForm1::RadioGroup1Click(TObject *Sender)  // INICIAR EN AUTO
{
	  AplicarModoFuncionamiento();
}



// BOTON COMENZAR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)    	//BOTON COMENZAR
{

	//Amtes de arramcar, se comprueba si el usuario le dio a Cancelar a SimSeny
	if (HardwareListo == false)
	{
		// Intentamos arrancar. Se devuelve FALSO si le has dado a cancelar
		bool exito = process_init();

		if (exito == false) {
			// SI CANCELAS, BLOQUEO
			ShowMessage("INICIO CANCELADO.\n\n"
						"Aplicación se bloqueada.\n"
                        "Cierre y vuelva a abrir para intentar de nuevo.");

            // Apagar todo menos Salir
            Button1->Enabled = false;
            Button2->Enabled = false;
            Button4->Enabled = false;
            Button5->Enabled = false;
            RadioGroup1->Enabled = false;
            Edit1->Enabled = false; Edit2->Enabled = false;
            Edit3->Enabled = false; Edit4->Enabled = false;
            Edit5->Enabled = false; Edit6->Enabled = false;

			Button3->Enabled = true;

			return;
        }

		// Llegar aquí es que process_init dio TRUE
		HardwareListo = true;
	}


	// 2. Aplicar la configuración: AUTO o MANUAL
	AplicarModoFuncionamiento();

	Button1->Enabled = false;   							// Deshabilitar Comenzar
	Button2->Enabled = true; 								// Habilitar Pausa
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

    // Gestión de botones
    Button1->Enabled = true;    // Habilitar Comenzar
	Button2->Enabled = false;   // Deshabilitar Parar
	//if (RadioGroup1->ItemIndex == 1) Button5->Enabled = true;

	// Apagamos salidas de la tarjeta por seguridad al parar y actualizamos Data
	process_write_clasificador(NINGUNO);
	process_write_AO0(0.0);
	Data_Write_Clasificacion(NINGUNO);
	Data_Write_Voltios_Salida(0.0);

	Form3->ShowModal();                                		//No puedes tocar el main hasta cerrar este form


}



// BOTON SALIR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)   	// BOTON SALIR
{
   Form2->ShowModal();
}



// BOTON CARGAR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button5Click(TObject *Sender)
{
   FormConfig->ShowModal();
}




// BOTON APLICAR CAMBIOS
//---------------------------------------------------------------------------
void __fastcall TForm1::Button4Click(TObject *Sender)   	// BOTON APLICAR CAMBIOS
{

	bool seleccionUsuarioEsAuto = (RadioGroup1->ItemIndex == 0);


	// Solo permitimos aplicar cambios si estamos en Manual
	if (seleccionUsuarioEsAuto) {
		ShowMessage("Solo puedes modificar umbrales en Modo Manual.");
		return;
	}


	// Control de errores (Estando en modo manual)
	try {
		// 1. LEER VARIABLES TEMPORALES (No guardamos en Data todavía)
		// El try, catch es a prueba de letras y espacios blancos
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

			// Animacion de warning
			// Dar valores al contador inicia la animacion, ya que por defecto es 0
			contador_animacion = 10;
			TimerWarning->Enabled = true;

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


	}	catch (...) {   // Catch coge los errores de formato, no solapes ni incoherencias

		// Si hay letras, espacios en blanco, etc
		ShowMessage("Error: Por favor, introduce solo números válidos.");

		// Volver a poner los valores que habia antes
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
	// Ocultar objetos que obstruyen la imagen de warning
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

	// Traer la imagen de warning al centro
	Image3->Left = (Form1->ClientWidth - Image3->Width) / 2;
	Image3->Top  = (Form1->ClientHeight - Image3->Height) / 2;
	Image3->Visible = true;
	Image3->BringToFront();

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



//============================================================================

// SECUENCIADOR - Timer1Timer
// Logica principal que se ejecuta cada 500ms.
//---------------------------------------------------------------------------

void __fastcall TForm1::Timer1Timer(TObject *Sender)    // LÓGICA PRINCIPAL
{
	if (!SistemaEnMarcha)
		return;

	// FASE 1: Interacción Humana (GUI -> Data)
	GUI_Leer_Inputs();

	// FASE 2: Interaccion con máquina y control
	// (Secuenciador coordina a Control y Process)
	Secuenciador_EjecutarCiclo();

	// FASE 3: Visualización (Data -> GUI)
	GUI_Actualizar_Salidas();

}






