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
static enum { TITLE, CONFIRM_NEW, PLAYING, OFF } mode = TITLE;
static bool available, resume;
static const char savePath[]="gblike.save";

#ifdef PLATFORM_WEB
// Pause only the tab that requested an update, after flushing its game.
EMSCRIPTEN_KEEPALIVE int prepareUpdate(int pause)
{
    if (!pause) {
        emscripten_resume_main_loop();
        return 1;
    }
    if (available) autosave(&save,&piazza,savePath,0,true);
    if (save.failed) return 0;
    emscripten_pause_main_loop();
    return 1;
}
#endif

static void advance(int keys, float dt)
{
    static int previous;
    int pressed=keys & ~previous;
    previous=keys;
    if (pressed & POWER) {
        if (mode==PLAYING) autosave(&save,&piazza,savePath,0,true);
        mode=mode==OFF ? TITLE : OFF;
        resume=available;
        return;
    }
    if (mode==OFF) return;
    if (mode==PLAYING) {
        uint32_t seed=keys & (BUTTON_X|BUTTON_Z) ? GetRandomValue(0,0x7ffffffe) : 0;
        updatePiazza(&piazza,keys,dt,seed);
        autosave(&save,&piazza,savePath,dt,false);
        return;
    }
    if (mode==CONFIRM_NEW) {
        if (pressed & BUTTON_X) {
            mode=TITLE;
            resume=available;
            return;
        }
    } else {
        if (available && (pressed & (UP|DOWN))) resume=!resume;
        if (!resume && (available || save.unreadable) && (pressed & BUTTON_Z)) {
            mode=CONFIRM_NEW;
            return;
        }
    }
    if (!(pressed & BUTTON_Z)) return;
    if (!resume) {
        piazza=newPiazza();
        save=(Save){0};
        autosave(&save,&piazza,savePath,0,true);
        available=true;
    }
    // Consume the menu confirmation before entering dialogue or a card game.
    piazza.previous=piazza.table.previous=keys;
    mode=PLAYING;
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
    advance(keys,fminf(GetFrameTime(),0.05f));
    if (mode==OFF) drawOff(lcd);
    else if (mode!=PLAYING) drawTitle(lcd,resume,available,mode==CONFIRM_NEW,save.unreadable);
    else if (piazza.table.mode == SELECT_OPPONENT) drawPiazza(lcd,treeSprite.texture,&piazza);
    else drawTable(lcd,&piazza.table);

    BeginDrawing();
    drawConsole(l,mode!=OFF);
    DrawTexturePro(lcd.texture,(Rectangle){0,0,WIDTH,-HEIGHT},l.screen,(Vector2){0},0,WHITE);
    unsigned owned=mode==PLAYING ? piazza.wins & BOTH : 0;
    if (piazza.table.mode==THANKS) owned &= ~(1u<<piazza.table.opponent);
    unsigned active=activePowers(&piazza.table) & owned;
    drawControls(l,keys,owned,active,active & ~piazza.table.hintsSeen);
    if (mode!=OFF && save.failed) {
        DrawRectangle(l.screen.x,l.screen.y,l.screen.width,15,MAROON);
        DrawText("Salvataggio non riuscito",l.screen.x+3,l.screen.y+2,10,WHITE);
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
    InitWindow(EM_ASM_INT(return window.innerWidth;),EM_ASM_INT(return window.innerHeight;),"La Partita: 2026");
#else
    InitWindow(500,780,"La Partita: 2026");
#endif
    loadGame(&save,&piazza,savePath);
    resume=available=save.last[0]!=0;
    treeSprite = makeTree();
    lcd = LoadRenderTexture(WIDTH,HEIGHT);
    SetTextureFilter(lcd.texture,TEXTURE_FILTER_POINT);
#ifdef PLATFORM_WEB
    EM_ASM(Module["gameReady"] = true;);
    emscripten_set_main_loop(frame,0,1);
#else
    SetTargetFPS(60);
    while (!WindowShouldClose()) frame();
    if (available) autosave(&save,&piazza,savePath,0,true);
    UnloadRenderTexture(treeSprite);
    UnloadRenderTexture(lcd);
    CloseWindow();
#endif
    return 0;
}
