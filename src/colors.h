#ifndef COLORS_H
#define COLORS_H

#include "raylib.h"

#define RGB(hex) CLITERAL(Color){(hex)>>16, ((hex)>>8)&255, (hex)&255, 255}
static const Color ink = RGB(0x302b46), ivory = RGB(0xfff6df), rim = RGB(0xb9a99f);

#endif
