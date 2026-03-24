//---------------------------------------------------------------------------

#ifndef ConfigManualH
#define ConfigManualH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.pngimage.hpp>
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class TFormConfig : public TForm
{
__published:	// IDE-managed Components
	TPanel *PanelSlot1;
	TImage *ImgSave1;
	TImage *ImgLoad1;
	TImage *ImgTrash1;
	TShape *Shape1;
	TLabel *LblLig1;
	TEdit *EditNombre1;
	TLabel *Label1;
	TPanel *PanelSlot2;
	TImage *ImgSave2;
	TImage *ImgLoad2;
	TImage *ImgTrash2;
	TShape *Shape2;
	TEdit *EditNombre2;
	TPanel *PanelSlot3;
	TImage *ImgSave3;
	TImage *ImgLoad3;
	TImage *ImgTrash3;
	TShape *Shape3;
	TEdit *EditNombre3;
	TPanel *BtnCerrar;
	TLabel *LblMed1;
	TLabel *LblPes1;
	TLabel *LblLig2;
	TLabel *LblMed2;
	TLabel *LblPes2;
	TLabel *LblLig3;
	TLabel *LblMed3;
	TLabel *LblPes3;
	TMainMenu *MainMenu1;
	TMenuItem *Ayuda1;


	void __fastcall FormShow(TObject *Sender);

	// Evento Onchange de los TEdits
    void __fastcall EditNombre1Change(TObject *Sender);
	void __fastcall EditNombre2Change(TObject *Sender);
	void __fastcall EditNombre3Change(TObject *Sender);

    // Botones Slot 1
    void __fastcall ImgSave1Click(TObject *Sender);
    void __fastcall ImgLoad1Click(TObject *Sender);
    void __fastcall ImgTrash1Click(TObject *Sender);

    // Botones Slot 2
    void __fastcall ImgSave2Click(TObject *Sender);
    void __fastcall ImgLoad2Click(TObject *Sender);
    void __fastcall ImgTrash2Click(TObject *Sender);

    // Botones Slot 3
    void __fastcall ImgSave3Click(TObject *Sender);
    void __fastcall ImgLoad3Click(TObject *Sender);
	void __fastcall ImgTrash3Click(TObject *Sender);
	void __fastcall BtnCerrarClick(TObject *Sender);
	void __fastcall Ayuda1Click(TObject *Sender);


private:	// User declarations
	bool CambiosSinGuardar;
	void ActualizarVista();


public:		// User declarations
	__fastcall TFormConfig(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFormConfig *FormConfig;
//---------------------------------------------------------------------------
#endif
