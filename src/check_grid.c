// Anden Beers, Jadon Malvar, Joshua Ngo, Manraj Singh, Sam Bawa

#include "main.h"
#include "check_grid.h"

int check_grid(Grid *grid, int origin_row, int origin_col) {
    int (*cells)[7] = grid->cells;
    int grid_rows = grid->rows;
    int grid_cols = grid->cols;
    int disc = cells[origin_row][origin_col];

    if (disc == 0) return 0;

    // Vertical check
    int vertical_count = 1;

    for (int row = origin_row + 1; row < grid_rows; row++) {
        int value = cells[row][origin_col];

        if (value != 0 && value == disc) {
            vertical_count++;

            if (vertical_count >= 4) 
                return 1;
        } else {
            break;
        }
    }

    for (int row = origin_row - 1; row >= 0; row--) {
        int value = cells[row][origin_col];

        if (value != 0 && value == disc) {
            vertical_count++;

            if (vertical_count >= 4)
                return 1;
        } else {
            break;
        }
    }

    // Horizontal check
    int horizontal_count = 1;

    for (int col = origin_col + 1; col < grid_cols; col++) {
        int value = cells[origin_row][col];

        if (value != 0 && value == disc) {
            horizontal_count++;

            if (horizontal_count >= 4)
                return 1;
        } else {
            break;
        }
    }

    for (int col = origin_col - 1; col >= 0; col--) {
        int value = cells[origin_row][col];

        if (value != 0 && value == disc) {
            horizontal_count++;

            if (horizontal_count >= 4)
                return 1;
        } else {
            break;
        }
    }

    // Forward diagonal check
    int forward_count = 1;

    for (int row = origin_row - 1, col = origin_col + 1; row >= 0 && col < grid_cols; row--, col++) {
        int value = cells[row][col];

        if (value != 0 && value == disc) {
            forward_count++;

            if (forward_count >= 4)
                return 1;
        } else {
            break;
        }
    }

    for (int row = origin_row + 1, col = origin_col - 1; row < grid_rows && col >= 0; row++, col--) {
        int value = cells[row][col];
        
        if (value != 0 && value == disc) {
            forward_count++;

            if (forward_count >= 4)
                return 1;
        } else {
            break;
        }
    }

    // Back diagonal check
    int back_count = 1;

    for (int row = origin_row - 1, col = origin_col - 1; row >= 0 && col >= 0; row--, col--) {
        int value = cells[row][col];
        
        if (value != 0 && value == disc) {
            back_count++;

            if (back_count >= 4)
                return 1;
        } else {
            break;
        }
    }

    for (int row = origin_row + 1, col = origin_col + 1; row < grid_rows && col < grid_cols; row++, col++) {
        int value = cells[row][col];
        
        if (value != 0 && value == disc) {
            back_count++;

            if (back_count >= 4)
                return 1;
        } else {
            break;
        }
    }

    // Tie check
    int filledCols = 0;

    for (int col = 0; col < grid_cols; col++) {
        if (cells[0][col] != 0)
            filledCols++;
    }

    if (filledCols >= grid_cols) {
        return 0;
    }

    return -1;
}