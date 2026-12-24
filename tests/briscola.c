#include "../src/briscola.h"
#include <assert.h>
#include <stdio.h>

static bool same(Card a, Card b)
{
    return a.suit == b.suit && a.rank == b.rank;
}

static void checkCards(void)
{
    const Rank ranks[] = {ACE,THREE,KING,KNIGHT,JACK,SEVEN,SIX,FIVE,FOUR,TWO};
    const int points[] = {11,10,4,3,2,0,0,0,0,0};
    for (int i=0; i<10; i++) {
        Card a = {COPPE,ranks[i]};
        assert(cardPoints(a) == points[i]);
        for (int j=0; j<10; j++) {
            Card b = {COPPE,ranks[j]};
            assert(beats(b,a,DENARI) == (j<i));
            assert(beats(b,a,COPPE) == (j<i));
            b.suit = SPADE;
            assert(!beats(b,a,DENARI));
            assert(!beats(b,a,COPPE));
            assert(beats(b,a,SPADE));
        }
    }
}

static void checkTurns(void)
{
    Briscola g = newBriscola(42);
    int p = g.leader, q = 1-p;
    assert(!briscolaRematch(&g,12));
    assert(!collectTrick(&g));
    assert(!playCard(&g,q,0));
    assert(!playCard(&g,-1,0));
    assert(!playCard(&g,p,-1));
    assert(!playCard(&g,p,3));
    assert(g.played == 0 && g.count[p] == 3);
    g.deck[0].suit = BASTONI;
    g.hand[p][0] = (Card){DENARI,ACE};
    g.hand[q][0] = (Card){DENARI,THREE};
    g.hand[q][1] = (Card){BASTONI,TWO};
    assert(playCard(&g,p,0));
    assert(!playCard(&g,p,0));
    assert(!collectTrick(&g));
    // A trump is legal even with a card of the led suit in hand.
    assert(playCard(&g,q,1));
    assert(!playCard(&g,p,0));
    assert(g.played == 2 && g.remaining == 34 && g.score[q] == 0);
    assert(collectTrick(&g));
    assert(g.leader == q && g.score[q] == 11 && g.score[p] == 0);
    assert(!collectTrick(&g));
}

static int checkGame(uint32_t seed)
{
    Briscola g = newBriscola(seed), copy = newBriscola(seed);
    assert(g.leader == copy.leader && g.starter == g.leader);
    assert(g.remaining == 34 && g.count[0] == 3 && g.count[1] == 3);
    for (int i=0; i<40; i++) assert(same(g.deck[i],copy.deck[i]));
    bool seen[4][10] = {0};
    int score[2] = {0};
    for (int t=0; t<20; t++) {
        assert(briscolaResult(&g) == BRISCOLA_PLAYING);
        int n = g.remaining, first = g.leader;
        for (int i=0; i<2; i++) {
            int p = i ? 1-first : first;
            int index = (t+i) % g.count[p];
            Card c = g.hand[p][index];
            assert(!seen[c.suit][c.rank]);
            seen[c.suit][c.rank] = true;
            assert(playCard(&g,p,index));
            assert(same(g.table[i],c));
        }
        Card a = g.table[0], b = g.table[1];
        int winner = beats(b,a,g.deck[0].suit) ? 1-first : first;
        score[winner] += cardPoints(a) + cardPoints(b);
        assert(collectTrick(&g));
        assert(g.tricks == t+1 && g.leader == winner && g.played == 0);
        assert(g.score[0] == score[0] && g.score[1] == score[1]);
        if (t<17) {
            assert(g.count[0] == 3 && g.count[1] == 3);
            assert(g.remaining == n-2);
            assert(same(g.hand[winner][2],g.deck[n-1]));
            assert(same(g.hand[1-winner][2],g.deck[n-2]));
        } else {
            assert(n == 0 && g.remaining == 0);
            assert(g.count[0] == 19-t && g.count[1] == 19-t);
        }
    }
    assert(score[0]+score[1] == 120);
    int result = briscolaResult(&g);
    assert(result == (score[0]>=61 ? 0 : score[1]>=61 ? 1 : BRISCOLA_DRAW));
    assert(!playCard(&g,g.leader,0) && !collectTrick(&g));
    assert(briscolaRematch(&g,seed+1));
    assert(g.leader == 1-copy.starter && g.starter == g.leader);
    assert(g.tricks == 0 && g.score[0] == 0 && g.score[1] == 0);
    assert(g.remaining == 34 && same(g.hand[g.leader][0],g.deck[39]));
    return result;
}

int main(void)
{
    checkCards();
    checkTurns();
    int results[3] = {0};
    for (uint32_t i=0; i<1000; i++) results[checkGame(i*2654435761u)+1]++;
    assert(results[0] && results[1] && results[2]);
    printf("OK: Briscola, 1000 games (%d draws), turns, scoring, draws and rematches\n",results[0]);
}
