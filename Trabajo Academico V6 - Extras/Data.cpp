//---------------------------------------------------------------------------

/*
Este modulo es: Un lugar centralizado donde se guardan todos los valores.

-- El Hardware (Process) escribe aquí lo que lee (sensores o inputs de SimSeny). El MD es "la imagen del proceso".
-- La Interfaz (GUI) lee de aquí para mostrar datos y escribe aquí las configuraciones del usuario.
-- El Control (que haremos después) lee de aquí para tomar decisiones.

================================================================================================================

En el modulo de datos se crearán funciones de Lectura y Escritura (Getters y Setters) para las distintas variables del sistema
Cada variable tiene que tener esas dos funciones si o sí.

Por cada variable en el Módulo de Datos, necesitas un par de funciones (lo que en programación profesional se llaman Getters y Setters).

¿Por qué no dejar la variable pública y ya está? Protección:
Si todo el mundo pudiera tocar las variables directamente, cualquier parte del código podría introducir un error. En las funciones puedes añadir controles para proteger el dato.
--> recojo dato (getter) --> aseguro que cumple ciertos parametros --> devuelvo dato (setter)

================================================================================================================
FLUJO 1: EL PESO (Entrada Analógica)
----------------------------------------------------------------------------------------------------------------
Descripción: El dato nace en el sensor, se guarda en memoria y se muestra en pantalla.
================================================================================================================
| MÓDULO      | VARIABLE / FUNCIÓN          | DESCRIPCIÓN DEL PROCESO                                      |
|-------------|-----------------------------|--------------------------------------------------------------|
| PROCESS     | gramos (variable local)     | Se calcula: voltios leídos * 1000.                           |
|-------------|-----------------------------|--------------------------------------------------------------|
| DATA        | peso_real_gr                | Se guarda aquí llamando a Data_Write_Peso_Real().            |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | Label12->Caption            | Se lee de Data (Data_Read_Peso_Real), se pasa a texto        |
|             |                             | y se muestra en la etiqueta ("1250 g").                      |
================================================================================================================


================================================================================================================
FLUJO 2: LA PRESENCIA (Entrada Digital)
----------------------------------------------------------------------------------------------------------------
Descripción: El sensor detecta si hay objeto y la interfaz enciende la "bombilla".
================================================================================================================
| MÓDULO      | VARIABLE / FUNCIÓN          | DESCRIPCIÓN DEL PROCESO                                      |
|-------------|-----------------------------|--------------------------------------------------------------|
| PROCESS     | dato_leido (bit 0)          | Lee el pin P0.0. Retorna PRESENCIA_SI (0) o NO (1).          |
|-------------|-----------------------------|--------------------------------------------------------------|
| DATA        | presencia_pieza             | Se guarda el estado llamando a Data_Write_Presencia().       |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | Shape9->Brush->Color        | Si Data dice PRESENCIA_SI, pinta Amarillo; si no, Gris.      |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | Label19->Caption            | Si Data dice PRESENCIA_SI, escribe "SI"; si no, "NO".        |
================================================================================================================


================================================================================================================
FLUJO 3: LA CLASIFICACIÓN (Salida Digital)
----------------------------------------------------------------------------------------------------------------
Descripción: El programa decide la categoría y ordena actuar al hardware y a la pantalla.
================================================================================================================
| MÓDULO      | VARIABLE / FUNCIÓN          | DESCRIPCIÓN DEL PROCESO                                      |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | Lógica (if / else)          | Compara el peso actual con los umbrales y decide la          |
|             |                             | categoría (LIGERO, MEDIO o PESADO).                          |
|-------------|-----------------------------|--------------------------------------------------------------|
| DATA        | peso_clasificado            | Se guarda la decisión llamando a Data_Write_Clasificacion(). |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | Shape10, Shape11, Shape12   | Lee Data y enciende el "semáforo" visual correspondiente.    |
|-------------|-----------------------------|--------------------------------------------------------------|
| PROCESS     | valor_a_escribir            |


================================================================================================================
FLUJO 4: VOLTAJE DE SALIDA (Salida Analógica AO0)
----------------------------------------------------------------------------------------------------------------
Descripción: El sistema calcula un voltaje proporcional al peso y lo envía a la tarjeta y a la pantalla.
================================================================================================================
| MÓDULO      | VARIABLE / FUNCIÓN          | DESCRIPCIÓN DEL PROCESO                                      |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | Cálculo Matemático          | Se aplica la regla de tres: (Peso / 5000) * 5.0.             |
|             |                             | Ejemplo: Si hay 2500g, calcula 2.5 Voltios.                  |
|-------------|-----------------------------|--------------------------------------------------------------|
| DATA        | voltios_salida              | El resultado se guarda llamando a Data_Write_Voltios_Salida(). |
|-------------|-----------------------------|--------------------------------------------------------------|
| PROCESS     | voltios (parámetro)         | Lee de Data (Data_Read_Voltios_Salida) y envía ese voltaje   |
|             |                             | físico por el canal AO0 de la tarjeta (o SimSeny).           |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | ProgressBar1->Position      | Lee de Data y actualiza la barra visual (x20 para escala 100)|
|             | Label22->Caption            | y el texto numérico ("2.50 V").                              |
================================================================================================================


================================================================================================================
FLUJO 5: LOS UMBRALES (Configuración)
----------------------------------------------------------------------------------------------------------------
Descripción: El usuario escribe los límites y el sistema los memoriza para comparar después.
================================================================================================================
| MÓDULO      | VARIABLE / FUNCIÓN          | DESCRIPCIÓN DEL PROCESO                                      |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | EditX->Text                 | El usuario escribe un número (ej: "1499") en la caja de      |
|             |                             | texto de la interfaz.                                        |
|-------------|-----------------------------|--------------------------------------------------------------|
| DATA        | peso_ligero_max (etc.)      | El texto se convierte a número (double) y se guarda          |
|             |                             | usando Data_Write_Ligero_Max().                              |
|-------------|-----------------------------|--------------------------------------------------------------|
| MAIN        | Comparación (if)            | En el siguiente ciclo, el if usa Data_Read_Ligero_Max()      |
| (Control)   |                             | para saber si el peso actual entra en la categoría.          |
================================================================================================================





*/


