#ifndef GAME_H
#define GAME_H


enum { WIDTH = 160, HEIGHT = 144 };
enum { LEFT = 1, RIGHT = 2, UP = 4, DOWN = 8, BUTTON_Z = 16, BUTTON_X = 32, POWER = 64, BUTTON_C = 128, BUTTON_N = 256, JUMP = BUTTON_Z, STRETCH = BUTTON_X };

typedef struct {
    float x, feet, altitude, speed;
    int width, height, previous;
} Player;

Player newPlayer(void);
void update(Player *player, int keys, float dt);

#endif
