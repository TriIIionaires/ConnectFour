#ifndef MAIN_H
#define MAIN_H

typedef struct {
    int cells[7][7];
    int used[2][3];
    int rows;
    int cols;
    int frozenCol; // column that is frozen
    int frozenFor; // player who is blocked from it (1 or 2)
    int frozenTurnsLeft; // 0 when nothing is frozen
} Grid;

#endif