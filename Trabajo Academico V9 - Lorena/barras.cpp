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
    // 1. Obtener el total para calcular porcentajes
    int total = cuenta_ligero + cuenta_medio + cuenta_pesado;



    if (total == 0) {
	   //	pbBarras->Canvas->Font->Color = clBackground;
		pbBarras->Canvas->TextOut(10, 10, "Sin datos para barras.");
        return;
    }

    // 2. Configurar medidas
    int margen_inf = 30; // Espacio para los textos abajo
    int margen_sup = 40; // Espacio para los porcentajes arriba
    int area_dibujo_h = pbBarras->Height - margen_inf - margen_sup;
    int ancho_bloque = pbBarras->Width / 3; // Tres columnas iguales
    int ancho_barra = ancho_bloque * 0.6;   // La barra ocupa el 60% de su columna

    // 3. Dibujar BARRA LIGERO (Verde Lima)
    int hL = (cuenta_ligero * area_dibujo_h) / total;
    pbBarras->Canvas->Brush->Color = clLime;
    // Rectangle(izq, arr, der, abj)
    pbBarras->Canvas->Rectangle(
        (ancho_bloque * 0) + (ancho_bloque - ancho_barra)/2, // Centrar barra en su bloque
        pbBarras->Height - margen_inf - hL,
        (ancho_bloque * 0) + (ancho_bloque + ancho_barra)/2,
        pbBarras->Height - margen_inf
    );

    // 4. Dibujar BARRA MEDIO (Azul)
    int hM = (cuenta_medio * area_dibujo_h) / total;
    pbBarras->Canvas->Brush->Color = clBlue;
    pbBarras->Canvas->Rectangle(
        (ancho_bloque * 1) + (ancho_bloque - ancho_barra)/2,
        pbBarras->Height - margen_inf - hM,
        (ancho_bloque * 1) + (ancho_bloque + ancho_barra)/2,
        pbBarras->Height - margen_inf
    );

    // 5. Dibujar BARRA PESADO (Rojo)
    int hP = (cuenta_pesado * area_dibujo_h) / total;
    pbBarras->Canvas->Brush->Color = clRed;
    pbBarras->Canvas->Rectangle(
        (ancho_bloque * 2) + (ancho_bloque - ancho_barra)/2,
        pbBarras->Height - margen_inf - hP,
        (ancho_bloque * 2) + (ancho_bloque + ancho_barra)/2,
        pbBarras->Height - margen_inf
    );

	// 6. Añadir etiquetas de texto
	pbBarras->Canvas->Brush->Style = bsClear;
	pbBarras->Canvas->Font->Color = clLime;
	pbBarras->Canvas->Font->Style = TFontStyles() << fsBold;

    // Mostrar el porcentaje encima de cada barra
    pbBarras->Canvas->TextOut(ancho_bloque*0 + 20, 10, IntToStr((cuenta_ligero*100)/total) + "%");
    pbBarras->Canvas->TextOut(ancho_bloque*1 + 20, 10, IntToStr((cuenta_medio*100)/total) + "%");
    pbBarras->Canvas->TextOut(ancho_bloque*2 + 20, 10, IntToStr((cuenta_pesado*100)/total) + "%");


}
//---------------------------------------------------------------------------

