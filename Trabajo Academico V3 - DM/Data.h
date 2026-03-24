//---------------------------------------------------------------------------

#ifndef DataH
#define DataH
//---------------------------------------------------------------------------
#endif

//---------------------------------------------------------------------------
#ifndef DataH
#define DataH
//---------------------------------------------------------------------------
#include "Process.h" // Necesario para conocer TStatusPresencia y TStatusClasificador

// ---------------------------------------------------------------------------
// PROTOTIPOS DE FUNCIONES DE ACCESO (La interfaz pública del módulo)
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


#endif