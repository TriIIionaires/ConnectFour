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
#include "freeze.h"
#include "ability.h"
#include "reset_animation.h"
#include "key_input.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    enable_raw_mode();

    int playAgain = 1;
    while (playAgain) {
        printf("\033[2J\033[H"); // clear terminal

        // 0 = empty, 1 = red disc, 2 = yellow disc
        Grid grid = {0};
        grid.rows = 6;
        grid.cols = 7;
        clearFreeze(&grid);

        const char *message = ""; // shown once in front of the next prompt
        int player = 1;
        int gameOver = 0;
        print_grid(&grid);

        while (!gameOver) {
            printf("\0337");
            printf("\033[%d;%dH%s", 4, grid.cols == 7 ? 47 : 43, player == 1 ? "(Turn)" : "      ");
            printf("\033[%d;%dH%s", 5, grid.cols == 7 ? 47 : 43, player == 2 ? "(Turn)" : "      ");
            printf("\0338");
        
            if (grid.frozenTurnsLeft > 0 && grid.frozenFor == player)
                printf("  [Col %d frozen]", grid.frozenCol + 1);
            printf("  %sPlayer %d: pick column or use powerup", message, player);
            fflush(stdout); // the prompt has no newline, so flush it
            message = "";

            int col = select_column(&grid, player, 0, "●"); // column, SELECT_QUIT, or SELECT_POWER
            printf("\r\033[2K"); // erase the prompt line

            if (col == SELECT_POWER) {
                int turn_used = use_ability(&grid, player, grid.used[player - 1], &message);
                tcflush(STDIN_FILENO, TCIFLUSH);
                if (!turn_used) continue; // backed out, same player goes again
                
                int resultP1 = -1; // 1 = win, 0 = draw, -1 = nothing
                int resultP2 = -1;
                for (int r = 0; r < grid.rows; r++) {
                    for (int c = 0; c < grid.cols; c++) {
                        if (grid.cells[r][c] != 0) {
                            int result = check_grid(&grid, r, c);

                            if (result == 1) {
                                if (grid.cells[r][c] == 1) {
                                    resultP1 = 1;
                                } else {
                                    resultP2 = 1;
                                }
                            } else if (result == 0) {
                                resultP1 = 0;
                                resultP2 = 0;
                                break;
                            }
                        }
                    }
                }

                if ((resultP1 == 1 && resultP2 == 1) || resultP1 == 0 || resultP2 == 0) {
                    printf("  Draw game!");
                    fflush(stdout);
                    usleep(1000000);
                    gameOver = 1;
                } else if (resultP1 == 1) {
                    printf("  Player 1 wins!");
                    fflush(stdout);
                    usleep(1000000);
                    gameOver = 1;
                } else if (resultP2 == 1) {
                    printf("  Player 2 wins!");
                    fflush(stdout);
                    usleep(1000000);
                    gameOver = 1;
                }
            } else {
                if (col < 0) {
                    gameOver = 1;
                    playAgain = 0;
                    break;// q pressed (or input closed)
                }

                if (isFrozenFor(&grid, col, player)) {
                    message = "Frozen! ";
                    continue;
                }

                int row = drop_chip(&grid, col + 1, player);
                tcflush(STDIN_FILENO, TCIFLUSH); // discard keys pressed during the animation
                if (row < 0) { // column full, ask again
                    message = "Column full! ";
                    continue;
                }

                int result = check_grid(&grid, row, col); // 1 = win, 0 = draw, -1 = nothing
                if (result == 1) { // check win condition
                    printf("  Player %d wins!", player);
                    fflush(stdout);
                    usleep(1000000);
                    gameOver = 1;
                } else if (result == 0) {
                    printf("  Draw game!"); 
                    fflush(stdout);
                    usleep(1000000);
                    gameOver = 1;
                }
            }

            if(!gameOver) {  // switch turns
                int wasFrozen = grid.frozenTurnsLeft > 0;
                tickFreeze(&grid, player);

                if (wasFrozen && grid.frozenTurnsLeft == 0) { // freeze ended, redraw without the blue
                    printf("\033[%dA", grid.cols == 7 ? GRID_LINES : GRID_LINES + 2);
                    print_grid(&grid);
                    fflush(stdout);
                }

                if (player == 1)
                    player++;
                else
                    player--;
            }
        }

        if(!playAgain) break;

        clearFreeze(&grid); // no blue column during the reset
        animateReset(&grid);
        printf("\r\033[2K");
        printf("  Play again? (y/n)");
        fflush(stdout);

        draw_controls(&grid, KEY_UNKNOWN, 5, player);

        while (1) {
            int choice = read_key();

            draw_controls(&grid, choice, 5, player);
            usleep(150000);
            draw_controls(&grid, KEY_UNKNOWN, 5, player);

            if (choice == KEY_Y) break;
            if (choice == KEY_N) {
                playAgain = 0;
                printf("\r\033[2K");
                break;
            }
        }
    }

    return 0;
}
