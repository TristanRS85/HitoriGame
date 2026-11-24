#ifndef SOLVER_H
#define SOLVER_H

/*
    Header files needed by solver.c
*/

#include "grid.h"
#include "heuristics.h"
#include <stdlib.h>

/*
    Types needed by solver.c
*/

typedef enum { MODE_FIRST, MODE_ALL } mode_t_solver;

/*
    All function implemented by solver.c
*/

void grid_select_choice(grid_t *g, int *i, int *j);
grid_t *grid_solver_rec(grid_t *grid, const mode_t_solver mode, int *nb_sol,
                        FILE *fd);
grid_t *grid_solver(grid_t *grid, const mode_t_solver mode, FILE *fd);

#endif /* SOLVER_H */