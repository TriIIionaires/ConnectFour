// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include <unistd.h>
#include "main.h"
#include "select_column.h"
#include "key_input.h"
#include "print_grid.h"

#define INVERT "\033[7m"

static int cursor_col = 3; // start in the middle

static void print_key(const char *label, int highlighted, int row, int col) {
    printf("\033[%d;%dH", row, col);

    // Clear existing text
    for (int i = 0; i < 18; i++) {
        printf(" ");
    }

    printf("\033[%d;%dH", row, col);
    printf("%s%s" RESET, highlighted ? INVERT : "", label);
}

// shows the keys under the legend, highlights the one pressed
void draw_controls(Grid *grid, int pressed, int mode, int player) {
    printf("\0337"); // save cursor

    int controls_col = grid->cols == 7 ? 36 : 32;

    if (mode == 0) { // Pick column controls
        print_key("← Left", pressed == KEY_LEFT, 8, controls_col);
        print_key("→ Right", pressed == KEY_RIGHT, 9, controls_col);
        print_key("↵ Enter", pressed == KEY_ENTER, 10, controls_col);
        print_key("p Powerup", pressed == KEY_P, 11, controls_col);
        print_key("q Quit", pressed == KEY_Q, 12, controls_col);
    } else if (mode == 1) { // Powerup controls
        char buffer[100];

        snprintf(buffer, sizeof(buffer), "1 Rotate%s", grid->used[player - 1][0] ? " (Used)" : "");
        print_key(buffer, pressed == KEY_1, 8, controls_col);

        snprintf(buffer, sizeof(buffer), "2 Pop%s", grid->used[player - 1][1] ? " (Used)" : "");
        print_key(buffer, pressed == KEY_2, 9, controls_col);

        snprintf(buffer, sizeof(buffer), "3 Freeze%s", grid->used[player - 1][2] ? " (Used)" : "");
        print_key(buffer, pressed == KEY_3, 10, controls_col);

        print_key("q Back", pressed == KEY_Q, 11, controls_col);
        print_key("", 0, 12, controls_col);
    } else if (mode == 2) { // Rotate controls
        print_key("← Counter CW", pressed == KEY_LEFT, 8, controls_col);
        print_key("→ Clockwise", pressed == KEY_RIGHT, 9, controls_col);
        print_key("q Back", pressed == KEY_Q, 10, controls_col);
        print_key("", 0, 11, controls_col);
        print_key("", 0, 12, controls_col);
    } else if (mode == 3 || mode == 4) { // Pop and freeze controls
        print_key("← Left", pressed == KEY_LEFT, 8, controls_col);
        print_key("→ Right", pressed == KEY_RIGHT, 9, controls_col);
        print_key("↵ Enter", pressed == KEY_ENTER, 10, controls_col);
        print_key("q Back", pressed == KEY_Q, 11, controls_col);
        print_key("", 0, 12, controls_col);
    } else if (mode == 5) { // Replay controls
        print_key("y Play again", pressed == KEY_Y, 8, controls_col);
        print_key("n Stop playing", pressed == KEY_N, 9, controls_col);
        print_key("", 0, 10, controls_col);
        print_key("", 0, 11, controls_col);
        print_key("", 0, 12, controls_col);
    }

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

int select_column(Grid *grid, int player, int mode, char *symbol) {
    draw_controls(grid, KEY_UNKNOWN, mode, player);

    // rotating can shrink the board, so keep the cursor on it
    if (cursor_col >= grid->cols) cursor_col = grid->cols - 1;

    while (1) {
        draw_cursor(grid, player, 1, symbol);
        wait_key_flashing(grid);
        int key = read_key();

        if (key == KEY_LEFT)  cursor_col = (cursor_col + grid->cols - 1) % grid->cols; // wrap around
        if (key == KEY_RIGHT) cursor_col = (cursor_col + 1) % grid->cols;

        if (key == KEY_SPACE) key = KEY_ENTER;

        if (key == KEY_LEFT || key == KEY_RIGHT || key == KEY_ENTER || key == KEY_P || key == KEY_Q) {
            draw_cursor(grid, player, 1, symbol);
            draw_controls(grid, key, mode, player); // flash the key
            usleep(150000);
            draw_controls(grid, KEY_UNKNOWN, mode, player);
        }

        if (key == KEY_ENTER) {
            draw_cursor(grid, player, 0, symbol);
            return cursor_col;
        }

        if (key == KEY_P) {
            draw_cursor(grid, player, 0, symbol);
            return SELECT_POWER;
        }

        if (key == KEY_Q) {
            draw_cursor(grid, player, 0, symbol);
            return SELECT_QUIT;
        }
    }
}
