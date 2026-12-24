#ifndef DIALOGUE_H
#define DIALOGUE_H

#include "piazza.h"

typedef struct {
    const char *speaker, *first, *second;
} Line;

// Page numbers start at one. Zero means no conversation.
const Line *dialogueLine(int npc, unsigned wins, int page);
const Line *storyLine(const Piazza *p, int page);
#endif
