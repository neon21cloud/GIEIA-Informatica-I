//============================================================================
// ----------------    GUARDAR CONFIGURACIONES MANUALES       ----------------
/*
	Este modulo permite al usuario guardar hasta tres combinaciones de umbrales
    de peso para facilitar el flujo de trabajo

*/
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "ConfigManual.h"
#include "Data.h"
#include "Main.h"
#include "ayuda_modo_manual.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TFormConfig *FormConfig;



// ==========================================================================
// PARTE 1: Inicializar datos y variables, detectar cambios y boton de salir
// ==========================================================================


__fastcall TFormConfig::TFormConfig(TComponent* Owner)
	: TForm(Owner)
{
	CambiosSinGuardar = false;      //inicializar en memoria
}

void __fastcall TFormConfig::FormShow(TObject *Sender)
{
	CambiosSinGuardar = false;     //valor al abrir la ventana
	ActualizarVista();
}

// Si editas el nombre, se detecta un cambio (slot1)
void __fastcall TFormConfig::EditNombre1Change(TObject *Sender)
{
	CambiosSinGuardar = true;
}

// Si editas el nombre, se detecta un cambio (slot2)
void __fastcall TFormConfig::EditNombre2Change(TObject *Sender)
{
	CambiosSinGuardar = true;
}

// Si editas el nombre, se detecta un cambio (slot3)
void __fastcall TFormConfig::EditNombre3Change(TObject *Sender)
{
	CambiosSinGuardar = true;
}

// BOTÓN VOLVER / SALIR
void __fastcall TFormConfig::BtnCerrarClick(TObject *Sender)
{
	if (CambiosSinGuardar) {

		// Si hay cambios sin guardar y pulsas que no, te quedas en el form
		if (MessageDlg("Hay cambios sin guardar. ¿Salir y perderlos?",
			mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0) == mrNo)
        {
			// Te quedas en el form
			return;
		}
	}

	// Si vas a salir sin cargar,
	// como el botón 'Cargar' cierra la ventana automáticamente,
	// si estamos aquí es que el usuario NO ha pulsado 'Cargar'

	if (MessageDlg("No has cargado ninguna configuración al panel principal.\n¿Salir de todas formas?",
		mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0) == mrNo)
	{
		return;
	}

	FormConfig->Close();
}

// ==========================================================================
// PARTE 2: Actializar interfaz de imagenes y slots de memoria
// ==========================================================================

/*

El codigo es mas sencillo de lo que parece.


1. ActualizarVista(): Como trabajamos por imagenes,

   - Sincroniza lo que el usuario ve (Interfaz) con lo que hay GUARDADO en Data.cpp
   - Es necesario para saber que botones mostrar
   - Esta dividida en tres bloques, una por cada slot
   - La logica es la misma para cada slot

	 La función lee cada Slot (0, 1, 2) y decide:
	 * 	Si el Slot está LLENO (.Ocupado = true): Muestra el nombre, los números y todos los iconos
	 * 	Si el Slot está VACÍO (.Ocupado = false): Pone los valores por defecto y oculta los botones menos el de guardar


2. Las funciones de los slots (Repetidas 3 veces, 9 en total): Cargar, guardar, borrar.

	>> SALVAR (Lápiz): [DE MÁQUINA -> A SLOT]
	  - Lee los mínimos/máximos que hay en Data.cpp en ese momento
	  - Lee el nombre del Edit
	  - Lo guarda en la memoria (memoria_slots[index])
	  - Actualiza la etiqueta visual al instante para mostrar los números recien guardados.

   >> CARGAR (Play): [DE SLOT -> A PANTALLA PRINCIPAL]
	  - Lee los datos guardados en el slot
	  - NO los mete en data.cpp, sino en los TEdits del Main para validarlos con el boton Aplicar Cambios)
	  - Cierra la ventana.

   >> BORRAR (Papelera): [LIMPIEZA]
	  - Marca el slot como vacío en memoria (.Ocupado = false).
	  - Restaura visualmente el slot a su estado inicial
	  - No borra los datos, pero con .Ocupado = false ya no se puede acceder


3. Arquitectura de Memoria. Está toda en Data.cpp y Data.h

La estructura de memoria de la configuracion manual actua como una base de datos temporal
y queda separada del separada del GUI.
Al cerrar ConfigManual se borra, pero mientras está abierto mantiene los datos de los 3 botones.

A.	En "Data.h": contiene el struct con los datos necesarios:
	bool Ocupado, String Nombre y los 6 umbrales de int L_Min... P_Max

B. 	En "Data.cpp". Array de tres structs, uno para cada slot;
	y las funciones para leerlo, escribir en el o borrar su contenido.
	Main y ConfigManual NUNCA tocan el array "memoria_slots" directamente, usan las tres funciones


*/



