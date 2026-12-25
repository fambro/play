#include "../src/piazza.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

static void move(Piazza *p, int keys, int frames)
{
    for (int i=0;i<frames;i++) {
        updatePiazza(p,keys,1.0f/60,42);
        assert(p->cameraX>=0 && p->cameraX<=MAP_W-WIDTH);
        assert(p->cameraY>=0 && p->cameraY<=MAP_H-HEIGHT);
        assert(p->x-p->cameraX>=6 && p->x-p->cameraX<WIDTH-6);
        assert(p->y-p->cameraY>=19 && p->y-p->cameraY<HEIGHT);
    }
}

int main(void)
{
    Piazza p=newPiazza();
    move(&p,BUTTON_X,1);
    int cx=p.cameraX, cy=p.cameraY;
    move(&p,LEFT,10);
    assert(p.x<MONUMENT_X && p.cameraX==cx && p.cameraY==cy);
    move(&p,RIGHT,10);
    move(&p,UP,80);
    assert(p.y>=MONUMENT_Y+10 && p.y<MONUMENT_Y+12);
    move(&p,DOWN,200);
    move(&p,LEFT,300);
    assert(p.cameraX==0 && p.cameraY==MAP_H-HEIGHT);
    move(&p,UP,400);
    move(&p,RIGHT,400);
    assert(p.cameraX==MAP_W-WIDTH && p.cameraY==0);
    // From spawn, skirt the plinth and follow the eastern crossing.
    p=newPiazza();
    move(&p,BUTTON_X,1);
    move(&p,RIGHT,30);
    move(&p,UP,32);
    move(&p,RIGHT,151);
    assert(p.x>EAST+ROAD && fabsf(p.x-BAR_X)<2);
    move(&p,UP,60);
    assert(p.y>=BAR_Y+6 && p.y<BAR_Y+8);
    move(&p,DOWN,19);
    move(&p,RIGHT,10);
    assert(p.nearby==FATHER);
    // Approach the trunk, walk around it, then cross behind the canopy.
    p=newPiazza();
    move(&p,BUTTON_X,1);
    Spot tree=trees[0];
    p.x=tree.x;
    p.y=tree.y+15;
    move(&p,UP,30);
    assert(p.y>=tree.y+5 && p.y<tree.y+7);
    move(&p,RIGHT,12);
    move(&p,UP,20);
    move(&p,LEFT,12);
    assert(fabsf(p.x-tree.x)<1 && p.y<tree.y-12);
    move(&p,DOWN,30);
    assert(p.y<=tree.y-5 && p.y>tree.y-7);
    for (int i=0;i<3;i++) {
        p=newPiazza();
        move(&p,BUTTON_X,1);
        p.stage=READY;
        p.x=people[i].x-20;
        p.y=people[i].y;
        move(&p,RIGHT,40);
        assert(p.x<=people[i].x-11 && p.nearby==i);
        float x=p.x, y=p.y;
        move(&p,BUTTON_Z,3);
        assert(p.page);
        move(&p,LEFT,5);
        assert(p.x==x);
        move(&p,BUTTON_Z,1);
        assert(p.page==2);
        move(&p,BUTTON_X,1);
        assert(!p.page);
        move(&p,0,1);
        move(&p,BUTTON_X,4);
        if (i!=DOG) {
            assert(p.table.mode==CHALLENGE);
            move(&p,BUTTON_Z,1);
        }
        assert(p.table.mode==AT_TABLE && (int)p.table.opponent==i);
        move(&p,0,1);
        move(&p,BUTTON_X,1);
        assert(p.table.mode==CONFIRM_EXIT);
        move(&p,BUTTON_Z,3);
        assert(p.table.mode==SELECT_OPPONENT && !p.page && p.x==x && p.y==y);
    }
    puts("OK: camera, boundaries, park, crossing, bar, monument, NPCs, dialogue and return from table");
}
