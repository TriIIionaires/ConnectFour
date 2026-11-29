#include <stdio.h>
#include <unistd.h>
#include "main.h"
#include "select_column.h"
#include "key_input.h"
#include "print_grid.h"

#define INVERT "\033[7m"

static int cursor_col = 3; // start in the middle

static void print_key(const char *label, int highlighted) {
    printf(" %s%s" RESET "  ", highlighted ? INVERT : "", label);
}

// shows the keys under the legend, highlights the one pressed
static void draw_keys(int pressed) {
    printf("\0337"); // save cursor
    printf("\033[1A\r\033[2K  "); // go up one line and clear it

    print_key("← Left", pressed == KEY_LEFT);
    print_key("→ Right", pressed == KEY_RIGHT);
    print_key("↵ Enter", pressed == KEY_ENTER);
    print_key("P Powerup", pressed == KEY_POWER);

    printf("\0338"); // restore cursor
    fflush(stdout);
}

// draws the chip above the board (or clears it)
static void draw_cursor(Grid *grid, int player, int show, char *symbol) {
    printf("\0337"); // save cursor
    printf("\033[%dA\r\033[2K", grid->cols == 7 ? GRID_LINES : GRID_LINES + 2); // go to the top of the board and clear the line

    if (show)
        printf("\033[%dC%s%s" RESET, 4 + 4 * cursor_col, player == 1 ? RED : YELLOW, symbol);

    printf("\0338"); // restore cursor
    fflush(stdout);
}

int select_column(Grid *grid, int player, char *symbol) {
    draw_keys(KEY_UNKNOWN);

    // rotating can shrink the board, so keep the cursor on it
    if (cursor_col >= grid->cols) cursor_col = grid->cols - 1;

    while (1) {
        draw_cursor(grid, player, 1, symbol);
        int key = read_key();

        if (key == KEY_LEFT)  cursor_col = (cursor_col + grid->cols - 1) % grid->cols; // wrap around
        if (key == KEY_RIGHT) cursor_col = (cursor_col + 1) % grid->cols;

        if (key == KEY_SPACE) key = KEY_ENTER;

        if (key == KEY_LEFT || key == KEY_RIGHT || key == KEY_ENTER || key == KEY_POWER) {
            draw_cursor(grid, player, 1, symbol);
            draw_keys(key); // flash the key
            usleep(150000);
            draw_keys(KEY_UNKNOWN);
        }

        if (key == KEY_ENTER) {
            draw_cursor(grid, player, 0, symbol);
            return cursor_col;
        }

        if (key == KEY_POWER) {
            draw_cursor(grid, player, 0, symbol);
            return SELECT_POWER;
        }

        if (key == KEY_QUIT) {
            draw_cursor(grid, player, 0, symbol);
            return SELECT_QUIT;
        }
    }
}
