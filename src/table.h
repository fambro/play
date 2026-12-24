#ifndef TABLE_H
#define TABLE_H
#include "strategy.h"

typedef enum { SELECT_OPPONENT, AT_TABLE, CONFIRM_EXIT, RESULT } TableMode;
typedef struct {
    TableMode mode;
    Strategy opponent;
    Briscola game;
    int selected, previous;
    float delay, time;
    bool wag, scratch, growl;
} Table;

void tableSignals(Table *t);
Table startTable(Strategy opponent, uint32_t seed);
void updateTable(Table *t, int keys, float dt, uint32_t seed);
#endif
