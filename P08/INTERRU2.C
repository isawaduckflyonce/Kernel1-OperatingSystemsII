#include "basiques.h"
#include "salres1.h"
#include "teclat.h"
#include "pantalla.h"

/***********************************************************/
/****************** VARIABLES GLOBALS **********************/
/***********************************************************/
 
int llegit;	/* VARIABLE DE SINCORNITZACIO */
char a;		/* CARACTER LLEGIT */

int x = -1, y = 0;	/* POSICIO DEL CURSOR */
 
/***********************************************************/
/********* RUTINA D'INTERRUPCIO DE TECLAT ******************/
/***********************************************************/

void int_teclat ()
{
	int i;
	
	salvar();
	i=1;
	a=llegir_teclat();
	if (a != (char)-1) llegit=i;
	if (llegit) {
		if (a == 13) { // Return/Enter
		        escriure_pantalla(y, x + 1, 32, INVERSE);
			escriure_pantalla(y + 1, 0, 32, INVERSE);
			x = -1;
			y = y + 1;
			llegit = 0; // No mostrem caracter
		} else if (a == 8 || a == 127) { // Backspace
			escriure_pantalla(y, x, 32, INVERSE);
			x = x - 1;
			if (x < 0) {
				if (y > 0) {
					x = 79;
					y = y - 1;
				} else 	x = -1;
			}
			llegit = 0; // No mostrem caracter
		} else { // Tecla normal
			x = x + 1;
			if (x > 79) {
				x = 0;
				y = y + 1;
			}
		}
		if (y > 24) {
			y = y - 1;
			scroll(0,24);
			escriure_pantalla(24, 0, 32, INVERSE);
		}
	}

	eoi();
	restaurar();
}

/***********************************************************/
/*********PROGRAMA PRINCIPAL *******************************/
/***********************************************************/

main ()
{
	int f;
	
/* INICIALITZEM EL VECTOR D'INERRUPCIONS DEL TECLAT */
	f=inhibir();
	a=0;
	vector_int(9,int_teclat);
	desinhibir(f);

/* INICIEM EL PROCES DE LECTURA DEL TECLAT */
	for (;;)
	{	llegit=0;
		while (! llegit); /* MENTRE NO S’HAGI LLEGIT CAP CARACTER VÀLID ESPEREM LLEGIR*/
		escriure_pantalla(y, x, a, INVERSE);
	}
}


