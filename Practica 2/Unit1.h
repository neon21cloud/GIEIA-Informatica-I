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
	TShape *Shape1;
	TButton *btnRed;
	TButton *btnWhite;
	TLabel *lblColor;
	TButton *btnBlue;
	TButton *exitBtn;
	TButton *SizeUpBtn;
	TButton *_;
	TButton *fontBtn;
	TButton *sizeBtn;
	TComboBox *Formas;
	TButton *Button1;
	void __fastcall btnRedClick(TObject *Sender);
	void __fastcall btnWhiteClick(TObject *Sender);
	void __fastcall btnBlueClick(TObject *Sender);
	void __fastcall exitBtnClick(TObject *Sender);
	void __fastcall SizeUpBtnClick(TObject *Sender);
	void __fastcall _Click(TObject *Sender);
	void __fastcall fontBtnClick(TObject *Sender);
	void __fastcall sizeBtnClick(TObject *Sender);
	void __fastcall FormasChange(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
