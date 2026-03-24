//---------------------------------------------------------------------------

#pragma hdrstop
#include "Process.h"

[cite_start]// COMENTAR/DESCOMENTAR SEGÚN SE USE SIMULADOR O TARJETA REAL [cite: 194-197]
//#include "NIDAQmx.h"          // <--- Para Tarjeta Real
#define SS_FALSE_DAQ            // Define modo simulación
#include "SimSeny/ss_nidaqmx.h" // <--- Para Simulador SimSeny

// Espejo de salidas digitales: guarda el estado de los 8 bits del puerto
unsigned short int ultima_salida_digital=0xFF; // 0xFF = 11111111 (Todo OFF en lógica negativa)

// Manejador de la tarea NIDAQmx
TaskHandle actuator_task;

//---------------------------------------------------------------------------
#pragma package(smart_init)

// Gestión de errores: Muestra mensaje y cierra si falla el hardware
void process_error(int32 code, char *suffix) {
	AnsiString msg;
	char buff[200]; // buffer for the error message
	msg = "Error: ";
	msg = msg + suffix;
	msg = msg + "\n";
	msg = msg + "In: ";
	DAQmxGetErrorString (code, buff, 200); // get the error message
	msg = msg + buff;
	ShowMessage(msg);
	exit(1); // force the end of the application
}

// Inicialización del proceso
void process_init(void) {
	int32 daq_error;
	// 1. Crear tarea para actuadores
	daq_error = DAQmxCreateTask("actuator task", &actuator_task);
	if (daq_error != 0)
		process_error(daq_error,"process_init()");
	
	// 2. Añadir canal de salida digital (Port 1 completo)
	// Nota: "DevX" debe coincidir con tu configuración en NI MAX (ej. Dev1, Dev2) [cite: 167]
	daq_error = DAQmxCreateDOChan (actuator_task, "DevX/port1","",DAQmx_Val_ChanForAllLines);
}

// Función de escritura en LEDs con lógica personalizada
// state: LED_ON / LED_OFF
// alternar: Parametro para controlar comportamiento dual (parpadeo vs bateria)
void process_write_led(int state, int alternar) {
	int32 daq_error;
	
	// CASO 1: Modo Alterno/Individual (Bit 0 ON, Bit 1 OFF)
	// Utiliza lógica negativa: 0 = ON, 1 = OFF [cite: 29]
	if (state == LED_ON & alternar == 1) {
		// ~0x01 (invierte 0001 a 1110) -> AND limpia el bit 0 (Lo pone a 0V -> ON)
		// | 0x02 (OR con 0010) -> Pone el bit 1 a 1 (5V -> OFF)
		ultima_salida_digital = ultima_salida_digital & ~0x01|0x02;
	} else {
		// Apagar Led 1 (Bit 0 a 1) y Encender Led 2 (Bit 1 a 0)
		ultima_salida_digital = ultima_salida_digital & ~0x02| 0x01;
	}

	// CASO 2: Modo Batería (Ambos ON o Ambos OFF)
	if (state == LED_ON & alternar == 0) {
		// Encender ambos (Poner bit 0 y bit 1 a 0)
		// ~(0x01|0x02) es ~(0011) -> 1100. El AND limpia los dos últimos bits.
		ultima_salida_digital = ultima_salida_digital & ~(0x01|0x02);
	} else {
		// Apagar ambos (Poner bit 0 y bit 1 a 1)
		ultima_salida_digital = ultima_salida_digital & (0x02|0x01); // Ojo con esta lógica del usuario
	}

	// Escribir el valor calculado en el puerto físico
	daq_error = DAQmxWriteDigitalScalarU32 (actuator_task, true, 0.0,
		ultima_salida_digital, NULL);
	
	if (daq_error != 0)
		process_error(daq_error,"process_write_led()");
}

// Función auxiliar para gestionar la barra de batería (Actividad 4)
// Traduce el estado (0-3) a llamadas de process_write_led
void process_bat(int state) {
	if (state==3) {
		// >75%: Todo ON (usa alternar=0 para afectar a ambos)
		process_write_led(LED_ON, 0);
	}else if(state==2){
		// >50%: LED 1 ON, LED 2 OFF
		process_write_led(LED_ON, 1);
	}else if(state==1){
		// >25%: LED 1 OFF, LED 2 ON (apaga el 1, invierte el 2)
		process_write_led(LED_OFF, 1);
	}else{
		// <25%: Todo OFF
		process_write_led(LED_OFF, 0);
	}
}

