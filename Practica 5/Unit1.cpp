//---------------------------------------------------------------------------

#include <vcl.h> // Incluye la librería de componentes visuales de C++ Builder
#pragma hdrstop

#include "Unit1.h"    // Cabecera del formulario principal
#include "Process.h"  // Cabecera del módulo Process que gestiona la comunicación con la tarjeta USB-6008 [cite: 80, 81]

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1; // Puntero al formulario principal


//---------------------------------------------------------------------------
// Constructor del formulario
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
// Evento al hacer clic en el botón "INICIAR TARJETA"
// Inicializa la comunicación con el hardware NI USB-6008.
void __fastcall TForm1::BiniciarClick(TObject *Sender)
{
 // Deshabilita el botón "Iniciar" para evitar reinicializaciones accidentales [cite: 69]
 Biniciar->Enabled = false;

 // Llama a la función del módulo Process para configurar la tarjeta y los puertos [cite: 69, 133]
 process_init();

 // Habilita el botón "LEER SENSOR" ahora que la tarjeta está lista [cite: 70]
 BLeerEstado->Enabled = true;

}
//---------------------------------------------------------------------------
// Evento al hacer clic en el botón "SALIR"
void __fastcall TForm1::BExitClick(TObject *Sender)
{
     // Cierra la aplicación completamente y devuelve el control al SO [cite: 72]
     exit(0);
}
//---------------------------------------------------------------------------
// Evento al hacer clic en "LEER SENSOR" (Lectura Manual)
// Lee el estado actual de los sensores digitales y actualiza la interfaz.
void __fastcall TForm1::BLeerEstadoClick(TObject *Sender)
{
	int i; int j; // Variables para guardar el estado de los dos sensores (Activity 2) [cite: 222]

    // Lee los sensores P0.0 y P0.1 usando la función del módulo Process
	process_read_sensors(&i, &j);

    // --- Lógica para el Sensor 1 ---
    // Comprueba si el sensor 1 está activado (lógica negativa manejada en process) [cite: 77]
	if (i == SENSOR_ON)
	Lestado->Caption = "ON: SENSOR 1 ACTIVADO"; // Actualiza etiqueta visual
	else
	Lestado->Caption = "OFF: SENSOR 1 DESACTIVADO";

    // --- Lógica para el Sensor 2 (Actividad 2) --- [cite: 225]
	if (j == SENSOR_ON)
	Lestado1->Caption = "ON: SENSOR 2 ACTIVADO";
	else
	Lestado1->Caption = "OFF: SENSOR 2 DESACTIVADO";

    // --- Historial (Actividad 4) ---
    // Añade una entrada al ListBox con la fecha/hora y el estado del sensor 1 [cite: 280]
	actualizarHistorial(i); // Actualizar el historial
}
//---------------------------------------------------------------------------






// Evento para el botón de apagado del Timer (TIMER OFF)
void __fastcall TForm1::BoffClick(TObject *Sender)
{
    // Si el timer está corriendo, lo detiene [cite: 201]
	if (Timer1->Enabled == true) {
	 Timer1->Enabled = false;
     // Gestión de la interfaz: deshabilita botón OFF y habilita botón ON
	 Boff->Enabled = false;
	 Bon->Enabled = true;
	}
}
//---------------------------------------------------------------------------

// Evento para el botón de encendido del Timer (TIMER ON)
// Activa la lectura automática periódica (Actividad 1) [cite: 196]
void __fastcall TForm1::BonClick(TObject *Sender)
{
    // Si el timer está parado, lo arranca
	if (Timer1->Enabled == false) {
	 Timer1->Enabled = true;
     // Gestión de la interfaz: habilita botón OFF y deshabilita botón ON
	 Boff->Enabled = true;
     Bon->Enabled = false;
	}
}
//---------------------------------------------------------------------------
// Función auxiliar para registrar eventos en el ListBox (Actividad 4)
// Recibe el estado del sensor y añade una línea con Timestamp + Texto
void __fastcall TForm1::actualizarHistorial(int estado) {
TDateTime ahora = Now(); // Obtener la fecha y hora actual del sistema [cite: 259]
AnsiString estadoSensor;

// Determina el texto a mostrar basado en el estado recibido [cite: 260-265]
if (estado == SENSOR_ON) {
 estadoSensor = "ON: SENSOR ACTIVADO";
} else {
 estadoSensor = "OFF: SENSOR DESACTIVADO";
 }

// Concatena la hora y el mensaje de estado [cite: 267]
AnsiString entrada = ahora.DateTimeString() + " - " + estadoSensor;

// Añade la cadena final al componente ListBox (LHistorial) [cite: 268]
Form1->LHistorial->Items->Add(entrada);
 }


// Evento OnTimer: Se ejecuta automáticamente cada X milisegundos (según Interval)
// Realiza lo mismo que la lectura manual pero de forma periódica (Actividad 1) [cite: 203]
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
    int i; int j;
    // Lee ambos sensores
	process_read_sensors(&i, &j);

    // Actualiza la etiqueta del Sensor 1
	if (i == SENSOR_ON)
	Lestado->Caption = "ON: SENSOR 1 ACTIVADO";
	else
	Lestado->Caption = "OFF: SENSOR 1 DESACTIVADO";

    // Actualiza la etiqueta del Sensor 2
	if (j == SENSOR_ON)
	Lestado1->Caption = "ON: SENSOR 2 ACTIVADO";
	else
	Lestado1->Caption = "OFF: SENSOR 2 DESACTIVADO";
    
    // Nota: Aquí no se llama a actualizarHistorial() para evitar llenar la lista muy rápido,
    // tal como parece indicar el código original.
}
//---------------------------------------------------------------------------

// Evento al salir del campo de texto (Edit1) - Actividad 3
// Permite modificar la velocidad del Timer en tiempo de ejecución [cite: 227]
void __fastcall TForm1::Edit1Exit(TObject *Sender)
{
    // Convierte el texto introducido por el usuario a un número entero [cite: 235]
    int nuevoIntervalo = Edit1->Text.ToInt();
    
    // Validación para asegurar que el tiempo es positivo [cite: 243]
	if (nuevoIntervalo > 0) {
 	// Asignar el nuevo intervalo al Timer (en milisegundos)
	Timer1->Interval = nuevoIntervalo;
	} else {
    // Si no es válido, muestra un mensaje de error [cite: 248]
     ShowMessage("Por favor, introduce un número positivo.");
	}
 }

//---------------------------------------------------------------------------

// Evento para el botón "Limpiar Historial" (Actividad 4, paso 286)
void __fastcall TForm1::Button1Click(TObject *Sender)
{
// Borra todas las líneas almacenadas en el ListBox [cite: 293]
LHistorial->Clear();
}
//---------------------------------------------------------------------------