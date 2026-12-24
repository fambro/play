#include "raylib.h"
#include "game.h"
#include <stddef.h>
#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>

EM_JS(int, mobileInsets, (float *insets), {
    const css = getComputedStyle(document.body);
    if (!css.getPropertyValue("--mobile")) return 0;
    HEAPF32.set([parseFloat(css.paddingLeft), parseFloat(css.paddingTop),
                 parseFloat(css.paddingRight), parseFloat(css.paddingBottom)], insets >> 2);
    return 1;
});

EM_JS(int, readPointers, (float *xy), {
    const rect = Module.canvas.getBoundingClientRect();
    let n = 0;
    for (const p of Module["activePointers"].values()) {
        HEAPF32[(xy >> 2) + 2*n] = (p.clientX - rect.left)*Module.canvas.width/rect.width;
        HEAPF32[(xy >> 2) + 2*n + 1] = (p.clientY - rect.top)*Module.canvas.height/rect.height;
        if (++n === 8) break;
    }
    return n;
});
#endif

#define RGB(hex) CLITERAL(Color){(hex)>>16, ((hex)>>8)&255, (hex)&255, 255}
static const Color ink = RGB(0x302b46), ivory = RGB(0xfff6df), rim = RGB(0xb9a99f);
static const Color dark = RGB(0x153f40), pine = RGB(0x427b57),
                   sage = RGB(0x97be65), light = RGB(0xe4ef99);
static RenderTexture2D lcd;

typedef struct {
    Rectangle shell, screen;
    Vector2 pad, z, x;
    float scale;
    bool mobile;
} Layout;

static Layout layout(float w, float h, const float *insets)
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

static int hit(Layout l, Vector2 p)
{
    float dx = (p.x-l.pad.x)/l.scale, dy = (p.y-l.pad.y)/l.scale;
    if (fabsf(dx) < 90 && fabsf(dy) < 90) {
        int keys = 0;
        if (fabsf(dx)>13 && fabsf(dx)>=fabsf(dy)*0.55f) keys |= dx<0 ? LEFT : RIGHT;
        if (fabsf(dy)>13 && fabsf(dy)>=fabsf(dx)*0.55f) keys |= dy<0 ? UP : DOWN;
        return keys;
    }
    if (CheckCollisionPointCircle(p,l.z,47*l.scale)) return JUMP;
    if (CheckCollisionPointCircle(p,l.x,47*l.scale)) return STRETCH;
    return 0;
}

static int input(Layout l)
{
    int keys = 0;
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

static void drawConsole(Layout l)
{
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

static void button(Vector2 center, float s, const char *label, bool held)
{
    DrawCircleV(center,42*s,rim);
    DrawCircleV(center,36*s,RGB(0x83244d));
    center.y -= held ? 1*s : 6*s;
    DrawCircleV(center,35*s,held ? RGB(0xc6365d) : RGB(0xf04c70));
    int size = 28*s;
    DrawText(label,center.x-MeasureText(label,size)/2,center.y-size/2,size,ivory);
}

static void drawControls(Layout l, int keys)
{
    float s = l.scale;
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
    button(l.z,s,"Z",keys & JUMP);
    button(l.x,s,"X",keys & STRETCH);
}

static void landscape(void)
{
    ClearBackground(light);
    DrawCircle(119,28,15,sage);
    for (int i=0; i<3; i++) {
        int x = 14+i*58, y = i==1 ? 12 : 27;
        DrawRectangle(x,y,27,2,sage);
        DrawRectangle(x+6,y-3,15,3,sage);
        DrawRectangle(x+10,y-6,7,3,sage);
    }
    for (int i=0; i<5; i++) {
        int x = i*43-10, y = 31+i%2*17;
        for (int j=0; j<80-y; j++) {
            DrawRectangle(x-j,y+j,2*j+1,1,sage);
            DrawRectangle(x+j/3,y+j,j-j/3+1,1,pine);
            if (j<8 || (j<12 && j%4<2)) DrawRectangle(x-j/2,y+j,j+1,1,light);
        }
    }
    DrawRectangle(0,77,160,17,sage);
    for (int i=0; i<18; i++) DrawRectangle(i*37%160,78+i*7%14,3+i%9,1,light);
    for (int i=0; i<14; i++) {
        int x = i<7 ? i*9 : 160-(13-i)*9;
        int h = 50-(i<7 ? i : 13-i)*6+i%3*5;
        Color c = i%2 ? pine : dark;
        DrawRectangle(x-1,93-h,3,h,c);
        for (int j=0; j<3; j++) {
            int y = 93-h+j*h/5;
            for (int k=0; k<h/3; k++) DrawRectangle(x-k/2,y+k,k+1,1,c);
        }
    }
    DrawRectangle(0,92,160,52,dark);
    DrawRectangle(0,94,160,50,sage);
    DrawRectangle(0,95,160,3,light);
    for (int i=0; i<44; i++) {
        int x = i*43%160, y = 99+(i*i*3+i*7)%45;
        DrawRectangle(x,y,3,1,i%3 ? light : pine);
        if (i%3==0) DrawPixel(x+3,y-1,pine);
    }
}

static void drawGame(void)
{
    BeginTextureMode(lcd);
    landscape();
    int cx = roundf(player.x), feet = roundf(player.feet);
    int w = player.width, h = player.height;
    int x = cx-w/2, y = feet-h-(int)roundf(player.altitude);
    DrawEllipse(cx,feet,w/2+2,2,pine);
    DrawRectangle(x,y,w,h,dark);
    DrawRectangle(x+1,y+1,w-2,h-2,light);
    DrawRectangle(cx-3,y+h/2-1,2,3,dark);
    DrawRectangle(cx+1,y+h/2-1,2,3,dark);
    EndTextureMode();
}

static void frame(void)
{
    static Layout l;
    static int width, height;
    if (width != GetScreenWidth() || height != GetScreenHeight()) {
        width = GetScreenWidth();
        height = GetScreenHeight();
#ifdef PLATFORM_WEB
        float insets[4];
        l = layout(width,height,mobileInsets(insets) ? insets : NULL);
#else
        l = layout(width,height,NULL);
#endif
    }
    int keys = input(l);
    update(keys,fminf(GetFrameTime(),0.05f));
    drawGame();
    BeginDrawing();
    ClearBackground(l.mobile ? RGB(0xeadfcd) : RGB(0x242039));
    drawConsole(l);
    DrawTexturePro(lcd.texture,(Rectangle){0,0,WIDTH,-HEIGHT},l.screen,(Vector2){0},0,WHITE);
    drawControls(l,keys);
    EndDrawing();
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
#ifdef PLATFORM_WEB
    InitWindow(EM_ASM_INT(return window.innerWidth;),EM_ASM_INT(return window.innerHeight;),"PLAY");
#else
    InitWindow(500,780,"PLAY");
#endif
    lcd = LoadRenderTexture(WIDTH,HEIGHT);
    SetTextureFilter(lcd.texture,TEXTURE_FILTER_POINT);
#ifdef PLATFORM_WEB
    emscripten_set_main_loop(frame,0,1);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose()) frame();
    UnloadRenderTexture(lcd);
    CloseWindow();
#endif
    return 0;
}
