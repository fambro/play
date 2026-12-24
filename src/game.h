#ifndef GAME_H
#define GAME_H
#include <math.h>

enum { WIDTH = 160, HEIGHT = 144 };
enum { LEFT = 1, RIGHT = 2, UP = 4, DOWN = 8, JUMP = 16, STRETCH = 32 };

typedef struct {
    float x, feet, altitude, speed;
    int width, height, previous;
} Player;

static Player player = {80, 119, 0, 0, 12, 12, 0};

static void update(int keys, float dt)
{
    player.width = keys & STRETCH ? 24 : 12;
    player.height = 144 / player.width;
    int dx = !!(keys & RIGHT) - !!(keys & LEFT);
    int dy = !!(keys & DOWN) - !!(keys & UP);
    float step = 60 * dt * (dx && dy ? 0.707107f : 1);
    float half = player.width / 2;
    player.x = fminf(WIDTH - half, fmaxf(half, player.x + dx * step));
    player.feet = fminf(141, fmaxf(99, player.feet + dy * step));

    if ((keys & JUMP) && !(player.previous & JUMP) && player.altitude == 0)
        player.speed = 132;
    player.altitude += (player.speed - 180 * dt) * dt;
    player.speed -= 360 * dt;
    if (player.altitude <= 0) player.altitude = player.speed = 0;
    player.previous = keys;
}
#endif
