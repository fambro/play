#include "piazza.h"
#include "dialogue.h"
#include <math.h>

const Spot bicycle={91,178};
const Spot people[3] = {{101,213},{354,186},{193,216}};
const Spot trees[TREE_COUNT] = {
    {75,105},{177,98},{201,108},{166,120},{135,113},
    {80,148},{215,151},{109,153},{188,156},
    {82,239},{213,246},{113,271},{88,292},{172,278},{222,281},{163,320}
};

Piazza newPiazza(void)
{
    return (Piazza){.x=MONUMENT_X,.y=MONUMENT_Y+33,
                    .cameraX=MONUMENT_X-WIDTH/2,.cameraY=MONUMENT_Y-80,
                    .facing=DOWN,.nearby=-1,.stage=INTRO,.page=HOME_SHOT};
}

bool validPosition(float x, float y)
{
    if (x<8 || x>MAP_W-8 || y<20 || y>MAP_H-8) return false;
    if (fabsf(x-bicycle.x)<15 && fabsf(y-bicycle.y)<5) return false;
    if (fabsf(x-BAR_X)<49 && y>BAR_Y-74 && y<BAR_Y+6) return false;
    for (int i=0; i<TREE_COUNT; i++)
        if (fabsf(x-trees[i].x)<8 && fabsf(y-trees[i].y)<5) return false;
    if (fabsf(x-MONUMENT_X)<24 && fabsf(y-MONUMENT_Y)<10) return false;
    for (int i=0; i<3; i++)
        if (fabsf(x-people[i].x)<11 && fabsf(y-people[i].y)<7) return false;
    return true;
}

static int follow(int camera, int pos, int low, int high, int limit)
{
    if (pos-camera<low) camera=pos-low;
    if (pos-camera>high) camera=pos-high;
    if (camera<0) return 0;
    return camera>limit ? limit : camera;
}

bool bagAvailable(const Piazza *p)
{
    return p->stage==READY && (p->wins & (1u<<DOG));
}

void locatePlayer(Piazza *p)
{
    p->cameraX=follow(p->cameraX,roundf(p->x),42,118,MAP_W-WIDTH);
    p->cameraY=follow(p->cameraY,roundf(p->y),46,114,MAP_H-HEIGHT);
    p->nearby=-1;
    for (int i=0; i<3; i++) {
        float a=p->x-people[i].x, b=p->y-people[i].y;
        if (a*a+b*b<=22*22) p->nearby=i;
    }
    if (p->nearby<0 && fabsf(p->x-bicycle.x)<=22 && fabsf(p->y-bicycle.y)<=15)
        p->nearby=BIKE;
    if (p->nearby<0 && fabsf(p->x-BAR_X)<=12 && p->y>=BAR_Y && p->y<=BAR_Y+17)
        p->nearby=BAR;
}

void updatePiazza(Piazza *p, int keys, float dt, uint32_t seed)
{
    int press=keys & ~p->previous;
    p->previous=keys;
    if (p->table.mode!=SELECT_OPPONENT) {
        p->table.powers=p->wins & BOTH;
        updateTable(&p->table,keys,dt,seed);
        if (p->table.mode==RESULT && tableResult(&p->table)==0) {
            unsigned reward=1u<<p->table.opponent;
            if (!(p->wins & reward) && (reward & BOTH)) p->table.mode=THANKS;
            p->wins |= reward;
        }
        return;
    }
    p->time+=dt;
    if (p->stage==INTRO) {
        // Keep the original three page numbers as cutscene checkpoints.
        const float duration[]={0,9.0f,3.5f,7.3f};
        if ((press & (BUTTON_Z|BUTTON_X)) || p->time>=duration[p->page]) {
            p->time=0;
            if ((press & BUTTON_X) || p->page==SQUARE_SHOT) {
                p->stage=SEARCH;
                p->page=0;
            } else p->page++;
        }
        return;
    }
    if (p->stage==FINISHED) {
        if (press & BUTTON_Z) {
            p->stage=ENDING;
            p->page=1;
        }
        return;
    }
    if (p->page) {
        p->walk=0;
        if (!(press & (BUTTON_X|BUTTON_Z))) return;
        if (p->nearby==BIKE && p->stage==FIRST_RING && !(press & BUTTON_X)) {
            p->stage=READY;
            return;
        }
        if (!(press & BUTTON_X) && storyLine(p,p->page+1)) p->page++;
        else {
            p->page=0;
            if (p->stage==ENDING) p->stage=FINISHED;
        }
        return;
    }
    int dx=!!(keys&RIGHT)-!!(keys&LEFT), dy=!!(keys&DOWN)-!!(keys&UP);
    if (dx) p->facing=dx<0 ? LEFT : RIGHT;
    else if (dy) p->facing=dy<0 ? UP : DOWN;
    float step=62*dt*(dx && dy ? .707107f : 1);
    float x=p->x, y=p->y;
    if (validPosition(x+dx*step,y)) p->x+=dx*step;
    if (validPosition(p->x,y+dy*step)) p->y+=dy*step;
    if (p->x!=x || p->y!=y) p->walk+=dt;
    else p->walk=0;
    locatePlayer(p);
    if (p->nearby<0) return;
    if (p->nearby==BIKE) {
        if (press & BUTTON_Z) {
            if (p->stage==SEARCH) p->stage=FIRST_RING;
            else if (p->stage==FIRST_RING) p->stage=READY;
            p->page=1;
        }
    } else if (p->nearby==BAR) {
        if (press & BUTTON_Z) {
            if (p->stage==CARRYING) p->stage=ENDING;
            p->page=1;
        }
    } else if (p->nearby==DOG && p->stage<READY) {
        if (press & (BUTTON_Z|BUTTON_X)) p->page=1;
    } else if (press & BUTTON_Z) {
        if (p->nearby==DOG && bagAvailable(p)) p->stage=CARRYING;
        p->page=1;
    } else if (press & BUTTON_X) {
        unsigned seen=p->table.hintsSeen;
        p->table=startTable(p->nearby,seed);
        p->table.hintsSeen=seen;
        if (p->nearby!=DOG && !(p->wins & (1u<<p->nearby))) p->table.mode=CHALLENGE;
        p->table.powers=p->wins & BOTH;
        p->table.previous=keys;
    }
}
