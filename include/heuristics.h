#ifndef HEURISTICS_H
#define HEURISTICS_H

/*
    Header files needed by gridio.c
*/

#include "grid.h"

/*
    All function implemented by gridio.c
*/

bool propagate_black(grid_t *g);
bool propagate_white(grid_t *g);
bool sandwiched(grid_t *g);
bool adjacent(grid_t *g);
bool solver_v1(grid_t *g);

#endif /* HEURISTICS_H */