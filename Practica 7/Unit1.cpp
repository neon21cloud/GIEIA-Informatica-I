/*
================================================================================
DOCUMENTACIÓN DEL PROYECTO: ENTRADA Y SALIDA ANALÓGICA (PRÁCTICA 7)
================================================================================

1. DESCRIPCIÓN GENERAL
--------------------------------------------------------------------------------
Este proyecto implementa un sistema de control y monitorización de temperatura
utilizando la tarjeta de adquisición de datos NI USB-6008 (o su simulador SimSeny).
Combina la lectura de un sensor analógico (LM335) con el control de una salida
analógica de voltaje.

2. FUNCIONALIDAD GLOBAL
--------------------------------------------------------------------------------
A) Monitorización de Temperatura (Entrada Analógica - AI0):
   - Lee el voltaje del sensor LM335 conectado al canal AI0.
   - Convierte el voltaje a grados Celsius (ºC).
   - Visualiza la temperatura numéricamente y mediante una barra gráfica (termómetro).
   - Sistema de Alarma: Compara la temperatura actual con un umbral definido por
     el usuario (ScrollBar2). Si se supera, activa una alerta visual (Amarillo).

B) Generación de Voltaje (Salida Analógica - AO0):
   - Permite al usuario seleccionar un nivel de salida (0-100%) mediante ScrollBar1.
   - Traduce este porcentaje a un voltaje real (0-5V) y lo envía al canal AO0.

3. ESTRUCTURA DE ARCHIVOS
--------------------------------------------------------------------------------
A) Unit1.cpp (Interfaz de Usuario / Lógica de Control):
   - Gestiona el Timer (Timer1) que refresca la lectura cada 500ms.
   - Controla la lógica visual del termómetro (cálculo de altura de pixels).
   - Gestiona los eventos de los ScrollBars (Ajuste de Alarma y Salida de Voltaje).

B) Process.cpp (Driver de Hardware):
   - Configura la tarjeta (process_init) creando tareas para Entrada y Salida.
   - process_read_temperature(): Lee voltaje y aplica la fórmula del LM335.
   - process_analogOutput(): Escribe el voltaje calculado en el puerto físico.

================================================================================
*/



//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include "Process.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
// Botón INICIAR TARJETA
// Inicializa el hardware y habilita los controles de usuario.
void __fastcall TForm1::BiniciarClick(TObject *Sender)
{
	Biniciar->Enabled = false;  // Evita doble inicialización
	process_init();             // Configura canales AI0 y AO0 en Process.cpp
	Timer1->Enabled = true;     // Arranca el ciclo de lectura automática
	ScrollBar1->Enabled = true; // Habilita el control de salida analógica
}
//---------------------------------------------------------------------------
// Evento ON TIMER (Lectura cíclica y Lógica de Alarma)
// Se ejecuta cada X ms (según configuración del Timer) para refrescar la GUI.
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
	double temperatura;
	int temp_alarma;
	
	// 1. Obtener temperatura real desde el hardware
	temperatura = process_read_temperature();

	// 2. Limitar visualmente los valores (Clamping) entre 0 y 100 ºC
	if (temperatura < 0) temperatura = 0.0;
	if (temperatura > 100) temperatura = 100;

	// 3. Obtener el umbral de alarma definido por el usuario (ScrollBar2)
	temp_alarma = ScrollBar2->Position;

	// 4. Lógica de Alarma: ¿Supera la temperatura el límite?
	if (int(temperatura) > temp_alarma) {
		// CASO ALARMA ACTIVA:
		ShapeAlarma->Brush ->Color = clYellow; // Fondo Amarillo
		Level->Height = 0;                     // Oculta la barra de nivel normal
		Label1->Caption = "Overheat !";        // Mensaje de advertencia

	} else {
		// CASO NORMAL:
		ShapeAlarma->Brush->Color = clWhite;   // Fondo Blanco
		
		// Formatear el valor de temperatura con dos dígitos decimales usando AnsiString
		AnsiString tempStr = AnsiString().sprintf("%.2f", temperatura) + " ºC";
		Label1->Caption = tempStr;

		// Animación del Termómetro (Shape Level)
		// Calcula la altura en píxeles proporcional a la temperatura (0-100%)
		int frameHeight = ShapeAlarma->Height; // Altura total disponible
		int newHeight = int(temperatura) * frameHeight / 100;

		Level->Height = newHeight;
		
		// Ajusta la posición Top para que la barra crezca desde abajo hacia arriba
		// (En VCL, la coordenada 0,0 es la esquina superior izquierda)
		Level->Top = ShapeAlarma->Top + ShapeAlarma->Height - newHeight;
	}
}
//---------------------------------------------------------------------------
// Botón SALIR
void __fastcall TForm1::BexitClick(TObject *Sender)
{
	exit(0); // Cierra la aplicación
}
//---------------------------------------------------------------------------
// Evento ScrollBar1 (Control de Salida Analógica)
// Convierte la posición (0-100) a Voltaje (0-5V) y lo escribe en la tarjeta.
void __fastcall TForm1::ScrollBar1Change(TObject *Sender)
{
	double volts;
	// Fórmula de conversión: 100% = 5.0 Voltios
	volts = 5.0 * ScrollBar1->Position / 100.0;
	
	// Envía el voltaje calculado al puerto AO0
	process_analogOutput(volts);
}
//---------------------------------------------------------------------------