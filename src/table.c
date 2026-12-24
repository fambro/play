#include "table.h"
#include "game.h"

void tableSignals(Table *t)
{
    Briscola *g = &t->game;
    t->wag = t->scratch = t->growl = false;
    if (t->opponent != DOG) return;
    Suit trump = g->deck[0].suit;
    for (int i=0; i<g->count[1]; i++) {
        Card c = g->hand[1][i];
        if (c.suit == trump) t->wag = true;
        if (cardPoints(c) >= 10) t->scratch = true;
        if (g->played == 1 && g->leader == 0 && beats(c,g->table[0],trump))
            t->growl = true;
    }
}

Table startTable(Strategy opponent, uint32_t seed)
{
    Table t = {.mode=AT_TABLE, .opponent=opponent, .game=newBriscola(seed), .delay=.7f};
    tableSignals(&t);
    return t;
}

void updateTable(Table *t, int keys, float dt, uint32_t seed)
{
    int press = keys & ~t->previous;
    t->previous = keys;
    t->time += dt;
    int step = !!(press & (RIGHT|DOWN)) - !!(press & (LEFT|UP));
    Briscola *g = &t->game;
    if (t->mode == CONFIRM_EXIT) {
        if (press & BUTTON_X) t->mode = AT_TABLE;
        else if (press & BUTTON_Z) t->mode = SELECT_OPPONENT;
        return;
    }
    if (t->mode == SELECT_OPPONENT || t->mode == RESULT) {
        if (t->mode == SELECT_OPPONENT)
            t->opponent = ((int)t->opponent + step + 3)%3;
        else if (press & BUTTON_X) {
            t->mode = SELECT_OPPONENT;
            return;
        }
        if (!(press & BUTTON_Z)) return;
        if (t->mode == SELECT_OPPONENT) {
            *t = startTable(t->opponent,seed);
            t->previous = keys;
            return;
        }
        briscolaRematch(g,seed);
        t->mode = AT_TABLE;
        t->selected = 0;
        t->delay = .7f;
    } else if (press & BUTTON_X) {
        t->mode = CONFIRM_EXIT;
        return;
    } else if (g->played == 2) {
        if (!(press & BUTTON_Z)) return;
        collectTrick(g);
        if (briscolaResult(g) != BRISCOLA_PLAYING) t->mode = RESULT;
        t->selected = 0;
        t->delay = .7f;
    } else if ((g->leader ^ g->played) == 1) {
        t->delay -= dt;
        if (t->delay > 0) return;
        playCard(g,1,chooseCard(g,t->opponent));
    } else {
        int n = g->count[0];
        t->selected = (t->selected+step+n)%n;
        if (!(press & BUTTON_Z)) return;
        playCard(g,0,t->selected);
        t->delay = .85f;
    }
    tableSignals(t);
}
