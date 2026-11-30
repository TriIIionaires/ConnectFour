#ifndef ROTATE_H
#define ROTATE_H

typedef enum {
    CLOCKWISE, COUNTERCLOCKWISE
} flipDirection;

void applyGravity(Grid *grid);
void gravityFlip(Grid *grid, flipDirection dir);

#endif