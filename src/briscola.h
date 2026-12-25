#ifndef BRISCOLA_H
#define BRISCOLA_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { DENARI, COPPE, SPADE, BASTONI } Suit;
// Ascending trick strength, independent of point value.
typedef enum { TWO, FOUR, FIVE, SIX, SEVEN, JACK, KNIGHT, KING, THREE, ACE } Rank;
typedef struct { Suit suit; Rank rank; } Card;

enum { BRISCOLA_PLAYING = -2, BRISCOLA_DRAW = -1 }; // Otherwise winner 0 or 1.

typedef struct {
    uint32_t dealSeed;
    char moves[41]; // Hand indices in play order, encoded as digits for replay.
    Card deck[40]; // Draw from remaining-1. deck[0] is the exposed trump.
    int remaining;
    Card hand[2][3];
    int count[2], score[2];
    int starter, leader;
    Card table[2]; // In play order, leader first.
    int played, tricks;
    bool taken[4][10]; // Public memory of completed tricks.
} Briscola;

// Reusing a seed reproduces the deal. Supply a fresh seed for a new shuffle.
Briscola dealBriscola(uint32_t seed, int starter);
Briscola newBriscola(uint32_t seed);
bool briscolaRematch(Briscola *game, uint32_t seed);
int cardPoints(Card card);
bool beats(Card reply, Card lead, Suit trump);
int briscolaResult(const Briscola *game);

// Invalid actions leave the game unchanged. Collect only after both plays.
bool playCard(Briscola *game, int player, int index);
bool collectWithSuit(Briscola *game, Suit replySuit);
bool collectTrick(Briscola *game);

#endif
