/*
	Este código sirve para hacer un grafico de torta en tiempo real en porcentajes de la cantidad y
	tipo de productos pesados.

	Se usa un paintbox para dibujar y cambiar los "trozos"de los productos cada cierto tiempo, el
	establecido según el timer que refresca la gráfica.

	En Data.h se decalararon variables para usar en las gráficas, y se establecieron a 0 para el inicio

*/


//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "torta.h"
#include "Data.h"
#include "Control.h"
#include <math.h>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm5 *Form5;
//---------------------------------------------------------------------------
__fastcall TForm5::TForm5(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void __fastcall TForm5::pbTortaPaint(TObject *Sender)
{
if (Data_Read_Presencia() == PRESENCIA_SI) // en una versión anterior vimos que auqnue no hubiera producto detectada seguia guardando el valor de Ao si se cambiaba asi que primero queremos que detecte si hay presencia de objecto
{

// Obtiene el total para calcular despues
	int total = cuenta_ligero + cuenta_medio + cuenta_pesado;

	// Si no hay piezas sale para no dividir por cero  y q haya errores
    if (total == 0) return;

	// Definimos el centro y el radio del círculo
	int cx = pbTorta->Width / 2;       // Centro en el eje X, divide el paintbox por la mitad en ese eje
	int cy = pbTorta->Height / 2;      // Centro en el eje Y, divide el paintbox por la mitad en ese eje
	int radio; // Declaramos la variable primero
		if (cx < cy)
		{
		// Compara si el ancho es menor que el alto
			radio = cx - 10;
		}
		else
		{
		//Compara si el alto es menor o igual al ancho
			radio = cy - 10;
		}   //el -10 son margenes que se dejan para que no quede feo y grande de más

	// Coordenadas de la caja que contiene el círculo (X1, Y1, X2, Y2)
    int x1 = cx - radio;
    int y1 = cy - radio;
    int x2 = cx + radio;
    int y2 = cy + radio;

	// Calculamos dónde empieza y acaba cada corte
	// Empezamos en 0 radianes
	double angulo_acumulado = 0.0;

    // El punto de inicio del primer corte (Ligero)
    int x_inicio = cx + radio;
    int y_inicio = cy;
    int x_fin, y_fin;

    // ---------------------------------------------------------
	// DIBUJAR LIGERO
    // ---------------------------------------------------------
	if (cuenta_ligero > 0)
	{
		// Calcula qué porcentaje del círculo ocupa, en radianes
        double porcentaje = (double)cuenta_ligero / total;
		angulo_acumulado += (porcentaje * 2 * M_PI); // 2*PI es el circulo completo

		// Calculala coordenada donde termina este trozo
		// Restamos en Y porque en pantalla la Y va hacia abajo
		x_fin = cx + (int)(radio * cos(angulo_acumulado));
		y_fin = cy - (int)(radio * sin(angulo_acumulado));

        pbTorta->Canvas->Brush->Color = clLime;
		//El dibujo en circulo se define como Pie(Izq,Arriba, Derecha,Abajo, X_Inicio_Corte, Y_Inicio_Corte, X_Fin_Corte, Y_Fin_Corte)
		pbTorta->Canvas->Pie(x1, y1, x2, y2, x_inicio, y_inicio, x_fin, y_fin);

		// Aqui el código para poner el porcentaje de cada trozo en dicho trozo

		double angulo_texto = angulo_acumulado - (porcentaje * M_PI); // Calculamos el angulo medio restando la mitad del barrido actual al acumulado
		int tx = cx + (int)((radio * 0.6) * cos(angulo_texto));   // Calculamos X del texto, usamos radio * 0.6 para que el texto quede dentro del trozo y no se quede fuera
		int ty = cy - (int)((radio * 0.6) * sin(angulo_texto));   // Calculamos Y del texto, restando el seno por la coordenada de pantalla
		pbTorta->Canvas->Brush->Style = bsClear;  // pone el  fondo del texto transparente para no tapar el color del trozo
        pbTorta->Canvas->Font->Color = clBackground; // pone el color del texto en blanco
		pbTorta->Canvas->TextOut(tx - 10, ty - 5, IntToStr((int)(porcentaje * 100)) + "%");  	// Escribe el numero restando un poco a X e Y para centrar visualmente el texto

		// Define el fin de este trozo es el inicio del siguiente
		x_inicio = x_fin;
		y_inicio = y_fin;
	}

	// ---------------------------------------------------------
	// DIBUJAR MEDIO
	// ---------------------------------------------------------
	if (cuenta_medio > 0) {
		double porcentaje = (double)cuenta_medio / total;
		angulo_acumulado += (porcentaje * 2 * M_PI);

		x_fin = cx + (int)(radio * cos(angulo_acumulado));
		y_fin = cy - (int)(radio * sin(angulo_acumulado));

        pbTorta->Canvas->Brush->Color = clBlue;
        pbTorta->Canvas->Pie(x1, y1, x2, y2, x_inicio, y_inicio, x_fin, y_fin);

		double angulo_texto = angulo_acumulado - (porcentaje * M_PI);
		int tx = cx + (int)((radio * 0.6) * cos(angulo_texto));
		int ty = cy - (int)((radio * 0.6) * sin(angulo_texto));
		pbTorta->Canvas->Brush->Style = bsClear;
		pbTorta->Canvas->Font->Color = clBtnHighlight;
		pbTorta->Canvas->TextOut(tx - 10, ty - 5, IntToStr((int)(porcentaje * 100)) + "%");

        x_inicio = x_fin;
        y_inicio = y_fin;
    }

    // ---------------------------------------------------------
    // DIBUJAR PESADO
    // ---------------------------------------------------------
    if (cuenta_pesado > 0) {
        // El pesado es lo que falta para completar el círculo.

        // Coordenada exacta de 360 grados (vuelta al inicio)
        x_fin = cx + radio;
        y_fin = cy;

        pbTorta->Canvas->Brush->Color = clRed;
        pbTorta->Canvas->Pie(x1, y1, x2, y2, x_inicio, y_inicio, x_fin, y_fin);

		double porcentaje = (double)cuenta_pesado / total;
		double angulo_texto = angulo_acumulado + (porcentaje * M_PI);
		int tx = cx + (int)((radio * 0.6) * cos(angulo_texto));
		int ty = cy - (int)((radio * 0.6) * sin(angulo_texto));
		pbTorta->Canvas->Brush->Style = bsClear;
		pbTorta->Canvas->Font->Color = clBtnHighlight;
		pbTorta->Canvas->TextOut(tx - 10, ty - 5, IntToStr((int)(porcentaje * 100)) + "%");

	}
}

  else
  {
		return;
  }

}
//---------------------------------------------------------------------------
void __fastcall TForm5::timerTortaTimer(TObject *Sender)

{

// Refresca el dibujo

    pbTorta->Invalidate();

}


//---------------------------------------------------------------------------