// ==========================================================================


//---------------------------------------------------------------------------
// 1. UPDATE VISUAL (Se llama al abrir y al guardar/borrar)
// Es necesario para saber que botones mostrar.
// La lógica es la misma para cada slot
//---------------------------------------------------------------------------


void TFormConfig::ActualizarVista()
{
    // ================= SLOT 1 =================
    TConfigSlot s1 = Data_Read_Slot(0);

	// Si el slot está ocupado, mostrar los valores y cargar todos los iconos
    if (s1.Ocupado) {
        EditNombre1->Text = s1.Nombre;

		// COLUMNA 1: LIGERO
        LblLig1->Caption = "LIGERO\n" + IntToStr(s1.L_Min) + "-" + IntToStr(s1.L_Max);

        // COLUMNA 2: MEDIO
        LblMed1->Caption = "MEDIO\n" + IntToStr(s1.M_Min) + "-" + IntToStr(s1.M_Max);

        // COLUMNA 3: PESADO
        LblPes1->Caption = "PESADO\n" + IntToStr(s1.P_Min) + "-" + IntToStr(s1.P_Max);

        // Iconos
        ImgSave1->Visible = true; ImgLoad1->Visible = true; ImgTrash1->Visible = true;
	}

	// Si el slot está vacío, mostrar los valores por defecto y solo mostrar el icono de guardar
    else {

		if (!CambiosSinGuardar){

		EditNombre1->Text = "Configuración 1";
		LblLig1->Caption = "";
		LblMed1->Caption = "Vacío / Buit / Empty";
        LblPes1->Caption = "";
		ImgSave1->Visible = true; ImgLoad1->Visible = false; ImgTrash1->Visible = false;

		}
	}

    // ================= SLOT 2 (Repetir lógica) =================
    TConfigSlot s2 = Data_Read_Slot(1);
    if (s2.Ocupado) {
        EditNombre2->Text = s2.Nombre;
        LblLig2->Caption = "LIGERO\n" + IntToStr(s2.L_Min) + "-" + IntToStr(s2.L_Max);
        LblMed2->Caption = "MEDIO\n" + IntToStr(s2.M_Min) + "-" + IntToStr(s2.M_Max);
        LblPes2->Caption = "PESADO\n" + IntToStr(s2.P_Min) + "-" + IntToStr(s2.P_Max);

        ImgSave2->Visible = true; ImgLoad2->Visible = true; ImgTrash2->Visible = true;
    } else {
        if (!CambiosSinGuardar) EditNombre2->Text = "Configuración 2";
		LblLig2->Caption = ""; LblMed2->Caption = "Vacío / Buit / Empty"; LblPes2->Caption = "";
        ImgSave2->Visible = true; ImgLoad2->Visible = false; ImgTrash2->Visible = false;
    }

    // ================= SLOT 3 =================
    TConfigSlot s3 = Data_Read_Slot(2);
    if (s3.Ocupado) {
        EditNombre3->Text = s3.Nombre;
        LblLig3->Caption = "LIGERO\n" + IntToStr(s3.L_Min) + "-" + IntToStr(s3.L_Max);
        LblMed3->Caption = "MEDIO\n" + IntToStr(s3.M_Min) + "-" + IntToStr(s3.M_Max);
        LblPes3->Caption = "PESADO\n" + IntToStr(s3.P_Min) + "-" + IntToStr(s3.P_Max);

        ImgSave3->Visible = true; ImgLoad3->Visible = true; ImgTrash3->Visible = true;
    } else {
        if (!CambiosSinGuardar) EditNombre3->Text = "Configuración 3";
        LblLig3->Caption = ""; LblMed3->Caption = "Vacío / Buit / Empty"; LblPes3->Caption = "";
        ImgSave3->Visible = true; ImgLoad3->Visible = false; ImgTrash3->Visible = false;
    }
}



