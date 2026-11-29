#ifndef ABILITY_H
#define ABILITY_H

#include "main.h"

#define ABILITY_COUNT 3 // 1 = rotate, 2 = pop, 3 = freeze

// Shows the powerup menu on the prompt line and runs the chosen ability.
// used[i] is set to 1 once this player has spent ability i.
// Returns 1 if an ability was used (turn is over), 0 if the player still has to move.
// On failure, *message is set to a short explanation for the next prompt.
int use_ability(Grid *grid, int player, int used[ABILITY_COUNT], const char **message);

#endif
