#include "ui.h"
#include "dialogue.h"
#include "colors.h"
#include <math.h>
#include <stdlib.h>

static const Color shadow=RGB(0xb78b74), sand=RGB(0xe4c49b), cream=RGB(0xffe6af),
    tile=RGB(0xbd5540), roof=RGB(0x88393a), spruce=RGB(0x254945),
    leaf=RGB(0x468158), lime=RGB(0x94b94e), stone=RGB(0x756675),
    blue=RGB(0x337f9c), red=RGB(0xde4140);

static void box(int x,int y,int w,int h,Color c)
{
    DrawRectangle(x,y,w,h,c);
}

// Bake the overlapping leaves once so the whole silhouette fades evenly.
RenderTexture2D makeTree(void)
{
    RenderTexture2D sprite=LoadRenderTexture(34,40);
    BeginTextureMode(sprite);
    ClearBackground(BLANK);
    int x=17,y=40;
    box(x-3,y-17,6,17,roof);
    box(x-2,y-14,2,13,tile);
    for (int i=0; i<3; i++) {
        int a=x+(i==2 ? 0 : i*12-6), b=y-(i==2 ? 28 : 19);
        DrawCircle(a,b,10,spruce);
        DrawCircle(a,b-2,9,leaf);
        DrawCircle(a-2,b-6,5,lime);
        box(a+3,b-4,2,2,lime);
        box(a-5,b+2,3,2,spruce);
    }
    EndTextureMode();
    return sprite;
}

static void tree(Texture2D sprite, Spot base, int px, int py)
{
    Color tint=WHITE;
    int dx=abs(px-base.x), dy=base.y-py;
    if (dy>0 && dy<40 && dx<22) {
        // Fade only where the canopy or trunk overlaps the player.
        int clearance=dx-6;
        if (dy>28 && dy-28>clearance) clearance=dy-28;
        if (clearance<0) clearance=0;
        tint.a=110+145*clearance/16;
    }
    DrawTextureRec(sprite,(Rectangle){0,0,34,-40},(Vector2){base.x-17,base.y-40},tint);
}

static void windowAt(int x,int y)
{
    box(x-10,y,20,14,spruce);
    box(x-5,y,10,14,ink);
    box(x-4,y+1,8,11,blue);
    box(x-1,y,2,13,cream);
    box(x-4,y+5,9,1,cream);
    box(x-7,y+13,14,2,cream);
    for (int i=-8;i<=8;i+=16)
        for (int j=2;j<13;j+=3) box(x+i-1,y+j,3,1,leaf);
}

static void bar(void)
{
    int x=BAR_X, y=BAR_Y-66;
    box(x-42,y,84,66,RGB(0xf8dfb0));
    box(x-42,y,84,15,roof);
    for (int j=-42;j<42;j+=5) box(x+j,y+1,4,11,tile);
    box(x-42,y+15,84,2,shadow);
    for (int j=-1;j<=1;j++) windowAt(x+26*j,y+19);
    box(x-37,y+34,72,32,roof);
    box(x-36,y+35,70,12,spruce);
    DrawText("BAR GIGI",x-MeasureText("BAR GIGI",10)/2,y+36,10,cream);
    box(x-9,y+48,18,18,ink);
    box(x-7,y+52,5,13,blue);
    box(x-12,y+65,24,3,ivory);
    for (int j=-1;j<=1;j+=2) {
        box(x+j*22-9,y+50,18,12,spruce);
        box(x+j*22-8,y+53,16,7,blue);
        box(x+j*22,y+52,1,9,cream);
    }
    for (int i=0;i<15;i++) {
        int a=x-38+5*i;
        box(a,y+47,5,6,i%2 ? red : ivory);
        box(a+1,y+53,3,1,i%2 ? roof : sand);
    }
    for (int i=0;i<2;i++) {
        int a=x-40+i*78;
        box(a-4,y+58,8,9,roof);
        box(a-5,y+58,10,3,tile);
        DrawCircle(a,y+55,6,spruce);
        DrawCircle(a-1,y+53,5,leaf);
        box(a-3,y+51,3,2,lime);
    }
}

