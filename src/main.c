#include "ui.h"
#include "save.h"
#ifdef PLAY_MONITOR
#include "monitor.h"
#endif
#include <math.h>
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
#endif

static RenderTexture2D lcd, treeSprite;
static Piazza piazza;
static Save save;
static const char savePath[]="gblike.save";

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
    uint32_t seed = keys & (BUTTON_X|BUTTON_Z) ? GetRandomValue(0,0x7ffffffe) : 0;
    float dt=fminf(GetFrameTime(),0.05f);
    updatePiazza(&piazza,keys,dt,seed);
    autosave(&save,&piazza,savePath,dt,false);
    if (piazza.table.mode == SELECT_OPPONENT) drawPiazza(lcd,treeSprite.texture,&piazza);
    else drawTable(lcd,&piazza.table);

    BeginDrawing();
    drawConsole(l);
    DrawTexturePro(lcd.texture,(Rectangle){0,0,WIDTH,-HEIGHT},l.screen,(Vector2){0},0,WHITE);
    drawControls(l,keys);
    if (save.failed || save.unreadable) {
        DrawRectangle(l.screen.x,l.screen.y,l.screen.width,15,MAROON);
        DrawText(save.unreadable ? "Dati illeggibili: X per azzerare" : "Salvataggio non riuscito",l.screen.x+3,l.screen.y+2,10,WHITE);
    }
    EndDrawing();
#ifdef PLAY_MONITOR
    monitorFrame(GetTime());
#endif
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
#ifdef PLATFORM_WEB
    InitWindow(EM_ASM_INT(return window.innerWidth;),EM_ASM_INT(return window.innerHeight;),"PLAY");
#else
    InitWindow(500,780,"PLAY");
#endif
    loadGame(&save,&piazza,savePath);
    treeSprite = makeTree();
    lcd = LoadRenderTexture(WIDTH,HEIGHT);
    SetTextureFilter(lcd.texture,TEXTURE_FILTER_POINT);
#ifdef PLATFORM_WEB
    emscripten_set_main_loop(frame,0,1);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose()) frame();
    autosave(&save,&piazza,savePath,0,true);
    UnloadRenderTexture(treeSprite);
    UnloadRenderTexture(lcd);
    CloseWindow();
#endif
    return 0;
}
