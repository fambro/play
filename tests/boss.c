#include "../src/table.h"
#include "../src/game.h"
#include <stdio.h>
#include <assert.h>
// Use the same player policy as the boss test, before unlocking any powers.
static void tutorial(void)
{
    int wins=0, demos=0;
    for (unsigned i=5000;i<25000;i++) {
        Table t=startTable(ELIA,i*2654435761u);
        Briscola *g=&t.game;
        while (t.mode!=RESULT) {
            int key=BUTTON_Z;
            if (t.mode==ELIA_DEMO) demos++;
            else if (g->played<2) {
                if (g->leader^g->played) key=0;
                else t.selected=chooseCard(g,FATHER);
            }
            updateTable(&t,key,1,0);
            updateTable(&t,0,0,0);
        }
        wins+=tableResult(&t)==0;
    }
    printf("Elia: player wins %.2f%%, Cambio seme shown %.2f%%\n",wins/200.,demos/200.);
    assert(wins>12000 && wins<14000 && demos>17000 && demos<=20000);
}

// Same deals and both starting players for each power combination.
static int simulate(Strategy opponent, int powers, bool saveForTrump)
{
    const char *names[]={"None","Cambio seme","Non vale!","Both"};
    int wins=0,draws=0;
    for(unsigned i=5000;i<25000;i++) for(int swap=0;swap<2;swap++){
        Table t=startTable(opponent,i*2654435761u);
        Briscola *g=&t.game;
        if(swap)*g=dealBriscola(g->dealSeed,1-g->starter);
        t.powers=powers;
        for(int step=0;t.mode!=RESULT;step++){
            assert(step<80);
            int keys=BUTTON_Z;
            if(t.mode==CHOOSE_TRUMP && !saveForTrump) keys=RIGHT;
            else if(t.mode==AT_TABLE && g->played==2){
                unsigned options=blockOptions(&t);
                if(saveForTrump ? ((options&STOP_TRUMP) && previewTrick(&t).points>=10)
                                : (options&STOP_BITE)) keys=BUTTON_N;
            } else if(t.mode==AT_TABLE && (g->leader^g->played)) keys=0;
            else if(t.mode==AT_TABLE){
                t.selected=chooseCard(g,FATHER);
                keys=activePowers(&t)==CHANGE_SUIT?BUTTON_C:BUTTON_Z;
            }
            updateTable(&t,keys,1,0);
            updateTable(&t,0,0,0);
        }
        assert(t.mode==RESULT && g->score[0]+g->score[1]==120);
        wins+=tableResult(&t)==0;
        draws+=tableResult(&t)==BRISCOLA_DRAW;
    }
    printf("%s %s%s: player wins %.2f%%, draws %.2f%%\n",
           opponent==FATHER ? "Father" : "Dog",names[powers],
           saveForTrump ? " (stop trump)" : "",wins/400.,draws/400.);
    return wins;
}

int main(void)
{
    tutorial();
    int alone=simulate(FATHER,0,false);
    int trained=simulate(FATHER,CHANGE_SUIT,false);
    assert(alone>12000 && alone<18000 && trained>alone && trained<24000);
    int rates[4];
    for(int powers=0;powers<=BOTH;powers++)
        rates[powers]=simulate(DOG,powers,false);
    int trump=simulate(DOG,NON_VALE,true);
    int combined=simulate(DOG,BOTH,true);
    assert(rates[0]<4000);
    assert(rates[CHANGE_SUIT]>rates[0] && rates[CHANGE_SUIT]<8000);
    assert(rates[NON_VALE]>rates[0] && rates[NON_VALE]<8000);
    assert(rates[BOTH]>10000 && rates[BOTH]<16000);
    assert(trump>rates[NON_VALE] && trump<8000);
    assert(combined>rates[BOTH] && combined<16000);
}
