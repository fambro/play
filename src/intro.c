#include "ui.h"
#include "colors.h"
#include <math.h>

static const Color gold=RGB(0xffcd58), brick=RGB(0xb74839), wood=RGB(0x753e3a),
    pine=RGB(0x254945), leaf=RGB(0x468158), cream=RGB(0xffe6af), night=RGB(0x373969);

static int travel(float t,float start,float end,int from,int to)
{
    float u=fminf(1,fmaxf(0,(t-start)/(end-start)));
    return roundf(from+(to-from)*u);
}

static void window(int x,int y)
{
    DrawRectangle(x-2,y-2,17,17,wood);
    DrawRectangle(x,y,13,13,night);
    DrawRectangle(x+6,y,1,13,cream);
    DrawRectangle(x,y+6,13,1,cream);
    DrawPixel(x+3,y+3,ivory);
    DrawPixel(x+10,y+1,ivory);
    DrawRectangle(x-3,y+13,19,2,cream);
}

static void room(void)
{
    ClearBackground(RGB(0xf4c990));
    for (int x=0;x<80;x+=6) DrawRectangle(x,0,2,26,RGB(0xebaf78));
    DrawRectangle(0,23,80,5,wood);
    for (int y=28;y<72;y+=5) {
        DrawRectangle(0,y,80,5,RGB(0xbc714e));
        for (int x=-(y%4)*5;x<80;x+=20)
            DrawRectangle(x,y,19,4,RGB(0xd8925b));
    }
    // Fringed rug, sofa, bookcase and a window at dusk.
    for (int y=38;y<59;y+=2) DrawRectangle(11,y,56,1,cream);
    DrawRectangle(14,36,50,24,brick);
    DrawRectangleLines(16,38,46,20,gold);
    DrawRectangleLines(18,40,42,16,RGB(0xd56541));
    window(38,5);
    DrawRectangle(34,2,3,18,brick);
    DrawRectangle(52,2,3,18,brick);
    DrawRectangle(3,14,25,17,pine);
    DrawRectangle(4,15,23,12,leaf);
    for (int x=6;x<25;x+=10) DrawRectangle(x,22,9,5,RGB(0x86b579));
    DrawRectangle(7,18,6,5,gold);
    DrawRectangle(60,4,16,26,wood);
    for (int y=6;y<26;y+=8) {
        DrawRectangle(61,y,14,7,ink);
        Color books[]={brick,gold,leaf,cream};
        for (int j=0;j<4;j++) DrawRectangle(62+j*3,y+j%2+1,2,6-j%2,books[(j+y/8)%4]);
    }
    DrawCircle(15,7,6,wood);
    DrawCircle(15,7,5,ivory);
    DrawRectangle(15,3,1,5,ink);
    DrawRectangle(12,7,4,1,ink);
    DrawRectangle(74,31,6,27,wood);
    DrawRectangle(75,33,5,23,night);
    DrawRectangle(70,54,10,3,gold);
}

static void caption(int y, const char *first, const char *second)
{
    DrawRectangle(3,y,154,26,ink);
    DrawText(first,8,y+2,10,cream);
    DrawText(second,8,y+13,10,cream);
}

static void home(float elapsed)
{
    // Let the player read the first thought before packing the game.
    float t=fmaxf(0,elapsed-3.0f);
    BeginMode2D((Camera2D){.zoom=2});
    room();
    int step=(int)(t*14)%2;
    int px=travel(t,1.3f,2.4f,34,52)+travel(t,4.55f,5.95f,0,42);
    int py=travel(t,1.3f,2.4f,43,32)+travel(t,4.55f,5.05f,0,15);
    bool walking=(t>1.3f && t<2.4f) || t>4.55f;
    drawActor(px,py,-1,t<1.3f || t>4.55f ? RIGHT : t<3.35f ? UP : LEFT,walking ? step : 0);

    // Pack the red game box, then let the dog take the handle.
    if (t<3.35f) {
        int y=travel(t,.65f,1.25f,34,45);
        if (t<1.3f) DrawRectangle(38,35,2,y-32,RGB(0xffb77e));
        DrawRectangle(38,y,15,8,wood);
        DrawRectangle(38,y,15,6,brick);
        DrawRectangle(40,y+1,11,4,ivory);
        DrawRectangle(42,y+2,2,3,brick);
        DrawRectangle(46,y+2,2,3,night);
        drawBag(45,50);
    }
    int dog=travel(t,2.05f,3.15f,8,34)+travel(t,3.9f,5.35f,0,65);
    bool run=(t>2.05f && t<3.15f) || t>3.9f;
    drawActor(dog,48,DOG,t<1.7f ? DOWN : RIGHT,run ? step : 0);
    if (t>=3.35f) drawBag(dog+11,50-(run ? step : 0));
    if (t>3.4f && t<4.55f) {
        DrawRectangle(px-4,1,9,10,ivory);
        DrawRectangle(px-1,2,2,5,brick);
        DrawRectangle(px-1,8,2,2,brick);
    }
    EndMode2D();
    if (elapsed<3.0f)
        caption(3,"Mi aspettano tra cinque","minuti al bar da Gigi.");
    else if (t<3.35f)
        caption(3,"Devo portare il gioco","da tavolo per la partita.");
    else
        caption(115,"Hei da dove viene","questo cane?");
}

