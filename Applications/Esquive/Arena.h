#ifndef Arena_H
#define Arena_H

#include "Player.h"
#include <sextant/Synchronisation/Mutex/Mutex.h>

class Arena {

    Player players[2];
    Mutex mutex;

    int bx, by;
    int dx, dy;

    bool finished;
    int winner;

public:
    Arena();
    void init();

    // Synchronisation
    void lock();
    void unlock();

    // Joueurs
    Player* getPlayer(int id);
    void movePlayerUp(int id);
    void movePlayerDown(int id);
    void movePlayerLeft(int id);
    void movePlayerRight(int id);

    // Balle
    int getBallX();
    int getBallY();
    int getBallDX();
    int getBallDY();

    void setBallPosition(int x, int y);
    void setBallDirection(int dx, int dy);

    // Etat de la partie
    bool isFinished();
    int getWinner();
    void endGame(int winner);

    void reset();
};

#endif