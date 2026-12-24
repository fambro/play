#include "ui.h"
#include "colors.h"
#include <math.h>

Layout layout(float w, float h, const float *insets)
{
    float left = 0, top = 0;
    if (insets) {
        left = insets[0];
        top = insets[1];
        w -= left + insets[2];
        h -= top + insets[3];
    }
    bool wide = w > h * 1.25f;
    float bw = wide ? 800 : 432, bh = wide ? 408 : 720;
    if (insets) {
        // Leave room for the speaker below the controls.
        float s = fminf(1, fminf(w/bw, h/(wide ? 408 : 620)));
        float cx = left + w/2;
        float cy = top + h - (wide ? 132 : 136)*s;
        float screenCenter = wide ? top+h/2 : (top+cy-90*s)/2;
        float edge = bw*s/2;
        return (Layout){
            {left,top,w,h}, {cx-160*s,screenCenter-144*s,320*s,288*s},
            {cx-edge+100*s,cy}, {cx+edge-144*s,cy+22*s}, {cx+edge-62*s,cy-22*s}, s,true
        };
    }
    float s = fminf(1, fminf(w/(bw+16), h/(bh+28)));
    float x = (w-bw*s)/2, y = (h-bh*s)/2-4*s;
    float cy = y + (wide ? 232 : 554)*s;
    return (Layout){
        {x,y,bw*s,bh*s}, {x+(bw/2-160)*s,y+48*s,320*s,288*s},
        {x+100*s,cy}, {x+(bw-144)*s,cy+22*s}, {x+(bw-62)*s,cy-22*s}, s,false
    };
}

void drawConsole(Layout l)
{
    ClearBackground(l.mobile ? RGB(0xeadfcd) : RGB(0x242039));
    Rectangle b = l.shell, r = l.screen;
    float s = l.scale;
    if (!l.mobile) {
        b.y += 10*s;
        DrawRectangleRounded(b,.16f,16,RGB(0x928291));
        b.y -= 10*s;
        DrawRectangleRounded(b,.16f,16,ivory);
        b.y += 5*s;
        b.height -= 5*s;
        DrawRectangleRounded(b,.16f,16,RGB(0xeadfcd));
    }
    DrawRectangleRounded((Rectangle){r.x-32*s,r.y-26*s,384*s,350*s},.13f,12,rim);
    DrawRectangleRounded((Rectangle){r.x-32*s,r.y-29*s,384*s,350*s},.13f,12,ink);
    DrawRectangleRec((Rectangle){r.x-5*s,r.y-5*s,330*s,298*s},RGB(0x161927));
    DrawCircleV((Vector2){r.x-19*s,r.y+28*s},5*s,RGB(0x962e52));
    DrawCircleV((Vector2){r.x-19*s,r.y+27*s},3*s,RGB(0xff6578));
    DrawText("PLAY",r.x+128*s,r.y+299*s,16*s,ivory);
    for (int i=0; i<3; i++)
        DrawRectangle(r.x+(105+i*6)*s,r.y+300*s,4*s,12*s,RGB(0xf65e77));
    float bottom = b.y+b.height;
    for (int i=-2; i<=2; i++)
        DrawRectangleRounded((Rectangle){b.x+b.width-(68-i*12)*s,
            bottom-(52+i*3)*s,6*s,26*s},1,8,RGB(0x998996));
}