static void street(float t)
{
    int scroll=roundf(t*75);
    ClearBackground(night);
    DrawCircle(127,16,8,cream);
    DrawCircle(124,14,7,night);
    for (int i=0;i<32;i++) DrawPixel((i*71+320-scroll/8)%160,i*17%32,ivory);
    for (int i=0;i<8;i++) {
        int x=i*64-scroll, y=38+(i%3)*6;
        DrawRectangle(x,y,64,90-y,i%2 ? RGB(0xc87859) : RGB(0xe1aa71));
        for (int j=0;j<6;j++) DrawRectangle(x+j*2,y-j*2,64-j*4,2,j%2 ? brick : wood);
        DrawRectangle(x+24,65,16,25,wood);
        DrawRectangle(x+26,67,12,23,ink);
        DrawRectangle(x+34,78,2,2,gold);
        window(x+6,y+8);
        window(x+45,y+8);
    }
    DrawRectangle(0,90,160,29,RGB(0xd8c6ae));
    for (int i=0;i<14;i++) DrawRectangle(i*16-scroll%16,90,1,29,RGB(0xb78b74));
    DrawRectangle(0,119,160,25,RGB(0x756675));
    for (int i=0;i<6;i++) DrawRectangle(i*32-scroll%32,131,18,2,cream);
    int x=travel(t,0,3.5f,79,123), step=(int)(t*14)%2;
    for (int i=0;i<3;i++) {
        int age=((int)(t*60)+i*5)%15;
        DrawRectangle(x-10-age,101-age/4,4-age/4,1,ivory);
    }
    drawActor(x,102,DOG,RIGHT,step);
    drawBag(x+11,104-step);
    drawActor(travel(t,0,3.5f,8,68),109,-1,RIGHT,step ? 1 : -1);
    for (int i=0;i<4;i++) {
        int lamp=18+i*112-scroll;
        DrawRectangle(lamp,76,3,40,pine);
        DrawRectangle(lamp-4,65,11,13,ink);
        DrawRectangle(lamp-2,67,7,8,gold);
        DrawRectangle(lamp,68,3,6,ivory);
        DrawRectangle(lamp-2,113,7,4,pine);
    }
}

// Enter at the zebra crossing, then turn south between Elia and the monument.
static int pathY(int x)
{
    return travel(x,107,130,MONUMENT_Y,MONUMENT_Y+33);
}

static void arrival(Texture2D trees,const Piazza *p)
{
    // Only the camera copy moves. The last frame meets the real spawn point.
    Piazza shot=*p;
    float t=p->time;
    shot.cameraX=travel(t,.7f,3.45f,0,p->cameraX);
    shot.cameraY=travel(t,1,3.65f,124,p->cameraY);
    shot.x=travel(t,0,3.55f,7,p->x);
    shot.y=pathY(shot.x);
    shot.facing=t>=3.55f ? p->facing : shot.x>107 && shot.x<130 ? DOWN : RIGHT;
    shot.walk=t<3.55f ? t*1.6f : 0;
    int x=travel(t,0,2.85f,57,people[DOG].x);
    Spot dog={x, x<150 ? pathY(x) : travel(x,150,people[DOG].x,MONUMENT_Y+33,people[DOG].y)};
    drawSquare(trees,&shot,dog);
    if (t>=3.55f)
        caption(3,"Dannazione ho poco tempo","devo recuperare il gioco!");
}

void drawIntro(Texture2D trees,const Piazza *p)
{
    if (p->page==HOME_SHOT) home(p->time);
    else if (p->page==STREET_SHOT) street(p->time);
    else arrival(trees,p);
}
