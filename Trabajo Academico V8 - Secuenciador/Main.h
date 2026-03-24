//---------------------------------------------------------------------------

#ifndef MainH
#define MainH
#include "Process.h"
#include "Data.h"
#include "ConfigManual.h"

//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Imaging.pngimage.hpp>
#include <Vcl.Graphics.hpp>
#include <System.UITypes.hpp>



//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label1;
	TShape *Shape1;
	TShape *Shape2;
	TShape *Shape6;
	TShape *Shape7;
	TShape *Shape8;
	TRadioGroup *RadioGroup1;
	TProgressBar *ProgressBar1;
	TShape *Shape3;
	TShape *Shape4;
	TShape *Shape5;
	TLabel *Label2;
	TLabel *Label3;
	TLabel *Label4;
	TImage *Image1;
	TButton *Button1;
	TButton *Button2;
	TButton *Button3;
	TShape *Shape9;
	TShape *Shape10;
	TShape *Shape11;
	TShape *Shape12;
	TShape *Shape13;
	TLabel *Label5;
	TShape *Shape14;
	TShape *Shape15;
	TLabel *Label6;
	TLabel *Label7;
	TLabel *Label8;
	TShape *Shape16;
	TShape *Shape17;
	TShape *Shape18;
	TShape *Shape19;
	TShape *Shape20;
	TLabel *Label9;
	TLabel *Label10;
	TLabel *Label11;
	TShape *Shape21;
	TShape *Shape22;
	TLabel *Label12;
	TEdit *Edit1;
	TEdit *Edit2;
	TEdit *Edit3;
	TEdit *Edit4;
	TEdit *Edit5;
	TEdit *Edit6;
	TLabel *Label13;
	TLabel *Label14;
	TLabel *Label15;
	TLabel *Label16;
	TLabel *Label17;
	TLabel *Label18;
	TLabel *Label19;
	TLabel *Label20;
	TShape *Shape23;
	TLabel *Label21;
	TImage *Image2;
	TTimer *Timer1;
	TLabel *Label22;
	TButton *Button4;
	TImage *Image3;
	TTimer *TimerWarning;
	TButton *Button5;
	TLabel *LblAvisoExceso;
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall Button3Click(TObject *Sender);
	void __fastcall Button4Click(TObject *Sender);
	void __fastcall Timer1Timer(TObject *Sender);
	void __fastcall RadioGroup1Click(TObject *Sender);
	void __fastcall TimerWarningTimer(TObject *Sender);
	void __fastcall Button5Click(TObject *Sender);


private:	// User declarations

	void AplicarModoFuncionamiento(void);           // Centraliza la configuración de Auto/Manual
	void GUI_Leer_Inputs(void);                     // Funciones del GUI para logica principal
	void GUI_Actualizar_Salidas(void);              // Funciones del GUI para logica principal
	bool HardwareListo;                             // Detectar si se le dio a cancelar en SimSeny
    TColor cOro = static_cast<TColor>(RGB(255,215,0));

public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
	bool SistemaEnMarcha = false;   				// Indica si está corriendo o no
	bool ModoAutomatico = true;     				// true = automático, false = manual
	int contador_animacion; 						// Cuenta los parpadeos

};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
