// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include "main.h"
#include "print_grid.h"

// prints fancy characters for the
static void print_border(int cols, const char *left, const char *fill, const char *middle, const char *right) {
    printf("  %s", left);

    for (int col = 0; col < cols; col++) {
        printf("%s%s%s%s", fill, fill, fill, col < cols - 1 ? middle : right);
    }

    printf(RESET "\n");
}

static const char *disc_color(int disc) {
    if (disc == 1) return RED;
    if (disc == 2) return YELLOW;

    return BLANK;
}

void print_grid(Grid *grid) {
    int (*cells)[7] = grid->cells;

    printf("\n");

    print_border(grid->cols, "╔", "═", "╤", "╗");

    for (int row = 0; row < grid->rows; row++) {
        printf("  ║");

        for (int col = 0; col < grid->cols; col++) {
            if (cells[row][col] != 0)
                printf(" %s●" RESET " %s", disc_color(cells[row][col]), col < grid->cols - 1 ? "│" : "║");
            else
                printf("  " RESET " %s", col < grid->cols - 1 ? "│" : "║");
        }

        printf(RESET "\n");

        if (row < grid->rows - 1)
            print_border(grid->cols, "╟", "─", "┼", "╢");
    }

    print_border(grid->cols, "╚", "═", "╧", "╝");

    // Legend
    printf("\n  " RED "  ●" RESET " Player 1     " YELLOW "●" RESET " Player 2\n\n");
}
