#include <stdio.h>
#include "main.h"
#include "popout.h"

#define EMPTY 0

//every piece falls to the bottom of its column
void applyGravity1(Grid *grid) {
    for (int c = 0; c < grid->cols; c++) {
        int write = grid->rows -1;
        for (int r = grid->rows - 1; r >= 0; r--) {
            if (grid->cells[r][c] != EMPTY) {
                char piece = grid->cells[r][c];
                grid->cells[r][c] = EMPTY;
                grid->cells[write][c] = piece;
                write--;
            }
        }
    }
}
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
    applyGravity1(grid);
    return 1;
}
