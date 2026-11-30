// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include <unistd.h>
#include "main.h"
#include "freeze.h"
#include "print_grid.h"

#define noCol -1

void animateFreeze(Grid *grid) {
    if (grid->frozenCol < 0) return;

    for(int flash = 0; flash < 3; flash++) {
        printf(BLUE BOLD);

        printf("\n");
        printf("*******************\n");
        printf("*     FREEZE!     *\n");
        printf("* COLUMN %d FROZEN *\n", grid->frozenCol + 1);
        printf("*******************\n");

        printf(RESET);

        fflush(stdout);

        usleep(300000);
        
        printf("\033[5A");
        printf("\033[J");

        fflush(stdout);

        usleep(300000);
    }
}

void clearFreeze(Grid *grid) {
    grid->frozenCol = noCol;
    grid->frozenFor = 0;
    grid->frozenTurnsLeft = 0;
}

static int columnFull(const Grid *grid, int col) {
    return grid->cells[0][col] != 0;
}

//freezes a column so 'victim' can't drop into it
int freezeColumn(Grid *grid, int col, int victim, int turns) {
    if (col < 0 || col >= grid->cols) {
        return 0;
    }
    if (columnFull(grid, col)) {
        return 0; //nothing to freeze
    }
    //make sure the victim still has at least other legal moves
    int otherOpen = 0;
    for (int c = 0; c < grid->cols; c++) {
        if (c != col && !columnFull(grid, c)) {
            otherOpen = 1;
        }
    }
    if (!otherOpen) {
        return 0;
    }
    grid->frozenCol = col;
    grid->frozenFor = victim;
    grid->frozenTurnsLeft = turns;
    return 1;
}

int isFrozenFor(const Grid *grid, int col, int player) {
    return grid->frozenTurnsLeft > 0 && 
           grid->frozenCol == col && 
           grid->frozenFor == player;
}

//Call this when a player finishes their turn
//Only the frozen player's turns count down the freeze
void tickFreeze(Grid *grid, int playerWhoMoved) {
    if (grid->frozenTurnsLeft > 0 && grid->frozenFor == playerWhoMoved) {
        grid->frozenTurnsLeft--;
        if (grid->frozenTurnsLeft == 0) {
            clearFreeze(grid);
        }
    }
}
