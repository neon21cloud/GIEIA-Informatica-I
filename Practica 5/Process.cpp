//---------------------------------------------------------------------------

#pragma hdrstop

#include "Process.h"
//#include "NIDAQmx.h"
#define SS_FALSE_DAQ
#include "SimSeny/ss_nidaqmx.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)


//Define task to manage digital input port (P0)
TaskHandle input_sensor_task;
// process error reporting ---------------------------------------------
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
// process initialization ----------------------------------------------
void process_init(void) {
int32 daq_error;
 // digital sensor preparation
 // first, create an empty task
daq_error = DAQmxCreateTask("sensor task",&input_sensor_task);
 if (daq_error != 0)
 process_error(daq_error,"Error en process_init()->1");
// now, add channels to the task. In this example, add a complete port
 daq_error = DAQmxCreateDIChan(input_sensor_task, "DevX/port0",
"",DAQmx_Val_ChanForAllLines);

if (daq_error != 0)
 process_error(daq_error,"Error en process_init()->2");
}
// read sensor1 and return state ------------------------------------
int process_read_sensors(int *sensor1, int *sensor2) {
    int32 daq_error;
    uInt32 data_read;

    // Leer las entradas digitales (por ejemplo, del puerto P0)
    daq_error = DAQmxReadDigitalScalarU32(input_sensor_task, 0.0, &data_read, NULL);
    if (daq_error != 0)
        process_error(daq_error, "Error en process_read_sensors()");

    // Extraer el bit 0 (sensor 1) y bit 1 (sensor 2)
    if ((data_read & 0x01) == 0) {       // P0.0
        *sensor1 = SENSOR_ON;
    } else {
        *sensor1 = SENSOR_OFF;
    }

    if ((data_read & 0x02) == 0) {       // P0.1
        *sensor2 = SENSOR_ON;
    } else {
        *sensor2 = SENSOR_OFF;
    }

    return 0; // éxito
}

