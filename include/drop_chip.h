#ifndef DROP_CHIP_H
#define DROP_CHIP_H

// Animates a chip falling down column drop_col (1-7) for the given player (1 or 2).
// Assumes the board was just drawn with print_grid() so the cursor sits below it.
// Returns the row the chip landed in, or -1 if the column is full.
int drop_chip(int grid[6][7], int drop_col, int player);

#endif
