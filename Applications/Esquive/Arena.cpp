#include "Arena.h"
#include "config.h"

Arena::Arena() {
    init();
}

void Arena::init() {
    players[0].init(ARENE_L / 6, (ARENE_H - TAILLE_JOUEUR) / 2);
    players[1].init(ARENE_L - ARENE_L / 6 - TAILLE_JOUEUR,
                    (ARENE_H - TAILLE_JOUEUR) / 2);

    bx = ARENE_L / 2;
    by = ARENE_H / 2;

    dx = 1;
    dy = 1;

    finished = false;
    winner = -1;
}

// Synchronisation

void Arena::lock() {
    mutex.lock();
}

void Arena::unlock() {
    mutex.unlock();
}

// Joueurs

Player* Arena::getPlayer(int id) {
    return &players[id];
}

void Arena::movePlayerUp(int id) {
    if (players[id].getY() > MUR)
        players[id].moveUp();
}

void Arena::movePlayerDown(int id) {
    if (players[id].getY() < ARENE_H - MUR - TAILLE_JOUEUR)
        players[id].moveDown();
}

void Arena::movePlayerLeft(int id) {
    if (players[id].getX() > MUR)
        players[id].moveLeft();
}

void Arena::movePlayerRight(int id) {
    if (players[id].getX() < ARENE_L - MUR - TAILLE_JOUEUR)
        players[id].moveRight();
}

// Balle

int Arena::getBallX() {
    return bx;
}

int Arena::getBallY() {
    return by;
}

int Arena::getBallDX() {
    return dx;
}

int Arena::getBallDY() {
    return dy;
}

void Arena::setBallPosition(int x, int y) {
    bx = x;
    by = y;
}

void Arena::setBallDirection(int x, int y) {
    dx = x;
    dy = y;
}

// Etat de la partie

bool Arena::isFinished() {
    return finished;
}

int Arena::getWinner() {
    return winner;
}

void Arena::endGame(int id) {
    finished = true;
    winner = id;
}


void Arena::reset() {
    init();
}