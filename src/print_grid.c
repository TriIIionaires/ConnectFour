// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include <unistd.h>
#include <poll.h>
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

static int is_frozen(Grid *grid, int col) {
    return grid->frozenTurnsLeft > 0 && grid->frozenCol == col;
}

static const char *line_color(Grid *grid, int col) {
    return is_frozen(grid, col) || is_frozen(grid, col + 1) ? BLUE : "";
}

static void print_grid_border(Grid *grid, const char *left, const char *fill, const char *middle, const char *right) {
    printf("  %s%s" RESET, line_color(grid, -1), left);

    for (int col = 0; col < grid->cols; col++) {
        printf("%s%s%s%s" RESET, is_frozen(grid, col) ? BLUE : "", fill, fill, fill);
        printf("%s%s" RESET, line_color(grid, col), col < grid->cols - 1 ? middle : right);
    }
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

    print_grid_border(grid, "╔", "═", "╤", "╗");
    print_border(5, "┌", "─", "─", "┐");
    printf(RESET "\n");

    for (int row = 0; row < grid->rows * 2 - 1; row++) {
        if (row % 2 == 0) {
            printf("  %s║" RESET, line_color(grid, -1));

            for (int col = 0; col < grid->cols; col++) {
                if (cells[row/2][col] != 0)
                    printf(" %s●" RESET " %s%s" RESET, disc_color(cells[row/2][col]), line_color(grid, col), col < grid->cols - 1 ? "│" : "║");
                else
                    printf("  " RESET " %s%s" RESET, line_color(grid, col), col < grid->cols - 1 ? "│" : "║");
            }
        } else {
            print_grid_border(grid, "╟", "─", "┼", "╢");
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

    print_grid_border(grid, "╚", "═", "╧", "╝");
    print_border(5, "└", "─", "─", "┘");
    printf(RESET "\n\n");
}

// flash the frozen pieces
static void draw_frozen_discs(Grid *grid, int on) {
    int top = grid->cols == 7 ? GRID_LINES : GRID_LINES + 2;

    for (int row = 0; row < grid->rows; row++) {
        int disc = grid->cells[row][grid->frozenCol];
        if (disc == 0) continue;

        printf("\0337"); // save cursor
        printf("\033[%dA\r\033[%dC", top - 2 - 2 * row, 4 + 4 * grid->frozenCol); // go to the piece
        printf("%s●" RESET, on ? BLUE BOLD : disc_color(disc));
        printf("\0338"); // restore cursor
    }

    fflush(stdout);
}

void wait_key_flashing(Grid *grid) {
    struct pollfd input = { STDIN_FILENO, POLLIN, 0 };
    int on = 0;

    while (grid->frozenTurnsLeft > 0 && poll(&input, 1, 400) == 0) {
        on = !on;
        draw_frozen_discs(grid, on);
    }

    if (on) draw_frozen_discs(grid, 0);
}
