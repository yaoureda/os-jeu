/*
 * SerialPort.cpp
 *
 *  Created on: 4 août 2008
 *      Author: jmenaud
 */

#include "SerialPort.h"

void PortSerie::ecrireCaractere(char c) {
    if (c == '\n')
	ecrireCaractere('\r');
    // Attend que le registre d'émission soit vide (bit 5 du Line Status Register)
    while ((lireOctet(PORT_COM1 + 5) & 0x20) == 0);
    ecrireOctet(c, PORT_COM1);
}

void PortSerie::ecrireMot(const char *mot) {
    int i = 0;
    while(mot[i] != '\0'){
	ecrireCaractere(mot[i]);
	i++;
    }
}

void PortSerie::ecrireBase(unsigned int entier,int base) {
    static const char chiffres[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char buff[32];
    int n = 0;

    if (base < 2 || base > 36)
	return;

    // Chiffres calculés du poids faible au poids fort...
    do {
	buff[n++] = chiffres[entier % base];
	entier /= base;
    } while (entier != 0);

    // ... puis envoyés dans l'ordre inverse
    while (n > 0)
	ecrireCaractere(buff[--n]);
}

void PortSerie::ecrireChiffre(const int valeur) {
    if (valeur < 0) {
	ecrireCaractere('-');
	ecrireBase(-(unsigned int)valeur);
    }
    else
	ecrireBase(valeur);
}
