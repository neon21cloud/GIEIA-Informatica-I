//---------------------------------------------------------------------------

#ifndef ProcessH
#define ProcessH
//---------------------------------------------------------------------------
//Función para inicializar la tarjeta
void process_init(void);
// Función para obtener el valor de la temperatura
double process_read_temperature(void);
void process_analogOutput(double out_volts);


#endif
