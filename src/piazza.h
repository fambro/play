#ifndef PIAZZA_H
#define PIAZZA_H
#include "game.h"
#include "table.h"

enum {
    MAP_W=384, MAP_H=384, ROAD=40,
    WEST=56, EAST=240, NORTH=56, SOUTH=328,
    MONUMENT_X=(WEST+EAST)/2, MONUMENT_Y=(NORTH+SOUTH)/2,
    BAR_X=334, BAR_Y=162, TREE_COUNT=16
};
typedef struct { int x,y; } Spot;
extern const Spot people[3], trees[TREE_COUNT], bicycle;
enum { BIKE=DOG+1, BAR };
typedef enum { INTRO, SEARCH, FIRST_RING, READY, CARRYING, ENDING, FINISHED } Stage;

typedef struct {
    float x,y, walk, time;
    int cameraX,cameraY, facing, nearby, previous;
    Stage stage;
    unsigned wins;
    int page;
    Table table;
} Piazza;

enum { HOME_SHOT=1, STREET_SHOT, SQUARE_SHOT };

Piazza newPiazza(void);
bool bagAvailable(const Piazza *p);
void locatePlayer(Piazza *p);
bool validPosition(float x, float y);
void updatePiazza(Piazza *p, int keys, float dt, uint32_t seed);
#endif
