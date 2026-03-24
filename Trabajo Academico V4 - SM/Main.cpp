//---------------------------------------------------------------------------

// RESPECTO A V2, LOS VALORES AHORA PASAN POR EL MODULO DE DATOS (DM)
// En todo momento, no hay interaccion directo entre el usuario y el proceso


/*
	GRAN CAMBIO RESPECTO A V2:

	//  ------------------------------------
	CAMBIO 1: Modulo de datos:
    //  ------------------------------------

	En vez de tomar el dato leido de la tarjeta y mostrarlo al operador,
	el dato leido se manda al almacen de datos. Allí se le aplica o no un control.
	El archivo de datos devuelve el valor una vez lo verifica. El valor puede ser igual
	pero pertenece a una variable distina.

	No es lo mismo peso_leido que peso_actual.

	Antes: LEER -> PENSAR -> ACTUAR -> MOSTRAR
	Ahora: LEER -> ARCHIVAR -> PENSAR -> ARCHIVAR -> ACTUAR -> MOSTRAR

		>> ENTRADA: process_read... -> Data_Write....
		>> CALCULO: Data_Read... -> if/else -> Data_Write....
		>> SALIDA (HARDWARE): Data_Read... -> process_write....
		>> SALIDA (PANTALLA): Data_Read... -> Label/Shape.
		>> USUARIO (EDITS): Edit->Text -> Data_Write....


	//  ------------------------------------
	CAMBIO 2: Estructura del timer:
	//  ------------------------------------

	[_] ANTES: el timer hacía todo a la vez (leía, calculaba y pintaba en el mismo bloque if).
		Antes: Codigo estructurado de manera que para cada AI/AO/DI/DO
		Se lee el dato, procesa y muestra en gui al momento

	[_] AHORA: Codigo estructurado por bloques funcionales (Adquisición, Lógica, Actuación, Visualización)

		>> 1) ADQUISICION de datos de sensores: (Sensores -> Data).
		>> 2) LÓGICA: (Leo Data -> Calculo -> Escribo resultado en Data).
		>> 3) ACTUACIÓN: (Leo resultado Data -> Hardware).
		>> 4) VISUALIZACIÓN: (Leo Data -> Pantalla).


*/


//---------------------------------------------------------------------------


#include <vcl.h>
#pragma hdrstop

#include "Main.h"
#include "Unit2.h"
#include "Process.h"
#include "Data.h"

#pragma package(smart_init)
#pragma resource "*.dfm"



// CONSTRUCTOR (FORM)
//---------------------------------------------------------------------------
TForm1 *Form1;

__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
	RadioGroup1->ItemIndex = 0;  	// Marca Automático visualmente al arrancar
}



// CAMBIO DE MODO (RADIO GROUP)
//---------------------------------------------------------------------------
void __fastcall TForm1::RadioGroup1Click(TObject *Sender)  // INICIAR EN AUTO
{
	if (RadioGroup1->ItemIndex == 0){
		ModoAutomatico = true;      //Por defecto empieza aquí (declarado en .h)

		// Valores automaticos
		Data_Write_Ligero_Min(0);
		Data_Write_Ligero_Max(1499);
		Data_Write_Medio_Min(1500);
		Data_Write_Medio_Max(3499);
		Data_Write_Pesado_Min(3500);
		Data_Write_Pesado_Max(5000);

		// Actualizar textos
		Edit1->Text = "0";
		Edit2->Text = "1499";
		Edit3->Text = "1500";
		Edit4->Text = "3499";
		Edit5->Text = "3500";
		Edit6->Text = "5000";

		// Bloquear los Edits para que no se puedan tocar en Auto
		Edit1->Enabled = false;
		Edit2->Enabled = false;
		Edit3->Enabled = false;
		Edit4->Enabled = false;
		Edit5->Enabled = false;
		Edit6->Enabled = false;
   }

	else{
		ModoAutomatico = false;

		Edit1->Enabled = true;
		Edit2->Enabled = true;
		Edit3->Enabled = true;
		Edit4->Enabled = true;
		Edit5->Enabled = true;
		Edit6->Enabled = true;
	}
}


