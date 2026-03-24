//============================================================================
// ----------------           MODULO DE CONTROL               ----------------
/*
	MODULO DE CONTROL:
	Encargado de llevar a cabo la logica segun el modo,
	automatico o manual

	Control lee de Data, clasifica y escribe resultados en Data.

*/
//---------------------------------------------------------------------------



#pragma hdrstop
#include "Control.h"
#include "Data.h"  // El Control SOLO habla con Data
#include "Process.h" // Process solo entra en el control de valor negativo de tension de entrada
#pragma package(smart_init)

//---------------------------------------------------------------------------

// FUNCIÓN PRINCIPAL DE CONTROL
// Se ejecuta periódicamente desde Main Timer


void Control_Execute(void)
{
	// 1. LEER SITUACIÓN ACTUAL (Desde Módulo de Datos)
	// Se dejan los datos en variables locales por simplicidad

    bool hay_presencia = (Data_Read_Presencia() == PRESENCIA_SI);
    double peso_actual = Data_Read_Peso_Real();
    bool es_automatico = Data_Read_Modo_Automatico();


	//--  Inicializar variables
	TStatusClasificador nueva_categoria = NINGUNO;
    double voltaje_calculado = 0.0;

	//-- Si no hay producto, todo a cero
	if (!hay_presencia) {
		nueva_categoria = NINGUNO;
		voltaje_calculado = 0.0;
        Data_Write_Clasificacion(NINGUNO);
		Data_Write_Voltios_Salida(0.0);
        return;
	}

	//-- Si el voltaje es negativo, forzar apagado
	double peso_raw = process_read_peso_raw();
	if (peso_raw < 0) {
        Data_Write_Clasificacion(NINGUNO);
		Data_Write_Voltios_Salida(0.0);
		return;
	}

	// 2. Si hay producto, decidimos según el modo
	if (es_automatico)
	{
		// ================= MODO AUTOMÁTICO =================

		// A) Calcular Voltaje
		voltaje_calculado = (peso_actual / 5000.0) * 5.0;
		if (voltaje_calculado > 5.0) voltaje_calculado = 5.0;

		// B) Calcular Categoría con los umbrales de Data
		if (peso_actual <= Data_Read_Ligero_Max()) {
			nueva_categoria = LIGERO;
		}
		else if (peso_actual <= Data_Read_Medio_Max()) {
			nueva_categoria = MEDIO;
		}
		else if (peso_actual <= Data_Read_Pesado_Max()) {
			nueva_categoria = PESADO;
		}
		else if (peso_actual > 5000.0) {
			nueva_categoria = NINGUNO;
			voltaje_calculado = 5.0;
		}
	}
    else
	{
        // ================= MODO MANUAL =================

		// A) Voltaje: En manual debe ser 0V
        voltaje_calculado = 0.0;

		// B) Categoría: Solo para visualización en GUI.
		// Rangos Estrictos para que si el peso está en tierra de nadie, no se ilumine nada.

        if (peso_actual >= Data_Read_Ligero_Min() && peso_actual <= Data_Read_Ligero_Max()) {
            nueva_categoria = LIGERO;
        }
        else if (peso_actual >= Data_Read_Medio_Min() && peso_actual <= Data_Read_Medio_Max()) {
            nueva_categoria = MEDIO;
        }
        else if (peso_actual >= Data_Read_Pesado_Min() && peso_actual <= Data_Read_Pesado_Max()) {
            nueva_categoria = PESADO;
        }
		else {
			nueva_categoria = NINGUNO;
		}
    }

	// 3. Escribir decisiones en Data
    Data_Write_Clasificacion(nueva_categoria);
    Data_Write_Voltios_Salida(voltaje_calculado);
}





