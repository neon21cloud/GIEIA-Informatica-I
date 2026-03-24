//---------------------------------------------------------------------------
#ifndef DataH
#define DataH
//---------------------------------------------------------------------------
#include "Process.h" // Necesario para conocer TStatusPresencia y TStatusClasificador

// ---------------------------------------------------------------------------
// FUNCIONES PARA MODULO DE DATOS
// ---------------------------------------------------------------------------

// --- VARIABLES DE ENTRADA (Lo que viene de los sensores) ---
void Data_Write_Peso_Real(double peso);     // Escribe el peso actual
double Data_Read_Peso_Real(void);           // Lee el peso actual

void Data_Write_Presencia(TStatusPresencia estado);
TStatusPresencia Data_Read_Presencia(void);

// --- VARIABLES DE SALIDA/ESTADO (Resultados del control) ---
void Data_Write_Clasificacion(TStatusClasificador categoria);
TStatusClasificador Data_Read_Clasificacion(void);

void Data_Write_Voltios_Salida(double voltios);
double Data_Read_Voltios_Salida(void);

// --- CONSIGNAS / UMBRALES (Configuración del usuario) ---
// Rango Ligero
void Data_Write_Ligero_Min(double val);
double Data_Read_Ligero_Min(void);
void Data_Write_Ligero_Max(double val);
double Data_Read_Ligero_Max(void);

// Rango Medio
void Data_Write_Medio_Min(double val);
double Data_Read_Medio_Min(void);
void Data_Write_Medio_Max(double val);
double Data_Read_Medio_Max(void);

// Rango Pesado
void Data_Write_Pesado_Min(double val);
double Data_Read_Pesado_Min(void);
void Data_Write_Pesado_Max(double val);
double Data_Read_Pesado_Max(void);


// ---------------------------------------------------------------------------
// MODO DE FUNCIONAMIENTO --- FUNCIONES NECESARIAS PARA CONTROL.CPP
// ---------------------------------------------------------------------------

void Data_Write_Modo_Automatico(bool es_automatico);
bool Data_Read_Modo_Automatico(void);


// ---------------------------------------------------------------------------
// FUNCIONES PARA GUARDAR CONFIGURACIONES MANUALES (3 slots)
// ---------------------------------------------------------------------------

/*
   - struct TConfigSlot que agrupa: (8 datos en total) (tener un struct evita tener 8 arrays distintos)
	   * bool Ocupado: Si es 'false', ignoramos el contenido, 'true' es que hay datos válidos guardados.
	   * String Nombre: Conteido del tedit
	   * int L_Min... P_Max: Los 6  umbrales.

   - Declarar funciones para Leer, Escribir y Borrar los slots

*/

// Estructura de un slot de memoria.
// En .cpp se crea un array con tres de estos para tener tres slots
struct TConfigSlot {
	bool Ocupado;           // Hay algo guardado?
	String Nombre;          // Nombre del slot
	int L_Min, L_Max;       // Los valores de la config. manual
    int M_Min, M_Max;
    int P_Min, P_Max;
};

// Funciones para los tres slots (0, 1 y 2)
TConfigSlot Data_Read_Slot(int index);                  //leer slot, recibe un numero de index; 0, 1, 2
void Data_Write_Slot(int index, TConfigSlot config);    //editar slot
void Data_Delete_Slot(int index);                       //borrarlo


// PARA LAS GRÁFICAS

extern int cuenta_ligero;
extern int cuenta_medio;
extern int cuenta_pesado;


// ---------------------------------------------------------------------------
// DEFINICION DE IDIOMAS
// ---------------------------------------------------------------------------

enum TIdioma { ID_VALENCIANO, ID_CASTELLANO, ID_INGLES };               //Es como decir ID_VAL = 0, ID_Cast = 1, ...

// Funciones para gestionar el idioma
void Data_Write_Idioma(TIdioma idioma);
TIdioma Data_Read_Idioma(void);


#endif

