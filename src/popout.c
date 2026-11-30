#include <stdio.h>
#include "main.h"
#include "popout.h"

#define EMPTY 0

//every piece falls to the bottom of its column
void applyGravity1(Grid *grid) {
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
//removes the disc in the bottom row
//the column above falls down. Returns 1 on success, 0 if not allowed
int popOut(Grid *grid, int col) {
    if (col < 0 || col >= grid->cols) {
        return 0;
    }
    int bottom = grid->rows - 1;
    if (grid->cells[bottom][col] == EMPTY) { //checks if their is anything to remove
        return 0;
    }
    grid->cells[bottom][col] = EMPTY;
    applyGravity1(grid);
    return 1;
}

//this was just a tester method to see if the ability would actually work, shouldn't be working now thanks to #ifdef
#ifdef abilityTest
int main(void) {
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

  printf("Popping out the bottom checker in column 3...\n");
  if (popOut(&board, 2)) {
    printBoard(&board);
  }

  if (!popOut(&board, 6)) {
    printf("Column 7 is empty, so there's nothing to pop out.\n");
  }

  return 0;
}
#endif
