#include "Keyboard.h"

extern volatile bool modifBuf;
extern volatile char buf[256];
extern volatile int posBuf;
extern volatile bool key_pressed[126];

bool Clavier::testChar() {//Retourne vrai si un caractère a été saisi au clavier
	return modifBuf;
}

char Clavier::getchar(){
	while(!modifBuf);
	modifBuf = false;
	posBuf = 0;
	return buf[0];
}

char* Clavier::getString(){
	while(!modifBuf);
	modifBuf = false;
	posBuf = 0;
	return (char*)buf;
}

void Clavier::set_leds(void) {
	ecrireOctet(0x60, 0xED);
}

bool Clavier::is_pressed(ui8_t sc) {
	return key_pressed[sc];
}
