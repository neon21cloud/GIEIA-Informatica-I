/*
	Este código sirve para hacer una grafica en tiempo real del peso de los productos pesados.

	Se usa un paintbox para dibujar y cambiar la "línea" del pseo cada cierto tiempo, el
	establecido según el timer que refresca la gráfica.

	En Data.h se decalararon variables para usar en las gráficas, y se establecieron a 0 para el inicio

*/

//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "graf_treal.h"
#include "Data.h"
#include "Control.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm6 *Form6;
//---------------------------------------------------------------------------
__fastcall TForm6::TForm6(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm6::Timer1Timer(TObject *Sender)
{
	// Lee el peso actual del objeto pesado desde Data.cpp
    double peso_actual = Data_Read_Peso_Real();

	// Guardamos en el historial
    historial_peso.push_back(peso_actual);

	// Borra los puntos más antiguos, es decir, avanza en la gráfica cuando ya hay demasiados puntos
	if (historial_peso.size() > MAX_PUNTOS)
	{
        historial_peso.erase(historial_peso.begin());
    }

    // Sigue dibujando
	pbTiempoReal->Invalidate();
}
//---------------------------------------------------------------------------

void __fastcall TForm6::pbTiempoRealPaint(TObject *Sender)
{

  if (Data_Read_Presencia() == PRESENCIA_SI) // en una versión anterior vimos que auqnue no hubiera producto detectada seguia guardando el valor de Ao si se cambiaba asi que primero queremos que detecte si hay presencia de objecto
	{

	if (historial_peso.empty()) return;

	// Configuración de la línea de la g´rafica
	pbTiempoReal->Canvas->Pen->Color = clLime; // Color verde neón
	pbTiempoReal->Canvas->Pen->Width = 3;      // Grosor de la línea



	// Dibuja la rejilla del fondo
	pbTiempoReal->Canvas->Pen->Color = TColor(0x00333333); // Gris oscuro para que se vea en los dos modos claro y oscuro
    for (int i = 0; i < pbTiempoReal->Height; i += 40) {
        pbTiempoReal->Canvas->MoveTo(0, i);
        pbTiempoReal->Canvas->LineTo(pbTiempoReal->Width, i);
    }

	// Dibujamos la línea del peso
	pbTiempoReal->Canvas->Pen->Color = clLime;

    int alto = pbTiempoReal->Height;
	int ancho = pbTiempoReal->Width;
	double factor_escala = (double)alto / 5000.0; // 5000g es el máximo ya que es el máximo que acepta

    // Empezamos en el primer punto
    int x_paso = ancho / MAX_PUNTOS;

    for (size_t i = 0; i < historial_peso.size(); i++) {
        int x = i * x_paso;
        // Invertimos la Y porque 0 es arriba
        int y = alto - (int)(historial_peso[i] * factor_escala);

        if (i == 0) {
            pbTiempoReal->Canvas->MoveTo(x, y);
        } else {
            pbTiempoReal->Canvas->LineTo(x, y);
        }
    }

    // Mostrar el valor exacto actual en texto
	pbTiempoReal->Canvas->Font->Color = clLime;
    pbTiempoReal->Canvas->Brush->Style = bsClear;
	pbTiempoReal->Canvas->TextOut(10, 10, "PESO ACTUAL: " + FloatToStrF(Data_Read_Peso_Real(), ffFixed, 7, 1) + " g");
	}

  else
  {
		return;
  }
}
//---------------------------------------------------------------------------