// BOTON COMENZAR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)    	//BOTON COMENZAR
{
	// Inicializamos la tarjeta DAQ
	process_init();

	// Inicializamos el Módulo de Datos automáticos por defecto para evitar 0s.
	Data_Write_Ligero_Min(0);
	Data_Write_Ligero_Max(1499);
	Data_Write_Medio_Min(1500);
	Data_Write_Medio_Max(3499);
	Data_Write_Pesado_Min(3500);
	Data_Write_Pesado_Max(5000);

	SistemaEnMarcha = true;

	// Cambio imagen bonmbilla
	Image1->Visible = false;
	Image2->Visible = true;

	// Arrancar todo lo demás
	Timer1->Enabled = true;

}


// BOTON PARAR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button2Click(TObject *Sender)    	//BOTON PARAR
{
	// Devolver imagen original
	Image2->Visible = false;
	Image1->Visible = true;

	// No reinicia indicadores, solo el estado
	SistemaEnMarcha = false;
	Timer1->Enabled = false;

	// Apagamos salidas de la tarjeta por seguridad al parar y actualizamos Data
	process_write_clasificador(NINGUNO);
	process_write_AO0(0.0);
	Data_Write_Clasificacion(NINGUNO);
	Data_Write_Voltios_Salida(0.0);

}


// BOTON SALIR
//---------------------------------------------------------------------------
void __fastcall TForm1::Button3Click(TObject *Sender)   // BOTON SALIR
{
   Form2->Show();
}




// SECUENCIADOR - Timer1Timer
// Logica principal que se ejecuta cada 500ms.

