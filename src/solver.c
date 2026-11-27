/*

  This part of the code is used for the grid solver

*/

#include "solver.h"

/*
  Takes all the grey cell index in g and then pick one randomly it also sets the
  color of the cell white if the random number picked is a multiple of 2 black
  otherwise. It updates the input grid and the i,j value given to the modified
  cell.
*/
void
grid_select_choice(grid_t *g, int *i, int *j) {
  int tab_i[g->size * g->size];
  int tab_j[g->size * g->size];
  int size = 0;

  for (int k = 0; k < g->size; k++) {
    for (int m = 0; m < g->size; m++) {

      if (get_color(k, m, g) == Grey) {
        tab_i[size] = k;
        tab_j[size] = m;
        size++;
      }
    }
  }

  if (size == 0) {
    return;
  }
  int x = rand() % size;

  *i = tab_i[x];
  *j = tab_j[x];

#ifdef DEBUG
  fprintf(stderr, "[DEBUG MODE] The modified cell is at index %d,%d", tab_i[x],
          tab_j[x]);
#endif

  if (x % 2 == 0) {
    set_color(tab_i[x], tab_j[x], g, White);
#ifdef DEBUG
    fprintf(stderr, " and its color is White\n");
#endif
  } else {
    set_color(tab_i[x], tab_j[x], g, Black);
#ifdef DEBUG
    fprintf(stderr, " and its color is Black\n");
#endif
  }
}

/*
  Recursive part for grid solving. It simply applies the heuristic then check if
  the grid is inconsistent (it backtracks in this case) then it checks if it's
  valid. If so an we are in mode all we print the solution number and the
  solution and then return null to continue our search. If we are in first mode
  we return immediately. Then we have the recursive hypothesis we create a grid2
  where we copy the value of grid then we take one cell paint it black or white
  we call our solver on grid two. There are two outcomes: either the return value is
  not NULL and then we have an answer in first mode so we return or we have
  value is NULL (so we need to backtrack either because we found a solution in
  mode all or because the guessed color caused an inconsistency) in this case we
  call the recursive function on the other color. And once this secound call is
  done we check again if we have NULL so we can return the found grid in first
  mode or return NULL for the same reason as earlier.
*/
grid_t *
grid_solver_rec(grid_t *grid, const mode_t_solver mode, int *nb_sol, FILE *fd) {
  bool cond = true;
#ifdef DEBUG
  int iDEBUG = 1;
#endif

  while (cond) {   // Apply the heuristic previously implemented
    cond = false;

    cond |= propagate_black(grid);
    cond |= propagate_white(grid);
    cond |= sandwiched(grid);
    cond |= adjacent(grid);

#ifdef DEBUG
    fprintf(stdout, "[DEBUG MODE] grid at step %d\n", iDEBUG);
    grid_print(grid, stdout);
    iDEBUG++;
#endif
  }

  if (!is_consistent(grid)) {
#ifdef DEBUG
    fprintf(stderr, "[DEBUG MODE] inconsistent grid (backtracking)\n");
#endif
    return NULL;
  }

  if (is_valid(grid)) {   // this represent a solution
#ifdef DEBUG
    fprintf(stderr, "[DEBUG MODE] valid solution found!\n");
#endif
    // here when in mode all we return NULL because otherwise we will stop and
    // we want to see all possible solution
    if (mode == MODE_ALL) {
      (*nb_sol)++;
      fprintf(fd, "Solution %d\n", *nb_sol);
      fprintf(fd, "Grid for solution %d\n", *nb_sol);
      grid_print(grid, fd);
      return NULL;
    }
    // in first mode we return the first solution
    return grid;
  }

  // RECURSIVE HYPOTHESIS
  grid_t grid2;
  grid_allocate(&grid2, grid->size);
  grid_copy(grid, &grid2);

  int i;
  int j;
  grid_select_choice(&grid2, &i, &j);

  // solution found in first mode so we return
  if (grid_solver_rec(&grid2, mode, nb_sol, fd) != NULL) {
    grid_copy(&grid2, grid);
    grid_free(&grid2);
    return grid;
  }

  // if we are there the color chosen initially was bad so we change it (or we
  // are in all mode so we test other configuration)
  if (get_color(i, j, &grid2) == Black) {
    set_color(i, j, grid, White);
  } else {
    set_color(i, j, grid, Black);
  }
  grid_copy(grid, &grid2);

  // solution found in first mode so we return
  if (grid_solver_rec(&grid2, mode, nb_sol, fd) != NULL) {
    grid_copy(&grid2, grid);
    grid_free(&grid2);
    return grid;
  }

  grid_free(&grid2);
  return NULL;
}

/*
  Caller function for grid_solver_rec it just serve as a launcher and printing
  the final line.
*/
grid_t *
grid_solver(grid_t *grid, const mode_t_solver mode, FILE *fd) {
  int nb_sol = 0;
  grid_t *res = grid_solver_rec(grid, mode, &nb_sol, fd);

  if (mode == MODE_ALL) {
    fprintf(fd, "Number of solutions: %d\n", nb_sol);
    return NULL;
  }

  return res;
}