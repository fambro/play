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
        if (t.mode==FATHER_DEMO) {
            assert(t.fatherAt==i+1 && previewTrick(&t).winner==1);
            updateTable(&t,0,0,0);
            tap(&t,BUTTON_Z);
        }
        if (t.mode==ELIA_DEMO) {
            assert(t.eliaAt==i+1 && previewTrick(&t).winner==1);
            updateTable(&t,0,0,0);
            tap(&t,BUTTON_Z);
            assert(t.mode==AT_TABLE && g->played==2);
        }
        updateTable(&t,0,0,0);
        tap(&t,BUTTON_Z);
        assert(g->tricks == i+1);
    }
    assert(t.mode == RESULT && g->score[0]+g->score[1] == 120);
    Table finished = t;
    tap(&finished,BUTTON_X);
    assert(finished.mode == SELECT_OPPONENT);
    tap(&t,BUTTON_Z);
    assert(!t.eliaAt && !t.fatherAt);
    assert(t.mode == AT_TABLE && !g->tricks && g->starter != starter);
    tap(&t,BUTTON_X);
    tap(&t,BUTTON_Z);
    assert(t.mode == SELECT_OPPONENT);
}

static void elia(void)
{
    Table t=startTable(ELIA,42);
    Briscola *g=&t.game;
    g->leader=0;
    g->deck[0].suit=DENARI;
    g->hand[0][0]=(Card){COPPE,THREE};
    g->hand[1][0]=(Card){DENARI,ACE};
    g->hand[1][1]=(Card){SPADE,TWO};
    g->hand[1][2]=(Card){DENARI,FOUR};
    tap(&t,BUTTON_Z);
    updateTable(&t,0,1,0);
    assert(!usedPowers(&t));
    assert(t.mode==ELIA_DEMO && t.eliaAt==1 && !t.changedAt);
    assert(g->table[1].suit==SPADE && previewTrick(&t).winner==1);
    tap(&t,BUTTON_X);
    assert(t.mode==ELIA_DEMO);
    tap(&t,BUTTON_Z);
    tap(&t,BUTTON_Z);
    assert(g->score[1]==10 && g->taken[SPADE][TWO]);
    g->leader=0;
    g->hand[0][0]=(Card){COPPE,ACE};
    g->hand[1][0]=(Card){SPADE,THREE};
    tap(&t,BUTTON_Z);
    assert(!eliaChangeSuit(&t,0));
    updateTable(&t,0,1,0);
    assert(t.mode==AT_TABLE && previewTrick(&t).winner==0);
}

static Table reply(Strategy npc, int leader, Card lead, Card response)
{
    Table t=startTable(npc,42);
    t.powers=BOTH;
    t.game.leader=leader;
    t.game.deck[0].suit=DENARI;
    t.game.hand[leader][0]=lead;
    t.game.hand[1-leader][0]=response;
    assert(playCard(&t.game,leader,0));
    return t;
}

static void zeroPointChange(void)
{
    Card lead={COPPE,FOUR}, replyCard={SPADE,TWO};
    Table t=reply(DOG,1,lead,replyCard);
    assert(activePowers(&t)==CHANGE_SUIT);
    tap(&t,BUTTON_C);
    assert(t.changedAt==1 && !t.fatherAt && previewTrick(&t).winner==0);
    tap(&t,BUTTON_Z);
    assert(t.game.leader==0 && t.game.score[0]==0 && t.game.taken[SPADE][TWO]);
    t.game.leader=1;
    t.game.hand[1][0]=(Card){COPPE,ACE};
    t.game.hand[0][0]=(Card){SPADE,FOUR};
    assert(playCard(&t.game,1,0) && !changeSuit(&t));

    t=reply(ELIA,0,lead,replyCard);
    assert(eliaChangeSuit(&t,0) && previewTrick(&t).winner==1);
    t=reply(FATHER,1,(Card){DENARI,TWO},replyCard);
    assert(!activePowers(&t));
    t=reply(FATHER,1,lead,(Card){COPPE,FIVE});
    assert(!activePowers(&t));
}

