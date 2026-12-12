#include "ThreadPlayer.h"
#include "config.h"

extern volatile int tickCount;

ThreadPlayer::ThreadPlayer(Arena *a, Keyboard *c, int i,
                           ui8_t up, ui8_t down,
                           ui8_t left, ui8_t right) {
    arena = a;
    keyboard = c;
    id = i;

    keyUp = up;
    keyDown = down;
    keyLeft = left;
    keyRight = right;
}

void ThreadPlayer::run() {
    int lastTick = tickCount;

    while (true) {

        while (tickCount - lastTick < PLAYER_PERIOD)
            Yield();

        lastTick = tickCount;

        arena->lock();

        if (arena->isFinished()) {
            arena->unlock();
            return;
        }

        if (keyboard->is_pressed(keyUp))
            arena->movePlayerUp(id);

        if (keyboard->is_pressed(keyDown))
            arena->movePlayerDown(id);

        if (keyboard->is_pressed(keyLeft))
            arena->movePlayerLeft(id);

        if (keyboard->is_pressed(keyRight))
            arena->movePlayerRight(id);

        arena->unlock();
    }
}