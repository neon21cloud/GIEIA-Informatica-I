//---------------------------------------------------------------------------
// DOCUMENTACIÓN: MAPA DE VARIABLES Y FLUJO DE DATOS
//---------------------------------------------------------------------------

/*
	Este archio actúa como memoria centralizada
	Mantiene el estado actual de la máquina (sensores) y configuración (umbrales)

	ENCAPSULAMIENTO (SETTERS y GETTERS):
	Aunque la variable interna es la misma (ej: 'peso_real_gr'), obligamos a usar funciones:
	SETTER (Write): La única forma de introducir un dato en el sistema.
	GETTER (Read): La única forma de extraer un dato para usarlo.
*/

//---------------------------------------------------------------------------
// GRUPO 1: VARIABLES DE PROCESO (Dinámicas - Cambian en tiempo real)
//---------------------------------------------------------------------------

/*
   1. PESO REAL (Analógico)
      - Variable interna: double peso_real_gr;
      - Flujo: [Sensor] -> Setter -> [VARIABLE] -> Getter -> [GUI Label]

   2. VOLTAJE DE SALIDA (Analógico AO0)
      - Variable interna: double voltios_salida;
      - Flujo: [Cálculo Lógico] -> Setter -> [VARIABLE] -> Getter -> [Tarjeta Salida / GUI Barra]

   3. PRESENCIA PIEZA (Digital)
      - Variable interna: TStatusPresencia presencia_pieza;
      - Valores: PRESENCIA_SI / PRESENCIA_NO
      - Flujo: [Sensor IR] -> Setter -> [VARIABLE] -> Getter -> [GUI Bombilla]

   4. CLASIFICACIÓN (Estado)
      - Variable interna: TStatusClasificador peso_clasificado;
      - Valores: LIGERO / MEDIO / PESADO / NINGUNO
      - Flujo: [Algoritmo Control] -> Setter -> [VARIABLE] -> Getter -> [Actuadores / Semáforo]
*/

//---------------------------------------------------------------------------
// GRUPO 2: VARIABLES DE CONFIGURACIÓN (Estáticas - Cambian por usuario)
//---------------------------------------------------------------------------

/*
   5. UMBRALES DE CLASIFICACIÓN
      - Variables internas: double peso_ligero_min, peso_ligero_max, etc.
      - Origen: TEdits del Main (Texto convertido a double).
      - Destino: Lógica de Control (para comparar con el peso real).
      - Setters: Data_Write_Ligero_Min(...), etc.

   6. MODO DE FUNCIONAMIENTO
      - Variable interna: bool modo_automatico;
      - Valores: true (Auto) / false (Manual).
      - Función: Permite a Control.cpp saber si debe actuar o esperar.
*/

//---------------------------------------------------------------------------
// GRUPO 3: GESTOR DE MEMORIA TEMPORAL (ConfigManual)
//---------------------------------------------------------------------------

/*
   7. SLOTS DE GUARDADO
      - Estructura: TConfigSlot (struct con Nombre + 6 Umbrales + Flag Ocupado).
      - Almacenamiento: Array privado `memoria_slots[3]`.
      - Funcionamiento:
		 * Data_Write_Slot: Guarda los umbrales actuales en el array.
		 * Data_Read_Slot: (solo lectura)
		 * Data_Delete_Slot: Marca el hueco como libre.
*/
//---------------------------------------------------------------------------



//---------------------------------------------------------------------------
#pragma hdrstop
#include "Data.h"
#include "Process.h"
#pragma package(smart_init)

// ---------------------------------------------------------------------------
// VARIABLES GLOBALES DEL MÓDULO
// ---------------------------------------------------------------------------

// Variables de Proceso (Entradas y Salidas calculadas)
double peso_real_gr = 0.0;
double voltios_salida = 0.0;
TStatusPresencia presencia_pieza = PRESENCIA_NO;
TStatusClasificador peso_clasificado = NINGUNO;

// Variables de Configuración (Umbrales modo automatico)
double peso_ligero_min = 0.0;
double peso_ligero_max = 1499.0;

double peso_medio_min = 1500.0;
double peso_medio_max = 3499.0;

double peso_pesado_min = 3500.0;
double peso_pesado_max = 5000.0;


// VARIABLES PARA EL CONTADOR DE LAS GRÁFICAS

int cuenta_ligero = 0;
int cuenta_medio = 0;
int cuenta_pesado = 0;
TStatusClasificador ultima_cat_contada = NINGUNO;


// ---------------------------------------------------------------------------

// FUNCIONES DE ACCESO (LECTURA Y ESCRITURA) (GETTERS Y SETTERS)
// Solo copian o devuelven el valor de las variables de arriba.

// Lectura: devuelve void, recibe double
// Escritura: devuelve double, recibe void

// ---------------------------------------------------------------------------

// --- PESO REAL ---
void Data_Write_Peso_Real(double peso) {
    peso_real_gr = peso;
}
double Data_Read_Peso_Real(void) {
    return peso_real_gr;
}

