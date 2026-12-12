#include "Arena.h"
#include "config.h"

Arena::Arena() {
    players[0].init(50, 100);
    players[1].init(250, 100);

    bx = ARENA_WIDTH / 2;
    by = ARENA_HEIGHT / 2;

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
    if (players[id].getY() > WALL_SIZE)
        players[id].moveUp();
}

void Arena::movePlayerDown(int id) {
    if (players[id].getY() < ARENA_HEIGHT - WALL_SIZE - PLAYER_SIZE)
        players[id].moveDown();
}

void Arena::movePlayerLeft(int id) {
    if (players[id].getX() > WALL_SIZE)
        players[id].moveLeft();
}

void Arena::movePlayerRight(int id) {
    if (players[id].getX() < ARENA_WIDTH - WALL_SIZE - PLAYER_SIZE)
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