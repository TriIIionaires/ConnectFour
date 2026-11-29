// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include <unistd.h>
#include "main.h"
#include "ability.h"
#include "print_grid.h"
#include "key_input.h"
#include "select_column.h"
#include "rotate.h"
#include "popout.h"
#include "freeze.h"

// the board can change height, so clear everything before drawing it again
static void redraw(Grid *grid) {
    printf("\033[2J\033[H");
    print_grid(grid);
    fflush(stdout);
}

static int use_rotate(Grid *grid, int player) {
    printf("\r\033[2K  Player %d: rotate clockwise or counterclockwise", player);
    fflush(stdout);

    draw_controls(grid, KEY_UNKNOWN, 2, player);

    while (1) {
        int key = read_key();
        flipDirection dir;

        draw_controls(grid, key, 2, player);
        usleep(150000);
        draw_controls(grid, KEY_UNKNOWN, 2, player);

        if (key == KEY_LEFT) dir = COUNTERCLOCKWISE;
        else if (key == KEY_RIGHT) dir = CLOCKWISE;
        else if (key == KEY_QUIT || key == KEY_ESCAPE) return 0;
        else continue;

        clearFreeze(grid); // column numbers mean something else after rotating
        gravityFlip(grid, dir);
        redraw(grid);
        return 1;
    }
}

static int use_pop(Grid *grid, int player, const char **message) {
    printf("\r\033[2K  Player %d: choose a column to pop", player);
    fflush(stdout);
    
    draw_controls(grid, KEY_UNKNOWN, 3, player);

    int col = select_column(grid, player, 3, "↓");
    if (col < 0) return 0;

    if (!popOut(grid, col)) {
        *message = "Column empty! ";
        return 0;
    }

    redraw(grid);
    return 1;
}

static int use_freeze(Grid *grid, int player, const char **message) {
    printf("\r\033[2K  Player %d: choose a column to freeze", player);
    fflush(stdout);
    
    draw_controls(grid, KEY_UNKNOWN, 4, player);

    int col = select_column(grid, player, 4, "↓");
    if (col < 0) return 0;

    int opponent = 3 - player;
    if (!freezeColumn(grid, col, opponent, 1)) {
        *message = "Can't freeze it! ";
        return 0;
    }
    animateFreeze(grid);
   
    redraw(grid);
    
    return 1;
}

int use_ability(Grid *grid, int player, int used[ABILITY_COUNT], const char **message) {
    printf("\r\033[2K  Player %d: choose your powerup", player);
    fflush(stdout);
    
    draw_controls(grid, KEY_UNKNOWN, 1, player);

    int choice = -1;
    while (choice < 0) {
        int key = read_key();

        draw_controls(grid, key, 1, player);
        usleep(150000);
        draw_controls(grid, KEY_UNKNOWN, 1, player);

        if (key == KEY_1)
            choice = 0;
        else if (key == KEY_2) 
            choice = 1;
        else if (key == KEY_3) 
            choice = 2;
        else if (key == KEY_QUIT || key == KEY_ESCAPE || key == KEY_POWER) {
            printf("\r\033[2K");
            fflush(stdout);
            return 0;
        }
    }

    if (used[choice]) {
        *message = "Already used! ";
        printf("\r\033[2K");
        fflush(stdout);
        return 0;
    }

    int success = 0;
    if (choice == 0)
        success = use_rotate(grid, player);
    else if (choice == 1)
        success = use_pop(grid, player, message);
    else
        success = use_freeze(grid, player, message);

    if (success) used[choice] = 1;

    printf("\r\033[2K");
    fflush(stdout);
    return success;
}