// --- PRESENCIA ---
void Data_Write_Presencia(TStatusPresencia estado) {
    presencia_pieza = estado;
}
TStatusPresencia Data_Read_Presencia(void) {
    return presencia_pieza;
}

// --- CLASIFICACIÓN (Resultado) ---
void Data_Write_Clasificacion(TStatusClasificador categoria) {
	peso_clasificado = categoria;

	  // esto es para las gráficas

		if (categoria == LIGERO) cuenta_ligero++;
		if (categoria == MEDIO) cuenta_medio++;
		if (categoria == PESADO) cuenta_pesado++;


}
TStatusClasificador Data_Read_Clasificacion(void) {
	return peso_clasificado;
}

// --- VOLTIOS SALIDA (AO0) ---
void Data_Write_Voltios_Salida(double voltios) {
    voltios_salida = voltios;
}
double Data_Read_Voltios_Salida(void) {
    return voltios_salida;
}


// ---------------------------------------------------------------------------
// GESTIÓN DE UMBRALES (Configuración del Usuario)
// ---------------------------------------------------------------------------

// LIGERO
void Data_Write_Ligero_Min(double val) { peso_ligero_min = val; }
double Data_Read_Ligero_Min(void)      { return peso_ligero_min; }

void Data_Write_Ligero_Max(double val) { peso_ligero_max = val; }
double Data_Read_Ligero_Max(void)      { return peso_ligero_max; }

// MEDIO
void Data_Write_Medio_Min(double val)  { peso_medio_min = val; }
double Data_Read_Medio_Min(void)       { return peso_medio_min; }

void Data_Write_Medio_Max(double val)  { peso_medio_max = val; }
double Data_Read_Medio_Max(void)       { return peso_medio_max; }

// PESADO
void Data_Write_Pesado_Min(double val) { peso_pesado_min = val; }
double Data_Read_Pesado_Min(void)      { return peso_pesado_min; }

void Data_Write_Pesado_Max(double val) { peso_pesado_max = val; }
double Data_Read_Pesado_Max(void)      { return peso_pesado_max; }




// ---------------------------------------------------------------------------
// MODO DE FUNCIONAMIENTO --- FUNCIONES NECESARIAS PARA CONTROL.CPP
// Variable interna para que datos.cpp sepa si el modo es automatico o manual
// y que control pueda leerlo
// ---------------------------------------------------------------------------

bool modo_automatico = true; // Por defecto true

void Data_Write_Modo_Automatico(bool es_automatico) {
	modo_automatico = es_automatico;
}
bool Data_Read_Modo_Automatico(void) {
    return modo_automatico;
}



// ---------------------------------------------------------------------------
// FUNCIONES PARA GUARDAR CONFIGURACIONES MANUALES
// ---------------------------------------------------------------------------


/*
3. Arquitectura de Memoria de ConfigManual. Está toda en Data.cpp y Data.h

La estructura de memoria de la configuracion manual actua como una base de datos temporal
y queda separada del separada del GUI.
Al cerrar ConfigManual se borra, pero mientras está abierto mantiene los datos de los 3 botones.

A.	En "Data.h": contiene el struct con los datos necesarios:
	bool Ocupado, String Nombre y los 6 umbrales de int L_Min... P_Max

B. 	En "Data.cpp". Array de tres structs, uno para cada slot;
	y las funciones para leerlo, escribir en el o borrar su contenido.
	Main y ConfigManual NUNCA tocan el array "memoria_slots" directamente, usan las tres funciones

*/




// Variables internas (Array de 3 slots. En cada slot esta toda la info del struct)
TConfigSlot memoria_slots[3];


// C++ inicializa bool a false y string a "" por defecto
// entonces bool Ocupado empieza en false


// Leer slot. Recibe el numero de slot a leer. Devuelve una copia del index solicitado
TConfigSlot Data_Read_Slot(int index) {    	// recibe numero de index 0, 1 o 2
	if (index < 0 || index > 2) index = 0; 	// Protección
	return memoria_slots[index];
}

// Escribir los datos nuevos encima de lo que hubiera antes. Recibe numero de slot a editar, y el contenido (en el struct)
void Data_Write_Slot(int index, TConfigSlot config) {

	if (index < 0 || index > 2) return;
	memoria_slots[index] = config;       	// copia la configuracion que recibe
	memoria_slots[index].Ocupado = true; 	// Marcamos como ocupado
}

// Borra la configuracion del slot indicado
// En realidad solo cambia el estado a que no está ocupado
// La configuracion está ahi pero el usuario no puede acceder
void Data_Delete_Slot(int index) {
	if (index < 0 || index > 2) return;
    memoria_slots[index].Ocupado = false;
	memoria_slots[index].Nombre = "";
}





// ---------------------------------------------------------------------------
// DEFINICION DE IDIOMAS
// ---------------------------------------------------------------------------

TIdioma idioma_actual = ID_CASTELLANO;    	// Variable de idioma, castellano por defecto

void Data_Write_Idioma(TIdioma idioma) {
    idioma_actual = idioma;
}

TIdioma Data_Read_Idioma(void) {
    return idioma_actual;
}
