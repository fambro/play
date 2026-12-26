#include "ui.h"
#include "colors.h"
#include <math.h>

#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>

EM_JS(int, readPointers, (float *xy), {
    const rect = Module.canvas.getBoundingClientRect();
    let n = 0;
    const taps = Module["pendingTaps"];
    for (const [id, point] of Module["activePointers"]) taps.set(id, point);
    for (const p of taps.values()) {
        HEAPF32[(xy >> 2) + 2*n] = (p.clientX - rect.left)*Module.canvas.width/rect.width;
        HEAPF32[(xy >> 2) + 2*n + 1] = (p.clientY - rect.top)*Module.canvas.height/rect.height;
        if (++n === 8) break;
    }
    taps.clear();
    return n;
});
#endif

Rectangle abilityRect(Layout l, unsigned power)
{
    float s=l.scale;
    return (Rectangle){l.screen.x+(power==CHANGE_SUIT ? 20 : 166)*s,
                       l.screen.y+332*s,134*s,48*s};
}

int hit(Layout l, Vector2 p)
{
    if (CheckCollisionPointCircle(p,powerPosition(l),28*l.scale)) return POWER;
    if (CheckCollisionPointRec(p,abilityRect(l,CHANGE_SUIT))) return BUTTON_C;
    if (CheckCollisionPointRec(p,abilityRect(l,NON_VALE))) return BUTTON_N;
    float dx = (p.x-l.pad.x)/l.scale, dy = (p.y-l.pad.y)/l.scale;
    if (fabsf(dx) < 90 && fabsf(dy) < 90) {
        int keys = 0;
        if (fabsf(dx)>13 && fabsf(dx)>=fabsf(dy)*0.55f) keys |= dx<0 ? LEFT : RIGHT;
        if (fabsf(dy)>13 && fabsf(dy)>=fabsf(dx)*0.55f) keys |= dy<0 ? UP : DOWN;
        return keys;
    }
    if (CheckCollisionPointCircle(p,l.z,47*l.scale)) return BUTTON_Z;
    if (CheckCollisionPointCircle(p,l.x,47*l.scale)) return BUTTON_X;
    return 0;
}

int input(Layout l)
{
    int keys = IsKeyDown(KEY_P) ? POWER : 0;
    if (IsKeyDown(KEY_C)) keys |= BUTTON_C;
    if (IsKeyDown(KEY_N)) keys |= BUTTON_N;
    const int codes[] = {KEY_LEFT,KEY_RIGHT,KEY_UP,KEY_DOWN,KEY_Z,KEY_X};
    for (int i=0; i<6; i++) if (IsKeyDown(codes[i])) keys |= 1<<i;
#ifdef PLATFORM_WEB
    float xy[16];
    int count = readPointers(xy);
    for (int i=0; i<count; i++) keys |= hit(l,(Vector2){xy[2*i],xy[2*i+1]});
#else
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) keys |= hit(l,GetMousePosition());
#endif
    return keys;
}

static void button(Vector2 center, float s, const char *label, bool held)
{
    DrawCircleV(center,42*s,rim);
    DrawCircleV(center,36*s,RGB(0x83244d));
    center.y -= held ? 1*s : 6*s;
    DrawCircleV(center,35*s,held ? RGB(0xc6365d) : RGB(0xf04c70));
    int size = 28*s;
    DrawText(label,center.x-MeasureText(label,size)/2,center.y-size/2,size,ivory);
}

static void abilityButton(Layout l,unsigned power,bool active,bool used)
{
    Rectangle r=abilityRect(l,power);
    float s=l.scale;
    bool change=power==CHANGE_SUIT;
    Color accent=change ? RGB(0x69e5cd) : RGB(0xffcc66);
    DrawRectangleRounded(r,.52f,8,active ? ink : RGB(0xaca19a));
    r.height-=4*s;
    DrawRectangleRounded(r,.52f,8,active ? accent : RGB(0xd0c6be));
    Color fg=active ? ink : RGB(0x675e70);
    Vector2 center={r.x+21*s,r.y+22*s};
    DrawCircleV(center,14*s,fg);
    const char *key=change ? "C" : "N";
    int size=18*s;
    DrawText(key,center.x-MeasureText(key,size)/2,center.y-size/2,size,ivory);
    const char *name=change ? "Cambio seme" : "Non vale!";
    size=15*s;
    while (size>10 && MeasureText(name,size)>91*s) size--;
    DrawText(name,r.x+39*s,r.y+(r.height-size)/2,size,fg);
    if (used) {
        Vector2 start={r.x+9*s,r.y+r.height-8*s};
        Vector2 end={r.x+r.width-9*s,r.y+8*s};
        DrawLineEx(start,end,5*s,ivory);
        DrawLineEx(start,end,3*s,RGB(0xad2945));
    }
}

void drawControls(Layout l, int keys, unsigned owned, const Table *table)
{
    unsigned active=activePowers(table) & owned;
    unsigned used=usedPowers(table);
    unsigned flash=active & ~table->hintsSeen;
    if (flash && (int)(GetTime()*4)%2) {
        Rectangle r=abilityRect(l,flash);
        DrawRectangleRounded((Rectangle){r.x-3*l.scale,r.y-3*l.scale,
            r.width+6*l.scale,r.height+6*l.scale},.52f,8,ivory);
    }
    if (owned & CHANGE_SUIT) abilityButton(l,CHANGE_SUIT,active & CHANGE_SUIT,used & CHANGE_SUIT);
    if (owned & NON_VALE) abilityButton(l,NON_VALE,active & NON_VALE,used & NON_VALE);
    float s = l.scale;
    Vector2 power=powerPosition(l);
    DrawCircleV(power,23*s,rim);
    DrawCircleV(power,20*s,ink);
    power.y -= keys & POWER ? 0 : 3*s;
    DrawCircleV(power,19*s,RGB(0x48435e));
    DrawRing(power,9*s,12*s,-60,240,40,ivory);
    DrawRectangleRec((Rectangle){power.x-1.6f*s,power.y-13*s,3.2f*s,12*s},ivory);

    Vector2 p = l.pad;
    DrawCircleV(p,85*s,RGB(0xd9cbbd));
    for (int i=0; i<2; i++) {
        float y = p.y-(i ? 6*s : 0);
        Color c = i ? RGB(0x48435e) : RGB(0x211e32);
        DrawRectangleRounded((Rectangle){p.x-74*s,y-25*s,148*s,50*s},.24f,6,c);
        DrawRectangleRounded((Rectangle){p.x-25*s,y-74*s,50*s,148*s},.24f,6,c);
    }
    p.y -= 6*s;
    DrawCircleV(p,16*s,ink);
    const Vector2 dirs[] = {{-1,0},{1,0},{0,-1},{0,1}};
    for (int i=0; i<4; i++) {
        float x = dirs[i].x*s, y = dirs[i].y*s;
        DrawTriangle((Vector2){p.x+62*x,p.y+62*y},
                     (Vector2){p.x+46*x+11*y,p.y+46*y-11*x},
                     (Vector2){p.x+46*x-11*y,p.y+46*y+11*x},
                     keys & (1<<i) ? ivory : RGB(0xa6a0b7));
    }
    button(l.z,s,"Z",keys & BUTTON_Z);
    button(l.x,s,"X",keys & BUTTON_X);
}
