/* Thread d'affichage du jeu Esquive */


/* Imports */
#include "ThreadDisplay.h"                     // header du thread 
#include <Applications/Esquive/config.h>       // constantes du jeu
#include <Applications/Esquive/Sprites.h>      // images des joueurs + balle


// temps écoulé (avec le timer)
extern volatile int tickCount;                 


/* Dessine le filet et les lignes des zones de service */
void ThreadDisplay::drawCourt() {
    const int centerX = ARENE_L / 2;
    const int centerY = ARENE_H / 2;
    const int courtTop = MUR + 16;
    const int courtBottom = ARENE_H - MUR - 16;
    const int serviceLeft = centerX - ARENE_L / 8;
    const int serviceRight = centerX + ARENE_L / 8;

    for (int y = MUR; y < ARENE_H - MUR; y += 4)
        screen->plot_square(centerX - 2, y, 4, COULEUR_LIGNE_TERRAIN);

    for (int y = courtTop; y < courtBottom; y += 2) {
        screen->plot_square(serviceLeft, y, 2, COULEUR_LIGNE_TERRAIN);
        screen->plot_square(serviceRight, y, 2, COULEUR_LIGNE_TERRAIN);
    }

    for (int x = serviceLeft; x < serviceRight; x += 2)
        screen->plot_square(x, centerY, 2, COULEUR_LIGNE_TERRAIN);
}


/* Dessine les murs */
void ThreadDisplay::drawWalls() {
    int t = (tickCount / 60) % 30; // durée pour faire changer la couleur du mur            
    int niveau = (t < 15) ? t : 29 - t; // changement de coueleur (on monte d'un cran puis on redescend = pulsation)
    int couleur = 128 + niveau;  // couleur finale des murs 
    for (int x = 0; x < ARENE_L; x += MUR) {
        screen->plot_square(x, 0, MUR, couleur);              // mur du haut
        screen->plot_square(x, ARENE_H - MUR, MUR, couleur);  // mur du bas
    }
    for (int y = 0; y < ARENE_H; y += MUR) {
        screen->plot_square(0, y, MUR, couleur);              // mur de gauche
        screen->plot_square(ARENE_L - MUR, y, MUR, couleur);  // mur de droite
    }
}


/* Dessine l'écran de fin : on met le sprite du gagnant au centre */
void ThreadDisplay::drawEnd(int winner) {
    unsigned char *sprite = (winner == 0) ? sprite_joueur1 : sprite_joueur2;  // sprite du gagnant
    screen->clear(COULEUR_FIN);
    drawWalls();
    screen->plot_sprite(sprite, TAILLE_JOUEUR, TAILLE_JOUEUR,
                        (ARENE_L - TAILLE_JOUEUR) / 2, (ARENE_H - TAILLE_JOUEUR) / 2);
    screen->swapBuffer();
}


/* Boucle du thread : 60 images par seconde jusqu'à la fin de la partie */
void ThreadDisplay::run() {

    /* tickCount = heure actuelle, en millisecondes depuis le démarrage du noyau */
    /* lastTick = heure au moment de la dernière image */
    /* tickCount - lastTick = le temps écoulé depuis la dernière image, en ms*/
    int lastTick = tickCount;                 

    while (true) {
        /* 1. Attendre l'image suivante en laissant le processeur aux autres threads */
        while (tickCount - lastTick < PERIODE_AFFICHAGE)
            Yield(); 
        lastTick = tickCount;

        /* 2. Copier l'état du jeu (en verrouillant arena pour que son état ne chnage pas pendant la lexcture)*/
        arena->lock();
        int x1 = arena->getPlayer(0)->getX();  // joueur 1
        int y1 = arena->getPlayer(0)->getY();
        int x2 = arena->getPlayer(1)->getX();  // joueur 2
        int y2 = arena->getPlayer(1)->getY();
        int bx = arena->getBallX();            // balle
        int by = arena->getBallY();
        bool finished = arena->isFinished();   // partie finie ?
        int winner = arena->getWinner();       // gagnant (0 ou 1)
        arena->unlock();

        /* 3. Fin de partie : écran de fin puis arrêt du thread */
        if (finished) {
            drawEnd(winner);
            continue;
        }

        /* 4. Dessiner l'image complète du jeu à partir des positions copiées juste avant */
        screen->clear(COULEUR_FOND);
        drawCourt();
        drawWalls();
        screen->plot_sprite(sprite_joueur1, TAILLE_JOUEUR, TAILLE_JOUEUR, x1, y1);
        screen->plot_sprite(sprite_joueur2, TAILLE_JOUEUR, TAILLE_JOUEUR, x2, y2);
        screen->plot_sprite(sprite_balle, TAILLE_BALLE, TAILLE_BALLE, bx, by);

        /* 5. Afficher l'image d'un coup (double tampon : pas de scintillement) */
        screen->swapBuffer();
    }
}