// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa
#include <stdio.h>
#include <unistd.h>

#include "main.h"
#include "print_grid.h"

void animateReset(Grid *grid) {
    while (1) {
        int piecesLeft = 0;

        // Every chip drops down one row
        for (int r = grid->rows - 1; r >= 0; r--) {
            for (int c = 0; c < grid->cols; c++) {
                if (grid->cells[r][c] != 0) {
                    piecesLeft = 1;

                    // Bottom row pieces "fall out"
                    if (r == grid->rows - 1) {
                        grid->cells[r][c] = 0;
                    } else if (grid->cells[r + 1][c] == 0) { // everything else falls down one row
                        grid->cells[r + 1][c] = grid->cells[r][c];
                        grid->cells[r][c] = 0;
                    }
                }
            }
        }

        if (!piecesLeft) break;

        printf("\033[2J\033[H");
        print_grid(grid);
        fflush(stdout);

        usleep(200000);
    }
}
