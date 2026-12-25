#include "../src/table.h"
#include "../src/game.h"
#include <stdio.h>
#include <assert.h>
int main(void){
  // Same holdout deals as the balance study. Use each ability when first legal.
  const char *names[]={"None","Cambio seme","Osso buco","Both"};
  int rates[4];
  for(int powers=0;powers<=BOTH;powers++){
    int wins=0,draws=0;
    for(unsigned i=5000;i<25000;i++) for(int swap=0;swap<2;swap++){
        Table t=startTable(DOG,i*2654435761u);
        Briscola *g=&t.game;
        if(swap)*g=dealBriscola(g->dealSeed,1-g->starter);
        t.powers=powers;
        while(t.mode==AT_TABLE){
            int keys=0;
            if(g->played==2) keys=activePowers(&t)==BLOCK_BITE?BUTTON_O:BUTTON_Z;
            else if(!(g->leader^g->played)){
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
    rates[powers]=wins;
    printf("%s: player wins %.2f%%, draws %.2f%%\n",names[powers],wins/400.,draws/400.);
  }
  assert(rates[0]<4000);
  assert(rates[CHANGE_SUIT]>rates[0] && rates[CHANGE_SUIT]<8000);
  assert(rates[BLOCK_BITE]>rates[0] && rates[BLOCK_BITE]<8000);
  assert(rates[BOTH]>10000 && rates[BOTH]<16000);
}
