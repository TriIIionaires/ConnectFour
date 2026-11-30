#include <stdio.h>
#include <ctype.h>
#include "main.h"
#include "rotate.h"

#define EMPTY 0

void applyGravity(Grid *grid) {
    for (int c = 0; c < grid->cols; c++) {
        int write = grid->rows -1;
        for (int r = grid->rows - 1; r >= 0; r--) {
            if (grid->cells[r][c] != EMPTY) {
                char piece = grid->cells[r][c];
                grid->cells[r][c] = EMPTY;
                grid->cells[write][c] = piece;
                write--;
            }
        }
    }
}

void rotateBoard(Grid *grid, flipDirection dir) {
    int tmp[7][7];

    for (int r = 0; r < grid->rows; r++) {
        for (int c = 0; c < grid->cols; c++) {
            if (dir == CLOCKWISE) {
                tmp[c][grid->rows - 1 - r] = grid->cells[r][c];
            } else {
                tmp[grid->cols - 1 - c][r] = grid->cells[r][c];
            }
        }
    }

    int oldRows = grid->rows;
    grid->rows = grid->cols;
    grid->cols = oldRows;

    // copy the rotated result back into the board
    for (int r = 0; r < grid->rows; r++) {
        for (int c = 0; c < grid->cols; c++) {
            grid->cells[r][c] = tmp[r][c];
        }
    }
}

void gravityFlip(Grid *grid, flipDirection dir) {
    rotateBoard(grid, dir);
    applyGravity(grid);
}

int askDirection(flipDirection *dir) {
    char choice;

    while (1) {
        printf("Flipping Direction (R = Clockwise; L = Counterclockwise; Q = quit): ");
        if (scanf(" %c", &choice) != 1) {
            return 0;
        }
        choice = (char)toupper((unsigned char)choice);

        if (choice == 'R') {
            *dir = CLOCKWISE;
            return 1;
        }
        if (choice == 'L') {
            *dir = COUNTERCLOCKWISE;
            return 1;
        }
        if (choice == 'Q') {
            return 0;
        }

        printf("Invalid choice\n");
    }
}

//This was just a tester method to see if the ability runs, however with the #ifdef, it shouldn't run at all
#ifdef abilityTest
int main(void) {
  // Sample 6x7 board, row 0 is the top
  const char *start[6] = {
    "       ",
    "       ",
    "       ",
    "  X    ",
    " OXO   ",
    "XOXOX  ",
  };

  Board board;
  board.rows = 6;
  board.cols = 7;
  for (int r = 0; r < maxDim; r++)
    for (int c = 0; c < maxDim; c++)
      board.cells[r][c] = EMPTY;
  for (int r = 0; r < 6; r++)
    for (int c = 0; c < 7; c++)
      board.cells[r][c] = start[r][c];

  printf("Starting board:\n");
  printBoard(&board);

  flipDirection dir;
  while (askDirection(&dir)) {
    gravityFlip(&board, dir);
    printf("\nAfter %s flip:\n",
           dir == CLOCKWISE ? "clockwise" : "counterclockwise");
    printBoard(&board);
  }

  return 0;
}
#endif