// ==========================================================================
// SLOT 1
// ==========================================================================

// FUNCION PARA SALVAR CONFIGURACION ----------------------------------------
void __fastcall TFormConfig::ImgSave1Click(TObject *Sender)
{

	// Creamos un struct llamado ´nuevo (declarado en data.cpp y .h)
	TConfigSlot nuevo;

	// Guardamos nombre y valores actuales de la máquina
	nuevo.Nombre = EditNombre1->Text;
	if (nuevo.Nombre.IsEmpty()) nuevo.Nombre = "Configuración 1";                   // Si no hay nombre nuevo, se da este

	nuevo.L_Min = Data_Read_Ligero_Min(); nuevo.L_Max = Data_Read_Ligero_Max();
	nuevo.M_Min = Data_Read_Medio_Min();  nuevo.M_Max = Data_Read_Medio_Max();
	nuevo.P_Min = Data_Read_Pesado_Min(); nuevo.P_Max = Data_Read_Pesado_Max();

	Data_Write_Slot(0, nuevo);

	// ACTUALIZACIÓN VISUAL INMEDIATA
	ActualizarVista();

	CambiosSinGuardar = false;      //Relevante para el boton de salir
	ShowMessage("Guardado.");
}


// FUNCION PARA CARGAR CONFIGURACION ----------------------------------------
void __fastcall TFormConfig::ImgLoad1Click(TObject *Sender)
{
	if (!ImgLoad1->Visible) return;
	if (MessageDlg("Se cargarán los datos en pantalla (sin aplicar).\n¿Continuar?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0) == mrNo) return;

	TConfigSlot s = Data_Read_Slot(0);

    // Inyectar solo visualmente en Main
    Form1->Edit1->Text = IntToStr(s.L_Min); Form1->Edit2->Text = IntToStr(s.L_Max);
    Form1->Edit3->Text = IntToStr(s.M_Min); Form1->Edit4->Text = IntToStr(s.M_Max);
    Form1->Edit5->Text = IntToStr(s.P_Min); Form1->Edit6->Text = IntToStr(s.P_Max);

    // Cargar los datos cierra la pantalla de configuracion manual
    ShowMessage("Cargado en pantalla. Recuerde pulsar 'APLICAR CAMBIOS'.");
    CambiosSinGuardar = false;
    this->Close();
}

// FUNCION PARA BORRAR CONFIGURACION ----------------------------------------
void __fastcall TFormConfig::ImgTrash1Click(TObject *Sender)
{

	if (MessageDlg("¿Borrar Slot 1?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
        Data_Delete_Slot(0);
		EditNombre1->Text = "Configuración 1";
		LblLig1->Caption = "";
		LblMed1->Caption = "Vacío / Buit / Empty";
		LblPes1->Caption = "";
        ImgLoad1->Visible = false; ImgTrash1->Visible = false;
        CambiosSinGuardar = false;
    }
}

// ==========================================================================
// SLOT 2
// ==========================================================================
void __fastcall TFormConfig::ImgSave2Click(TObject *Sender)
{
    TConfigSlot nuevo;
    nuevo.Nombre = EditNombre2->Text;
    if (nuevo.Nombre.IsEmpty()) nuevo.Nombre = "Configuración 2";

    nuevo.L_Min = Data_Read_Ligero_Min(); nuevo.L_Max = Data_Read_Ligero_Max();
    nuevo.M_Min = Data_Read_Medio_Min();  nuevo.M_Max = Data_Read_Medio_Max();
    nuevo.P_Min = Data_Read_Pesado_Min(); nuevo.P_Max = Data_Read_Pesado_Max();

    Data_Write_Slot(1, nuevo);

	ActualizarVista();
    CambiosSinGuardar = false;
    ShowMessage("Guardado.");
}

void __fastcall TFormConfig::ImgLoad2Click(TObject *Sender)
{
    if (!ImgLoad2->Visible) return;
    if (MessageDlg("Cargar en pantalla?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0) == mrNo) return;
    TConfigSlot s = Data_Read_Slot(1);
	Form1->Edit1->Text = IntToStr(s.L_Min); Form1->Edit2->Text = IntToStr(s.L_Max);
	Form1->Edit3->Text = IntToStr(s.M_Min); Form1->Edit4->Text = IntToStr(s.M_Max);
	Form1->Edit5->Text = IntToStr(s.P_Min); Form1->Edit6->Text = IntToStr(s.P_Max);
    ShowMessage("Cargado.");
    CambiosSinGuardar = false;
    this->Close();
}

void __fastcall TFormConfig::ImgTrash2Click(TObject *Sender)
{
	if (MessageDlg("¿Borrar Slot 2?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
        Data_Delete_Slot(1);
		EditNombre2->Text = "Configuración 2";
		LblLig2->Caption = "";
		LblMed2->Caption = "Vacío / Buit / Empty";
		LblPes2->Caption = "";
        ImgLoad2->Visible = false; ImgTrash2->Visible = false;
        CambiosSinGuardar = false;
    }
}

// ==========================================================================
// SLOT 3
// ==========================================================================
void __fastcall TFormConfig::ImgSave3Click(TObject *Sender)
{
    TConfigSlot nuevo;
    nuevo.Nombre = EditNombre3->Text;
    if (nuevo.Nombre.IsEmpty()) nuevo.Nombre = "Configuración 3";

    nuevo.L_Min = Data_Read_Ligero_Min(); nuevo.L_Max = Data_Read_Ligero_Max();
    nuevo.M_Min = Data_Read_Medio_Min();  nuevo.M_Max = Data_Read_Medio_Max();
    nuevo.P_Min = Data_Read_Pesado_Min(); nuevo.P_Max = Data_Read_Pesado_Max();

    Data_Write_Slot(2, nuevo);

	ActualizarVista();
    CambiosSinGuardar = false;
    ShowMessage("Guardado.");
}

void __fastcall TFormConfig::ImgLoad3Click(TObject *Sender)
{
    if (!ImgLoad3->Visible) return;
	if (MessageDlg("Cargar en pantalla?", mtWarning, TMsgDlgButtons() << mbYes << mbNo, 0) == mrNo) return;
    TConfigSlot s = Data_Read_Slot(2);
    Form1->Edit1->Text = IntToStr(s.L_Min); Form1->Edit2->Text = IntToStr(s.L_Max);
    Form1->Edit3->Text = IntToStr(s.M_Min); Form1->Edit4->Text = IntToStr(s.M_Max);
    Form1->Edit5->Text = IntToStr(s.P_Min); Form1->Edit6->Text = IntToStr(s.P_Max);
    ShowMessage("Cargado.");
    CambiosSinGuardar = false;
    this->Close();
}

void __fastcall TFormConfig::ImgTrash3Click(TObject *Sender)
{
	if (MessageDlg("¿Borrar Slot 3?", mtConfirmation, TMsgDlgButtons() << mbYes << mbNo, 0) == mrYes) {
        Data_Delete_Slot(2);
        EditNombre3->Text = "Configuración 3";
		LblLig3->Caption = "";
		LblMed3->Caption = "Vacío / Buit / Empty";
		LblPes3->Caption = "";
        ImgLoad3->Visible = false; ImgTrash3->Visible = false;
        CambiosSinGuardar = false;
    }
}
void __fastcall TFormConfig::Ayuda1Click(TObject *Sender)
{
	Form8->Show();
}
//---------------------------------------------------------------------------

