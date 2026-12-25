#include <assert.h>
#include <stdio.h>
#include <math.h>
#include "../src/ui.h"

static void checkPowers(Layout l)
{
    Rectangle c=abilityRect(l,CHANGE_SUIT),o=abilityRect(l,NON_VALE);
    assert(!CheckCollisionRecs(c,o));
    assert(!CheckCollisionCircleRec(powerPosition(l),28*l.scale,o));
    assert(c.x>=l.shell.x && o.x+o.width<=l.shell.x+l.shell.width);
    assert(c.y==o.y && c.y>=l.screen.y+328*l.scale);
    assert(c.y+c.height<=l.shell.y+l.shell.height);
    assert(!CheckCollisionRecs(c,(Rectangle){l.pad.x-90*l.scale,l.pad.y-90*l.scale,
                                            180*l.scale,180*l.scale}));
    assert(!CheckCollisionCircleRec(l.x,47*l.scale,o));
    assert(!CheckCollisionCircleRec(l.z,47*l.scale,o));
    assert(hit(l,(Vector2){c.x+c.width/2,c.y+c.height/2})==BUTTON_C);
    assert(hit(l,(Vector2){o.x+o.width/2,o.y+o.height/2})==BUTTON_N);
}

static void checkLayout(int w, int h)
{
    Layout l = layout(w,h,NULL);
    checkPowers(l);
    Vector2 power=powerPosition(l);
    assert(hit(l,power)==POWER);
    assert(power.y+28*l.scale < l.screen.y-29*l.scale);
    assert(power.y-28*l.scale >= l.shell.y);
    assert(power.y+28*l.scale < l.screen.y-29*l.scale);
    assert(l.screen.y+324*l.scale <= l.shell.y+l.shell.height);
    assert(l.shell.x >= 0 && l.shell.y >= 0);
    assert(l.shell.x + l.shell.width <= w && l.shell.y + l.shell.height + 10*l.scale <= h);
    assert(hit(l,l.z) == JUMP && hit(l,l.x) == STRETCH);
    assert(hit(l,l.pad) == 0);
    float d = l.scale*50;
    assert(hit(l,(Vector2){l.pad.x-d,l.pad.y+d}) == (LEFT|DOWN));
    assert(hit(l,(Vector2){l.pad.x+d,l.pad.y}) == RIGHT);
    assert(hit(l,(Vector2){l.pad.x,l.pad.y-d}) == UP);
    assert(!CheckCollisionCircleRec(l.z,42*l.scale,l.screen));
    assert(!CheckCollisionCircleRec(l.pad,85*l.scale,l.screen));
}

static void checkMobile(int w, int h, float left, float top, float right, float bottom)
{
    float insets[] = {left,top,right,bottom};
    Layout l = layout(w,h,insets);
    float s = l.scale;
    checkPowers(l);
    Vector2 power=powerPosition(l);
    assert(hit(l,power)==POWER);
    assert(power.y+28*l.scale < l.screen.y-29*l.scale);
    assert(power.y-28*s>=top && power.x+28*s<=w-right);
    assert(!CheckCollisionCircleRec(power,28*s,(Rectangle){
        l.screen.x-32*s,l.screen.y-29*s,384*s,353*s}));
    assert(l.mobile && l.screen.y-29*s >= top);
    assert(l.screen.x-32*s >= left && l.screen.x+352*s <= w-right);
    assert(l.pad.x-90*s >= left && l.x.x+47*s <= w-right);
    assert(l.pad.y+90*s <= h-bottom && l.z.y+47*s <= h-bottom);
    assert(hit(l,l.z)==JUMP && hit(l,l.x)==STRETCH);
    assert(hit(l,(Vector2){l.pad.x,l.pad.y+50*s})==DOWN);
    if (h>w) {
        assert(l.pad.y > 0.75f*(h-bottom));
        assert(l.screen.y+324*s < l.pad.y-90*s);
    } else {
        assert(l.pad.x+90*s <= l.screen.x-32*s);
        assert(l.z.x-47*s >= l.screen.x+352*s);
    }
}

int main(void)
{
    checkMobile(412,915,0,0,0,0);
    checkMobile(412,760,0,0,0,24);
    checkMobile(412,560,0,0,0,0);
    checkMobile(320,568,0,0,0,0);
    checkMobile(393,852,0,59,0,34);
    checkMobile(852,393,59,0,59,21);
    checkLayout(320,568);
    checkLayout(852,393);
    checkLayout(1280,900);
    checkLayout(500,780);
    checkLayout(915,412);
    Player player = newPlayer();
    float dt = 1.0f/60;
    update(&player,LEFT|UP,dt);
    assert(fabsf(hypotf(player.x-80,player.feet-119)-1)<0.001f);
    update(&player,JUMP,dt);
    assert(player.altitude>0);
    for (int i=0; i<90; i++) update(&player,JUMP,dt);
    assert(player.altitude==0);
    update(&player,0,dt);
    update(&player,JUMP|STRETCH,dt);
    assert(player.altitude>0 && player.width==24 && player.height==6);
    for (int i=0; i<200; i++) update(&player,RIGHT|DOWN,dt);
    assert(player.x==154 && player.feet==141 && player.width==12 && player.height==12);
    update(&player,STRETCH,dt);
    assert(player.x==148 && player.width*player.height==144);
    for (int i=0; i<300; i++) update(&player,LEFT|UP|STRETCH,dt);
    assert(player.x==12 && player.feet==99);
    puts("OK: layout, controls, movement, jump, stretch, bounds");
}
