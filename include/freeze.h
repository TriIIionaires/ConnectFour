#ifndef FREEZE_H
#define FREEZE_H

#include "main.h"

void clearFreeze(Grid *grid);

// blocks 'victim' from a column for a number of their turns
// returns 1 on success, 0 if not allowed
int freezeColumn(Grid *grid, int col, int victim, int turns);

int isFrozenFor(const Grid *grid, int col, int player);

// call this when a player finishes their turn
void tickFreeze(Grid *grid, int playerWhoMoved);
// this animates freeze so that it easier to tell which column is frozen
void animateFreeze(const Grid *grid);

#endif
