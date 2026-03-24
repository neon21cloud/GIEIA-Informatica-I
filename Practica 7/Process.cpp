//---------------------------------------------------------------------------

#pragma hdrstop

#include "Process.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

// Configuración para usar el simulador SimSeny.
// Si usas la tarjeta real, comenta el #define y descomenta #include "NIDAQmx.h"
//#include "NIDAQmx.h"
#define SS_FALSE_DAQ
#include "SimSeny/ss_nidaqmx.h"

// Manejadores de tareas (Tasks) para NIDAQmx
TaskHandle temperature_sensor_task; // Para Entrada Analógica (AI)
TaskHandle analog_output_task;      // Para Salida Analógica (AO)

// Gestión de Errores --------------------------------------------------
// Muestra un mensaje y cierra la aplicación si falla el hardware.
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

// Inicialización del Proceso ------------------------------------------
// Configura los canales de entrada y salida antes de usar la tarjeta.
void process_init(void) {
	int32 daq_error;

	// -- 1. Preparación del Sensor de Temperatura (Entrada Analógica) --
	daq_error = DAQmxCreateTask("temperature task", &temperature_sensor_task);
	if (daq_error != 0)
		process_error(daq_error, "Error en process_init()->temperature_1");

	// Configura canal AI0 en dispositivo "Dev2" (Rango 0 a 10V)
	// Nota: Verifica si tu simulador/tarjeta usa "Dev1" o "Dev2"
	daq_error = DAQmxCreateAIVoltageChan(temperature_sensor_task, "Dev2/ai0", "", DAQmx_Val_RSE, 0.0, 10.0, DAQmx_Val_Volts, NULL);
	if (daq_error != 0)
		process_error(daq_error, "Error en process_init()->temperature_2");

	// -- 2. Configurar la Salida Analógica (AO0) --
	daq_error = DAQmxCreateTask("Salida Analógica AO0", &analog_output_task);
	if (daq_error != 0)
		process_error(daq_error, "Error en process_init()->Digital Output 1");

	// Configura canal AO0 en dispositivo "Dev2" (Rango 0 a 5V)
	daq_error = DAQmxCreateAOVoltageChan(analog_output_task, "Dev2/ao0", "", 0, 5.0,
		DAQmx_Val_Volts, NULL);
	if (daq_error != 0)
		process_error(daq_error, "Error en process_init()->Digital Output 2");
}

// Lectura del Sensor de Temperatura -----------------------------------
// Lee voltaje y convierte a grados Celsius según LM335.
double process_read_temperature(void) {
	int32 daq_error;
	float64 volts;
	double degrees;

	// Lee voltaje del sensor analógico (AI0)
	daq_error = DAQmxReadAnalogScalarF64 (temperature_sensor_task, 1.0, &volts, NULL);
	if (daq_error != 0)
		process_error(daq_error, "Error en process_read_temperature()");

	// Convert volts to ºC with LM335 transference function
	// Fórmula: (Voltaje * 100) - 273.15 Kelvin
	degrees = (volts * 100.0) - 273.15;
	return(degrees);
}

// Escritura de Salida Analógica ---------------------------------------
// Escribe un voltaje (0-5V) en el puerto AO0.
void process_analogOutput(double out_volts) {
	int32 daq_error;
	
	// Escribimos el voltaje especificado en la salida analógica AO0
	daq_error = DAQmxWriteAnalogScalarF64(analog_output_task, TRUE, 0, out_volts, NULL);
	
	if (daq_error != 0)
		process_error(daq_error, "Error en process_init()->process_analogOutput()");
}