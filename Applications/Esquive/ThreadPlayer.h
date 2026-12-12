#ifndef THREADPLAYER_H
#define THREADPLAYER_H

#include <sextant/Activity/Threads.h>
#include <drivers/Keyboard.h>
#include "Arena.h"

class ThreadPlayer : public Threads {

    Arena *arena;
    Keyboard *keyboard;

    int id;

    ui8_t keyUp;
    ui8_t keyDown;
    ui8_t keyLeft;
    ui8_t keyRight;

public:
    ThreadPlayer(Arena*, Keyboard*, int,
                 ui8_t, ui8_t, ui8_t, ui8_t);

    void run();
};

#endif