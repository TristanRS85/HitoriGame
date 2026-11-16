#ifndef SOLVER_H
#define SOLVER_H

/*
    Header files needed by solver.c
*/

#include "grid.h"
#include "heuristics.h"
#include <stdlib.h>

/*
    All function implemented by solver.c
*/

void grid_select_choice(grid_t *g, int *i, int *j);
grid_t *grid_solver(grid_t *grid, const mode_t mode);

#endif /* SOLVER_H */