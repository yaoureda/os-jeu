#ifndef THREADBALL_H
#define THREADBALL_H

#include <sextant/Activity/Threads.h>
#include "Arena.h"

class ThreadBall : public Threads {

    Arena *arena;

    bool collision(int ax, int ay, int ta, int bx, int by, int tb);

public:
    ThreadBall(Arena*);

    void run();
};

#endif
