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

Trick previewTrick(const Table *t)
{
    const Briscola *g=&t->game;
    if (g->played!=2) return (Trick){.winner=-1};
    Card a=g->table[0], b=g->table[1];
    if (t->changedAt==g->tricks+1) b.suit=g->deck[0].suit;
    int winner=g->leader ^ beats(b,a,g->deck[0].suit);
    int points=cardPoints(a)+cardPoints(b);
    return (Trick){winner,points,!t->classic && t->opponent==DOG &&
                    winner==1 && points>=4 && t->bites<MAX_BITES};
}

int biteBonus(const Table *t,int bites)
{
    int shields=(t->blockedAt && t->blockedAt<=t->game.tricks) +
                (t->powers==BOTH && t->changedAt!=0);
    return bites>shields ? BITE_POINTS*(bites-shields) : 0;
}

int tableResult(const Table *t)
{
    const Briscola *g=&t->game;
    if (g->tricks<20) return BRISCOLA_PLAYING;
    int diff=g->score[0]-g->score[1]-biteBonus(t,t->bites);
    return diff==0 ? BRISCOLA_DRAW : diff<0;
}

unsigned activePowers(const Table *t)
{
    const Briscola *g=&t->game;
    if (t->mode!=AT_TABLE || t->classic) return 0;
    if ((t->powers & CHANGE_SUIT) && !t->changedAt && g->played==1 &&
        g->leader==1 && t->selected>=0 && t->selected<g->count[0]) {
        Card a=g->table[0], b=g->hand[0][t->selected];
        Suit trump=g->deck[0].suit;
        if (a.suit!=trump && !beats(b,a,trump) && cardPoints(a)+cardPoints(b)>=10)
            return CHANGE_SUIT;
    }
    if ((t->powers & BLOCK_BITE) && !t->blockedAt && previewTrick(t).bite &&
        biteBonus(t,t->bites+1)>biteBonus(t,t->bites)) return BLOCK_BITE;
    return 0;
}

bool changeSuit(Table *t)
{
    if (!(activePowers(t)&CHANGE_SUIT)) return false;
    if (!playCard(&t->game,0,t->selected)) return false;
    t->changedAt=t->game.tricks+1;
    return true;
}

bool blockBite(Table *t)
{
    if (!(activePowers(t)&BLOCK_BITE)) return false;
    t->blockedAt=t->game.tricks+1;
    return true;
}

bool takeTrick(Table *t)
{
    Briscola *g=&t->game;
    if (g->played!=2) return false;
    Trick trick=previewTrick(t);
    Suit suit=t->changedAt==g->tricks+1 ? g->deck[0].suit : g->table[1].suit;
    if (!collectWithSuit(g,suit)) return false;
    t->bites+=trick.bite;
    return true;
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
        t->classic=false;
        t->bites=t->changedAt=t->blockedAt=0;
        t->mode = AT_TABLE;
        t->selected = 0;
        t->delay = .7f;
    } else if (press & BUTTON_X) {
        t->mode = CONFIRM_EXIT;
        return;
    } else if ((press & BUTTON_O) && blockBite(t)) {
        return;
    } else if (g->played == 2) {
        if (!(press & BUTTON_Z)) return;
        takeTrick(t);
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
        if (!(press & BUTTON_C) || !changeSuit(t)) {
            if (!(press & BUTTON_Z)) return;
            playCard(g,0,t->selected);
        }
        t->delay = .85f;
    }
    tableSignals(t);
}
