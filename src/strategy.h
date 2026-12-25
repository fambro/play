#ifndef STRATEGY_H
#define STRATEGY_H

#include "briscola.h"

typedef enum { ELIA, FATHER, DOG } Strategy;

// Hand index for the current player, or -1 while collecting or after the game.
int chooseCard(const Briscola *game, Strategy strategy);

#endif
