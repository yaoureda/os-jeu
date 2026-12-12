#include "Player.h"

Player::Player() {
    x = 0;
    y = 0;
}

Player::Player(int xx, int yy) {
    x = xx;
    y = yy;
}

void Player::init(int xx, int yy) {
    x = xx;
    y = yy;
}

int Player::getX() {
    return x;
}

int Player::getY() {
    return y;
}

void Player::setX(int xx) {
    x = xx;
}

void Player::setY(int yy) {
    y = yy;
}

void Player::moveUp() {
    y--;
}

void Player::moveDown() {
    y++;
}

void Player::moveLeft() {
    x--;
}

void Player::moveRight() {
    x++;
}