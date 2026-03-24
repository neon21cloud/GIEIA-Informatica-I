//---------------------------------------------------------------------------

#ifndef ProcessH
#define ProcessH

// Para dar mayor claridad al programa
enum {SENSOR_ON, SENSOR_OFF};
//Función para inicializar la tarjeta
void process_init(void);
// Función para leer el estado en que se encuentra el sensor digital
int process_read_sensors(int *sensor1, int *sensor2);
//---------------------------------------------------------------------------
#endif
