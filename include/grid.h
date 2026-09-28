#ifndef GRID_H
#define GRID_H

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int size; // Number of elements in a row
    char **grid; // Pointer to the grid
} grid_t;

void grid_allocate(grid_t *g, int size);
void grid_free(const grid_t *g);
void grid_print(const grid_t *g, FILE *fd);

#endif /* GRID_H */