// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include "main.h"
#include "ability.h"
#include "print_grid.h"
#include "key_input.h"
#include "select_column.h"
#include "rotate.h"
#include "popout.h"
#include "freeze.h"

// replaces whatever is on the prompt line (keep text short so it never wraps)
static void prompt(const char *text) {
    printf("\r\033[2K%s", text);
    fflush(stdout);
}

// the board can change height, so clear everything before drawing it again
static void redraw(Grid *grid) {
    printf("\033[2J\033[H");
    print_grid(grid);
    fflush(stdout);
}

static int use_rotate(Grid *grid) {
    prompt("Rotate: left = counterclockwise, right = clockwise, q = back: ");

    while (1) {
        int key = read_key();
        flipDirection dir;

        if (key == KEY_LEFT)
            dir = COUNTERCLOCKWISE;
        else if (key == KEY_RIGHT)
            dir = CLOCKWISE;
        else if (key == KEY_QUIT || key == KEY_ESCAPE) 
            return 0;
        else 
            continue;

        clearFreeze(grid); // column numbers mean something else after rotating
        gravityFlip(grid, dir);
        redraw(grid);
        return 1;
    }
}

static int use_pop(Grid *grid, int player, const char **message) {
    prompt("Pop: choose a column (q = back): ");

    int col = select_column(grid, player, "↓");
    if (col < 0) return 0;

    if (!popOut(grid, col)) {
        *message = "Column empty! ";
        return 0;
    }

    redraw(grid);
    return 1;
}

static int use_freeze(Grid *grid, int player, const char **message) {
    prompt("Freeze: choose a column (q = back): ");

    int col = select_column(grid, player, "↓");
    if (col < 0) return 0;

    int opponent = 3 - player;
    if (!freezeColumn(grid, col, opponent, 1)) {
        *message = "Can't freeze it! ";
        return 0;
    }

    return 1;
}

int use_ability(Grid *grid, int player, int used[ABILITY_COUNT], const char **message) {
    char menu[100];
    snprintf(menu, sizeof menu, "Powerup: 1 Rotate%s  2 Pop%s  3 Freeze%s  (q = back): ",
        used[0] ? "(used)" : "",
        used[1] ? "(used)" : "",
        used[2] ? "(used)" : ""
    );
    prompt(menu);

    int choice = -1;
    while (choice < 0) {
        int key = read_key();

        if (key == KEY_1)
            choice = 0;
        else if (key == KEY_2) 
            choice = 1;
        else if (key == KEY_3) 
            choice = 2;
        else if (key == KEY_QUIT || key == KEY_ESCAPE || key == KEY_POWER) {
            prompt("");
            return 0;
        }
    }

    if (used[choice]) {
        *message = "Already used! ";
        prompt("");
        return 0;
    }

    int success = 0;
    if (choice == 0)
        success = use_rotate(grid);
    else if (choice == 1)
        success = use_pop(grid, player, message);
    else
        success = use_freeze(grid, player, message);

    if (success) used[choice] = 1;

    prompt("");
    return success;
}