static void crossing(int x,int y,bool horizontal)
{
    for (int i=3;i<ROAD;i+=6) {
        if (horizontal) box(x+i,y-11,3,22,ivory);
        else box(x-11,y+i,22,3,ivory);
    }
}

static void roads(void)
{
    ClearBackground(RGB(0xbaa393));
    for (int y=0;y<MAP_H;y+=8)
        for (int x=0;x<MAP_W;x+=16) box(x,y,15,7,RGB(0xd8c6ae));

    Color asphalt=RGB(0x646477);
    for (int i=0;i<2;i++) {
        int x=i ? EAST : WEST-ROAD, y=i ? SOUTH : NORTH-ROAD;
        box(x,0,ROAD,MAP_H,asphalt);
        box(0,y,MAP_W,ROAD,asphalt);
    }
    for (int i=0;i<2;i++) {
        int x=i ? EAST : WEST-ROAD, y=i ? SOUTH : NORTH-ROAD;
        for (int j=0;j<MAP_H;j+=16) {
            if (j>=NORTH && j+8<=SOUTH && abs(j-MONUMENT_Y)>16)
                box(x+ROAD/2,j,1,8,RGB(0xb9b8bc));
            if (j>=WEST && j+8<=EAST && abs(j-MONUMENT_X)>16)
                box(j,y+ROAD/2,8,1,RGB(0xb9b8bc));
        }
        crossing(x,MONUMENT_Y,true);
        crossing(MONUMENT_X,y,false);
    }
}

// Warm gravel paths meet at a stone circle around the monument.
static void park(void)
{
    int x=MONUMENT_X,y=MONUMENT_Y;
    int w=EAST-WEST,h=SOUTH-NORTH;
    box(WEST,NORTH,w,h,stone);
    box(WEST+1,NORTH+1,w-2,h-3,cream);
    box(WEST+5,NORTH+5,w-10,h-11,RGB(0x87b957));
    for (int i=0;i<630;i++) {
        int a=WEST+8+(i*79)%(w-18), b=NORTH+8+(i*43+i*i/13)%(h-18);
        if (i%17==0) {
            box(a,b,3,2,i%2 ? ivory : RGB(0xffcd58));
            box(a+1,b+2,1,2,leaf);
        } else {
            box(a,b,3,1,i%3 ? lime : RGB(0x6da44d));
            box(a+1,b-1,1,1,RGB(0x6da44d));
        }
    }
    for (int pass=0;pass<2;pass++) {
        int r=pass ? 10 : 12;
        Color c=pass ? sand : cream;
        box(WEST,y-r,w,2*r,c);
        box(x-r,NORTH,2*r,h,c);
        for (int j=-h/2;j<h/2;j++)
            box(x+j*7/12-r,y+j,2*r,1,c);
        DrawEllipse(x,y,pass ? 45 : 48,pass ? 37 : 40,c);
    }
    for (int i=0;i<110;i++) {
        int a=(i*i+3*i)%17-8, b=(i*i/7+5*i)%17-8;
        box(x+b,NORTH+i*13%h,2,1,cream);
        box(WEST+i*27%w,y+a,2,1,cream);
    }
    DrawEllipse(x,y,34,25,shadow);
    DrawEllipse(x,y-1,33,24,cream);
    DrawEllipse(x,y-1,30,21,RGB(0xd6ac87));
}

static void sign(void)
{
    int x=EAST-48,y=MONUMENT_Y-30;
    box(x+12,y+6,3,14,roof);
    box(x,y,27,12,roof);
    for (int i=0;i<6;i++) box(x+27+i,y+i,1,12-2*i,roof);
    DrawText("BAR",x+3,y+1,10,ivory);
}

