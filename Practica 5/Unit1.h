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
	TButton *BLeerEstado;
	TButton *Biniciar;
	TButton *BExit;
	TLabel *Lestado;
	TTimer *Timer1;
	TButton *Bon;
	TButton *Boff;
	TLabel *Lestado1;
	TEdit *Edit1;
	TListBox *LHistorial;
	TButton *Button1;
	void __fastcall BiniciarClick(TObject *Sender);
	void __fastcall BExitClick(TObject *Sender);
	void __fastcall BLeerEstadoClick(TObject *Sender);
	void __fastcall BoffClick(TObject *Sender);
	void __fastcall BonClick(TObject *Sender);
	void __fastcall Timer1Timer(TObject *Sender);
	void __fastcall Edit1Exit(TObject *Sender);
	void __fastcall actualizarHistorial(int estado);
	void __fastcall Button1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
