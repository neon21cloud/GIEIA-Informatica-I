//============================================================================
// ----------------           MODULO DE PROCESS               ----------------
/*
	MODULO DE PROCESS:

	Process es el traductor entre el codigo y la tarjeta NIUsb6008.
	SimSeny arranca al darle a comenzar. Luego se le da a OK sin definir ningun puerto.
	Para ejecutarlo, se activa manualmente el interruptor de la entrada digital (P0.0) para indicar presencia de objeto.
	Luego se mueve el deslizador de la entrada analógica (AI0) (peso) para ver cambios en la GUI.
	En V1 del programa estos números eran generados de forma aleatoria.

	Process solo habla con la tarjeta. Es el secuenciador quien, a través de las funciones
    de process, almacena en variables que se pasan a data.

*/
//---------------------------------------------------------------------------



#pragma hdrstop
#include "Process.h"
#pragma package(smart_init)

// Definimos que usamos SimSeny
#define SS_FALSE_DAQ
#include "SimSeny/ss_nidaqmx.h"


// Variable interna que recoge el peso sin filtro aunque sea negativo.
// Se usa para el mensaje de aviso solamente
double gramos = 0.0;

// las funciones de la librería NIDAQmx obliga a usar variables taskhandles
TaskHandle TareaEntradaDig = 0;
TaskHandle TareaSalidaDig  = 0;
TaskHandle TareaEntradaAna = 0;
TaskHandle TareaSalidaAna  = 0;


// CONFIGURAR TARJETA
//---------------------------------------------------------------------------
// Antes: void process_init(void);
// AHORA: Devuelve true si arrancó bien, false si falló/canceló

bool process_init(void)
{
	// Crear tarea con el taskhandle
	// Configurar el canal
	// Empezar la tarea

	// Si le das a cancelar al arrancar simSeny, se quedarán en 0. (0=Error)
	TareaEntradaDig = 0;
	TareaSalidaDig  = 0;
	TareaEntradaAna = 0;
	TareaSalidaAna  = 0;


	// Config ENTRADA DIGITAL (Presencia - Puerto 0 (P0.0))
	DAQmxCreateTask("TareaDI", &TareaEntradaDig);
	DAQmxCreateDIChan(TareaEntradaDig, "Dev1/port0", "", DAQmx_Val_ChanForAllLines);    						// "Dev1/port0" significa el puerto 0 completo de la tarjeta 1
	DAQmxStartTask(TareaEntradaDig);

	// Config SALIDA DIGITAL (Clasificadores - Puerto 1 (P1.0, P1.1, P1.2))
	DAQmxCreateTask("TareaDO", &TareaSalidaDig);
	DAQmxCreateDOChan(TareaSalidaDig, "Dev1/port1", "", DAQmx_Val_ChanForAllLines);
	DAQmxStartTask(TareaSalidaDig);

	// Config ENTRADA ANALÓGICA (Peso - AI0)
	DAQmxCreateTask("TareaAI", &TareaEntradaAna);
	DAQmxCreateAIVoltageChan(TareaEntradaAna, "Dev1/ai0", "", DAQmx_Val_RSE, 0.0, 5.0, DAQmx_Val_Volts, NULL);  // Rango 0 a 5 Volts.
	DAQmxStartTask(TareaEntradaAna);

	// Configurar SALIDA ANALÓGICA (Control externo - AO0)
	DAQmxCreateTask("TareaAO", &TareaSalidaAna);
	DAQmxCreateAOVoltageChan(TareaSalidaAna, "Dev1/ao0", "", 0.0, 5.0, DAQmx_Val_Volts, NULL);
	DAQmxStartTask(TareaSalidaAna);


	// Si le das a cancelar en Simseny, alguna de estas seguirá siendo 0: reportar fracaso
	if (TareaEntradaDig == 0) return false;
    if (TareaSalidaDig == 0)  return false;
    if (TareaEntradaAna == 0) return false;
	if (TareaSalidaAna == 0)  return false;

	//Devolver el bool de error
	return true; //exito

}



//============================================================================



// LECTURA PRESENCIA (DIGITAL, 1 PUERTO)
//---------------------------------------------------------------------------
TStatusPresencia process_read_presencia_sensor(void)
{
	uInt32 dato_leido = 0;

	// Leemos el puerto digital entero (puerto 0: p0.0)
	DAQmxReadDigitalScalarU32(TareaEntradaDig, 10.0, &dato_leido, NULL);

	// El estado de presencia está en el Bit 0 de dato_leido.
	// Dato_leido contiene la infomacion de todas las entradas.
		/* Una tarjeta E/S DIGITAL entrega las entradas en un único entero.
		(lo mismo para las salidas)
		(para las E/S analogicas, cada una va por separado)
			Ese entero tiene típicamente:
			bit 0 → entrada 0
			bit 1 → entrada 1
			bit 2 → entrada 2
		*/
	// El enunciado dice: 0 = Si hay producto, 1 = No hay producto.
	if ((dato_leido & 1) == 0) {  					//Aisla el bit0 y lo compara
		return PRESENCIA_SI; 						// El bit es 0, hay pieza
	} else {
		return PRESENCIA_NO; 						// El bit es 1, no hay pieza
	}
}


// LECTURA PESO (ANALOGICA)
//---------------------------------------------------------------------------

// Funcion solo para saber si hay negativos reales
// Se llama el main para actualizar el GUI
double process_read_peso_raw(void)
{
    return gramos;
}


double process_read_peso(void)
{
	float64 voltios = 0.0;

	// Leemos el voltaje que entra por AI0
	DAQmxReadAnalogScalarF64(TareaEntradaAna, 10.0, &voltios, NULL);

	// Conversión: 5 Voltios son 5000 gramos
	gramos = voltios * 1000.0;

	// Evitar negativos por si acaso
	if (gramos < 0) return 0;

	return gramos;
}


// SALIDA CATEGORIA(DIGITAL, 3 PUERTOS)
//---------------------------------------------------------------------------
void process_write_clasificador(TStatusClasificador categoria)
{
	// Lógica Negativa: 0 activa, 1 desactiva.
	// 0xFF (255) en binario es 11111111 (todo apagado)
	uInt32 valor_a_escribir = 0xFF;

	if (categoria == LIGERO) {
		// Activar P1.0 (bit 0 a 0) -> 11111110 (254 o 0xFE)
		valor_a_escribir = 0xFE;
	}
	else if (categoria == MEDIO) {
		// Activar P1.1 (bit 1 a 0) -> 11111101 (253 o 0xFD)
		valor_a_escribir = 0xFD;
	}
	else if (categoria == PESADO) {
		// Activar P1.2 (bit 2 a 0) -> 11111011 (251 o 0xFB)
		valor_a_escribir = 0xFB;
	}
	// Si es NINGUNO, se queda en 0xFF (todo apagado)

	// Escribimos en el puerto
    DAQmxWriteDigitalScalarU32(TareaSalidaDig, 1, 10.0, valor_a_escribir, NULL);
}


// SALIDA VOLTIOS (ANALOGICA)
//---------------------------------------------------------------------------
void process_write_AO0(double voltios)
{
	// Proteccion para no pasarnos de 5V
	if (voltios > 5.0) voltios = 5.0;
	if (voltios < 0.0) voltios = 0.0;

	// Escribimos en el puerto
	DAQmxWriteAnalogScalarF64(TareaSalidaAna, 1, 10.0, voltios, NULL);
}
