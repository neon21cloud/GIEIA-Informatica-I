//---------------------------------------------------------------------------

#ifndef barrasH
#define barrasH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>

#include "Data.h"
#include "Control.h"
//---------------------------------------------------------------------------
class TForm4 : public TForm
{
__published:	// IDE-managed Components
	TPaintBox *pbBarras;
	TLabel *Label1;
	TTimer *Timer1;
	TLabel *Label2;
	TLabel *Label3;
	TShape *Shape1;
	TShape *Shape2;
	TShape *Shape3;
	void __fastcall Timer1Timer(TObject *Sender);
	void __fastcall pbBarrasPaint(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm4(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm4 *Form4;
//---------------------------------------------------------------------------
#endif
