// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include "check_grid.h"
#include "print_grid.h"
#include "input.h"
#include "drop_chip.h"
#include "select_column.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    enable_raw_mode();
    printf("\033[2J\033[H"); // clear terminal

    // 0 = empty, 1 = red disc, 2 = yellow disc
    int grid[6][7] = {
        {0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0}
    };
    int player = 1;
    print_grid(grid);

    while (1) {
        printf("Player %d: pick a column, q to quit: ", player);
        fflush(stdout);                      // the prompt has no newline, so flush it

        int col = select_column(player);     // 0-6, or -1 to quit
        printf("\r\033[2K");                 // erase the prompt line
        if (col < 0) break;                  // q pressed (or input closed)

        int row = drop_chip(grid, col + 1, player);
        tcflush(STDIN_FILENO, TCIFLUSH);     // discard keys pressed during the animation
        if (row < 0) continue;               // column full, ask again

        int result = check_grid(grid, row, col); // 1 = win, 0 = draw, -1 = nothing
        if (result == 1) { // check win condition
            printf("         Player %d wins!\n", player);
            break;
        } else if (result == 0) {
            printf("           Draw game!\n");
            break;
        } else { // switch turns
            if (player == 1)
                player++;
            else 
                player--;
        }
    }
    
    return 0;
}
