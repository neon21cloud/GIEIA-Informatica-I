//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::btnRedClick(TObject *Sender)
{
Shape1->Brush->Color = clRed;
lblColor->Caption = "Color Actual: Rojo";

}
//---------------------------------------------------------------------------
void __fastcall TForm1::btnWhiteClick(TObject *Sender)
{
Shape1->Brush->Color = clWhite;
lblColor->Caption = "Color Actual: Blanco";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::btnBlueClick(TObject *Sender)
{
Shape1->Brush->Color = clBlue;
lblColor->Caption = "Color Actual: Azul";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::exitBtnClick(TObject *Sender)
{
exit(0);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::SizeUpBtnClick(TObject *Sender)
{
Shape1-> Width++;
Shape1-> Height++;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::_Click(TObject *Sender)
{
Shape1-> Width--;
Shape1-> Height--;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::fontBtnClick(TObject *Sender)
{
lblColor-> Font->Name="Stencil";
}
//---------------------------------------------------------------------------
void __fastcall TForm1::sizeBtnClick(TObject *Sender)
{
lblColor-> Font->Size++;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormasChange(TObject *Sender)
{
if (Formas->Text == "Circulo") {
 Shape1->Shape = stCircle;
 } else if (Formas->Text == "Cuadrado") {
 Shape1->Shape = stSquare;
 } else if (Formas->Text == "Cuadrado Redondeado") {
 Shape1->Shape = stRoundSquare;
 } else if (Formas->Text == "Elipse") {
 Shape1->Shape = stEllipse;
 }
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
Shape1->Shape = stCircle;
Shape1->Brush->Color = clWhite;
Shape1->Width = 200;
Shape1->Height = 200;
lblColor->Caption = "Color Actual: Blanco";
Form1->Color = clBtnFace;
lblColor->Font->Name = "Segoe UI";
lblColor->Font->Size = 18;
}
//---------------------------------------------------------------------------

