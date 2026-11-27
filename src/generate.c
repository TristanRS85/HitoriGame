/*

  This part of the code is used for the grid generation

*/

#include "generate.h"
#include "solver.h"

/*
  This function generate a fully random grid. It takes a initialized grid and
  fill it with randomly chosen values between 1 and g->size (f being the maximum
  value) it also set all cells to Grey. It does that by generating a seed based
  on the actual time and it use this seed to generate a random number modulo the
  grid size.
*/
void
grid_generate(grid_t *g) {
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      int x = rand() % g->size + 1;
      set_value(i, j, g, (char) x);
      set_color(i, j, g, Grey);
    }
  }
}

/*
  Generate a unique grid. WARNING works only on linux also works fine on small
  grids but not on big grids. It's really a simple implementation I made it for
  fun. It works by generating a random grid an then check the number of solution
  with backtracking and it does that until it generate a unique solution grid.
  So the complexity is ridiculous.
*/
void
grid_generate_unique(grid_t *g) {
  FILE *null = fopen("/dev/null", "w");
  if (!null) {
    fprintf(stderr, "hitori: error: cannot open /dev/null\n");
    exit(EXIT_FAILURE);
  }
  int nb_sol = 0;
  do {
    grid_generate(g);
    nb_sol = 0;
    grid_solver_rec(g, MODE_ALL, &nb_sol, null);
  } while (nb_sol != 1);
  fclose(null);
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      set_color(i, j, g, Grey);
    }
  }
}