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

static bool changedThisTrick(const Table *t)
{
    return t->changedAt==t->game.tricks+1 || t->eliaAt==t->game.tricks+1;
}

Trick previewTrick(const Table *t)
{
    const Briscola *g=&t->game;
    if (g->played!=2) return (Trick){.winner=-1};
    Card a=g->table[0], b=g->table[1];
    if (changedThisTrick(t)) b.suit=g->deck[0].suit;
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

static bool canChange(const Briscola *g, int player, int index)
{
    if (g->played!=1 || g->leader==player || index<0 || index>=g->count[player]) return false;
    Card a=g->table[0], b=g->hand[player][index];
    Suit trump=g->deck[0].suit;
    return a.suit!=trump && !beats(b,a,trump) && cardPoints(a)+cardPoints(b)>=10;
}

bool eliaChangeSuit(Table *t, int index)
{
    if (t->mode!=AT_TABLE || t->classic || t->opponent!=ELIA || t->eliaAt ||
        !canChange(&t->game,1,index) || !playCard(&t->game,1,index)) return false;
    t->eliaAt=t->game.tricks+1;
    return true;
}

unsigned activePowers(const Table *t)
{
    if (t->mode!=AT_TABLE || t->classic) return 0;
    if ((t->powers & CHANGE_SUIT) && !t->changedAt && canChange(&t->game,0,t->selected))
        return CHANGE_SUIT;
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
    Suit suit=changedThisTrick(t) ? g->deck[0].suit : g->table[1].suit;
    if (!collectWithSuit(g,suit)) return false;
    t->bites+=trick.bite;
    return true;
}

void updateTable(Table *t, int keys, float dt, uint32_t seed)
{
    int press = keys & ~t->previous;
    t->previous = keys;
    t->time += dt;
    if (t->mode==CHALLENGE) {
        if (press & BUTTON_X) t->mode=SELECT_OPPONENT;
        else if (press & BUTTON_Z) t->mode=AT_TABLE;
        return;
    }
    if (t->mode==ELIA_DEMO || t->mode==THANKS || t->mode==UNLOCK || t->mode==RULES) {
        if (press & BUTTON_Z) {
            if (t->mode==ELIA_DEMO) t->mode=AT_TABLE;
            else if (t->mode==THANKS) t->mode=UNLOCK;
            else if (t->mode==UNLOCK) t->mode=RULES;
            else t->mode=RESULT;
        }
        return;
    }
    // A hint stays visible until the player accepts or declines the move.
    if (press & (BUTTON_Z|BUTTON_C|BUTTON_O)) {
        unsigned power=activePowers(t);
        if ((press & BUTTON_Z) || (power==CHANGE_SUIT && (press & BUTTON_C)) ||
            (power==BLOCK_BITE && (press & BUTTON_O))) t->hintsSeen|=power;
    }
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
        t->bites=t->changedAt=t->blockedAt=t->eliaAt=0;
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
        int choice=chooseCard(g,t->opponent);
        if (t->opponent==ELIA && !t->classic && !t->eliaAt && g->played==1) {
            for (int i=0;i<g->count[1];i++) {
                if (canChange(g,1,i) && (!canChange(g,1,choice) ||
                    cardPoints(g->hand[1][i])>cardPoints(g->hand[1][choice]))) choice=i;
            }
        }
        if (eliaChangeSuit(t,choice)) {
            t->mode=ELIA_DEMO;
            t->time=0;
        } else playCard(g,1,choice);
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
