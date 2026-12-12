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

    arena->setBallPosition(ARENA_WIDTH / 2 - BALL_SIZE / 2, ARENA_HEIGHT / 2 - BALL_SIZE / 2);
    arena->setBallDirection(dx, dy);
}

bool ThreadBall::collision(int ax, int ay, int ta, int bx, int by, int tb) {
    return (ax < bx + tb && ax + ta > bx &&
            ay < by + tb && ay + ta > by);
}

void ThreadBall::run() {
    int lastTick = tickCount;

    while (true) {

        while (tickCount - lastTick < BALL_PERIOD)
            Yield();

        lastTick = tickCount;

        arena->lock();

        if (arena->isFinished()) {
            arena->unlock();
            return;
        }

        int bx = arena->getBallX();
        int by = arena->getBallY();
        int dx = arena->getBallDX();
        int dy = arena->getBallDY();

        int nx = bx + dx * BALL_STEP;
        int ny = by + dy * BALL_STEP;

        if (nx <= WALL_SIZE) {
            nx = WALL_SIZE;
            dx = -dx;
        } else if (nx >= ARENA_WIDTH - WALL_SIZE - BALL_SIZE) {
            nx = ARENA_WIDTH - WALL_SIZE - BALL_SIZE;
            dx = -dx;
        }

        if (ny <= WALL_SIZE) {
            ny = WALL_SIZE;
            dy = -dy;
        } else if (ny >= ARENA_HEIGHT - WALL_SIZE - BALL_SIZE) {
            ny = ARENA_HEIGHT - WALL_SIZE - BALL_SIZE;
            dy = -dy;
        }

        arena->setBallPosition(nx, ny);
        arena->setBallDirection(dx, dy);

        for (int j = 0; j < 2; j++) {
            int px = arena->getPlayer(j)->getX();
            int py = arena->getPlayer(j)->getY();

            if (collision(nx, ny, BALL_SIZE, px, py, PLAYER_SIZE)) {
                arena->endGame(1 - j);
                arena->unlock();
                return;
            }
        }

        arena->unlock();
    }
}
