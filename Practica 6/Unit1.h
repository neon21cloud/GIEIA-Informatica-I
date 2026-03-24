//---------------------------------------------------------------------------

#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TButton *Bon;
	TButton *Boff;
	TButton *Biniciar;
	TButton *Bexit;
	TShape *Shape1;
	TButton *Bton;
	TButton *Btoff;
	TTimer *Timer1;
	TShape *Shape2;
	TScrollBar *ScrollBar1;
	void __fastcall BiniciarClick(TObject *Sender);
	void __fastcall BexitClick(TObject *Sender);
	void __fastcall BonClick(TObject *Sender);
	void __fastcall BoffClick(TObject *Sender);
	void __fastcall BtonClick(TObject *Sender);
	void __fastcall BtoffClick(TObject *Sender);
	void __fastcall Timer1Timer(TObject *Sender);
	void __fastcall ScrollBar1Change(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
