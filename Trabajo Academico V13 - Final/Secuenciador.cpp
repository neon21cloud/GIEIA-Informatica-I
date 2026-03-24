//============================================================================
// ----------------           MODULO SECUENCIADOR             ----------------
/*
   SECUENCIADOR:
   Logica central. Se encarga de recoger los datos de campo y aplicar el control
   (Coordina process.cpp y control.cpp)

   No se incluye el main porque no depende de la interfaz grafica.
   Esto tambien causa que los datos de configuracion los adquiera y gestione main.cpp
   Solo necesita acceder a data y process
*/
//---------------------------------------------------------------------------

#pragma hdrstop
#include "Secuenciador.h"

// Módulos necesarios para el ciclo
#include "Process.h" // Hardware
#include "Data.h"    // Memoria
#include "Control.h" // Lógica
#pragma package(smart_init)

//---------------------------------------------------------------------------

void Secuenciador_EjecutarCiclo(void)
{
    // ======================================================================
    // 1. RECOGER DATOS DE CAMPO (Hardware -> Data)
    // ======================================================================

	// Leer sensores con Process y guardar en data
    TStatusPresencia presencia = process_read_presencia_sensor();
	double peso = process_read_peso();
	Data_Write_Presencia(presencia);
	Data_Write_Peso_Real(peso);


    // ======================================================================
    // 2. LÓGICA DE CONTROL
    // ======================================================================

	// Control lee de Data, clasifica y escribe resultados en Data
	Control_Execute();


    // ======================================================================
	// 3. ACTUALIZACIÓN DE SALIDAS FÍSICAS (Data -> Hardware)
    // Las salidas del GUI se controlan desde Main
    // ======================================================================

	// Leemos la decisión de Control
    bool modo_auto = Data_Read_Modo_Automatico();
    double voltios_target = Data_Read_Voltios_Salida();
    TStatusClasificador clasificacion_target = Data_Read_Clasificacion();

    if (modo_auto) {
        // En automático, los actuadores obedecen al control
        process_write_AO0(voltios_target);
        process_write_clasificador(clasificacion_target);
    }
    else {
		// En manual apagamos salidas físicas (aunque GUI muestra color)
        process_write_AO0(0.0);
        process_write_clasificador(NINGUNO);
    }
}
