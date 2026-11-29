// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include <unistd.h>
#include "main.h"
#include "drop_chip.h"
#include "print_grid.h"

int drop_chip(Grid *grid, int drop_col, int player) {
    int (*cells)[7] = grid->cells;
    int col = drop_col - 1;
    int i = 0;

    while (i < grid->rows && cells[i][col] == 0) {
        if (i != 0) cells[i - 1][col] = 0;   // lift the chip from the row above
        cells[i][col] = player;
        i++;

        // this is our way of refeshing the board unless someone has a better idea
        printf("\033[%dA", grid->cols == 7 ? GRID_LINES : GRID_LINES + 2);     // move back to the top of the board
        print_grid(grid);                   // redraw it over the previous frame
        fflush(stdout);
        usleep(200000);                      // 200 ms per row
    }

    return i - 1;                           // -1 if the column was already full
}
