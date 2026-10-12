#include "handler_tick.h"

int a = 0;
/**
 * Permet de compter le nombre d'interruption de l'horloge.
 */
volatile int compt = 0;
volatile int secondes =0;

void ticTac(int o) {
	compt = compt + 1;
	if(compt%1000==0) {
		secondes = secondes + 1;
		if(a == 9)
			a=0;
		else
			a++;
	}
}
