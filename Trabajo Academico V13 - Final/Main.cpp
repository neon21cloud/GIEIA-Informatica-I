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

#include "barras.h" //form4
#include "torta.h" //form5
#include "graf_treal.h" //form6
#include "ayuda.h" //form7
#include "ayuda_modo_manual.h" //form8

#pragma package(smart_init)
#pragma resource "*.dfm"



// CONSTRUCTOR (FORM) (Configuracion de Arranque)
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
	TIdioma idioma = Data_Read_Idioma();

	// Variables de control y de proceso
 	double peso_raw = process_read_peso_raw();
	bool mostrar_aviso = false;


	// 0. Mostrar ERRORES en GUI

	if (hay_presencia){

		//--- CASO 1: TENSION NEGATIVA (Manual y Automatico)
		if (peso_raw < 0.0) {
			if (idioma == ID_VALENCIANO)      LblAvisoExceso->Caption = "ERROR: TENSIÓ NEGATIVA";
			else if (idioma == ID_INGLES)     LblAvisoExceso->Caption = "ERROR: NEGATIVE VOLTAGE";
			else                              LblAvisoExceso->Caption = "ERROR: TENSIÓN NEGATIVA";
			mostrar_aviso = true;
		}

		//--- CASO 2: SOBREPESO O FUERA DE RANGO
		else if (es_auto && peso_raw > 5000.0) {
				// -- MODO AUTOMÁTICO -- Si hay pieza pero pesa mucho
			if (idioma == ID_VALENCIANO)      LblAvisoExceso->Caption = "EXCÉS DE PES (>5kg)";
			else if (idioma == ID_INGLES)     LblAvisoExceso->Caption = "OVERWEIGHT (>5kg)";
			else                              LblAvisoExceso->Caption = "EXCESO DE PESO (>5kg)";
			mostrar_aviso = true;
		}
		else if (!es_auto && categoria == NINGUNO) {
				// -- MODO MANUAL -- Si hay pieza pero no cumple ningún rango
			if (idioma == ID_VALENCIANO)      LblAvisoExceso->Caption = "ATENCIÓ: PES FORA DE RANG";
			else if (idioma == ID_INGLES)     LblAvisoExceso->Caption = "WARNING: WEIGHT OUT OF RANGE";
			else                              LblAvisoExceso->Caption = "CUIDADO: PESO FUERA DE RANGO";
			mostrar_aviso = true;
		}
	}
	// Visibilidad de la etiqueta de aviso
	LblAvisoExceso->Visible = mostrar_aviso;


	// 1. Indicador Presencia
	if (hay_presencia) {
		if (idioma == ID_INGLES)      Label19->Caption = "YES";
			else                      Label19->Caption = "SI";
		Shape9->Brush->Color = cOro;
	} else {
		Label19->Caption = "NO";
		Shape9->Brush->Color = clSilver;
	}

	// 2. Indicador Peso
	if (hay_presencia) {
		Label12->Caption = FloatToStrF(peso_actual, ffFixed, 7, 0) + " g";
	} else {
		Label12->Caption = "0 g";
	}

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
			TIdioma idioma = Data_Read_Idioma();
			String msg = "";
			String lbl_msg = "";

			if (idioma == ID_VALENCIANO) {
				msg = "INICI CANCEL·LAT.\n\nAplicació bloquejada.\nTanca i torna a obrir per a intentar-ho de nou.";
				lbl_msg = "PER FAVOR, ISCA I TORNE A INICIAR";
			}
			else if (idioma == ID_INGLES) {
				msg = "STARTUP CANCELLED.\n\nApplication locked.\nClose and reopen to try again.";
				lbl_msg = "PLEASE EXIT AND RESTART";
			}
			else {
				msg = "INICIO CANCELADO.\n\nAplicación bloqueada.\nCierre y vuelva a abrir para intentar de nuevo.";
				lbl_msg = "POR FAVOR, SALGA Y VUELVA A INICIAR";
			}

			ShowMessage(msg);
			LblAvisoExceso->Caption = lbl_msg;
			LblAvisoExceso->Visible = true;

            // Apagar todo menos Salir
            Button1->Enabled = false;
            Button2->Enabled = false;
            Button4->Enabled = false;
            Button5->Enabled = false;
            RadioGroup1->Enabled = false;
            Edit1->Enabled = false; Edit2->Enabled = false;
            Edit3->Enabled = false; Edit4->Enabled = false;
			Edit5->Enabled = false; Edit6->Enabled = false;

            Grficas1->Enabled = false;  // Menú Gráficas
			Grficas2->Enabled = false;  // Menú Modo
			Ayuda1->Enabled = false;    // Opción Ayuda
            MenPrincipal2->Enabled = false;    // Opción Idioma

			Button3->Enabled = true;

			return;
        }

		// Llegar aquí es que process_init dio TRUE
		HardwareListo = true;
	}


	// Aplicar la configuración: AUTO o MANUAL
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
    TIdioma idioma = Data_Read_Idioma();

	// Solo permitimos cambios si estamos en Manual
	if (seleccionUsuarioEsAuto) {
		if (idioma == ID_VALENCIANO)      ShowMessage("Només pots modificar llindars en Mode Manual.");
		else if (idioma == ID_INGLES)     ShowMessage("You can only modify thresholds in Manual Mode.");
		else                              ShowMessage("Solo puedes modificar umbrales en Modo Manual.");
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

			if (idioma == ID_VALENCIANO)      ShowMessage("Configuració NO vàlida. Revisa solapaments i que Min < Max.");
			else if (idioma == ID_INGLES)     ShowMessage("Invalid settings. Check for overlaps and Ensure Min < Max.");
			else                              ShowMessage("Configuración NO válida. Revise que no haya solapes y que Min < Max.");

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

		if (idioma == ID_VALENCIANO)      ShowMessage("Canvis aplicats correctament.");
		else if (idioma == ID_INGLES)     ShowMessage("Changes applied successfully.");
		else                              ShowMessage("Cambios aplicados correctamente.");


	}	catch (...) {   // Catch coge los errores de formato, no solapes ni incoherencias

			// Si hay letras, espacios en blanco, etc
			if (idioma == ID_VALENCIANO)      ShowMessage("Error: Per favor, introdueix només números vàlids.");
			else if (idioma == ID_INGLES)     ShowMessage("Error: Please enter valid numbers only.");
			else                              ShowMessage("Error: Por favor, introduce solo números válidos.");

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




//============================================================================
// BOTONES DEL MENÚ DE LA BARRA SUPERIOR
//---------------------------------------------------------------------------

// BOTON DE AYUDA
//---------------------------------------------------------------------------
void __fastcall TForm1::Ayuda1Click(TObject *Sender)
{
	Form7->Show();
}

// BOTON DE SALIR
//---------------------------------------------------------------------------
void __fastcall TForm1::Ayuda2Click(TObject *Sender)
{
	Form2->ShowModal();
}

// GRÁFICAS
//---------------------------------------------------------------------------
void __fastcall TForm1::Barras1Click(TObject *Sender)
{
	Form4->Show(); //barras
}

void __fastcall TForm1::Barras2Click(TObject *Sender)
{
	Form5->Show(); //torta
}

void __fastcall TForm1::iemproReal1Click(TObject *Sender)
{
	Form6->Show(); //tiempo real
}


// MODO CLARO
//---------------------------------------------------------------------------
void __fastcall TForm1::Claro1Click(TObject *Sender)
{
	Form1 -> Color = clBtnHighlight ;
	Form2 -> Color = clBtnHighlight ;
	Form3 -> Color = clBtnHighlight ;
	Form4 -> Color = clBtnHighlight ;
	Form5 -> Color = clBtnHighlight ;
	Form6 -> Color = clBtnHighlight ;
	Form6 -> pbTiempoReal->Canvas->Brush->Color = clBtnHighlight;
	Form7 -> Color = clBtnHighlight ;
	Form8 -> Color = clBtnHighlight ;
	FormConfig ->Color = clBtnHighlight ;

	Label1 ->Font ->Color = (TColor)RGB(26, 184, 26) ;  //es un verde más ocruro ya qu enos dimos cuenta que el lima que estabamos usando se veia fatal con el fondo blanco

	Form2->Label1->Font ->Color = (TColor)RGB(26, 184, 26) ;
	Form3->Label1->Font ->Color = (TColor)RGB(26, 184, 26);

	Form4->Label1->Font ->Color = (TColor)RGB(26, 184, 26);
	Form4->Label2->Font ->Color = (TColor)RGB(26, 184, 26);

	Form5->Label1->Font ->Color = (TColor)RGB(26, 184, 26);
	Form5->Label2->Font ->Color = (TColor)RGB(26, 184, 26) ;

	Form6->Label1->Font ->Color =(TColor)RGB(26, 184, 26) ;
	Form6->Label2->Font ->Color = (TColor)RGB(26, 184, 26) ;

	Form7->Label1->Font ->Color = (TColor)RGB(26, 184, 26);
	Form8->Label1->Font ->Color = (TColor)RGB(26, 184, 26);
	FormConfig->Label1->Font ->Color = (TColor)RGB(26, 184, 26) ;
}


// MODO OSCURO
//---------------------------------------------------------------------------
void __fastcall TForm1::Claro2Click(TObject *Sender)
{
	Form1 -> Color = clBackground ;
	Form2 -> Color = clBackground ;
	Form3 -> Color = clBackground ;
	Form4 -> Color = clBackground ;
	Form5-> Color = clBackground ;
	Form6 -> Color = clBackground ;
	Form6 -> Color = clBackground ;
	Form7 -> Color = clBackground ;
	Form8 -> Color = clBackground ;
	FormConfig ->Color = clBackground ;

	Label1 ->Font ->Color = clLime ;

	Form2->Label1->Font ->Color = clLime ;
	Form3->Label1->Font ->Color = clLime;

	Form4->Label1->Font ->Color = clLime;
	Form4->Label2->Font ->Color = clLime;

	Form5->Label1->Font ->Color = clLime;
	Form5->Label2->Font ->Color = clLime ;

	Form6->Label1->Font ->Color =clLime ;
	Form6->Label2->Font ->Color = clLime ;

	Form7->Label1->Font ->Color = clLime;
	Form8->Label1->Font ->Color = clLime;
	FormConfig->Label1->Font ->Color = clLime ;
}


// BOTON VALENCIANO
//---------------------------------------------------------------------------
void __fastcall TForm1::Valenciano1Click(TObject *Sender)
{

	Data_Write_Idioma(ID_VALENCIANO);

	Form2->Caption = "Eixida";
	Form3->Caption = "Pausa";
	Form4->Caption = "Gràfic de barres";
	Form5->Caption = "Gràfic de coca";
	Form6->Caption = "Gràfica en temps real";
	Form7->Caption = "Ajuda";
	Form8->Caption = "Ajuda mode manual";
	FormConfig->Caption = "Configuració mode manual";

	Label1 ->Caption = "Classificador de Productes per Pes";
	Label5 ->Caption = "Llindars Pes";
	Label6 ->Caption = "LLEUGER";
	Label7 ->Caption = "MITJÀ";
	Label8 ->Caption = "PESAT";
	RadioGroup1 ->Caption = "Funcionament:";
	Button1 -> Caption =  "&COMENÇAR";
	Button2 -> Caption =  "&PARAR";
	Button3 -> Caption =  "&EIXIR";
	Button4 -> Caption = "APLICAR CANVIS";
	Button5 -> Caption = "GUARDAR / CARREGAR  ";
	Label20 ->Caption = "Tensió d'Eixida AO-0";
	Label21 ->Caption = "Voltatge";
	Label2 ->Caption = "Hi ha producte";
	Label3->Caption = "Pese Producte (g)";
	Label4 ->Caption =  "Categoria";
	Label9 ->Caption = "LLEUGER";
	Label10 ->Caption = "MITJÀ";
	Label11 ->Caption = "PESAT";

	Form2->Label1->Caption ="SEGUR QUE VOLS EIXIR?";
	Form2->Panel1->Caption = "SI";
	Form2->Panel2->Caption = "NO";

	Form3->Label1->Caption="EN PAUSA QUÈ VOLS FER ARA?";
	Form3->Panel2->Caption = "REINICIAR";
	Form3->Panel1->Caption = "REPRENDRE";

	Form4->Label1->Caption ="Gràfic de barres de productes";
	Form4->Label2->Caption ="Llegenda:";
	Form4->Label3->Caption = "Lleuger\n\nMitjà\n\nPesat";

	Form5->Label1->Caption ="Gràfic de coca de productes";
	Form5->Label2->Caption ="Llegenda:";
	Form5->Label3->Caption = "Lleuger\n\nMitjà\n\nPesat";

	Form6->Label1->Caption ="Gràfica en temps real";
	Form7->Label1->Caption ="Esta aplicació utilitza la targeta NIUsb6008 SimSeny simulada.\n Esta arranca en donar-li a començar després se li dona a OK sense definir ningun port.\n\n Per a executar el programa, s'activa manualment l'interruptor de l'entrada digital (P0.0) per a indicar presència d'objecte.\n Després es mou el deslizador de l'entrada analògica (AI0) (pes) per a veure canvis en la GUI.";
	Form8->Label1->Caption = "Esta pantalla és per a configurar, guardar i carregar diferents configuracions per al mode manual.\n\nEstas configuracions són totalment personalitzables i poden ser modificades en qualsevol moment.\n\nSi polses la icona de 'play' carregaràs eixa configuració, si polses sobre la fulla modificaràs la configuració i si polses sobre la paperera l'esborraràs.\n\nTambién pots canviar-li el nom a la configuració polsant i escrivint en els buits blancs de l'esquerra.";

	FormConfig->Label1->Caption = "CONFIGURACIONS PER A MODE MANUAL";
	FormConfig->BtnCerrar->Caption = "TORNAR";
	FormConfig->ImgLoad1->Hint = "Executar";
	FormConfig->ImgLoad2->Hint = "Executar";
	FormConfig->ImgLoad3->Hint = "Executar";
	FormConfig->ImgSave1->Hint = "Guardar";
	FormConfig->ImgSave2->Hint = "Guardar";
	FormConfig->ImgSave3->Hint = "Guardar";
	FormConfig->ImgTrash1->Hint = "Esborrar";
	FormConfig->ImgTrash2->Hint = "Esborrar";
	FormConfig->ImgTrash3->Hint = "Esborrar";

	MenPrincipal1->Caption = "&Menú Principal"; //menú principal
	MenPrincipal2->Caption = "&Idioma"; //idioma
	Valenciano1->Caption = "&Valencià"; //valenciano
	Valenciano2->Caption = "&Castellà"; //castellano
	English1->Caption = "&English"; //English
	Grficas1->Caption = "&Gràfiques"; //Gráficas
	Barras1->Caption = "&Barres"; //Barras
	Barras2->Caption = "&Coca"; //Torta
	iemproReal1->Caption = "&Temps Real"; //Tiempo Real
	Grficas2->Caption = "&Mode"; //Modo
	Claro1->Caption = "&Clar"; //Claro
	Claro2->Caption = "&Fosc"; //Oscuro
	Ayuda1->Caption = "&Ajuda"; //Ayuda
	Ayuda2->Caption = "&Eixir"; //Salir

	FormConfig->Ayuda1->Caption = "&Eixir"; //Ayuda
}


// BOTON CASTELLANO
//---------------------------------------------------------------------------
void __fastcall TForm1::Valenciano2Click(TObject *Sender)
{

	Data_Write_Idioma(ID_CASTELLANO);

	Form2->Caption = "Salida";
	Form3->Caption = "Pausa";
	Form4->Caption = "Gráfico de barras";
	Form5->Caption = "Gráfico de torta";
	Form6->Caption = "Gráfica en tiempo real";
	Form7->Caption = "Ayuda";
	Form8->Caption = "Ayuda modo manual";
	FormConfig->Caption = "Configuración modo manual";

	Label1 ->Caption = "Clasificador  de  Productos  por  Peso";
	Label5 ->Caption = "Umbrales Peso";
	Label6 ->Caption = "LIGERO";
	Label7 ->Caption = "MEDIO";
	Label8 ->Caption = "PESADO";
	RadioGroup1 ->Caption = "Funcionamiento:";
	Button1 -> Caption =  "COMENZAR";
	Button2 -> Caption =  "PARAR";
	Button3 -> Caption =  "SALIR";
	Button4 -> Caption = "APLICAR CAMBIOS";
	Button5 -> Caption = "GUARDAR / CARGAR ";
	Label20 ->Caption = "Tensión de Salida AO-0";
	Label21 ->Caption = "Voltaje";
	Label2 ->Caption = "Hay producto";
	Label3->Caption = "Peso Producto (g)";
	Label4 ->Caption =  "Categoria";
	Label9 ->Caption = "LIGERO";
	Label10 ->Caption = "MEDIO";
	Label11 ->Caption = "PESADO";

	Form2->Label1->Caption ="¿SEGURO QUE QUIERES SALIR?";
	Form2->Panel1->Caption = "SI";
	Form2->Panel2->Caption = "NO";

	Form3->Label1->Caption = "EN PAUSA ¿QUÉ QUIERES HACER AHORA?";
	Form3->Panel2->Caption = "REINICIAR";
	Form3->Panel1->Caption = "REANUDAR";

	Form4->Label1->Caption = "Gráfico de barras de productos";
	Form4->Label2->Caption = "Leyenda:";
	Form4->Label3->Caption = " Ligero\n\nMedio\n\nPesado";

	Form5->Label1->Caption = "Gráfico de torta de productos";
	Form5->Label2->Caption = "Leyenda:";
	Form5->Label3->Caption = " Ligero\n\nMedio\n\nPesado";

	Form6->Label1->Caption = "Gráfica en tiempo real";
	Form7->Label1->Caption = "Esta aplicación utiliza la tarjeta NIUsb6008 SimSeny simulada.\n Esta arranca al darle a comenzar luego se le da a OK sin definir ningun puerto.\n\n Para ejecutar el programa, se activa manualmente el interruptor de la entrada digital (P0.0) para indicar presencia de objetos.\n Luego se mueve el deslizador de la entrada analógica (AI0) (peso) para ver cambios en la GUI.";
	Form8->Label1->Caption = "Esta pantalla es para configurar, guardar y cargar diferentes configuraciones para el modo manual.\n\nEstas configuraciones son totalmente personalizables y pueden ser modificadas en cualquier momento.\n\nSi pulsas el icono de 'play' cargarás esa configuración, si pulsas sobre la hoja modificarás la configuración y si pulsas sobre la papelera la borrarás.\n\nTambién puedes cambiarle el nombre a la configuración pulsando y escribiendo en los huecos blancos de la izquierda.";

	FormConfig->Label1->Caption = "CONFIGURACIONES PARA MODO MANUAL";
	FormConfig->BtnCerrar->Caption = "VOLVER";
	FormConfig->ImgLoad1->Hint = "Ejecutar";
	FormConfig->ImgLoad2->Hint = "Ejecutar";
	FormConfig->ImgLoad3->Hint = "Ejecutar";
	FormConfig->ImgSave1->Hint = "Guardar";
	FormConfig->ImgSave2->Hint = "Guardar";
	FormConfig->ImgSave3->Hint = "Guardar";
	FormConfig->ImgTrash1->Hint = "Borrar";
	FormConfig->ImgTrash2->Hint = "Borrar";
	FormConfig->ImgTrash3->Hint = "Borrar";

	MenPrincipal1->Caption = "&Menú Principal"; //menú principal
	MenPrincipal2->Caption = "&Idioma"; //idioma
	Valenciano1->Caption = "&Valenciano"; //valenciano
	Valenciano2->Caption = "&Castellano"; //castellano
	English1->Caption = "&English"; //English
	Grficas1->Caption = "&Gráficas"; //Gráficas
	Barras1->Caption = "&Barras"; //Barras
	Barras2->Caption = "&Torta"; //Torta
	iemproReal1->Caption = "Tiempo &Real"; //Tiempo Real
	Grficas2->Caption = "&Modo"; //Modo
	Claro1->Caption = "&Claro"; //Claro
	Claro2->Caption = "&Oscuro"; //Oscuro
	Ayuda1->Caption = "&Ayuda"; //Ayuda
	Ayuda2->Caption = "&Salir"; //Salir

	FormConfig->Ayuda1->Caption = "&Ayuda"; //Ayuda
}

// BOTON INGLÉS
//---------------------------------------------------------------------------
void __fastcall TForm1::English1Click(TObject *Sender)
{

	Data_Write_Idioma(ID_INGLES);

	Form2->Caption = "Exit";
	Form3->Caption = "Pausa";
	Form4->Caption = "Bar chart";
	Form5->Caption = "Pie chart";
	Form6->Caption = "Real-time chart";
	Form7->Caption = "Help";
	Form8->Caption = "Manual mode help";
	FormConfig->Caption = "Manual mode settings";

	Label1 ->Caption = "Product sorter by weight";
	Label5 ->Caption = "Weight Threshold";
	Label6 ->Caption = "LIGHT";
	Label7 ->Caption = "MEDIUM";
	Label8 ->Caption = "HEAVY";
	RadioGroup1 ->Caption = "Operation:";
	Button1 -> Caption =  "&START";
	Button2 -> Caption =  "&STOP";
	Button3 -> Caption =  "&EXIT";
	Button4 -> Caption = "APPLY CHANGES";
	Button5 -> Caption = "SAVE / LOAD ";
	Label20 ->Caption = "Voltage Output AO-0";
	Label21 ->Caption = "Volts";
	Label2 ->Caption = "Is there a product?";
	Label3->Caption = "Product weight (g)";
	Label4 ->Caption =  "Category";
	Label9 ->Caption = "LIGHT";
	Label10 ->Caption = "MEDIUM";
	Label11 ->Caption = "HEAVY";

	Form2->Label1->Caption ="¿ARE YOU SURE YOU WANT TO EXIT?";
	Form2->Panel1->Caption = "YES";
	Form2->Panel2->Caption = "NO";

	Form3->Label1->Caption="PAUSED WHAT DO YOU WANT TO DO NOW?";
	Form3->Panel2->Caption = "RESTART";
	Form3->Panel1->Caption = "RESUME";

	Form4->Label1->Caption = "Product bar chart";
	Form4->Label2->Caption = "Legend:";
	Form4->Label3->Caption = "Light\n\nMedium\n\nHeavy";

	Form5->Label1->Caption = "Product pie chart";
	Form5->Label2->Caption = "Legend:";
	Form5->Label3->Caption = "Light\n\nMedium\n\nHeavy";

	Form6->Label1->Caption = "Real-time graph";
	Form7->Label1->Caption = "This application uses the simulated NIUsb6008 SimSeny card.\nIt starts when you click Start, then click OK without defining any ports.\n\n To run the program, manually activate the digital input switch (P0.0) to indicate the presence of an object.\n Then move the analog input (AI0) (weight) slider to see changes in the GUI.";
	Form8->Label1->Caption = "This screen is for configuring, saving, and loading different settings for manual mode.\n\nThese settings are fully customizable and can be modified at any time.\n\nIf you click on the play icon, you will load that setting; if you click on the sheet, you will modify the setting; and if you click on the trash can, you will delete it.\n\nYou can also rename the configuration by clicking and typing in the white spaces on the left." ;

	FormConfig->Label1->Caption = "SETTINGS FOR MANUAL MODE";
	FormConfig->BtnCerrar->Caption = "BACK";
	FormConfig->ImgLoad1->Hint = "Execute";
	FormConfig->ImgLoad2->Hint = "Execute";
	FormConfig->ImgLoad3->Hint = "Executer";
	FormConfig->ImgSave1->Hint = "Save";
	FormConfig->ImgSave2->Hint = "Save";
	FormConfig->ImgSave3->Hint = "Save";
	FormConfig->ImgTrash1->Hint = "Delete";
	FormConfig->ImgTrash2->Hint = "Delete";
	FormConfig->ImgTrash3->Hint = "Delete";

	MenPrincipal1->Caption = "&Main Menu"; //menú principal
	MenPrincipal2->Caption = "&Language"; //idioma
	Valenciano1->Caption = "&Valencian"; //valenciano
	Valenciano2->Caption = "&Spanish"; //castellano
	English1->Caption = "&English"; //English
	Grficas1->Caption = "&Graphics"; //Gráficas
	Barras1->Caption = "&Bars"; //Barras
	Barras2->Caption = "&Pie"; //Torta
	iemproReal1->Caption = "&Real Time"; //Tiempo Real
	Grficas2->Caption = "&Mode"; //Modo
	Claro1->Caption = "&Light"; //Claro
	Claro2->Caption = "&Dark"; //Oscuro
	Ayuda1->Caption = "&Help"; //Ayuda
	Ayuda2->Caption = "&Exit"; //Salir

	FormConfig->Ayuda1->Caption = "&Help"; //Ayuda
}


