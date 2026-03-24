//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
#include "Process.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;

// Variable global para controlar el estado del parpadeo (Actividad 2 y 3)
int led = 0; 

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
// Botón: INICIAR TARJETA
// Configura la tarjeta NIDAQmx (o el simulador) para empezar a trabajar.
void __fastcall TForm1::BiniciarClick(TObject *Sender)
{
	Biniciar->Enabled = false; // Deshabilita para no reinicializar por error
	process_init();            // Llama a la función de inicialización en Process.cpp
	Bon->Enabled = true;       // Habilita controles manuales
	Boff->Enabled = true;
}
//---------------------------------------------------------------------------
// Botón: SALIR
void __fastcall TForm1::BexitClick(TObject *Sender)
{
	exit(0); // Cierra la aplicación
}
//---------------------------------------------------------------------------
// Botón: LED ON (Manual) - Actividad 1
// Enciende el LED y cambia el color del Shape a Rojo.
void __fastcall TForm1::BonClick(TObject *Sender)
{
	// Llama a la función de escritura. '1' indica modo alterno/específico según tu lógica.
	process_write_led(LED_ON, 1); 
	
	Shape1 -> Brush-> Color = clRed;   // Visualización gráfica ON
	Shape2 -> Brush-> Color = clWhite; // Visualización gráfica OFF
	led=1; // Actualiza estado global
}
//---------------------------------------------------------------------------
// Botón: LED OFF (Manual) - Actividad 1
// Apaga el LED y cambia el color del Shape a Blanco.
void __fastcall TForm1::BoffClick(TObject *Sender)
{
	process_write_led(LED_OFF, 1);
	
	Shape1 -> Brush-> Color = clWhite; // Visualización gráfica OFF
	Shape2 -> Brush-> Color = clRed;   // Visualización gráfica ON (parece invertir lógica para LED 2)
	led=0; // Actualiza estado global
}
//---------------------------------------------------------------------------
// Botón: TIMER ON - Actividad 2
// Activa el temporizador para el parpadeo automático.
void __fastcall TForm1::BtonClick(TObject *Sender)
{
	Timer1 -> Enabled = True;  // Arranca el Timer
	Bton -> Enabled = False;   // Gestión de botones
	Btoff -> Enabled = True;
}
//---------------------------------------------------------------------------
// Botón: TIMER OFF - Actividad 2
// Detiene el temporizador.
void __fastcall TForm1::BtoffClick(TObject *Sender)
{
	Timer1 -> Enabled = False; // Para el Timer
	Bton -> Enabled = True;
	Btoff -> Enabled = False;
}
//---------------------------------------------------------------------------
// Evento: ON TIMER - Actividad 2 y 3 (Parpadeo)
[cite_start]// Se ejecuta automáticamente cada X milisegundos (1000ms según PDF [cite: 215]).
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
	// Comprueba el estado anterior para conmutar (toggle)
	if (led==0) {
		process_write_led(LED_ON, 1);     // Enciende
		Shape1 -> Brush-> Color = clRed;  // Actualiza GUI
		Shape2 -> Brush-> Color = clWhite;
		led=1;                            // Cambia estado a 1
	} else {
		process_write_led(LED_OFF, 1);    // Apaga
		Shape1 -> Brush-> Color = clWhite;
		Shape2 -> Brush-> Color = clRed;
		led=0;                            // Cambia estado a 0
	}
}
//---------------------------------------------------------------------------
// Evento: SCROLLBAR CHANGE - Actividad 4 (Batería)
[cite_start]// Simula el nivel de batería y enciende LEDs según rangos [cite: 245-248].
void __fastcall TForm1::ScrollBar1Change(TObject *Sender)
{
	// Rango > 75%: Ambos LEDs encendidos
	if (ScrollBar1-> Position>75) {
		process_bat(3); // Estado 3: Todo ON
		Shape1 -> Brush-> Color = clRed;
		Shape2 -> Brush-> Color = clRed;
	
	// Rango 50% - 75%: LED 1 ON, LED 2 OFF
	} else if(ScrollBar1-> Position>50) {
		process_bat(2); // Estado 2
		Shape2 -> Brush-> Color = clWhite;
		Shape1 -> Brush-> Color = clRed;
	
	// Rango 25% - 50%: LED 1 OFF, LED 2 ON (Nivel bajo)
	} else if(ScrollBar1-> Position>25){
		process_bat(1); // Estado 1
		Shape1 -> Brush-> Color = clWhite;
		Shape2 -> Brush-> Color = clRed;
	
	// Rango < 25%: Nivel crítico, todo OFF
	} else {
		process_bat(0); // Estado 0
		Shape1 -> Brush-> Color = clWhite;
		Shape2 -> Brush-> Color = clWhite;
	}
}
//---------------------------------------------------------------------------