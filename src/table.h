#ifndef TABLE_H
#define TABLE_H
#include "strategy.h"

typedef enum { SELECT_OPPONENT, AT_TABLE, CONFIRM_EXIT, RESULT, CHALLENGE, ELIA_DEMO, THANKS, UNLOCK, RULES } TableMode;
enum { CHANGE_SUIT=1<<ELIA, BLOCK_BITE=1<<FATHER, BOTH=CHANGE_SUIT|BLOCK_BITE,
       BITE_POINTS=14, MAX_BITES=3 };
typedef struct { int winner, points; bool bite; } Trick;
typedef struct {
    TableMode mode;
    Strategy opponent;
    Briscola game;
    int selected, previous;
    float delay, time;
    bool wag, scratch, growl;
    bool classic; // Preserve pre-ability games until the next deal.
    unsigned powers, hintsSeen;
    int bites, changedAt, blockedAt, eliaAt; // One-based trick numbers, zero if unused.
} Table;

Trick previewTrick(const Table *t);
unsigned activePowers(const Table *t);
int biteBonus(const Table *t, int bites);
int tableResult(const Table *t);
bool eliaChangeSuit(Table *t, int index);
bool changeSuit(Table *t);
bool blockBite(Table *t);
bool takeTrick(Table *t);
void tableSignals(Table *t);
Table startTable(Strategy opponent, uint32_t seed);
void updateTable(Table *t, int keys, float dt, uint32_t seed);
#endif
