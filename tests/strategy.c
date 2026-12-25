#include "../src/strategy.h"
#include <assert.h>
#include <stdio.h>

static void checkChoices(void)
{
    Briscola g = newBriscola(1);
    g.deck[0] = (Card){DENARI,KING};
    g.leader = 0;
    g.played = 1;
    g.table[0] = (Card){COPPE,FOUR};
    g.hand[1][0] = (Card){DENARI,TWO};
    g.hand[1][1] = (Card){BASTONI,ACE};
    g.hand[1][2] = (Card){SPADE,FIVE};
    assert(chooseCard(&g,ELIA) == 1);
    assert(chooseCard(&g,FATHER) == 0);
    assert(chooseCard(&g,DOG) == 2);
    g.table[0].rank = THREE;
    assert(chooseCard(&g,DOG) == 0);

    g.leader = 1;
    g.played = 0;
    assert(chooseCard(&g,DOG) == 2);
    for (int r=FOUR; r<=ACE; r++) g.taken[DENARI][r] = r != KING;
    assert(chooseCard(&g,DOG) == 1);
}

static void checkEndgame(void)
{
    // Let the two of swords pass, then take the ace with the last trump.
    Briscola g = {.tricks=18, .count={2,2}};
    g.deck[0] = (Card){DENARI,TWO};
    g.hand[0][0] = (Card){COPPE,ACE};
    g.hand[0][1] = (Card){SPADE,TWO};
    g.hand[1][0] = (Card){DENARI,TWO};
    g.hand[1][1] = (Card){COPPE,FOUR};
    for (int s=0; s<4; s++)
        for (int r=0; r<10; r++) g.taken[s][r] = true;
    for (int p=0; p<2; p++)
        for (int i=0; i<2; i++) {
            Card c = g.hand[p][i];
            g.taken[c.suit][c.rank] = false;
        }
    assert(playCard(&g,0,1));
    assert(chooseCard(&g,DOG) == 1);
    assert(playCard(&g,1,1));
    assert(collectTrick(&g));
    assert(playCard(&g,0,0));
    assert(playCard(&g,1,0));
    assert(collectTrick(&g));
    assert(g.score[1] == 11);
}

static void checkHidden(const Briscola *g, int index)
{
    Briscola other = *g;
    int opponent = 1 - (g->leader ^ g->played);
    Card temp = other.hand[opponent][0];
    other.hand[opponent][0] = other.deck[g->remaining-1];
    other.deck[g->remaining-1] = temp;
    assert(chooseCard(&other,DOG) == index);
}

static void compare(Strategy a, Strategy b)
{
    static const char *names[] = {"Elia","Father","Dog"};
    int wins = 0, draws = 0, losses = 0, points = 0;
    for (uint32_t seed=0; seed<1000; seed++) {
        for (int seat=0; seat<2; seat++) {
            Briscola g = newBriscola(seed*2654435761u);
            for (int t=0; t<20; t++) {
                for (int i=0; i<2; i++) {
                    int p = g.leader ^ i;
                    Strategy ai = p == seat ? a : b;
                    int index = chooseCard(&g,ai);
                    if (ai == DOG && g.remaining) checkHidden(&g,index);
                    assert(playCard(&g,p,index));
                }
                assert(chooseCard(&g,DOG) == -1);
                assert(collectTrick(&g));
            }
            assert(chooseCard(&g,DOG) == -1);
            assert(g.score[0]+g.score[1] == 120);
            points += g.score[seat];
            if (g.score[seat] > 60) wins++;
            else if (g.score[seat] == 60) draws++;
            else losses++;
        }
    }
    printf("%s vs %s: %d wins, %d draws, %d losses, %.2f mean points\n",
           names[a],names[b],wins,draws,losses,points/2000.0);
    assert(wins > losses);
}

int main(void)
{
    checkChoices();
    checkEndgame();
    compare(FATHER,ELIA);
    compare(DOG,ELIA);
    compare(DOG,FATHER);
}
