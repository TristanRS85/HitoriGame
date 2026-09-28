/*

    This file contains the basic function and structure in creating and managing hitori grid.

*/

#include <stdlib.h>

typedef struct {
    int size; // Number of elements in a row
    char **grid; // Pointer to the grid
} grid_t;

void grid_allocate(grid_t *g, int size){
    g->size = size;

    g->grid = calloc(size,sizeof(char*));
    if(!g->grid){
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < size; i++){
        g->grid[i] = calloc(size, sizeof(char));
        if (!g->grid[i]){
            for (int j = 0; j < i; j++){
                free(g->grid[j]);
            }
            free(g->grid);
            exit(EXIT_FAILURE);
        }
    }
}

void grid_free(const grid_t *g){
    if(!g->grid){
        return;
    }
    for (int i = 0; i < g->size; i++) {
        free(g->grid[i]);
    }
    free(g->grid);
}