static void monument(bool behind)
{
    // Pale concrete arch and the folded, weathered steel above it.
    static const char *rows[] = {
        "                hk",
        "              khbk",
        "             bbbk  h",
        "             kbkhbbk",
        "             kbkbk",
        "             kbk  h",
        "             kbkhbk",
        "             kbkbk",
        "            bkbk hhb",
        "             kbkhbk",
        "             kbkbk",
        "             kbkhhhbb",
        "             kbkhbk  k",
        "             kbkbk",
        "             kbk           hbk",
        "             kbkhbb     hhbbkk",
        "             kbkbk hbbhhbk  bk",
        "             kbk   hbk  bk   k",
        "             kbk   hb  bk   kb",
        "             kbk  hbk   kb",
        "             kbk  hbk    k",
        "             kbk   bk  hhbbk",
        "             kbk   hbhhbkkbbbbb",
        "             kbk   hhbkhbkkkkkbb",
        "             kbk  hbk hb      kbb",
        "            hhbbbhbk hb        kb",
        "           hbkkkbhbk bk    k   kb",
        "          hbk    hbk bk    kb   k",
        "          hb     hb  bk    kb   k",
        "          bk     hb  kb   hbk   k",
        "          bk     hb  kb  hbk    k",
        "          bk   hbhb  kb  bk     k",
        "         hb   hbk b  kb hbk     k",
        "        hhb  hbk  b  kb bkk     k",
        "        bbbbbbbbbbbbbbbbbbbbb   k",
        "        kkkkkkkkhbkkkhbkkkkkk   k",
        "          swwwwwhbwwshbmmms",
        "         swwwwwwwwwwsmmmmmmss",
        "        swwwwwwwwwwsmmmmmgggss",
        "       swwwwwwwwwwwsmmmggggggs",
        "       swwwwwwwwwwmsmmgggggggss",
        "      swwwwwwwwwwwmsggggggggggs",
        "      swwwwwwwwwwwmsggggggggggms",
        "     swwwwwwwwwwwwms gggggggggms",
        "     swwwwwwwwwwwwms  ggggggggmmg",
        "    swwwwwwwwwwwwwms  ggggggggmmg",
        "    swwwwwwwwwwwwwms   gggggggmmmg",
        "   swwwwwwwwwwwwwwms   gggggggmmmg",
        "   swwwwwwwwwwwwwwms    ggggggmmmmg",
        "   swwwwwwwwwwwwwwms    ggggggmmmmg",
        "  swwwwwwwwwwwwwwwms     gggggmmmmmg",
        "  swwwwwwwwwwwwwwwms     gggggmmmmmg",
        "  swwwwwwwwwwwwwwwms      ggggmmmmmmg",
        " swwwwwwwwwwwwwwwwms      ggggmmmmmmg",
        " swwwwwwwwwwwwwwwwms       gggmmmmmmmg",
        " swwwwwwwwwwwwwwwwms       sssssssssss",
        "swwwwwwwwwwwwwwwwwms",
        "ssssssssssssssssssss"
    };
    const Color colors[128] = {
        ['k']=RGB(0x432936), ['b']=RGB(0x975039), ['h']=RGB(0xe38e5d),
        ['s']=RGB(0x746570), ['w']=RGB(0xfffcf0), ['m']=RGB(0xdad7cf), ['g']=RGB(0xa6a6b0)
    };
    int x=MONUMENT_X, y=MONUMENT_Y;
    DrawEllipse(x+2,y+2,24,9,shadow);
    DrawEllipse(x,y,23,9,stone);
    DrawEllipse(x,y-2,23,9,RGB(0xc9bdb2));
    DrawEllipse(x+2,y-1,18,5,RGB(0x95868a));
    int height=sizeof rows/sizeof rows[0];
    for (int j=0;j<height;j++) {
        const char *row=rows[j];
        for (int i=0;row[i];i++) {
            if (row[i]==' ') continue;
            Color c=colors[(int)row[i]];
            if (behind) c.a=125;
            DrawPixel(x-21+i,y+7-height+j,c);
        }
    }
}

