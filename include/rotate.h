#ifndef ROTATE_H
#define ROTATE_H

typedef enum {
    CLOCKWISE, COUNTERCLOCKWISE
} flipDirection;

void gravityFlip(Grid *grid, flipDirection dir);

#endif