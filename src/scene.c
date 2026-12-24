#include "ui.h"
#include "colors.h"
#include <math.h>

static const Color dark = RGB(0x153f40), pine = RGB(0x427b57),
                   sage = RGB(0x97be65), light = RGB(0xe4ef99);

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

void drawGame(RenderTexture2D lcd, Player player)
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
