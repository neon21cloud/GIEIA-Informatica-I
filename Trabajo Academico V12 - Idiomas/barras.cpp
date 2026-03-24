/*
	Este código sirve para hacer un grafico de barras en tiempo real en porcentajes de la cantidad y
	tipo de productos pesados.

	Se usa un paintbox para dibujar y cambiar las barras de los productos cada cierto tiempo, el
	establecido según el timer que refresca la gráfica.

	En Data.h se decalararon variables para usar en las gráficas, y se establecieron a 0 para el inicio

*/

//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "barras.h"
#include "Data.h"
#include "Control.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm4::Timer1Timer(TObject *Sender)
{
    pbBarras->Invalidate(); // Refresca el dibujo
}
//---------------------------------------------------------------------------

void __fastcall TForm4::pbBarrasPaint(TObject *Sender)
{
	if (Data_Read_Presencia() == PRESENCIA_SI) // en una versión anterior vimos que auqnue no hubiera producto detectada seguia guardando el valor de Ao si se cambiaba asi que primero queremos que detecte si hay presencia de objecto
	{

		// Obtiene el total para calcular dspues
	int total = cuenta_ligero + cuenta_medio + cuenta_pesado;
	//total es el numero de productos pesados


    if (total == 0) {
		pbBarras->Canvas->TextOut(10, 10, "Sin datos para barras.");
		return;

		//si no hay ningun porudcto pesado aún, en el canvas se pone ese texto para indicar que no hay datos
    }

	// Variables para configurar medidas
    int margen_inf = 30; // Espacio para los textos abajo
    int margen_sup = 40; // Espacio para los porcentajes arriba
	int area_dibujo_h = pbBarras->Height - margen_inf - margen_sup; // define la altura del area de dibujo como el paintbox menos los margenes para los textos
	int ancho_bloque = pbBarras->Width / 3; // Para que sean tres columnas iguales
	int ancho_barra = ancho_bloque * 0.6;   // La barra ocupa el 60% de la columna para que haya espacio entre ellas

	// Dibuja la categoria LIGERO
	int hL = (cuenta_ligero * area_dibujo_h) / total;  //calcula el porcentaje y lo define como hl= height ligero o altura ligero
	pbBarras->Canvas->Brush->Color = clLime;      //color lima para el canvas
	pbBarras->Canvas->Rectangle( //define en el canvas la forma como un rectangulo, definiendo primero la izquierda, arriba, derecha y abajo
		(ancho_bloque * 0) + (ancho_bloque - ancho_barra)/2, // Centra la barra en su bloque
		pbBarras->Height - margen_inf - hL, // le quita el margen y la altura de ligero al paintbox
		(ancho_bloque * 0) + (ancho_bloque + ancho_barra)/2,  // Centra la barra en su bloque
		pbBarras->Height - margen_inf     // le quita el margen al paintbox
    );

	// Dibuja la categoria MEDIO
	int hM = (cuenta_medio * area_dibujo_h) / total;
    pbBarras->Canvas->Brush->Color = clBlue;
    pbBarras->Canvas->Rectangle(
        (ancho_bloque * 1) + (ancho_bloque - ancho_barra)/2,
        pbBarras->Height - margen_inf - hM,
        (ancho_bloque * 1) + (ancho_bloque + ancho_barra)/2,
        pbBarras->Height - margen_inf
    );

	// Dibuja la categoria PESADO
    int hP = (cuenta_pesado * area_dibujo_h) / total;
    pbBarras->Canvas->Brush->Color = clRed;
    pbBarras->Canvas->Rectangle(
        (ancho_bloque * 2) + (ancho_bloque - ancho_barra)/2,
        pbBarras->Height - margen_inf - hP,
        (ancho_bloque * 2) + (ancho_bloque + ancho_barra)/2,
        pbBarras->Height - margen_inf
    );

	// Añadimos etiquetas de texto
	pbBarras->Canvas->Brush->Style = bsClear;  //para q no tenga fondo
	pbBarras->Canvas->Font->Color = clLime;


	// Muestra el porcentaje encima de cada barra, lo calcula y situa el texto en mitad del bloque correspondiente
    pbBarras->Canvas->TextOut(ancho_bloque*0 + 20, 10, IntToStr((cuenta_ligero*100)/total) + "%");
    pbBarras->Canvas->TextOut(ancho_bloque*1 + 20, 10, IntToStr((cuenta_medio*100)/total) + "%");
    pbBarras->Canvas->TextOut(ancho_bloque*2 + 20, 10, IntToStr((cuenta_pesado*100)/total) + "%");
  }

  else
  {
		return;
  }

}
//---------------------------------------------------------------------------
