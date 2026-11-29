# Connect Four

## Contributors

- Sam Bawa
- Anden Beers
- Jadon Malvar
- Joshua Ngo
- Manraj Singh

## Purpose
The purpose of creating Connect Four in C is to showcase our C programming knowledge in a fun and challenging way using arrays, input and output, structs, pointers, and functions. Connect Four is universal enough to allow us to focus on programming instead of the build specifications. This project will help us demonstrate how to solve real-world problems involving design, edge case checking, and testing.

## Running the Project
1. Clone the repository to a directory on your machine.
2. Run `make` in the directory using a terminal to compile the program.
3. Run `./connect_four` in the directory using a terminal to execute the program.

## How to Play
- Use left and right arrow keys to select a column.
- Press enter to drop a disc into the selected column.
- Each player alternates dropping a disc.
- The game continues until a player has four in a row (connect four) vertically, horizontally, or diagonally.
- Game is a draw if the entire board is filled and there is no connect four.
- Press P on your turn to use a powerup, then press 1, 2, or 3:
  1. Rotate the board left or right.
  2. Pop the bottom disc out of a column.
  3. Freeze a column so your opponent cannot drop into it on their next turn.
- Each player can use each powerup once per game, and using one takes your turn.
