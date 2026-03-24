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
void __fastcall TForm5::pbTortaPaint(TObject *Sender)
{
//  Obtiene datos globales (definidos en Data.cpp)
    int total = cuenta_ligero + cuenta_medio + cuenta_pesado;

	// Si no hay piezas, sale para no dividir por cero
    if (total == 0) return;

	// 2. Define el centro y el radio del círculo
    int cx = pbTorta->Width / 2;       // Centro X
    int cy = pbTorta->Height / 2;      // Centro Y
    int radio = (cx < cy ? cx : cy) - 10; // Radio (dejamos 10px de margen)

    // Coordenadas de la caja que contiene el círculo (X1, Y1, X2, Y2)
    int x1 = cx - radio;
    int y1 = cy - radio;
    int x2 = cx + radio;
    int y2 = cy + radio;

    // 3. Variables para calcular dónde empieza y acaba cada corte
	// Empezamos en 0 radianes e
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
		// Calcula qué porcentaje del círculo ocupa (en radianes)
        double porcentaje = (double)cuenta_ligero / total;
        angulo_acumulado += (porcentaje * 2 * M_PI); // 2*PI es el circulo completo

		// Calculala coordenada donde termina este trozo
		// NOTA: Restamos en Y porque en pantalla la Y crece hacia abajo
		x_fin = cx + (int)(radio * cos(angulo_acumulado));
		y_fin = cy - (int)(radio * sin(angulo_acumulado));

        pbTorta->Canvas->Brush->Color = clLime;
        // Pie(Caja_Izq, Caja_Arr, Caja_Der, Caja_Abj, X_Inicio_Corte, Y_Inicio_Corte, X_Fin_Corte, Y_Fin_Corte)
        pbTorta->Canvas->Pie(x1, y1, x2, y2, x_inicio, y_inicio, x_fin, y_fin);

        // El fin de este trozo es el inicio del siguiente
        x_inicio = x_fin;
        y_inicio = y_fin;
    }

    // ---------------------------------------------------------
    // DIBUJAR MEDIO (Azul)
    // ---------------------------------------------------------
    if (cuenta_medio > 0) {
        double porcentaje = (double)cuenta_medio / total;
        angulo_acumulado += (porcentaje * 2 * M_PI);

        x_fin = cx + (int)(radio * cos(angulo_acumulado));
        y_fin = cy - (int)(radio * sin(angulo_acumulado));

        pbTorta->Canvas->Brush->Color = clBlue;
        pbTorta->Canvas->Pie(x1, y1, x2, y2, x_inicio, y_inicio, x_fin, y_fin);

        x_inicio = x_fin;
        y_inicio = y_fin;
    }

    // ---------------------------------------------------------
    // DIBUJAR PESADO (Rojo)
    // ---------------------------------------------------------
    if (cuenta_pesado > 0) {
        // El pesado es lo que falta para completar el círculo.

        // Coordenada exacta de 360 grados (vuelta al inicio)
        x_fin = cx + radio;
        y_fin = cy;

        pbTorta->Canvas->Brush->Color = clRed;
        pbTorta->Canvas->Pie(x1, y1, x2, y2, x_inicio, y_inicio, x_fin, y_fin);
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm5::timerTortaTimer(TObject *Sender)
{
    // Simplemente forzamos a que se repinte el PaintBox
    // El PaintBox llamará automáticamente a su evento OnPaint
	//pbTorta->Repaint();

    pbTorta->Invalidate();
}
//---------------------------------------------------------------------------


