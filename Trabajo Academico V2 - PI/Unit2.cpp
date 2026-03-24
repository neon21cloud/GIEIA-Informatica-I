//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit2.h"
#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm2 *Form2;
//---------------------------------------------------------------------------

__fastcall TForm2::TForm2(TComponent* Owner)
	: TForm(Owner)
{
}


void __fastcall TForm2::Panel1Click(TObject *Sender)
{
    exit(0);
}
//---------------------------------------------------------------------------
void __fastcall TForm2::Panel2Click(TObject *Sender)
{
	Form2->Close();
}
//---------------------------------------------------------------------------
