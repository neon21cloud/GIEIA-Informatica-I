//---------------------------------------------------------------------------

#pragma hdrstop

#include "circulo.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

double area_circulo(double radio)
{
	double area; /*Declaración de la variable*/
	area = pi*radio*radio; /*Cálculo del área*/

	if (radio < 0) {
        return -1;  // Indicador de error
	}

	return(area); /*Devolvemos el valor al módulo principal*/
}