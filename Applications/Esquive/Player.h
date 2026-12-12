#ifndef PLAYER_H
#define PLAYER_H

class Player {
    int x, y;

public:
    Player();
    Player(int, int);

    void init(int, int);

    // Accesseurs
    int getX();
    int getY();

    // Modifieurs
    void setX(int);
    void setY(int);

    // Déplacements
    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();
};

#endif