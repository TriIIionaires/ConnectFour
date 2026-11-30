#ifndef PRINT_GRID_H
#define PRINT_GRID_H

// ANSI escape codes
#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define BLANK    "\033[0;90m"
#define RED      "\033[1;91m"
#define YELLOW   "\033[1;93m"
#define BLUE       "\033[34m"

// Number of terminal lines one print_grid() call occupies (used to redraw in place)
#define GRID_LINES 15

void print_grid(Grid *grid);
void wait_key_flashing(Grid *grid);

#endif
