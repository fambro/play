#include "ui.h"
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

static RenderTexture2D lcd;
static Table table = {.opponent = DOG};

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
    uint32_t seed = 0;
    if ((table.mode == SELECT_OPPONENT || table.mode == RESULT) && (keys & BUTTON_Z))
        seed = GetRandomValue(0,0x7ffffffe);
    updateTable(&table,keys,fminf(GetFrameTime(),0.05f),seed);
    drawTable(lcd,&table);

    BeginDrawing();
    drawConsole(l);
    DrawTexturePro(lcd.texture,(Rectangle){0,0,WIDTH,-HEIGHT},l.screen,(Vector2){0},0,WHITE);
    drawControls(l,keys);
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
