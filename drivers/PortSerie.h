/*
 * PortSerie.h
 *
 *  Created on: 4 août 2008
 *      Author: jmenaud
 */

#ifndef PORTSERIE_H_
#define PORTSERIE_H_

#include <hal/fonctionsES.h>

#define PORT_COM1 0x3F8

class PortSerie {
public :

	/**
	 * Envoie un caractère sur le port série. Le caractère '\n' est
	 * envoyé sous la forme "\r\n" pour être bien affiché par les terminaux.
	 */
	void ecrireCaractere(char c);

	void ecrireMot(const char*);

	/**
	 * Envoie un entier dans la base choisie (de 2 à 36, 10 par défaut),
	 * comme Ecran::afficherBase.
	 */
	void ecrireBase(unsigned int entier,int base=10);

	/**
	 * Envoie un entier signé en décimal, comme Ecran::afficherChiffre.
	 */
	void ecrireChiffre(const int valeur);

};
#endif /* PORTSERIE_H_ */
