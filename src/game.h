#ifndef GAME_H
#define GAME_H


enum { WIDTH = 160, HEIGHT = 144 };
enum { LEFT = 1, RIGHT = 2, UP = 4, DOWN = 8, JUMP = 16, STRETCH = 32 };

typedef struct {
    float x, feet, altitude, speed;
    int width, height, previous;
} Player;

Player newPlayer(void);
void update(Player *player, int keys, float dt);

#endif
