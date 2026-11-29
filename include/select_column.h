#ifndef SELECT_COLUMN_H
#define SELECT_COLUMN_H

// lets the player move their chip and pick a column
// returns column 0-6, SELECT_QUIT, or SELECT_POWER
#define SELECT_QUIT  -1
#define SELECT_POWER -2

int select_column(Grid *grid, int player, char *symbol);

#endif
