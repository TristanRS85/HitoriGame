/*

    This file contains the basic function and structure in creating and managing hitori grid.

*/

#include "../include/grid.h"
#include <stdio.h>


/*
    Allocate a size by size matrix of bytes (where the 4 MSB represent the colour
    whereas the 4 LSB represent a value from 0x0 to 0xF) inside the grid_t g using 
    calloc. Return EXIT_FAILURE and free all already allocated cells if a calloc fails.
*/
void grid_allocate(grid_t *g, int size){  
    if(!g){
        fprintf(stderr, "ERROR: NULL POINTER given yhe pointer can't be NULL\n");
        exit(EXIT_FAILURE);
    }

    g->size = size;
    g->grid = calloc(size,sizeof(char*));

    if(!g->grid){
        fprintf(stderr, "ERROR: Failed to allocate space for the grid. Please retry\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < size; i++){
        g->grid[i] = calloc(size, sizeof(char));
        if (!g->grid[i]){
            for (int j = 0; j < i; j++){
                free(g->grid[j]);
            }
            free(g->grid);
            fprintf(stderr, "ERROR: Failed to allocate space for the grid. Please retry\n");
            exit(EXIT_FAILURE);
        }
    }
}


/*
    free all the allocated space of the grid of grid_t g.
*/
void grid_free(const grid_t *g){
    if(!g){
        return;
    }
    else if(!g->grid){
        return;
    }

    for (int i = 0; i < g->size; i++) {
        free(g->grid[i]);
    }
    free(g->grid);
}


/*
    Takes a pointer to an opened file and write the grid associated to the grid_t g
    to the file. Each caracter of the grid is separated by an unique whitespace and
    each line finish by \n. If the file pointer given is NULL we return 
    EXIT_FAILURE.
*/
void grid_print(const grid_t *g, FILE *fd){
    if(!g){
        fprintf(stderr, "ERROR: The given grid doesnt exist NULL POINTER\n");
        exit(EXIT_FAILURE);
    }
    else if(!g->grid){
        fprintf(stderr, "ERROR: The given grid is empty\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < g->size; i++) {
        char val = g->grid[i][0];
        val &= 0x0F;
        fprintf(fd, "%x", val);
        for (int j = 1; j < g->size; j++) {
            val = g->grid[i][j];
            val &= 0x0F;
            fprintf(fd, " %x", val);
        }
        fprintf(fd, "\n");
    }
}

/*
    Take the position i,j of a cell of g and set the color using the value associated
    to Black, Grey and White. It works by erasing the value of the previous color then
    shifting the value of c by 4 and then copying this value to the 4 MSB of the byte.
    The function return an error if given a NULL pointer, an empty grid, an incorect
    index or if the color given is unknown.
*/
void set_color (int i, int j, grid_t *g, color_t c){
    if(!g){
        fprintf(stderr, "ERROR: The given grid doesnt exist NULL POINTER\n");
        exit(EXIT_FAILURE);
    }
    else if(!g->grid){
        fprintf(stderr, "ERROR: The given grid is empty\n");
        exit(EXIT_FAILURE);
    }
    else if(j >= g->size || i >= g->size || j < 0 || i < 0){
        fprintf(stderr, "ERROR: Index out of bounds\n");
        exit(EXIT_FAILURE);
    }
    else if(c != Grey && c != Black && c != White){
        fprintf(stderr, "ERROR: Color value is incorrect\n");
        exit(EXIT_FAILURE);
    }

    g->grid[i][j] &= 0x0F;
    g->grid[i][j] |= (c << 4);
}

/*
    Take the position i,j of a cell of g and return the numerical value associated to his
    color (so 0 for Grey, 1 for Black and 2 for White). It's done by shifting by 4 the
    bits representing the color in order to cast the color type to check if it's a valid
    color and then return. get_color returns an error if given a NULL pointer, an empty
    grid, an incorect index or if the color of the cell is unknown.
*/
char get_color (int i, int j, grid_t *g){
    if(!g){
        fprintf(stderr, "ERROR: The given grid doesnt exist NULL POINTER\n");
        exit(EXIT_FAILURE);
    }
    else if(!g->grid){
        fprintf(stderr, "ERROR: The given grid is empty\n");
        exit(EXIT_FAILURE);
    }
    else if(j >= g->size || i >= g->size || j < 0 || i < 0){
        fprintf(stderr, "ERROR: Index out of bounds\n");
        exit(EXIT_FAILURE);
    }

    char val = g->grid[i][j];
    val = val >> 4;

    color_t c = (color_t)val;

    if(c != Grey && c != Black && c != White){
        fprintf(stderr, "ERROR: Unknown color\n");
        exit(EXIT_FAILURE);
    }

    return c;
}