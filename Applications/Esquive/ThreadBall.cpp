#include "ThreadBall.h"
#include "config.h"
#include <Applications/Random/random.h>

extern volatile int tickCount;

ThreadBall::ThreadBall(Arena *a) {
    arena = a;

    Random random;
    int dx = 1;
    int dy = 1;

    if (random.nextBool())
        dx = -dx;
    if (random.nextBool())
        dy = -dy;

    arena->setBallPosition(ARENE_L / 2 - TAILLE_BALLE / 2, ARENE_H / 2 - TAILLE_BALLE / 2);
    arena->setBallDirection(dx, dy);
}

bool ThreadBall::collision(int ax, int ay, int ta, int bx, int by, int tb) {
    return (ax < bx + tb && ax + ta > bx &&
            ay < by + tb && ay + ta > by);
}

void ThreadBall::run() {
    int lastTick = tickCount;
    int periode = PERIODE_BALLE;              // periode de la balle 
    int lastAccel = tickCount;                // moment de la dernière accélération
    
    while (true) {

        while (tickCount - lastTick < periode)
            Yield();

        lastTick = tickCount;

        /* Accélération de la balle toutes les ACCELERATION_MS */
        if (tickCount - lastAccel >= ACCELERATION_MS && periode > PERIODE_BALLE_MIN) {
            periode--;
            lastAccel = tickCount;
        }

        arena->lock();

        if (arena->isFinished()) {
            periode = PERIODE_BALLE;
            lastAccel = tickCount;
            
            arena->unlock();
            continue;
        }

        int bx = arena->getBallX();
        int by = arena->getBallY();
        int dx = arena->getBallDX();
        int dy = arena->getBallDY();

        int nx = bx + dx * PAS_BALLE;
        int ny = by + dy * PAS_BALLE;

        if (nx <= MUR) {
            nx = MUR;
            dx = -dx;
        } else if (nx >= ARENE_L - MUR - TAILLE_BALLE) {
            nx = ARENE_L - MUR - TAILLE_BALLE;
            dx = -dx;
        }

        if (ny <= MUR) {
            ny = MUR;
            dy = -dy;
        } else if (ny >= ARENE_H - MUR - TAILLE_BALLE) {
            ny = ARENE_H - MUR - TAILLE_BALLE;
            dy = -dy;
        }

        arena->setBallPosition(nx, ny);
        arena->setBallDirection(dx, dy);

        for (int j = 0; j < 2; j++) {
            int px = arena->getPlayer(j)->getX();
            int py = arena->getPlayer(j)->getY();

            if (collision(nx, ny, TAILLE_BALLE, px, py, TAILLE_JOUEUR)) {
                arena->endGame(1 - j);
                break;
            }
        }

        arena->unlock();
    }
}
