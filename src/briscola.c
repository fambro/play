#include "briscola.h"

int cardPoints(Card card)
{
    static const int points[] = {0,0,0,0,0,2,3,4,10,11};
    return points[card.rank];
}

bool beats(Card reply, Card lead, Suit trump)
{
    if (reply.suit == lead.suit) return reply.rank > lead.rank;
    return reply.suit == trump;
}

// Local deterministic shuffle, independent of the platform's rand().
static int pick(uint32_t *state, int limit)
{
    *state = *state * 1664525u + 1013904223u;
    return (int)(((uint64_t)*state * limit) >> 32);
}

static void drawPair(Briscola *g)
{
    for (int i=0; i<2; i++) {
        int p = g->leader ^ i;
        g->hand[p][g->count[p]++] = g->deck[--g->remaining];
    }
}

Briscola dealBriscola(uint32_t seed, int starter)
{
    Briscola g = {0};
    g.dealSeed = seed;
    g.remaining = 40;
    for (int i=0; i<40; i++) g.deck[i] = (Card){i/10,i%10};
    for (int i=39; i>0; i--) {
        int j = pick(&seed,i+1);
        Card temp = g.deck[i];
        g.deck[i] = g.deck[j];
        g.deck[j] = temp;
    }
    g.starter = g.leader = starter;
    for (int i=0; i<3; i++) drawPair(&g);
    return g;
}

Briscola newBriscola(uint32_t seed)
{
    int starter = pick(&seed,2);
    return dealBriscola(seed,starter);
}

bool briscolaRematch(Briscola *g, uint32_t seed)
{
    if (g->tricks != 20) return false;
    *g = dealBriscola(seed,1 - g->starter);
    return true;
}

bool playCard(Briscola *g, int player, int index)
{
    if (g->played == 2 || player != (g->leader ^ g->played)) return false;
    if (index < 0 || index >= g->count[player]) return false;
    g->moves[2*g->tricks+g->played] = (char)('0'+index);
    Card *hand = g->hand[player];
    g->table[g->played++] = hand[index];
    g->count[player]--;
    for (int i=index; i<g->count[player]; i++) hand[i] = hand[i+1];
    return true;
}

bool collectTrick(Briscola *g)
{
    return g->played==2 && collectWithSuit(g,g->table[1].suit);
}

bool collectWithSuit(Briscola *g, Suit replySuit)
{
    if (g->played != 2) return false;
    Card a = g->table[0], b = g->table[1];
    Card effective={replySuit,b.rank};
    if (beats(effective,a,g->deck[0].suit)) g->leader = 1 - g->leader;
    g->score[g->leader] += cardPoints(a) + cardPoints(b);
    g->taken[a.suit][a.rank] = g->taken[b.suit][b.rank] = true;
    g->tricks++;
    g->played = 0;
    if (g->remaining) drawPair(g);
    return true;
}

int briscolaResult(const Briscola *g)
{
    if (g->tricks < 20) return BRISCOLA_PLAYING;
    if (g->score[0] == g->score[1]) return BRISCOLA_DRAW;
    return g->score[0] > g->score[1] ? 0 : 1;
}
