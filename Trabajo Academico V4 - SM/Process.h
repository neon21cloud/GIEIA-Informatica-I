//---------------------------------------------------------------------------
//Objetivo: decirle a Unit 1 las funciones que existen


#ifndef ProcessH
#define ProcessH

// Definición de tipos enumerados para facilitar la lectura del estado
enum TStatusPresencia {PRESENCIA_SI, PRESENCIA_NO};
enum TStatusClasificador {LIGERO, MEDIO, PESADO, NINGUNO};

// Prototipos de funciones (A las que Unit1 llama)

void process_init(void);     // DAQ init

TStatusPresencia process_read_presencia_sensor(void);   // Lee el sensor digital P0.0 (0=Si, 1=No)
double process_read_peso(void);   						// Lee el voltaje en AI0 y lo convierte a gramos (0-5V -> 0-5000g)

//Salidas P1.0, P1.1 o P1.2 con lógica negativa (0=ON)
void process_write_clasificador(TStatusClasificador categoria);

// Salida de voltaje en AO0 segun peso (0-5000g -> 0-5V)
void process_write_AO0(double peso_gramos);

#endif
