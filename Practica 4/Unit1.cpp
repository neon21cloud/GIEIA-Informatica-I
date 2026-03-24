//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"

#include "circulo.h"
#include "rect.h"
#include "Unit2.h"

TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
//Declarar una variable para almacenar lo que se escribe en el TEdit
double radio;
// Almacenar en la variable radio lo que hay en el TEdit
radio = Edit1->Text.ToDouble();
//Llamar a la función que calcula y mostrar el resultado en el TLabel

if (area_circulo(radio)<0) {
Label1->Caption = "Error";
}
else{
Label1->Caption = area_circulo(radio);
}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
double Base, Altura;
   Base = Edit2->Text.ToDouble();
   Altura = Edit3->Text.ToDouble();
   Label3->Caption = area_rectangulo(Base,Altura);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
exit(0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button4Click(TObject *Sender)
{
Form2->Show();
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

void __fastcall TForm1::Mas1Click(TObject *Sender)
{
Form2->Show();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Salir1Click(TObject *Sender)
{
Close();
}
//---------------------------------------------------------------------------