void drawActor(int x,int y,int who,int face,int step)
{
    DrawEllipse(x,y,7,2,shadow);
    if (who==DOG && face==RIGHT) {
        // Side view during the chase. Front and back paws stretch apart.
        int reach=step ? 2 : 0;
        box(x-6-reach,y-4,3,4,ivory);
        box(x+3+reach,y-4,3,4,ivory);
        y-=step;
        box(x-10,y-10+step,2,5,tile);
        box(x-9,y-7,4,2,tile);
        box(x-7,y-8,14,6,roof);
        box(x-6,y-8,12,5,RGB(0xe59244));
        box(x+1,y-9,3,6,red);
        box(x+2,y-14,8,8,RGB(0xf19b48));
        box(x+1,y-14,4,6,ink);
        box(x+7,y-12,1,2,ink);
        box(x+7,y-10,6,4,ivory);
        box(x+11,y-11,3,2,ink);
        return;
    }
    if (who==DOG) {
        box(x+5,y-6,4,2,tile);
        box(x+8,y-9+step,2,4,tile);
        box(x-5,y-8,11,8,roof);
        box(x-4,y-8,9,7,RGB(0xe59244));
        box(x-4,y-2,3,2,ivory);
        box(x+2,y-2,3,2,ivory);
        box(x-4,y-6,9,2,red);
        box(x-7,y-14,15,6,ink);
        box(x-5,y-14,11,8,RGB(0xf19b48));
        box(x-1,y-14,3,6,ivory);
        box(x-3,y-10,7,4,ivory);
        box(x-3,y-11,1,2,ink);
        box(x+3,y-11,1,2,ink);
        box(x-1,y-9,3,2,ink);
        return;
    }
    Color shirt=who==ELIA ? blue : who==FATHER ? ivory : RGB(0x238982);
    Color hair=who==ELIA ? red : who==FATHER ? stone : ink;
    Color skin=RGB(0xffb77e);
    box(x-4,y-5,3,5-step,ink);
    box(x+2,y-5,3,5-(step<0),ink);
    y-=step!=0;
    box(x-5,y-10,11,7,ink);
    box(x-4,y-10,9,6,shirt);
    box(x-6,y-8,2,4,skin);
    box(x+5,y-8,2,4,skin);
    if (who<0) {
        box(x-3,y-10,2,5,cream);
        box(x+2,y-10,2,5,cream);
        if (face==UP) box(x-3,y-9,7,5,tile);
    }
    box(x-6,y-17,13,8,ink);
    box(x-5,y-18,11,9,hair);
    box(x-3,y-19,7,2,hair);
    if (face!=UP) {
        int a=x+(face==LEFT ? -2 : face==RIGHT ? 2 : 0);
        box(a-4,y-15,9,6,skin);
        box(a-3,y-14,2,2,ink);
        box(a+2,y-14,2,2,ink);
        if (who==FATHER) box(a-3,y-11,7,2,ink);
    }
    if (who==ELIA) box(x-6,y-16,14,2,red);
    if (who<0) box(x-3,y-18,4,1,stone);
}

static void bike(void)
{
    int x=bicycle.x, y=bicycle.y;
    for (int i=-1;i<=1;i+=2) {
        DrawCircle(x+i*8,y-5,6,ink);
        DrawCircle(x+i*8,y-5,5,ivory);
        DrawCircle(x+i*8,y-5,4,stone);
        DrawLine(x+i*8,y-5,x+i*5,y-12,red);
        DrawLine(x+i*5,y-12,x,y-5,red);
    }
    box(x-8,y-5,9,2,red);
    box(x-5,y-12,11,2,red);
    box(x-8,y-14,6,2,ink);
    box(x+4,y-16,2,6,ink);
    box(x+3,y-17,6,2,ink);
    box(x+4,y-19,3,3,RGB(0xffcd58));
}

void drawBag(int x,int y)
{
    DrawRectangleLines(x-2,y-11,6,6,ink);
    box(x-5,y-8,12,9,ink);
    box(x-4,y-7,10,7,RGB(0xffcd58));
    box(x+3,y-7,3,7,tile);
    box(x-2,y-5,3,3,red);
}

static void ending(const Piazza *p)
{
    ClearBackground(ink);
    DrawText("BAR GIGI",80-MeasureText("BAR GIGI",10)/2,13,10,cream);
    box(43,54,74,25,roof);
    box(43,52,74,21,leaf);
    for (int i=0;i<5;i++) {
        int x=51+i*14;
        drawActor(x,51,i%2,DOWN,0);
        box(x-3,56,6,8,ivory);
        box(x-2,57,4,6,red);
    }
    if (p->page>=7 || p->stage==FINISHED)
        drawActor(80,85,DOG,DOWN,(int)(p->time*5)%2);
    if (p->stage==FINISHED) {
        DrawText("FINE",80-MeasureText("FINE",20)/2,92,20,cream);
        DrawText("Z Rivedi",80-MeasureText("Z Rivedi",10)/2,122,10,ivory);
    }
}

