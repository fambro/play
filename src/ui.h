#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "game.h"
#include "piazza.h"

typedef struct {
    Rectangle shell, screen;
    Vector2 pad, z, x;
    float scale;
    bool mobile;
} Layout;

Layout layout(float w, float h, const float *insets);
int hit(Layout l, Vector2 p);
int input(Layout l);

void drawConsole(Layout l);
void drawControls(Layout l, int keys);
RenderTexture2D makeTree(void);
void drawPiazza(RenderTexture2D lcd, Texture2D treeSprite, const Piazza *p);
void drawTable(RenderTexture2D lcd, const Table *t);
void drawGame(RenderTexture2D lcd, Player player);

#endif
