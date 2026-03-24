//---------------------------------------------------------------------------
#include <stdlib.h>
#include <vcl.h>
#pragma hdrstop

#include "Prooj3.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
int contador, contador2, max;

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
// Generar un color aleatorio
// TColor newColor = TColor(RGB(rand() % 256, rand() % 256, rand() % 256));
// Cambiar el color del Shape
// Shape1->Brush->Color = newColor;


if (RadioGroup1->ItemIndex == 0) contador++;
if (RadioGroup1->ItemIndex == 1) contador--;

if (contador == max) {
contador = 0;
Timer1->Enabled = false;
Form1 -> Color = clSkyBlue;
Shape2 -> Brush -> Color = clBlue;
}


Label1 -> Caption = contador;


if (Shape1 -> Brush -> Color == clWhite ) {
	Shape1 -> Brush -> Color = clRed;

}

else {
	Shape1 -> Brush -> Color = clWhite;

}


// Cambiar la forma del Shape de manera aleatoria
int randomShape = rand() % 6; // hay 6 tipos
Shape1->Shape = static_cast<TShapeType>(randomShape);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{
// Habilitar o deshabilitar el temporizador y
//Cambiar el texto del botón según el estado del temporizador

Form1 -> Color = clBtnFace;
Shape2 -> Brush -> Color = clFuchsia;

if (Timer1->Enabled == false){
Timer1->Enabled = true;
Button1->Caption = "Timer OFF";
}
else{
Timer1->Enabled = false;
Button1->Caption = "Timer ON";
}
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button2Click(TObject *Sender)
{
exit(0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Shape1MouseMove(TObject *Sender, TShiftState Shift, int X,
          int Y)
{
Label2 -> Caption = contador2++;
// Activar o desactivar el temporizador
    if (Timer1->Enabled == false) {
        Timer1->Enabled = true;
        Button1->Caption = "Timer OFF";   // también actualizamos el texto del botón
    } else {
        Timer1->Enabled = false;
        Button1->Caption = "Timer ON";
    }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
contador = 0;
contador2 = 0;
Label1 -> Caption = contador;
Label2 -> Caption = contador2;
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Edit1Change(TObject *Sender)
{
max = StrToIntDef(Edit1->Text, 10);
}
//---------------------------------------------------------------------------


void __fastcall TForm1::ScrollBar1Change(TObject *Sender)
{
Timer1->Interval = ScrollBar1->Position;
Label4 -> Caption = ScrollBar1->Position;
}
//---------------------------------------------------------------------------


