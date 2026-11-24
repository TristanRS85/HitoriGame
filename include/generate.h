#ifndef GENERATE_H
#define GENERATE_H

/*
    Header files needed by generate.c
*/

#include "grid.h"
#include <stdlib.h>

/*
    All function implemented by generate.c
*/

void grid_generate(grid_t *g);
void grid_generate_unique(grid_t *g);

#endif /* GENERATE_H */