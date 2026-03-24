/*
	Este código sirve para hacer una grafica en tiempo real del peso de los productos pesados.

	Se usa un paintbox para dibujar y cambiar la "línea" del pseo cada cierto tiempo, el
	establecido según el timer que refresca la gráfica.

	En Data.h se decalararon variables para usar en las gráficas, y se establecieron a 0 para el inicio

	Usamos un historial (vector) para acumular los datos de los pesos y además también va borrando para que no sean demasiados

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
{    //usamos el timer para dar datos al historial, ya que si no no le "llegarían" datos

	// Lee el peso actual del objeto pesado desde Data.cpp
    double peso_actual = Data_Read_Peso_Real();

	// Guardamos el peso leído al final del historial, que es como una "lista"
    historial_peso.push_back(peso_actual);

	// Borra los puntos más antiguos, es decir, avanza en la gráfica cuando ya hay demasiados puntos
	if (historial_peso.size() > MAX_PUNTOS)
	{
		historial_peso.erase(historial_peso.begin());  //borra el primer punto de la "lista" para q no se apelmacen los puntos y no se entienda la gráfica
    }

	// comando para indicar que el dibujo es "obsoleto" y que se vuelva a dibujar, lo ponemos en el timer pq en el paint colapsa el programa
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
	for (int i = 0; i < pbTiempoReal->Height; i += 40)  //para que se vea como una gráfica, dibujamos unas líneas horizontales cada 40 pixeles para que se vea bien
	{
		pbTiempoReal->Canvas->MoveTo(0, i); //mueve el "lápiz" al punto
		pbTiempoReal->Canvas->LineTo(pbTiempoReal->Width, i);  //pinta desde dicho punto
    }

	// Dibujamos la línea del peso
	pbTiempoReal->Canvas->Pen->Color = clLime;

    int alto = pbTiempoReal->Height;
	int ancho = pbTiempoReal->Width;
	double factor_escala = (double)alto / 5000.0; // 5000g es el máximo ya que es el máximo que acepta, y esta línea sirve para sacar el "alto" de cada peso en función de los 5000g de máximo

    // Empezamos en el primer punto
    int x_paso = ancho / MAX_PUNTOS;

	for (size_t i = 0; i < historial_peso.size(); i++)  //size_t es como int pero para vectores ya que así son siempre positivos
	{
        int x = i * x_paso;
		// Invertimos la y porque (0,0) es arriba a la izq y si no la gráfica se vería invertida, con el 0 aarriba y los 5000g abajo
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
	pbTiempoReal->Canvas->TextOut(10, 10, "PESO ACTUAL: " + FloatToStrF(Data_Read_Peso_Real(), ffFixed, 7, 1) + " g");  //ffFixed es para que solo haya un decimal
	}

  else
  {
		return;
  }
}
//---------------------------------------------------------------------------