/* =============================================================================
   MAPA DE PUERTOS SIMSENY / NI USB-6008
   Referencia visual basada en la interfaz del simulador
=============================================================================

-----------------------------------------------------------------------------
 1. PUERTO DIGITAL 0 (Lado Derecho - Arriba)
    Nombre en SimSeny: P0.0 ... P0.7
    Uso habitual: ENTRADAS DIGITALES (Sensores, pulsadores)
    Acceso en código: "DevX/port0"
-----------------------------------------------------------------------------
 NOMBRE   | MÁSCARA HEX | BINARIO      | DESCRIPCIÓN
 P0.0     | 0x01        | 0000 0001    | Bit 0 del Puerto 0
 P0.1     | 0x02        | 0000 0010    | Bit 1 del Puerto 0
 P0.2     | 0x04        | 0000 0100    | Bit 2 del Puerto 0
 P0.3     | 0x08        | 0000 1000    | Bit 3 del Puerto 0
 P0.4     | 0x10        | 0001 0000    | Bit 4 del Puerto 0
 P0.5     | 0x20        | 0010 0000    | Bit 5 del Puerto 0
 P0.6     | 0x40        | 0100 0000    | Bit 6 del Puerto 0
 P0.7     | 0x80        | 1000 0000    | Bit 7 del Puerto 0

-----------------------------------------------------------------------------
 2. PUERTO DIGITAL 1 (Lado Derecho - Abajo)
    Nombre en SimSeny: P1.0 ... P1.3
    Uso habitual: SALIDAS DIGITALES (LEDs)
    Acceso en código: "DevX/port1"
-----------------------------------------------------------------------------
 NOMBRE   | MÁSCARA HEX | BINARIO      | DESCRIPCIÓN
 P1.0     | 0x01        | 0000 0001    | Bit 0 del Puerto 1 (LED 1)
 P1.1     | 0x02        | 0000 0010    | Bit 1 del Puerto 1 (LED 2)
 P1.2     | 0x04        | 0000 0100    | Bit 2 del Puerto 1
 P1.3     | 0x08        | 0000 1000    | Bit 3 del Puerto 1

-----------------------------------------------------------------------------
 3. ENTRADAS ANALÓGICAS (Lado Izquierdo - Arriba/Centro)
    Nombre en SimSeny: AI0 ... AI7
    Uso: Lectura de voltaje (0-5V o 0-10V)
    NOTA: NO usan HEX. Se llaman por su nombre de cadena ("string").
-----------------------------------------------------------------------------
 ETIQUETA | STRING DE ACCESO EN C++  | DESCRIPCIÓN
 AI0      | "Dev1/ai0"               | Entrada Analógica 0
 AI1      | "Dev1/ai1"               | Entrada Analógica 1
 AI2      | "Dev1/ai2"               | Entrada Analógica 2
 AI3      | "Dev1/ai3"               | Entrada Analógica 3
 AI4      | "Dev1/ai4"               | Entrada Analógica 4 (Solo modo SE)
 AI5      | "Dev1/ai5"               | Entrada Analógica 5 (Solo modo SE)
 AI6      | "Dev1/ai6"               | Entrada Analógica 6 (Solo modo SE)
 AI7      | "Dev1/ai7"               | Entrada Analógica 7 (Solo modo SE)

-----------------------------------------------------------------------------
 4. SALIDAS ANALÓGICAS (Lado Izquierdo - Abajo)
    Nombre en SimSeny: AO0, AO1
    Uso: Generación de voltaje.
    NOTA: NO usan HEX. Se llaman por su nombre de cadena.
-----------------------------------------------------------------------------
 ETIQUETA | STRING DE ACCESO EN C++  | DESCRIPCIÓN
 AO0      | "Dev1/ao0"               | Salida Analógica 0
 AO1      | "Dev1/ao1"               | Salida Analógica 1

-----------------------------------------------------------------------------
 PINES DE POTENCIA Y TIERRA (Informativo, no se programan)
-----------------------------------------------------------------------------
 GND      | Tierra (Ground). Referencia 0V.
 +5V      | Fuente de alimentación de 5 Voltios.
 +2.5V    | Referencia de voltaje de 2.5 Voltios.
 PFI0     | Pin de Función Programable (Triggers/Contadores).
*/