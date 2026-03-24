//---------------------------------------------------------------------------

#pragma hdrstop

#include "Process.h"

#pragma package(smart_init)

//#include "NIDAQmx.h"
#define SS_FALSE_DAQ
#include "SimSeny/ss_nidaqmx.h"

//---------------------------------------------------------------------------
// Iniciar tarjeta:
void process_init(void)

{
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




