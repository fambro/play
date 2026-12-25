#include "../src/game.h"
#include "../src/table.h"
#include <assert.h>
#include <stdio.h>

static void tap(Table *t, int key)
{
    updateTable(t,key,0,42);
    updateTable(t,0,0,42);
}

static void match(Strategy opponent)
{
    Table t = {.opponent=opponent};
    Briscola *g = &t.game;
    tap(&t,RIGHT);
    tap(&t,LEFT);
    assert(t.opponent == opponent);
    tap(&t,BUTTON_Z);
    assert(t.mode == AT_TABLE);
    int starter = g->starter;
    tap(&t,BUTTON_X);
    updateTable(&t,0,1,0);
    assert(t.mode == CONFIRM_EXIT && !g->played);
    tap(&t,BUTTON_X);
    for (int i=0; i<20; i++) {
        assert(t.mode == AT_TABLE);
        updateTable(&t,0,1,0);
        assert(g->played == g->leader);
        tap(&t,LEFT);
        assert(t.selected == g->count[0]-1);
        updateTable(&t,BUTTON_Z,0,0);
        updateTable(&t,BUTTON_Z,1,0);
        updateTable(&t,BUTTON_Z,1,0);
        assert(g->played == 2 && g->tricks == i);
        updateTable(&t,0,0,0);
        tap(&t,BUTTON_Z);
        assert(g->tricks == i+1);
    }
    assert(t.mode == RESULT && g->score[0]+g->score[1] == 120);
    Table finished = t;
    tap(&finished,BUTTON_X);
    assert(finished.mode == SELECT_OPPONENT);
    tap(&t,BUTTON_Z);
    assert(t.mode == AT_TABLE && !g->tricks && g->starter != starter);
    tap(&t,BUTTON_X);
    tap(&t,BUTTON_Z);
    assert(t.mode == SELECT_OPPONENT);
}

int main(void)
{
    match(ELIA);
    match(FATHER);
    match(DOG);
    Table t = {.mode=AT_TABLE,.opponent=DOG};
    t.game = newBriscola(1);
    t.game.leader = 0;
    t.game.deck[0].suit = COPPE;
    t.game.hand[0][0] = (Card){SPADE,TWO};
    t.game.hand[1][0] = (Card){COPPE,ACE};
    tap(&t,BUTTON_Z);
    assert(t.wag && t.scratch && t.growl);
    puts("OK: opponent selection, 3 matches, held buttons, dog signals, rematch and exit");
}
