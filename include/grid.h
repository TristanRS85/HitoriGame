#ifndef GRID_H
#define GRID_H

/*
    Header files needed by grid.c
*/

#include <stdio.h>
#include <stdlib.h>


/*
    Structure needed by grid.c
*/

typedef struct {
    int size; // Number of elements in a row
    char **grid; // Pointer to the grid
} grid_t;

enum color {
    Grey  = 0,
    Black = 1,
    White = 2
};


/*
    All function implemented by grid.c
*/

void grid_allocate(grid_t *g, int size);
void grid_free(const grid_t *g);
void grid_print(const grid_t *g, FILE *fd);

#endif /* GRID_H */