//---------------------------------------------------------------------------
#pragma hdrstop
#include "Data.h"
#include "Process.h"
#pragma package(smart_init)

// ---------------------------------------------------------------------------
// VARIABLES GLOBALES DEL MÓDULO (La Imagen Digital del Sistema)
// Son 'static' o internas para que solo se acceda a ellas mediante las funciones
// ---------------------------------------------------------------------------

// Variables de Proceso (Entradas y Salidas calculadas)
double peso_real_gr = 0.0;                                            //FLUJO 1
double voltios_salida = 0.0;                                          //FLUJO 4
TStatusPresencia presencia_pieza = PRESENCIA_NO;                      //FLUJO 2
TStatusClasificador peso_clasificado = NINGUNO;                       //FLUJO 3

// Variables de Configuración (Umbrales modo automatico)
double peso_ligero_min = 0.0;                                         //FLUJO 5
double peso_ligero_max = 1499.0;

double peso_medio_min = 1500.0;
double peso_medio_max = 3499.0;

double peso_pesado_min = 3500.0;
double peso_pesado_max = 5000.0;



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
// --- MODO DE FUNCIONAMIENTO ---
// Variable interna. Necesitamos que datos.cpp sepa si estamos en automatico o manual para
// que control pueda leerlo
// ---------------------------------------------------------------------------

bool modo_automatico = true; // Por defecto true

void Data_Write_Modo_Automatico(bool es_automatico) {
    modo_automatico = es_automatico;
}
bool Data_Read_Modo_Automatico(void) {
    return modo_automatico;
}

