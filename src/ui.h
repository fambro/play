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
Rectangle abilityRect(Layout l, unsigned power);
int hit(Layout l, Vector2 p);
int input(Layout l);

Vector2 powerPosition(Layout l);
void drawConsole(Layout l, bool on);
void drawTitle(RenderTexture2D lcd, bool resume, bool available, bool confirm, bool unreadable);
void drawOff(RenderTexture2D lcd);
void drawControls(Layout l, int keys, unsigned owned, unsigned active, unsigned flash);
RenderTexture2D makeTree(void);
void drawActor(int x,int y,int who,int face,int step);
void drawBag(int x,int y);
void drawIntro(Texture2D trees, const Piazza *p);
void drawSquare(Texture2D trees, const Piazza *p, Spot dog);
void drawPiazza(RenderTexture2D lcd, Texture2D treeSprite, const Piazza *p);
void drawTable(RenderTexture2D lcd, const Table *t);
void drawGame(RenderTexture2D lcd, Player player);

#endif
