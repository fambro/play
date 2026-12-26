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
    bool stopped=t->fatherAt==g->tricks+1 || t->trumpAt==g->tricks+1;
    int winner=stopped ? g->leader : g->leader ^ beats(b,a,g->deck[0].suit);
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
    return a.suit!=trump && !beats(b,a,trump);
}

bool eliaChangeSuit(Table *t, int index)
{
    if (t->mode!=AT_TABLE || t->classic || t->opponent!=ELIA || t->eliaAt ||
        !canChange(&t->game,1,index) || !playCard(&t->game,1,index)) return false;
    t->eliaAt=t->game.tricks+1;
    return true;
}

// A trump can only be stopped when it cuts an off-trump lead.
static bool canStopTrump(const Table *t, int player)
{
    const Briscola *g=&t->game;
    return !t->classic && g->played==2 && g->leader==player &&
           g->table[0].suit!=g->deck[0].suit &&
           (changedThisTrick(t) || g->table[1].suit==g->deck[0].suit);
}

unsigned blockOptions(const Table *t)
{
    if (t->mode!=AT_TABLE || !(t->powers & NON_VALE) || t->blockedAt || t->trumpAt) return 0;
    unsigned options=canStopTrump(t,0) ? STOP_TRUMP : 0;
    if (previewTrick(t).bite && biteBonus(t,t->bites+1)>biteBonus(t,t->bites))
        options|=STOP_BITE;
    return options;
}

bool blockTrump(Table *t, int player)
{
    if (player==0) {
        if (!(blockOptions(t)&STOP_TRUMP)) return false;
        t->trumpAt=t->game.tricks+1;
    } else {
        if (player!=1 || t->mode!=AT_TABLE || t->opponent!=FATHER || t->fatherAt ||
            !canStopTrump(t,1)) return false;
        t->fatherAt=t->game.tricks+1;
    }
    return true;
}

unsigned usedPowers(const Table *t)
{
    if (t->mode==SELECT_OPPONENT) return 0;
    return (t->changedAt ? CHANGE_SUIT : 0) |
           (t->blockedAt || t->trumpAt ? NON_VALE : 0);
}

unsigned activePowers(const Table *t)
{
    if (t->mode!=AT_TABLE || t->classic) return 0;
    if ((t->powers & CHANGE_SUIT) && !t->changedAt && canChange(&t->game,0,t->selected))
        return CHANGE_SUIT;
    return blockOptions(t) ? NON_VALE : 0;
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
    if (!(blockOptions(t)&STOP_BITE)) return false;
    t->blockedAt=t->game.tricks+1;
    return true;
}

bool takeTrick(Table *t)
{
    Briscola *g=&t->game;
    if (g->played!=2) return false;
    Trick trick=previewTrick(t);
    if (!collectFor(g,trick.winner)) return false;
    t->bites+=trick.bite;
    return true;
}

void updateTable(Table *t, int keys, float dt, uint32_t seed)
{
    int press = keys & ~t->previous;
    t->previous = keys;
    t->time += dt;
    if (t->mode==CHOOSE_TRUMP || t->mode==CHOOSE_BITE) {
        TableMode choice=t->mode;
        if (press & BUTTON_X) t->mode=AT_TABLE;
        else if (press & BUTTON_Z) {
            t->mode=AT_TABLE;
            if (choice==CHOOSE_TRUMP) blockTrump(t,0);
            else blockBite(t);
        } else if (press & (LEFT|RIGHT|UP|DOWN))
            t->mode=choice==CHOOSE_TRUMP ? CHOOSE_BITE : CHOOSE_TRUMP;
        return;
    }
    if (t->mode==CHALLENGE) {
        if (press & BUTTON_X) t->mode=SELECT_OPPONENT;
        else if (press & BUTTON_Z) t->mode=AT_TABLE;
        return;
    }
    if (t->mode==ELIA_DEMO || t->mode==FATHER_DEMO || t->mode==THANKS || t->mode==UNLOCK || t->mode==RULES) {
        if (press & BUTTON_Z) {
            if (t->mode==ELIA_DEMO || t->mode==FATHER_DEMO) t->mode=AT_TABLE;
            else if (t->mode==THANKS) t->mode=UNLOCK;
            else if (t->mode==UNLOCK) t->mode=RULES;
            else t->mode=RESULT;
        }
        return;
    }
    // A hint stays visible until the player accepts or declines the move.
    if (press & (BUTTON_Z|BUTTON_C|BUTTON_N)) {
        unsigned power=activePowers(t);
        if ((press & BUTTON_Z) || (power==CHANGE_SUIT && (press & BUTTON_C)) ||
            (power==NON_VALE && (press & BUTTON_N))) t->hintsSeen|=power;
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
        t->bites=t->changedAt=t->blockedAt=t->eliaAt=t->fatherAt=t->trumpAt=0;
        t->mode = AT_TABLE;
        t->selected = 0;
        t->delay = .7f;
    } else if (press & BUTTON_X) {
        t->mode = CONFIRM_EXIT;
        return;
    } else if ((press & BUTTON_N) && blockOptions(t)) {
        unsigned options=blockOptions(t);
        if (options==STOP_TRUMP) blockTrump(t,0);
        else if (options==STOP_BITE) blockBite(t);
        else t->mode=CHOOSE_TRUMP;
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
        int change=-1;
        if (t->opponent==ELIA && !t->classic && !t->eliaAt && g->played==1) {
            for (int i=0;i<g->count[1];i++) {
                if (!canChange(g,1,i)) continue;
                // Elia saves the trick for a useful pot while cards remain to draw.
                int points=cardPoints(g->hand[1][i]);
                if (g->remaining && cardPoints(g->table[0])+points<4) continue;
                if (change<0 || points>cardPoints(g->hand[1][change])) change=i;
            }
        }
        if (change>=0 && eliaChangeSuit(t,change)) {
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
        if (blockTrump(t,1)) t->mode=FATHER_DEMO;
        t->delay = .85f;
    }
    tableSignals(t);
}
