#include "strategy.h"
#include <stddef.h>

// A trick in the last three rounds has no draw. Search all remaining
// plays, maximizing our points and assuming the opponent minimizes them.
static int search(Briscola g, int us, int *choice)
{
    if (g.played == 2) collectTrick(&g);
    if (g.tricks == 20) return g.score[us];
    int p = g.leader ^ g.played;
    int best = p == us ? -1 : 121;
    for (int i=0; i<g.count[p]; i++) {
        Briscola next = g;
        playCard(&next,p,i);
        int score = search(next,us,NULL);
        if (p == us ? score > best : score < best) {
            best = score;
            if (choice) *choice = i;
        }
    }
    return best;
}

// Reconstruct the endgame from public cards and our own hand alone.
static int endgame(const Briscola *g, int us, bool known[4][10])
{
    int other = 1-us, choice = -1;
    Briscola pos = {.leader=g->leader, .played=g->played, .tricks=g->tricks};
    pos.deck[0] = g->deck[0];
    if (g->played) pos.table[0] = g->table[0];
    for (int i=0; i<g->count[us]; i++)
        pos.hand[us][pos.count[us]++] = g->hand[us][i];
    for (int s=0; s<4; s++) {
        for (int r=0; r<10; r++) {
            if (known[s][r]) continue;
            if (pos.count[other] == 3) return -1;
            pos.hand[other][pos.count[other]++] = (Card){s,r};
        }
    }
    search(pos,us,&choice);
    return choice;
}

static int cost(Card c, Suit trump, Strategy strategy)
{
    int value = 10*cardPoints(c) + c.rank;
    if (strategy == DOG && c.suit == trump) value += 65;
    return value;
}

int chooseCard(const Briscola *g, Strategy strategy)
{
    if (g->played == 2 || g->tricks == 20) return -1;
    int us = g->leader ^ g->played, n = g->count[us];
    const Card *hand = g->hand[us];
    Suit trump = g->deck[0].suit;
    int high = 0, low = 0, win = -1;
    for (int i=0; i<n; i++) {
        if (cardPoints(hand[i]) > cardPoints(hand[high])) high = i;
        int value = cost(hand[i],trump,strategy);
        if (value < cost(hand[low],trump,strategy)) low = i;
        if (g->played && beats(hand[i],g->table[0],trump) &&
            (win < 0 || value < cost(hand[win],trump,strategy))) win = i;
    }
    if (strategy == ELIA) return high;
    if (strategy == FATHER) return win >= 0 ? win : low;

    bool known[4][10];
    for (int s=0; s<4; s++)
        for (int r=0; r<10; r++) known[s][r] = g->taken[s][r];
    for (int i=0; i<n; i++) known[hand[i].suit][hand[i].rank] = true;
    if (g->played) known[g->table[0].suit][g->table[0].rank] = true;
    if (!g->remaining) return endgame(g,us,known);

    // Until the last draw the exposed card cannot be in either hand.
    known[trump][g->deck[0].rank] = true;
    if (g->played) {
        if (win < 0) return low;
        Card lead = g->table[0];
        if (hand[win].suit != trump || lead.suit == trump) return win;
        // The loser of the last draw receives the exposed trump.
        if (g->remaining == 2 && cardPoints(g->deck[0]) > cardPoints(lead)) return low;
        if (cardPoints(lead) >= 3 || hand[low].suit == trump ||
            cardPoints(hand[low]) >= 10) return win;
        return low;
    }

    // Cash a high card when no unseen card can beat it.
    for (int i=0; i<n; i++) {
        Card c = hand[i];
        if (cardPoints(c) < 10 || c.suit == trump) continue;
        bool safe = true;
        for (int r=0; r<10; r++)
            if (!known[trump][r] || (r > (int)c.rank && !known[c.suit][r])) safe = false;
        if (safe) return i;
    }
    return low;
}
