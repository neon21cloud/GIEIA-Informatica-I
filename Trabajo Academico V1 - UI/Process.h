//---------------------------------------------------------------------------

#ifndef ProcessH
#define ProcessH
//---------------------------------------------------------------------------
#endif

//Función para inicializar la tarjeta
void process_init(void);


// A desarrollar:
enum TStatusPresencia {PRESENCIA_SI, PRESENCIA_NO};   				// Presencia: Entrada digital DI0
enum TStatusClasificador {LIGERO, MEDIO, PESADO, NINGUNO};          // Segun el valor entrada analogica AI0

