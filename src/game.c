#include "game.h"
#include <math.h>

Player newPlayer(void)
{
    return (Player){80, 119, 0, 0, 12, 12, 0};
}

void update(Player *player, int keys, float dt)
{
    player->width = keys & STRETCH ? 24 : 12;
    player->height = 144 / player->width;
    int dx = !!(keys & RIGHT) - !!(keys & LEFT);
    int dy = !!(keys & DOWN) - !!(keys & UP);
    float step = 60 * dt * (dx && dy ? 0.707107f : 1);
    float half = player->width / 2;
    player->x = fminf(WIDTH - half, fmaxf(half, player->x + dx * step));
    player->feet = fminf(141, fmaxf(99, player->feet + dy * step));

    if ((keys & JUMP) && !(player->previous & JUMP) && player->altitude == 0)
        player->speed = 132;
    player->altitude += (player->speed - 180 * dt) * dt;
    player->speed -= 360 * dt;
    if (player->altitude <= 0) player->altitude = player->speed = 0;
    player->previous = keys;
}
