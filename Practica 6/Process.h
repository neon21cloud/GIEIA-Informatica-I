//---------------------------------------------------------------------------

#ifndef ProcessH
#define ProcessH
//---------------------------------------------------------------------------
// Para dar mayor claridad al programa
enum {LED_ON, LED_OFF};
//Función para inicializar la tarjeta
void process_init(void);
// Función para encender o apagar el LED
void process_write_led(int state, int alternar);
void process_bat(int state);
#endif