//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)    // LOGICA PRINCIPAL
{
	if (!SistemaEnMarcha)
		return;


	// ======================================================================
	// ETAPA 1: ADQUISICIÓN DE DATOS
	// Leemos del Hardware (Process) y escribimos en Data
	// ======================================================================

	// 1.1 Leer Presencia
	TStatusPresencia estado_sensor = process_read_presencia_sensor(); // Lee hardware
	Data_Write_Presencia(estado_sensor);                              // Guarda en Data

	// 1.2 Leer Peso
	double peso_sensor = process_read_peso();                         // Lee hardware
	Data_Write_Peso_Real(peso_sensor);                                // Guarda en Data

	// 1.3 Leer Configuración Usuario
	// Solo si estamos en manual intentamos leer los edits para actualizar Data
	if (!ModoAutomatico) {
		try {
			Data_Write_Ligero_Min(StrToInt(Edit1->Text));
			Data_Write_Ligero_Max(StrToInt(Edit2->Text));
			Data_Write_Medio_Min(StrToInt(Edit3->Text));
			Data_Write_Medio_Max(StrToInt(Edit4->Text));
			Data_Write_Pesado_Min(StrToInt(Edit5->Text));
			Data_Write_Pesado_Max(StrToInt(Edit6->Text));
		} catch (...) {
			// Si el usuario deja algo vacío, mantenemos el valor anterior del Data
		}
	}


	// ======================================================================
	// ETAPA 2: LÓGICA DE CONTROL (DECISIÓN)
	// Leemos SOLO de Data -> Calculamos -> Escribimos resultados en Data
	// (Esta parte es la que en el futuro irá en Control.cpp)
	// ======================================================================

	// Recuperamos la "Foto" actual del sistema desde Data
	bool hayProducto = (Data_Read_Presencia() == PRESENCIA_SI);
	double peso_actual = Data_Read_Peso_Real();

	// Variables temporales para decidir qué guardar en Data
	TStatusClasificador nueva_categoria = NINGUNO;
	double nuevo_voltaje = 0.0;

	if (!hayProducto)
	{
		// Si no hay producto, todo a cero
		nueva_categoria = NINGUNO;
		nuevo_voltaje = 0.0;
	}
	else
	{
		// Si hay producto, decidimos según el modo

		if (ModoAutomatico)
		{
			// A) Calcular Voltaje
			nuevo_voltaje = (peso_actual / 5000.0) * 5.0;

			// B) Calcular Categoría (Usando los umbrales de Data, no números mágicos)
            // Nota: Aquí podrías usar Data_Read_Ligero_Max() pero usaremos los hardcodeados del pdf para simplificar la lógica como tenías antes,
            // o mejor aún, leemos los del Data que inicializamos al principio:

			if (peso_actual <= Data_Read_Ligero_Max()) {
				nueva_categoria = LIGERO;
			}
			else if (peso_actual <= Data_Read_Medio_Max()) {
				nueva_categoria = MEDIO;
			}
			else {
				nueva_categoria = PESADO;
			}
		}
		else // MODO MANUAL
		{
			// En manual no generamos voltaje automático
			nuevo_voltaje = 0.0;
			nueva_categoria = NINGUNO; // Por defecto no actuamos pistones automáticamente

			// Solo calculamos categoría para visualizar (colores), no para actuar
            // Usamos los umbrales que acabamos de leer de los Edits en la Etapa 1
			if (peso_actual >= Data_Read_Ligero_Min() && peso_actual <= Data_Read_Ligero_Max())
				nueva_categoria = LIGERO;
			else if (peso_actual >= Data_Read_Medio_Min() && peso_actual <= Data_Read_Medio_Max())
				nueva_categoria = MEDIO;
			else if (peso_actual >= Data_Read_Pesado_Min() && peso_actual <= Data_Read_Pesado_Max())
				nueva_categoria = PESADO;
		}
	}

	// GUARDAMOS LA DECISIÓN EN DATA
	Data_Write_Clasificacion(nueva_categoria);
	Data_Write_Voltios_Salida(nuevo_voltaje);


	// ======================================================================
	// ETAPA 3: ACTUACIÓN DE SALIDAS (OUTPUTS)
	// Leemos las decisiones de Data y las enviamos al Hardware (Process)
	// ======================================================================

	// Solo actuamos físicamente si estamos en automático o si queremos limpiar salidas
    // En tu lógica original, Manual desactivaba salidas físicas.

	if (ModoAutomatico) {
		process_write_AO0(Data_Read_Peso_Real()); // NOTA: Tu código original pasaba el PESO, no el voltaje calculado. Mantengo tu lógica.
        // Si quisieras pasar voltaje calculado: process_write_AO0_Volts(Data_Read_Voltios_Salida()); (pero process espera gramos segun tu .cpp)

		process_write_clasificador(Data_Read_Clasificacion());
	}
	else {
        // En manual apagamos salidas físicas
		process_write_AO0(0.0);
		process_write_clasificador(NINGUNO);
	}


	// ======================================================================
	// ETAPA 4: VISUALIZACIÓN (GUI)
	// La pantalla SOLO lee de Data para actualizarse
	// ======================================================================

	// 4.1 Presencia
	if (Data_Read_Presencia() == PRESENCIA_SI) {
		Label19->Caption = "SI";
		Shape9->Brush->Color = static_cast<TColor>(RGB(255,215,0)); // Oro
	} else {
		Label19->Caption = "NO";
		Shape9->Brush->Color = clSilver;
	}

	// 4.2 Peso
	Label12->Caption = FloatToStrF(Data_Read_Peso_Real(), ffFixed, 7, 0) + " g";

	// 4.3 Voltaje
	if (ModoAutomatico && Data_Read_Presencia() == PRESENCIA_SI) {
		double v = Data_Read_Voltios_Salida();
		Label22->Caption = FloatToStrF(v, ffFixed, 6, 2) + " V";
		ProgressBar1->Position = (int)(v * 20);
	} else {
		Label22->Caption = "--";
		ProgressBar1->Position = 0;
	}

	// 4.4 Categoría (Semáforo)
	// Reseteamos colores
	Shape10->Brush->Color = clWhite;
	Shape11->Brush->Color = clWhite;
	Shape12->Brush->Color = clWhite;

	// Leemos qué categoría decidió el sistema (guardada en Data)
	TStatusClasificador cat = Data_Read_Clasificacion();

	// Si hay presencia, iluminamos la categoría correspondiente
	if (Data_Read_Presencia() == PRESENCIA_SI) {
		if (cat == LIGERO) Shape10->Brush->Color = static_cast<TColor>(RGB(255,215,0));
		if (cat == MEDIO)  Shape11->Brush->Color = static_cast<TColor>(RGB(255,215,0));
		if (cat == PESADO) Shape12->Brush->Color = static_cast<TColor>(RGB(255,215,0));
	}

}
//---------------------------------------------------------------------------
