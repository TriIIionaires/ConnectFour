// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include "main.h"
#include "print_grid.h"

static void print_border(int cols, const char *left, const char *fill, const char *middle, const char *right) {
    printf("  %s", left);

    for (int col = 0; col < cols; col++) {
        printf("%s%s%s%s", fill, fill, fill, col < cols - 1 ? middle : right);
    }
}

static const char *disc_color(int disc) {
    if (disc == 1) return RED;
    if (disc == 2) return YELLOW;

    return BLANK;
}

void print_grid(Grid *grid) {
    char *info[] = {
        "Legend",
        RED "●" RESET " Player 1",
        YELLOW "●" RESET " Player 2",
        "───────────────────",
        "Controls",
        "← Left",
        "→ Right",
        "↵ Enter",
        "p Powerup",
        "q Quit"
    };

    int (*cells)[7] = grid->cells;

    printf("\n");

    print_border(grid->cols, "╔", "═", "╤", "╗");
    print_border(5, "┌", "─", "─", "┐");
    printf(RESET "\n");

    for (int row = 0; row < grid->rows * 2 - 1; row++) {
        if (row % 2 == 0) {
            printf("  ║");

            for (int col = 0; col < grid->cols; col++) {
                if (cells[row/2][col] != 0)
                    printf(" %s●" RESET " %s", disc_color(cells[row/2][col]), col < grid->cols - 1 ? "│" : "║");
                else
                    printf("  " RESET " %s", col < grid->cols - 1 ? "│" : "║");
            }
        } else {
            print_border(grid->cols, "╟", "─", "┼", "╢");
        }

        if (row == 3)
            printf("  ├");
        else
            printf("  │");

        if (row == 1 || row == 2) {
            printf(" %-30s │", info[row]); // 30 width due to unicode multibyte format for large dots
        } else if (row == 3) {
            printf("%s┤", info[row]);
        } else if (row > 4 && row < 8 ) {
            printf(" %-19s │", info[row]); // 19 width due to unicode multibyte format for border symbols
        } else {
            printf(" %-17s │", row <= 9 ? info[row] : "");
        }

        printf(RESET "\n");
    }

    print_border(grid->cols, "╚", "═", "╧", "╝");
    print_border(5, "└", "─", "─", "┘");
    printf(RESET "\n\n");
}
