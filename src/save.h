#ifndef SAVE_H
#define SAVE_H
#include "piazza.h"

enum { SAVE_SIZE=192 };
typedef struct {
    char last[SAVE_SIZE];
    float elapsed;
    bool failed, unreadable;
} Save;

void encodeGame(const Piazza *p, char data[SAVE_SIZE]);
bool decodeGame(Piazza *p, const char *data);
void loadGame(Save *save, Piazza *p, const char *path);
void autosave(Save *save, const Piazza *p, const char *path, float dt, bool force);
#endif
