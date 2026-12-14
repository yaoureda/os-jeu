/* Thread d'affichage du jeu Esquive */

/* conditions de compilation */
#ifndef THREADDISPLAY_H
#define THREADDISPLAY_H


/* Imports */
#include <sextant/Activity/Threads.h>      // classe de base des threads
#include <drivers/BochsScreen.h>           // pilote graphique
#include "Arena.h"                         // état du jeu partagé


/* Déclaration du thread d'affichage (ce qu'il a besoin et ce qu'il sait faire) */
class ThreadDisplay : public Threads {
    BochsScreen<Indexed8> *screen;         // écran 
    Arena *arena;                          // état du jeu partagé avec les autres threads

    void drawCourt();                      // dessine le filet et les lignes du terrain
    void drawWalls();                      // dessine les 4 murs
    void drawEnd(int winner);              // dessine l'écran de fin


/* Partie publique du thread utilisée par main */    
public:
    ThreadDisplay(BochsScreen<Indexed8> *s, Arena *a) { screen = s; arena = a; }
    void run();                          
};

#endif