void drawSquare(Texture2D treeSprite,const Piazza *p,Spot dog)
{
    BeginMode2D((Camera2D){.target={p->cameraX,p->cameraY},.zoom=1});
    roads();
    park();
    bar();
    for (int i=0;i<TREE_COUNT;i++)
        DrawEllipse(trees[i].x,trees[i].y,13,4,RGB(0x608c48));

    // Draw back to front by ground contact, with the player last on ties.
    int px=roundf(p->x), py=roundf(p->y);
    int stride[]={0,1,0,-1};
    for (int y=p->cameraY;y<p->cameraY+HEIGHT+52;y++) {
        for (int i=0;i<TREE_COUNT;i++)
            if (trees[i].y==y) tree(treeSprite,trees[i],px,py);
        if (y==MONUMENT_Y-10) sign();
        if (y==bicycle.y) bike();
        if (y==MONUMENT_Y) monument(py<y && abs(px-MONUMENT_X)<25);
        for (int i=0;i<DOG;i++)
            if (people[i].y==y) drawActor(people[i].x,y,i,DOWN,0);
        if (y==dog.y) {
            int x=dog.x;
            bool running=p->stage==INTRO && x<people[DOG].x;
            drawActor(x,y,DOG,running ? RIGHT : DOWN,(int)(p->time*(running ? 14 : 5))%2);
            if (running) drawBag(x+11,y+2-(int)(p->time*14)%2);
            else if (p->stage<READY) drawBag(x,y+3);
            else if (bagAvailable(p)) drawBag(x-13,y);
            else if (p->stage==READY) {
                box(x-6,y,13,3,ink);
                box(x-5,y,11,2,RGB(0xffcd58));
            }
            if (p->stage==FIRST_RING) DrawText("?",x+6,y-25,10,ink);
        }
        if (py==y) {
            drawActor(px,py,-1,p->facing,stride[(int)(p->walk*10)%4]);
            if (p->stage==CARRYING) drawBag(px+8,py);
        }
    }
    EndMode2D();
}

void drawPiazza(RenderTexture2D lcd,Texture2D treeSprite,const Piazza *p)
{
    BeginTextureMode(lcd);
    if (p->stage==INTRO) {
        drawIntro(treeSprite,p);
        EndTextureMode();
        return;
    }
    drawSquare(treeSprite,p,people[DOG]);
    if (p->stage>=ENDING) ending(p);
    if (p->page) {
        const Line *line=storyLine(p,p->page);
        int y=p->stage!=ENDING && p->y-p->cameraY>88 ? 3 : 99;
        box(3,y,154,42,ink);
        DrawRectangleLines(4,y+1,152,40,cream);
        DrawText(line->speaker,9,y+4,10,cream);
        const char *next=storyLine(p,p->page+1) ? "Z >" : "Z Fine";
        if (p->nearby==BIKE && p->stage==FIRST_RING) next="Z Drin";
        DrawText(next,78,y+4,10,cream);
        DrawText("X Esci",119,y+4,10,cream);
        DrawText(line->first,9,y+17,10,ivory);
        DrawText(line->second,9,y+28,10,ivory);
    } else if (p->stage!=FINISHED && p->nearby>=0) {
        const char *names[]={"Elia","Padre","Cane","Bicicletta","Bar Gigi"};
        const char *hint="Z Parla    X Sfida";
        if (p->nearby==BIKE) hint="Z Suona il campanello";
        if (p->nearby==BAR) hint="Z Entra";
        if (p->nearby==DOG && p->stage<READY) hint="Z Parla";
        if (p->nearby==DOG && bagAvailable(p)) hint="Z Prendi il sacchetto";
        int y=p->y-p->cameraY>100 ? 3 : 115;
        box(5,y,150,26,ink);
        DrawRectangleLines(6,y+1,148,24,cream);
        DrawText(names[p->nearby],11,y+3,10,cream);
        DrawText(hint,11,y+13,10,ivory);
    }
    EndTextureMode();
}
