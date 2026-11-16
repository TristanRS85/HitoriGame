#ifndef GRID_H
#define GRID_H

/*
    Header files needed by grid.c
*/

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef DEBUG
#include <assert.h>
#endif

/*
    Macro definition
*/

#define MIN_GRID_SIZE   3
#define MAX_GRID_SIZE   15
#define WHITE_COLOR_ID  47
#define GREY_COLOR_ID   243
#define BLACK_COLOR_ID  40
#define HALF_BYTE       4
#define LOWER_BYTE_MASK 0x0F
#define UPPER_BYTE_MASK 0xF0
#define OFFSET_I        ((int[]) {-1, 1, 0, 0})
#define OFFSET_J        ((int[]) {0, 0, -1, 1})

/*
    Structure needed by grid.c
*/

typedef struct {
  int size;      // Number of elements in a row
  char **grid;   // Pointer to the grid
} grid_t;

typedef enum { Grey = 0, Black = 1, White = 2 } color_t;

/*
    All function implemented by grid.c
*/

void grid_allocate(grid_t *g, int size);
void grid_free(const grid_t *g);
void grid_print(const grid_t *g, FILE *fd);
void set_color(int i, int j, grid_t *g, color_t c);
char get_color(int i, int j, const grid_t *g);
void set_value(int i, int j, grid_t *g, char c);
char get_value(int i, int j, const grid_t *g);
bool is_consistent(grid_t *g);
bool is_valid(grid_t *g);
bool unique_white(int i, int j, grid_t *g);
void is_connected(int i, int j, grid_t *g, bool *seen);
bool no_black_adjacent(int i, int j, grid_t *g);
void grid_copy(grid_t *gs, grid_t *gd);

#endif /* GRID_H */