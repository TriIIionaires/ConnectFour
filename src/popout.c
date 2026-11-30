// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa
#include <stdio.h>
#include "main.h"
#include "popout.h"
#include "rotate.h"

#define EMPTY 0

//removes the disc in the bottom row
//the column above falls down. Returns 1 on success, 0 if not allowed
int popOut(Grid *grid, int col) {
    if (col < 0 || col >= grid->cols) {
        return 0;
    }
    int bottom = grid->rows - 1;
    if (grid->cells[bottom][col] == EMPTY) { //checks if their is anything to remove
        return 0;
    }
    grid->cells[bottom][col] = EMPTY;
    applyGravity(grid);
    return 1;
}
