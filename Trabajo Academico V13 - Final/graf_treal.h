//---------------------------------------------------------------------------

#ifndef graf_trealH
#define graf_trealH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>

#include <vector> // para el historial de datos para la gráfica

//---------------------------------------------------------------------------
class TForm6 : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label1;
	TPaintBox *pbTiempoReal;
	TTimer *Timer1;
	TLabel *Label2;
	TLabel *Label3;
	void __fastcall Timer1Timer(TObject *Sender);
	void __fastcall pbTiempoRealPaint(TObject *Sender);
private:	// User declarations  //en private solo son para este form
	std::vector<double> historial_peso;  //Lo necesitamos para usar el historial
	const int MAX_PUNTOS = 200; // Cuántos puntos se ven en pantalla como máximo, constante para optimizar

public:		// User declarations
	__fastcall TForm6(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm6 *Form6;
//---------------------------------------------------------------------------
#endif