static void nonVale(void)
{
    Card ace={COPPE,ACE}, low={DENARI,TWO}, blank={SPADE,TWO};
    Table t=reply(FATHER,1,ace,blank);
    tap(&t,BUTTON_C);
    assert(usedPowers(&t)==CHANGE_SUIT);
    assert(t.mode==FATHER_DEMO && t.changedAt==1 && t.fatherAt==1);
    tap(&t,BUTTON_Z);
    assert(previewTrick(&t).winner==1);
    tap(&t,BUTTON_Z);
    assert(t.game.score[1]==11 && t.game.taken[SPADE][TWO]);
    t.game.hand[1][0]=ace;
    t.game.hand[0][0]=low;
    assert(playCard(&t.game,1,0));
    tap(&t,BUTTON_Z);
    assert(t.mode==AT_TABLE && previewTrick(&t).winner==0);

    t=reply(FATHER,1,(Card){COPPE,KING},low);
    tap(&t,BUTTON_Z);
    assert(t.mode==FATHER_DEMO);
    t=reply(FATHER,1,(Card){COPPE,KNIGHT},low);
    tap(&t,BUTTON_Z);
    assert(t.fatherAt==1 && previewTrick(&t).winner==1);
    t=reply(FATHER,1,blank,low);
    tap(&t,BUTTON_Z);
    assert(t.mode==FATHER_DEMO && previewTrick(&t).points==0);
    tap(&t,BUTTON_Z);
    tap(&t,BUTTON_Z);
    assert(t.game.leader==1 && t.game.score[1]==0 && t.fatherAt==1);
    t=reply(FATHER,1,(Card){COPPE,FOUR},blank);
    tap(&t,BUTTON_C);
    assert(t.mode==FATHER_DEMO && t.changedAt==1 && previewTrick(&t).winner==1);

    t=reply(ELIA,0,ace,blank);
    assert(eliaChangeSuit(&t,0));
    tap(&t,BUTTON_N);
    assert(t.trumpAt==1 && previewTrick(&t).winner==0);
    t=reply(ELIA,0,low,(Card){DENARI,ACE});
    assert(playCard(&t.game,1,0) && !activePowers(&t));
    t=reply(ELIA,0,blank,low);
    assert(playCard(&t.game,1,0));
    assert(blockOptions(&t)==STOP_TRUMP);
    tap(&t,BUTTON_N);
    assert(t.trumpAt==1 && previewTrick(&t).winner==0);

    t=reply(DOG,0,ace,low);
    assert(playCard(&t.game,1,0));
    t.powers=0;
    assert(!activePowers(&t));
    t.powers=NON_VALE;
    assert(blockOptions(&t)==(STOP_TRUMP|STOP_BITE));
    tap(&t,BUTTON_N);
    assert(t.mode==CHOOSE_TRUMP && !usedPowers(&t));
    tap(&t,BUTTON_X);
    assert(t.mode==AT_TABLE && !t.blockedAt && !t.trumpAt);
    tap(&t,BUTTON_N);
    Table bite=t;
    tap(&t,BUTTON_Z);
    assert(usedPowers(&t)==NON_VALE);
    assert(!activePowers(&t) && t.trumpAt && !previewTrick(&t).bite);
    tap(&t,BUTTON_Z);
    assert(t.game.score[0]==11 && !t.bites && t.game.taken[DENARI][TWO]);
    tap(&bite,DOWN);
    assert(bite.mode==CHOOSE_BITE);
    tap(&bite,BUTTON_Z);
    assert(!activePowers(&bite) && bite.blockedAt && !bite.trumpAt);
    tap(&bite,BUTTON_Z);
    assert(bite.game.score[1]==11 && bite.bites==1 && !biteBonus(&bite,1));
}

static void abilities(void)
{
    Table t=startTable(DOG,42);
    Briscola *g=&t.game;
    g->leader=1;
    g->deck[0].suit=DENARI;
    g->hand[1][0]=(Card){COPPE,ACE};
    g->hand[0][0]=(Card){SPADE,TWO};
    g->hand[0][1]=(Card){DENARI,FOUR};
    assert(playCard(g,1,0));
    tap(&t,BUTTON_C);
    assert(g->played==1 && !t.changedAt && !activePowers(&t));
    t.powers=BOTH;
    assert(activePowers(&t)==CHANGE_SUIT);
    tap(&t,RIGHT);
    assert(!activePowers(&t) && !usedPowers(&t)); // Would win without it.
    tap(&t,LEFT);
    tap(&t,BUTTON_C);
    assert(t.changedAt==1 && !activePowers(&t) && previewTrick(&t).winner==0);
    tap(&t,BUTTON_Z);
    assert(g->leader==0 && g->score[0]==11 && g->taken[SPADE][TWO]);
    assert(!g->taken[DENARI][TWO] && !changeSuit(&t));
    for (int i=0;i<4;i++) {
        g->leader=0;
        g->hand[0][0]=(Card){SPADE,TWO};
        g->hand[1][0]=(Card){SPADE,KING};
        assert(playCard(g,0,0) && playCard(g,1,0));
        assert(previewTrick(&t).bite==(i<3));
        assert(activePowers(&t)==(i==1 ? NON_VALE : 0));
        tap(&t,BUTTON_N);
        assert(!activePowers(&t));
        tap(&t,BUTTON_Z);
        assert(biteBonus(&t,t.bites)==(i<2 ? 0 : 14));
    }
    assert(t.bites==3 && t.blockedAt==3);
    assert(usedPowers(&t)==BOTH);
    g->tricks=20;
    g->score[0]=66; g->score[1]=54;
    assert(tableResult(&t)==1);
    g->score[0]=67; g->score[1]=53;
    assert(tableResult(&t)==BRISCOLA_DRAW);
    t.mode=RESULT;
    tap(&t,BUTTON_Z);
    assert(!usedPowers(&t));
    assert(!t.bites && !t.blockedAt && !t.changedAt && t.powers==BOTH);
}

int main(void)
{
    elia();
    zeroPointChange();
    nonVale();
    abilities();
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
