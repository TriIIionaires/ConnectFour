// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include <stdio.h>
#include <unistd.h>
#include <termios.h>

#include "main.h"
#include "check_grid.h"
#include "print_grid.h"
#include "input.h"
#include "drop_chip.h"
#include "select_column.h"
#include "popout.h"
#include "rotate.h"

#ifdef _WIN32
#include <windows.h>
#endif



int main() {
    int abilityP1;
    int abilityP2;

    printf("---------- ABILITIES ----------\n1) Rotate grid\n2) Pop column\n3) Freeze column\n");

    while (1) {
        printf("Player 1 select your ability: ");
        scanf("%d", &abilityP1);

        if (abilityP1 >= 1 && abilityP1 <= 3) break;
        
        printf("Invalid option. Enter an integer between 1 and 3.\n");
    }

    while (1) {
        printf("Player 2 select your ability: ");
        scanf("%d", &abilityP2);

        if (abilityP2 >= 1 && abilityP2 <= 3) break;

        printf("Invalid option. Enter an integer between 1 and 3.\n");
    }

    enable_raw_mode();
    printf("\033[2J\033[H"); // clear terminal

    // 0 = empty, 1 = red disc, 2 = yellow disc
    Grid grid = {{0}, 6, 7};
    int player = 1;
    int moves = 0;
    print_grid(&grid);

    while (1) {
        printf("Player %d: pick a column, q to quit: ", player);
        fflush(stdout);                      // the prompt has no newline, so flush it

        int col = select_column(&grid, player);     // 0-6, or -1 to quit
        printf("\r\033[2K");                 // erase the prompt line
        if (col < 0) break;                  // q pressed (or input closed)

        int row = drop_chip(&grid, col + 1, player);
        tcflush(STDIN_FILENO, TCIFLUSH);     // discard keys pressed during the animation
        if (row < 0) continue;               // column full, ask again

        int result = check_grid(&grid, row, col); // 1 = win, 0 = draw, -1 = nothing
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

        moves++;

        if (moves == 4 || moves == 8) {
            gravityFlip(&grid, COUNTERCLOCKWISE);
            printf("\033[2J\033[H");
            print_grid(&grid);
            fflush(stdout);
            usleep(200000);
        }
    }
    
    return 0;
}
